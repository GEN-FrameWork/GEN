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

#include <stdlib.h>
#include <string.h>

extern "C"
{
  #include "libavcodec/avcodec.h"
  #include "libavformat/avformat.h"
  #include "libavutil/avutil.h"
  #include "libavutil/channel_layout.h"
  #include "libavutil/imgutils.h"
  #include "libavutil/opt.h"
  #include "libavutil/samplefmt.h"
  #include "libswresample/swresample.h"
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

  // Container/stream duration → frame count when nb_frames is missing (common for MP4).
  // Avoids a full packet index just to show list duration / timeline totals.
  if(!propertys.nframes && propertys.framerate)
    {
      double secs = 0.0;
      if(stream->duration != AV_NOPTS_VALUE && stream->duration > 0 &&
         stream->time_base.den > 0)
        {
          secs = (double)stream->duration * av_q2d(stream->time_base);
        }
       else if(formatctx->duration != AV_NOPTS_VALUE && formatctx->duration > 0)
        {
          secs = (double)formatctx->duration / (double)AV_TIME_BASE;
        }
      if(secs > 0.0)
        {
          propertys.nframes = (XDWORD)(secs * (double)propertys.framerate + 0.5);
        }
    }

  {
    int astreamindex = av_find_best_stream(formatctx, AVMEDIA_TYPE_AUDIO, -1, -1, NULL, 0);
    if(astreamindex >= 0)
      {
        AVStream* astream = formatctx->streams[astreamindex];
        propertys.hasaudio = true;
        if(astream && astream->codecpar)
          {
            propertys.audiosamplerate = (XDWORD)astream->codecpar->sample_rate;
            #if LIBAVUTIL_VERSION_MAJOR >= 57
            propertys.audiochannels   = (XDWORD)astream->codecpar->ch_layout.nb_channels;
            #else
            propertys.audiochannels   = (XDWORD)astream->codecpar->channels;
            #endif
            if(!propertys.audiochannels) propertys.audiochannels = GRPVIDEOFILE_DEFAULTAUDIOCHANNELS;
            if(astream->codecpar->bit_rate > 0) propertys.audiobitrate = (XDWORD)astream->codecpar->bit_rate;
          }
        if(propertys.audiocodecstr.IsEmpty()) propertys.audiocodecstr = GRPVIDEOFILEMP4_DEFAULT_AUDIOCODEC;
      }
     else
      {
        propertys.hasaudio = false;
      }
  }

  isopen             = true;
  iscreate           = false;
  packetindexready   = false;

  // Packet index is built lazily on first frame decode (EnsurePacketIndex).
  // Open stays cheap so UI list probes can read nframes/fps without demuxing the whole file.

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

  if(this->propertys.hasaudio)
    {
      if(!this->propertys.audiosamplerate) this->propertys.audiosamplerate = GRPVIDEOFILE_DEFAULTAUDIOSAMPLERATE;
      if(!this->propertys.audiochannels)   this->propertys.audiochannels   = GRPVIDEOFILE_DEFAULTAUDIOCHANNELS;
      if(!this->propertys.audiobitrate)    this->propertys.audiobitrate    = GRPVIDEOFILE_DEFAULTAUDIOBITRATE;
      if(this->propertys.audiocodecstr.IsEmpty()) this->propertys.audiocodecstr = GRPVIDEOFILEMP4_DEFAULT_AUDIOCODEC;
    }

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
  audiopts      = 0;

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

  if(propertys.hasaudio)
    {
      if(!SetupAudioEncoder()) return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool GRPVIDEOFILEMP4::SetupAudioEncoder()
* @brief      Setup AAC audio encoder + S16LE→FLTP resampler
* @ingroup    GRAPHIC
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILEMP4::SetupAudioEncoder()
{
  const AVCodec* encoder = avcodec_find_encoder(AV_CODEC_ID_AAC);
  if(!encoder) encoder = avcodec_find_encoder_by_name("aac");
  if(!encoder) return false;

  audiostream = avformat_new_stream(formatctx, NULL);
  if(!audiostream) return false;

  audiocodecctx = avcodec_alloc_context3(encoder);
  if(!audiocodecctx) return false;

  audiocodecctx->codec_id   = encoder->id;
  audiocodecctx->codec_type = AVMEDIA_TYPE_AUDIO;
  audiocodecctx->sample_fmt = AV_SAMPLE_FMT_FLTP;
  audiocodecctx->sample_rate = (int)propertys.audiosamplerate;
  audiocodecctx->bit_rate    = (int64_t)propertys.audiobitrate;
  audiocodecctx->time_base.num = 1;
  audiocodecctx->time_base.den = audiocodecctx->sample_rate;

  av_channel_layout_default(&audiocodecctx->ch_layout, (int)propertys.audiochannels);

  if(formatctx->oformat->flags & AVFMT_GLOBALHEADER)
    {
      audiocodecctx->flags |= AV_CODEC_FLAG_GLOBAL_HEADER;
    }

  if(avcodec_open2(audiocodecctx, encoder, NULL) < 0) return false;

  if(avcodec_parameters_from_context(audiostream->codecpar, audiocodecctx) < 0) return false;
  audiostream->time_base = audiocodecctx->time_base;

  propertys.audiocodecstr = GRPVIDEOFILEMP4_DEFAULT_AUDIOCODEC;

  audioframe = av_frame_alloc();
  if(!audioframe) return false;

  audioframe->format      = audiocodecctx->sample_fmt;
  audioframe->sample_rate = audiocodecctx->sample_rate;
  audioframe->nb_samples  = audiocodecctx->frame_size > 0 ? audiocodecctx->frame_size : 1024;
  if(av_channel_layout_copy(&audioframe->ch_layout, &audiocodecctx->ch_layout) < 0) return false;
  if(av_frame_get_buffer(audioframe, 0) < 0) return false;

  AVChannelLayout inch  = {};
  AVChannelLayout outch = {};
  av_channel_layout_default(&inch, (int)propertys.audiochannels);
  av_channel_layout_default(&outch, (int)propertys.audiochannels);

  if(swr_alloc_set_opts2(&swrctx,
                         &outch, AV_SAMPLE_FMT_FLTP, (int)propertys.audiosamplerate,
                         &inch,  AV_SAMPLE_FMT_S16,  (int)propertys.audiosamplerate,
                         0, NULL) < 0)
    {
      av_channel_layout_uninit(&inch);
      av_channel_layout_uninit(&outch);
      return false;
    }

  av_channel_layout_uninit(&inch);
  av_channel_layout_uninit(&outch);

  if(swr_init(swrctx) < 0) return false;

  audiopending.Delete();
  audiopts = 0;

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
* @fn         bool GRPVIDEOFILEMP4::DecodeAudioPCM(XBUFFER& pcm, XDWORD& samplerate, XDWORD& channels)
* @brief      Decode the file's audio track to interleaved S16LE (independent demux; safe during video decode).
* @ingroup    GRAPHIC
*
*---------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILEMP4::DecodeAudioPCM(XBUFFER& pcm, XDWORD& samplerate, XDWORD& channels)
{
  pcm.Delete();
  samplerate = 0;
  channels   = 0;

  if(filepath.IsEmpty()) return false;

  XSTRING xpath = filepath;
  XBUFFER ascii;
  xpath.ConvertToASCII(ascii);

  AVFormatContext*  fmt   = NULL;
  AVCodecContext*   adec  = NULL;
  SwrContext*       swr   = NULL;
  AVPacket*         pkt   = NULL;
  AVFrame*          afr   = NULL;
  AVFrame*          s16fr = NULL;

  if(avformat_open_input(&fmt, ascii.GetPtrChar(), NULL, NULL) < 0) return false;
  if(avformat_find_stream_info(fmt, NULL) < 0)
    {
      avformat_close_input(&fmt);
      return false;
    }

  int aidx = av_find_best_stream(fmt, AVMEDIA_TYPE_AUDIO, -1, -1, NULL, 0);
  if(aidx < 0)
    {
      avformat_close_input(&fmt);
      return false;
    }

  AVStream* ast = fmt->streams[aidx];
  const AVCodec* decoder = avcodec_find_decoder(ast->codecpar->codec_id);
  if(!decoder)
    {
      avformat_close_input(&fmt);
      return false;
    }

  adec = avcodec_alloc_context3(decoder);
  if(!adec || avcodec_parameters_to_context(adec, ast->codecpar) < 0 || avcodec_open2(adec, decoder, NULL) < 0)
    {
      if(adec) avcodec_free_context(&adec);
      avformat_close_input(&fmt);
      return false;
    }

  samplerate = (XDWORD)(adec->sample_rate > 0 ? adec->sample_rate : 48000);
  #if LIBAVUTIL_VERSION_MAJOR >= 57
  channels = (XDWORD)adec->ch_layout.nb_channels;
  #else
  channels = (XDWORD)adec->channels;
  #endif
  if(!channels)   channels = 2;
  // OpenAL / standard PCM playback supports mono (1) and stereo (2); downmix 5.1/multichannel cleanly via libswresample.
  if(channels > 2) channels = 2;

  AVChannelLayout outch = {};
  av_channel_layout_default(&outch, (int)channels);

  if(swr_alloc_set_opts2(&swr,
                         &outch, AV_SAMPLE_FMT_S16, (int)samplerate,
                         &adec->ch_layout, adec->sample_fmt, adec->sample_rate,
                         0, NULL) < 0 || swr_init(swr) < 0)
    {
      av_channel_layout_uninit(&outch);
      avcodec_free_context(&adec);
      avformat_close_input(&fmt);
      return false;
    }
  av_channel_layout_uninit(&outch);

  pkt   = av_packet_alloc();
  afr   = av_frame_alloc();
  s16fr = av_frame_alloc();
  if(!pkt || !afr || !s16fr)
    {
      if(pkt) av_packet_free(&pkt);
      if(afr) av_frame_free(&afr);
      if(s16fr) av_frame_free(&s16fr);
      swr_free(&swr);
      avcodec_free_context(&adec);
      avformat_close_input(&fmt);
      return false;
    }

  // Accumulate PCM in a geometrically grown buffer to avoid O(N^2) XBUFFER::Add reallocations on long clips.
  size_t raw_cap  = 256 * 1024;
  if(fmt->duration > 0)
    {
      XQWORD est_samples = (((XQWORD)fmt->duration * (XQWORD)samplerate) / (XQWORD)AV_TIME_BASE) + (XQWORD)samplerate;
      XQWORD est_bytes   = est_samples * (XQWORD)channels * (XQWORD)sizeof(XWORD);
      if(est_bytes > raw_cap && est_bytes < (XQWORD)0x7FFFFFFFU)
        {
          raw_cap = (size_t)est_bytes;
        }
    }

  size_t raw_used = 0;
  XBYTE* raw_buf  = (XBYTE*)malloc(raw_cap);
  if(!raw_buf)
    {
      av_frame_free(&s16fr);
      av_frame_free(&afr);
      av_packet_free(&pkt);
      swr_free(&swr);
      avcodec_free_context(&adec);
      avformat_close_input(&fmt);
      return false;
    }

  auto append_bytes = [&](const XBYTE* data, size_t nbytes) -> bool
    {
      if(!data || !nbytes) return true;
      if(raw_used + nbytes > raw_cap)
        {
          size_t new_cap = raw_cap * 2;
          while(new_cap < raw_used + nbytes) new_cap *= 2;
          XBYTE* nb = (XBYTE*)realloc(raw_buf, new_cap);
          if(!nb) return false;
          raw_buf = nb;
          raw_cap = new_cap;
        }
      memcpy(raw_buf + raw_used, data, nbytes);
      raw_used += nbytes;
      return true;
    };

  auto append_frame = [&](AVFrame* decoded) -> bool
    {
      if(!decoded || !decoded->nb_samples) return true;

      int out_samples = swr_get_out_samples(swr, decoded->nb_samples);
      if(out_samples <= 0) out_samples = decoded->nb_samples;

      s16fr->format      = AV_SAMPLE_FMT_S16;
      s16fr->sample_rate = (int)samplerate;
      s16fr->nb_samples  = out_samples;
      #if LIBAVUTIL_VERSION_MAJOR >= 57
      av_channel_layout_default(&s16fr->ch_layout, (int)channels);
      #else
      s16fr->channel_layout = av_get_default_channel_layout((int)channels);
      s16fr->channels = (int)channels;
      #endif

      if(av_frame_get_buffer(s16fr, 0) < 0) return false;

      int got = swr_convert(swr, s16fr->data, out_samples,
                            (const uint8_t**)decoded->extended_data, decoded->nb_samples);
      if(got < 0) return false;
      bool ok = true;
      if(got > 0)
        {
          const size_t nbytes = (size_t)got * (size_t)channels * sizeof(XWORD);
          ok = append_bytes(s16fr->data[0], nbytes);
        }

      av_frame_unref(s16fr);
      return ok;
    };

  while(av_read_frame(fmt, pkt) >= 0)
    {
      if(pkt->stream_index != aidx)
        {
          av_packet_unref(pkt);
          continue;
        }

      if(avcodec_send_packet(adec, pkt) < 0)
        {
          av_packet_unref(pkt);
          continue;
        }
      av_packet_unref(pkt);

      while(true)
        {
          int ret = avcodec_receive_frame(adec, afr);
          if(ret == AVERROR(EAGAIN) || ret == AVERROR_EOF) break;
          if(ret < 0) break;
          if(!append_frame(afr)) break;
          av_frame_unref(afr);
        }
    }

  // Drain decoder + swr.
  avcodec_send_packet(adec, NULL);
  while(true)
    {
      int ret = avcodec_receive_frame(adec, afr);
      if(ret == AVERROR_EOF || ret == AVERROR(EAGAIN)) break;
      if(ret < 0) break;
      append_frame(afr);
      av_frame_unref(afr);
    }

  {
    int delay = swr_get_delay(swr, samplerate);
    if(delay > 0)
      {
        s16fr->format      = AV_SAMPLE_FMT_S16;
        s16fr->sample_rate = (int)samplerate;
        s16fr->nb_samples  = delay;
        #if LIBAVUTIL_VERSION_MAJOR >= 57
        av_channel_layout_default(&s16fr->ch_layout, (int)channels);
        #else
        s16fr->channel_layout = av_get_default_channel_layout((int)channels);
        s16fr->channels = (int)channels;
        #endif
        if(av_frame_get_buffer(s16fr, 0) >= 0)
          {
            int got = swr_convert(swr, s16fr->data, delay, NULL, 0);
            if(got > 0)
              {
                const size_t nbytes = (size_t)got * (size_t)channels * sizeof(XWORD);
                append_bytes(s16fr->data[0], nbytes);
              }
          }
        av_frame_unref(s16fr);
      }
  }

  if(raw_used > 0 && raw_used <= (size_t)0x7FFFFFFFU)
    {
      pcm.Add(raw_buf, (XDWORD)raw_used);
    }
  free(raw_buf);

  av_frame_free(&s16fr);
  av_frame_free(&afr);
  av_packet_free(&pkt);
  swr_free(&swr);
  avcodec_free_context(&adec);
  avformat_close_input(&fmt);

  return pcm.GetSize() > 0;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool GRPVIDEOFILEMP4::AddAudioSamples(XBYTE* pcm, XDWORD nbytes, XDWORD nsamples, XDWORD samplerate, XDWORD channels)
* @brief      Add interleaved S16LE PCM samples (buffered to AAC frame_size)
* @ingroup    GRAPHIC
*
* @param[in]  pcm : Interleaved S16LE PCM pointer.
* @param[in]  nbytes : Byte size of pcm.
* @param[in]  nsamples : Sample frames (per channel).
* @param[in]  samplerate : Sample rate in Hz.
* @param[in]  channels : Channel count.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILEMP4::AddAudioSamples(XBYTE* pcm, XDWORD nbytes, XDWORD nsamples, XDWORD samplerate, XDWORD channels)
{
  if(!iscreate) return false;
  if(!propertys.hasaudio || !audiocodecctx || !audioframe || !swrctx || !audiostream) return false;
  if(!pcm || !nbytes || !nsamples || !samplerate || !channels) return false;

  if(samplerate != propertys.audiosamplerate) return false;

  XDWORD expected = nsamples * channels * sizeof(XWORD);
  if(nbytes < expected) return false;

  // Accept mono↔stereo by up/down-mix into the encoder layout (common WASAPI vs config mismatch).
  if(channels == propertys.audiochannels)
    {
      audiopending.Add(pcm, expected);
    }
  else if(channels == 1 && propertys.audiochannels == 2)
    {
      const XWORD* src = (const XWORD*)pcm;
      for(XDWORD i=0; i<nsamples; i++)
        {
          XWORD s = src[i];
          audiopending.Add((XBYTE*)&s, sizeof(XWORD));
          audiopending.Add((XBYTE*)&s, sizeof(XWORD));
        }
    }
  else if(channels == 2 && propertys.audiochannels == 1)
    {
      const XWORD* src = (const XWORD*)pcm;
      for(XDWORD i=0; i<nsamples; i++)
        {
          XWORD s = src[i * 2]; // left
          audiopending.Add((XBYTE*)&s, sizeof(XWORD));
        }
    }
  else
    {
      return false;
    }

  XDWORD framesize = (XDWORD)(audiocodecctx->frame_size > 0 ? audiocodecctx->frame_size : 1024);
  XDWORD bytesperframe = framesize * propertys.audiochannels * (XDWORD)sizeof(XWORD);

  while(audiopending.GetSize() >= bytesperframe)
    {
      if(!EncodeAudioFrame(audiopending.Get(), framesize)) return false;

      // Drop the consumed PCM prefix.
      XDWORD remain = audiopending.GetSize() - bytesperframe;
      if(remain)
        {
          XBUFFER rest;
          rest.Add(audiopending.Get() + bytesperframe, remain);
          audiopending.Delete();
          audiopending.Add(rest.Get(), rest.GetSize());
        }
       else
        {
          audiopending.Delete();
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool GRPVIDEOFILEMP4::EncodeAudioFrame(XBYTE* pcm, XDWORD nsamples)
* @brief      Convert one PCM block to FLTP and encode/mux
* @ingroup    GRAPHIC
*
* @param[in]  pcm : Interleaved S16LE PCM for nsamples frames.
* @param[in]  nsamples : Sample frames to encode (≤ encoder frame_size).
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILEMP4::EncodeAudioFrame(XBYTE* pcm, XDWORD nsamples)
{
  if(!pcm || !nsamples) return false;
  if(!audiocodecctx || !audioframe || !swrctx || !packet || !formatctx || !audiostream) return false;

  if(av_frame_make_writable(audioframe) < 0) return false;

  audioframe->nb_samples = (int)nsamples;
  audioframe->pts        = (int64_t)audiopts;

  const uint8_t* inplanes[1] = { (const uint8_t*)pcm };
  int converted = swr_convert(swrctx, audioframe->data, (int)nsamples, inplanes, (int)nsamples);
  if(converted < 0) return false;
  if(!converted) return true;

  audioframe->nb_samples = converted;

  if(avcodec_send_frame(audiocodecctx, audioframe) < 0) return false;

  while(true)
    {
      av_packet_unref(packet);
      int ret = avcodec_receive_packet(audiocodecctx, packet);
      if(ret == AVERROR(EAGAIN) || ret == AVERROR_EOF) break;
      if(ret < 0) return false;

      packet->stream_index = audiostream->index;
      av_packet_rescale_ts(packet, audiocodecctx->time_base, audiostream->time_base);

      if(av_interleaved_write_frame(formatctx, packet) < 0)
        {
          av_packet_unref(packet);
          return false;
        }
    }

  audiopts += (XQWORD)converted;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool GRPVIDEOFILEMP4::FlushAudioEncoder()
* @brief      Drain pending PCM (pad last AAC frame) and encoder delay
* @ingroup    GRAPHIC
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILEMP4::FlushAudioEncoder()
{
  if(!audiocodecctx || !audioframe || !swrctx || !audiostream) return true;

  XDWORD framesize = (XDWORD)(audiocodecctx->frame_size > 0 ? audiocodecctx->frame_size : 1024);
  XDWORD bytesperframe = framesize * propertys.audiochannels * (XDWORD)sizeof(XWORD);

  if(audiopending.GetSize())
    {
      XDWORD havesamples = audiopending.GetSize() / (propertys.audiochannels * (XDWORD)sizeof(XWORD));
      if(havesamples)
        {
          // Pad to a full frame with silence so AAC gets a complete block.
          if(audiopending.GetSize() < bytesperframe)
            {
              XDWORD pad = bytesperframe - audiopending.GetSize();
              XBYTE  zero = 0;
              for(XDWORD i=0; i<pad; i++) audiopending.Add(&zero, 1);
            }

          if(!EncodeAudioFrame(audiopending.Get(), framesize)) return false;
        }

      audiopending.Delete();
    }

  // Drain any samples still held inside SwrContext (ignored return count used to drop tails).
  while(true)
    {
      if(av_frame_make_writable(audioframe) < 0) return false;

      int got = swr_convert(swrctx, audioframe->data, (int)framesize, NULL, 0);
      if(got < 0) return false;
      if(!got) break;

      if(got < (int)framesize)
        {
          av_samples_set_silence(audioframe->data, got, (int)framesize - got,
                                 audioframe->ch_layout.nb_channels, (AVSampleFormat)audioframe->format);
          got = (int)framesize;
        }

      audioframe->nb_samples = got;
      audioframe->pts        = (int64_t)audiopts;

      if(avcodec_send_frame(audiocodecctx, audioframe) < 0) return false;

      while(true)
        {
          av_packet_unref(packet);
          int ret = avcodec_receive_packet(audiocodecctx, packet);
          if(ret == AVERROR(EAGAIN) || ret == AVERROR_EOF) break;
          if(ret < 0) return false;

          packet->stream_index = audiostream->index;
          av_packet_rescale_ts(packet, audiocodecctx->time_base, audiostream->time_base);
          if(av_interleaved_write_frame(formatctx, packet) < 0)
            {
              av_packet_unref(packet);
              return false;
            }
        }

      audiopts += (XQWORD)got;
    }

  if(avcodec_send_frame(audiocodecctx, NULL) < 0) return false;

  while(true)
    {
      av_packet_unref(packet);
      int ret = avcodec_receive_packet(audiocodecctx, packet);
      if(ret == AVERROR_EOF || ret == AVERROR(EAGAIN)) break;
      if(ret < 0) break;

      packet->stream_index = audiostream->index;
      av_packet_rescale_ts(packet, audiocodecctx->time_base, audiostream->time_base);
      av_interleaved_write_frame(formatctx, packet);
    }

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
  ResetDecodeState(); // index rebuild flushes the codec — incremental cursor is invalid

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
* @fn         void GRPVIDEOFILEMP4::ResetDecodeState()
* @brief      Clears incremental decoder cursor (flush is caller's responsibility when needed).
* @ingroup    GRAPHIC
*
*---------------------------------------------------------------------------------------------------------------------*/
void GRPVIDEOFILEMP4::ResetDecodeState()
{
  decodestatevalid = false;
  lastdecodeindex  = 0;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool GRPVIDEOFILEMP4::SendIndexedPacket(XDWORD index_packet)
* @brief      Feeds packetindex[index] into the decoder (no demux re-read).
* @ingroup    GRAPHIC
*
*---------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILEMP4::SendIndexedPacket(XDWORD index_packet)
{
  if(!codecctx || !packet) return false;
  if(index_packet >= packetindex.GetSize()) return false;

  XBUFFER* src = packetindex.Get(index_packet);
  if(!src || !src->GetSize() || !src->Get()) return false;

  av_packet_unref(packet);
  if(av_new_packet(packet, (int)src->GetSize()) < 0) return false;

  memcpy(packet->data, src->Get(), src->GetSize());
  packet->stream_index = stream ? stream->index : 0;

  if(avcodec_send_packet(codecctx, packet) < 0)
    {
      av_packet_unref(packet);
      return false;
    }

  av_packet_unref(packet);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool GRPVIDEOFILEMP4::EnsureDecodeSws(int width, int height, int pix_fmt)
* @brief      Lazily creates/reuses decode SwsContext. Never touches encode swsctx.
* @ingroup    GRAPHIC
*
*---------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILEMP4::EnsureDecodeSws(int width, int height, int pix_fmt)
{
  if(width < 1 || height < 1) return false;

  if(decodeswsctx && decodesws_w == width && decodesws_h == height && decodesws_fmt == pix_fmt)
    {
      return true;
    }

  if(decodeswsctx)
    {
      sws_freeContext(decodeswsctx);
      decodeswsctx = NULL;
    }

  decodeswsctx = sws_getContext(width, height, (AVPixelFormat)pix_fmt,
                                width, height, AV_PIX_FMT_RGB24,
                                SWS_BILINEAR, NULL, NULL, NULL);
  if(!decodeswsctx) return false;

  decodesws_w   = width;
  decodesws_h   = height;
  decodesws_fmt = pix_fmt;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool GRPVIDEOFILEMP4::ConvertDecodedFrameToRGB(XBUFFER& rgb, XDWORD& width, XDWORD& height)
* @brief      sws_scale current AVFrame → RGB24 using cached decode context.
* @ingroup    GRAPHIC
*
*---------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILEMP4::ConvertDecodedFrameToRGB(XBUFFER& rgb, XDWORD& width, XDWORD& height)
{
  width  = 0;
  height = 0;
  rgb.Empty();

  if(!frame || frame->width < 1 || frame->height < 1) return false;
  if(!EnsureDecodeSws(frame->width, frame->height, frame->format)) return false;

  XDWORD rgbsz = (XDWORD)(frame->width * frame->height * 3);
  rgb.Resize(rgbsz);
  if(!rgb.Get()) return false;

  uint8_t* dstslice[4]  = { rgb.Get(), NULL, NULL, NULL };
  int      dststride[4] = { frame->width * 3, 0, 0, 0 };

  sws_scale(decodeswsctx, frame->data, frame->linesize, 0, frame->height, dstslice, dststride);

  width  = (XDWORD)frame->width;
  height = (XDWORD)frame->height;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPVIDEOFILEMP4::DecodePacketToRGB(XDWORD index_frame, XBUFFER& rgb, XDWORD& width, XDWORD& height)
* @brief      Decode packet to RGB (incremental when playing forward; seek-back restarts from 0).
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

  // Same frame again (pause / UI dirty): reuse last decoded AVFrame — no demux/decode.
  if(decodestatevalid && index_frame == lastdecodeindex && frame->width > 0 && frame->height > 0)
    {
      return ConvertDecodedFrameToRGB(rgb, width, height);
    }

  XDWORD start = 0;

  if(decodestatevalid && index_frame == lastdecodeindex + 1)
    {
      // Sequential play: feed only the next packet.
      start = index_frame;
    }
   else if(decodestatevalid && index_frame > lastdecodeindex + 1)
    {
      // Jump forward: keep decoder state, feed intermediate packets and discard frames.
      start = lastdecodeindex + 1;
    }
   else
    {
      // Seek backward / first decode: flush and walk from packet 0 (same semantics as before).
      avcodec_flush_buffers(codecctx);
      ResetDecodeState();
      start = 0;
    }

  bool gotframe = false;

  for(XDWORD i = start; i <= index_frame; i++)
    {
      if(!SendIndexedPacket(i))
        {
          ResetDecodeState();
          return false;
        }

      for(;;)
        {
          int ret = avcodec_receive_frame(codecctx, frame);
          if(ret == AVERROR(EAGAIN) || ret == AVERROR_EOF)
            {
              break;
            }
          if(ret < 0)
            {
              ResetDecodeState();
              return false;
            }

          if(i < index_frame)
            {
              // Keep decoder warm; discard output until the target index.
              continue;
            }

          gotframe = true;
          break;
        }

      if(gotframe) break;
    }

  if(!gotframe)
    {
      // Some codecs need a drain after the last send; try once more without a new packet.
      int ret = avcodec_receive_frame(codecctx, frame);
      if(ret < 0)
        {
          ResetDecodeState();
          return false;
        }
      gotframe = true;
    }

  if(!ConvertDecodedFrameToRGB(rgb, width, height))
    {
      ResetDecodeState();
      return false;
    }

  lastdecodeindex  = index_frame;
  decodestatevalid = true;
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

      if(propertys.hasaudio)
        {
          FlushAudioEncoder();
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
  ResetDecodeState();

  audiopending.Delete();

  if(decodeswsctx)
    {
      sws_freeContext(decodeswsctx);
      decodeswsctx   = NULL;
      decodesws_w    = 0;
      decodesws_h    = 0;
      decodesws_fmt  = 0;
    }

  if(swsctx)
    {
      sws_freeContext(swsctx);
      swsctx = NULL;
    }

  if(swrctx)
    {
      swr_free(&swrctx);
      swrctx = NULL;
    }

  if(framebgr)
    {
      av_frame_free(&framebgr);
      framebgr = NULL;
    }

  if(audioframe)
    {
      av_frame_free(&audioframe);
      audioframe = NULL;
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

  if(audiocodecctx)
    {
      avcodec_free_context(&audiocodecctx);
      audiocodecctx = NULL;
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

  stream      = NULL;
  audiostream = NULL;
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
  iscreate           = false;
  isopen             = false;
  headerwritten      = false;
  framepts           = 0;
  audiopts           = 0;
  formatctx          = NULL;
  codecctx           = NULL;
  stream             = NULL;
  frame              = NULL;
  framebgr           = NULL;
  packet             = NULL;
  swsctx             = NULL;
  decodeswsctx       = NULL;
  audiocodecctx      = NULL;
  audiostream        = NULL;
  audioframe         = NULL;
  swrctx             = NULL;
  decodesws_w        = 0;
  decodesws_h        = 0;
  decodesws_fmt      = 0;
  packetindexready   = false;
  decodestatevalid   = false;
  lastdecodeindex    = 0;
}
