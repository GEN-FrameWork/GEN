/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       XSTM32Rand.cpp
* 
* @class      XSTM32RAND
* @brief      eXtended utils STM32 rand class
* @ingroup    PLATFORM_STM32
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

/*---- PRECOMPILATION CONTROL ----------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/
#include "XTrace.h"

#include "XSTM32_HAL.h"
#include "XSTM32Rand.h"

#include <string.h>

#include "XMemory_Control.h"

/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#if defined(RNG) && defined(HAL_RNG_MODULE_ENABLED)
#define XSTM32RAND_HARDWARE_RNG
#endif

/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

#ifdef XSTM32RAND_HARDWARE_RNG
static RNG_HandleTypeDef XSTM32RAND_rnghandle;
static bool              XSTM32RAND_hardwareini = false;
#endif

/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


#ifdef XSTM32RAND_HARDWARE_RNG
extern "C"
{

/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void HAL_RNG_MspInit(RNG_HandleTypeDef* hrng)
* @brief      Enable the STM32 hardware RNG clock
* @ingroup    PLATFORM_STM32
*
* @param[in]  hrng : RNG handle.
*
* --------------------------------------------------------------------------------------------------------------------*/
void HAL_RNG_MspInit(RNG_HandleTypeDef* hrng)
{
  if(!hrng) return;

  #if defined(HW_STM32WB55XX)
  RCC_PeriphCLKInitTypeDef periphclk;

  memset(&periphclk, 0, sizeof(periphclk));
  periphclk.PeriphClockSelection = RCC_PERIPHCLK_RNG;
  periphclk.RngClockSelection    = RCC_RNGCLKSOURCE_HSI48;
  if(HAL_RCCEx_PeriphCLKConfig(&periphclk) != HAL_OK) return;
  #endif

  __HAL_RCC_RNG_CLK_ENABLE();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void HAL_RNG_MspDeInit(RNG_HandleTypeDef* hrng)
* @brief      Disable the STM32 hardware RNG clock
* @ingroup    PLATFORM_STM32
*
* @param[in]  hrng : RNG handle.
*
* --------------------------------------------------------------------------------------------------------------------*/
void HAL_RNG_MspDeInit(RNG_HandleTypeDef* hrng)
{
  if(!hrng) return;

  __HAL_RCC_RNG_CLK_DISABLE();
}

}
#endif


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSTM32RAND::XSTM32RAND()
* @brief      Constructor of class
* @ingroup    PLATFORM_STM32
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSTM32RAND::XSTM32RAND()
{
  Clean();

  Ini();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSTM32RAND::~XSTM32RAND()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_STM32
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSTM32RAND::~XSTM32RAND()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XSTM32RAND::Ini()
* @brief      Initialize the object
* @ingroup    PLATFORM_STM32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XSTM32RAND::Ini()
{
  #ifdef XSTM32RAND_HARDWARE_RNG

  XDWORD discard = 0;

  if(XSTM32RAND_hardwareini) return true;

  memset(&XSTM32RAND_rnghandle, 0, sizeof(XSTM32RAND_rnghandle));
  XSTM32RAND_rnghandle.Instance = RNG;

  if(HAL_RNG_Init(&XSTM32RAND_rnghandle) != HAL_OK) return false;

  XSTM32RAND_hardwareini = true;

  if(!HardwareGenerate((XBYTE*)&discard, sizeof(discard)))
    {
      HAL_RNG_DeInit(&XSTM32RAND_rnghandle);
      XSTM32RAND_hardwareini = false;
      return false;
    }

  return true;

  #else

  const int prime1 = 42;
  const int prime2 = 89;

  initialvalue = HAL_GetTick();

  initialvalue += (initialvalue * prime1) + prime2;

  srand(initialvalue);

  return true;

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XSTM32RAND::IsCryptographicallySecure()
* @brief      Report whether this platform provider is cryptographically secure
* @ingroup    PLATFORM_STM32
* 
* @return     bool : true when the MCU hardware RNG is initialized.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XSTM32RAND::IsCryptographicallySecure()
{
  #ifdef XSTM32RAND_HARDWARE_RNG
  return XSTM32RAND_hardwareini;
  #else
  return false;
  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XSTM32RAND::Generate(XBYTE* buffer, XDWORD size)
* @brief      Generate random bytes
* @ingroup    PLATFORM_STM32
* 
* @param[out] buffer : Buffer where the random bytes are stored.
* @param[in]  size : Size of the buffer in bytes.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XSTM32RAND::Generate(XBYTE* buffer, XDWORD size)
{
  if(!size) return true;
  if(!buffer) return false;

  #ifdef XSTM32RAND_HARDWARE_RNG

  if(!XSTM32RAND_hardwareini && !Ini())
    {
      memset(buffer, 0, size);
      return false;
    }

  if(!HardwareGenerate(buffer, size))
    {
      memset(buffer, 0, size);
      return false;
    }

  return true;

  #else

  return XRAND::Generate(buffer, size);

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int XSTM32RAND::MaxElements(int max)
* @brief      Max elements
* @ingroup    PLATFORM_STM32
* 
* @param[in]  max : Max value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int XSTM32RAND::MaxElements(int max)
{
  if(max <= 0) return 0;

  return Between(0, max-1);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int XSTM32RAND::Max(int max)
* @brief      Max
* @ingroup    PLATFORM_STM32
* 
* @param[in]  max : Max value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int XSTM32RAND::Max(int max)
{
  if(max <= 0) return 0;

  return Between(0, max);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int XSTM32RAND::Between(int min, int max)
* @brief      Between
* @ingroup    PLATFORM_STM32
* 
* @param[in]  min : Min value.
* @param[in]  max : Max value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int XSTM32RAND::Between(int min, int max)
{
  if(min >= max) return min;

  #ifdef XSTM32RAND_HARDWARE_RNG

  XQWORD range = (XQWORD)((XQWORDSIG)max - (XQWORDSIG)min) + 1;
  XQWORD total = ((XQWORD)0xFFFFFFFF) + 1;
  XQWORD limit = total - (total % range);
  XDWORD value = 0;

  do
    {
      if(!Generate((XBYTE*)&value, sizeof(value))) return min;
    }
  while((XQWORD)value >= limit);

  return (int)((XQWORDSIG)min + (XQWORDSIG)((XQWORD)value % range));

  #else

  return GETRANDOM(min, max);

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XSTM32RAND::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_STM32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XSTM32RAND::Clean()
{
  initialvalue = 0;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSTM32RAND::HardwareRecover()
* @brief      Recover the hardware RNG after a seed error
* @note       INTERNAL
* @ingroup    PLATFORM_STM32
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSTM32RAND::HardwareRecover()
{
  #ifdef XSTM32RAND_HARDWARE_RNG

  HAL_RNG_DeInit(&XSTM32RAND_rnghandle);
  XSTM32RAND_hardwareini = false;

  memset(&XSTM32RAND_rnghandle, 0, sizeof(XSTM32RAND_rnghandle));
  XSTM32RAND_rnghandle.Instance = RNG;

  if(HAL_RNG_Init(&XSTM32RAND_rnghandle) != HAL_OK) return false;

  XSTM32RAND_hardwareini = true;

  return true;

  #else

  return false;

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSTM32RAND::HardwareGenerate(XBYTE* buffer, XDWORD size)
* @brief      Fill a buffer from the STM32 hardware RNG
* @note       INTERNAL
* @ingroup    PLATFORM_STM32
*
* @param[out] buffer : Buffer where the random bytes are stored.
* @param[in]  size : Size of the buffer in bytes.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSTM32RAND::HardwareGenerate(XBYTE* buffer, XDWORD size)
{
  #ifdef XSTM32RAND_HARDWARE_RNG

  XDWORD generated = 0;
  bool   recovered = false;

  if(!buffer) return false;

  while(generated < size)
    {
      uint32_t word = 0;

      if(HAL_RNG_GenerateRandomNumber(&XSTM32RAND_rnghandle, &word) != HAL_OK)
        {
          if((__HAL_RNG_GET_FLAG(&XSTM32RAND_rnghandle, RNG_FLAG_SECS) != RESET) && !recovered)
            {
              recovered = true;
              if(HardwareRecover()) continue;
            }

          return false;
        }

      if(__HAL_RNG_GET_FLAG(&XSTM32RAND_rnghandle, RNG_FLAG_CECS) != RESET) return false;

      if(__HAL_RNG_GET_FLAG(&XSTM32RAND_rnghandle, RNG_FLAG_SECS) != RESET)
        {
          if(recovered) return false;

          recovered = true;
          if(!HardwareRecover()) return false;

          continue;
        }

      XDWORD remain = size - generated;
      XDWORD copy   = (remain < sizeof(word)) ? remain : (XDWORD)sizeof(word);

      memcpy(&buffer[generated], &word, copy);
      generated += copy;
    }

  return true;

  #else

  return false;

  #endif
}
