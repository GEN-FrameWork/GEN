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
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <linux/videodev2.h>

#include "XBuffer.h"

#include "DIOLINUXCameraV4L2.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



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

  // Exclusive open: fail if another application already holds the device.
  fd = open((char*)ascii.Get(), O_RDWR | O_CLOEXEC, 0);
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

  width  = config->GetWidth()  ? config->GetWidth()  : 640;
  height = config->GetHeight() ? config->GetHeight() : 480;

  struct v4l2_format fmt;
  memset(&fmt, 0, sizeof(fmt));
  fmt.type                = V4L2_BUF_TYPE_VIDEO_CAPTURE;
  fmt.fmt.pix.width       = width;
  fmt.fmt.pix.height      = height;
  fmt.fmt.pix.pixelformat = V4L2_PIX_FMT_YUYV;
  fmt.fmt.pix.field       = V4L2_FIELD_NONE;

  if(ioctl(fd, VIDIOC_S_FMT, &fmt) < 0)
    {
      SetLastError((XDWORD)errno, _L("V4L2 S_FMT failed."));
      CloseDevice();
      return false;
    }

  width       = fmt.fmt.pix.width;
  height      = fmt.fmt.pix.height;
  pixelformat = fmt.fmt.pix.pixelformat;
  if(config)
    {
      config->SetWidth(width);
      config->SetHeight(height);
    }

  if(!InitBuffers())
    {
      CloseDevice();
      return false;
    }

  enum v4l2_buf_type type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
  if(ioctl(fd, VIDIOC_STREAMON, &type) < 0)
    {
      SetLastError((XDWORD)errno, _L("V4L2 STREAMON failed."));
      CloseDevice();
      return false;
    }

  return true;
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

  for(XDWORD fidx = 0; ; fidx++)
    {
      struct v4l2_fmtdesc fmtdesc;
      memset(&fmtdesc, 0, sizeof(fmtdesc));
      fmtdesc.type  = V4L2_BUF_TYPE_VIDEO_CAPTURE;
      fmtdesc.index = fidx;
      if(ioctl(fd, VIDIOC_ENUM_FMT, &fmtdesc) < 0) break;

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

  struct v4l2_buffer buf;
  memset(&buf, 0, sizeof(buf));
  buf.type   = V4L2_BUF_TYPE_VIDEO_CAPTURE;
  buf.memory = V4L2_MEMORY_MMAP;

  if(ioctl(fd, VIDIOC_DQBUF, &buf) < 0) return false;

  bool ok = false;
  if(buf.index < nbuffers && buffers[buf.index])
    {
      frame.SetWidth(width);
      frame.SetHeight(height);
      frame.SetStride(width * 3);
      frame.SetPixelFormat(DIOCAMERA_PIXELFORMAT_RGB24);
      frame.GetBuffer()->Delete();

      if(pixelformat == V4L2_PIX_FMT_YUYV)
        {
          ok = YUY2ToRGB24((XBYTE*)buffers[buf.index], width, height, *frame.GetBuffer());
        }
      else
        {
          frame.GetBuffer()->Add((XBYTE*)buffers[buf.index], buf.bytesused);
          frame.SetPixelFormat(DIOCAMERA_PIXELFORMAT_UNKNOWN);
          ok = true;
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
* @fn         bool DIOLINUXCAMERAV4L2::YUY2ToRGB24(XBYTE* src, XDWORD width, XDWORD height, XBUFFER& dst)
* @brief      YUY2 to RGB24
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXCAMERAV4L2::YUY2ToRGB24(XBYTE* src, XDWORD width, XDWORD height, XBUFFER& dst)
{
  if(!src || !width || !height) return false;

  XDWORD size = width * height * 3;
  dst.Delete();
  dst.Resize(size);
  XBYTE* out = dst.Get();
  if(!out) return false;

  for(XDWORD i=0; i<width*height; i+=2)
    {
      int y0 = src[0];
      int u  = src[1] - 128;
      int y1 = src[2];
      int v  = src[3] - 128;
      src += 4;

      for(int pass=0; pass<2; pass++)
        {
          int y = (pass == 0) ? y0 : y1;
          int r = y + ((v * 29249) >> 14);
          int g = y - ((u * 7153 + v * 14819) >> 14);
          int b = y + ((u * 36962) >> 14);
          if(r < 0) r = 0; if(r > 255) r = 255;
          if(g < 0) g = 0; if(g > 255) g = 255;
          if(b < 0) b = 0; if(b > 255) b = 255;
          *out++ = (XBYTE)r; *out++ = (XBYTE)g; *out++ = (XBYTE)b;
        }
    }

  return true;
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
}


#endif
#endif
