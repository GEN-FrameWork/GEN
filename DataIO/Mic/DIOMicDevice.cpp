/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOMicDevice.cpp
* 
* @class      DIOMICDEVICE
* @brief      Data Input/Output Mic enumerated device descriptor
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

#include "DIOMicDevice.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOMICDEVICE::DIOMICDEVICE()
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOMICDEVICE::DIOMICDEVICE()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOMICDEVICE::~DIOMICDEVICE()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOMICDEVICE::~DIOMICDEVICE()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOMIC_TYPE DIOMICDEVICE::GetType()
* @brief      Get type
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOMIC_TYPE DIOMICDEVICE::GetType()
{
  return type;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOMICDEVICE::SetType(DIOMIC_TYPE type)
* @brief      Set type
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOMICDEVICE::SetType(DIOMIC_TYPE type)
{
  this->type = type;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSTRING* DIOMICDEVICE::GetID()
* @brief      Get ID
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOMICDEVICE::GetID()
{
  return &id;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSTRING* DIOMICDEVICE::GetName()
* @brief      Get name
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOMICDEVICE::GetName()
{
  return &name;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSTRING* DIOMICDEVICE::GetUSBPath()
* @brief      Get USB path hint (optional association with a camera composite)
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOMICDEVICE::GetUSBPath()
{
  return &usbpath;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOMICDEVICE::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOMICDEVICE::Clean()
{
  type = DIOMIC_TYPE_UNKNOWN;
}

