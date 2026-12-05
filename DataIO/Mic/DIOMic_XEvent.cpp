/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOMic_XEvent.cpp
* 
* @class      DIOMIC_XEVENT
* @brief      Data Input/Output Mic extended event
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



#ifdef DIO_MIC_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOMic_XEvent.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOMIC_XEVENT::DIOMIC_XEVENT(XSUBJECT* subject, XDWORD type, XDWORD family)
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOMIC_XEVENT::DIOMIC_XEVENT(XSUBJECT* subject, XDWORD type, XDWORD family) : XEVENT(subject, type, family)
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOMIC_XEVENT::~DIOMIC_XEVENT()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOMIC_XEVENT::~DIOMIC_XEVENT()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOMIC* DIOMIC_XEVENT::GetMic()
* @brief      Get mic
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOMIC* DIOMIC_XEVENT::GetMic()
{
  return mic;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOMIC_XEVENT::SetMic(DIOMIC* mic)
* @brief      Set mic
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOMIC_XEVENT::SetMic(DIOMIC* mic)
{
  this->mic = mic;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOMICSAMPLE* DIOMIC_XEVENT::GetSample()
* @brief      Get sample
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOMICSAMPLE* DIOMIC_XEVENT::GetSample()
{
  return sample;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOMIC_XEVENT::SetSample(DIOMICSAMPLE* sample)
* @brief      Set sample
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOMIC_XEVENT::SetSample(DIOMICSAMPLE* sample)
{
  this->sample = sample;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOMIC_XEVENT::GetErrorCode()
* @brief      Get error code
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOMIC_XEVENT::GetErrorCode()
{
  return errorcode;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOMIC_XEVENT::SetErrorCode(XDWORD code)
* @brief      Set error code
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOMIC_XEVENT::SetErrorCode(XDWORD code)
{
  errorcode = code;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSTRING* DIOMIC_XEVENT::GetErrorMessage()
* @brief      Get error message
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOMIC_XEVENT::GetErrorMessage()
{
  return &errormessage;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOMIC_XEVENT::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOMIC_XEVENT::Clean()
{
  mic       = NULL;
  sample    = NULL;
  errorcode = 0;
}


#endif
