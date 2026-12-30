/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOESP32GPIO.cpp
* 
* @class      DIOESP32GPIO
* @brief      Data Input/Output ESP32 General Port Input/Ouput (GPIO)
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

#if defined(DIO_ACTIVE) && defined(DIO_GPIO_ACTIVE)

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOESP32GPIO.h"

#include <stdint.h>
#include <string.h>

#include "GEN_ESP32_Board.h"

#include "XFactory.h"
#include "XThreadCollected.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

// Set by the GPIO ISR and consumed by the cooperative interrupt thread.
static volatile bool DIOESP32GPIO_interruptpending[XESP32_HAL_GPIOCOUNT];


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32GPIO::DIOESP32GPIO() : DIOGPIO()
* @brief      Constructor of class
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32GPIO::DIOESP32GPIO() : DIOGPIO()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32GPIO::~DIOESP32GPIO()
* @brief      Destructor of class
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32GPIO::~DIOESP32GPIO()
{
  End();

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32GPIO::Ini()
* @brief      Initialize the GPIO module
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32GPIO::Ini()
{
  if(threadinterrupt) return true;

  for(int c=0; c<XESP32_HAL_GPIOCOUNT; c++)
    {
      DIOESP32GPIO_interruptpending[c] = false;
    }

  threadinterrupt = CREATEXTHREAD(XTHREADGROUPID_UNGROUP, NL("DIOESP32GPIO::Ini"), ThreadInterrupt, (void*)this);
  if(!threadinterrupt) return false;

  if(!threadinterrupt->Ini())
    {
      DELETEXTHREAD(XTHREADGROUPID_UNGROUP, threadinterrupt);
      threadinterrupt = NULL;

      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32GPIO::SetMode(DIOGPIO_ENTRY* entry, XWORD mode)
* @brief      Configure a GPIO pin
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  entry : entry value.
* @param[in]  mode : mode value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32GPIO::SetMode(DIOGPIO_ENTRY* entry, XWORD mode)
{
  int pin = GetPin(entry);
  if(pin < 0) return false;

  if(mode & DIOGPIO_MODE_PWM) return false;

  bool isoutput    = (mode & DIOGPIO_MODE_OUTPUT)    ? true : false;
  bool isinterrupt = (mode & DIOGPIO_MODE_INTERRUPT) ? true : false;

  if(isoutput && isinterrupt) return false;
  if(isoutput && !GPIO_IS_VALID_OUTPUT_GPIO(pin)) return false;

  gpio_config_t config;

  memset(&config, 0, sizeof(config));

  config.pin_bit_mask = (1ULL << pin);
  config.mode         = isoutput ? GPIO_MODE_INPUT_OUTPUT : GPIO_MODE_INPUT;
  config.pull_up_en   = GPIO_PULLUP_DISABLE;
  config.pull_down_en = GPIO_PULLDOWN_DISABLE;
  config.intr_type    = isinterrupt ? GPIO_INTR_ANYEDGE : GPIO_INTR_DISABLE;

  if(mode == DIOGPIO_MODE_NONE) config.mode = GPIO_MODE_DISABLE;

  switch(entry->GetPullMode())
    {
      case DIOGPIO_PULLMODE_OFF   : break;
      case DIOGPIO_PULLMODE_UP    : config.pull_up_en   = GPIO_PULLUP_ENABLE;    break;
      case DIOGPIO_PULLMODE_DOWN  : config.pull_down_en = GPIO_PULLDOWN_ENABLE;  break;
      default                     : return false;
    }

  // Input-only pins have no pull resistors.
  if(!GPIO_IS_VALID_OUTPUT_GPIO(pin) && (entry->GetPullMode() != DIOGPIO_PULLMODE_OFF)) return false;

  Interrupt_Remove(pin);

  if(gpio_config(&config) != ESP_OK) return false;

  pinmask |= (1ULL << pin);

  if(isinterrupt)
    {
      if(!Interrupt_Add(pin))
        {
          gpio_set_intr_type((gpio_num_t)pin, GPIO_INTR_DISABLE);
          return false;
        }
    }

  entry->SetMode(mode);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32GPIO::GetValue(DIOGPIO_ENTRY* entry)
* @brief      Read the level of a GPIO pin
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  entry : entry value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32GPIO::GetValue(DIOGPIO_ENTRY* entry)
{
  int pin = GetPin(entry);
  if(pin < 0) return false;

  return gpio_get_level((gpio_num_t)pin) ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32GPIO::SetValue(DIOGPIO_ENTRY* entry, bool value)
* @brief      Write the level of a GPIO pin
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  entry : entry value.
* @param[in]  value : value value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32GPIO::SetValue(DIOGPIO_ENTRY* entry, bool value)
{
  int pin = GetPin(entry);
  if(pin < 0) return false;

  if(!GPIO_IS_VALID_OUTPUT_GPIO(pin)) return false;

  return (gpio_set_level((gpio_num_t)pin, value ? 1 : 0) == ESP_OK) ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32GPIO::End()
* @brief      Release the GPIO pins and entries
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32GPIO::End()
{
  if(threadinterrupt)
    {
      threadinterrupt->End();
      DELETEXTHREAD(XTHREADGROUPID_UNGROUP, threadinterrupt);
      threadinterrupt = NULL;
    }

  for(int c=0; c<XESP32_HAL_GPIOCOUNT; c++)
    {
      Interrupt_Remove(c);

      if(pinmask & (1ULL << c)) gpio_reset_pin((gpio_num_t)c);
    }

  if(isisrinstalled)
    {
      gpio_uninstall_isr_service();
      isisrinstalled = false;
    }

  pinmask       = 0;
  interruptmask = 0;

  return DIOGPIO::End();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOESP32GPIO::GetPin(DIOGPIO_ENTRY* entry)
* @brief      Get the ESP32 GPIO number of an entry
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  entry : entry value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOESP32GPIO::GetPin(DIOGPIO_ENTRY* entry)
{
  if(!entry) return -1;

  int pin = entry->GetPin();

  if(pin >= XESP32_HAL_GPIOCOUNT)   return -1;
  if(!GEN_ESP32_IsPinAvailable(pin)) return -1;

  return pin;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32GPIO::Interrupt_Add(int pin)
* @brief      Attach the ISR to a GPIO pin
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  pin : pin value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32GPIO::Interrupt_Add(int pin)
{
  if(!threadinterrupt) return false;

  if(!isisrinstalled)
    {
      if(gpio_install_isr_service(0) != ESP_OK) return false;

      isisrinstalled = true;
    }

  DIOESP32GPIO_interruptpending[pin] = false;

  if(gpio_isr_handler_add((gpio_num_t)pin, Interrupt_Handler, (void*)(intptr_t)pin) != ESP_OK) return false;

  interruptmask |= (1ULL << pin);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32GPIO::Interrupt_Remove(int pin)
* @brief      Detach the ISR from a GPIO pin
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  pin : pin value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32GPIO::Interrupt_Remove(int pin)
{
  if(!(interruptmask & (1ULL << pin))) return;

  gpio_isr_handler_remove((gpio_num_t)pin);

  interruptmask &= ~(1ULL << pin);

  DIOESP32GPIO_interruptpending[pin] = false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32GPIO::Interrupt_Handler(void* param)
* @brief      GPIO ISR that marks the pin as pending
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  param : param value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32GPIO::Interrupt_Handler(void* param)
{
  int pin = (int)(intptr_t)param;

  if((pin >= 0) && (pin < XESP32_HAL_GPIOCOUNT)) DIOESP32GPIO_interruptpending[pin] = true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32GPIO::ThreadInterrupt(void* param)
* @brief      Run the callbacks of the pending GPIO interrupts
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  param : param value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32GPIO::ThreadInterrupt(void* param)
{
  DIOESP32GPIO* gpio = (DIOESP32GPIO*)param;
  if(!gpio) return;

  if(!gpio->interruptmask) return;

  for(int c=0; c<XESP32_HAL_GPIOCOUNT; c++)
    {
      if(!DIOESP32GPIO_interruptpending[c]) continue;

      DIOESP32GPIO_interruptpending[c] = false;

      if(!(gpio->interruptmask & (1ULL << c))) continue;

      DIOGPIO_ENTRY* entry = gpio->GPIOEntry_GetInterruptByPin((XWORD)c);
      if(!entry) continue;

      DIOGPIO_INT_FUNCPTR function = entry->GetIntFunctionPointer();
      if(function) function(entry->GetIntParamPointer());
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32GPIO::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32GPIO::Clean()
{
  threadinterrupt = NULL;
  isisrinstalled  = false;
  pinmask         = 0;
  interruptmask   = 0;
}


#endif
