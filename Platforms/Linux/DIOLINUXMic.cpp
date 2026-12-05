/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOLINUXMic.cpp
* 
* @class      DIOLINUXMIC
* @brief      LINUX Data Input/Output Mic class (ALSA capture)
* @ingroup    PLATFORM_LINUX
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

#include <alsa/asoundlib.h>

#include "XBuffer.h"

#include "DIOLINUXMic.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOLINUXMIC::DIOLINUXMIC()
* @brief      Constructor of class
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXMIC::DIOLINUXMIC()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOLINUXMIC::~DIOLINUXMIC()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXMIC::~DIOLINUXMIC()
{
  End();
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXMIC::OpenDevice()
* @brief      Open device
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXMIC::OpenDevice()
{
  if(pcm) CloseDevice();

  XSTRING devid;
  if(config && config->GetDeviceID() && !config->GetDeviceID()->IsEmpty()) devid = (*config->GetDeviceID());
   else                                                                    devid = _L("default");

  rate     = (config && config->GetSampleRate()) ? config->GetSampleRate() : 48000;
  channels = (config && config->GetChannels())   ? config->GetChannels()   : 1;

  XBUFFER ascii;
  devid.ConvertToASCII(ascii);
  int err = snd_pcm_open(&pcm, (char*)ascii.Get(), SND_PCM_STREAM_CAPTURE, 0);

  if(err < 0 || !pcm)
    {
      SetLastError(20, _L("ALSA: snd_pcm_open failed."));
      pcm = NULL;
      return false;
    }

  err = snd_pcm_set_params(pcm,
                           SND_PCM_FORMAT_S16_LE,
                           SND_PCM_ACCESS_RW_INTERLEAVED,
                           (unsigned int)channels,
                           (unsigned int)rate,
                           1,
                           50000);
  if(err < 0)
    {
      SetLastError(21, _L("ALSA: snd_pcm_set_params failed."));
      CloseDevice();
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXMIC::CloseDevice()
* @brief      Close device
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXMIC::CloseDevice()
{
  if(pcm)
    {
      snd_pcm_drop(pcm);
      snd_pcm_close(pcm);
      pcm = NULL;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXMIC::CaptureOneSample(DIOMICSAMPLE& sample)
* @brief      Capture one sample
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXMIC::CaptureOneSample(DIOMICSAMPLE& sample)
{
  if(!pcm) return false;

  const snd_pcm_uframes_t frames = 960; // 20 ms at 48 kHz
  const XDWORD            nbytes = (XDWORD)(frames * channels * 2);

  sample.GetBuffer()->Delete();
  sample.GetBuffer()->Resize(nbytes);

  snd_pcm_sframes_t got = snd_pcm_readi(pcm, sample.GetBuffer()->Get(), frames);
  if(got == -EPIPE)
    {
      snd_pcm_prepare(pcm);
      return false;
    }
  if(got <= 0) return false;

  sample.SetSampleRate(rate);
  sample.SetChannels(channels);
  sample.SetBytesPerSample(2);
  sample.SetNSamples((XDWORD)got);
  sample.SetSampleFormat(DIOMIC_SAMPLEFORMAT_S16LE);

  XDWORD used = (XDWORD)(got * channels * 2);
  if(used < nbytes) sample.GetBuffer()->Resize(used);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOLINUXMIC::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXMIC::Clean()
{
  pcm      = NULL;
  rate     = 48000;
  channels = 1;
}


#endif
