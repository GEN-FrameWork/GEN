/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOCameraConfig.cpp
* 
* @class      DIOCAMERACONFIG
* @brief      Data Input/Output Camera configuration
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

#include "DIOCameraConfig.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOCAMERARESOLUTION::DIOCAMERARESOLUTION()
* @brief      Constructor of class
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOCAMERARESOLUTION::DIOCAMERARESOLUTION()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOCAMERARESOLUTION::DIOCAMERARESOLUTION(XDWORD width, XDWORD height, XDWORD maxfps)
* @brief      Constructor of class
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOCAMERARESOLUTION::DIOCAMERARESOLUTION(XDWORD width, XDWORD height, XDWORD maxfps)
{
  Clean();
  this->width  = width;
  this->height = height;
  this->maxfps = maxfps;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOCAMERARESOLUTION::~DIOCAMERARESOLUTION()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOCAMERARESOLUTION::~DIOCAMERARESOLUTION()
{
  Clean();
}


XDWORD DIOCAMERARESOLUTION::GetWidth()  const { return width;  }
XDWORD DIOCAMERARESOLUTION::GetHeight() const { return height; }
XDWORD DIOCAMERARESOLUTION::GetMaxFPS() const { return maxfps; }

void DIOCAMERARESOLUTION::SetWidth(XDWORD width)   { this->width  = width;  }
void DIOCAMERARESOLUTION::SetHeight(XDWORD height) { this->height = height; }
void DIOCAMERARESOLUTION::SetMaxFPS(XDWORD maxfps) { this->maxfps = maxfps; }

void DIOCAMERARESOLUTION::Clean()
{
  width  = 0;
  height = 0;
  maxfps = 0;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCAMERACONFIG::DIOCAMERACONFIG()
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCAMERACONFIG::DIOCAMERACONFIG()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCAMERACONFIG::~DIOCAMERACONFIG()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCAMERACONFIG::~DIOCAMERACONFIG()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCAMERA_TYPE DIOCAMERACONFIG::GetType()
* @brief      Get type
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCAMERA_TYPE DIOCAMERACONFIG::GetType()
{
  return type;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCAMERACONFIG::SetType(DIOCAMERA_TYPE type)
* @brief      Set type
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERACONFIG::SetType(DIOCAMERA_TYPE type)
{
  this->type = type;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSTRING* DIOCAMERACONFIG::GetDeviceID()
* @brief      Get device ID
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOCAMERACONFIG::GetDeviceID()
{
  return &deviceid;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSTRING* DIOCAMERACONFIG::GetURI()
* @brief      Get URI
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOCAMERACONFIG::GetURI()
{
  return &uri;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSTRING* DIOCAMERACONFIG::GetUser()
* @brief      Get user
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOCAMERACONFIG::GetUser()
{
  return &user;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSTRING* DIOCAMERACONFIG::GetPassword()
* @brief      Get password
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOCAMERACONFIG::GetPassword()
{
  return &password;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCAMERACONFIG::GetWidth()
* @brief      Get width
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCAMERACONFIG::GetWidth()
{
  return width;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCAMERACONFIG::SetWidth(XDWORD width)
* @brief      Set width
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERACONFIG::SetWidth(XDWORD width)
{
  this->width = width;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCAMERACONFIG::GetHeight()
* @brief      Get height
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCAMERACONFIG::GetHeight()
{
  return height;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCAMERACONFIG::SetHeight(XDWORD height)
* @brief      Set height
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERACONFIG::SetHeight(XDWORD height)
{
  this->height = height;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCAMERACONFIG::GetFPS()
* @brief      Get FPS
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCAMERACONFIG::GetFPS()
{
  return fps;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCAMERACONFIG::SetFPS(XDWORD fps)
* @brief      Set FPS
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERACONFIG::SetFPS(XDWORD fps)
{
  this->fps = fps;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCAMERA_PIXELFORMAT DIOCAMERACONFIG::GetPixelFormat()
* @brief      Get pixel format
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCAMERA_PIXELFORMAT DIOCAMERACONFIG::GetPixelFormat()
{
  return pixelformat;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCAMERACONFIG::SetPixelFormat(DIOCAMERA_PIXELFORMAT pixelformat)
* @brief      Set pixel format
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERACONFIG::SetPixelFormat(DIOCAMERA_PIXELFORMAT pixelformat)
{
  this->pixelformat = pixelformat;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCAMERACONFIG::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCAMERACONFIG::Clean()
{
  type        = DIOCAMERA_TYPE_UNKNOWN;
  width       = 640;
  height      = 480;
  fps         = 30;
  pixelformat = DIOCAMERA_PIXELFORMAT_RGB24;
}


