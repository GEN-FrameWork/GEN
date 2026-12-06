/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOCamera_XEvent.h
* 
* @class      DIOCAMERA_XEVENT
* @brief      Data Input/Output Camera extended event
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

#pragma once

#ifdef DIO_CAMERA_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XEvent.h"
#include "XString.h"



/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

enum DIOCAMERA_XEVENT_TYPE
{
  DIOCAMERA_XEVENT_TYPE_UNKNOWN                 = XEVENT_TYPE_CAMERA  ,
  DIOCAMERA_XEVENT_TYPE_OPENED                                        ,
  DIOCAMERA_XEVENT_TYPE_CLOSED                                        ,
  DIOCAMERA_XEVENT_TYPE_ACTIVATED                                     ,
  DIOCAMERA_XEVENT_TYPE_DEACTIVATED                                   ,
  DIOCAMERA_XEVENT_TYPE_FRAME                                         ,
  DIOCAMERA_XEVENT_TYPE_ERROR                                         ,
  #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
  DIOCAMERA_XEVENT_TYPE_MOTION                                        ,
  #endif
};



/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class DIOCAMERA;
class DIOCAMERAFRAME;

class DIOCAMERA_XEVENT : public XEVENT
{
  public:
                        DIOCAMERA_XEVENT              (XSUBJECT* subject, XDWORD type = DIOCAMERA_XEVENT_TYPE_UNKNOWN, XDWORD family = XEVENT_TYPE_CAMERA);
    virtual            ~DIOCAMERA_XEVENT              ();

    DIOCAMERA*          GetCamera                     ();
    void                SetCamera                     (DIOCAMERA* camera);

    DIOCAMERAFRAME*     GetFrame                      ();
    void                SetFrame                      (DIOCAMERAFRAME* frame);

    XDWORD              GetErrorCode                  ();
    void                SetErrorCode                  (XDWORD code);

    XSTRING*            GetErrorMessage               ();

    #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
    float               GetMotionScore                ();
    void                SetMotionScore                (float score);
    #endif

  private:

    void                Clean                         ();

    DIOCAMERA*          camera;
    DIOCAMERAFRAME*     frame;
    XDWORD              errorcode;
    XSTRING             errormessage;
    #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
    float               motionscore;
    #endif
};



/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/





#endif
