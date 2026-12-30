/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       esp32s3_devkitc.h
* 
* @class      esp32s3_devkitc
* @brief      ESP32-S3 DevKitC-1 board pin map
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


/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

// ESP32-S3-DevKitC-1 pin map.
// GEN_Main_ESP32_MCU.cmake validates every GEN_ESP32_BOARD_PIN_* define:
// GPIO26-37 (flash and PSRAM) and GPIO0, 3, 45, 46 (strapping) are rejected.
// GPIO43 and GPIO44 stay with UART0. GPIO19 and GPIO20 belong to USB.

#define GEN_ESP32_BOARD_NAME                  "ESP32-S3-DevKitC-1"

// Trace UART: UART2
#define GEN_ESP32_BOARD_TRACE_UART            2
#define GEN_ESP32_BOARD_TRACE_BAUDRATE        115200
#define GEN_ESP32_BOARD_PIN_TRACE_TX          17
#define GEN_ESP32_BOARD_PIN_TRACE_RX          18

// Application UART: UART1
#define GEN_ESP32_BOARD_UART                  1
#define GEN_ESP32_BOARD_PIN_UART_TX           15
#define GEN_ESP32_BOARD_PIN_UART_RX           16
#define GEN_ESP32_BOARD_PIN_UART_RTS          -1
#define GEN_ESP32_BOARD_PIN_UART_CTS          -1
#define GEN_ESP32_BOARD_UART_BAUDRATE         115200

// SPI bus: SPI2 (FSPI)
#define GEN_ESP32_BOARD_SPI                   1
#define GEN_ESP32_BOARD_PIN_SPI_SCK           12
#define GEN_ESP32_BOARD_PIN_SPI_MOSI          11
#define GEN_ESP32_BOARD_PIN_SPI_MISO          13
#define GEN_ESP32_BOARD_SPI_SPEED             1000000
#define GEN_ESP32_BOARD_SPI_MAXSPEED          20000000

// Chip select 0 is the display and chip select 1 is the microSD.
#define GEN_ESP32_BOARD_SPI_CSCOUNT           2
#define GEN_ESP32_BOARD_SPI_CSPINS            { GEN_ESP32_BOARD_PIN_DISPLAY_CS, GEN_ESP32_BOARD_PIN_SD_CS }

// I2C bus: I2C0
#define GEN_ESP32_BOARD_I2C                   0
#define GEN_ESP32_BOARD_PIN_I2C_SDA           8
#define GEN_ESP32_BOARD_PIN_I2C_SCL           9
#define GEN_ESP32_BOARD_I2C_SPEED             100000

// External LED
#define GEN_ESP32_BOARD_PIN_LED               21

// SPI display. The application binds these pins with DIODISPLAYDEVICE::SetGPIOEntryID().
#define GEN_ESP32_BOARD_PIN_DISPLAY_CS        10
#define GEN_ESP32_BOARD_PIN_DISPLAY_DC        14
#define GEN_ESP32_BOARD_PIN_DISPLAY_RST       4
#define GEN_ESP32_BOARD_PIN_DISPLAY_BL        -1
#define GEN_ESP32_BOARD_PIN_DISPLAY_BUSY      5

// SPI microSD. The card detect switch is active low when it is connected.
#define GEN_ESP32_BOARD_PIN_SD_CS             6
#define GEN_ESP32_BOARD_PIN_SD_DETECT         -1
#define GEN_ESP32_BOARD_SD_INITSPEED          400000
#define GEN_ESP32_BOARD_SD_SPEED              10000000


/*---- CLASS ---------------------------------------------------------------------------------------------------------*/


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/
