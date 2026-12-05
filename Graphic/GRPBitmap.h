/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       GRPBitmap.h
* 
* @class      GRPBITMAP
* @brief      Graphics Bitmap class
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

#include <string.h>

#include "agg_basics.h"
#include "agg_renderer_primitives.h"

#include "GRPFactory.h"
#include "GRP2DColor.h"
#include "GRPRect.h"
#include "GRPProperties.h"

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"

/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define GRPBITMAP_INVALIDHANDLE   0xFFFFFFFFUL

/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class GRPBITMAP : public GRPPROPERTIES
{
  public:
                                                          GRPBITMAP                       (int width, int height, GRPPROPERTYMODE mode, bool isbufferinverse = false);
    virtual                                              ~GRPBITMAP                       ();

    bool                                                  IsValid                         ();
    XBYTE*                                                GetBuffer                       ();
    XBYTE**                                               GetBufferPointer                ();
    int                                                   GetBufferSize                   ();

    virtual GRP2DCOLOR*                                   GetPixel                        (int x, int y)                                      = 0;
    virtual void                                          PutPixel                        (int x, int y, const GRP2DCOLOR* color)             = 0;
    virtual void                                          PutBlendPixel                   (int x, int y, const GRP2DCOLOR* color, int alpha)  = 0;

    virtual GRPBITMAP*                                    GetSubBitmap                    (GRPRECTINT& rect);

    virtual GRPBITMAP*                                    Clone                           ();

    virtual bool                                          CopyFrom                        (GRPBITMAP* bitmap);

    virtual GRPBITMAP*                                    ConvertToMode                   (GRPPROPERTYMODE newmode);

    virtual bool                                          FlipHorizontal                  ();
    virtual bool                                          FlipVertical                    ();
    virtual bool                                          Rotate                          (float degrees);
    virtual bool                                          Scale                           (int nwidth, int nheight);
    // Nearest-neighbor into this bitmap (already sized). Same bpp required; false = unsupported.
    virtual bool                                          ScaleCopyFrom                   (GRPBITMAP* source);
    virtual bool                                          Crop                            (GRPRECTINT& rect);

    bool                                                  Compare                         (GRPBITMAP* bitmap);
    bool                                                  FindSubBitmap                   (GRPBITMAP* bitmapref, int& x, int& y, XBYTE difflimitpercent = 2, XBYTE pixelmargin = 10);
    
    XDWORD                                                GetHandle                       ();
    void                                                  SetHandle                       (XDWORD handle);

  protected:

    bool                                                  DifferencesPerCent              (XDWORD ndiff, XDWORD max, int limit);
    bool                                                  IsSimilarPixel                  (XDWORD origin, XDWORD target, XBYTE margin);

    XBYTE*                                                buffer;
    int                                                   buffersize;
    bool                                                  isvalid;
    XDWORD                                                handle;

  private:

    void                                                  Clean                           ();
};

template<class PIXELFORMATBUFFER, class COLORTYPE>
class GRPBITMAPPIXELFORMATBUFFER : public GRPBITMAP
{
  public:

                                                          GRPBITMAPPIXELFORMATBUFFER      (int width, int height, GRPPROPERTYMODE mode, bool isbufferinverse = false) : GRPBITMAP(width, height, mode, isbufferinverse)
                                                          {
                                                            Clean();
                                                            if(CreateBuffers())  isvalid = true;
                                                          }

    virtual                                              ~GRPBITMAPPIXELFORMATBUFFER      ()
                                                          {
                                                            DeleteBuffers();
                                                            Clean();
                                                          }

    agg::rendering_buffer*                                GetRenderBuffer                 ()
                                                          {
                                                            return &rbuffer;
                                                          }

    GRP2DCOLOR*                                           GetPixel                        (int x, int y)
                                                          {                                                            
                                                            color = renderer_base->pixel(x, y);

                                                            return (GRP2DCOLOR*)&color;                                                            
                                                          }

    void                                                  PutPixel                        (int x, int y, const GRP2DCOLOR* color)
                                                          {
                                                            renderer_base->copy_pixel(x, y, (*(COLORTYPE*)color));
                                                          }

