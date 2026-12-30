/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       XESP32_HAL.h
* 
* @class      XESP32_HAL
* @brief      ESP32 HAL includes and chip capabilities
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

#pragma once

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "sdkconfig.h"
#include "soc/soc_caps.h"

#include "esp_err.h"
#include "esp_system.h"
#include "esp_chip_info.h"
#include "esp_timer.h"
#include "esp_random.h"
#include "esp_rom_sys.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "driver/gpio.h"
#include "driver/uart.h"


/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#ifndef TRUE
#define TRUE                  1
#endif

#ifndef FALSE
#define FALSE                 0
#endif

#if defined(HW_ESP32_MCU_ESP32)
  #if !defined(CONFIG_IDF_TARGET_ESP32)
  #error "HW_ESP32_MCU_ESP32 does not match the ESP-IDF target"
  #endif
  #define XESP32_HAL_CHIPNAME                 "ESP32"
#elif defined(HW_ESP32_MCU_ESP32S3)
  #if !defined(CONFIG_IDF_TARGET_ESP32S3)
  #error "HW_ESP32_MCU_ESP32S3 does not match the ESP-IDF target"
  #endif
  #define XESP32_HAL_CHIPNAME                 "ESP32-S3"
#elif defined(HW_ESP32_MCU_ESP32C3)
  #if !defined(CONFIG_IDF_TARGET_ESP32C3)
  #error "HW_ESP32_MCU_ESP32C3 does not match the ESP-IDF target"
  #endif
  #define XESP32_HAL_CHIPNAME                 "ESP32-C3"
#elif defined(HW_ESP32_MCU_ESP32S2)
  #if !defined(CONFIG_IDF_TARGET_ESP32S2)
  #error "HW_ESP32_MCU_ESP32S2 does not match the ESP-IDF target"
  #endif
  #define XESP32_HAL_CHIPNAME                 "ESP32-S2"
#elif defined(HW_ESP32_MCU_ESP32S31)
  #if !defined(CONFIG_IDF_TARGET_ESP32S31)
  #error "HW_ESP32_MCU_ESP32S31 does not match the ESP-IDF target"
  #endif
  #define XESP32_HAL_CHIPNAME                 "ESP32-S31"
#elif defined(HW_ESP32_MCU_ESP32C2)
  #if !defined(CONFIG_IDF_TARGET_ESP32C2)
  #error "HW_ESP32_MCU_ESP32C2 does not match the ESP-IDF target"
  #endif
  #define XESP32_HAL_CHIPNAME                 "ESP32-C2"
#elif defined(HW_ESP32_MCU_ESP32C5)
  #if !defined(CONFIG_IDF_TARGET_ESP32C5)
  #error "HW_ESP32_MCU_ESP32C5 does not match the ESP-IDF target"
  #endif
  #define XESP32_HAL_CHIPNAME                 "ESP32-C5"
#elif defined(HW_ESP32_MCU_ESP32C6)
  #if !defined(CONFIG_IDF_TARGET_ESP32C6)
  #error "HW_ESP32_MCU_ESP32C6 does not match the ESP-IDF target"
  #endif
  #define XESP32_HAL_CHIPNAME                 "ESP32-C6"
#elif defined(HW_ESP32_MCU_ESP32C61)
  #if !defined(CONFIG_IDF_TARGET_ESP32C61)
  #error "HW_ESP32_MCU_ESP32C61 does not match the ESP-IDF target"
  #endif
  #define XESP32_HAL_CHIPNAME                 "ESP32-C61"
#elif defined(HW_ESP32_MCU_ESP32H2)
  #if !defined(CONFIG_IDF_TARGET_ESP32H2)
  #error "HW_ESP32_MCU_ESP32H2 does not match the ESP-IDF target"
  #endif
  #define XESP32_HAL_CHIPNAME                 "ESP32-H2"
#elif defined(HW_ESP32_MCU_ESP32H4)
  #if !defined(CONFIG_IDF_TARGET_ESP32H4)
  #error "HW_ESP32_MCU_ESP32H4 does not match the ESP-IDF target"
  #endif
  #define XESP32_HAL_CHIPNAME                 "ESP32-H4"
#elif defined(HW_ESP32_MCU_ESP32H21)
  #if !defined(CONFIG_IDF_TARGET_ESP32H21)
  #error "HW_ESP32_MCU_ESP32H21 does not match the ESP-IDF target"
  #endif
  #define XESP32_HAL_CHIPNAME                 "ESP32-H21"
#elif defined(HW_ESP32_MCU_ESP32P4)
  #if !defined(CONFIG_IDF_TARGET_ESP32P4)
  #error "HW_ESP32_MCU_ESP32P4 does not match the ESP-IDF target"
  #endif
  #define XESP32_HAL_CHIPNAME                 "ESP32-P4"
#else
  #error "No ESP32 MCU selected"
#endif

// Capabilities of the selected chip

#define XESP32_HAL_CPUCORES                   SOC_CPU_CORES_NUM
#define XESP32_HAL_GPIOCOUNT                  SOC_GPIO_PIN_COUNT
#define XESP32_HAL_UARTCOUNT                  SOC_UART_HP_NUM
#define XESP32_HAL_I2CCOUNT                   SOC_I2C_NUM
#define XESP32_HAL_SPICOUNT                   (SOC_SPI_PERIPH_NUM - 1)

#if defined(SOC_WIFI_SUPPORTED)
#define XESP32_HAL_HAS_WIFI
#endif

#if defined(SOC_BT_SUPPORTED)
#define XESP32_HAL_HAS_BT
#endif

#if defined(SOC_BLE_SUPPORTED)
#define XESP32_HAL_HAS_BLE
#endif

#if defined(SOC_USB_OTG_SUPPORTED)
#define XESP32_HAL_HAS_USBOTG
#endif

#if defined(SOC_USB_SERIAL_JTAG_SUPPORTED)
#define XESP32_HAL_HAS_USBSERIALJTAG
#endif

#if defined(SOC_RMT_SUPPORTED)
#define XESP32_HAL_HAS_RMT
#endif

#if defined(SOC_TWAI_SUPPORTED)
#define XESP32_HAL_HAS_TWAI
#endif

#if defined(SOC_ADC_SUPPORTED)
#define XESP32_HAL_HAS_ADC
#endif

#if defined(SOC_DAC_SUPPORTED)
#define XESP32_HAL_HAS_DAC
#endif

#if defined(SOC_TOUCH_SENSOR_SUPPORTED)
#define XESP32_HAL_HAS_TOUCH
#endif


/*---- CLASS ---------------------------------------------------------------------------------------------------------*/


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/
