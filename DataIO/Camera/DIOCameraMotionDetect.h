/**-------------------------------------------------------------------------------------------------------------------
*
* @file       DIOCameraMotionDetect.h
*
* @class      DIOCAMERAMOTIONDETECT
* @brief      Low-cost motion detector for DIOCAMERA frames (decoupled from capture)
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

#if defined(DIO_CAMERA_ACTIVE) && defined(DIO_CAMERA_MOTIONDETECT_ACTIVE)

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XSubject.h"
#include "XBuffer.h"

#include "DIOCameraFrame.h"



/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define DIOCAMERAMOTIONDETECT_DEFAULT_INTERVAL_MS       250
#define DIOCAMERAMOTIONDETECT_DEFAULT_DOWNSCALE_WIDTH   160
#define DIOCAMERAMOTIONDETECT_DEFAULT_SENSITIVITY       40
#define DIOCAMERAMOTIONDETECT_DEFAULT_MIN_CHANGED       0.02f
#define DIOCAMERAMOTIONDETECT_DEFAULT_COOLDOWN_MS       5000
#define DIOCAMERAMOTIONDETECT_DEFAULT_STARTUP_IGNORE_MS 5000
#define DIOCAMERAMOTIONDETECT_DEFAULT_MIN_CONSECUTIVE   1



/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class XTIMER;

/**
* @brief Optional analyzer: app feeds RGB24 frames via ProcessFrame (never runs inside CaptureOneFrame).
*        MJPEG_COMPRESSED frames are rejected (return false).
*        Downscales + grayscale differencing; posts DIOCAMERA_XEVENT_TYPE_MOTION when triggered.
*/
class DIOCAMERAMOTIONDETECT : public XSUBJECT
{
  public:
                            DIOCAMERAMOTIONDETECT         ();
    virtual                ~DIOCAMERAMOTIONDETECT         ();

    bool                    SetEnabled                    (bool enabled);
    bool                    GetEnabled                    () const;

    void                    SetAnalysisIntervalMs         (XDWORD ms);
    XDWORD                  GetAnalysisIntervalMs         () const;

    void                    SetDownscaleMaxWidth          (XDWORD width);
    XDWORD                  GetDownscaleMaxWidth          () const;

    void                    SetSensitivity                (XBYTE sensitivity);
    XBYTE                   GetSensitivity                () const;

    void                    SetMinChangedRatio            (float ratio);
    float                   GetMinChangedRatio            () const;

    void                    SetCooldownMs                 (XDWORD ms);
    XDWORD                  GetCooldownMs                 () const;

    /**
    * @brief Ignore motion for this many ms after SetEnabled(true) (camera AF settle).
    */
    void                    SetStartupIgnoreMs            (XDWORD ms);
    XDWORD                  GetStartupIgnoreMs            () const;

    void                    SetMinConsecutive             (XDWORD count);
    XDWORD                  GetMinConsecutive             () const;

    /**
    * @brief Analyze @p frame when enabled and the analysis interval elapsed.
    * @return true if a motion event was fired on this call.
    */
    bool                    ProcessFrame                  (DIOCAMERAFRAME& frame);

    float                   GetLastMotionScore            () const;
    bool                    GetLastMotionTriggered        () const;

    /** Clears reference frame / consecutive counters (e.g. when re-entering surveillance). */
    void                    Reset                         ();

  private:

    void                    Clean                         ();
    bool                    EnsureTimer                   ();
    XBYTE                   PixelThresholdFromSensitivity () const;
    bool                    BuildGrayDownscale            (DIOCAMERAFRAME& frame, XBUFFER& outgray, XDWORD& outw, XDWORD& outh);
    void                    PostMotionEvent               (float score, DIOCAMERAFRAME* frame);

    bool                    enabled;
    XDWORD                  analysis_interval_ms;
    XDWORD                  downscale_max_width;
    XBYTE                   sensitivity;
    float                   min_changed_ratio;
    XDWORD                  cooldown_ms;
    XDWORD                  startup_ignore_ms;
    XDWORD                  min_consecutive;

    XTIMER*                 timer;
    XQWORD                  last_analysis_ms;
    XQWORD                  last_trigger_ms;
    XQWORD                  enabled_since_ms;
    bool                    has_last_analysis;
    bool                    has_last_trigger;
    bool                    has_enabled_since;

    XBUFFER                 prev_gray;
    XDWORD                  prev_w;
    XDWORD                  prev_h;
    bool                    has_prev;

    XDWORD                  consecutive_hits;
    float                   last_score;
    bool                    last_triggered;
};



/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/




#endif
