/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       UI_Element_Video.h
* 
* @class      UI_ELEMENT_VIDEO
* @brief      User Interface Element Video class (file playback via GRPVIDEOFILE)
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
* XML v1 attributes (in addition to the shared element chrome):
*   path="videos/clip.mp4"   relative or absolute file path (also Open() at runtime)
*   autoplay="true|false"    start in PLAY after a successful Open from XML (default false)
*   loop="true|false"        restart at frame 0 when the clip ends (default false → STOP at 0)
*   fit="contain"            letterbox into the authored AABB
*   fit="cover"              fill AABB and crop overflow
*   alpha="0..100"           optional fade of the blitted frame
* 
* --------------------------------------------------------------------------------------------------------------------*/

#pragma once

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XString.h"

#include "UI_Element.h"

/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

enum UI_ELEMENT_VIDEO_STATE
{
  UI_ELEMENT_VIDEO_STATE_UNKNOWN        = 0 ,
  UI_ELEMENT_VIDEO_STATE_PLAY               ,
  UI_ELEMENT_VIDEO_STATE_STOP               ,
  UI_ELEMENT_VIDEO_STATE_PAUSE              ,
};


enum UI_ELEMENT_VIDEO_FIT
{
  UI_ELEMENT_VIDEO_FIT_CONTAIN          = 0 ,
  UI_ELEMENT_VIDEO_FIT_COVER            = 1 , // fill AABB; crop overflow (enlarge / fullscreen)
};


/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class XTIMER;
class GRPBITMAP;
class GRPVIDEOFILE;


class UI_ELEMENT_VIDEO : public UI_ELEMENT
{
  public:
                                          UI_ELEMENT_VIDEO                ();
    virtual                              ~UI_ELEMENT_VIDEO                ();

    bool                                  Play                            ();
    bool                                  Pause                           ();
    bool                                  Stop                            ();
    UI_ELEMENT_VIDEO_STATE                GetState                        ();

    bool                                  Open                            (XCHAR* path);
    bool                                  Close                           ();
    bool                                  IsOpen                          ();
    XSTRING*                              GetPath                         ();

    XDWORD                                GetFrame                        ();
    bool                                  SetFrame                        (XDWORD frame);
    XDWORD                                GetNFrames                      ();
    XDWORD                                GetFrameRate                    ();

    UI_ELEMENT_VIDEO_FIT                  GetFitMode                      ();
    void                                  SetFitMode                      (UI_ELEMENT_VIDEO_FIT fit);

    bool                                  GetLoop                         ();
    void                                  SetLoop                         (bool loop);

    bool                                  GetAutoPlay                     ();
    void                                  SetAutoPlay                     (bool autoplay);

    XBYTE                                 GetAlpha                        ();
    void                                  SetAlpha                        (XBYTE alpha);

    GRPBITMAP*                            GetFrameBitmap                  ();
    GRPBITMAP*                            GetScaledBitmap                 ();

    // Advance PLAY timeline; returns true when the cached frame changed (caller should redraw).
    bool                                  AdvancePlayback                 ();

    bool                                  GetExternalClock                ();
    void                                  SetExternalClock                (bool on);

    // Letterbox scale into (box_w, box_h); caches result. Updates blit rect.
    bool                                  RebuildScaledBitmap             (int box_w, int box_h);

    void                                  GetBlitRect                     (double& x, double& y, double& w, double& h);
    void                                  SetBlitRect                     (double x, double y, double w, double h);

    // H4: Draw_Video sets this when the plate was actually blitted this frame (overlay gate).
    void                                  ClearDrewThisFrame              ();
    void                                  SetDrewThisFrame                (bool drew);
    bool                                  DrewThisFrame                   ();

    XTIMER*                               GetXTimerPlay                   ();

  private:

    void                                  Clean                           ();
    void                                  ReleaseFrameBitmaps             ();
    bool                                  LoadFrameBitmap                 (XDWORD frame);

    XSTRING                               path;
    GRPVIDEOFILE*                         videofile;
    GRPBITMAP*                            framebmp;
    GRPBITMAP*                            scaledbmp;
    XTIMER*                               xtimerplay;

    UI_ELEMENT_VIDEO_STATE                state;
    UI_ELEMENT_VIDEO_FIT                  fitmode;
    XDWORD                                frame;
    XDWORD                                play_start_frame;
    XDWORD                                nframes;
    XDWORD                                framerate;
    bool                                  loop;
    bool                                  autoplay;
    bool                                  externalclock;
    XBYTE                                 alpha;
    bool                                  drew_this_frame;

    int                                   scaled_box_w;
    int                                   scaled_box_h;
    XDWORD                                scaled_src_frame;

    double                                blit_x;
    double                                blit_y;
    double                                blit_w;
    double                                blit_h;
};




/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/
