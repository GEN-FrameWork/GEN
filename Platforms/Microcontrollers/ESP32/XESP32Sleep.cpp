/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       XESP32Sleep.cpp
* 
* @class      XESP32SLEEP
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

#include "XESP32Sleep.h"

#include "XESP32_HAL.h"

#include "XESP32Thread.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XESP32SLEEP::XESP32SLEEP()
* @brief      Constructor of class
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
XESP32SLEEP::XESP32SLEEP()
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XESP32SLEEP::~XESP32SLEEP()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
XESP32SLEEP::~XESP32SLEEP()
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XESP32SLEEP::Seconds(int seconds)
* @brief      Seconds
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  seconds : Seconds value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XESP32SLEEP::Seconds(int seconds)
{
  for(int c=0; c<seconds; c++)
    {
      MilliSeconds(1000);
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XESP32SLEEP::MilliSeconds(int milliseconds)
* @brief      Milli seconds
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  milliseconds : Milliseconds value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XESP32SLEEP::MilliSeconds(int milliseconds)
{
  XQWORD starttime = (XQWORD)esp_timer_get_time();

  XESP32THREAD::ExecuteFunctions();

  if(milliseconds <= 0) return;

  XQWORD waittime = (XQWORD)milliseconds * 1000;

  while(true)
    {
      XQWORD elapsedtime = (XQWORD)esp_timer_get_time() - starttime;
      if(elapsedtime >= waittime) break;

      XDWORD remaining = (XDWORD)((waittime - elapsedtime + 999) / 1000);
      if(remaining > XESP32SLEEP_THREADSLICE) remaining = XESP32SLEEP_THREADSLICE;

      TickType_t ticks = pdMS_TO_TICKS(remaining);
      if(!ticks) ticks = 1;

      vTaskDelay(ticks);

      if(((XQWORD)esp_timer_get_time() - starttime) < waittime) XESP32THREAD::ExecuteFunctions();
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XESP32SLEEP::MicroSeconds(int microseconds)
* @brief      Micro seconds
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  microseconds : Microseconds value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XESP32SLEEP::MicroSeconds(int microseconds)
{
  if(microseconds <= 0) return;

  esp_rom_delay_us((uint32_t)microseconds);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XESP32SLEEP::NanoSeconds(int nanoseconds)
* @brief      Nano seconds
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  nanoseconds : Nanoseconds value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XESP32SLEEP::NanoSeconds(int nanoseconds)
{
  if(nanoseconds <= 0) return;

  // The shortest available wait is one microsecond.
  esp_rom_delay_us((uint32_t)(((XQWORD)nanoseconds + 999) / 1000));
}

