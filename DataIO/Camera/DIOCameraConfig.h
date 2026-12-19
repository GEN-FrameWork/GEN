/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOCameraConfig.h
* 
* @class      DIOCAMERACONFIG
* @brief      Data Input/Output Camera configuration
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

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XBase.h"
#include "XString.h"

#include "DIOCameraFrame.h"



/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

enum DIOCAMERA_TYPE
{
  DIOCAMERA_TYPE_UNKNOWN                = 0 ,
  DIOCAMERA_TYPE_USB_WEB                    ,
  DIOCAMERA_TYPE_IP_MJPEG                   ,
  DIOCAMERA_TYPE_ANDROID                    ,
  DIOCAMERA_TYPE_RPI                        ,
};



/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

/**
* @brief      One native capture size reported by a camera device (unique WxH).
*             maxfps is optional (0 = unknown / not provided by the backend).
*/
class DIOCAMERARESOLUTION
{
  public:
                            DIOCAMERARESOLUTION           ();
                            DIOCAMERARESOLUTION           (XDWORD width, XDWORD height, XDWORD maxfps = 0);
    virtual                ~DIOCAMERARESOLUTION           ();

    XDWORD                  GetWidth                      () const;
    void                    SetWidth                      (XDWORD width);

    XDWORD                  GetHeight                     () const;
    void                    SetHeight                     (XDWORD height);

    XDWORD                  GetMaxFPS                     () const;
    void                    SetMaxFPS                     (XDWORD maxfps);

  private:

    void                    Clean                         ();

    XDWORD                  width;
    XDWORD                  height;
    XDWORD                  maxfps;
};


class DIOCAMERACONFIG
{
  public:
                            DIOCAMERACONFIG               ();
    virtual                ~DIOCAMERACONFIG               ();

    DIOCAMERA_TYPE          GetType                       ();
    void                    SetType                       (DIOCAMERA_TYPE type);

    XSTRING*                GetDeviceID                   ();
    XSTRING*                GetURI                        ();
    XSTRING*                GetUser                       ();
    XSTRING*                GetPassword                   ();

    XDWORD                  GetWidth                      ();
    void                    SetWidth                      (XDWORD width);

    XDWORD                  GetHeight                     ();
    void                    SetHeight                     (XDWORD height);

    XDWORD                  GetFPS                        ();
    void                    SetFPS                        (XDWORD fps);

    /**
    * @brief      Requested delivery format for CaptureOneFrame / GetLastFrame.
    *             Default RGB24 (preview, motion, ROI). MJPEG_COMPRESSED asks native
    *             JPEG passthrough when the backend can (V4L2 MJPEG, IP); otherwise
    *             backends keep RGB24 (Windows MF in v1).
    */
    DIOCAMERA_PIXELFORMAT   GetPixelFormat                ();
    void                    SetPixelFormat                (DIOCAMERA_PIXELFORMAT pixelformat);

  private:

    void                    Clean                         ();

    DIOCAMERA_TYPE          type;
    XSTRING                 deviceid;
    XSTRING                 uri;
    XSTRING                 user;
    XSTRING                 password;
    XDWORD                  width;
    XDWORD                  height;
    XDWORD                  fps;
    DIOCAMERA_PIXELFORMAT   pixelformat;
};



/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/





