/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       GRPVideoFileMP4.cpp
* 
* @class      GRPVIDEOFILEMP4
* @brief      Graphic Video File MP4 class (FFmpeg backend)
* @ingroup    GRAPHIC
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

#include "GRPVideoFileMP4.h"

#include <string.h>

extern "C"
{
  #include "libavcodec/avcodec.h"
  #include "libavformat/avformat.h"
  #include "libavutil/avutil.h"
  #include "libavutil/imgutils.h"
  #include "libavutil/opt.h"
  #include "libswscale/swscale.h"
}

#include "XFactory.h"
#include "XBuffer.h"
#include "XString.h"

#include "GRPProperties.h"
#include "GRPBitmap.h"
#include "GRPFactory.h"
#include "GRP2DColor.h"   // Graphic/2D


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRPVIDEOFILEMP4::GRPVIDEOFILEMP4()
* @brief      Constructor of class
* @ingroup    GRAPHIC
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRPVIDEOFILEMP4::GRPVIDEOFILEMP4()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRPVIDEOFILEMP4::~GRPVIDEOFILEMP4()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    GRAPHIC
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRPVIDEOFILEMP4::~GRPVIDEOFILEMP4()
{
  Close();
  ReleaseAll();
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPVIDEOFILEMP4::Open(XCHAR* path)
* @brief      Open
* @ingroup    GRAPHIC
* 
* @param[in]  path : Path to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILEMP4::Open(XCHAR* path)
{
  if(!path) return false;

  ReleaseAll();

  filepath = path;

  XSTRING xpath = path;
  XBUFFER ascii;
  xpath.ConvertToASCII(ascii);

  #if LIBAVFORMAT_VERSION_MAJOR < 58
  av_register_all();
  #endif

  if(avformat_open_input(&formatctx, ascii.GetPtrChar(), NULL, NULL) < 0) return false;
  if(avformat_find_stream_info(formatctx, NULL) < 0)
    {
      ReleaseAll();
      return false;
    }

  int streamindex = av_find_best_stream(formatctx, AVMEDIA_TYPE_VIDEO, -1, -1, NULL, 0);
  if(streamindex < 0)
    {
      ReleaseAll();
      return false;
    }

  stream = formatctx->streams[streamindex];

  const AVCodec* decoder = avcodec_find_decoder(stream->codecpar->codec_id);
  if(!decoder)
    {
      ReleaseAll();
      return false;
    }

  codecctx = avcodec_alloc_context3(decoder);
  if(!codecctx)
    {
      ReleaseAll();
      return false;
    }

  if(avcodec_parameters_to_context(codecctx, stream->codecpar) < 0)
    {
      ReleaseAll();
      return false;
    }

  if(avcodec_open2(codecctx, decoder, NULL) < 0)
    {
      ReleaseAll();
      return false;
    }

  packet = av_packet_alloc();
  frame  = av_frame_alloc();
  if(!packet || !frame)
    {
      ReleaseAll();
      return false;
    }

  propertys.width      = (XDWORD)codecctx->width;
  propertys.height     = (XDWORD)codecctx->height;
  propertys.codecstr   = GRPVIDEOFILEMP4_DEFAULT_CODEC;
  propertys.pixelformat = GRPPROPERTYMODE_24_RGB_888;

  // Prefer avg, then r; round so 30000/1001 → 30 instead of truncating to 29.
  if(stream->avg_frame_rate.num > 0 && stream->avg_frame_rate.den > 0)
    {
      propertys.framerate = (XDWORD)((stream->avg_frame_rate.num + stream->avg_frame_rate.den / 2) / stream->avg_frame_rate.den);
    }
  if(!propertys.framerate && stream->r_frame_rate.num > 0 && stream->r_frame_rate.den > 0)
    {
      propertys.framerate = (XDWORD)((stream->r_frame_rate.num + stream->r_frame_rate.den / 2) / stream->r_frame_rate.den);
    }
  if(!propertys.framerate && codecctx->framerate.num > 0 && codecctx->framerate.den > 0)
    {
      propertys.framerate = (XDWORD)((codecctx->framerate.num + codecctx->framerate.den / 2) / codecctx->framerate.den);
    }
  if(!propertys.framerate && stream->time_base.num > 0 && stream->time_base.den > 0)
    {
      // time_base 1/N → N fps for our writer
      if(stream->time_base.num == 1) propertys.framerate = (XDWORD)stream->time_base.den;
    }
  if(!propertys.framerate) propertys.framerate = GRPVIDEOFILE_DEFAULTFRAMERATE;

  if(stream->nb_frames > 0) propertys.nframes = (XDWORD)stream->nb_frames;
                       else propertys.nframes = 0;

  isopen             = true;
  iscreate           = false;
  packetindexready   = false;

  EnsurePacketIndex();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPVIDEOFILEMP4::Create(XCHAR* path, GRPVIDEOFILE_PROPERTYS& propertys)
* @brief      Create resource
* @ingroup    GRAPHIC
* 
* @param[in]  path : Path to use.
* @param[in]  propertys : Propertys value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILEMP4::Create(XCHAR* path, GRPVIDEOFILE_PROPERTYS& propertys)
{
  if(!path) return false;
  if(!propertys.width || !propertys.height) return false;

  ReleaseAll();

  this->propertys = propertys;
  filepath        = path;

  if(!this->propertys.framerate) this->propertys.framerate = GRPVIDEOFILE_DEFAULTFRAMERATE;
  if(!this->propertys.bitrate)   this->propertys.bitrate   = GRPVIDEOFILE_DEFAULTBITRATE;
  if(!this->propertys.quality)   this->propertys.quality   = GRPVIDEOFILE_DEFAULTQUALITY;
  if(this->propertys.codecstr.IsEmpty()) this->propertys.codecstr = GRPVIDEOFILEMP4_DEFAULT_CODEC;

  this->propertys.nframes = 0;

  #if LIBAVFORMAT_VERSION_MAJOR < 58
  av_register_all();
  #endif

  XSTRING xpath = path;
  XBUFFER ascii;
  xpath.ConvertToASCII(ascii);

  if(avformat_alloc_output_context2(&formatctx, NULL, "mp4", ascii.GetPtrChar()) < 0 || !formatctx)
    {
      return false;
    }

  if(!SetupEncoder())
    {
      ReleaseAll();
      return false;
    }

  if(!(formatctx->oformat->flags & AVFMT_NOFILE))
    {
      if(avio_open(&formatctx->pb, ascii.GetPtrChar(), AVIO_FLAG_WRITE) < 0)
        {
          ReleaseAll();
          return false;
        }
    }

  if(avformat_write_header(formatctx, NULL) < 0)
    {
      ReleaseAll();
      return false;
    }

  headerwritten = true;
  iscreate      = true;
  isopen        = false;
  framepts      = 0;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPVIDEOFILEMP4::SetupEncoder()
* @brief      Setup encoder
* @ingroup    GRAPHIC
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILEMP4::SetupEncoder()
{
  const AVCodec* encoder = avcodec_find_encoder_by_name("libx264");
  if(!encoder) encoder = avcodec_find_encoder(AV_CODEC_ID_H264);
  if(!encoder) encoder = avcodec_find_encoder(AV_CODEC_ID_MPEG4);
  if(!encoder) return false;

  stream = avformat_new_stream(formatctx, NULL);
  if(!stream) return false;

  codecctx = avcodec_alloc_context3(encoder);
  if(!codecctx) return false;

  codecctx->codec_id      = encoder->id;
  codecctx->codec_type    = AVMEDIA_TYPE_VIDEO;
  codecctx->width         = (int)propertys.width;
  codecctx->height        = (int)propertys.height;
  codecctx->pix_fmt       = AV_PIX_FMT_YUV420P;
  codecctx->time_base.num = 1;
  codecctx->time_base.den = (int)propertys.framerate;
  codecctx->framerate.num = (int)propertys.framerate;
  codecctx->framerate.den = 1;
  codecctx->gop_size      = (int)propertys.framerate;
  codecctx->max_b_frames  = 0;
  codecctx->bit_rate      = (int64_t)propertys.bitrate;

  if(formatctx->oformat->flags & AVFMT_GLOBALHEADER)
    {
      codecctx->flags |= AV_CODEC_FLAG_GLOBAL_HEADER;
    }

  AVDictionary* opts = NULL;
  if(encoder->id == AV_CODEC_ID_H264)
    {
      // ultrafast: interactive capture must not stall the UI thread on 1080p.
      av_dict_set(&opts, "preset", "ultrafast", 0);
      av_dict_set(&opts, "tune", "zerolatency", 0);
    }

  if(avcodec_open2(codecctx, encoder, &opts) < 0)
    {
      av_dict_free(&opts);
      return false;
    }
  av_dict_free(&opts);

  if(encoder->id == AV_CODEC_ID_MPEG4) propertys.codecstr = NL("MP4V");
                                 else propertys.codecstr = GRPVIDEOFILEMP4_DEFAULT_CODEC;

  if(avcodec_parameters_from_context(stream->codecpar, codecctx) < 0) return false;
  stream->time_base = codecctx->time_base;
  // Persist the record FPS so Open() reads the same rate (otherwise avg/r_frame_rate
  // can be unset and playback falls back to GRPVIDEOFILE_DEFAULTFRAMERATE = 25).
  stream->avg_frame_rate = codecctx->framerate;
  stream->r_frame_rate   = codecctx->framerate;

  frame = av_frame_alloc();
  if(!frame) return false;

  frame->format = codecctx->pix_fmt;
  frame->width  = codecctx->width;
  frame->height = codecctx->height;

  if(av_frame_get_buffer(frame, 32) < 0) return false;

  packet = av_packet_alloc();
  if(!packet) return false;

  swsctx = sws_getContext(codecctx->width, codecctx->height, AV_PIX_FMT_RGB24,
                          codecctx->width, codecctx->height, AV_PIX_FMT_YUV420P,
                          SWS_BILINEAR, NULL, NULL, NULL);
  if(!swsctx) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XBYTE* GRPVIDEOFILEMP4::GetDataFrame(XDWORD index_frame, XDWORD& sizeframe)
* @brief      Get data frame
* @ingroup    GRAPHIC
* 
* @param[in]  index_frame : Index frame value.
* @param[in]  sizeframe : Sizeframe value.
* 
* @return     XBYTE* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XBYTE* GRPVIDEOFILEMP4::GetDataFrame(XDWORD index_frame, XDWORD& sizeframe)
{
  sizeframe = 0;

  if(!isopen) return NULL;
  if(!EnsurePacketIndex()) return NULL;
  if(index_frame >= packetindex.GetSize()) return NULL;

  XBUFFER* src = packetindex.Get(index_frame);
  if(!src || !src->GetSize()) return NULL;

  XBYTE* data = GEN_NEW XBYTE[src->GetSize()];
  if(!data) return NULL;

  memcpy(data, src->Get(), src->GetSize());
  sizeframe = src->GetSize();

  return data;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPVIDEOFILEMP4::AddFrame(XBYTE* dataframe, XDWORD dataframesize)
* @brief      Add frame
* @ingroup    GRAPHIC
* 
* @param[in]  dataframe : Dataframe pointer to use.
* @param[in]  dataframesize : Dataframesize value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILEMP4::AddFrame(XBYTE* dataframe, XDWORD dataframesize)
{
  if(!iscreate) return false;
  if(!dataframe || !dataframesize) return false;
  if(!formatctx || !stream || !packet) return false;

  av_packet_unref(packet);

  if(av_new_packet(packet, (int)dataframesize) < 0) return false;
  memcpy(packet->data, dataframe, dataframesize);

  packet->stream_index = stream->index;
  packet->pts          = (int64_t)framepts;
  packet->dts          = (int64_t)framepts;
  packet->duration     = 1;
  packet->flags       |= AV_PKT_FLAG_KEY;

  av_packet_rescale_ts(packet, codecctx->time_base, stream->time_base);

  if(av_interleaved_write_frame(formatctx, packet) < 0)
    {
      av_packet_unref(packet);
      return false;
    }

  av_packet_unref(packet);

  framepts++;
  propertys.nframes++;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRPBITMAP* GRPVIDEOFILEMP4::GetBitmapFrame(XDWORD index_frame)
* @brief      Get bitmap frame
* @ingroup    GRAPHIC
* 
* @param[in]  index_frame : Index frame value.
* 
* @return     GRPBITMAP* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRPBITMAP* GRPVIDEOFILEMP4::GetBitmapFrame(XDWORD index_frame)
{
  XBUFFER rgb;
  XDWORD  width  = 0;
  XDWORD  height = 0;

  if(!DecodePacketToRGB(index_frame, rgb, width, height)) return NULL;
  if(!rgb.GetSize() || !width || !height) return NULL;

  // Top-down RGB from sws_scale → positive AGG stride (isbufferinverse=true) so row_ptr(0)
  // matches memory row 0. Default false uses DIB bottom-up and flips playback vs encode.
  GRPBITMAP* bitmap = GRPFACTORY::GetInstance().CreateBitmap((int)width, (int)height, GRPPROPERTYMODE_24_RGB_888, true);
  if(!bitmap) return NULL;

  XBYTE* dst = bitmap->GetBuffer();
  if(!dst)
    {
      GRPFACTORY::GetInstance().DeleteBitmap(bitmap);
      return NULL;
    }

  memcpy(dst, rgb.Get(), rgb.GetSize());

  return bitmap;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPVIDEOFILEMP4::AddBitmapFrame(GRPBITMAP* bitmap)
* @brief      Add bitmap frame
* @ingroup    GRAPHIC
* 
* @param[in]  bitmap : Bitmap pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILEMP4::AddBitmapFrame(GRPBITMAP* bitmap)
{
  if(!iscreate) return false;
  if(!bitmap) return false;
  if(!codecctx || !frame || !swsctx || !packet) return false;

  if((XDWORD)bitmap->GetWidth() != propertys.width || (XDWORD)bitmap->GetHeight() != propertys.height) return false;

  if(av_frame_make_writable(frame) < 0) return false;

  XDWORD rgbsize = propertys.width * propertys.height * 3;
  XBYTE* rgb     = NULL;
  bool   owned   = false;

  if(bitmap->GetMode() == GRPPROPERTYMODE_24_RGB_888 && bitmap->GetBuffer() && (XDWORD)bitmap->GetBufferSize() >= rgbsize)
    {
      rgb = bitmap->GetBuffer();
    }
   else
    {
      rgb = GEN_NEW XBYTE[rgbsize];
      if(!rgb) return false;
      owned = true;

      XDWORD index = 0;
      for(XDWORD y=0; y<propertys.height; y++)
        {
          for(XDWORD x=0; x<propertys.width; x++)
            {
              GRP2DCOLOR_RGBA8* color = (GRP2DCOLOR_RGBA8*)bitmap->GetPixel((int)x, (int)y);
              rgb[index + 0] = color->r;
              rgb[index + 1] = color->g;
              rgb[index + 2] = color->b;
              index += 3;
            }
        }
    }

  // Match AGG buffer orientation: isbufferinverse=true → top-down; false → DIB bottom-up
  // (first memory row is the bottom). Always feed FFmpeg a top-down RGB walk.
  const int rowbytes = (int)(propertys.width * 3);
  const uint8_t* srcslice[4]  = { NULL, NULL, NULL, NULL };
  int            srcstride[4] = { 0, 0, 0, 0 };

  if(bitmap->IsBufferInverse())
    {
      srcslice[0]  = rgb;
      srcstride[0] = rowbytes;
    }
   else
    {
      srcslice[0]  = rgb + (propertys.height - 1) * (XDWORD)rowbytes;
      srcstride[0] = -rowbytes;
    }

  sws_scale(swsctx, srcslice, srcstride, 0, codecctx->height, frame->data, frame->linesize);

  if(owned) GEN_DELETE_ARRAY rgb;

  frame->pts = (int64_t)framepts;

  if(avcodec_send_frame(codecctx, frame) < 0) return false;

  while(true)
    {
      av_packet_unref(packet);
      int ret = avcodec_receive_packet(codecctx, packet);
      if(ret == AVERROR(EAGAIN) || ret == AVERROR_EOF) break;
      if(ret < 0) return false;

      packet->stream_index = stream->index;
      av_packet_rescale_ts(packet, codecctx->time_base, stream->time_base);

      if(av_interleaved_write_frame(formatctx, packet) < 0)
        {
          av_packet_unref(packet);
          return false;
        }
    }

  framepts++;
  propertys.nframes++;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPVIDEOFILEMP4::WriteEncodedPacket()
* @brief      Write encoded packet
* @ingroup    GRAPHIC
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILEMP4::WriteEncodedPacket()
{
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPVIDEOFILEMP4::EnsurePacketIndex()
* @brief      Ensure packet index
* @ingroup    GRAPHIC
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILEMP4::EnsurePacketIndex()
{
  if(packetindexready) return true;
  if(!formatctx || !stream || !packet) return false;

  packetindex.DeleteContents();
  packetindex.DeleteAll();

  if(av_seek_frame(formatctx, stream->index, 0, AVSEEK_FLAG_BACKWARD) < 0)
    {
      // continue anyway for non-seekable streams
    }

  avcodec_flush_buffers(codecctx);

  while(av_read_frame(formatctx, packet) >= 0)
    {
      if(packet->stream_index == stream->index)
        {
          XBUFFER* buf = GEN_NEW XBUFFER();
          if(buf)
            {
              buf->Add(packet->data, (XDWORD)packet->size);
              packetindex.Add(buf);
            }
        }

      av_packet_unref(packet);
    }

  propertys.nframes = packetindex.GetSize();
  packetindexready  = true;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPVIDEOFILEMP4::DecodePacketToRGB(XDWORD index_frame, XBUFFER& rgb, XDWORD& width, XDWORD& height)
* @brief      Decode packet to RGB
* @ingroup    GRAPHIC
* 
* @param[in]  index_frame : Index frame value.
* @param[out] rgb : Rgb value.
* @param[out] width : Width value.
* @param[out] height : Height value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILEMP4::DecodePacketToRGB(XDWORD index_frame, XBUFFER& rgb, XDWORD& width, XDWORD& height)
{
  width  = 0;
  height = 0;
  rgb.Empty();

  if(!isopen || !codecctx || !frame || !packet) return false;
  if(!EnsurePacketIndex()) return false;
  if(index_frame >= packetindex.GetSize()) return false;

  if(av_seek_frame(formatctx, stream->index, 0, AVSEEK_FLAG_BACKWARD) < 0)
    {
    }

  avcodec_flush_buffers(codecctx);

  XDWORD current = 0;
  bool   gotframe = false;

  while(av_read_frame(formatctx, packet) >= 0)
    {
      if(packet->stream_index != stream->index)
        {
          av_packet_unref(packet);
          continue;
        }

      if(current < index_frame)
        {
          // Still feed decoder to keep state, but skip output until target.
          avcodec_send_packet(codecctx, packet);
          while(avcodec_receive_frame(codecctx, frame) == 0)
            {
              // discard
            }
          av_packet_unref(packet);
          current++;
          continue;
        }

      if(avcodec_send_packet(codecctx, packet) < 0)
        {
          av_packet_unref(packet);
          return false;
        }

      int ret = avcodec_receive_frame(codecctx, frame);
      av_packet_unref(packet);

      if(ret == AVERROR(EAGAIN))
        {
          current++;
          continue;
        }
      if(ret < 0) return false;

      gotframe = true;
      break;
    }

  if(!gotframe) return false;

  SwsContext* local_sws = sws_getContext(frame->width, frame->height, (AVPixelFormat)frame->format,
                                         frame->width, frame->height, AV_PIX_FMT_RGB24,
                                         SWS_BILINEAR, NULL, NULL, NULL);
  if(!local_sws) return false;

  XDWORD rgbsz = (XDWORD)(frame->width * frame->height * 3);
  rgb.Resize(rgbsz);

  uint8_t* dstslice[4]  = { rgb.Get(), NULL, NULL, NULL };
  int      dststride[4] = { frame->width * 3, 0, 0, 0 };

  sws_scale(local_sws, frame->data, frame->linesize, 0, frame->height, dstslice, dststride);
  sws_freeContext(local_sws);

  width  = (XDWORD)frame->width;
  height = (XDWORD)frame->height;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPVIDEOFILEMP4::Close()
* @brief      Close
* @ingroup    GRAPHIC
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILEMP4::Close()
{
  if(iscreate && formatctx && headerwritten)
    {
      if(codecctx)
        {
          avcodec_send_frame(codecctx, NULL);
          while(true)
            {
              av_packet_unref(packet);
              int ret = avcodec_receive_packet(codecctx, packet);
              if(ret == AVERROR_EOF || ret == AVERROR(EAGAIN)) break;
              if(ret < 0) break;

              packet->stream_index = stream->index;
              av_packet_rescale_ts(packet, codecctx->time_base, stream->time_base);
              av_interleaved_write_frame(formatctx, packet);
            }
        }

      av_write_trailer(formatctx);
    }

  ReleaseAll();

  iscreate        = false;
  isopen          = false;
  headerwritten   = false;
  packetindexready = false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRPVIDEOFILEMP4::ReleaseAll()
* @brief      Release all
* @ingroup    GRAPHIC
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRPVIDEOFILEMP4::ReleaseAll()
{
  packetindex.DeleteContents();
  packetindex.DeleteAll();
  packetindexready = false;

  if(swsctx)
    {
      sws_freeContext(swsctx);
      swsctx = NULL;
    }

  if(framebgr)
    {
      av_frame_free(&framebgr);
      framebgr = NULL;
    }

  if(frame)
    {
      av_frame_free(&frame);
      frame = NULL;
    }

  if(packet)
    {
      av_packet_free(&packet);
      packet = NULL;
    }

  if(codecctx)
    {
      avcodec_free_context(&codecctx);
      codecctx = NULL;
    }

  if(formatctx)
    {
      if(iscreate && !(formatctx->oformat->flags & AVFMT_NOFILE) && formatctx->pb)
        {
          avio_closep(&formatctx->pb);
        }

      if(isopen)
        {
          avformat_close_input(&formatctx);
        }
       else
        {
          avformat_free_context(formatctx);
        }

      formatctx = NULL;
    }

  stream = NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRPVIDEOFILEMP4::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    GRAPHIC
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRPVIDEOFILEMP4::Clean()
{
  iscreate         = false;
  isopen           = false;
  headerwritten    = false;
  framepts         = 0;
  formatctx        = NULL;
  codecctx         = NULL;
  stream           = NULL;
  frame            = NULL;
  framebgr         = NULL;
  packet           = NULL;
  swsctx           = NULL;
  packetindexready = false;
}
