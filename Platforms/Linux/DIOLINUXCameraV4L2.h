/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOLINUXCameraV4L2.h
* 
* @class      DIOLINUXCAMERAV4L2
* @brief      LINUX Data Input/Output Camera V4L2 class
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
#ifdef DIO_CAMERA_USB_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOCameraUSB.h"

#ifdef THIRDPARTYLIBRARIES_JPEGLIB_ACTIVE
extern "C" {
#include "jpeglib.h"
}
#endif



/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/



/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class DIOLINUXCAMERAV4L2 : public DIOCAMERAUSB
{
  public:
                            DIOLINUXCAMERAV4L2            ();
    virtual                ~DIOLINUXCAMERAV4L2            ();

    virtual bool            GetNativeResolutions          (XVECTOR<DIOCAMERARESOLUTION*>& resolutions);

  protected:

    virtual bool            OpenDevice                    ();
    virtual bool            CloseDevice                   ();
    virtual bool            CaptureOneFrame               (DIOCAMERAFRAME& frame);

  private:

    bool                    InitBuffers                   ();
    bool                    FreeBuffers                   ();
    bool                    FormatHasSize                 (XDWORD fourcc, XDWORD w, XDWORD h);
    bool                    FormatIsAvailable             (XDWORD fourcc);
    bool                    ApplyFormat                   (XDWORD fourcc, XDWORD w, XDWORD h);
    bool                    NegotiateFormat               ();
    bool                    StartStreaming                ();
    bool                    StopStreaming                 ();
    bool                    ReleaseCaptureQueue           ();
    bool                    ProbeFirstFrame               (int timeout_ms);
    bool                    EnsureStreamingFrames         ();
    bool                    SetCaptureFPS                 (XDWORD fps);
    bool                    YUY2ToRGB24                   (XBYTE* src, XDWORD width, XDWORD height, XDWORD bytesperline, XBUFFER& dst);
    bool                    MJPEGToRGB24                  (XBYTE* src, XDWORD size, DIOCAMERAFRAME& frame);


#ifdef THIRDPARTYLIBRARIES_JPEGLIB_ACTIVE
    static void DIOLINUXCAMERAV4L2_JPEG_error_exit(j_common_ptr cinfo);
#endif

    void                    Clean                         ();

    int                     fd;
    void**                  buffers;
    XDWORD*                 bufferlengths;
    XDWORD                  nbuffers;
    XDWORD                  width;
    XDWORD                  height;
    XDWORD                  pixelformat;
    XDWORD                  bytesperline;
};



/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/





#endif
#endif
