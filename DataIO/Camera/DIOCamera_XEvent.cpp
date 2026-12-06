/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOCamera_XEvent.cpp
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

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"



#ifdef DIO_CAMERA_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOCamera_XEvent.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCAMERA_XEVENT::DIOCAMERA_XEVENT(XSUBJECT* subject, XDWORD type, XDWORD family)
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCAMERA_XEVENT::DIOCAMERA_XEVENT(XSUBJECT* subject, XDWORD type, XDWORD family) : XEVENT(subject, type, family)
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCAMERA_XEVENT::~DIOCAMERA_XEVENT()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCAMERA_XEVENT::~DIOCAMERA_XEVENT()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCAMERA* DIOCAMERA_XEVENT::GetCamera()
* @brief      Get camera
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCAMERA* DIOCAMERA_XEVENT::GetCamera()
{
  return camera;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCAMERA_XEVENT::SetCamera(DIOCAMERA* camera)
* @brief      Set camera
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERA_XEVENT::SetCamera(DIOCAMERA* camera)
{
  this->camera = camera;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCAMERAFRAME* DIOCAMERA_XEVENT::GetFrame()
* @brief      Get frame
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCAMERAFRAME* DIOCAMERA_XEVENT::GetFrame()
{
  return frame;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCAMERA_XEVENT::SetFrame(DIOCAMERAFRAME* frame)
* @brief      Set frame
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERA_XEVENT::SetFrame(DIOCAMERAFRAME* frame)
{
  this->frame = frame;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCAMERA_XEVENT::GetErrorCode()
* @brief      Get error code
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCAMERA_XEVENT::GetErrorCode()
{
  return errorcode;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCAMERA_XEVENT::SetErrorCode(XDWORD code)
* @brief      Set error code
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERA_XEVENT::SetErrorCode(XDWORD code)
{
  errorcode = code;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSTRING* DIOCAMERA_XEVENT::GetErrorMessage()
* @brief      Get error message
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOCAMERA_XEVENT::GetErrorMessage()
{
  return &errormessage;
}


#ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         float DIOCAMERA_XEVENT::GetMotionScore()
* @brief      Get motion score (0..1) for MOTION events
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
float DIOCAMERA_XEVENT::GetMotionScore()
{
  return motionscore;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCAMERA_XEVENT::SetMotionScore(float score)
* @brief      Set motion score (0..1) for MOTION events
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERA_XEVENT::SetMotionScore(float score)
{
  motionscore = score;
}

#endif


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCAMERA_XEVENT::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERA_XEVENT::Clean()
{
  camera      = NULL;
  frame       = NULL;
  errorcode   = 0;
  #ifdef DIO_CAMERA_MOTIONDETECT_ACTIVE
  motionscore = 0.0f;
  #endif
}


#endif
