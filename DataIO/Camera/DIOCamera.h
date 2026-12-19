/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOCamera.h
* 
* @class      DIOCAMERA
* @brief      Data Input/Output Camera class (capture / receive)
* @ingroup    DATAIO
*
* Hierarchy (USB): DIOCAMERA -> DIOCAMERAUSB -> DIOLINUXCAMERAV4L2 (Linux) / DIOWINDOWSCAMERAMF (Windows).
* Activate/Deactivate: exclusive local device ownership; IP is session-only; enum does not lock.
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

#include "XSubject.h"
#include "XString.h"
#include "XVector.h"

#include "DIOCameraConfig.h"
#include "DIOCameraFrame.h"



/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/



/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class XMUTEX;
class XTHREADCOLLECTED;
class DIOCAMERACONFIG;

class DIOCAMERA : public XSUBJECT
{
  public:
                            DIOCAMERA                     ();
    virtual                ~DIOCAMERA                     ();

    virtual bool            Ini                           ();
    virtual bool            End                           ();

    DIOCAMERACONFIG*        GetConfig                     ();
    void                    SetConfig                     (DIOCAMERACONFIG* config);

    virtual bool            Activate                      ();
    virtual bool            Deactivate                    ();
    virtual bool            IsActive                      ();

    virtual bool            LockExclusive                 ();
    virtual bool            UnlockExclusive               ();
    virtual bool            IsExclusiveLocked             ();

    virtual bool            Open                          ();
    virtual bool            Close                         ();
    virtual bool            IsOpen                        ();

    virtual bool            Start                         ();
    virtual bool            Stop                          ();
    virtual bool            IsCapturing                   ();

    virtual bool            GetLastFrame                  (DIOCAMERAFRAME& frame);

    /**
    * @brief      Fills @p resolutions with unique native WxH modes for this camera.
    *             Clears/deletes any previous entries in @p resolutions first.
    *             Requires an open device for backends that probe via the active handle.
    *             Returns false when the backend cannot enumerate (caller may use presets).
    */
    virtual bool            GetNativeResolutions          (XVECTOR<DIOCAMERARESOLUTION*>& resolutions);

    XSTRING*                GetLastError                  ();
    XDWORD                  GetLastErrorCode              ();

    /**
    * @brief      Enables/disables capture clipping (ROI). When enabled, `GetLastFrame()` returns only
    *             that cropped rectangle (RGB24 path only; ignored for MJPEG_COMPRESSED frames).
    *
    *             Coordinates are expressed in *raw camera frame pixels* (before UI rotation).
    */
    void                    SetCaptureClippingEnabled    (bool enabled);
    bool                    GetCaptureClippingEnabled    () const;

    /**
    * @brief      Sets clipping rectangle in raw camera frame coordinates.
    * @param[in]  x         Left pixel (0..frame_w-1)
    * @param[in]  y         Top pixel  (0..frame_h-1)
    * @param[in]  width     ROI width  (>0)
    * @param[in]  height    ROI height (>0)
    */
    void                    SetCaptureClippingRect       (XDWORD x, XDWORD y, XDWORD width, XDWORD height);
    void                    GetCaptureClippingRect       (XDWORD* x, XDWORD* y, XDWORD* width, XDWORD* height) const;

  protected:

    virtual bool            OpenDevice                    () = 0;
    virtual bool            CloseDevice                   () = 0;
    virtual bool            CaptureOneFrame               (DIOCAMERAFRAME& frame) = 0;

    bool                    SetLastFrame                  (DIOCAMERAFRAME& frame);
    void                    SetLastError                  (XDWORD code, XCHAR* message);
    void                    PostCameraEvent               (XDWORD type);

    static void             ThreadCapture                 (void* param);

    DIOCAMERACONFIG*        config;
    bool                    isopen;
    bool                    iscapturing;
    bool                    isactive;
    bool                    isexclusivelocked;

    DIOCAMERAFRAME          lastframe;
    XMUTEX*                 framemutex;
    XQWORD                  framesequence;

    XTHREADCOLLECTED*       xthreadcapture;

    XSTRING                 lasterror;
    XDWORD                  lasterrorcode;

  private:

    void                    Clean                         ();

    bool                    capture_clipping_enabled;
    XDWORD                  capture_clipping_x;
    XDWORD                  capture_clipping_y;
    XDWORD                  capture_clipping_w;
    XDWORD                  capture_clipping_h;
};



/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/





#endif
