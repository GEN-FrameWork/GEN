/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOWINDOWSCameraMF.cpp
* 
* @class      DIOWINDOWSCAMERAMF
* @brief      WINDOWS Data Input/Output Camera Media Foundation class
* @ingroup    PLATFORM_WINDOWS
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

#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <mferror.h>

#pragma comment(lib, "mfplat.lib")
#pragma comment(lib, "mfreadwrite.lib")
#pragma comment(lib, "mfuuid.lib")
#pragma comment(lib, "mf.lib")

#include "DIOWINDOWSCameraMF.h"

#include "XTrace.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOWINDOWSCAMERAMF::DIOWINDOWSCAMERAMF()
* @brief      Constructor of class
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOWINDOWSCAMERAMF::DIOWINDOWSCAMERAMF()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOWINDOWSCAMERAMF::~DIOWINDOWSCAMERAMF()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOWINDOWSCAMERAMF::~DIOWINDOWSCAMERAMF()
{
  End();
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSCAMERAMF::OpenDevice()
* @brief      Open device exclusive Media Foundation ActivateObject
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSCAMERAMF::OpenDevice()
{
  // Phase-1: MF path always converts to RGB24. MJPEG request is accepted as config
  // intent for senders, but delivery remains RGB24 (no encode yet).
  if(config && config->GetPixelFormat() == DIOCAMERA_PIXELFORMAT_MJPEG_COMPRESSED)
    {
      XTRACE_PRINTCOLOR(XTRACE_COLOR_WARNING, NL("[DIOCAMERA MF] MJPEG_COMPRESSED requested; delivering RGB24 (no native JPEG encode)."));
    }

  if(!config) return false;

  HRESULT hr = S_OK;
  if(!mfstarted)
    {
      hr = MFStartup(MF_VERSION);
      if(FAILED(hr))
        {
          SetLastError((XDWORD)hr, _L("MFStartup failed."));
          return false;
        }
      mfstarted = true;
    }

  IMFAttributes* attr = NULL;
  hr = MFCreateAttributes(&attr, 1);
  if(FAILED(hr)) return false;

  hr = attr->SetGUID(MF_DEVSOURCE_ATTRIBUTE_SOURCE_TYPE, MF_DEVSOURCE_ATTRIBUTE_SOURCE_TYPE_VIDCAP_GUID);
  if(FAILED(hr)) { attr->Release(); return false; }

  IMFActivate** devices = NULL;
  UINT32 count = 0;
  hr = MFEnumDeviceSources(attr, &devices, &count);
  attr->Release();
  if(FAILED(hr) || !count)
    {
      SetLastError((XDWORD)hr, _L("No Media Foundation video capture devices."));
      return false;
    }

  XDWORD index = 0;
  XSTRING* wanted = config->GetDeviceID();
  bool     matched = false;

  if(wanted && !wanted->IsEmpty())
    {
      // Prefer stable symbolic-link / name match (hot-plug safe). Numeric ID remains supported.
      bool numeric = true;
      for(XDWORD c=0; c<wanted->GetSize(); c++)
        {
          XCHAR ch = wanted->Get()[c];
          if(ch < _C('0') || ch > _C('9')) { numeric = false; break; }
        }

      if(numeric)
        {
          int parsed = wanted->ConvertToInt();
          if(parsed < 0) parsed = 0;
          index = (XDWORD)parsed;
          if(index >= count) index = 0;
          matched = true;
        }
       else
        {
          for(UINT32 i=0; i<count; i++)
            {
              WCHAR* symlink = NULL;
              WCHAR* name    = NULL;
              UINT32 linklen = 0;
              UINT32 namelen = 0;
              devices[i]->GetAllocatedString(MF_DEVSOURCE_ATTRIBUTE_SOURCE_TYPE_VIDCAP_SYMBOLIC_LINK, &symlink, &linklen);
              devices[i]->GetAllocatedString(MF_DEVSOURCE_ATTRIBUTE_FRIENDLY_NAME, &name, &namelen);

              XSTRING sid;
              XSTRING sname;
              if(symlink) sid.Set(symlink);
              if(name)    sname.Set(name);

              bool hit = (!sid.IsEmpty() && !sid.Compare(wanted->Get(), true)) ||
                         (!sname.IsEmpty() && !sname.Compare(wanted->Get(), true));

              if(symlink) CoTaskMemFree(symlink);
              if(name)    CoTaskMemFree(name);

              if(hit)
                {
                  index = i;
                  matched = true;
                  break;
                }
            }
        }
    }

  // Never silently fall back to device 0 when a specific id/name was requested — that makes
  // "select camera B" appear to do nothing (always reopen A).
  if(wanted && !wanted->IsEmpty() && !matched)
    {
      for(UINT32 i=0; i<count; i++) devices[i]->Release();
      CoTaskMemFree(devices);
      SetLastError(0, _L("Requested camera id/name not found among MF devices."));
      return false;
    }

  if(!matched) index = 0;
  if(index >= count) index = 0;

  // Activate takes exclusive ownership of the capture device for this process.
  hr = devices[index]->ActivateObject(IID_PPV_ARGS(&mediasource));
  for(UINT32 i=0; i<count; i++) devices[i]->Release();
  CoTaskMemFree(devices);

  if(FAILED(hr) || !mediasource)
    {
      SetLastError((XDWORD)hr, _L("MF ActivateObject failed (device may be locked by another app)."));
      return false;
    }

  width  = config->GetWidth()  ? config->GetWidth()  : 640;
  height = config->GetHeight() ? config->GetHeight() : 480;
  const UINT32 want_fps = config->GetFPS() ? (UINT32)config->GetFPS() : 15u;

  // Lock the sensor mode on the media source BEFORE creating the Source Reader.
  // SetCurrentMediaType only on the reader often rematches a different native
  // size (typically 1080p) — resolution picks then look like a no-op.
  DWORD  best_index    = (DWORD)-1;
  UINT32 best_w        = width;
  UINT32 best_h        = height;
  UINT32 best_fps_num  = want_fps;
  UINT32 best_fps_den  = 1;
  XQWORD best_pxdelta  = (XQWORD)-1;
  XQWORD best_fpsdelta = (XQWORD)-1;
  bool   best_exact    = false;
  const XQWORD prefer  = (XQWORD)width * (XQWORD)height;
  IMFMediaTypeHandler* typehandler = NULL;

  {
    IMFPresentationDescriptor* pd = NULL;
    hr = mediasource->CreatePresentationDescriptor(&pd);
    if(SUCCEEDED(hr) && pd)
      {
        DWORD nstreams = 0;
        pd->GetStreamDescriptorCount(&nstreams);
        for(DWORD s = 0; s < nstreams && !typehandler; s++)
          {
            BOOL selected = FALSE;
            IMFStreamDescriptor* sd = NULL;
            hr = pd->GetStreamDescriptorByIndex(s, &selected, &sd);
            if(FAILED(hr) || !sd) continue;

            IMFMediaTypeHandler* handler = NULL;
            hr = sd->GetMediaTypeHandler(&handler);
            if(SUCCEEDED(hr) && handler)
              {
                GUID major = GUID_NULL;
                handler->GetMajorType(&major);
                if(major == MFMediaType_Video) typehandler = handler;
                 else handler->Release();
              }
            sd->Release();
          }
        pd->Release();
      }
  }

  if(typehandler)
    {
      DWORD ntypes = 0;
      typehandler->GetMediaTypeCount(&ntypes);
      for(DWORD tindex = 0; tindex < ntypes; tindex++)
        {
          IMFMediaType* native = NULL;
          hr = typehandler->GetMediaTypeByIndex(tindex, &native);
          if(FAILED(hr) || !native) continue;

          UINT32 nw = 0;
          UINT32 nh = 0;
          if(SUCCEEDED(MFGetAttributeSize(native, MF_MT_FRAME_SIZE, &nw, &nh)) && nw && nh)
            {
              UINT32 nnum = 0;
              UINT32 nden = 1;
              if(FAILED(MFGetAttributeRatio(native, MF_MT_FRAME_RATE, &nnum, &nden)) || !nden)
                {
                  nnum = want_fps;
                  nden = 1;
                }

              const bool exact = (nw == width && nh == height);
              const XQWORD px = (XQWORD)nw * (XQWORD)nh;
              const XQWORD pxdelta = (px > prefer) ? (px - prefer) : (prefer - px);
              const UINT32 nfps = (nden ? (nnum + nden / 2u) / nden : want_fps);
              const XQWORD fpsdelta = (nfps > want_fps) ? (XQWORD)(nfps - want_fps) : (XQWORD)(want_fps - nfps);

              bool take = false;
              if(exact)
                {
                  if(!best_exact || fpsdelta < best_fpsdelta) take = true;
                }
               else if(!best_exact)
                {
                  if(pxdelta < best_pxdelta || (pxdelta == best_pxdelta && fpsdelta < best_fpsdelta)) take = true;
                }

              if(take)
                {
                  best_exact    = exact;
                  best_pxdelta  = exact ? 0 : pxdelta;
                  best_fpsdelta = fpsdelta;
                  best_index    = tindex;
                  best_w        = nw;
                  best_h        = nh;
                  best_fps_num  = nnum;
                  best_fps_den  = nden;
                }
            }
          native->Release();
        }

      // Lock the sensor only when the requested WxH is an advertised native mode.
      // Otherwise keep the caller's size: MF may still accept it (unlisted native
      // or software scale). Snapping to "closest" here made non-C920 picks a no-op.
      if(best_index != (DWORD)-1 && best_exact)
        {
          width  = best_w;
          height = best_h;
          IMFMediaType* chosen = NULL;
          hr = typehandler->GetMediaTypeByIndex(best_index, &chosen);
          if(SUCCEEDED(hr) && chosen)
            {
              hr = typehandler->SetCurrentMediaType(chosen);
              chosen->Release();
            }
        }
      typehandler->Release();
      typehandler = NULL;
    }

  IMFAttributes* readerattr = NULL;
  hr = MFCreateAttributes(&readerattr, 2);
  if(FAILED(hr) || !readerattr)
    {
      SetLastError((XDWORD)hr, _L("MFCreateAttributes (source reader) failed."));
      CloseDevice();
      return false;
    }

  // Allow Source Reader color conversion (e.g. YUY2/NV12 -> RGB32/RGB24).
  readerattr->SetUINT32(MF_SOURCE_READER_ENABLE_VIDEO_PROCESSING, TRUE);
  readerattr->SetUINT32(MF_READWRITE_DISABLE_CONVERTERS, FALSE);

  hr = MFCreateSourceReaderFromMediaSource(mediasource, readerattr, &sourcereader);
  readerattr->Release();
  if(FAILED(hr) || !sourcereader)
    {
      SetLastError((XDWORD)hr, _L("MFCreateSourceReaderFromMediaSource failed."));
      CloseDevice();
      return false;
    }

  const GUID subtypes[] = { MFVideoFormat_RGB32, MFVideoFormat_RGB24 };
  bool mediatypeok = false;

  auto try_rgb_at = [&](UINT32 tw, UINT32 th, UINT32 fps_num, UINT32 fps_den) -> bool
    {
      for(int i=0; i<(int)(sizeof(subtypes)/sizeof(subtypes[0])); i++)
        {
          IMFMediaType* type = NULL;
          HRESULT hr2 = MFCreateMediaType(&type);
          if(FAILED(hr2) || !type) continue;

          type->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video);
          type->SetGUID(MF_MT_SUBTYPE, subtypes[i]);
          MFSetAttributeSize(type, MF_MT_FRAME_SIZE, tw, th);
          MFSetAttributeRatio(type, MF_MT_FRAME_RATE, fps_num, fps_den);
          MFSetAttributeRatio(type, MF_MT_PIXEL_ASPECT_RATIO, 1, 1);

          hr2 = sourcereader->SetCurrentMediaType((DWORD)MF_SOURCE_READER_FIRST_VIDEO_STREAM, NULL, type);
          type->Release();
          if(SUCCEEDED(hr2)) { hr = hr2; return true; }
          hr = hr2;
        }
      return false;
    };

  // 1) Honored native lock: RGB conversion without re-specifying size.
  if(best_exact)
    {
      for(int i=0; i<(int)(sizeof(subtypes)/sizeof(subtypes[0])) && !mediatypeok; i++)
        {
          IMFMediaType* type = NULL;
          hr = MFCreateMediaType(&type);
          if(FAILED(hr) || !type) continue;

          type->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video);
          type->SetGUID(MF_MT_SUBTYPE, subtypes[i]);

          hr = sourcereader->SetCurrentMediaType((DWORD)MF_SOURCE_READER_FIRST_VIDEO_STREAM, NULL, type);
          type->Release();
          if(SUCCEEDED(hr)) mediatypeok = true;
        }
    }

  // 2) Request the caller's WxH explicitly (unlisted native or MF scale).
  if(!mediatypeok)
    {
      mediatypeok = try_rgb_at(width, height, want_fps, 1);
    }

  // 3) Last resort: closest advertised native mode.
  if(!mediatypeok && best_index != (DWORD)-1)
    {
      width  = best_w;
      height = best_h;
      IMFMediaType* chosen = NULL;
      hr = sourcereader->GetNativeMediaType((DWORD)MF_SOURCE_READER_FIRST_VIDEO_STREAM, best_index, &chosen);
      if(SUCCEEDED(hr) && chosen)
        {
          hr = sourcereader->SetCurrentMediaType((DWORD)MF_SOURCE_READER_FIRST_VIDEO_STREAM, NULL, chosen);
          chosen->Release();
        }
      mediatypeok = try_rgb_at(best_w, best_h, best_fps_num, best_fps_den);
      if(!mediatypeok)
        {
          for(int i=0; i<(int)(sizeof(subtypes)/sizeof(subtypes[0])) && !mediatypeok; i++)
            {
              IMFMediaType* type = NULL;
              hr = MFCreateMediaType(&type);
              if(FAILED(hr) || !type) continue;
              type->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video);
              type->SetGUID(MF_MT_SUBTYPE, subtypes[i]);
              hr = sourcereader->SetCurrentMediaType((DWORD)MF_SOURCE_READER_FIRST_VIDEO_STREAM, NULL, type);
              type->Release();
              if(SUCCEEDED(hr)) mediatypeok = true;
            }
        }
    }

  if(!mediatypeok)
    {
      SetLastError((XDWORD)hr, _L("MF SetCurrentMediaType RGB failed."));
      CloseDevice();
      return false;
    }

  IMFMediaType* current = NULL;
  outputstride    = 0;
  outputrotation  = 0;
  if(SUCCEEDED(sourcereader->GetCurrentMediaType((DWORD)MF_SOURCE_READER_FIRST_VIDEO_STREAM, &current)))
    {
      MFGetAttributeSize(current, MF_MT_FRAME_SIZE, &width, &height);

      GUID subtype = GUID_NULL;
      current->GetGUID(MF_MT_SUBTYPE, &subtype);

      // Signed stride: positive = top-down, negative = bottom-up (RGB in system memory often bottom-up).
      UINT32 stride_u = 0;
      if(SUCCEEDED(current->GetUINT32(MF_MT_DEFAULT_STRIDE, &stride_u)))
        {
          outputstride = (int)(INT32)stride_u;
        }
       else
        {
          // RGB without an explicit stride is usually bottom-up in MF system memory.
          const int bpp = (subtype == MFVideoFormat_RGB32) ? 4 : 3;
          outputstride = -((int)width * bpp);
        }

      UINT32 rot = 0;
      if(SUCCEEDED(current->GetUINT32(MF_MT_VIDEO_ROTATION, &rot)))
        {
          outputrotation = rot; // MFVideoRotationFormat: 0, 90, 180, 270 CCW
        }

      current->Release();

      // Remember output layout for CaptureOneFrame conversion.
      outputisrgb32 = (subtype == MFVideoFormat_RGB32);

      // Keep config in sync with the negotiated native/output size.
      if(config)
        {
          config->SetWidth(width);
          config->SetHeight(height);
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOWINDOWSCAMERAMF::GetNativeResolutions(XVECTOR<DIOCAMERARESOLUTION*>& resolutions)
* @brief      Enumerate unique native WxH from IMFSourceReader media types.
* @ingroup    PLATFORM_WINDOWS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSCAMERAMF::GetNativeResolutions(XVECTOR<DIOCAMERARESOLUTION*>& resolutions)
{
  resolutions.DeleteContents();
  resolutions.DeleteAll();

  if(!sourcereader) return false;

  for(DWORD index = 0; ; index++)
    {
      IMFMediaType* native = NULL;
      HRESULT hr = sourcereader->GetNativeMediaType((DWORD)MF_SOURCE_READER_FIRST_VIDEO_STREAM, index, &native);
      if(FAILED(hr) || !native) break;

      UINT32 w = 0;
      UINT32 h = 0;
      if(SUCCEEDED(MFGetAttributeSize(native, MF_MT_FRAME_SIZE, &w, &h)) && w && h)
        {
          bool exists = false;
          for(XDWORD i = 0; i < resolutions.GetSize(); i++)
            {
              DIOCAMERARESOLUTION* r = resolutions.Get(i);
              if(r && r->GetWidth() == (XDWORD)w && r->GetHeight() == (XDWORD)h)
                {
                  exists = true;
                  break;
                }
            }

          if(!exists)
            {
              UINT32 num = 0;
              UINT32 den = 1;
              XDWORD maxfps = 0;
              if(SUCCEEDED(MFGetAttributeRatio(native, MF_MT_FRAME_RATE, &num, &den)) && den)
                {
                  maxfps = (XDWORD)((num + den / 2) / den);
                }

              DIOCAMERARESOLUTION* entry = new DIOCAMERARESOLUTION((XDWORD)w, (XDWORD)h, maxfps);
              if(entry) resolutions.Add(entry);
            }
        }

      native->Release();
    }

  // Ascending by pixel count (stable UI cycle order).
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
* @fn         bool DIOWINDOWSCAMERAMF::CloseDevice()
* @brief      Close device
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSCAMERAMF::CloseDevice()
{
  if(sourcereader) { sourcereader->Release(); sourcereader = NULL; }
  if(mediasource)
    {
      mediasource->Shutdown();
      mediasource->Release();
      mediasource = NULL;
    }

  if(mfstarted)
    {
      MFShutdown();
      mfstarted = false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSCAMERAMF::CaptureOneFrame(DIOCAMERAFRAME& frame)
* @brief      Capture one frame
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSCAMERAMF::CaptureOneFrame(DIOCAMERAFRAME& frame)
{
  if(!sourcereader) return false;
  if(!width || !height) return false;

  DWORD stream = 0;
  DWORD flags  = 0;
  LONGLONG ts  = 0;
  IMFSample* sample = NULL;

  HRESULT hr = sourcereader->ReadSample((DWORD)MF_SOURCE_READER_FIRST_VIDEO_STREAM, 0, &stream, &flags, &ts, &sample);
  if(FAILED(hr) || !sample) return false;

  IMFMediaBuffer* buffer = NULL;
  hr = sample->ConvertToContiguousBuffer(&buffer);
  sample->Release();
  if(FAILED(hr) || !buffer) return false;

  // MF RGB32/RGB24 are BGR(A). Prefer Lock2D (do not mix with IMFMediaBuffer::Lock).
  const XDWORD srcbpp = outputisrgb32 ? 4u : 3u;
  BYTE*  scan0     = NULL;
  LONG   srcstride = 0;
  bool   use2d     = false;
  DWORD  curLen    = 0;

  IMF2DBuffer* buffer2d = NULL;
  if(SUCCEEDED(buffer->QueryInterface(IID_PPV_ARGS(&buffer2d))) && buffer2d)
    {
      BYTE* pbScanline0 = NULL;
      LONG  lPitch      = 0;
      if(SUCCEEDED(buffer2d->Lock2D(&pbScanline0, &lPitch)) && pbScanline0)
        {
          scan0     = pbScanline0;
          srcstride = lPitch;
          use2d     = true;
        }
       else
        {
          buffer2d->Release();
          buffer2d = NULL;
        }
    }

  if(!use2d)
    {
      BYTE* data   = NULL;
      DWORD maxLen = 0;
      hr = buffer->Lock(&data, &maxLen, &curLen);
      if(FAILED(hr) || !data)
        {
          buffer->Release();
          return false;
        }

      // Contiguous Lock(): pointer is the first byte in memory. Bottom-up RGB stores the
      // bottom row there; top-down stores the top row. Build a top-down walk from stride sign.
      const LONG def = outputstride ? (LONG)outputstride : (LONG)(width * srcbpp);
      const LONG abspitch = (def < 0) ? -def : def;
      if(curLen < (DWORD)abspitch * height)
        {
          buffer->Unlock();
          buffer->Release();
          return false;
        }

      if(def < 0)
        {
          // Bottom-up: first memory row is the bottom; point scan0 at the top row.
          scan0     = data + (LONG)(height - 1) * abspitch;
          srcstride = -abspitch;
        }
       else
        {
          scan0     = data;
          srcstride = def;
        }
    }

  // Canonical output: top-down RGB24 (row 0 = top) for preview + FFmpeg.
  const XDWORD dststride = width * 3;
  const XDWORD dstsize   = dststride * height;

  frame.SetWidth(width);
  frame.SetHeight(height);
  frame.SetStride(dststride);
  frame.SetPixelFormat(DIOCAMERA_PIXELFORMAT_RGB24);
  frame.SetTimestamp((XQWORD)(ts / 10000));
  frame.GetBuffer()->Delete();
  frame.GetBuffer()->Resize(dstsize);
  if(frame.GetBuffer()->GetSize() < dstsize)
    {
      if(use2d) { buffer2d->Unlock2D(); buffer2d->Release(); }
       else       buffer->Unlock();
      buffer->Release();
      return false;
    }

  XBYTE* dst = frame.GetBuffer()->Get();

  for(XDWORD y=0; y<height; y++)
    {
      const BYTE* srcrow = scan0 + (LONG)y * srcstride;
      XBYTE*      dstrow = dst + y * dststride;

      for(XDWORD x=0; x<width; x++)
        {
          const BYTE* px = srcrow + x * srcbpp;
          dstrow[x * 3 + 0] = px[2];
          dstrow[x * 3 + 1] = px[1];
          dstrow[x * 3 + 2] = px[0];
        }
    }

  if(use2d)
    {
      buffer2d->Unlock2D();
      buffer2d->Release();
    }
   else
    {
      buffer->Unlock();
    }
  buffer->Release();

  // Device-reported rotation (CCW). Keeps upright mounts consistent across live/record/file.
  XDWORD fw = frame.GetWidth();
  XDWORD fh = frame.GetHeight();
  XDWORD fs = frame.GetStride();
  XBYTE* fb = frame.GetBuffer()->Get();
  if(!fb) return true;

  if(outputrotation == 180)
    {
      XBUFFER tmp;
      tmp.Resize(fs * fh);
      XBYTE* t = tmp.Get();
      if(t)
        {
          for(XDWORD y=0; y<fh; y++)
            {
              const XBYTE* srow = fb + y * fs;
              XBYTE*       drow = t + (fh - 1 - y) * fs;
              for(XDWORD x=0; x<fw; x++)
                {
                  drow[(fw - 1 - x) * 3 + 0] = srow[x * 3 + 0];
                  drow[(fw - 1 - x) * 3 + 1] = srow[x * 3 + 1];
                  drow[(fw - 1 - x) * 3 + 2] = srow[x * 3 + 2];
                }
            }
          memcpy(fb, t, fs * fh);
        }
    }
   else if(outputrotation == 90 || outputrotation == 270)
    {
      const XDWORD nw = fh;
      const XDWORD nh = fw;
      const XDWORD ns = nw * 3;
      XBUFFER tmp;
      tmp.Resize(ns * nh);
      XBYTE* t = tmp.Get();
      if(t)
        {
          for(XDWORD y=0; y<fh; y++)
            {
              for(XDWORD x=0; x<fw; x++)
                {
                  XDWORD nx, ny;
                  if(outputrotation == 90)
                    { nx = y; ny = fw - 1 - x; }
                   else
                    { nx = fh - 1 - y; ny = x; }

                  t[ny * ns + nx * 3 + 0] = fb[y * fs + x * 3 + 0];
                  t[ny * ns + nx * 3 + 1] = fb[y * fs + x * 3 + 1];
                  t[ny * ns + nx * 3 + 2] = fb[y * fs + x * 3 + 2];
                }
            }
          frame.SetWidth(nw);
          frame.SetHeight(nh);
          frame.SetStride(ns);
          frame.GetBuffer()->Delete();
          frame.GetBuffer()->Resize(ns * nh);
          if(frame.GetBuffer()->Get() && frame.GetBuffer()->GetSize() >= ns * nh)
            memcpy(frame.GetBuffer()->Get(), t, ns * nh);
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOWINDOWSCAMERAMF::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOWINDOWSCAMERAMF::Clean()
{
  mediasource    = NULL;
  sourcereader   = NULL;
  width          = 0;
  height         = 0;
  mfstarted      = false;
  outputisrgb32  = false;
  outputstride   = 0;
  outputrotation = 0;
}


#endif
#endif
