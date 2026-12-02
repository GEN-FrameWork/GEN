/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOLINUXCameraLibCamera.cpp
* 
* @class      DIOLINUXCAMERALIBCAMERA
* @brief      LINUX Data Input/Output Camera LibCamera class (Raspberry Pi CSI)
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



#ifdef DIO_CAMERA_ACTIVE
#ifdef DIO_CAMERA_RPI_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOLINUXCameraLibCamera.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOLINUXCAMERALIBCAMERA::DIOLINUXCAMERALIBCAMERA()
* @brief      Constructor of class
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXCAMERALIBCAMERA::DIOLINUXCAMERALIBCAMERA()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOLINUXCAMERALIBCAMERA::~DIOLINUXCAMERALIBCAMERA()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXCAMERALIBCAMERA::~DIOLINUXCAMERALIBCAMERA()
{
  End();
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXCAMERALIBCAMERA::OpenDevice()
* @brief      Open device (libcamera stub)
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXCAMERALIBCAMERA::OpenDevice()
{
  if(!config) return false;

  width  = config->GetWidth()  ? config->GetWidth()  : 640;
  height = config->GetHeight() ? config->GetHeight() : 480;

  // Exclusive CSI acquire will be implemented against libcamera Camera::acquire().
  // Until linked, fail clearly so Activate/LockExclusive cannot silently succeed.
  SetLastError(1, _L("DIOLINUXCAMERALIBCAMERA: libcamera backend not linked yet."));
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXCAMERALIBCAMERA::CloseDevice()
* @brief      Close device
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXCAMERALIBCAMERA::CloseDevice()
{
  camera    = NULL;
  allocator = NULL;
  stream    = NULL;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXCAMERALIBCAMERA::CaptureOneFrame(DIOCAMERAFRAME& frame)
* @brief      Capture one frame
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXCAMERALIBCAMERA::CaptureOneFrame(DIOCAMERAFRAME& frame)
{
  (void)frame;
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOLINUXCAMERALIBCAMERA::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXCAMERALIBCAMERA::Clean()
{
  camera    = NULL;
  allocator = NULL;
  stream    = NULL;
  width     = 0;
  height    = 0;
}


#endif
#endif
