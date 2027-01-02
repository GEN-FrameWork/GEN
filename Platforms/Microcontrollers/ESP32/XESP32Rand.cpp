/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       XESP32Rand.cpp
* 
* @class      XESP32RAND
* @brief      eXtended utils ESP32 rand class
* @ingroup    PLATFORM_ESP32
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

#include "XESP32Rand.h"

#include "XESP32_HAL.h"

#include "bootloader_random.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

int  XESP32RAND::radios          = 0;
bool XESP32RAND::internalentropy = false;
bool XESP32RAND::radiostarting   = false;


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XESP32RAND::XESP32RAND()
* @brief      Constructor of class
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
XESP32RAND::XESP32RAND()
{
  Clean();

  Ini();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XESP32RAND::~XESP32RAND()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
XESP32RAND::~XESP32RAND()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32RAND::Ini()
* @brief      Initialize the object
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32RAND::Ini()
{
  XBYTE data = 0;

  if(!radios) EnableInternalEntropy();

  return Generate(&data, sizeof(data));
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32RAND::IsCryptographicallySecure()
* @brief      Report whether the ESP32 provider is cryptographically secure
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true when a documented hardware entropy source is active.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32RAND::IsCryptographicallySecure()
{
  // ESP-IDF reports true random numbers while Wi-Fi/Bluetooth is running, or while
  // bootloader_random_enable() keeps the SAR ADC entropy source active.
  if(!radios) EnableInternalEntropy();

  return ((radios != 0) || internalentropy);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32RAND::Generate(XBYTE* buffer, XDWORD size)
* @brief      Generate random bytes using the ESP-IDF hardware-backed random provider
* @ingroup    PLATFORM_ESP32
* 
* @param[out] buffer : Destination buffer.
* @param[in]  size : Number of bytes to generate.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32RAND::Generate(XBYTE* buffer, XDWORD size)
{
  if(!size) return true;
  if(!buffer) return false;

  if(!radios) EnableInternalEntropy();

  esp_fill_random(buffer, size);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int XESP32RAND::MaxElements(int max)
* @brief      Max elements
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  max : Max value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int XESP32RAND::MaxElements(int max)
{
  if(max <= 0) return 0;

  return Between(0, max-1);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int XESP32RAND::Max(int max)
* @brief      Max
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  max : Max value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int XESP32RAND::Max(int max)
{
  if(max <= 0) return 0;

  return Between(0, max);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int XESP32RAND::Between(int min, int max)
* @brief      Between
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  min : Min value.
* @param[in]  max : Max value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int XESP32RAND::Between(int min, int max)
{
  if(min >= max) return min;

  XQWORD range = (XQWORD)((XQWORDSIG)max - (XQWORDSIG)min) + 1;
  XQWORD total = ((XQWORD)0xFFFFFFFF) + 1;
  XQWORD limit = total - (total % range);
  XDWORD value = 0;

  // Discard the values that would bias the result.
  do
    {
      value = (XDWORD)esp_random();
    }
  while((XQWORD)value >= limit);

  return (int)((XQWORDSIG)min + (XQWORDSIG)((XQWORD)value % range));
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XESP32RAND::SetRadioActive(int radio, bool active)
* @brief      Set whether a radio is feeding entropy to the hardware RNG
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  radio : radio value.
* @param[in]  active : active value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XESP32RAND::SetRadioActive(int radio, bool active)
{
  if(active)
    {
      DisableInternalEntropy();
      radios |= radio;
      radiostarting = false;
    }
   else
    {
      radios &= ~radio;
      if(!radios)
        {
          radiostarting = false;
          EnableInternalEntropy();
        }
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void XESP32RAND::PrepareRadioStart()
* @brief      Disable the SAR ADC entropy source before Wi-Fi or Bluetooth starts
* @ingroup    PLATFORM_ESP32
*
* --------------------------------------------------------------------------------------------------------------------*/
void XESP32RAND::PrepareRadioStart()
{
  radiostarting = true;
  DisableInternalEntropy();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void XESP32RAND::EnableInternalEntropy()
* @brief      Enable the ESP-IDF SAR ADC entropy source used without a radio
* @note       INTERNAL
* @ingroup    PLATFORM_ESP32
*
* --------------------------------------------------------------------------------------------------------------------*/
void XESP32RAND::EnableInternalEntropy()
{
  if(internalentropy || radios || radiostarting) return;

  bootloader_random_enable();
  internalentropy = true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void XESP32RAND::DisableInternalEntropy()
* @brief      Disable the ESP-IDF SAR ADC entropy source
* @note       INTERNAL
* @ingroup    PLATFORM_ESP32
*
* --------------------------------------------------------------------------------------------------------------------*/
void XESP32RAND::DisableInternalEntropy()
{
  if(!internalentropy) return;

  bootloader_random_disable();
  internalentropy = false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XESP32RAND::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XESP32RAND::Clean()
{
}

