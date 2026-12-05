/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOWINDOWSMic.cpp
* 
* @class      DIOWINDOWSMIC
* @brief      WINDOWS Data Input/Output Mic class (WASAPI capture)
* @ingroup    PLATFORM_WINDOWS
* 
* @copyright  EndoraSoft. All rights reserved.
* 
* @cond
* Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated
* documentation files(the "Software"), to deal in the Software without restriction, including without limitation
* the rights to use, copy, modify, merge, publish, distribute, sublicense, and/ or sell copies of the Software,
* and to permit persons to whom the Software is furnished to do so, subject to the following conditions:
* 
* The above copyright notice and this permission notice shall be included in all copies or substantial portions of
* the Software.
* 
* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO
* THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.IN NO EVENT SHALL THE
* AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT,
* TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
* SOFTWARE.
* @endcond
* 
* --------------------------------------------------------------------------------------------------------------------*/

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"



#ifdef DIO_MIC_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include <string.h>
#include <windows.h>
#include <mmdeviceapi.h>
#include <audioclient.h>

#include "DIOWINDOWSMic.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOWINDOWSMIC::DIOWINDOWSMIC()
* @brief      Constructor of class
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOWINDOWSMIC::DIOWINDOWSMIC()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOWINDOWSMIC::~DIOWINDOWSMIC()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOWINDOWSMIC::~DIOWINDOWSMIC()
{
  End();
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSMIC::OpenDevice()
* @brief      Open device
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSMIC::OpenDevice()
{
  ReleaseCapture();

  HRESULT hr = CoInitializeEx(NULL, COINIT_MULTITHREADED);
  cominit = SUCCEEDED(hr);
  if(hr == RPC_E_CHANGED_MODE) cominit = false;

  IMMDeviceEnumerator* enumerator = NULL;
  hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), NULL, CLSCTX_ALL, __uuidof(IMMDeviceEnumerator), (void**)&enumerator);
  if(FAILED(hr) || !enumerator)
    {
      SetLastError(10, _L("WASAPI: could not create MMDeviceEnumerator."));
      if(cominit) { CoUninitialize(); cominit = false; }
      return false;
    }

  if(config && config->GetDeviceID() && !config->GetDeviceID()->IsEmpty())
    {
      hr = enumerator->GetDevice(config->GetDeviceID()->Get(), &device);
    }
   else
    {
      hr = enumerator->GetDefaultAudioEndpoint(eCapture, eConsole, &device);
    }

  enumerator->Release();

  if(FAILED(hr) || !device)
    {
      SetLastError(11, _L("WASAPI: could not open capture endpoint."));
      ReleaseCapture();
      return false;
    }

  hr = device->Activate(__uuidof(IAudioClient), CLSCTX_ALL, NULL, (void**)&audioclient);
  if(FAILED(hr) || !audioclient)
    {
      SetLastError(12, _L("WASAPI: could not activate IAudioClient."));
      ReleaseCapture();
      return false;
    }

  hr = audioclient->GetMixFormat(&mixformat);
  if(FAILED(hr) || !mixformat)
    {
      SetLastError(13, _L("WASAPI: could not get mix format."));
      ReleaseCapture();
      return false;
    }

  // Prefer PCM S16LE; fall back to mix format if Initialize fails.
  WAVEFORMATEX want;
  memset(&want, 0, sizeof(want));
  want.wFormatTag      = WAVE_FORMAT_PCM;
  want.nChannels       = (WORD)((config && config->GetChannels()) ? config->GetChannels() : 1);
  want.nSamplesPerSec  = (config && config->GetSampleRate()) ? config->GetSampleRate() : 48000;
  want.wBitsPerSample  = 16;
  want.nBlockAlign     = (WORD)(want.nChannels * want.wBitsPerSample / 8);
  want.nAvgBytesPerSec = want.nSamplesPerSec * want.nBlockAlign;

  REFERENCE_TIME duration = 200000; // 20 ms
  captureformatvalid = false;
  hr = audioclient->Initialize(AUDCLNT_SHAREMODE_SHARED, 0, duration, 0, &want, NULL);
  if(SUCCEEDED(hr))
    {
      captureformat      = want;
      captureformatvalid = true;
    }
   else
    {
      hr = audioclient->Initialize(AUDCLNT_SHAREMODE_SHARED, 0, duration, 0, mixformat, NULL);
      if(FAILED(hr))
        {
          SetLastError(14, _L("WASAPI: IAudioClient Initialize failed."));
          ReleaseCapture();
          return false;
        }
      if(mixformat)
        {
          memcpy(&captureformat, mixformat, sizeof(WAVEFORMATEX));
          captureformatvalid = true;
        }
    }

  hr = audioclient->GetService(__uuidof(IAudioCaptureClient), (void**)&captureclient);
  if(FAILED(hr) || !captureclient)
    {
      SetLastError(15, _L("WASAPI: could not get IAudioCaptureClient."));
      ReleaseCapture();
      return false;
    }

  // Do not Start() here — wait until the capture thread is running (DIOMIC::Start)
  // so the WASAPI ring is not overrun during Create()/first-frame encode.

  // Publish the negotiated capture format (shared mode often ignores the request).
  if(config && captureformatvalid)
    {
      config->SetSampleRate((XDWORD)captureformat.nSamplesPerSec);
      config->SetChannels((XDWORD)captureformat.nChannels);
      if(captureformat.wBitsPerSample == 16) config->SetSampleFormat(DIOMIC_SAMPLEFORMAT_S16LE);
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSMIC::CloseDevice()
* @brief      Close device
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSMIC::CloseDevice()
{
  ReleaseCapture();
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOWINDOWSMIC::StartDevice()
* @brief      Start WASAPI capture client
* @ingroup    PLATFORM_WINDOWS
*
*---------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSMIC::StartDevice()
{
  if(!audioclient) return false;
  HRESULT hr = audioclient->Start();
  if(FAILED(hr))
    {
      SetLastError(16, _L("WASAPI: IAudioClient Start failed."));
      return false;
    }
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOWINDOWSMIC::StopDevice()
* @brief      Stop WASAPI capture client
* @ingroup    PLATFORM_WINDOWS
*
*---------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSMIC::StopDevice()
{
  if(audioclient) audioclient->Stop();
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSMIC::CaptureOneSample(DIOMICSAMPLE& sample)
* @brief      Capture one sample
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSMIC::CaptureOneSample(DIOMICSAMPLE& sample)
{
  if(!captureclient || !audioclient) return false;

  UINT32 packet = 0;
  HRESULT hr = captureclient->GetNextPacketSize(&packet);
  if(FAILED(hr) || !packet) return false;

  BYTE*  data      = NULL;
  UINT32 frames    = 0;
  DWORD  flags     = 0;

  hr = captureclient->GetBuffer(&data, &frames, &flags, NULL, NULL);
  if(FAILED(hr) || !frames)
    {
      if(SUCCEEDED(hr)) captureclient->ReleaseBuffer(frames);
      return false;
    }

  WAVEFORMATEX* fmt = captureformatvalid ? &captureformat : mixformat;
  WORD channels = fmt ? fmt->nChannels : 1;
  WORD bits     = fmt ? fmt->wBitsPerSample : 16;
  DWORD rate    = fmt ? fmt->nSamplesPerSec : 48000;
  WORD align    = fmt ? fmt->nBlockAlign : (WORD)(channels * (bits / 8));
  if(!align) align = (WORD)(channels * 2);

  const XDWORD nbytes = (XDWORD)(frames * align);

  sample.GetBuffer()->Delete();
  if(!(flags & AUDCLNT_BUFFERFLAGS_SILENT) && data && nbytes)
    {
      if(bits == 16 && (!fmt || fmt->wFormatTag == WAVE_FORMAT_PCM || captureformatvalid))
        {
          sample.GetBuffer()->Add(data, nbytes);
        }
       else if(bits == 32)
        {
          // Shared-mode float mix → S16LE.
          const float* src = (const float*)data;
          XDWORD ns = frames * channels;
          sample.GetBuffer()->Resize(ns * 2);
          XBYTE* dst = sample.GetBuffer()->Get();
          for(XDWORD i=0; i<ns; i++)
            {
              float  f = src[i];
              if(f > 1.0f)  f = 1.0f;
              if(f < -1.0f) f = -1.0f;
              short s = (short)(f * 32767.0f);
              dst[i*2]     = (XBYTE)(s & 0xFF);
              dst[i*2 + 1] = (XBYTE)((s >> 8) & 0xFF);
            }
        }
       else
        {
          captureclient->ReleaseBuffer(frames);
          return false;
        }
    }
   else
    {
      XDWORD ns = frames * (channels ? channels : 1);
      sample.GetBuffer()->Resize(ns * 2);
      memset(sample.GetBuffer()->Get(), 0, ns * 2);
    }

  sample.SetBytesPerSample(2);
  sample.SetNSamples(frames);
  sample.SetSampleFormat(DIOMIC_SAMPLEFORMAT_S16LE);
  sample.SetSampleRate(rate);
  sample.SetChannels(channels);

  captureclient->ReleaseBuffer(frames);
  return sample.GetBuffer()->GetSize() > 0;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOWINDOWSMIC::ReleaseCapture()
* @brief      Release capture
* @note       INTERNAL
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOWINDOWSMIC::ReleaseCapture()
{
  if(audioclient) audioclient->Stop();

  if(captureclient) { captureclient->Release(); captureclient = NULL; }
  if(audioclient)   { audioclient->Release();   audioclient   = NULL; }
  if(mixformat)     { CoTaskMemFree(mixformat); mixformat     = NULL; }
  if(device)        { device->Release();        device        = NULL; }

  if(cominit)
    {
      CoUninitialize();
      cominit = false;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOWINDOWSMIC::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOWINDOWSMIC::Clean()
{
  device             = NULL;
  audioclient        = NULL;
  captureclient      = NULL;
  mixformat          = NULL;
  captureformatvalid = false;
  cominit            = false;
  memset(&captureformat, 0, sizeof(captureformat));
}


#endif
