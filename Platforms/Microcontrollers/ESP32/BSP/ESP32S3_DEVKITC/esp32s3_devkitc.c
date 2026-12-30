/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       esp32s3_devkitc.c
* 
* @class      esp32s3_devkitc
* @brief      ESP32-S3 DevKitC-1 board support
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

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include <stdlib.h>
#include <string.h>

#include "GEN_ESP32_Board.h"

#if defined(THIRDPARTYLIBRARIES_FATFS_ACTIVE) || defined(DIO_STREAMSPI_ACTIVE)
#include "driver/spi_master.h"
#endif


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

#if defined(THIRDPARTYLIBRARIES_FATFS_ACTIVE) || defined(DIO_STREAMSPI_ACTIVE)
// The SPI streams and the microSD driver share the board SPI bus.
static unsigned int  GEN_ESP32_spibuscounter = 0;
static int           GEN_ESP32_spibusdma     = FALSE;
#endif


/*---- FUNCTIONS -----------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int GEN_ESP32_IsPinAvailable(int pin)
* @brief      Check whether a GPIO can be assigned by the board
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  pin : GPIO number.
* 
* @return     int : TRUE if the pin is available; otherwise FALSE.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int GEN_ESP32_IsPinAvailable(int pin)
{
  if(!GPIO_IS_VALID_GPIO(pin)) return FALSE;

  // SPI flash and PSRAM
  if((pin >= 26) && (pin <= 37)) return FALSE;

  // USB D- and D+
  if((pin == 19) || (pin == 20)) return FALSE;

  // Strapping pins
  switch(pin)
    {
      case 0  :
      case 3  :
      case 45 :
      case 46 : return FALSE;
      default : break;
    }

  return TRUE;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GEN_ESP32_BoardInit(void)
* @brief      Initialize the ESP32-S3 DevKitC-1 board
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GEN_ESP32_BoardInit(void)
{
  static const int pins[] =
    {
      GEN_ESP32_BOARD_PIN_TRACE_TX,
      GEN_ESP32_BOARD_PIN_TRACE_RX,
      GEN_ESP32_BOARD_PIN_UART_TX,
      GEN_ESP32_BOARD_PIN_UART_RX,
      GEN_ESP32_BOARD_PIN_UART_RTS,
      GEN_ESP32_BOARD_PIN_UART_CTS,
      GEN_ESP32_BOARD_PIN_SPI_SCK,
      GEN_ESP32_BOARD_PIN_SPI_MOSI,
      GEN_ESP32_BOARD_PIN_SPI_MISO,
      GEN_ESP32_BOARD_PIN_I2C_SDA,
      GEN_ESP32_BOARD_PIN_I2C_SCL,
      GEN_ESP32_BOARD_PIN_LED,
      GEN_ESP32_BOARD_PIN_DISPLAY_CS,
      GEN_ESP32_BOARD_PIN_DISPLAY_DC,
      GEN_ESP32_BOARD_PIN_DISPLAY_RST,
      GEN_ESP32_BOARD_PIN_DISPLAY_BL,
      GEN_ESP32_BOARD_PIN_DISPLAY_BUSY,
      GEN_ESP32_BOARD_PIN_SD_CS,
      GEN_ESP32_BOARD_PIN_SD_DETECT
    };

  esp_chip_info_t chipinfo;
  esp_chip_info(&chipinfo);

  if(chipinfo.model != CHIP_ESP32S3)
    {
      abort();
    }

  for(unsigned int c = 0; c < (sizeof(pins) / sizeof(pins[0])); c++)
    {
      if(pins[c] == GEN_ESP32_BOARD_PIN_NONE) continue;

      if(!GEN_ESP32_IsPinAvailable(pins[c]))
        {
          abort();
        }
    }

  // Keep the trace RX line idle while no converter is attached.
  gpio_set_pull_mode((gpio_num_t)GEN_ESP32_BOARD_PIN_TRACE_RX, GPIO_PULLUP_ONLY);
}


#if defined(THIRDPARTYLIBRARIES_FATFS_ACTIVE) || defined(DIO_STREAMSPI_ACTIVE)

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int GEN_ESP32_SPIBus_Acquire(int usedma)
* @brief      Take a reference to the shared board SPI bus
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  usedma : usedma value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int GEN_ESP32_SPIBus_Acquire(int usedma)
{
  int host = GEN_ESP32_BOARD_SPI;

  if((host < SPI2_HOST) || (host >= SOC_SPI_PERIPH_NUM)) return FALSE;

  if(!GEN_ESP32_spibuscounter)
    {
      spi_bus_config_t busconfig;

      if(!GEN_ESP32_IsPinAvailable(GEN_ESP32_BOARD_PIN_SPI_SCK))  return FALSE;
      if(!GEN_ESP32_IsPinAvailable(GEN_ESP32_BOARD_PIN_SPI_MOSI)) return FALSE;
      if(!GEN_ESP32_IsPinAvailable(GEN_ESP32_BOARD_PIN_SPI_MISO)) return FALSE;

      memset(&busconfig, 0, sizeof(busconfig));

      busconfig.sclk_io_num     = GEN_ESP32_BOARD_PIN_SPI_SCK;
      busconfig.mosi_io_num     = GEN_ESP32_BOARD_PIN_SPI_MOSI;
      busconfig.miso_io_num     = GEN_ESP32_BOARD_PIN_SPI_MISO;
      busconfig.quadwp_io_num   = -1;
      busconfig.quadhd_io_num   = -1;
      busconfig.max_transfer_sz = GEN_ESP32_BOARD_SPI_MAXTRANSFER;

      if(spi_bus_initialize((spi_host_device_t)host, &busconfig, usedma ? SPI_DMA_CH_AUTO : SPI_DMA_DISABLED) != ESP_OK) return FALSE;

      GEN_ESP32_spibusdma = usedma ? TRUE : FALSE;
    }
   else if(GEN_ESP32_spibusdma && !usedma) return FALSE;

  GEN_ESP32_spibuscounter++;

  return TRUE;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GEN_ESP32_SPIBus_Release(void)
* @brief      Release a reference to the shared board SPI bus
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GEN_ESP32_SPIBus_Release(void)
{
  if(!GEN_ESP32_spibuscounter) return;

  GEN_ESP32_spibuscounter--;

  if(!GEN_ESP32_spibuscounter) spi_bus_free((spi_host_device_t)GEN_ESP32_BOARD_SPI);
}


#endif
