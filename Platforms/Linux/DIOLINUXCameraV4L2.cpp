/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOLINUXCameraV4L2.cpp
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

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"


#ifdef DIO_CAMERA_ACTIVE
#ifdef DIO_CAMERA_USB_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <linux/videodev2.h>

#ifdef THIRDPARTYLIBRARIES_JPEGLIB_ACTIVE
#include <stdio.h>
#include <setjmp.h>
extern "C" {
#include "jpeglib.h"
}
#endif

#include "XBuffer.h"

#include "DIOLINUXCameraV4L2.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

#ifdef THIRDPARTYLIBRARIES_JPEGLIB_ACTIVE
struct DIOLINUXCAMERAV4L2_JPEG_ERROR
{
  struct jpeg_error_mgr pub;
  jmp_buf               setjmp_buffer;
};

#endif


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOLINUXCAMERAV4L2::DIOLINUXCAMERAV4L2()
* @brief      Constructor of class
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXCAMERAV4L2::DIOLINUXCAMERAV4L2()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOLINUXCAMERAV4L2::~DIOLINUXCAMERAV4L2()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXCAMERAV4L2::~DIOLINUXCAMERAV4L2()
{
  End();
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXCAMERAV4L2::OpenDevice()
* @brief      Open device exclusive V4L2
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXCAMERAV4L2::OpenDevice()
{
  if(!config) return false;

  XSTRING path;
  if(!config->GetDeviceID()->IsEmpty()) path = (*config->GetDeviceID());
                               else     path = _L("/dev/video0");

  XBUFFER ascii;
  path.ConvertToASCII(ascii);

  // Non-blocking: CaptureOneFrame uses poll+DQBUF so Stop()/camera switch cannot hang the UI thread join.
  fd = open((char*)ascii.Get(), O_RDWR | O_CLOEXEC | O_NONBLOCK, 0);
  if(fd < 0)
    {
      SetLastError((XDWORD)errno, _L("V4L2 exclusive open failed (device busy or missing)."));
      return false;
    }

  struct v4l2_capability cap;
  memset(&cap, 0, sizeof(cap));
  if(ioctl(fd, VIDIOC_QUERYCAP, &cap) < 0)
    {
      SetLastError((XDWORD)errno, _L("V4L2 QUERYCAP failed."));
      CloseDevice();
      return false;
    }

  const __u32 usable = (cap.capabilities & V4L2_CAP_DEVICE_CAPS) ? cap.device_caps : cap.capabilities;
  if(!(usable & V4L2_CAP_VIDEO_CAPTURE))
    {
      SetLastError(0, _L("V4L2 node is not a video capture device (metadata/other)."));
      CloseDevice();
      return false;
    }

  width  = config->GetWidth()  ? config->GetWidth()  : 640;
  height = config->GetHeight() ? config->GetHeight() : 480;

  if(!NegotiateFormat())
    {
      CloseDevice();
      return false;
    }

  SetCaptureFPS(config->GetFPS() ? config->GetFPS() : 15);

  if(!EnsureStreamingFrames())
    {
      CloseDevice();
      return false;
    }

  if(config)
    {
      config->SetWidth(width);
      config->SetHeight(height);
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXCAMERAV4L2::FormatHasSize(XDWORD fourcc, XDWORD w, XDWORD h)
* @brief      True if ENUM_FRAMESIZES lists exact WxH for fourcc (do not trust S_FMT alone).
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXCAMERAV4L2::FormatHasSize(XDWORD fourcc, XDWORD w, XDWORD h)
{
  if(fd < 0 || !w || !h) return false;

  for(XDWORD sidx = 0; ; sidx++)
    {
      struct v4l2_frmsizeenum frmsize;
      memset(&frmsize, 0, sizeof(frmsize));
      frmsize.index        = sidx;
      frmsize.pixel_format = fourcc;
      if(ioctl(fd, VIDIOC_ENUM_FRAMESIZES, &frmsize) < 0) break;

      if(frmsize.type == V4L2_FRMSIZE_TYPE_DISCRETE)
        {
          if(frmsize.discrete.width == w && frmsize.discrete.height == h) return true;
        }
      else if(frmsize.type == V4L2_FRMSIZE_TYPE_STEPWISE || frmsize.type == V4L2_FRMSIZE_TYPE_CONTINUOUS)
        {
          if(w < frmsize.stepwise.min_width  || w > frmsize.stepwise.max_width)  continue;
          if(h < frmsize.stepwise.min_height || h > frmsize.stepwise.max_height) continue;
          if(frmsize.type == V4L2_FRMSIZE_TYPE_CONTINUOUS) return true;
          if(((w - frmsize.stepwise.min_width)  % frmsize.stepwise.step_width)  == 0 &&
             ((h - frmsize.stepwise.min_height) % frmsize.stepwise.step_height) == 0)
            {
              return true;
            }
        }
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXCAMERAV4L2::ApplyFormat(XDWORD fourcc, XDWORD w, XDWORD h)
* @brief      VIDIOC_S_FMT and store negotiated geometry.
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXCAMERAV4L2::ApplyFormat(XDWORD fourcc, XDWORD w, XDWORD h)
{
  struct v4l2_format fmt;
  memset(&fmt, 0, sizeof(fmt));
  fmt.type                = V4L2_BUF_TYPE_VIDEO_CAPTURE;
  fmt.fmt.pix.width       = w;
  fmt.fmt.pix.height      = h;
  fmt.fmt.pix.pixelformat = fourcc;
  fmt.fmt.pix.field       = V4L2_FIELD_NONE;

  if(ioctl(fd, VIDIOC_S_FMT, &fmt) < 0) return false;
  if(fmt.fmt.pix.pixelformat != fourcc) return false;
  // Some UVC drivers accept S_FMT for sizes they never stream (e.g. MJPEG 640x480 on
  // Realtek 0bda:3036). Require the driver to keep the requested size.
  if(fmt.fmt.pix.width != w || fmt.fmt.pix.height != h) return false;

  width        = fmt.fmt.pix.width;
  height       = fmt.fmt.pix.height;
  pixelformat  = fmt.fmt.pix.pixelformat;
  bytesperline = fmt.fmt.pix.bytesperline ? fmt.fmt.pix.bytesperline
                                          : (pixelformat == V4L2_PIX_FMT_YUYV ? (width * 2) : 0);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXCAMERAV4L2::FormatIsAvailable(XDWORD fourcc)
* @brief      True if ENUM_FMT lists fourcc for capture.
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXCAMERAV4L2::FormatIsAvailable(XDWORD fourcc)
{
  if(fd < 0) return false;

  for(XDWORD fidx = 0; ; fidx++)
    {
      struct v4l2_fmtdesc fmtdesc;
      memset(&fmtdesc, 0, sizeof(fmtdesc));
      fmtdesc.type  = V4L2_BUF_TYPE_VIDEO_CAPTURE;
      fmtdesc.index = fidx;
      if(ioctl(fd, VIDIOC_ENUM_FMT, &fmtdesc) < 0) break;
      if(fmtdesc.pixelformat == fourcc) return true;
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXCAMERAV4L2::NegotiateFormat()
* @brief      Prefer MJPEG sizes (USB/IP-safe). Avoid YUYV-only sizes that open but never stream.
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXCAMERAV4L2::NegotiateFormat()
{
  const XDWORD want_w = width  ? width  : 640;
  const XDWORD want_h = height ? height : 480;

  #ifdef THIRDPARTYLIBRARIES_JPEGLIB_ACTIVE
  const bool have_mjpg = FormatIsAvailable(V4L2_PIX_FMT_MJPEG);
  if(have_mjpg && FormatHasSize(V4L2_PIX_FMT_MJPEG, want_w, want_h) && ApplyFormat(V4L2_PIX_FMT_MJPEG, want_w, want_h))
    {
      return true;
    }
  #else
  const bool have_mjpg = false;
  #endif

  // If the device offers MJPEG, stay on MJPEG even when the UI asked for a YUYV-only
  // size (common: 640x480 SD). Realtek 0bda:3036 lists YUYV 640x480 but only streams
  // useful frames in MJPEG modes such as 1920x1080.
  if(have_mjpg)
    {
      XDWORD best_w = 0;
      XDWORD best_h = 0;
      XQWORD best_score = (XQWORD)-1;

      for(XDWORD sidx = 0; ; sidx++)
        {
          struct v4l2_frmsizeenum frmsize;
          memset(&frmsize, 0, sizeof(frmsize));
          frmsize.index        = sidx;
          frmsize.pixel_format = V4L2_PIX_FMT_MJPEG;
          if(ioctl(fd, VIDIOC_ENUM_FRAMESIZES, &frmsize) < 0) break;
          if(frmsize.type != V4L2_FRMSIZE_TYPE_DISCRETE) continue;

          const XDWORD w = frmsize.discrete.width;
          const XDWORD h = frmsize.discrete.height;
          const XQWORD dw = (w > want_w) ? (w - want_w) : (want_w - w);
          const XQWORD dh = (h > want_h) ? (h - want_h) : (want_h - h);
          // Prefer same aspect / closer size; slight bias to larger frames (1080p often works
          // on flaky UVC/USB-IP cams where tiny modes do not).
          const XQWORD area_bias = ((XQWORD)w * (XQWORD)h) / 100000;
          const XQWORD score = dw * dw + dh * dh + ((want_w * want_h > w * h) ? (1000 - (area_bias > 1000 ? 1000 : area_bias)) : 0);
          if(score < best_score)
            {
              best_score = score;
              best_w     = w;
              best_h     = h;
            }
        }

      if(best_w && ApplyFormat(V4L2_PIX_FMT_MJPEG, best_w, best_h)) return true;
    }

  if(FormatHasSize(V4L2_PIX_FMT_YUYV, want_w, want_h) && ApplyFormat(V4L2_PIX_FMT_YUYV, want_w, want_h))
    {
      return true;
    }

  XDWORD best_w = 0;
  XDWORD best_h = 0;
  XQWORD best_score = (XQWORD)-1;
  for(XDWORD sidx = 0; ; sidx++)
    {
      struct v4l2_frmsizeenum frmsize;
      memset(&frmsize, 0, sizeof(frmsize));
      frmsize.index        = sidx;
      frmsize.pixel_format = V4L2_PIX_FMT_YUYV;
      if(ioctl(fd, VIDIOC_ENUM_FRAMESIZES, &frmsize) < 0) break;
      if(frmsize.type != V4L2_FRMSIZE_TYPE_DISCRETE) continue;

      const XDWORD w = frmsize.discrete.width;
      const XDWORD h = frmsize.discrete.height;
      const XQWORD dw = (w > want_w) ? (w - want_w) : (want_w - w);
      const XQWORD dh = (h > want_h) ? (h - want_h) : (want_h - h);
      const XQWORD score = dw * dw + dh * dh;
      if(score < best_score)
        {
          best_score = score;
          best_w     = w;
          best_h     = h;
        }
    }

  if(best_w && ApplyFormat(V4L2_PIX_FMT_YUYV, best_w, best_h)) return true;

  SetLastError((XDWORD)errno, _L("V4L2 S_FMT failed (no MJPEG/YUYV size)."));
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @brief      GEN function
* @fn         bool DIOLINUXCAMERAV4L2::StartStreaming()
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXCAMERAV4L2::StartStreaming()
{
  enum v4l2_buf_type type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
  if(ioctl(fd, VIDIOC_STREAMON, &type) < 0)
    {
      SetLastError((XDWORD)errno, _L("V4L2 STREAMON failed."));
      return false;
    }
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @brief      GEN function
* @fn         bool DIOLINUXCAMERAV4L2::StopStreaming()
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXCAMERAV4L2::StopStreaming()
{
  if(fd < 0) return true;
  enum v4l2_buf_type type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
  ioctl(fd, VIDIOC_STREAMOFF, &type);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXCAMERAV4L2::ReleaseCaptureQueue()
* @brief      STREAMOFF + REQBUFS(0) so a later S_FMT is accepted (UVC rejects S_FMT while queued).
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXCAMERAV4L2::ReleaseCaptureQueue()
{
  StopStreaming();
  FreeBuffers();

  if(fd < 0) return true;

  struct v4l2_requestbuffers req;
  memset(&req, 0, sizeof(req));
  req.count  = 0;
  req.type   = V4L2_BUF_TYPE_VIDEO_CAPTURE;
  req.memory = V4L2_MEMORY_MMAP;
  ioctl(fd, VIDIOC_REQBUFS, &req);
  usleep(50000);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXCAMERAV4L2::ProbeFirstFrame(int timeout_ms)
* @brief      Wait briefly for one DQBUF (validates USB/IP actually delivers).
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXCAMERAV4L2::ProbeFirstFrame(int timeout_ms)
{
  if(fd < 0) return false;

  struct pollfd pfd;
  pfd.fd      = fd;
  pfd.events  = POLLIN | POLLERR | POLLHUP;
  pfd.revents = 0;

  const int pr = poll(&pfd, 1, timeout_ms);
  if(pr <= 0) return false;
  if(pfd.revents & (POLLERR | POLLHUP | POLLNVAL)) return false;

  struct v4l2_buffer buf;
  memset(&buf, 0, sizeof(buf));
  buf.type   = V4L2_BUF_TYPE_VIDEO_CAPTURE;
  buf.memory = V4L2_MEMORY_MMAP;
  if(ioctl(fd, VIDIOC_DQBUF, &buf) < 0) return false;

  const bool ok = (buf.index < nbuffers && buffers[buf.index] && buf.bytesused > 0);
  ioctl(fd, VIDIOC_QBUF, &buf);
  return ok;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXCAMERAV4L2::EnsureStreamingFrames()
* @brief      STREAMON + short probe. At most one 1920x1080 MJPEG fallback (must stay fast: runs on UI open).
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXCAMERAV4L2::EnsureStreamingFrames()
{
  if(!InitBuffers()) return false;
  if(!StartStreaming())
    {
      FreeBuffers();
      return false;
    }

  // Keep timeouts tight: UI_CameraMonitor Activate()/hotplug runs on the main thread.
  if(ProbeFirstFrame(800)) return true;

  #ifdef THIRDPARTYLIBRARIES_JPEGLIB_ACTIVE
  // Prefer mid/low MJPEG when the requested mode stays silent (common with USB/IP + 1080p).
  if(FormatIsAvailable(V4L2_PIX_FMT_MJPEG))
    {
      const XDWORD fallbacks[][2] = { { 640, 480 }, { 1280, 720 }, { 1920, 1080 } };
      for(XDWORD i = 0; i < (XDWORD)(sizeof(fallbacks) / sizeof(fallbacks[0])); i++)
        {
          const XDWORD fw = fallbacks[i][0];
          const XDWORD fh = fallbacks[i][1];
          if(fw == width && fh == height) continue;
          if(!FormatHasSize(V4L2_PIX_FMT_MJPEG, fw, fh)) continue;

          ReleaseCaptureQueue();

          if(!ApplyFormat(V4L2_PIX_FMT_MJPEG, fw, fh)) continue;
          SetCaptureFPS(config && config->GetFPS() ? config->GetFPS() : 15);
          if(!InitBuffers() || !StartStreaming()) continue;
          if(ProbeFirstFrame(700)) return true;
        }
    }
  #endif

  // Last resort: leave a live STREAMON on whatever mode we ended on (must have buffers).
  if(fd >= 0 && nbuffers > 0) return true;

  // Rebuild a known-good 640x480 MJPEG stream without requiring an immediate probe.
  #ifdef THIRDPARTYLIBRARIES_JPEGLIB_ACTIVE
  if(FormatIsAvailable(V4L2_PIX_FMT_MJPEG) && FormatHasSize(V4L2_PIX_FMT_MJPEG, 640, 480))
    {
      ReleaseCaptureQueue();
      if(ApplyFormat(V4L2_PIX_FMT_MJPEG, 640, 480))
        {
          SetCaptureFPS(config && config->GetFPS() ? config->GetFPS() : 15);
          if(InitBuffers() && StartStreaming()) return true;
        }
    }
  #endif

  SetLastError(0, _L("V4L2 stream setup failed."));
  ReleaseCaptureQueue();
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXCAMERAV4L2::SetCaptureFPS(XDWORD fps)
* @brief      Best-effort capture rate (helps USB/IP bandwidth).
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXCAMERAV4L2::SetCaptureFPS(XDWORD fps)
{
  if(fd < 0 || !fps) return false;

  struct v4l2_streamparm parm;
  memset(&parm, 0, sizeof(parm));
  parm.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
  if(ioctl(fd, VIDIOC_G_PARM, &parm) < 0) return false;
  if(!(parm.parm.capture.capability & V4L2_CAP_TIMEPERFRAME)) return false;

  parm.parm.capture.timeperframe.numerator   = 1;
  parm.parm.capture.timeperframe.denominator = fps;
  return (ioctl(fd, VIDIOC_S_PARM, &parm) == 0);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXCAMERAV4L2::GetNativeResolutions(XVECTOR<DIOCAMERARESOLUTION*>& resolutions)
* @brief      Enumerate unique native WxH via VIDIOC_ENUM_FMT / FRAMESIZES.
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXCAMERAV4L2::GetNativeResolutions(XVECTOR<DIOCAMERARESOLUTION*>& resolutions)
{
  resolutions.DeleteContents();
  resolutions.DeleteAll();

  if(fd < 0) return false;

  // When MJPEG exists, only advertise MJPEG sizes. Mixing YUYV sizes (e.g. 640x480) into the
  // UI combo makes users pick modes that open but never deliver frames on some UVC cams.
  const bool mjpg_only =
  #ifdef THIRDPARTYLIBRARIES_JPEGLIB_ACTIVE
      FormatIsAvailable(V4L2_PIX_FMT_MJPEG);
  #else
      false;
  #endif

  for(XDWORD fidx = 0; ; fidx++)
    {
      struct v4l2_fmtdesc fmtdesc;
      memset(&fmtdesc, 0, sizeof(fmtdesc));
      fmtdesc.type  = V4L2_BUF_TYPE_VIDEO_CAPTURE;
      fmtdesc.index = fidx;
      if(ioctl(fd, VIDIOC_ENUM_FMT, &fmtdesc) < 0) break;

      if(mjpg_only)
        {
          if(fmtdesc.pixelformat != V4L2_PIX_FMT_MJPEG) continue;
        }
      else if(pixelformat &&
              fmtdesc.pixelformat != pixelformat &&
              fmtdesc.pixelformat != V4L2_PIX_FMT_YUYV)
        {
          continue;
        }

      for(XDWORD sidx = 0; ; sidx++)
        {
          struct v4l2_frmsizeenum frmsize;
          memset(&frmsize, 0, sizeof(frmsize));
          frmsize.index        = sidx;
          frmsize.pixel_format = fmtdesc.pixelformat;
          if(ioctl(fd, VIDIOC_ENUM_FRAMESIZES, &frmsize) < 0) break;

          XDWORD candidates[8][2];
          XDWORD ncand = 0;

          if(frmsize.type == V4L2_FRMSIZE_TYPE_DISCRETE)
            {
              candidates[0][0] = (XDWORD)frmsize.discrete.width;
              candidates[0][1] = (XDWORD)frmsize.discrete.height;
              ncand = 1;
            }
          else if(frmsize.type == V4L2_FRMSIZE_TYPE_STEPWISE || frmsize.type == V4L2_FRMSIZE_TYPE_CONTINUOUS)
            {
              const XDWORD presets[][2] = {
                { (XDWORD)frmsize.stepwise.min_width , (XDWORD)frmsize.stepwise.min_height },
                { (XDWORD)frmsize.stepwise.max_width , (XDWORD)frmsize.stepwise.max_height },
                { 640, 480 }, { 800, 600 }, { 1280, 720 }, { 1920, 1080 }
              };
              for(XDWORD p = 0; p < (XDWORD)(sizeof(presets)/sizeof(presets[0])) && ncand < 8; p++)
                {
                  if(presets[p][0] < frmsize.stepwise.min_width  || presets[p][0] > frmsize.stepwise.max_width)  continue;
                  if(presets[p][1] < frmsize.stepwise.min_height || presets[p][1] > frmsize.stepwise.max_height) continue;
                  candidates[ncand][0] = presets[p][0];
                  candidates[ncand][1] = presets[p][1];
                  ncand++;
                }
            }

          for(XDWORD c = 0; c < ncand; c++)
            {
              const XDWORD w = candidates[c][0];
              const XDWORD h = candidates[c][1];
              if(!w || !h) continue;

              bool exists = false;
              for(XDWORD i = 0; i < resolutions.GetSize(); i++)
                {
                  DIOCAMERARESOLUTION* r = resolutions.Get(i);
                  if(r && r->GetWidth() == w && r->GetHeight() == h) { exists = true; break; }
                }
              if(exists) continue;

              DIOCAMERARESOLUTION* entry = new DIOCAMERARESOLUTION(w, h, 0);
              if(entry) resolutions.Add(entry);
            }
        }
    }

  for(XDWORD i = 0; i + 1 < resolutions.GetSize(); i++)
    {
      for(XDWORD j = i + 1; j < resolutions.GetSize(); j++)
        {
          DIOCAMERARESOLUTION* a = resolutions.Get(i);
          DIOCAMERARESOLUTION* b = resolutions.Get(j);
          if(!a || !b) continue;
          const XQWORD pa = (XQWORD)a->GetWidth() * (XQWORD)a->GetHeight();
          const XQWORD pb = (XQWORD)b->GetWidth() * (XQWORD)b->GetHeight();
          if(pb < pa)
            {
              resolutions.Set(i, b);
              resolutions.Set(j, a);
            }
        }
    }

  return resolutions.GetSize() > 0;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXCAMERAV4L2::CloseDevice()
* @brief      Close device
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXCAMERAV4L2::CloseDevice()
{
  if(fd >= 0)
    {
      enum v4l2_buf_type type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
      ioctl(fd, VIDIOC_STREAMOFF, &type);
    }

  FreeBuffers();

  if(fd >= 0)
    {
      close(fd);
      fd = -1;
    }

  bytesperline = 0;
  pixelformat  = 0;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXCAMERAV4L2::CaptureOneFrame(DIOCAMERAFRAME& frame)
* @brief      Capture one frame
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXCAMERAV4L2::CaptureOneFrame(DIOCAMERAFRAME& frame)
{
  if(fd < 0) return false;

  struct pollfd pfd;
  pfd.fd      = fd;
  pfd.events  = POLLIN | POLLERR | POLLHUP;
  pfd.revents = 0;

  // Short timeout so DIOCAMERA::Stop() can join the capture thread when switching devices.
  const int pr = poll(&pfd, 1, 50);
  if(pr <= 0) return false;
  if(pfd.revents & (POLLERR | POLLHUP | POLLNVAL)) return false;

  struct v4l2_buffer buf;
  memset(&buf, 0, sizeof(buf));
  buf.type   = V4L2_BUF_TYPE_VIDEO_CAPTURE;
  buf.memory = V4L2_MEMORY_MMAP;

  if(ioctl(fd, VIDIOC_DQBUF, &buf) < 0) return false;

  bool ok = false;
  if(buf.index < nbuffers && buffers[buf.index] && buf.bytesused)
    {
      const bool want_mjpeg = (config && config->GetPixelFormat() == DIOCAMERA_PIXELFORMAT_MJPEG_COMPRESSED);

      if(pixelformat == V4L2_PIX_FMT_MJPEG)
        {
          if(want_mjpeg)
            {
              frame.SetWidth(width);
              frame.SetHeight(height);
              frame.SetStride(0);
              frame.SetPixelFormat(DIOCAMERA_PIXELFORMAT_MJPEG_COMPRESSED);
              frame.GetBuffer()->Delete();
              ok = frame.GetBuffer()->Add((XBYTE*)buffers[buf.index], buf.bytesused);
            }
           else
            {
              ok = MJPEGToRGB24((XBYTE*)buffers[buf.index], buf.bytesused, frame);
            }
        }
      else if(pixelformat == V4L2_PIX_FMT_YUYV)
        {
          // No native JPEG path from YUYV; always deliver RGB24 (even if MJPEG was requested).
          const XDWORD need = bytesperline ? (bytesperline * height) : (width * height * 2);
          if(buf.bytesused >= need)
            {
              frame.SetWidth(width);
              frame.SetHeight(height);
              frame.SetStride(width * 3);
              frame.SetPixelFormat(DIOCAMERA_PIXELFORMAT_RGB24);
              frame.GetBuffer()->Delete();
              ok = YUY2ToRGB24((XBYTE*)buffers[buf.index], width, height, bytesperline, *frame.GetBuffer());
            }
        }
    }

  ioctl(fd, VIDIOC_QBUF, &buf);
  return ok;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXCAMERAV4L2::InitBuffers()
* @brief      Init buffers
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXCAMERAV4L2::InitBuffers()
{
  struct v4l2_requestbuffers req;
  memset(&req, 0, sizeof(req));
  req.count  = 4;
  req.type   = V4L2_BUF_TYPE_VIDEO_CAPTURE;
  req.memory = V4L2_MEMORY_MMAP;

  if(ioctl(fd, VIDIOC_REQBUFS, &req) < 0 || req.count < 2)
    {
      SetLastError((XDWORD)errno, _L("V4L2 REQBUFS failed."));
      return false;
    }

  nbuffers      = req.count;
  buffers       = (void**)calloc(nbuffers, sizeof(void*));
  bufferlengths = (XDWORD*)calloc(nbuffers, sizeof(XDWORD));
  if(!buffers || !bufferlengths) return false;

  for(XDWORD i=0; i<nbuffers; i++)
    {
      struct v4l2_buffer buf;
      memset(&buf, 0, sizeof(buf));
      buf.type   = V4L2_BUF_TYPE_VIDEO_CAPTURE;
      buf.memory = V4L2_MEMORY_MMAP;
      buf.index  = i;

      if(ioctl(fd, VIDIOC_QUERYBUF, &buf) < 0) return false;

      bufferlengths[i] = buf.length;
      buffers[i] = mmap(NULL, buf.length, PROT_READ | PROT_WRITE, MAP_SHARED, fd, buf.m.offset);
      if(buffers[i] == MAP_FAILED)
        {
          buffers[i] = NULL;
          return false;
        }

      if(ioctl(fd, VIDIOC_QBUF, &buf) < 0) return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXCAMERAV4L2::FreeBuffers()
* @brief      Free buffers
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXCAMERAV4L2::FreeBuffers()
{
  if(buffers)
    {
      for(XDWORD i=0; i<nbuffers; i++)
        {
          if(buffers[i] && bufferlengths) munmap(buffers[i], bufferlengths[i]);
        }
      free(buffers);
      buffers = NULL;
    }

  if(bufferlengths)
    {
      free(bufferlengths);
      bufferlengths = NULL;
    }

  nbuffers = 0;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXCAMERAV4L2::YUY2ToRGB24(XBYTE* src, XDWORD width, XDWORD height, XDWORD bytesperline, XBUFFER& dst)
* @brief      YUY2 to RGB24 (honours V4L2 bytesperline / row padding)
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXCAMERAV4L2::YUY2ToRGB24(XBYTE* src, XDWORD width, XDWORD height, XDWORD bytesperline, XBUFFER& dst)
{
  if(!src || !width || !height) return false;

  const XDWORD stride = bytesperline ? bytesperline : (width * 2);
  if(stride < width * 2) return false;

  XDWORD size = width * height * 3;
  dst.Delete();
  dst.Resize(size);
  XBYTE* out = dst.Get();
  if(!out) return false;

  for(XDWORD y = 0; y < height; y++)
    {
      XBYTE* row = src + y * stride;
      for(XDWORD x = 0; x + 1 < width; x += 2)
        {
          int y0 = row[0];
          int u  = row[1] - 128;
          int y1 = row[2];
          int v  = row[3] - 128;
          row += 4;

          for(int pass = 0; pass < 2; pass++)
            {
              int yy = (pass == 0) ? y0 : y1;
              int r = yy + ((v * 29249) >> 14);
              int g = yy - ((u * 7153 + v * 14819) >> 14);
              int b = yy + ((u * 36962) >> 14);
              if(r < 0) r = 0; if(r > 255) r = 255;
              if(g < 0) g = 0; if(g > 255) g = 255;
              if(b < 0) b = 0; if(b > 255) b = 255;
              *out++ = (XBYTE)r; *out++ = (XBYTE)g; *out++ = (XBYTE)b;
            }
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXCAMERAV4L2::MJPEGToRGB24(XBYTE* src, XDWORD size, DIOCAMERAFRAME& frame)
* @brief      Decode one MJPEG buffer to top-down RGB24 via libjpeg.
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXCAMERAV4L2::MJPEGToRGB24(XBYTE* src, XDWORD size, DIOCAMERAFRAME& frame)
{
  #ifndef THIRDPARTYLIBRARIES_JPEGLIB_ACTIVE
  (void)src; (void)size; (void)frame;
  return false;
  #else
  if(!src || size < 4) return false;
  // Reject obvious non-JPEG / truncated USB/IP scraps (no SOI). libjpeg handles the rest.
  if(!(src[0] == 0xFF && src[1] == 0xD8)) return false;

  struct jpeg_decompress_struct cinfo;
  DIOLINUXCAMERAV4L2_JPEG_ERROR jerr;
  cinfo.err = jpeg_std_error(&jerr.pub);
  jerr.pub.error_exit = DIOLINUXCAMERAV4L2::DIOLINUXCAMERAV4L2_JPEG_error_exit;
  if(setjmp(jerr.setjmp_buffer))
    {
      jpeg_destroy_decompress(&cinfo);
      return false;
    }

  jpeg_create_decompress(&cinfo);
  jpeg_mem_src(&cinfo, src, size);
  if(jpeg_read_header(&cinfo, TRUE) != JPEG_HEADER_OK)
    {
      jpeg_destroy_decompress(&cinfo);
      return false;
    }

  cinfo.out_color_space = JCS_RGB;
  jpeg_start_decompress(&cinfo);

  const XDWORD out_w = cinfo.output_width;
  const XDWORD out_h = cinfo.output_height;
  const XDWORD stride = out_w * 3;

  frame.SetWidth(out_w);
  frame.SetHeight(out_h);
  frame.SetStride(stride);
  frame.SetPixelFormat(DIOCAMERA_PIXELFORMAT_RGB24);
  frame.GetBuffer()->Delete();
  frame.GetBuffer()->Resize(stride * out_h);

  JSAMPROW rowptr[1];
  XBYTE* out = frame.GetBuffer()->Get();
  if(!out)
    {
      jpeg_destroy_decompress(&cinfo);
      return false;
    }

  while(cinfo.output_scanline < cinfo.output_height)
    {
      rowptr[0] = out + cinfo.output_scanline * stride;
      jpeg_read_scanlines(&cinfo, rowptr, 1);
    }

  jpeg_finish_decompress(&cinfo);
  jpeg_destroy_decompress(&cinfo);

  width  = out_w;
  height = out_h;
  return true;
  #endif
}


void DIOLINUXCAMERAV4L2::DIOLINUXCAMERAV4L2_JPEG_error_exit(j_common_ptr cinfo)
{
  DIOLINUXCAMERAV4L2_JPEG_ERROR* err = (DIOLINUXCAMERAV4L2_JPEG_ERROR*)cinfo->err;
  longjmp(err->setjmp_buffer, 1);
}


/**-------------------------------------------------------------------------------------------------------------------
* 

* @fn         void DIOLINUXCAMERAV4L2::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXCAMERAV4L2::Clean()
{
  fd            = -1;
  buffers       = NULL;
  bufferlengths = NULL;
  nbuffers      = 0;
  width         = 0;
  height        = 0;
  pixelformat   = 0;
  bytesperline  = 0;
}


#endif
#endif
