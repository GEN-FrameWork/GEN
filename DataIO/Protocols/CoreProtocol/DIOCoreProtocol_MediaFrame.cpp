/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOCoreProtocol_MediaFrame.cpp
* 
* @class      DIOCOREPROTOCOL_MEDIAFRAME
* @brief      Data Input/Output Core Protocol media frame envelope (fire-and-forget)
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



#ifdef DIO_COREPROTOCOL_MEDIAFRAME_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOCoreProtocol_MediaFrame.h"

#include <string.h>



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_MEDIAFRAME::DIOCOREPROTOCOL_MEDIAFRAME()
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_MEDIAFRAME::DIOCOREPROTOCOL_MEDIAFRAME() : payload(true)
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_MEDIAFRAME::~DIOCOREPROTOCOL_MEDIAFRAME()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_MEDIAFRAME::~DIOCOREPROTOCOL_MEDIAFRAME()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_MEDIAFRAME& DIOCOREPROTOCOL_MEDIAFRAME::operator = (DIOCOREPROTOCOL_MEDIAFRAME& other)
* @brief      Operator =
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_MEDIAFRAME& DIOCOREPROTOCOL_MEDIAFRAME::operator = (DIOCOREPROTOCOL_MEDIAFRAME& other)
{
  CopyFrom(other);
  return (*this);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_MEDIAFRAME::CopyFrom(DIOCOREPROTOCOL_MEDIAFRAME& other)
* @brief      Copy from
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_MEDIAFRAME::CopyFrom(DIOCOREPROTOCOL_MEDIAFRAME& other)
{
  stream_id   = other.stream_id;
  pixelformat = other.pixelformat;
  width       = other.width;
  height      = other.height;
  sequence    = other.sequence;
  timestamp   = other.timestamp;

  payload.Delete();
  if(other.payload.GetSize())
    {
      payload.Add(other.payload.Get(), other.payload.GetSize());
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_MEDIAFRAME::MoveFrom(DIOCOREPROTOCOL_MEDIAFRAME& other)
* @brief      Move metadata and payload ownership from another frame
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_MEDIAFRAME::MoveFrom(DIOCOREPROTOCOL_MEDIAFRAME& other)
{
  if(this == &other)
    {
      return true;
    }

  stream_id   = other.stream_id;
  pixelformat = other.pixelformat;
  width       = other.width;
  height      = other.height;
  sequence    = other.sequence;
  timestamp   = other.timestamp;

  payload.Delete();
  payload.SwapWith(other.payload);

  other.stream_id   = 0;
  other.pixelformat = 0;
  other.width       = 0;
  other.height      = 0;
  other.sequence    = 0;
  other.timestamp   = 0;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCOREPROTOCOL_MEDIAFRAME::GetStreamID()
* @brief      Get stream ID
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_MEDIAFRAME::GetStreamID()
{
  return stream_id;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_MEDIAFRAME::SetStreamID(XDWORD stream_id)
* @brief      Set stream ID
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_MEDIAFRAME::SetStreamID(XDWORD stream_id)
{
  this->stream_id = stream_id;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCOREPROTOCOL_MEDIAFRAME::GetPixelFormat()
* @brief      Get pixel format (DIOCAMERA_PIXELFORMAT values)
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_MEDIAFRAME::GetPixelFormat()
{
  return pixelformat;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_MEDIAFRAME::SetPixelFormat(XDWORD pixelformat)
* @brief      Set pixel format
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_MEDIAFRAME::SetPixelFormat(XDWORD pixelformat)
{
  this->pixelformat = pixelformat;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCOREPROTOCOL_MEDIAFRAME::GetWidth()
* @brief      Get width
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_MEDIAFRAME::GetWidth()
{
  return width;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_MEDIAFRAME::SetWidth(XDWORD width)
* @brief      Set width
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_MEDIAFRAME::SetWidth(XDWORD width)
{
  this->width = width;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCOREPROTOCOL_MEDIAFRAME::GetHeight()
* @brief      Get height
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_MEDIAFRAME::GetHeight()
{
  return height;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_MEDIAFRAME::SetHeight(XDWORD height)
* @brief      Set height
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_MEDIAFRAME::SetHeight(XDWORD height)
{
  this->height = height;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XQWORD DIOCOREPROTOCOL_MEDIAFRAME::GetSequence()
* @brief      Get sequence
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XQWORD DIOCOREPROTOCOL_MEDIAFRAME::GetSequence()
{
  return sequence;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_MEDIAFRAME::SetSequence(XQWORD sequence)
* @brief      Set sequence
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_MEDIAFRAME::SetSequence(XQWORD sequence)
{
  this->sequence = sequence;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XQWORD DIOCOREPROTOCOL_MEDIAFRAME::GetTimestamp()
* @brief      Get timestamp
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XQWORD DIOCOREPROTOCOL_MEDIAFRAME::GetTimestamp()
{
  return timestamp;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_MEDIAFRAME::SetTimestamp(XQWORD timestamp)
* @brief      Set timestamp
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_MEDIAFRAME::SetTimestamp(XQWORD timestamp)
{
  this->timestamp = timestamp;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XBUFFER* DIOCOREPROTOCOL_MEDIAFRAME::GetPayload()
* @brief      Get payload
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XBUFFER* DIOCOREPROTOCOL_MEDIAFRAME::GetPayload()
{
  return &payload;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_MEDIAFRAME::Serialize()
* @brief      Serialize meta fields (without payload)
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_MEDIAFRAME::Serialize()
{
  Primitive_Add<XDWORD>(stream_id  , DIOCOREPROTOCOL_MEDIAFRAME_VAR_STREAM_ID);
  Primitive_Add<XDWORD>(pixelformat, DIOCOREPROTOCOL_MEDIAFRAME_VAR_PIXELFORMAT);
  Primitive_Add<XDWORD>(width      , DIOCOREPROTOCOL_MEDIAFRAME_VAR_WIDTH);
  Primitive_Add<XDWORD>(height     , DIOCOREPROTOCOL_MEDIAFRAME_VAR_HEIGHT);
  Primitive_Add<XQWORD>(sequence   , DIOCOREPROTOCOL_MEDIAFRAME_VAR_SEQUENCE);
  Primitive_Add<XQWORD>(timestamp  , DIOCOREPROTOCOL_MEDIAFRAME_VAR_TIMESTAMP);
  Primitive_Add<XDWORD>(payload.GetSize(), DIOCOREPROTOCOL_MEDIAFRAME_VAR_PAYLOAD_SIZE);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_MEDIAFRAME::Deserialize()
* @brief      Deserialize meta fields (without payload)
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_MEDIAFRAME::Deserialize()
{
  XDWORD payloadsize = 0;

  Primitive_Extract<XDWORD>(stream_id  , DIOCOREPROTOCOL_MEDIAFRAME_VAR_STREAM_ID);
  Primitive_Extract<XDWORD>(pixelformat, DIOCOREPROTOCOL_MEDIAFRAME_VAR_PIXELFORMAT);
  Primitive_Extract<XDWORD>(width      , DIOCOREPROTOCOL_MEDIAFRAME_VAR_WIDTH);
  Primitive_Extract<XDWORD>(height     , DIOCOREPROTOCOL_MEDIAFRAME_VAR_HEIGHT);
  Primitive_Extract<XQWORD>(sequence   , DIOCOREPROTOCOL_MEDIAFRAME_VAR_SEQUENCE);
  Primitive_Extract<XQWORD>(timestamp  , DIOCOREPROTOCOL_MEDIAFRAME_VAR_TIMESTAMP);
  Primitive_Extract<XDWORD>(payloadsize, DIOCOREPROTOCOL_MEDIAFRAME_VAR_PAYLOAD_SIZE);

  (void)payloadsize;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_MEDIAFRAME::SerializeEnvelope(XBUFFER& out)
* @brief      Serialize binary envelope (meta + payload)
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_MEDIAFRAME::SerializeEnvelope(XBUFFER& out)
{
  out.Delete();

  if(!out.Add((XDWORD)DIOCOREPROTOCOL_MEDIAFRAME_MAGIC))   return false;
  if(!out.Add((XDWORD)DIOCOREPROTOCOL_MEDIAFRAME_VERSION)) return false;
  if(!out.Add(stream_id))                                  return false;
  if(!out.Add(pixelformat))                                return false;
  if(!out.Add(width))                                      return false;
  if(!out.Add(height))                                     return false;
  if(!out.Add(sequence))                                   return false;
  if(!out.Add(timestamp))                                  return false;
  if(!out.Add((XDWORD)payload.GetSize()))                  return false;

  if(payload.GetSize() && !out.Add(payload))
    {
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_MEDIAFRAME::DeserializeEnvelope(XBUFFER& in)
* @brief      Deserialize binary envelope (meta + payload)
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_MEDIAFRAME::DeserializeEnvelope(XBUFFER& in)
{
  XDWORD magic   = 0;
  XDWORD version = 0;
  XDWORD size    = 0;

  Clean();
  payload.Delete();

  // Each front Extract memmoves the remaining payload. A 640x480 RGB frame is
  // about 900 KiB, so reading the header field by field copies that payload once
  // per field. Read the fixed header by offset and remove the envelope once.
  const XDWORD headersize = (6 * sizeof(XDWORD)) + (2 * sizeof(XQWORD)) + sizeof(XDWORD);
  XBYTE*       data       = in.Get();
  XDWORD       insize     = in.GetSize();
  bool         little     = in.GetLocalHardwareUseLittleEndian();

  if(!data || (insize < headersize))
    {
      return false;
    }

  memcpy(&magic      , &data[0] , sizeof(XDWORD));
  memcpy(&version    , &data[4] , sizeof(XDWORD));
  memcpy(&stream_id  , &data[8] , sizeof(XDWORD));
  memcpy(&pixelformat, &data[12], sizeof(XDWORD));
  memcpy(&width      , &data[16], sizeof(XDWORD));
  memcpy(&height     , &data[20], sizeof(XDWORD));
  memcpy(&sequence   , &data[24], sizeof(XQWORD));
  memcpy(&timestamp  , &data[32], sizeof(XQWORD));
  memcpy(&size       , &data[40], sizeof(XDWORD));

  if(little)
    {
      SWAPDWORD(magic);
      SWAPDWORD(version);
      SWAPDWORD(stream_id);
      SWAPDWORD(pixelformat);
      SWAPDWORD(width);
      SWAPDWORD(height);
      SWAPQWORD(sequence);
      SWAPQWORD(timestamp);
      SWAPDWORD(size);
    }

  if(magic != DIOCOREPROTOCOL_MEDIAFRAME_MAGIC)
    {
      return false;
    }

  if(version != DIOCOREPROTOCOL_MEDIAFRAME_VERSION)
    {
      return false;
    }

  if(size > (insize - headersize))
    {
      return false;
    }

  // The pixel payload is the bulk of the envelope. When the buffer holds only
  // this envelope, drop the fixed header and take the remaining bytes instead of
  // copying them into the frame.
  if(insize == (headersize + size))
    {
      if(in.Extract(NULL, 0, headersize) != headersize)
        {
          return false;
        }

      payload.Delete();
      if(!payload.SwapWith(in))
        {
          return false;
        }

      return true;
    }

  if(size)
    {
      if(!payload.Add(&data[headersize], size))
        {
          payload.Delete();
          return false;
        }
    }

  in.Extract(NULL, 0, headersize + size);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_MEDIAFRAME::Clean()
* @brief      Clean the attributes of the class
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_MEDIAFRAME::Clean()
{
  stream_id   = 0;
  pixelformat = 0;
  width       = 0;
  height      = 0;
  sequence    = 0;
  timestamp   = 0;
}



#endif  /* DIO_COREPROTOCOL_MEDIAFRAME_ACTIVE */
