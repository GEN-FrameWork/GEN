/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       GEN_ESP32_Board.h
* 
* @class      GEN_ESP32_Board
* @brief      Common ESP32 board API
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

#include "XESP32_HAL.h"

// Board pin map provided by the selected BSP.
#if defined(HW_ESP32_BOARD_DEVKITC)
#include "esp32_devkitc.h"
#elif defined(HW_ESP32_BOARD_S3_DEVKITC)
#include "esp32s3_devkitc.h"
#else
#error "No ESP32 board selected"
#endif


/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define GEN_ESP32_BOARD_PIN_NONE              -1

// Pins and buses every BSP defines:
//
//   GEN_ESP32_BOARD_NAME
//   GEN_ESP32_BOARD_TRACE_UART, GEN_ESP32_BOARD_TRACE_BAUDRATE
//   GEN_ESP32_BOARD_PIN_TRACE_TX, GEN_ESP32_BOARD_PIN_TRACE_RX
//   GEN_ESP32_BOARD_UART, GEN_ESP32_BOARD_UART_BAUDRATE
//   GEN_ESP32_BOARD_PIN_UART_TX, GEN_ESP32_BOARD_PIN_UART_RX
//   GEN_ESP32_BOARD_PIN_UART_RTS, GEN_ESP32_BOARD_PIN_UART_CTS
//   GEN_ESP32_BOARD_SPI, GEN_ESP32_BOARD_PIN_SPI_SCK, GEN_ESP32_BOARD_PIN_SPI_MOSI, GEN_ESP32_BOARD_PIN_SPI_MISO
//   GEN_ESP32_BOARD_SPI_SPEED, GEN_ESP32_BOARD_SPI_MAXSPEED
//   GEN_ESP32_BOARD_SPI_CSCOUNT, GEN_ESP32_BOARD_SPI_CSPINS
//   GEN_ESP32_BOARD_I2C, GEN_ESP32_BOARD_I2C_SPEED, GEN_ESP32_BOARD_PIN_I2C_SDA, GEN_ESP32_BOARD_PIN_I2C_SCL
//   GEN_ESP32_BOARD_PIN_LED
//   GEN_ESP32_BOARD_PIN_DISPLAY_CS, GEN_ESP32_BOARD_PIN_DISPLAY_DC, GEN_ESP32_BOARD_PIN_DISPLAY_RST
//   GEN_ESP32_BOARD_PIN_DISPLAY_BL, GEN_ESP32_BOARD_PIN_DISPLAY_BUSY
//   GEN_ESP32_BOARD_PIN_SD_CS, GEN_ESP32_BOARD_PIN_SD_DETECT
//   GEN_ESP32_BOARD_SD_INITSPEED, GEN_ESP32_BOARD_SD_SPEED

// Largest SPI transfer of the shared board bus
#define GEN_ESP32_BOARD_SPI_MAXTRANSFER       4096


/*---- CLASS ---------------------------------------------------------------------------------------------------------*/


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/

#ifdef __cplusplus
extern "C"
{
#endif

void  GEN_ESP32_BoardInit       (void);
int   GEN_ESP32_IsPinAvailable  (int pin);

#if defined(THIRDPARTYLIBRARIES_FATFS_ACTIVE) || defined(DIO_STREAMSPI_ACTIVE)
int   GEN_ESP32_SPIBus_Acquire  (int usedma);
void  GEN_ESP32_SPIBus_Release  (void);
#endif

#ifdef __cplusplus
}
#endif
