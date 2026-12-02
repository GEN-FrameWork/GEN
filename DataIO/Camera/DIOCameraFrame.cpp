/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOCameraFrame.cpp
* 
* @class      DIOCAMERAFRAME
* @brief      Data Input/Output Camera frame (pixels + metadata)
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



/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOCameraFrame.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCAMERAFRAME::DIOCAMERAFRAME()
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCAMERAFRAME::DIOCAMERAFRAME() : buffer(true)
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCAMERAFRAME::~DIOCAMERAFRAME()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCAMERAFRAME::~DIOCAMERAFRAME()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCAMERAFRAME& DIOCAMERAFRAME::operator = (DIOCAMERAFRAME& other)
* @brief      Operator =
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCAMERAFRAME& DIOCAMERAFRAME::operator = (DIOCAMERAFRAME& other)
{
  CopyFrom(other);
  return (*this);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCAMERAFRAME::CopyFrom(DIOCAMERAFRAME& other)
* @brief      Copy from
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCAMERAFRAME::CopyFrom(DIOCAMERAFRAME& other)
{
  width       = other.width;
  height      = other.height;
  stride      = other.stride;
  pixelformat = other.pixelformat;
  timestamp   = other.timestamp;
  sequence    = other.sequence;

  buffer.Delete();
  if(other.buffer.GetSize())
    {
      buffer.Add(other.buffer.Get(), other.buffer.GetSize());
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCAMERAFRAME::GetWidth()
* @brief      Get width
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCAMERAFRAME::GetWidth()
{
  return width;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCAMERAFRAME::SetWidth(XDWORD width)
* @brief      Set width
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERAFRAME::SetWidth(XDWORD width)
{
  this->width = width;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCAMERAFRAME::GetHeight()
* @brief      Get height
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCAMERAFRAME::GetHeight()
{
  return height;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCAMERAFRAME::SetHeight(XDWORD height)
* @brief      Set height
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERAFRAME::SetHeight(XDWORD height)
{
  this->height = height;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCAMERAFRAME::GetStride()
* @brief      Get stride
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCAMERAFRAME::GetStride()
{
  return stride;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCAMERAFRAME::SetStride(XDWORD stride)
* @brief      Set stride
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERAFRAME::SetStride(XDWORD stride)
{
  this->stride = stride;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCAMERA_PIXELFORMAT DIOCAMERAFRAME::GetPixelFormat()
* @brief      Get pixel format
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCAMERA_PIXELFORMAT DIOCAMERAFRAME::GetPixelFormat()
{
  return pixelformat;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCAMERAFRAME::SetPixelFormat(DIOCAMERA_PIXELFORMAT pixelformat)
* @brief      Set pixel format
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERAFRAME::SetPixelFormat(DIOCAMERA_PIXELFORMAT pixelformat)
{
  this->pixelformat = pixelformat;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XQWORD DIOCAMERAFRAME::GetTimestamp()
* @brief      Get timestamp
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XQWORD DIOCAMERAFRAME::GetTimestamp()
{
  return timestamp;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCAMERAFRAME::SetTimestamp(XQWORD timestamp)
* @brief      Set timestamp
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERAFRAME::SetTimestamp(XQWORD timestamp)
{
  this->timestamp = timestamp;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XQWORD DIOCAMERAFRAME::GetSequence()
* @brief      Get sequence
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XQWORD DIOCAMERAFRAME::GetSequence()
{
  return sequence;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCAMERAFRAME::SetSequence(XQWORD sequence)
* @brief      Set sequence
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERAFRAME::SetSequence(XQWORD sequence)
{
  this->sequence = sequence;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XBUFFER* DIOCAMERAFRAME::GetBuffer()
* @brief      Get buffer
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XBUFFER* DIOCAMERAFRAME::GetBuffer()
{
  return &buffer;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCAMERAFRAME::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERAFRAME::Clean()
{
  width       = 0;
  height      = 0;
  stride      = 0;
  pixelformat = DIOCAMERA_PIXELFORMAT_UNKNOWN;
  timestamp   = 0;
  sequence    = 0;
}


