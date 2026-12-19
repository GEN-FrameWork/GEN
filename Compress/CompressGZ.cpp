/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       CompressGZ.cpp
* 
* @class      COMPRESSGZ
* @brief      Compress GZ class
* @ingroup    COMPRESS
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

#include "CompressGZ.h"

#include <stdio.h>
#include <stdlib.h>
#include <zlib.h>

#include "XBuffer.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         COMPRESS_GZ::COMPRESS_GZ() : COMPRESSBASE()
* @brief      Constructor of class
* @ingroup    COMPRESS
* 
* --------------------------------------------------------------------------------------------------------------------*/
COMPRESS_GZ::COMPRESS_GZ() : COMPRESSBASE()
{
  Clean();

  SetType(COMPRESSBASE_TYPE_GZ);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         COMPRESS_GZ::~COMPRESS_GZ()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    COMPRESS
* 
* --------------------------------------------------------------------------------------------------------------------*/
COMPRESS_GZ::~COMPRESS_GZ()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool COMPRESS_GZ::Compress(XBYTE* source, XDWORD size, XBUFFER* xbuffer)
* @brief      Compress
* @ingroup    COMPRESS
* 
* @param[in]  source : Source pointer to use.
* @param[in]  size : Size value.
* @param[in]  xbuffer : Buffer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool COMPRESS_GZ::Compress(XBYTE* source, XDWORD size, XBUFFER* xbuffer)
{
  if(!source)  return false;
  if(!size)    return false;
  if(!xbuffer) return false;

  xbuffer->Delete();

  if(ZCompress(xbuffer, source, size) != Z_OK)
    {
      xbuffer->Delete();
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool COMPRESS_GZ::Decompress(XBYTE* source, XDWORD size, XBUFFER* xbuffer)
* @brief      Decompress
* @ingroup    COMPRESS
* 
* @param[in]  source : Source pointer to use.
* @param[in]  size : Size value.
* @param[in]  xbuffer : Buffer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool COMPRESS_GZ::Decompress(XBYTE* source, XDWORD size, XBUFFER* xbuffer)
{
  if(!source)  return false;
  if(!size)    return false;
  if(!xbuffer) return false;

  xbuffer->Delete();

  if(ZDecompress(xbuffer, source, size) != Z_OK)
    {
      xbuffer->Delete();
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int COMPRESS_GZ::ZCompress(XBUFFER* target, XBYTE* source, XDWORD sourcesize)
* @brief      Z compress
* @note       INTERNAL. Streams the gzip output into target in COMPRESS_GZ_CHUNK-sized blocks via XBUFFER::Add(),
*             so target grows to whatever size the compressed data actually needs (deflate can expand incompressible
*             input beyond sourcesize, if only by a handful of bytes) instead of relying on a pre-guessed capacity.
* @ingroup    COMPRESS
*
* @param[out] target : Buffer that receives the gzip-encoded data (appended to; caller clears it first).
* @param[in]  source : Source pointer to use.
* @param[in]  sourcesize : Sourcesize value.
*
* @return     int : Z_OK if the operation is successful; a zlib error code otherwise.
*
* --------------------------------------------------------------------------------------------------------------------*/
int COMPRESS_GZ::ZCompress(XBUFFER* target, XBYTE* source, XDWORD sourcesize)
{
  z_stream  stream;
  XBYTE     chunk[COMPRESS_GZ_CHUNK];
  int       result;

  stream.zalloc   = Z_NULL;
  stream.zfree    = Z_NULL;
  stream.opaque   = Z_NULL;

  if(deflateInit2(&stream, -1, Z_DEFLATED, COMPRESS_GZ_WINDOWBITS | COMPRESS_GZ_ENCODING, 8, Z_DEFAULT_STRATEGY) != Z_OK)
    {
      return Z_BUF_ERROR;
    }

  stream.next_in  = (Bytef*)source;
  stream.avail_in = (uInt)sourcesize;

  do{ stream.avail_out = sizeof(chunk);
      stream.next_out  = chunk;

      result = deflate(&stream, Z_FINISH);
      if(result == Z_STREAM_ERROR)
        {
          deflateEnd(&stream);
          return Z_STREAM_ERROR;
        }

      XDWORD have = sizeof(chunk) - stream.avail_out;

      if(have && !target->Add(chunk, have))
        {
          deflateEnd(&stream);
          return Z_MEM_ERROR;
        }

    } while(result != Z_STREAM_END);

  if(deflateEnd(&stream) != Z_OK) return Z_BUF_ERROR;

  return Z_OK;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int COMPRESS_GZ::ZDecompress(XBUFFER* target, XBYTE* source, XDWORD sourcesize)
* @brief      Z decompress
* @note       INTERNAL. Streams the inflated output into target in COMPRESS_GZ_CHUNK-sized blocks via
*             XBUFFER::Add(), so target grows to whatever the decompressed size actually is instead of requiring
*             the caller to know and pre-allocate it up front (the whole point for an HTTP response body, whose
*             decompressed size is not known until it has been decompressed).
* @ingroup    COMPRESS
*
* @param[out] target : Buffer that receives the inflated data (appended to; caller clears it first).
* @param[in]  source : Source pointer to use.
* @param[in]  sourcesize : Sourcesize value.
*
* @return     int : Z_OK if the operation is successful; a zlib error code otherwise.
*
* --------------------------------------------------------------------------------------------------------------------*/
int COMPRESS_GZ::ZDecompress(XBUFFER* target, XBYTE* source, XDWORD sourcesize)
{
  z_stream  stream;
  XBYTE     chunk[COMPRESS_GZ_CHUNK];
  int       result;

  stream.zalloc   = Z_NULL;
  stream.zfree    = Z_NULL;
  stream.opaque   = Z_NULL;
  stream.avail_in = 0;
  stream.next_in  = Z_NULL;

  if(inflateInit2(&stream, 16 + MAX_WBITS) != Z_OK) return Z_DATA_ERROR;

  stream.next_in  = (Bytef*)source;
  stream.avail_in = (uInt)sourcesize;

  if((uLong)stream.avail_in != (uLong)sourcesize)
    {
      inflateEnd(&stream);
      return Z_BUF_ERROR;
    }

  do{ stream.avail_out = sizeof(chunk);
      stream.next_out  = chunk;

      result = inflate(&stream, Z_NO_FLUSH);

      switch(result)
        {
          case Z_ERRNO          :
          case Z_STREAM_ERROR   :
          case Z_BUF_ERROR      :
          case Z_VERSION_ERROR  :
          case Z_NEED_DICT      :
          case Z_DATA_ERROR     :
          case Z_MEM_ERROR      : inflateEnd(&stream);
                                  return Z_DATA_ERROR;
        }

      XDWORD have = sizeof(chunk) - stream.avail_out;

      if(have && !target->Add(chunk, have))
        {
          inflateEnd(&stream);
          return Z_MEM_ERROR;
        }

    } while(result != Z_STREAM_END);

  if(inflateEnd(&stream) != Z_OK) return Z_BUF_ERROR;

  return Z_OK;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void COMPRESS_GZ::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    COMPRESS
* 
* --------------------------------------------------------------------------------------------------------------------*/
void COMPRESS_GZ::Clean()
{
  param1 = NULL;
}

