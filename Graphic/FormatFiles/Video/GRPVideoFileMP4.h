/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       GRPVideoFileMP4.h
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

#pragma once

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XBase.h"
#include "XPath.h"
#include "XVector.h"
#include "XBuffer.h"

#include "GRPVideoFile.h"

/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define GRPVIDEOFILEMP4_DEFAULT_CODEC         NL("H264")
#define GRPVIDEOFILEMP4_DEFAULT_AUDIOCODEC    NL("AAC")

/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

struct AVFormatContext;
struct AVCodecContext;
struct AVStream;
struct AVFrame;
struct AVPacket;
struct SwsContext;
struct SwrContext;

class GRPBITMAP;

class GRPVIDEOFILEMP4 : public GRPVIDEOFILE
{
  public:
                                          GRPVIDEOFILEMP4         ();
    virtual                              ~GRPVIDEOFILEMP4         ();

    bool                                  Open                    (XCHAR* path);
    bool                                  Create                  (XCHAR* path, GRPVIDEOFILE_PROPERTYS& propertys);

    XBYTE*                                GetDataFrame            (XDWORD index_frame, XDWORD& sizeframe);
    bool                                  AddFrame                (XBYTE* dataframe, XDWORD dataframesize);

    GRPBITMAP*                            GetBitmapFrame          (XDWORD index_frame);
    bool                                  AddBitmapFrame          (GRPBITMAP* bitmap);

    bool                                  AddAudioSamples         (XBYTE* pcm, XDWORD nbytes, XDWORD nsamples, XDWORD samplerate, XDWORD channels);

    bool                                  DecodeAudioPCM          (XBUFFER& pcm, XDWORD& samplerate, XDWORD& channels);

    bool                                  Close                   ();

  private:

    bool                                  SetupEncoder            ();
    bool                                  SetupAudioEncoder       ();
    bool                                  EncodeAudioFrame        (XBYTE* pcm, XDWORD nsamples);
    bool                                  FlushAudioEncoder       ();
    bool                                  WriteEncodedPacket      ();
    bool                                  EnsurePacketIndex       ();
    bool                                  DecodePacketToRGB       (XDWORD index_frame, XBUFFER& rgb, XDWORD& width, XDWORD& height);
    bool                                  SendIndexedPacket       (XDWORD index_packet);
    bool                                  EnsureDecodeSws         (int width, int height, int pix_fmt);
    bool                                  ConvertDecodedFrameToRGB(XBUFFER& rgb, XDWORD& width, XDWORD& height);
    void                                  ResetDecodeState        ();
    void                                  ReleaseAll              ();
    void                                  Clean                   ();

    bool                                  iscreate;
    bool                                  isopen;
    bool                                  headerwritten;
    XQWORD                                framepts;
    XQWORD                                audiopts;

    AVFormatContext*                      formatctx;
    AVCodecContext*                       codecctx;
    AVStream*                             stream;
    AVFrame*                              frame;
    AVFrame*                              framebgr;
    AVPacket*                             packet;
    SwsContext*                           swsctx;        // encode only (RGB24 → codec). Do not reuse for decode.
    SwsContext*                           decodeswsctx;  // decode only (codec → RGB24), cached by size/format.

    AVCodecContext*                       audiocodecctx;
    AVStream*                             audiostream;
    AVFrame*                              audioframe;
    SwrContext*                           swrctx;
    XBUFFER                               audiopending;

    int                                   decodesws_w;
    int                                   decodesws_h;
    int                                   decodesws_fmt;

    XVECTOR<XBUFFER*>                     packetindex;
    bool                                  packetindexready;

    bool                                  decodestatevalid; // true when lastdecodeindex is meaningful
    XDWORD                                lastdecodeindex;

    XPATH                                 filepath;
};



/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/
