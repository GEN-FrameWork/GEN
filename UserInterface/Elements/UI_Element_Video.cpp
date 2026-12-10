/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       UI_Element_Video.cpp
* 
* @class      UI_ELEMENT_VIDEO
* @brief      User Interface Element Video class
* @ingroup    USERINTERFACE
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



/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "UI_Element_Video.h"

#include "XFactory.h"
#include "XTimer.h"

#include "GRPBitmap.h"
#include "GRPFactory.h"

#ifdef GRP_VIDEO_FILE_ACTIVE
#include "GRPVideoFile.h"
#endif



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         UI_ELEMENT_VIDEO::UI_ELEMENT_VIDEO()
* @brief      Constructor of class
* @ingroup    USERINTERFACE
* 
* --------------------------------------------------------------------------------------------------------------------*/
UI_ELEMENT_VIDEO::UI_ELEMENT_VIDEO()    
{ 
  Clean();   

  xtimerplay = GEN_XFACTORY.CreateTimer();

  SetType(UI_ELEMENT_TYPE_VIDEO);
  GetTypeString()->Set(NL("video"));  
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         UI_ELEMENT_VIDEO::~UI_ELEMENT_VIDEO()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    USERINTERFACE
* 
* --------------------------------------------------------------------------------------------------------------------*/
UI_ELEMENT_VIDEO::~UI_ELEMENT_VIDEO()    
{  
  Close();

  if(xtimerplay) 
    {
      GEN_XFACTORY.DeleteTimer(xtimerplay);
      xtimerplay = NULL;
    }

  Clean();                            
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool UI_ELEMENT_VIDEO::Play()
* @brief      Play
* @ingroup    USERINTERFACE
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool UI_ELEMENT_VIDEO::Play()
{
  if(!IsOpen()) return false;

  if(state == UI_ELEMENT_VIDEO_STATE_STOP && nframes > 0 && frame >= (nframes - 1))
    {
      SetFrame(0);
    }

  state            = UI_ELEMENT_VIDEO_STATE_PLAY;
  play_start_frame = frame;
  if(xtimerplay) xtimerplay->Reset();
  SetMustReDraw(true);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool UI_ELEMENT_VIDEO::Pause()
* @brief      Pause
* @ingroup    USERINTERFACE
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool UI_ELEMENT_VIDEO::Pause()
{
  if(state == UI_ELEMENT_VIDEO_STATE_PLAY)
    {
      state = UI_ELEMENT_VIDEO_STATE_PAUSE;
    }
   else if(state == UI_ELEMENT_VIDEO_STATE_PAUSE)
    {
      state            = UI_ELEMENT_VIDEO_STATE_PLAY;
      play_start_frame = frame;
      if(xtimerplay) xtimerplay->Reset();
      SetMustReDraw(true);
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool UI_ELEMENT_VIDEO::Stop()
* @brief      Stop
* @ingroup    USERINTERFACE
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool UI_ELEMENT_VIDEO::Stop()
{
  state = UI_ELEMENT_VIDEO_STATE_STOP;
  SetFrame(0);
  if(xtimerplay) xtimerplay->Reset();
  SetMustReDraw(true);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         UI_ELEMENT_VIDEO_STATE UI_ELEMENT_VIDEO::GetState()
* @brief      Get state
* @ingroup    USERINTERFACE
* 
* @return     UI_ELEMENT_VIDEO_STATE : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
UI_ELEMENT_VIDEO_STATE UI_ELEMENT_VIDEO::GetState()
{
  return state;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool UI_ELEMENT_VIDEO::Open(XCHAR* path)
* @brief      Open
* @ingroup    USERINTERFACE
* 
* @param[in]  path : Path value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool UI_ELEMENT_VIDEO::Open(XCHAR* path)
{
  Close();

  if(!path || !(*path)) return false;

  this->path = path;

  #ifndef GRP_VIDEO_FILE_ACTIVE
  return false;
  #else

  videofile = GRPVIDEOFILE::CreateByExtension(path);
  if(!videofile) return false;

  if(!videofile->Open(path))
    {
      GRPVIDEOFILE::DeleteInstance(videofile);
      videofile = NULL;
      return false;
    }

  nframes   = videofile->GetPropertys()->nframes;
  framerate = videofile->GetPropertys()->framerate;
  if(!framerate) framerate = GRPVIDEOFILE_DEFAULTFRAMERATE;

  frame = 0;
  state = UI_ELEMENT_VIDEO_STATE_STOP;

  LoadFrameBitmap(0);
  // MP4 may refine nframes when the packet index is built on first decode.
  if(videofile->GetPropertys()->nframes) nframes = videofile->GetPropertys()->nframes;
  if(xtimerplay) xtimerplay->Reset();

  if(autoplay) Play();

  SetMustReDraw(true);
  return true;

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool UI_ELEMENT_VIDEO::Close()
* @brief      Close
* @ingroup    USERINTERFACE
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool UI_ELEMENT_VIDEO::Close()
{
  state   = UI_ELEMENT_VIDEO_STATE_STOP;
  frame   = 0;
  nframes = 0;
  framerate = 0;

  ReleaseFrameBitmaps();

  #ifdef GRP_VIDEO_FILE_ACTIVE
  if(videofile)
    {
      videofile->Close();
      GRPVIDEOFILE::DeleteInstance(videofile);
      videofile = NULL;
    }
  #else
  videofile = NULL;
  #endif

  path.Empty();
  SetMustReDraw(true);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool UI_ELEMENT_VIDEO::IsOpen()
* @brief      Is open
* @ingroup    USERINTERFACE
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool UI_ELEMENT_VIDEO::IsOpen()
{
  return (videofile != NULL);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSTRING* UI_ELEMENT_VIDEO::GetPath()
* @brief      Get path
* @ingroup    USERINTERFACE
* 
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* UI_ELEMENT_VIDEO::GetPath()
{
  return &path;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD UI_ELEMENT_VIDEO::GetFrame()
* @brief      Get frame
* @ingroup    USERINTERFACE
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD UI_ELEMENT_VIDEO::GetFrame()
{
  return frame;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool UI_ELEMENT_VIDEO::SetFrame(XDWORD frame)
* @brief      Set frame
* @ingroup    USERINTERFACE
* 
* @param[in]  frame : Frame value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool UI_ELEMENT_VIDEO::SetFrame(XDWORD frame)
{
  if(!IsOpen()) return false;
  if(!nframes) return false;

  if(frame >= nframes) frame = nframes - 1;

  if(this->frame == frame && framebmp) return true;

  this->frame = frame;
  if(!LoadFrameBitmap(this->frame)) return false;

  SetMustReDraw(true);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD UI_ELEMENT_VIDEO::GetNFrames()
* @brief      Get N frames
* @ingroup    USERINTERFACE
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD UI_ELEMENT_VIDEO::GetNFrames()
{
  return nframes;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD UI_ELEMENT_VIDEO::GetFrameRate()
* @brief      Get frame rate
* @ingroup    USERINTERFACE
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD UI_ELEMENT_VIDEO::GetFrameRate()
{
  return framerate;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         UI_ELEMENT_VIDEO_FIT UI_ELEMENT_VIDEO::GetFitMode()
* @brief      Get fit mode
* @ingroup    USERINTERFACE
* 
* @return     UI_ELEMENT_VIDEO_FIT : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
UI_ELEMENT_VIDEO_FIT UI_ELEMENT_VIDEO::GetFitMode()
{
  return fitmode;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void UI_ELEMENT_VIDEO::SetFitMode(UI_ELEMENT_VIDEO_FIT fit)
* @brief      Set fit mode
* @ingroup    USERINTERFACE
* 
* @param[in]  fit : Fit value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void UI_ELEMENT_VIDEO::SetFitMode(UI_ELEMENT_VIDEO_FIT fit)
{
  if(fitmode == fit) return;
  fitmode = fit;
  // Force RebuildScaledBitmap on next draw (contain ↔ cover cache must not reuse).
  scaled_box_w     = -1;
  scaled_box_h     = -1;
  scaled_src_frame = (XDWORD)-1;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool UI_ELEMENT_VIDEO::GetLoop()
* @brief      Get loop
* @ingroup    USERINTERFACE
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool UI_ELEMENT_VIDEO::GetLoop()
{
  return loop;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void UI_ELEMENT_VIDEO::SetLoop(bool loop)
* @brief      Set loop
* @ingroup    USERINTERFACE
* 
* @param[in]  loop : Loop value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void UI_ELEMENT_VIDEO::SetLoop(bool loop)
{
  this->loop = loop;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool UI_ELEMENT_VIDEO::GetAutoPlay()
* @brief      Get auto play
* @ingroup    USERINTERFACE
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool UI_ELEMENT_VIDEO::GetAutoPlay()
{
  return autoplay;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void UI_ELEMENT_VIDEO::SetAutoPlay(bool autoplay)
* @brief      Set auto play
* @ingroup    USERINTERFACE
* 
* @param[in]  autoplay : Autoplay value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void UI_ELEMENT_VIDEO::SetAutoPlay(bool autoplay)
{
  this->autoplay = autoplay;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XBYTE UI_ELEMENT_VIDEO::GetAlpha()
* @brief      Get alpha
* @ingroup    USERINTERFACE
* 
* @return     XBYTE : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XBYTE UI_ELEMENT_VIDEO::GetAlpha()
{
  return alpha;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void UI_ELEMENT_VIDEO::SetAlpha(XBYTE alpha)
* @brief      Set alpha
* @ingroup    USERINTERFACE
* 
* @param[in]  alpha : Alpha value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void UI_ELEMENT_VIDEO::SetAlpha(XBYTE alpha)
{
  this->alpha = alpha;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRPBITMAP* UI_ELEMENT_VIDEO::GetFrameBitmap()
* @brief      Get frame bitmap
* @ingroup    USERINTERFACE
* 
* @return     GRPBITMAP* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRPBITMAP* UI_ELEMENT_VIDEO::GetFrameBitmap()
{
  return framebmp;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRPBITMAP* UI_ELEMENT_VIDEO::GetScaledBitmap()
* @brief      Get scaled bitmap
* @ingroup    USERINTERFACE
* 
* @return     GRPBITMAP* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRPBITMAP* UI_ELEMENT_VIDEO::GetScaledBitmap()
{
  return scaledbmp;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool UI_ELEMENT_VIDEO::AdvancePlayback()
* @brief      Advance playback
* @ingroup    USERINTERFACE
* 
* @return     bool : true if the cached frame changed.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool UI_ELEMENT_VIDEO::AdvancePlayback()
{
  if(!IsOpen() || state != UI_ELEMENT_VIDEO_STATE_PLAY || !nframes || !xtimerplay) return false;
  if(externalclock) return false;

  #ifdef GRP_VIDEO_FILE_ACTIVE
  XDWORD fps = (framerate > 0) ? framerate : GRPVIDEOFILE_DEFAULTFRAMERATE;
  #else
  XDWORD fps = (framerate > 0) ? framerate : 25;
  #endif
  XQWORD elapsed_ms = xtimerplay->GetMeasureMilliSeconds();
  XDWORD target     = play_start_frame + (XDWORD)((elapsed_ms * (XQWORD)fps) / 1000ULL);

  if(target == frame) return false;

  if(target >= nframes)
    {
      if(loop)
        {
          target           = target % nframes;
          play_start_frame = target;
          xtimerplay->Reset();
          return SetFrame(target);
        }

      state = UI_ELEMENT_VIDEO_STATE_STOP;
      return SetFrame(0);
    }

  return SetFrame(target);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool UI_ELEMENT_VIDEO::GetExternalClock()
* @brief      Returns whether playback frame timing is driven by an external master clock (e.g. audio).
* @ingroup    USERINTERFACE
* 
* @return     bool : true if external clock drives SetFrame().
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool UI_ELEMENT_VIDEO::GetExternalClock()
{
  return externalclock;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void UI_ELEMENT_VIDEO::SetExternalClock(bool on)
* @brief      Enables or disables external master clock synchronization for playback.
* @ingroup    USERINTERFACE
* 
* @param[in]  on : true to suppress internal timer stepping in AdvancePlayback().
* 
* --------------------------------------------------------------------------------------------------------------------*/
void UI_ELEMENT_VIDEO::SetExternalClock(bool on)
{
  externalclock = on;
  if(!on)
    {
      play_start_frame = frame;
      if(xtimerplay) xtimerplay->Reset();
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool UI_ELEMENT_VIDEO::RebuildScaledBitmap(int box_w, int box_h)
* @brief      Rebuild scaled bitmap (letterbox contain)
* @ingroup    USERINTERFACE
* 
* @param[in]  box_w : Box w value.
* @param[in]  box_h : Box h value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool UI_ELEMENT_VIDEO::RebuildScaledBitmap(int box_w, int box_h)
{
  if(!framebmp || box_w < 1 || box_h < 1) return false;

  if(scaledbmp && scaled_box_w == box_w && scaled_box_h == box_h && scaled_src_frame == frame)
    {
      return true;
    }

  const int src_w = (int)framebmp->GetWidth();
  const int src_h = (int)framebmp->GetHeight();
  if(src_w < 1 || src_h < 1) return false;

  float sx = (float)box_w / (float)src_w;
  float sy = (float)box_h / (float)src_h;
  const bool cover = (fitmode == UI_ELEMENT_VIDEO_FIT_COVER);
  float s  = cover ? ((sx > sy) ? sx : sy) : ((sx < sy) ? sx : sy);

  // Round (not truncate): truncating both axes after the same s often yields dh = box_h-1
  // and a 1px color_preview hairline under the frame.
  int dw = (int)((float)src_w * s + 0.5f);
  int dh = (int)((float)src_h * s + 0.5f);
  if(dw < 1) dw = 1;
  if(dh < 1) dh = 1;

  if(!cover)
    {
      if(dw > box_w) dw = box_w;
      if(dh > box_h) dh = box_h;
      // Fitted plates (Preview_Fit) are already contain-sized; residual float error still leaves
      // a 1–2px underfill. Snap near-full axes so Scale() matches the AABB exactly.
      if(dw >= box_w - 2) dw = box_w;
      if(dh >= box_h - 2) dh = box_h;
    }
   else
    {
      // Cover must meet or exceed the box on both axes before the center-crop.
      if(dw < box_w) dw = box_w;
      if(dh < box_h) dh = box_h;
    }

  if(scaledbmp)
    {
      GRPFACTORY::GetInstance().DeleteBitmap(scaledbmp);
      scaledbmp = NULL;
    }

  // Create at the scaled size and NN-fill from the frame (avoids full-size CopyFrom + Scale realloc).
  GRPBITMAP* scaled = GRPFACTORY::GetInstance().CreateBitmap(dw, dh, framebmp->GetMode(), framebmp->IsBufferInverse());
  if(!scaled) return false;

  if(!scaled->ScaleCopyFrom(framebmp))
    {
      // Fallback: legacy CopyFrom+Scale path (modes without ScaleCopyFrom override).
      GRPFACTORY::GetInstance().DeleteBitmap(scaled);
      scaled = GRPFACTORY::GetInstance().CreateBitmap(src_w, src_h, framebmp->GetMode(), framebmp->IsBufferInverse());
      if(!scaled) return false;
      if(!scaled->CopyFrom(framebmp) || !scaled->Scale(dw, dh))
        {
          GRPFACTORY::GetInstance().DeleteBitmap(scaled);
          return false;
        }
    }

  if(cover && (dw != box_w || dh != box_h))
    {
      const int crop_x = (dw - box_w) / 2;
      const int crop_y = (dh - box_h) / 2;
      GRPRECTINT crop(crop_x, crop_y, crop_x + box_w, crop_y + box_h);
      if(!scaled->Crop(crop))
        {
          GRPFACTORY::GetInstance().DeleteBitmap(scaled);
          return false;
        }
    }

  scaledbmp        = scaled;
  scaled_box_w     = box_w;
  scaled_box_h     = box_h;
  scaled_src_frame = frame;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void UI_ELEMENT_VIDEO::GetBlitRect(double& x, double& y, double& w, double& h)
* @brief      Get blit rect
* @ingroup    USERINTERFACE
* 
* @param[out] x : X value.
* @param[out] y : Y value.
* @param[out] w : W value.
* @param[out] h : H value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void UI_ELEMENT_VIDEO::GetBlitRect(double& x, double& y, double& w, double& h)
{
  x = blit_x;
  y = blit_y;
  w = blit_w;
  h = blit_h;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void UI_ELEMENT_VIDEO::SetBlitRect(double x, double y, double w, double h)
* @brief      Set blit rect
* @ingroup    USERINTERFACE
* 
* @param[in]  x : X value.
* @param[in]  y : Y value.
* @param[in]  w : W value.
* @param[in]  h : H value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void UI_ELEMENT_VIDEO::SetBlitRect(double x, double y, double w, double h)
{
  blit_x = x;
  blit_y = y;
  blit_w = w;
  blit_h = h;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void UI_ELEMENT_VIDEO::ClearDrewThisFrame()
* @brief      Clears the per-frame blit flag (call at the start of each app DrawFrame).
* @ingroup    USERINTERFACE
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_ELEMENT_VIDEO::ClearDrewThisFrame()
{
  drew_this_frame = false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void UI_ELEMENT_VIDEO::SetDrewThisFrame(bool drew)
* @brief      Marks whether Draw_Video blitted the plate this frame.
* @ingroup    USERINTERFACE
*
*---------------------------------------------------------------------------------------------------------------------*/
void UI_ELEMENT_VIDEO::SetDrewThisFrame(bool drew)
{
  drew_this_frame = drew;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool UI_ELEMENT_VIDEO::DrewThisFrame()
* @brief      True when Draw_Video blitted the plate this frame.
* @ingroup    USERINTERFACE
*
*---------------------------------------------------------------------------------------------------------------------*/
bool UI_ELEMENT_VIDEO::DrewThisFrame()
{
  return drew_this_frame;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XTIMER* UI_ELEMENT_VIDEO::GetXTimerPlay()
* @brief      Get X timer play
* @ingroup    USERINTERFACE
* 
* @return     XTIMER* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XTIMER* UI_ELEMENT_VIDEO::GetXTimerPlay()
{
  return xtimerplay;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void UI_ELEMENT_VIDEO::ReleaseFrameBitmaps()
* @brief      Release frame bitmaps
* @note       INTERNAL
* @ingroup    USERINTERFACE
* 
* --------------------------------------------------------------------------------------------------------------------*/
void UI_ELEMENT_VIDEO::ReleaseFrameBitmaps()
{
  if(framebmp)
    {
      GRPFACTORY::GetInstance().DeleteBitmap(framebmp);
      framebmp = NULL;
    }

  if(scaledbmp)
    {
      GRPFACTORY::GetInstance().DeleteBitmap(scaledbmp);
      scaledbmp = NULL;
    }

  scaled_box_w     = 0;
  scaled_box_h     = 0;
  scaled_src_frame = (XDWORD)-1;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool UI_ELEMENT_VIDEO::LoadFrameBitmap(XDWORD frame)
* @brief      Load frame bitmap
* @note       INTERNAL
* @ingroup    USERINTERFACE
* 
* @param[in]  frame : Frame value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool UI_ELEMENT_VIDEO::LoadFrameBitmap(XDWORD frame)
{
  #ifndef GRP_VIDEO_FILE_ACTIVE
  (void)frame;
  return false;
  #else

  if(!videofile) return false;

  if(framebmp)
    {
      GRPFACTORY::GetInstance().DeleteBitmap(framebmp);
      framebmp = NULL;
    }

  if(scaledbmp)
    {
      GRPFACTORY::GetInstance().DeleteBitmap(scaledbmp);
      scaledbmp = NULL;
    }

  scaled_box_w     = 0;
  scaled_box_h     = 0;
  scaled_src_frame = (XDWORD)-1;

  framebmp = videofile->GetBitmapFrame(frame);
  if(!framebmp && nframes > 0 && frame == 0)
    {
      // Some containers need a warm decode before frame 0 is available.
      framebmp = videofile->GetBitmapFrame(0);
    }

  return (framebmp != NULL);

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void UI_ELEMENT_VIDEO::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    USERINTERFACE
* 
* --------------------------------------------------------------------------------------------------------------------*/
void UI_ELEMENT_VIDEO::Clean()
{
  path.Empty();
  videofile        = NULL;
  framebmp         = NULL;
  scaledbmp        = NULL;
  xtimerplay       = NULL;
  state            = UI_ELEMENT_VIDEO_STATE_UNKNOWN;    
  fitmode          = UI_ELEMENT_VIDEO_FIT_CONTAIN;
  frame            = 0;
  play_start_frame = 0;
  nframes          = 0;
  framerate        = 0;
  loop             = false;
  autoplay         = false;
  externalclock    = false;
  alpha            = 100;
  drew_this_frame  = false;
  scaled_box_w     = 0;
  scaled_box_h     = 0;
  scaled_src_frame = (XDWORD)-1;
  blit_x           = 0.0;
  blit_y           = 0.0;
  blit_w           = 0.0;
  blit_h           = 0.0;
}