    void                                                  PutBlendPixel                   (int x, int y, const GRP2DCOLOR* color, int alpha)
                                                          {
                                                             renderer_base->blend_pixel(x, y, (*(COLORTYPE*)color), alpha);
                                                          }

    GRPBITMAP*                                            GetSubBitmap                    (GRPRECTINT& rect)
                                                          {
                                                            int w = (rect.x2 - rect.x1);
                                                            int h = (rect.y2 - rect.y1);

                                                            if((w <= 0) || (h <=0)) return NULL;

                                                            GRPBITMAPPIXELFORMATBUFFER<PIXELFORMATBUFFER, COLORTYPE>* bitmap = GEN_NEW GRPBITMAPPIXELFORMATBUFFER<PIXELFORMATBUFFER, COLORTYPE>(w, h, mode);
                                                            if(!bitmap) return NULL;

                                                            COLORTYPE* color;

                                                            // PutPixel (not PutBlendPixel with cover=a): a pixel transfer must
                                                            // keep straight alpha. cover=a squares alpha in AGG and premultiplies
                                                            // RGB, which crushes PNG soft edges after RGBA→BGRA ForceModeOfBitmap.
                                                            for(XDWORD y=0; y<(XDWORD)h; y++)
                                                              {
                                                                for(XDWORD x=0; x<(XDWORD)w; x++)
                                                                  {
                                                                    color = (COLORTYPE*)GetPixel(x+rect.x1, y+rect.y1);
                                                                    bitmap->PutPixel(x, y, color);
                                                                  }
                                                              }

                                                            return bitmap;
                                                          }

    GRPBITMAP*                                            Clone                           ()
                                                          {
                                                            GRPBITMAPPIXELFORMATBUFFER<PIXELFORMATBUFFER, COLORTYPE>* bmp = GEN_NEW GRPBITMAPPIXELFORMATBUFFER<PIXELFORMATBUFFER, COLORTYPE>(width, height, mode);
                                                            if(!bmp) return NULL;

                                                            if(!bmp->CopyBuffer(buffer))
                                                              {
                                                                GEN_DELETE bmp;
                                                                return NULL;
                                                              }

                                                            return bmp;
                                                          }

    bool                                                  CopyFrom                        (GRPBITMAP* bitmap)
                                                          {
                                                            CopyPropertysFrom(bitmap);

                                                            DeleteBuffers();

                                                            if(CreateBuffers())
                                                                   isvalid = true;
                                                              else return false;

                                                            return CopyBuffer(bitmap->GetBuffer());
                                                          }

    GRPBITMAP*                                            ConvertToMode                   (GRPPROPERTYMODE newmode)
                                                          {
                                                            GRPBITMAP* bitmap = GRPFACTORY::GetInstance().CreateBitmap(width, height, newmode, isbufferinverse);
                                                            if(!bitmap) return NULL; 

                                                            COLORTYPE* color;

                                                            // Straight copy: PutBlendPixel(..., cover=a) squares alpha (AGG multiplies
                                                            // color.a by cover) and stores premultiplied RGB. That permanently destroys
                                                            // PNG/TGA soft AA when ForceModeOfBitmap converts RGBA→screen BGRA.
                                                            for(XDWORD y=0; y<height; y++)
                                                              {
                                                                for(XDWORD x=0; x<width; x++)
                                                                  {
                                                                    color = (COLORTYPE*)GetPixel(x, y);
                                                                    bitmap->PutPixel(x, y, color);
                                                                  }
                                                              }

                                                            return bitmap;
                                                          }

    bool                                                  FlipHorizontal                  ()
                                                          {

                                                            GRPBITMAPPIXELFORMATBUFFER<PIXELFORMATBUFFER, COLORTYPE>* bitmap = GEN_NEW GRPBITMAPPIXELFORMATBUFFER<PIXELFORMATBUFFER, COLORTYPE>(width, height, mode);
                                                            if(!bitmap) return false;

                                                            COLORTYPE* color;

                                                            for(XDWORD y=0; y<height; y++)
                                                              {
                                                                for(XDWORD x=0; x<width; x++)
                                                                  {
                                                                    color = (COLORTYPE*)GetPixel(x, y);
                                                                    bitmap->PutPixel(width-x-1, y, color);
                                                                  }
                                                              }

                                                            if(!CopyFrom(bitmap)) return false;

                                                            GEN_DELETE bitmap;

                                                            return true;
                                                          }

