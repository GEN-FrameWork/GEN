/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOWINDOWSCameraMF.cpp
* 
* @class      DIOWINDOWSCAMERAMF
* @brief      WINDOWS Data Input/Output Camera Media Foundation class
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



#ifdef DIO_CAMERA_ACTIVE
#ifdef DIO_CAMERA_USB_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <mferror.h>

#pragma comment(lib, "mfplat.lib")
#pragma comment(lib, "mfreadwrite.lib")
#pragma comment(lib, "mfuuid.lib")
#pragma comment(lib, "mf.lib")

#include "DIOWINDOWSCameraMF.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOWINDOWSCAMERAMF::DIOWINDOWSCAMERAMF()
* @brief      Constructor of class
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOWINDOWSCAMERAMF::DIOWINDOWSCAMERAMF()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOWINDOWSCAMERAMF::~DIOWINDOWSCAMERAMF()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOWINDOWSCAMERAMF::~DIOWINDOWSCAMERAMF()
{
  End();
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSCAMERAMF::OpenDevice()
* @brief      Open device exclusive Media Foundation ActivateObject
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSCAMERAMF::OpenDevice()
{
  if(!config) return false;

  HRESULT hr = S_OK;
  if(!mfstarted)
    {
      hr = MFStartup(MF_VERSION);
      if(FAILED(hr))
        {
          SetLastError((XDWORD)hr, _L("MFStartup failed."));
          return false;
        }
      mfstarted = true;
    }

  IMFAttributes* attr = NULL;
  hr = MFCreateAttributes(&attr, 1);
  if(FAILED(hr)) return false;

  hr = attr->SetGUID(MF_DEVSOURCE_ATTRIBUTE_SOURCE_TYPE, MF_DEVSOURCE_ATTRIBUTE_SOURCE_TYPE_VIDCAP_GUID);
  if(FAILED(hr)) { attr->Release(); return false; }

  IMFActivate** devices = NULL;
  UINT32 count = 0;
  hr = MFEnumDeviceSources(attr, &devices, &count);
  attr->Release();
  if(FAILED(hr) || !count)
    {
      SetLastError((XDWORD)hr, _L("No Media Foundation video capture devices."));
      return false;
    }

  XDWORD index = 0;
  if(!config->GetDeviceID()->IsEmpty())
    {
      int parsed = config->GetDeviceID()->ConvertToInt();
      if(parsed < 0) parsed = 0;
      index = (XDWORD)parsed;
    }
  if(index >= count) index = 0;

  // Activate takes exclusive ownership of the capture device for this process.
  hr = devices[index]->ActivateObject(IID_PPV_ARGS(&mediasource));
  for(UINT32 i=0; i<count; i++) devices[i]->Release();
  CoTaskMemFree(devices);

  if(FAILED(hr) || !mediasource)
    {
      SetLastError((XDWORD)hr, _L("MF ActivateObject failed (device may be locked by another app)."));
      return false;
    }

  IMFAttributes* readerattr = NULL;
  hr = MFCreateAttributes(&readerattr, 2);
  if(FAILED(hr) || !readerattr)
    {
      SetLastError((XDWORD)hr, _L("MFCreateAttributes (source reader) failed."));
      CloseDevice();
      return false;
    }

  // Allow Source Reader color conversion (e.g. YUY2/NV12 -> RGB32/RGB24).
  readerattr->SetUINT32(MF_SOURCE_READER_ENABLE_VIDEO_PROCESSING, TRUE);
  readerattr->SetUINT32(MF_READWRITE_DISABLE_CONVERTERS, FALSE);

  hr = MFCreateSourceReaderFromMediaSource(mediasource, readerattr, &sourcereader);
  readerattr->Release();
  if(FAILED(hr) || !sourcereader)
    {
      SetLastError((XDWORD)hr, _L("MFCreateSourceReaderFromMediaSource failed."));
      CloseDevice();
      return false;
    }

  width  = config->GetWidth()  ? config->GetWidth()  : 640;
  height = config->GetHeight() ? config->GetHeight() : 480;

  // Prefer RGB32 (widely supported by MF converters); fall back to RGB24.
  const GUID subtypes[] = { MFVideoFormat_RGB32, MFVideoFormat_RGB24 };
  bool mediatypeok = false;

  for(int i=0; i<(int)(sizeof(subtypes)/sizeof(subtypes[0])) && !mediatypeok; i++)
    {
      IMFMediaType* type = NULL;
      hr = MFCreateMediaType(&type);
      if(FAILED(hr) || !type) continue;

      type->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video);
      type->SetGUID(MF_MT_SUBTYPE, subtypes[i]);
      MFSetAttributeSize(type, MF_MT_FRAME_SIZE, width, height);
      MFSetAttributeRatio(type, MF_MT_FRAME_RATE, config->GetFPS() ? config->GetFPS() : 15, 1);
      MFSetAttributeRatio(type, MF_MT_PIXEL_ASPECT_RATIO, 1, 1);

      hr = sourcereader->SetCurrentMediaType((DWORD)MF_SOURCE_READER_FIRST_VIDEO_STREAM, NULL, type);
      type->Release();
      if(SUCCEEDED(hr)) mediatypeok = true;
    }

  if(!mediatypeok)
    {
      SetLastError((XDWORD)hr, _L("MF SetCurrentMediaType RGB failed."));
      CloseDevice();
      return false;
    }

  IMFMediaType* current = NULL;
  if(SUCCEEDED(sourcereader->GetCurrentMediaType((DWORD)MF_SOURCE_READER_FIRST_VIDEO_STREAM, &current)))
    {
      MFGetAttributeSize(current, MF_MT_FRAME_SIZE, &width, &height);

      GUID subtype = GUID_NULL;
      current->GetGUID(MF_MT_SUBTYPE, &subtype);
      current->Release();

      // Remember output layout for CaptureOneFrame conversion.
      outputisrgb32 = (subtype == MFVideoFormat_RGB32);
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSCAMERAMF::CloseDevice()
* @brief      Close device
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSCAMERAMF::CloseDevice()
{
  if(sourcereader) { sourcereader->Release(); sourcereader = NULL; }
  if(mediasource)
    {
      mediasource->Shutdown();
      mediasource->Release();
      mediasource = NULL;
    }

  if(mfstarted)
    {
      MFShutdown();
      mfstarted = false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSCAMERAMF::CaptureOneFrame(DIOCAMERAFRAME& frame)
* @brief      Capture one frame
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSCAMERAMF::CaptureOneFrame(DIOCAMERAFRAME& frame)
{
  if(!sourcereader) return false;
  if(!width || !height) return false;

  DWORD stream = 0;
  DWORD flags  = 0;
  LONGLONG ts  = 0;
  IMFSample* sample = NULL;

  HRESULT hr = sourcereader->ReadSample((DWORD)MF_SOURCE_READER_FIRST_VIDEO_STREAM, 0, &stream, &flags, &ts, &sample);
  if(FAILED(hr) || !sample) return false;

  IMFMediaBuffer* buffer = NULL;
  hr = sample->ConvertToContiguousBuffer(&buffer);
  sample->Release();
  if(FAILED(hr) || !buffer) return false;

  BYTE* data = NULL;
  DWORD maxLen = 0;
  DWORD curLen = 0;
  hr = buffer->Lock(&data, &maxLen, &curLen);
  if(FAILED(hr) || !data)
    {
      buffer->Release();
      return false;
    }

  // MF RGB32/RGB24 are BGR(A) and frequently bottom-up. Convert to top-down RGB24.
  const XDWORD dststride = width * 3;
  const XDWORD dstsize   = dststride * height;
  const XDWORD srcbpp    = outputisrgb32 ? 4u : 3u;
  const XDWORD srcstride = width * srcbpp;

  if(curLen < srcstride * height)
    {
      buffer->Unlock();
      buffer->Release();
      return false;
    }

  frame.SetWidth(width);
  frame.SetHeight(height);
  frame.SetStride(dststride);
  frame.SetPixelFormat(DIOCAMERA_PIXELFORMAT_RGB24);
  frame.SetTimestamp((XQWORD)(ts / 10000));
  frame.GetBuffer()->Delete();
  frame.GetBuffer()->Resize(dstsize);
  if(frame.GetBuffer()->GetSize() < dstsize)
    {
      buffer->Unlock();
      buffer->Release();
      return false;
    }

  XBYTE* dst = frame.GetBuffer()->Get();

  for(XDWORD y=0; y<height; y++)
    {
      // Assume bottom-up MF RGB layout (row 0 in buffer = bottom of image).
      const BYTE* srcrow = data + (height - 1 - y) * srcstride;
      XBYTE*      dstrow = dst + y * dststride;

      for(XDWORD x=0; x<width; x++)
        {
          const BYTE* px = srcrow + x * srcbpp;
          // MF: B,G,R[,A] -> RGB24
          dstrow[x * 3 + 0] = px[2];
          dstrow[x * 3 + 1] = px[1];
          dstrow[x * 3 + 2] = px[0];
        }
    }

  buffer->Unlock();
  buffer->Release();
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOWINDOWSCAMERAMF::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOWINDOWSCAMERAMF::Clean()
{
  mediasource    = NULL;
  sourcereader   = NULL;
  width          = 0;
  height         = 0;
  mfstarted      = false;
  outputisrgb32  = false;
}


#endif
#endif
