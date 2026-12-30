/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       esp32_devkitc.h
* 
* @class      esp32_devkitc
* @brief      ESP32 DevKitC board pin map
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

// ESP32-WROOM-32 DevKitC pin map.
// GEN_Main_ESP32_MCU.cmake validates every GEN_ESP32_BOARD_PIN_* define:
// GPIO6-11 (flash) and GPIO0, 2, 5, 12, 15 (strapping) are rejected.
// GPIO1 and GPIO3 stay with the CP2102 USB serial bridge on UART0.

#define GEN_ESP32_BOARD_NAME                  "ESP32-DevKitC"

// Trace UART: UART2
#define GEN_ESP32_BOARD_TRACE_UART            2
#define GEN_ESP32_BOARD_TRACE_BAUDRATE        115200
#define GEN_ESP32_BOARD_PIN_TRACE_TX          17
#define GEN_ESP32_BOARD_PIN_TRACE_RX          18

// Application UART: UART1
#define GEN_ESP32_BOARD_UART                  1
#define GEN_ESP32_BOARD_PIN_UART_TX           32
#define GEN_ESP32_BOARD_PIN_UART_RX           33
#define GEN_ESP32_BOARD_PIN_UART_RTS          -1
#define GEN_ESP32_BOARD_PIN_UART_CTS          -1
#define GEN_ESP32_BOARD_UART_BAUDRATE         115200

// SPI bus: SPI3 (VSPI). GPIO18 is the trace RX, so the clock is on GPIO14.
#define GEN_ESP32_BOARD_SPI                   2
#define GEN_ESP32_BOARD_PIN_SPI_SCK           14
#define GEN_ESP32_BOARD_PIN_SPI_MOSI          23
#define GEN_ESP32_BOARD_PIN_SPI_MISO          19
#define GEN_ESP32_BOARD_SPI_SPEED             1000000
#define GEN_ESP32_BOARD_SPI_MAXSPEED          20000000

// Chip select 0 is the display and chip select 1 is the microSD.
#define GEN_ESP32_BOARD_SPI_CSCOUNT           2
#define GEN_ESP32_BOARD_SPI_CSPINS            { GEN_ESP32_BOARD_PIN_DISPLAY_CS, GEN_ESP32_BOARD_PIN_SD_CS }

// I2C bus: I2C0
#define GEN_ESP32_BOARD_I2C                   0
#define GEN_ESP32_BOARD_PIN_I2C_SDA           21
#define GEN_ESP32_BOARD_PIN_I2C_SCL           22
#define GEN_ESP32_BOARD_I2C_SPEED             100000

// External LED. The usual GPIO2 LED pin is a strapping pin.
#define GEN_ESP32_BOARD_PIN_LED               13

// SPI display. The application binds these pins with DIODISPLAYDEVICE::SetGPIOEntryID().
// The backlight is wired to 3.3 V, so it has no GPIO. BUSY is the e-Paper status input.
#define GEN_ESP32_BOARD_PIN_DISPLAY_CS        25
#define GEN_ESP32_BOARD_PIN_DISPLAY_DC        26
#define GEN_ESP32_BOARD_PIN_DISPLAY_RST       27
#define GEN_ESP32_BOARD_PIN_DISPLAY_BL        -1
#define GEN_ESP32_BOARD_PIN_DISPLAY_BUSY      36

// SPI microSD. The card detect switch is active low when it is connected.
#define GEN_ESP32_BOARD_PIN_SD_CS             16
#define GEN_ESP32_BOARD_PIN_SD_DETECT         -1
#define GEN_ESP32_BOARD_SD_INITSPEED          400000
#define GEN_ESP32_BOARD_SD_SPEED              10000000


/*---- CLASS ---------------------------------------------------------------------------------------------------------*/


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/