    bool                                                  FlipVertical                    ()
                                                          {
                                                            GRPBITMAPPIXELFORMATBUFFER<PIXELFORMATBUFFER, COLORTYPE>* bitmap = GEN_NEW GRPBITMAPPIXELFORMATBUFFER<PIXELFORMATBUFFER, COLORTYPE>(width, height, mode);
                                                            if(!bitmap) return false;

                                                            COLORTYPE* color;

                                                            for(XDWORD y=0; y<height; y++)
                                                              {
                                                                for(XDWORD x=0; x<width; x++)
                                                                  {
                                                                    color = (COLORTYPE*)GetPixel(x, y);
                                                                    bitmap->PutPixel(x, height-y-1, color);
                                                                  }
                                                              }

                                                            if(!CopyFrom(bitmap)) return false;

                                                            GEN_DELETE bitmap;

                                                            return true;
                                                          }

    bool                                                  Rotate                          (float degrees)
                                                          {
                                                            float radians = DEGREE2RADIAN(degrees);
                                                            float oneminusradians = DEGREE2RADIAN((180-degrees));

                                                            float cosine  = (float)cos(radians);
                                                            float sine    = (float)sin(radians);

                                                            float oneminussine    = (float)sin(oneminusradians);

                                                            int w = (int)(height*fabs(oneminussine) + width*fabs(cosine));
                                                            int h = (int)(height*fabs(cosine) + width*fabs(oneminussine));

                                                            GRPBITMAPPIXELFORMATBUFFER<PIXELFORMATBUFFER, COLORTYPE>* bitmap = GEN_NEW GRPBITMAPPIXELFORMATBUFFER<PIXELFORMATBUFFER, COLORTYPE>(w, h, mode);
                                                            if(!bitmap) return false;

                                                            int w2 = (w/2);
                                                            int h2 = (h/2);

                                                            COLORTYPE* color;

                                                            for(int y=-h2;y<h2;y++)
                                                              {
                                                                for(int x=-w2;x<w2;x++)
                                                                  {
                                                                    int sx = (int)((x*cosine) + (y*sine)) + (width/2);
                                                                    int sy = (int)((y*cosine) - (x*sine)) + (height/2);

                                                                    if( (sx>=0) && (sx<(int)width) && (sy>=0) && (sy<(int)height) )
                                                                      {
                                                                        color = (COLORTYPE*)GetPixel(sx, sy);
                                                                        bitmap->PutPixel(x+w2, y+h2, color);
                                                                      }
                                                                  }
                                                              }

                                                            if(!CopyFrom(bitmap)) return false;

                                                            GEN_DELETE bitmap;

                                                            return true;
                                                          }

    bool                                                  ScaleCopyFrom                   (GRPBITMAP* source)
                                                          {
                                                            if(!source || !buffer) return false;
                                                            if((int)width < 1 || (int)height < 1) return false;

                                                            const int bpp = (int)GetBytesperPixel();
                                                            if(bpp < 1) return false;
                                                            if((int)source->GetBytesperPixel() != bpp) return false;

                                                            const int src_w = (int)source->GetWidth();
                                                            const int src_h = (int)source->GetHeight();
                                                            XBYTE*    srcbuf = source->GetBuffer();
                                                            if(src_w < 1 || src_h < 1 || !srcbuf) return false;

                                                            // Match AGG attach layout: inverse → top-down; else DIB bottom-up.
                                                            const bool src_inv = source->IsBufferInverse();
                                                            const bool dst_inv = IsBufferInverse();

                                                            auto row_ptr = [](XBYTE* base, int w, int h, int bytespp, bool inv, int y) -> XBYTE*
                                                              {
                                                                const int stride = w * bytespp;
                                                                if(inv) return base + y * stride;
                                                                return base + (h - 1 - y) * stride;
                                                              };

                                                            const float xratio = (float)src_w / (float)width;
                                                            const float yratio = (float)src_h / (float)height;

                                                            for(int y = 0; y < (int)height; y++)
                                                              {
                                                                int sy = (int)((float)y * yratio);
                                                                if(sy >= src_h) sy = src_h - 1;
                                                                if(sy < 0) sy = 0;

                                                                XBYTE* drow = row_ptr(buffer, (int)width, (int)height, bpp, dst_inv, y);
                                                                XBYTE* srow = row_ptr(srcbuf, src_w, src_h, bpp, src_inv, sy);
                                                                if(!drow || !srow) return false;

                                                                for(int x = 0; x < (int)width; x++)
                                                                  {
                                                                    int sx = (int)((float)x * xratio);
                                                                    if(sx >= src_w) sx = src_w - 1;
                                                                    if(sx < 0) sx = 0;
                                                                    memcpy(drow + x * bpp, srow + sx * bpp, (size_t)bpp);
                                                                  }
                                                              }

                                                            return true;
                                                          }

