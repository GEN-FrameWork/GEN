/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOMicConfig.cpp
* 
* @class      DIOMICCONFIG
* @brief      Data Input/Output Mic configuration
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

#include "DIOMicConfig.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOMICCONFIG::DIOMICCONFIG()
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOMICCONFIG::DIOMICCONFIG()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOMICCONFIG::~DIOMICCONFIG()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOMICCONFIG::~DIOMICCONFIG()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOMIC_TYPE DIOMICCONFIG::GetType()
* @brief      Get type
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOMIC_TYPE DIOMICCONFIG::GetType()
{
  return type;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOMICCONFIG::SetType(DIOMIC_TYPE type)
* @brief      Set type
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOMICCONFIG::SetType(DIOMIC_TYPE type)
{
  this->type = type;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSTRING* DIOMICCONFIG::GetDeviceID()
* @brief      Get device ID
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOMICCONFIG::GetDeviceID()
{
  return &deviceid;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOMICCONFIG::GetSampleRate()
* @brief      Get sample rate
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOMICCONFIG::GetSampleRate()
{
  return samplerate;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOMICCONFIG::SetSampleRate(XDWORD samplerate)
* @brief      Set sample rate
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOMICCONFIG::SetSampleRate(XDWORD samplerate)
{
  this->samplerate = samplerate;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOMICCONFIG::GetChannels()
* @brief      Get channels
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOMICCONFIG::GetChannels()
{
  return channels;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOMICCONFIG::SetChannels(XDWORD channels)
* @brief      Set channels
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOMICCONFIG::SetChannels(XDWORD channels)
{
  this->channels = channels;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOMIC_SAMPLEFORMAT DIOMICCONFIG::GetSampleFormat()
* @brief      Get sample format
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOMIC_SAMPLEFORMAT DIOMICCONFIG::GetSampleFormat()
{
  return sampleformat;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOMICCONFIG::SetSampleFormat(DIOMIC_SAMPLEFORMAT sampleformat)
* @brief      Set sample format
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOMICCONFIG::SetSampleFormat(DIOMIC_SAMPLEFORMAT sampleformat)
{
  this->sampleformat = sampleformat;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOMICCONFIG::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOMICCONFIG::Clean()
{
  type         = DIOMIC_TYPE_UNKNOWN;
  samplerate   = 48000;
  channels     = 1;
  sampleformat = DIOMIC_SAMPLEFORMAT_S16LE;
}

