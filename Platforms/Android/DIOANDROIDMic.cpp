/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOANDROIDMic.cpp
* 
* @class      DIOANDROIDMIC
* @brief      ANDROID Data Input/Output Mic class (AAudio capture)
* @ingroup    PLATFORM_ANDROID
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
#ifdef DIO_MIC_ANDROID_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include <aaudio/AAudio.h>

#include "DIOANDROIDMic.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOANDROIDMIC::DIOANDROIDMIC()
* @brief      Constructor of class
* @ingroup    PLATFORM_ANDROID
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOANDROIDMIC::DIOANDROIDMIC()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOANDROIDMIC::~DIOANDROIDMIC()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ANDROID
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOANDROIDMIC::~DIOANDROIDMIC()
{
  End();
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDMIC::OpenDevice()
* @brief      Open device
* @ingroup    PLATFORM_ANDROID
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDMIC::OpenDevice()
{
  CloseDevice();

  #if !defined(__ANDROID_API__) || (__ANDROID_API__ < 26)
  SetLastError(29, _L("AAudio: requires Android API 26+ (minSdk too low)."));
  return false;
  #else

  rate     = (config && config->GetSampleRate()) ? config->GetSampleRate() : 48000;
  channels = (config && config->GetChannels())   ? config->GetChannels()   : 1;

  AAudioStreamBuilder* builder = NULL;
  aaudio_result_t result = AAudio_createStreamBuilder(&builder);
  if(result != AAUDIO_OK || !builder)
    {
      SetLastError(30, _L("AAudio: createStreamBuilder failed."));
      return false;
    }

  AAudioStreamBuilder_setDirection(builder, AAUDIO_DIRECTION_INPUT);
  AAudioStreamBuilder_setSampleRate(builder, (int32_t)rate);
  AAudioStreamBuilder_setChannelCount(builder, (int32_t)channels);
  AAudioStreamBuilder_setFormat(builder, AAUDIO_FORMAT_PCM_I16);
  AAudioStreamBuilder_setPerformanceMode(builder, AAUDIO_PERFORMANCE_MODE_LOW_LATENCY);
  AAudioStreamBuilder_setSharingMode(builder, AAUDIO_SHARING_MODE_SHARED);

  AAudioStream* astream = NULL;
  result = AAudioStreamBuilder_openStream(builder, &astream);
  AAudioStreamBuilder_delete(builder);

  if(result != AAUDIO_OK || !astream)
    {
      SetLastError(31, _L("AAudio: openStream failed."));
      stream = NULL;
      return false;
    }

  stream   = astream;
  rate     = (XDWORD)AAudioStream_getSampleRate(astream);
  channels = (XDWORD)AAudioStream_getChannelCount(astream);

  result = AAudioStream_requestStart(astream);
  if(result != AAUDIO_OK)
    {
      SetLastError(32, _L("AAudio: requestStart failed."));
      CloseDevice();
      return false;
    }

  return true;

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDMIC::CloseDevice()
* @brief      Close device
* @ingroup    PLATFORM_ANDROID
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDMIC::CloseDevice()
{
  #if defined(__ANDROID_API__) && (__ANDROID_API__ >= 26)
  if(stream)
    {
      AAudioStream* astream = (AAudioStream*)stream;
      AAudioStream_requestStop(astream);
      AAudioStream_close(astream);
      stream = NULL;
    }
  #else
  stream = NULL;
  #endif

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDMIC::CaptureOneSample(DIOMICSAMPLE& sample)
* @brief      Capture one sample
* @ingroup    PLATFORM_ANDROID
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDMIC::CaptureOneSample(DIOMICSAMPLE& sample)
{
  #if !defined(__ANDROID_API__) || (__ANDROID_API__ < 26)
  (void)sample;
  return false;
  #else

  if(!stream) return false;

  AAudioStream* astream = (AAudioStream*)stream;

  const int32_t frames = 960;
  const XDWORD  nbytes = (XDWORD)(frames * channels * 2);

  sample.GetBuffer()->Delete();
  sample.GetBuffer()->Resize(nbytes);

  aaudio_result_t got = AAudioStream_read(astream, sample.GetBuffer()->Get(), frames, 0);
  if(got <= 0) return false;

  sample.SetSampleRate(rate);
  sample.SetChannels(channels);
  sample.SetBytesPerSample(2);
  sample.SetNSamples((XDWORD)got);
  sample.SetSampleFormat(DIOMIC_SAMPLEFORMAT_S16LE);

  XDWORD used = (XDWORD)(got * channels * 2);
  if(used < nbytes) sample.GetBuffer()->Resize(used);

  return true;

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOANDROIDMIC::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_ANDROID
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOANDROIDMIC::Clean()
{
  stream   = NULL;
  rate     = 48000;
  channels = 1;
}


#endif
#endif