  bool                                                    Scale                           (int nwidth, int nheight)
                                                          {
                                                            if(nwidth < 1 || nheight < 1) return false;
                                                            if(nwidth == (int)width && nheight == (int)height) return true;

                                                            // Keep buffer orientation; old path defaulted inverse=false and could flip camera RGB.
                                                            GRPBITMAPPIXELFORMATBUFFER<PIXELFORMATBUFFER, COLORTYPE>* bitmap =
                                                                GEN_NEW GRPBITMAPPIXELFORMATBUFFER<PIXELFORMATBUFFER, COLORTYPE>(nwidth, nheight, mode, IsBufferInverse());
                                                            if(!bitmap) return false;

                                                            if(!bitmap->ScaleCopyFrom(this))
                                                              {
                                                                GEN_DELETE bitmap;
                                                                return false;
                                                              }

                                                            if(!CopyFrom(bitmap))
                                                              {
                                                                GEN_DELETE bitmap;
                                                                return false;
                                                              }

                                                            GEN_DELETE bitmap;
                                                            return true;
                                                          }

    bool                                                  Crop(GRPRECTINT& rect)
                                                          {
                                                            GRPBITMAP* bitmap = GetSubBitmap(rect);
                                                            if(!bitmap) return false;

                                                            if(!CopyFrom(bitmap)) return false;

                                                            GEN_DELETE bitmap;

                                                            return true;
                                                          }

  private:

    void                                                  Clean                           ()
                                                          {
                                                            pixelformatbuffer = NULL;
                                                            renderer_base     = NULL;
                                                          }

    bool                                                  CreateBuffers                   ()
                                                          {
                                                            buffersize = width * height * GetBytesperPixel();

                                                            buffer = GEN_NEW XBYTE[buffersize];
                                                            if(!buffer) return false;

                                                            memset(buffer, 0, buffersize);

                                                            rbuffer.attach(buffer, width , height, (IsBufferInverse()?1:-1)*((int)width * GetBytesperPixel()));

                                                            pixelformatbuffer = GEN_NEW PIXELFORMATBUFFER(rbuffer);
                                                            if(!pixelformatbuffer) return false;

                                                            renderer_base =  GEN_NEW agg::renderer_base<PIXELFORMATBUFFER>(*pixelformatbuffer);
                                                            if(!renderer_base)  return false;

                                                            return true;
                                                          }

    bool                                                  CopyBuffer                      (XBYTE* buffer)
                                                          {
                                                            if(!buffersize) return false;
                                                            memcpy(this->buffer, buffer, buffersize);

                                                            return true;
                                                          }

    bool                                                  DeleteBuffers                   ()
                                                          {
                                                            if(buffer)
                                                              {
                                                                GEN_DELETE_ARRAY buffer;
                                                                buffer = NULL;
                                                              }

                                                            if(pixelformatbuffer)
                                                              {
                                                                GEN_DELETE pixelformatbuffer;
                                                                pixelformatbuffer = NULL;
                                                              }

                                                            if(renderer_base)
                                                              {
                                                                GEN_DELETE renderer_base;
                                                                renderer_base = NULL;
                                                              }

                                                            return true;
                                                          }


    agg::rendering_buffer                                 rbuffer;
    PIXELFORMATBUFFER*                                    pixelformatbuffer;
    agg::renderer_base<PIXELFORMATBUFFER>*                renderer_base;
    COLORTYPE                                             color;
};




/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/





