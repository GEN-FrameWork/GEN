/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOCamera.cpp
* 
* @class      DIOCAMERA
* @brief      Data Input/Output Camera class (capture / receive)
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



#ifdef DIO_CAMERA_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XFactory.h"
#include "XThread.h"
#include "XThreadCollected.h"
#include "XTimer.h"

#include "DIOCamera_XEvent.h"
#include "DIOCamera.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCAMERA::DIOCAMERA()
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCAMERA::DIOCAMERA()
{
  Clean();

  RegisterEvent(DIOCAMERA_XEVENT_TYPE_OPENED);
  RegisterEvent(DIOCAMERA_XEVENT_TYPE_CLOSED);
  RegisterEvent(DIOCAMERA_XEVENT_TYPE_FRAME);
  RegisterEvent(DIOCAMERA_XEVENT_TYPE_ERROR);
  RegisterEvent(DIOCAMERA_XEVENT_TYPE_ACTIVATED);
  RegisterEvent(DIOCAMERA_XEVENT_TYPE_DEACTIVATED);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCAMERA::~DIOCAMERA()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCAMERA::~DIOCAMERA()
{
  End();

  DeRegisterEvent(DIOCAMERA_XEVENT_TYPE_OPENED);
  DeRegisterEvent(DIOCAMERA_XEVENT_TYPE_CLOSED);
  DeRegisterEvent(DIOCAMERA_XEVENT_TYPE_FRAME);
  DeRegisterEvent(DIOCAMERA_XEVENT_TYPE_ERROR);
  DeRegisterEvent(DIOCAMERA_XEVENT_TYPE_ACTIVATED);
  DeRegisterEvent(DIOCAMERA_XEVENT_TYPE_DEACTIVATED);

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCAMERA::Ini()
* @brief      Ini
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCAMERA::Ini()
{
  if(!framemutex)
    {
      framemutex = GEN_XFACTORY.Create_Mutex();
      if(!framemutex) return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCAMERA::End()
* @brief      End
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCAMERA::End()
{
  Deactivate();

  if(framemutex)
    {
      GEN_XFACTORY.Delete_Mutex(framemutex);
      framemutex = NULL;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCAMERACONFIG* DIOCAMERA::GetConfig()
* @brief      Get config
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCAMERACONFIG* DIOCAMERA::GetConfig()
{
  return config;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCAMERA::SetConfig(DIOCAMERACONFIG* config)
* @brief      Set config
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERA::SetConfig(DIOCAMERACONFIG* config)
{
  this->config = config;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCAMERA::Activate()
* @brief      Activate exclusive ownership and start capture
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCAMERA::Activate()
{
  if(isactive) return true;

  if(!LockExclusive()) return false;
  if(!Start())
    {
      UnlockExclusive();
      return false;
    }

  isactive = true;
  PostCameraEvent(DIOCAMERA_XEVENT_TYPE_ACTIVATED);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCAMERA::Deactivate()
* @brief      Deactivate capture and release exclusive lock
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCAMERA::Deactivate()
{
  if(!isactive && !isexclusivelocked && !iscapturing && !isopen) return true;

  Stop();
  UnlockExclusive();

  isactive = false;
  PostCameraEvent(DIOCAMERA_XEVENT_TYPE_DEACTIVATED);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCAMERA::IsActive()
* @brief      Is active
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCAMERA::IsActive()
{
  return isactive;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCAMERA::LockExclusive()
* @brief      Lock exclusive without starting capture
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCAMERA::LockExclusive()
{
  if(isexclusivelocked) return true;
  if(!Open()) return false;

  isexclusivelocked = true;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCAMERA::UnlockExclusive()
* @brief      Unlock exclusive
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCAMERA::UnlockExclusive()
{
  if(!isexclusivelocked && !isopen) return true;

  if(iscapturing) Stop();
  if(!Close()) return false;

  isexclusivelocked = false;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCAMERA::IsExclusiveLocked()
* @brief      Is exclusive locked
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCAMERA::IsExclusiveLocked()
{
  return isexclusivelocked;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCAMERA::Open()
* @brief      Open
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCAMERA::Open()
{
  if(isopen) return true;
  if(!OpenDevice()) return false;

  isopen = true;
  PostCameraEvent(DIOCAMERA_XEVENT_TYPE_OPENED);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCAMERA::Close()
* @brief      Close
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCAMERA::Close()
{
  if(!isopen) return true;
  if(iscapturing) Stop();

  if(!CloseDevice()) return false;

  isopen            = false;
  isexclusivelocked = false;
  PostCameraEvent(DIOCAMERA_XEVENT_TYPE_CLOSED);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCAMERA::IsOpen()
* @brief      Is open
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCAMERA::IsOpen()
{
  return isopen;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCAMERA::Start()
* @brief      Start
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCAMERA::Start()
{
  if(iscapturing) return true;
  if(!isopen)
    {
      if(!LockExclusive()) return false;
    }

  #ifdef XTHREADCOLLECTED_ACTIVE
  if(!xthreadcapture)
    {
      xthreadcapture = CREATEXTHREAD(XTHREADGROUPID_VIDEO, _L("DIOCAMERA::Capture"), ThreadCapture, this);
      if(!xthreadcapture)
        {
          SetLastError(1, _L("Could not create camera capture thread."));
          return false;
        }
    }

  if(!xthreadcapture->Ini(true))
    {
      SetLastError(2, _L("Could not start camera capture thread."));
      return false;
    }
  #else
  SetLastError(3, _L("XTHREADCOLLECTED is required for DIOCAMERA capture."));
  return false;
  #endif

  iscapturing = true;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCAMERA::Stop()
* @brief      Stop
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCAMERA::Stop()
{
  if(!iscapturing) return true;

  #ifdef XTHREADCOLLECTED_ACTIVE
  if(xthreadcapture)
    {
      xthreadcapture->End();
      DELETEXTHREAD(XTHREADGROUPID_VIDEO, xthreadcapture);
      xthreadcapture = NULL;
    }
  #endif

  iscapturing = false;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCAMERA::IsCapturing()
* @brief      Is capturing
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCAMERA::IsCapturing()
{
  return iscapturing;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCAMERA::GetLastFrame(DIOCAMERAFRAME& frame)
* @brief      Get last frame
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCAMERA::GetLastFrame(DIOCAMERAFRAME& frame)
{
  if(!framemutex) return false;

  framemutex->Lock();
  bool status = frame.CopyFrom(lastframe);
  framemutex->UnLock();

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCAMERA::GetNativeResolutions(XVECTOR<DIOCAMERARESOLUTION*>& resolutions)
* @brief      Default: no enumeration (platform backends override).
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCAMERA::GetNativeResolutions(XVECTOR<DIOCAMERARESOLUTION*>& resolutions)
{
  resolutions.DeleteContents();
  resolutions.DeleteAll();
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSTRING* DIOCAMERA::GetLastError()
* @brief      Get last error
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOCAMERA::GetLastError()
{
  return &lasterror;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCAMERA::GetLastErrorCode()
* @brief      Get last error code
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCAMERA::GetLastErrorCode()
{
  return lasterrorcode;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCAMERA::SetLastFrame(DIOCAMERAFRAME& frame)
* @brief      Set last frame
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCAMERA::SetLastFrame(DIOCAMERAFRAME& frame)
{
  if(!framemutex) return false;

  framemutex->Lock();
  framesequence++;
  frame.SetSequence(framesequence);
  lastframe.CopyFrom(frame);
  framemutex->UnLock();

  PostCameraEvent(DIOCAMERA_XEVENT_TYPE_FRAME);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCAMERA::SetLastError(XDWORD code, XCHAR* message)
* @brief      Set last error
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERA::SetLastError(XDWORD code, XCHAR* message)
{
  lasterrorcode = code;
  lasterror.Empty();
  if(message) lasterror = message;

  PostCameraEvent(DIOCAMERA_XEVENT_TYPE_ERROR);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCAMERA::PostCameraEvent(XDWORD type)
* @brief      Post camera event
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERA::PostCameraEvent(XDWORD type)
{
  DIOCAMERA_XEVENT xevent(this, type);
  xevent.SetCamera(this);
  xevent.SetFrame(&lastframe);
  xevent.SetErrorCode(lasterrorcode);
  xevent.GetErrorMessage()->Set(lasterror);
  PostEvent(&xevent);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCAMERA::ThreadCapture(void* param)
* @brief      Thread capture
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERA::ThreadCapture(void* param)
{
  DIOCAMERA* camera = (DIOCAMERA*)param;
  if(!camera) return;

  DIOCAMERAFRAME frame;
  if(camera->CaptureOneFrame(frame))
    {
      if(!frame.GetTimestamp())
        {
          XTIMER* xtimer = GEN_XFACTORY.CreateTimer();
          if(xtimer)
            {
              frame.SetTimestamp(xtimer->GetMeasureMilliSeconds());
              GEN_XFACTORY.DeleteTimer(xtimer);
            }
        }

      camera->SetLastFrame(frame);
    }

  if(camera->xthreadcapture) camera->xthreadcapture->Wait(1);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCAMERA::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERA::Clean()
{
  config            = NULL;
  isopen            = false;
  iscapturing       = false;
  isactive          = false;
  isexclusivelocked = false;
  framemutex        = NULL;
  framesequence     = 0;
  xthreadcapture    = NULL;
  lasterrorcode     = 0;
}


#endif
