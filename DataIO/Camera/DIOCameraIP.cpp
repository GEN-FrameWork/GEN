/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOCameraIP.cpp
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

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"



#ifdef DIO_CAMERA_ACTIVE
#ifdef DIO_CAMERA_IP_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOFactory.h"
#include "DIOStream.h"
#include "DIOStreamTCPIPConfig.h"

#ifdef THIRDPARTYLIBRARIES_JPEGLIB_ACTIVE
extern "C" {
#include "jpeglib.h"
}
#include <setjmp.h>
#endif

#include "DIOCameraIP.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCAMERAIP::DIOCAMERAIP()
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCAMERAIP::DIOCAMERAIP()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCAMERAIP::~DIOCAMERAIP()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCAMERAIP::~DIOCAMERAIP()
{
  End();
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCAMERAIP::OpenDevice()
* @brief      Open device (GEN session only; IP cameras are not exclusively lockable)
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCAMERAIP::OpenDevice()
{
  if(!config) return false;
  if(config->GetURI()->IsEmpty())
    {
      SetLastError(10, _L("IP camera URI is empty."));
      return false;
    }

  // IP cameras cannot be exclusively locked against other network clients.
  // Activate/Deactivate still own this GEN session only.

  DIOSTREAMTCPIPCONFIG* tcpconfig = GEN_NEW DIOSTREAMTCPIPCONFIG();
  if(!tcpconfig) return false;

  XSTRING uri = (*config->GetURI());
  XSTRING host;
  XWORD   port = 80;
  XSTRING path = _L("/");

  int scheme = uri.Find(_L("://"), true);
  XSTRING rest = uri;
  if(scheme >= 0) rest.DeleteCharacters(0, (XDWORD)scheme + 3);

  int slash = rest.Find(_L("/"), true);
  XSTRING hostport = rest;
  if(slash >= 0)
    {
      path = rest;
      path.DeleteCharacters(0, (XDWORD)slash);
      hostport.DeleteCharacters((XDWORD)slash, hostport.GetSize() - (XDWORD)slash);
    }

  int colon = hostport.Find(_L(":"), true);
  if(colon >= 0)
    {
      XSTRING sport = hostport;
      sport.DeleteCharacters(0, (XDWORD)colon + 1);
      host = hostport;
      host.DeleteCharacters((XDWORD)colon, host.GetSize() - (XDWORD)colon);
      int p = sport.ConvertToInt();
      if(p > 0) port = (XWORD)p;
    }
  else
    {
      host = hostport;
    }

  tcpconfig->SetMode(DIOSTREAMMODE_CLIENT);
  (*tcpconfig->GetRemoteURL()) = host;
  tcpconfig->SetRemotePort(port);

  stream = GEN_DIOFACTORY.CreateStreamIO(tcpconfig);
  if(!stream)
    {
      GEN_DELETE tcpconfig;
      SetLastError(11, _L("Could not create TCP stream for IP camera."));
      return false;
    }

  // Stream keeps config pointer in GEN pattern.
  if(!stream->Open())
    {
      GEN_DIOFACTORY.DeleteStreamIO(stream);
      stream = NULL;
      SetLastError(12, _L("Could not connect to IP camera."));
      return false;
    }

  stream->WaitToConnected(5000);

  XSTRING request;
  request.Format(_L("GET %s HTTP/1.1\r\nHost: %s\r\nConnection: keep-alive\r\n\r\n"), path.Get(), host.Get());
  stream->WriteStr(request);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCAMERAIP::CloseDevice()
* @brief      Close device
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCAMERAIP::CloseDevice()
{
  if(stream)
    {
      stream->Close();
      GEN_DIOFACTORY.DeleteStreamIO(stream);
      stream = NULL;
    }

  readcache.Delete();
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCAMERAIP::CaptureOneFrame(DIOCAMERAFRAME& frame)
* @brief      Capture one frame
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCAMERAIP::CaptureOneFrame(DIOCAMERAFRAME& frame)
{
  if(!stream) return false;

  XBYTE  tmp[4096];
  XDWORD n = stream->Read(tmp, sizeof(tmp));
  if(n) readcache.Add(tmp, n);

  XBYTE* data = readcache.Get();
  XDWORD size = readcache.GetSize();
  if(!data || size < 4) return false;

  XDWORD start = (XDWORD)-1;
  for(XDWORD i=0; i+1<size; i++)
    {
      if(data[i] == 0xFF && data[i+1] == 0xD8) { start = i; break; }
    }
  if(start == (XDWORD)-1) return false;

  XDWORD end = (XDWORD)-1;
  for(XDWORD i=start+2; i+1<size; i++)
    {
      if(data[i] == 0xFF && data[i+1] == 0xD9) { end = i + 2; break; }
    }
  if(end == (XDWORD)-1) return false;

  XBUFFER jpeg;
  jpeg.Add(data + start, end - start);
  readcache.Extract(NULL, 0, end);

  const bool want_mjpeg = (config && config->GetPixelFormat() == DIOCAMERA_PIXELFORMAT_MJPEG_COMPRESSED);

  if(want_mjpeg)
    {
      frame.SetWidth(config ? config->GetWidth() : 0);
      frame.SetHeight(config ? config->GetHeight() : 0);
      frame.SetStride(0);
      frame.SetPixelFormat(DIOCAMERA_PIXELFORMAT_MJPEG_COMPRESSED);
      frame.GetBuffer()->Delete();
      frame.GetBuffer()->Add(jpeg);
      return true;
    }

  #ifdef THIRDPARTYLIBRARIES_JPEGLIB_ACTIVE
  return DecodeJPEGToRGB24(jpeg, frame);
  #else
  frame.SetPixelFormat(DIOCAMERA_PIXELFORMAT_MJPEG_COMPRESSED);
  frame.GetBuffer()->Delete();
  frame.GetBuffer()->Add(jpeg);
  return true;
  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCAMERAIP::ReadUntil(XBUFFER& out, XBYTE* marker, XDWORD markersize, XDWORD maxbytes)
* @brief      Read until
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCAMERAIP::ReadUntil(XBUFFER& out, XBYTE* marker, XDWORD markersize, XDWORD maxbytes)
{
  (void)out; (void)marker; (void)markersize; (void)maxbytes;
  return false;
}


#ifdef THIRDPARTYLIBRARIES_JPEGLIB_ACTIVE
struct DIOCAMERAIP_JPEG_ERROR
{
  struct jpeg_error_mgr pub;
  jmp_buf setjmp_buffer;
};

#endif


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCAMERAIP::DecodeJPEGToRGB24(XBUFFER& jpeg, DIOCAMERAFRAME& frame)
* @brief      Decode JPEG to RGB24
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCAMERAIP::DecodeJPEGToRGB24(XBUFFER& jpeg, DIOCAMERAFRAME& frame)
{
  #ifndef THIRDPARTYLIBRARIES_JPEGLIB_ACTIVE
  (void)jpeg; (void)frame;
  return false;
  #else
  if(!jpeg.GetSize()) return false;

  struct jpeg_decompress_struct cinfo;
  DIOCAMERAIP_JPEG_ERROR jerr;
  cinfo.err = jpeg_std_error(&jerr.pub);
  jerr.pub.error_exit = DIOCAMERAIP::DIOCAMERAIP_JPEG_error_exit;
  if(setjmp(jerr.setjmp_buffer))
    {
      jpeg_destroy_decompress(&cinfo);
      return false;
    }

  jpeg_create_decompress(&cinfo);
  jpeg_mem_src(&cinfo, jpeg.Get(), jpeg.GetSize());
  if(jpeg_read_header(&cinfo, TRUE) != JPEG_HEADER_OK)
    {
      jpeg_destroy_decompress(&cinfo);
      return false;
    }

  cinfo.out_color_space = JCS_RGB;
  jpeg_start_decompress(&cinfo);

  XDWORD width  = cinfo.output_width;
  XDWORD height = cinfo.output_height;
  XDWORD stride = width * 3;

  frame.SetWidth(width);
  frame.SetHeight(height);
  frame.SetStride(stride);
  frame.SetPixelFormat(DIOCAMERA_PIXELFORMAT_RGB24);
  frame.GetBuffer()->Delete();
  frame.GetBuffer()->Resize(stride * height);

  JSAMPROW rowptr[1];
  XBYTE* out = frame.GetBuffer()->Get();
  while(cinfo.output_scanline < cinfo.output_height)
    {
      rowptr[0] = out + cinfo.output_scanline * stride;
      jpeg_read_scanlines(&cinfo, rowptr, 1);
    }

  jpeg_finish_decompress(&cinfo);
  jpeg_destroy_decompress(&cinfo);
  return true;
  #endif
}


void DIOCAMERAIP::DIOCAMERAIP_JPEG_error_exit(j_common_ptr cinfo)
{
  DIOCAMERAIP_JPEG_ERROR* err = (DIOCAMERAIP_JPEG_ERROR*)cinfo->err;
  longjmp(err->setjmp_buffer, 1);
}
/**-------------------------------------------------------------------------------------------------------------------
* 

* @fn         void DIOCAMERAIP::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERAIP::Clean()
{
  stream = NULL;
}

#endif
#endif
