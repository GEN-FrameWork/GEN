/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOMic.cpp
* 
* @class      DIOMIC
* @brief      Data Input/Output Mic class (capture)
* @ingroup    DATAIO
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

#include "XFactory.h"
#include "XThread.h"
#include "XThreadCollected.h"
#include "XTimer.h"

#include "DIOMic_XEvent.h"
#include "DIOMic.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOMIC::DIOMIC()
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOMIC::DIOMIC()
{
  Clean();

  RegisterEvent(DIOMIC_XEVENT_TYPE_OPENED);
  RegisterEvent(DIOMIC_XEVENT_TYPE_CLOSED);
  RegisterEvent(DIOMIC_XEVENT_TYPE_SAMPLE);
  RegisterEvent(DIOMIC_XEVENT_TYPE_ERROR);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOMIC::~DIOMIC()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOMIC::~DIOMIC()
{
  End();

  DeRegisterEvent(DIOMIC_XEVENT_TYPE_OPENED);
  DeRegisterEvent(DIOMIC_XEVENT_TYPE_CLOSED);
  DeRegisterEvent(DIOMIC_XEVENT_TYPE_SAMPLE);
  DeRegisterEvent(DIOMIC_XEVENT_TYPE_ERROR);

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMIC::Ini()
* @brief      Ini
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMIC::Ini()
{
  if(!samplemutex)
    {
      samplemutex = GEN_XFACTORY.Create_Mutex();
      if(!samplemutex) return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMIC::End()
* @brief      End
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMIC::End()
{
  Stop();
  Close();

  ClearPendingPCM();

  if(samplemutex)
    {
      GEN_XFACTORY.Delete_Mutex(samplemutex);
      samplemutex = NULL;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOMICCONFIG* DIOMIC::GetConfig()
* @brief      Get config
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOMICCONFIG* DIOMIC::GetConfig()
{
  return config;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOMIC::SetConfig(DIOMICCONFIG* config)
* @brief      Set config
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOMIC::SetConfig(DIOMICCONFIG* config)
{
  this->config = config;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMIC::Open()
* @brief      Open
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMIC::Open()
{
  if(isopen) return true;
  if(!OpenDevice()) return false;

  isopen = true;
  PostMicEvent(DIOMIC_XEVENT_TYPE_OPENED);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMIC::Close()
* @brief      Close
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMIC::Close()
{
  if(!isopen) return true;
  if(iscapturing) Stop();

  if(!CloseDevice()) return false;

  isopen = false;
  PostMicEvent(DIOMIC_XEVENT_TYPE_CLOSED);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMIC::IsOpen()
* @brief      Is open
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMIC::IsOpen()
{
  return isopen;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMIC::Start()
* @brief      Start
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMIC::Start()
{
  if(iscapturing) return true;
  if(!isopen)
    {
      if(!Open()) return false;
    }

  #ifdef XTHREADCOLLECTED_ACTIVE
  if(!xthreadcapture)
    {
      xthreadcapture = CREATEXTHREAD(XTHREADGROUPID_SOUND, _L("DIOMIC::Capture"), ThreadCapture, this);
      if(!xthreadcapture)
        {
          SetLastError(1, _L("Could not create mic capture thread."));
          return false;
        }
    }

  // Disable the thread-loop Sleep; ThreadCapture waits only when the device has no packet.
  xthreadcapture->SetWaitYield(0);

  if(!xthreadcapture->Ini(true))
    {
      SetLastError(2, _L("Could not start mic capture thread."));
      return false;
    }

  if(!StartDevice())
    {
      xthreadcapture->End();
      DELETEXTHREAD(XTHREADGROUPID_SOUND, xthreadcapture);
      xthreadcapture = NULL;
      SetLastError(4, _L("Could not start mic device capture."));
      return false;
    }
  #else
  SetLastError(3, _L("XTHREADCOLLECTED is required for DIOMIC capture."));
  return false;
  #endif

  iscapturing = true;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMIC::Stop()
* @brief      Stop
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMIC::Stop()
{
  if(!iscapturing) return true;

  StopDevice();

  #ifdef XTHREADCOLLECTED_ACTIVE
  if(xthreadcapture)
    {
      xthreadcapture->End();
      DELETEXTHREAD(XTHREADGROUPID_SOUND, xthreadcapture);
      xthreadcapture = NULL;
    }
  #endif

  // Thread is gone — pull any residual WASAPI/ALSA packets still in the device ring.
  {
    DIOMICSAMPLE sample;
    for(int i=0; i<256; i++)
      {
        if(!CaptureOneSample(sample)) break;
        SetLastSample(sample);
      }
  }

  iscapturing = false;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOMIC::StartDevice()
* @brief      Start platform capture engine (override when needed).
* @ingroup    DATAIO
*
*---------------------------------------------------------------------------------------------------------------------*/
bool DIOMIC::StartDevice()
{
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOMIC::StopDevice()
* @brief      Stop platform capture engine (override when needed).
* @ingroup    DATAIO
*
*---------------------------------------------------------------------------------------------------------------------*/
bool DIOMIC::StopDevice()
{
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMIC::IsCapturing()
* @brief      Is capturing
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMIC::IsCapturing()
{
  return iscapturing;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMIC::GetLastSample(DIOMICSAMPLE& sample)
* @brief      Get last sample
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMIC::GetLastSample(DIOMICSAMPLE& sample)
{
  if(!samplemutex) return false;

  samplemutex->Lock();
  bool status = sample.CopyFrom(lastsample);
  samplemutex->UnLock();

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOMIC::TakePendingPCM(XBUFFER& out, XDWORD& samplerate, XDWORD& channels, XDWORD& nsamples)
* @brief      Drains queued capture PCM into out (empty if nothing pending).
* @ingroup    DATAIO
*
*---------------------------------------------------------------------------------------------------------------------*/
bool DIOMIC::TakePendingPCM(XBUFFER& out, XDWORD& samplerate, XDWORD& channels, XDWORD& nsamples)
{
  out.Delete();
  samplerate = 0;
  channels   = 0;
  nsamples   = 0;

  if(!samplemutex) return false;

  samplemutex->Lock();

  samplerate = pendingsamplerate;
  channels   = pendingchannels;
  nsamples   = pendingnsamples;

  if(pendingpcm.GetSize())
    {
      pendingpcm.CopyTo(out);
      pendingpcm.Delete();
      pendingnsamples = 0;
    }

  samplemutex->UnLock();
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOMIC::ClearPendingPCM()
* @brief      Drops any queued capture PCM.
* @ingroup    DATAIO
*
*---------------------------------------------------------------------------------------------------------------------*/
bool DIOMIC::ClearPendingPCM()
{
  if(samplemutex) samplemutex->Lock();

  pendingpcm.Delete();
  pendingsamplerate = 0;
  pendingchannels   = 0;
  pendingnsamples   = 0;

  if(samplemutex) samplemutex->UnLock();
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSTRING* DIOMIC::GetLastError()
* @brief      Get last error
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOMIC::GetLastError()
{
  return &lasterror;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOMIC::GetLastErrorCode()
* @brief      Get last error code
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOMIC::GetLastErrorCode()
{
  return lasterrorcode;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMIC::SetLastSample(DIOMICSAMPLE& sample)
* @brief      Set last sample
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMIC::SetLastSample(DIOMICSAMPLE& sample)
{
  if(!samplemutex) return false;

  samplemutex->Lock();
  samplesequence++;
  sample.SetSequence(samplesequence);
  lastsample.CopyFrom(sample);

  // Queue PCM for record consumers (GetLastSample alone drops buffers between UI ticks).
  if(sample.GetBuffer() && sample.GetBuffer()->GetSize() && sample.GetNSamples() &&
     sample.GetSampleRate() && sample.GetChannels())
    {
      const XDWORD addbytes = sample.GetBuffer()->GetSize();
      // Cap ~8s; if the UI stalls, drop oldest PCM (keep recent speech).
      const XDWORD ch = sample.GetChannels() ? sample.GetChannels() : 1u;
      const XDWORD bpsframe = ch * 2u;
      const XDWORD maxbytes = 48000u * bpsframe * 8u;
      if(bpsframe && pendingpcm.GetSize() + addbytes > maxbytes)
        {
          XDWORD drop = pendingpcm.GetSize() / 2u;
          drop -= drop % bpsframe;
          if(drop)
            {
              pendingpcm.Extract(NULL, 0, drop);
              XDWORD dropsamples = drop / bpsframe;
              if(pendingnsamples > dropsamples) pendingnsamples -= dropsamples;
                                       else pendingnsamples = 0;
            }
           else
            {
              pendingpcm.Delete();
              pendingnsamples = 0;
            }
        }

      pendingpcm.Add(sample.GetBuffer()->Get(), addbytes);
      pendingsamplerate = sample.GetSampleRate();
      pendingchannels   = sample.GetChannels();
      pendingnsamples  += sample.GetNSamples();
    }

  samplemutex->UnLock();

  // Do not PostMicEvent here: 100+ events/sec stalls capture under XPublisher.
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOMIC::SetLastError(XDWORD code, XCHAR* message)
* @brief      Set last error
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOMIC::SetLastError(XDWORD code, XCHAR* message)
{
  lasterrorcode = code;
  lasterror.Empty();
  if(message) lasterror = message;

  PostMicEvent(DIOMIC_XEVENT_TYPE_ERROR);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOMIC::PostMicEvent(XDWORD type)
* @brief      Post mic event
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOMIC::PostMicEvent(XDWORD type)
{
  DIOMIC_XEVENT xevent(this, type);
  xevent.SetMic(this);
  xevent.SetSample(&lastsample);
  xevent.SetErrorCode(lasterrorcode);
  xevent.GetErrorMessage()->Set(lasterror);
  PostEvent(&xevent);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOMIC::ThreadCapture(void* param)
* @brief      Thread capture
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOMIC::ThreadCapture(void* param)
{
  DIOMIC* mic = (DIOMIC*)param;
  if(!mic) return;

  // Drain every ready WASAPI/ALSA packet this tick (one packet/tick under-fills AAC).
  DIOMICSAMPLE sample;
  int          got = 0;
  while(mic->CaptureOneSample(sample))
    {
      mic->SetLastSample(sample);
      if(++got >= 128) break;
    }

  // Only sleep when the device had nothing — never sleep after a full drain.
  if(!got && mic->xthreadcapture) mic->xthreadcapture->Wait(1);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOMIC::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOMIC::Clean()
{
  config            = NULL;
  isopen            = false;
  iscapturing       = false;
  samplemutex       = NULL;
  samplesequence    = 0;
  pendingsamplerate = 0;
  pendingchannels   = 0;
  pendingnsamples   = 0;
  xthreadcapture    = NULL;
  lasterrorcode     = 0;
}


#endif
