/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOCameraMotionDetect.cpp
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

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"


#if defined(DIO_CAMERA_ACTIVE) && defined(DIO_CAMERA_MOTIONDETECT_ACTIVE)

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XFactory.h"
#include "XTimer.h"

#include "DIOCamera_XEvent.h"
#include "DIOCameraMotionDetect.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOCAMERAMOTIONDETECT::DIOCAMERAMOTIONDETECT()
* @brief      Constructor of class
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOCAMERAMOTIONDETECT::DIOCAMERAMOTIONDETECT()
{
  Clean();

  RegisterEvent(DIOCAMERA_XEVENT_TYPE_MOTION);

  EnsureTimer();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOCAMERAMOTIONDETECT::~DIOCAMERAMOTIONDETECT()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOCAMERAMOTIONDETECT::~DIOCAMERAMOTIONDETECT()
{
  DeRegisterEvent(DIOCAMERA_XEVENT_TYPE_MOTION);

  if(timer)
    {
      GEN_XFACTORY.DeleteTimer(timer);
      timer = NULL;
    }

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCAMERAMOTIONDETECT::SetEnabled(bool enabled)
* @brief      Enable or disable analysis (no-op ProcessFrame when false)
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCAMERAMOTIONDETECT::SetEnabled(bool enabled)
{
  this->enabled = enabled;
  if(!enabled)
    {
      consecutive_hits   = 0;
      last_triggered     = false;
      enabled_since_ms   = 0;
      has_enabled_since  = false;
    }
   else
    {
      // Drop previous reference; AF settle window rebuilds the background.
      prev_gray.Empty();
      prev_w             = 0;
      prev_h             = 0;
      has_prev           = false;
      consecutive_hits   = 0;
      last_score         = 0.0f;
      last_triggered     = false;
      last_analysis_ms   = 0;
      has_last_analysis  = false;
      enabled_since_ms   = 0;
      has_enabled_since  = false;
      if(EnsureTimer())
        {
          enabled_since_ms  = timer->GetMeasureMilliSeconds();
          has_enabled_since = true;
        }
    }
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCAMERAMOTIONDETECT::GetEnabled() const
* @brief      Get enabled
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCAMERAMOTIONDETECT::GetEnabled() const
{
  return enabled;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOCAMERAMOTIONDETECT::SetAnalysisIntervalMs(XDWORD ms)
* @brief      Minimum wall time between analyses (0 = every ProcessFrame)
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERAMOTIONDETECT::SetAnalysisIntervalMs(XDWORD ms)
{
  analysis_interval_ms = ms;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @brief      GEN function
* @fn         XDWORD DIOCAMERAMOTIONDETECT::GetAnalysisIntervalMs() const
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCAMERAMOTIONDETECT::GetAnalysisIntervalMs() const
{
  return analysis_interval_ms;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @brief      GEN function
* @fn         void DIOCAMERAMOTIONDETECT::SetDownscaleMaxWidth(XDWORD width)
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERAMOTIONDETECT::SetDownscaleMaxWidth(XDWORD width)
{
  if(width < 16)  width = 16;
  if(width > 640) width = 640;
  if(width != downscale_max_width)
    {
      downscale_max_width = width;
      Reset();
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @brief      GEN function
* @fn         XDWORD DIOCAMERAMOTIONDETECT::GetDownscaleMaxWidth() const
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCAMERAMOTIONDETECT::GetDownscaleMaxWidth() const
{
  return downscale_max_width;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOCAMERAMOTIONDETECT::SetSensitivity(XBYTE sensitivity)
* @brief      0 = least sensitive (higher pixel threshold), 100 = most sensitive
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERAMOTIONDETECT::SetSensitivity(XBYTE sensitivity)
{
  if(sensitivity > 100) sensitivity = 100;
  this->sensitivity = sensitivity;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @brief      GEN function
* @fn         XBYTE DIOCAMERAMOTIONDETECT::GetSensitivity() const
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
XBYTE DIOCAMERAMOTIONDETECT::GetSensitivity() const
{
  return sensitivity;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOCAMERAMOTIONDETECT::SetMinChangedRatio(float ratio)
* @brief      Fraction of downscaled pixels that must exceed the threshold (0..1)
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERAMOTIONDETECT::SetMinChangedRatio(float ratio)
{
  if(ratio < 0.0f) ratio = 0.0f;
  if(ratio > 1.0f) ratio = 1.0f;
  min_changed_ratio = ratio;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @brief      GEN function
* @fn         float DIOCAMERAMOTIONDETECT::GetMinChangedRatio() const
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
float DIOCAMERAMOTIONDETECT::GetMinChangedRatio() const
{
  return min_changed_ratio;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @brief      GEN function
* @fn         void DIOCAMERAMOTIONDETECT::SetCooldownMs(XDWORD ms)
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERAMOTIONDETECT::SetCooldownMs(XDWORD ms)
{
  cooldown_ms = ms;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @brief      GEN function
* @fn         XDWORD DIOCAMERAMOTIONDETECT::GetCooldownMs() const
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCAMERAMOTIONDETECT::GetCooldownMs() const
{
  return cooldown_ms;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOCAMERAMOTIONDETECT::SetStartupIgnoreMs(XDWORD ms)
* @brief      Ignore motion for @p ms after enabling (autofocus / exposure settle)
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERAMOTIONDETECT::SetStartupIgnoreMs(XDWORD ms)
{
  startup_ignore_ms = ms;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @brief      GEN function
* @fn         XDWORD DIOCAMERAMOTIONDETECT::GetStartupIgnoreMs() const
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCAMERAMOTIONDETECT::GetStartupIgnoreMs() const
{
  return startup_ignore_ms;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @brief      GEN function
* @fn         void DIOCAMERAMOTIONDETECT::SetMinConsecutive(XDWORD count)
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERAMOTIONDETECT::SetMinConsecutive(XDWORD count)
{
  if(!count) count = 1;
  min_consecutive = count;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @brief      GEN function
* @fn         XDWORD DIOCAMERAMOTIONDETECT::GetMinConsecutive() const
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCAMERAMOTIONDETECT::GetMinConsecutive() const
{
  return min_consecutive;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCAMERAMOTIONDETECT::ProcessFrame(DIOCAMERAFRAME& frame)
* @brief      Analyze one RGB24 frame; return true if MOTION was posted
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCAMERAMOTIONDETECT::ProcessFrame(DIOCAMERAFRAME& frame)
{
  last_triggered = false;

  if(!enabled) return false;
  if(!EnsureTimer()) return false;

  if(frame.GetPixelFormat() != DIOCAMERA_PIXELFORMAT_RGB24) return false;
  if(!frame.GetWidth() || !frame.GetHeight()) return false;
  if(!frame.GetBuffer() || !frame.GetBuffer()->GetSize() || !frame.GetBuffer()->Get()) return false;

  const XQWORD now = timer->GetMeasureMilliSeconds();

  if(analysis_interval_ms && has_last_analysis &&
     (now - last_analysis_ms) < (XQWORD)analysis_interval_ms)
    {
      return false;
    }

  last_analysis_ms  = now;
  has_last_analysis = true;

  XBUFFER gray;
  XDWORD  gw = 0;
  XDWORD  gh = 0;
  if(!BuildGrayDownscale(frame, gray, gw, gh)) return false;
  if(!gw || !gh || gray.GetSize() != (gw * gh)) return false;

  XBYTE* cur = gray.Get();
  if(!cur) return false;

  // During startup ignore, only refresh the reference (AF / exposure settle).
  if(startup_ignore_ms && has_enabled_since &&
     (now - enabled_since_ms) < (XQWORD)startup_ignore_ms)
    {
      prev_gray.Empty();
      prev_gray.Add(cur, gw * gh);
      prev_w           = gw;
      prev_h           = gh;
      has_prev         = true;
      consecutive_hits = 0;
      last_score       = 0.0f;
      return false;
    }

  if(!has_prev || prev_w != gw || prev_h != gh || prev_gray.GetSize() != gray.GetSize())
    {
      prev_gray.Empty();
      prev_gray.Add(cur, gray.GetSize());
      prev_w   = gw;
      prev_h   = gh;
      has_prev = true;
      consecutive_hits = 0;
      last_score = 0.0f;
      return false;
    }

  XBYTE* prev = prev_gray.Get();
  if(!prev) return false;

  const XBYTE  thresh = PixelThresholdFromSensitivity();
  const XDWORD total  = gw * gh;
  XDWORD       changed = 0;

  for(XDWORD i = 0; i < total; i++)
    {
      const int d = (int)cur[i] - (int)prev[i];
      const int a = (d < 0) ? -d : d;
      if(a >= (int)thresh) changed++;
    }

  last_score = (total > 0) ? ((float)changed / (float)total) : 0.0f;

  // Update reference every analysis so slow lighting drifts do not stick as "motion".
  prev_gray.Empty();
  prev_gray.Add(cur, total);

  const bool candidate = (last_score >= min_changed_ratio);
  if(candidate) consecutive_hits++;
   else          consecutive_hits = 0;

  if(consecutive_hits < min_consecutive) return false;

  if(cooldown_ms && has_last_trigger &&
     (now - last_trigger_ms) < (XQWORD)cooldown_ms)
    {
      return false;
    }

  consecutive_hits = 0;
  last_trigger_ms  = now;
  has_last_trigger = true;
  last_triggered   = true;

  PostMotionEvent(last_score, &frame);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @brief      GEN function
* @fn         float DIOCAMERAMOTIONDETECT::GetLastMotionScore() const
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
float DIOCAMERAMOTIONDETECT::GetLastMotionScore() const
{
  return last_score;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @brief      GEN function
* @fn         bool DIOCAMERAMOTIONDETECT::GetLastMotionTriggered() const
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCAMERAMOTIONDETECT::GetLastMotionTriggered() const
{
  return last_triggered;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOCAMERAMOTIONDETECT::Reset()
* @brief      Clear reference frame and trigger state
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERAMOTIONDETECT::Reset()
{
  prev_gray.Empty();
  prev_w           = 0;
  prev_h           = 0;
  has_prev         = false;
  consecutive_hits = 0;
  last_score       = 0.0f;
  last_triggered   = false;
  last_analysis_ms  = 0;
  has_last_analysis = false;
  // Keep last_trigger_ms and has_last_trigger so cooldown still applies across Reset after a fire.
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @brief      GEN function
* @fn         bool DIOCAMERAMOTIONDETECT::EnsureTimer()
* @note       INTERNAL
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCAMERAMOTIONDETECT::EnsureTimer()
{
  if(timer) return true;
  timer = GEN_XFACTORY.CreateTimer();
  return (timer != NULL);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @brief      GEN function
* @fn         XBYTE DIOCAMERAMOTIONDETECT::PixelThresholdFromSensitivity() const
* @note       INTERNAL — maps sensitivity 0..100 to per-pixel abs-diff threshold ~40..8
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
XBYTE DIOCAMERAMOTIONDETECT::PixelThresholdFromSensitivity() const
{
  // sensitivity 0 → 40, sensitivity 100 → 8
  const int t = 40 - ((int)sensitivity * 32) / 100;
  if(t < 4)  return 4;
  if(t > 64) return 64;
  return (XBYTE)t;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @brief      GEN function
* @fn         bool DIOCAMERAMOTIONDETECT::BuildGrayDownscale(...)
* @note       INTERNAL — nearest-neighbor subsample + Rec.601 luma
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCAMERAMOTIONDETECT::BuildGrayDownscale(DIOCAMERAFRAME& frame, XBUFFER& outgray, XDWORD& outw, XDWORD& outh)
{
  const XDWORD srcw = frame.GetWidth();
  const XDWORD srch = frame.GetHeight();
  if(!srcw || !srch) return false;

  XDWORD stride = frame.GetStride();
  if(!stride) stride = srcw * 3;

  XBYTE* src = frame.GetBuffer()->Get();
  if(!src) return false;

  const XDWORD need = stride * srch;
  if(frame.GetBuffer()->GetSize() < need) return false;

  outw = srcw;
  outh = srch;
  if(outw > downscale_max_width)
    {
      outw = downscale_max_width;
      outh = (srch * downscale_max_width) / srcw;
      if(!outh) outh = 1;
    }

  outgray.Empty();
  if(!outgray.Resize(outw * outh)) return false;
  XBYTE* dst = outgray.Get();
  if(!dst) return false;

  for(XDWORD y = 0; y < outh; y++)
    {
      const XDWORD sy = (y * srch) / outh;
      const XBYTE* row = src + (sy * stride);

      for(XDWORD x = 0; x < outw; x++)
        {
          const XDWORD sx = (x * srcw) / outw;
          const XBYTE* p  = row + (sx * 3);
          // Rec.601 approx without float: (77*R + 150*G + 29*B) >> 8
          dst[y * outw + x] = (XBYTE)(((77 * (int)p[0]) + (150 * (int)p[1]) + (29 * (int)p[2])) >> 8);
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @brief      GEN function
* @fn         void DIOCAMERAMOTIONDETECT::PostMotionEvent(float score, DIOCAMERAFRAME* frame)
* @note       INTERNAL
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERAMOTIONDETECT::PostMotionEvent(float score, DIOCAMERAFRAME* frame)
{
  DIOCAMERA_XEVENT xevent(this, DIOCAMERA_XEVENT_TYPE_MOTION);
  xevent.SetFrame(frame);
  xevent.SetMotionScore(score);
  PostEvent(&xevent);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @brief      GEN function
* @fn         void DIOCAMERAMOTIONDETECT::Clean()
* @note       INTERNAL
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERAMOTIONDETECT::Clean()
{
  enabled              = false;
  analysis_interval_ms = DIOCAMERAMOTIONDETECT_DEFAULT_INTERVAL_MS;
  downscale_max_width  = DIOCAMERAMOTIONDETECT_DEFAULT_DOWNSCALE_WIDTH;
  sensitivity          = DIOCAMERAMOTIONDETECT_DEFAULT_SENSITIVITY;
  min_changed_ratio    = DIOCAMERAMOTIONDETECT_DEFAULT_MIN_CHANGED;
  cooldown_ms          = DIOCAMERAMOTIONDETECT_DEFAULT_COOLDOWN_MS;
  startup_ignore_ms    = DIOCAMERAMOTIONDETECT_DEFAULT_STARTUP_IGNORE_MS;
  min_consecutive      = DIOCAMERAMOTIONDETECT_DEFAULT_MIN_CONSECUTIVE;

  timer              = NULL;
  last_analysis_ms   = 0;
  last_trigger_ms    = 0;
  enabled_since_ms   = 0;
  has_last_analysis  = false;
  has_last_trigger   = false;
  has_enabled_since  = false;

  prev_w           = 0;
  prev_h           = 0;
  has_prev         = false;
  consecutive_hits = 0;
  last_score       = 0.0f;
  last_triggered   = false;
}


#endif
