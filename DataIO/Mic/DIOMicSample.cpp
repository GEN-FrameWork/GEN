/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOMicSample.cpp
* 
* @class      DIOMICSAMPLE
* @brief      Data Input/Output Mic sample (PCM + metadata)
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

#include "DIOMicSample.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOMICSAMPLE::DIOMICSAMPLE()
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOMICSAMPLE::DIOMICSAMPLE() : buffer(true)
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOMICSAMPLE::~DIOMICSAMPLE()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOMICSAMPLE::~DIOMICSAMPLE()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOMICSAMPLE& DIOMICSAMPLE::operator = (DIOMICSAMPLE& other)
* @brief      Operator =
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOMICSAMPLE& DIOMICSAMPLE::operator = (DIOMICSAMPLE& other)
{
  CopyFrom(other);
  return (*this);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMICSAMPLE::CopyFrom(DIOMICSAMPLE& other)
* @brief      Copy from
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMICSAMPLE::CopyFrom(DIOMICSAMPLE& other)
{
  samplerate     = other.samplerate;
  channels       = other.channels;
  bytespersample = other.bytespersample;
  nsamples       = other.nsamples;
  sampleformat   = other.sampleformat;
  timestamp      = other.timestamp;
  sequence       = other.sequence;

  buffer.Delete();
  if(other.buffer.GetSize())
    {
      buffer.Add(other.buffer.Get(), other.buffer.GetSize());
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOMICSAMPLE::GetSampleRate()
* @brief      Get sample rate
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOMICSAMPLE::GetSampleRate()
{
  return samplerate;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOMICSAMPLE::SetSampleRate(XDWORD samplerate)
* @brief      Set sample rate
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOMICSAMPLE::SetSampleRate(XDWORD samplerate)
{
  this->samplerate = samplerate;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOMICSAMPLE::GetChannels()
* @brief      Get channels
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOMICSAMPLE::GetChannels()
{
  return channels;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOMICSAMPLE::SetChannels(XDWORD channels)
* @brief      Set channels
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOMICSAMPLE::SetChannels(XDWORD channels)
{
  this->channels = channels;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOMICSAMPLE::GetBytesPerSample()
* @brief      Get bytes per sample
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOMICSAMPLE::GetBytesPerSample()
{
  return bytespersample;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOMICSAMPLE::SetBytesPerSample(XDWORD bytespersample)
* @brief      Set bytes per sample
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOMICSAMPLE::SetBytesPerSample(XDWORD bytespersample)
{
  this->bytespersample = bytespersample;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOMICSAMPLE::GetNSamples()
* @brief      Get n samples
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOMICSAMPLE::GetNSamples()
{
  return nsamples;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOMICSAMPLE::SetNSamples(XDWORD nsamples)
* @brief      Set n samples
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOMICSAMPLE::SetNSamples(XDWORD nsamples)
{
  this->nsamples = nsamples;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOMIC_SAMPLEFORMAT DIOMICSAMPLE::GetSampleFormat()
* @brief      Get sample format
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOMIC_SAMPLEFORMAT DIOMICSAMPLE::GetSampleFormat()
{
  return sampleformat;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOMICSAMPLE::SetSampleFormat(DIOMIC_SAMPLEFORMAT sampleformat)
* @brief      Set sample format
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOMICSAMPLE::SetSampleFormat(DIOMIC_SAMPLEFORMAT sampleformat)
{
  this->sampleformat = sampleformat;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XQWORD DIOMICSAMPLE::GetTimestamp()
* @brief      Get timestamp
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XQWORD DIOMICSAMPLE::GetTimestamp()
{
  return timestamp;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOMICSAMPLE::SetTimestamp(XQWORD timestamp)
* @brief      Set timestamp
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOMICSAMPLE::SetTimestamp(XQWORD timestamp)
{
  this->timestamp = timestamp;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XQWORD DIOMICSAMPLE::GetSequence()
* @brief      Get sequence
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XQWORD DIOMICSAMPLE::GetSequence()
{
  return sequence;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOMICSAMPLE::SetSequence(XQWORD sequence)
* @brief      Set sequence
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOMICSAMPLE::SetSequence(XQWORD sequence)
{
  this->sequence = sequence;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XBUFFER* DIOMICSAMPLE::GetBuffer()
* @brief      Get buffer
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XBUFFER* DIOMICSAMPLE::GetBuffer()
{
  return &buffer;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOMICSAMPLE::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOMICSAMPLE::Clean()
{
  samplerate     = 0;
  channels       = 0;
  bytespersample = 0;
  nsamples       = 0;
  sampleformat   = DIOMIC_SAMPLEFORMAT_UNKNOWN;
  timestamp      = 0;
  sequence       = 0;
}

