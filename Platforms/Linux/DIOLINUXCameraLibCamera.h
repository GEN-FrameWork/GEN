/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOLINUXCameraLibCamera.h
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

#pragma once

#ifdef DIO_CAMERA_ACTIVE
#ifdef DIO_CAMERA_RPI_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOCamera.h"



/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/



/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class DIOLINUXCAMERALIBCAMERA : public DIOCAMERA
{
  public:
                            DIOLINUXCAMERALIBCAMERA       ();
    virtual                ~DIOLINUXCAMERALIBCAMERA       ();

  protected:

    virtual bool            OpenDevice                    ();
    virtual bool            CloseDevice                   ();
    virtual bool            CaptureOneFrame               (DIOCAMERAFRAME& frame);

  private:

    void                    Clean                         ();

    void*                   camera;
    void*                   allocator;
    void*                   stream;
    XDWORD                  width;
    XDWORD                  height;
};



/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/





#endif
#endif
