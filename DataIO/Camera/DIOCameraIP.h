/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOCameraIP.h
* 
* @class      DIOCAMERAIP
* @brief      Data Input/Output Camera IP MJPEG class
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
#ifdef DIO_CAMERA_IP_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOCamera.h"

#ifdef THIRDPARTYLIBRARIES_JPEGLIB_ACTIVE
extern "C" {
#include "jpeglib.h"
}
#endif



/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/



/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class DIOSTREAM;

class DIOCAMERAIP : public DIOCAMERA
{
  public:
                            DIOCAMERAIP                   ();
    virtual                ~DIOCAMERAIP                   ();

  protected:

    virtual bool            OpenDevice                    ();
    virtual bool            CloseDevice                   ();
    virtual bool            CaptureOneFrame               (DIOCAMERAFRAME& frame);

  private:

    bool                    ReadUntil                     (XBUFFER& out, XBYTE* marker, XDWORD markersize, XDWORD maxbytes);
    bool                    DecodeJPEGToRGB24             (XBUFFER& jpeg, DIOCAMERAFRAME& frame);


#ifdef THIRDPARTYLIBRARIES_JPEGLIB_ACTIVE
    static void DIOCAMERAIP_JPEG_error_exit(j_common_ptr cinfo);
#endif

    void                    Clean                         ();

    DIOSTREAM*              stream;
    XBUFFER                 readcache;
};



/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/





#endif
#endif
