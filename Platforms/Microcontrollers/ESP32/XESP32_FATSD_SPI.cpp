/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       XESP32_FATSD_SPI.cpp
* 
* @class      XESP32_FATSD_SPI
* @brief      eXtended ESP32 FatFs SD SPI class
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

#ifdef THIRDPARTYLIBRARIES_FATFS_ACTIVE

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XESP32_FATSD_SPI.h"

#include <string.h>

#include "GEN_ESP32_Board.h"

#include "XFactory.h"
#include "XTimer.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

static XESP32_FATSD_SPI*  GEN_ESP32_FATSD_ACTIVE    = NULL;
static XESP32_FATSD_SPI*  GEN_ESP32_FATSD_DEFAULT   = NULL;

// One FATFS shared by every XESP32FILE and XESP32DIR.
static FATFS              GEN_ESP32_FATFS;
static bool               GEN_ESP32_FATFS_ISMOUNTED = false;


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XESP32_FATSD_SPI::XESP32_FATSD_SPI()
* @brief      Constructor of class
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
XESP32_FATSD_SPI::XESP32_FATSD_SPI()
{
  Clean();

  memset(dummy, 0xFF, sizeof(dummy));
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XESP32_FATSD_SPI::~XESP32_FATSD_SPI()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
XESP32_FATSD_SPI::~XESP32_FATSD_SPI()
{
  End();

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32_FATSD_SPI::Ini(int pinCS, int pindetect, XDWORD timeout)
* @brief      Initialize the SD SPI driver
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  pinCS : pinCS value.
* @param[in]  pindetect : pindetect value.
* @param[in]  timeout : timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32_FATSD_SPI::Ini(int pinCS, int pindetect, XDWORD timeout)
{
  if(isbus) return false;

  if(!GEN_ESP32_IsPinAvailable(pinCS) || !GPIO_IS_VALID_OUTPUT_GPIO(pinCS)) return false;

  xtimer = GEN_XFACTORY.CreateTimer();
  if(!xtimer) return false;

  if(!GEN_ESP32_SPIBus_Acquire(TRUE))
    {
      End();
      return false;
    }

  isbus = true;

  this->pinCS     = pinCS;
  this->pindetect = pindetect;
  this->timeout   = timeout;

  gpio_config_t config;

  memset(&config, 0, sizeof(config));

  config.pin_bit_mask = 1ULL << pinCS;
  config.mode         = GPIO_MODE_OUTPUT;

  gpio_set_level((gpio_num_t)pinCS, 1);

  if(gpio_config(&config) != ESP_OK)
    {
      End();
      return false;
    }

  if(GEN_ESP32_IsPinAvailable(pindetect))
    {
      memset(&config, 0, sizeof(config));

      config.pin_bit_mask = 1ULL << pindetect;
      config.mode         = GPIO_MODE_INPUT;
      config.pull_up_en   = GPIO_IS_VALID_OUTPUT_GPIO(pindetect) ? GPIO_PULLUP_ENABLE : GPIO_PULLUP_DISABLE;

      if(gpio_config(&config) != ESP_OK)
        {
          End();
          return false;
        }
    }
   else this->pindetect = GEN_ESP32_BOARD_PIN_NONE;

  // The card releases MISO while it is not selected.
  gpio_set_pull_mode((gpio_num_t)GEN_ESP32_BOARD_PIN_SPI_MISO, GPIO_PULLUP_ONLY);

  XDWORD speed = GEN_ESP32_BOARD_SD_SPEED;
  if(speed > GEN_ESP32_BOARD_SPI_MAXSPEED) speed = GEN_ESP32_BOARD_SPI_MAXSPEED;

  spi_device_interface_config_t deviceconfig;

  memset(&deviceconfig, 0, sizeof(deviceconfig));

  deviceconfig.mode           = 0;
  deviceconfig.clock_source   = SPI_CLK_SRC_DEFAULT;
  deviceconfig.clock_speed_hz = GEN_ESP32_BOARD_SD_INITSPEED;
  deviceconfig.spics_io_num   = -1;
  deviceconfig.queue_size     = 1;

  if(spi_bus_add_device((spi_host_device_t)GEN_ESP32_BOARD_SPI, &deviceconfig, &deviceinit) != ESP_OK)
    {
      deviceinit = NULL;
      End();
      return false;
    }

  deviceconfig.clock_speed_hz = (int)speed;

  if(spi_bus_add_device((spi_host_device_t)GEN_ESP32_BOARD_SPI, &deviceconfig, &devicedata) != ESP_OK)
    {
      devicedata = NULL;
      End();
      return false;
    }

  device = devicedata;
  status = STA_NOINIT;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32_FATSD_SPI::End()
* @brief      Release the SD SPI driver
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32_FATSD_SPI::End()
{
  if(deviceinit)
    {
      spi_bus_remove_device(deviceinit);
      deviceinit = NULL;
    }

  if(devicedata)
    {
      spi_bus_remove_device(devicedata);
      devicedata = NULL;
    }

  device = NULL;

  if(pinCS != GEN_ESP32_BOARD_PIN_NONE)
    {
      gpio_reset_pin((gpio_num_t)pinCS);
      pinCS = GEN_ESP32_BOARD_PIN_NONE;
    }

  if(pindetect != GEN_ESP32_BOARD_PIN_NONE)
    {
      gpio_reset_pin((gpio_num_t)pindetect);
      pindetect = GEN_ESP32_BOARD_PIN_NONE;
    }

  if(isbus)
    {
      GEN_ESP32_SPIBus_Release();
      isbus = false;
    }

  if(xtimer)
    {
      GEN_XFACTORY.DeleteTimer(xtimer);
      xtimer = NULL;
    }

  status   = STA_NOINIT;
  cardtype = 0;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32_FATSD_SPI::Disk_IsInserted()
* @brief      Check the card detect switch
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32_FATSD_SPI::Disk_IsInserted()
{
  if(pindetect == GEN_ESP32_BOARD_PIN_NONE) return true;

  return gpio_get_level((gpio_num_t)pindetect) ? false : true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DSTATUS XESP32_FATSD_SPI::Disk_Initialize(XBYTE drive)
* @brief      Initialize the card
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  drive : drive value.
* 
* @return     DSTATUS : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DSTATUS XESP32_FATSD_SPI::Disk_Initialize(XBYTE drive)
{
  XBYTE type = 0;
  XBYTE ocr[4];

  if(drive || !isbus) return STA_NOINIT;

  status   = STA_NOINIT;
  cardtype = 0;

  if(!Disk_IsInserted())
    {
      status |= STA_NODISK;
      return status;
    }

  device = deviceinit;

  if(!Bus_Begin())
    {
      device = devicedata;
      return status;
    }

  // At least 74 clocks with the card deselected.
  CS_Deselect();

  for(int c=0; c<10; c++)
    {
      SPI_TransferByte(0xFF);
    }

  if(SD_SendCmd(XESP32_FATSD_SPI_CMD0, 0) == 1)
    {
      xtimer->Reset();

      if(SD_SendCmd(XESP32_FATSD_SPI_CMD8, 0x1AA) == 1)
        {
          // SDC Ver2+
          for(int n=0; n<4; n++)
            {
              ocr[n] = SPI_TransferByte(0xFF);
            }

          if((ocr[2] == 0x01) && (ocr[3] == 0xAA))
            {
              while(xtimer->GetMeasureMilliSeconds() < timeout)
                {
                  if(!SD_SendAppCmd(XESP32_FATSD_SPI_CMD41, 1UL << 30))
                    {
                      if(!SD_SendCmd(XESP32_FATSD_SPI_CMD58, 0))
                        {
                          for(int n=0; n<4; n++)
                            {
                              ocr[n] = SPI_TransferByte(0xFF);
                            }

                          type = (ocr[0] & 0x40) ? (XESP32_FATSD_SPI_TYPE_SD2 | XESP32_FATSD_SPI_TYPE_BLOCK) : XESP32_FATSD_SPI_TYPE_SD2;
                        }

                      break;
                    }
                }
            }
        }
       else
        {
          // SDC Ver1 or MMC
          if(SD_SendAppCmd(XESP32_FATSD_SPI_CMD41, 0) <= 1) type = XESP32_FATSD_SPI_TYPE_SD1;
           else                                             type = XESP32_FATSD_SPI_TYPE_MMC;

          while(xtimer->GetMeasureMilliSeconds() < timeout)
            {
              XBYTE response = (type == XESP32_FATSD_SPI_TYPE_SD1) ? SD_SendAppCmd(XESP32_FATSD_SPI_CMD41, 0) : SD_SendCmd(XESP32_FATSD_SPI_CMD1, 0);
              if(!response) break;
            }

          if((xtimer->GetMeasureMilliSeconds() >= timeout) || SD_SendCmd(XESP32_FATSD_SPI_CMD16, XESP32_FATSD_SPI_SECTORSIZE)) type = 0;
        }
    }

  cardtype = type;

  Bus_End();

  device = devicedata;

  if(type) status &= ~STA_NOINIT;

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DSTATUS XESP32_FATSD_SPI::Disk_Status(XBYTE drive)
* @brief      Get the card status
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  drive : drive value.
* 
* @return     DSTATUS : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DSTATUS XESP32_FATSD_SPI::Disk_Status(XBYTE drive)
{
  if(drive) return STA_NOINIT;

  if(isbus && !Disk_IsInserted()) status = STA_NOINIT | STA_NODISK;

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DRESULT XESP32_FATSD_SPI::Disk_Read(XBYTE drive, XBYTE* buffer, XDWORD sector, XDWORD count)
* @brief      Read sectors
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  drive : drive value.
* @param[in]  buffer : buffer value.
* @param[in]  sector : sector value.
* @param[in]  count : count value.
* 
* @return     DRESULT : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DRESULT XESP32_FATSD_SPI::Disk_Read(XBYTE drive, XBYTE* buffer, XDWORD sector, XDWORD count)
{
  if(drive || !buffer || !count)  return RES_PARERR;
  if(Disk_Status(drive) & STA_NOINIT) return RES_NOTRDY;

  if(!(cardtype & XESP32_FATSD_SPI_TYPE_BLOCK)) sector *= XESP32_FATSD_SPI_SECTORSIZE;

  if(!Bus_Begin()) return RES_ERROR;

  if(count == 1)
    {
      if(!SD_SendCmd(XESP32_FATSD_SPI_CMD17, sector) && SD_ReadDataBlock(buffer, XESP32_FATSD_SPI_SECTORSIZE)) count = 0;
    }
   else if(!SD_SendCmd(XESP32_FATSD_SPI_CMD18, sector))
    {
      do{ if(!SD_ReadDataBlock(buffer, XESP32_FATSD_SPI_SECTORSIZE)) break;
          buffer += XESP32_FATSD_SPI_SECTORSIZE;

        } while(--count);

      SD_SendCmd(XESP32_FATSD_SPI_CMD12, 0);
    }

  Bus_End();

  return count ? RES_ERROR : RES_OK;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DRESULT XESP32_FATSD_SPI::Disk_Write(XBYTE drive, const XBYTE* buffer, XDWORD sector, XDWORD count)
* @brief      Write sectors
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  drive : drive value.
* @param[in]  buffer : buffer value.
* @param[in]  sector : sector value.
* @param[in]  count : count value.
* 
* @return     DRESULT : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DRESULT XESP32_FATSD_SPI::Disk_Write(XBYTE drive, const XBYTE* buffer, XDWORD sector, XDWORD count)
{
  if(drive || !buffer || !count)  return RES_PARERR;
  if(Disk_Status(drive) & STA_NOINIT) return RES_NOTRDY;
  if(status & STA_PROTECT)        return RES_WRPRT;

  if(!(cardtype & XESP32_FATSD_SPI_TYPE_BLOCK)) sector *= XESP32_FATSD_SPI_SECTORSIZE;

  if(!Bus_Begin()) return RES_ERROR;

  if(count == 1)
    {
      if(!SD_SendCmd(XESP32_FATSD_SPI_CMD24, sector) && SD_WriteDataBlock(buffer, 0xFE)) count = 0;
    }
   else
    {
      if(cardtype & XESP32_FATSD_SPI_TYPE_SDC) SD_SendAppCmd(XESP32_FATSD_SPI_CMD23, count);

      if(!SD_SendCmd(XESP32_FATSD_SPI_CMD25, sector))
        {
          do{ if(!SD_WriteDataBlock(buffer, 0xFC)) break;
              buffer += XESP32_FATSD_SPI_SECTORSIZE;

            } while(--count);

          if(!SD_WriteDataBlock(NULL, 0xFD)) count = 1;
        }
    }

  Bus_End();

  return count ? RES_ERROR : RES_OK;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DRESULT XESP32_FATSD_SPI::Disk_Ioctl(XBYTE drive, XBYTE ctrl, void* buffer)
* @brief      Card control
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  drive : drive value.
* @param[in]  ctrl : ctrl value.
* @param[in]  buffer : buffer value.
* 
* @return     DRESULT : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DRESULT XESP32_FATSD_SPI::Disk_Ioctl(XBYTE drive, XBYTE ctrl, void* buffer)
{
  DRESULT result = RES_ERROR;
  XBYTE   csd[16];
  XDWORD  csize;

  if(drive) return RES_PARERR;
  if(Disk_Status(drive) & STA_NOINIT) return RES_NOTRDY;
  if((ctrl != CTRL_SYNC) && !buffer)  return RES_PARERR;

  if(!Bus_Begin()) return RES_ERROR;

  switch(ctrl)
    {
      case CTRL_SYNC        : if(CS_Select()) result = RES_OK;
                              break;

      case GET_SECTOR_COUNT : if(!SD_SendCmd(XESP32_FATSD_SPI_CMD9, 0) && SD_ReadDataBlock(csd, 16))
                                {
                                  if((csd[0] >> 6) == 1)
                                    {
                                      // SDC ver 2.00
                                      csize = csd[9] + ((XDWORD)csd[8] << 8) + ((XDWORD)(csd[7] & 63) << 16) + 1;
                                      *(LBA_t*)buffer = (LBA_t)(csize << 10);
                                    }
                                   else
                                    {
                                      // MMC or SDC ver 1.XX
                                      XBYTE n = (csd[5] & 15) + ((csd[10] & 128) >> 7) + ((csd[9] & 3) << 1) + 2;
                                      csize = (csd[8] >> 6) + ((XDWORD)csd[7] << 2) + ((XDWORD)(csd[6] & 3) << 10) + 1;
                                      *(LBA_t*)buffer = (LBA_t)(csize << (n - 9));
                                    }

                                  result = RES_OK;
                                }
                              break;

      case GET_SECTOR_SIZE  : *(WORD*)buffer = XESP32_FATSD_SPI_SECTORSIZE;
                              result = RES_OK;
                              break;

      case GET_BLOCK_SIZE   : *(DWORD*)buffer = 1;
                              result = RES_OK;
                              break;

      case MMC_GET_TYPE     : *(XBYTE*)buffer = cardtype;
                              result = RES_OK;
                              break;

      case MMC_GET_CSD      : if(!SD_SendCmd(XESP32_FATSD_SPI_CMD9, 0) && SD_ReadDataBlock((XBYTE*)buffer, 16)) result = RES_OK;
                              break;

      case MMC_GET_CID      : if(!SD_SendCmd(XESP32_FATSD_SPI_CMD10, 0) && SD_ReadDataBlock((XBYTE*)buffer, 16)) result = RES_OK;
                              break;

      case MMC_GET_OCR      : if(!SD_SendCmd(XESP32_FATSD_SPI_CMD58, 0))
                                {
                                  for(int n=0; n<4; n++)
                                    {
                                      ((XBYTE*)buffer)[n] = SPI_TransferByte(0xFF);
                                    }

                                  result = RES_OK;
                                }
                              break;

      default               : result = RES_PARERR;
                              break;
    }

  Bus_End();

  return result;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XESP32_FATSD_SPI::Attach(XESP32_FATSD_SPI* fatsd)
* @brief      Set the active SD driver
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  fatsd : fatsd value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XESP32_FATSD_SPI::Attach(XESP32_FATSD_SPI* fatsd)
{
  GEN_ESP32_FATSD_ACTIVE = fatsd;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XESP32_FATSD_SPI* XESP32_FATSD_SPI::GetActive()
* @brief      Get the active SD driver, creating the board one when needed
* @ingroup    PLATFORM_ESP32
* 
* @return     XESP32_FATSD_SPI* : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XESP32_FATSD_SPI* XESP32_FATSD_SPI::GetActive()
{
  if(GEN_ESP32_FATSD_ACTIVE) return GEN_ESP32_FATSD_ACTIVE;

  if(!XFACTORY::GetIsInstanced()) return NULL;

  GEN_ESP32_FATSD_DEFAULT = GEN_NEW XESP32_FATSD_SPI();
  if(!GEN_ESP32_FATSD_DEFAULT) return NULL;

  if(!GEN_ESP32_FATSD_DEFAULT->Ini(GEN_ESP32_BOARD_PIN_SD_CS, GEN_ESP32_BOARD_PIN_SD_DETECT))
    {
      GEN_DELETE GEN_ESP32_FATSD_DEFAULT;
      GEN_ESP32_FATSD_DEFAULT = NULL;
      return NULL;
    }

  GEN_ESP32_FATSD_ACTIVE = GEN_ESP32_FATSD_DEFAULT;

  return GEN_ESP32_FATSD_ACTIVE;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32_FATSD_SPI::Mount()
* @brief      Mount the FATFS shared by XESP32FILE and XESP32DIR
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32_FATSD_SPI::Mount()
{
  if(GEN_ESP32_FATFS_ISMOUNTED)
    {
      if(!(disk_status(0) & STA_NOINIT)) return true;

      f_unmount("");
      GEN_ESP32_FATFS_ISMOUNTED = false;
    }

  if(f_mount(&GEN_ESP32_FATFS, "", 1) != FR_OK)
    {
      f_unmount("");
      return false;
    }

  GEN_ESP32_FATFS_ISMOUNTED = true;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32_FATSD_SPI::Unmount()
* @brief      Unmount the shared FATFS and release the board SD driver
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32_FATSD_SPI::Unmount()
{
  if(GEN_ESP32_FATFS_ISMOUNTED)
    {
      f_unmount("");
      GEN_ESP32_FATFS_ISMOUNTED = false;
    }

  if(GEN_ESP32_FATSD_DEFAULT)
    {
      if(GEN_ESP32_FATSD_ACTIVE == GEN_ESP32_FATSD_DEFAULT) GEN_ESP32_FATSD_ACTIVE = NULL;

      GEN_DELETE GEN_ESP32_FATSD_DEFAULT;
      GEN_ESP32_FATSD_DEFAULT = NULL;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32_FATSD_SPI::Bus_Begin()
* @brief      Take the SPI bus for one disk operation
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32_FATSD_SPI::Bus_Begin()
{
  if(!device) return false;

  return (spi_device_acquire_bus(device, portMAX_DELAY) == ESP_OK) ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XESP32_FATSD_SPI::Bus_End()
* @brief      Release the card and the SPI bus
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XESP32_FATSD_SPI::Bus_End()
{
  CS_Deselect();

  spi_device_release_bus(device);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32_FATSD_SPI::CS_Select()
* @brief      Select the card and wait until it is ready
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32_FATSD_SPI::CS_Select()
{
  gpio_set_level((gpio_num_t)pinCS, 0);
  SPI_TransferByte(0xFF);

  if(SD_ReadyWait(XESP32_FATSD_SPI_READY_TIMEOUT)) return true;

  CS_Deselect();

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XESP32_FATSD_SPI::CS_Deselect()
* @brief      Deselect the card
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XESP32_FATSD_SPI::CS_Deselect()
{
  gpio_set_level((gpio_num_t)pinCS, 1);
  SPI_TransferByte(0xFF);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XBYTE XESP32_FATSD_SPI::SPI_TransferByte(XBYTE data)
* @brief      Transfer one byte
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  data : data value.
* 
* @return     XBYTE : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XBYTE XESP32_FATSD_SPI::SPI_TransferByte(XBYTE data)
{
  spi_transaction_t transaction;

  memset(&transaction, 0, sizeof(transaction));

  transaction.flags      = SPI_TRANS_USE_TXDATA | SPI_TRANS_USE_RXDATA;
  transaction.length     = 8;
  transaction.tx_data[0] = data;

  if(spi_device_polling_transmit(device, &transaction) != ESP_OK) return 0xFF;

  return transaction.rx_data[0];
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32_FATSD_SPI::SPI_ReadBuffer(XBYTE* buffer, XDWORD size)
* @brief      Read a buffer
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  buffer : buffer value.
* @param[in]  size : size value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32_FATSD_SPI::SPI_ReadBuffer(XBYTE* buffer, XDWORD size)
{
  spi_transaction_t transaction;
  size_t            maxbytes = 0;

  if(spi_bus_get_max_transaction_len((spi_host_device_t)GEN_ESP32_BOARD_SPI, &maxbytes) != ESP_OK) return false;
  if(maxbytes > sizeof(dummy)) maxbytes = sizeof(dummy);
  if(!maxbytes) return false;

  while(size)
    {
      XDWORD chunk = (size > maxbytes) ? (XDWORD)maxbytes : size;

      memset(&transaction, 0, sizeof(transaction));

      transaction.length    = chunk * 8;
      transaction.tx_buffer = dummy;
      transaction.rx_buffer = buffer;

      if(spi_device_polling_transmit(device, &transaction) != ESP_OK) return false;

      buffer += chunk;
      size   -= chunk;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32_FATSD_SPI::SPI_WriteBuffer(const XBYTE* buffer, XDWORD size)
* @brief      Write a buffer
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  buffer : buffer value.
* @param[in]  size : size value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32_FATSD_SPI::SPI_WriteBuffer(const XBYTE* buffer, XDWORD size)
{
  spi_transaction_t transaction;
  size_t            maxbytes = 0;

  if(spi_bus_get_max_transaction_len((spi_host_device_t)GEN_ESP32_BOARD_SPI, &maxbytes) != ESP_OK) return false;
  if(!maxbytes) return false;

  while(size)
    {
      XDWORD chunk = (size > maxbytes) ? (XDWORD)maxbytes : size;

      memset(&transaction, 0, sizeof(transaction));

      transaction.length    = chunk * 8;
      transaction.tx_buffer = buffer;

      if(spi_device_polling_transmit(device, &transaction) != ESP_OK) return false;

      buffer += chunk;
      size   -= chunk;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32_FATSD_SPI::SD_ReadyWait(XDWORD milliseconds)
* @brief      Wait until the card is ready
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  milliseconds : milliseconds value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32_FATSD_SPI::SD_ReadyWait(XDWORD milliseconds)
{
  XQWORD start = xtimer->GetMeasureMilliSeconds();

  do{ if(SPI_TransferByte(0xFF) == 0xFF) return true;

    } while((xtimer->GetMeasureMilliSeconds() - start) < milliseconds);

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32_FATSD_SPI::SD_ReadDataBlock(XBYTE* buffer, XDWORD size)
* @brief      Read a data block
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  buffer : buffer value.
* @param[in]  size : size value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32_FATSD_SPI::SD_ReadDataBlock(XBYTE* buffer, XDWORD size)
{
  XBYTE token;

  xtimer->Reset();

  do{ token = SPI_TransferByte(0xFF);

    } while((token == 0xFF) && (xtimer->GetMeasureMilliSeconds() < XESP32_FATSD_SPI_TOKEN_TIMEOUT));

  if(token != 0xFE) return false;

  if(!SPI_ReadBuffer(buffer, size)) return false;

  // CRC
  SPI_TransferByte(0xFF);
  SPI_TransferByte(0xFF);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32_FATSD_SPI::SD_WriteDataBlock(const XBYTE* buffer, XBYTE token)
* @brief      Write a data block
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  buffer : buffer value.
* @param[in]  token : token value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32_FATSD_SPI::SD_WriteDataBlock(const XBYTE* buffer, XBYTE token)
{
  if(!SD_ReadyWait(XESP32_FATSD_SPI_READY_TIMEOUT)) return false;

  SPI_TransferByte(token);

  if(token == 0xFD) return true;

  if(!SPI_WriteBuffer(buffer, XESP32_FATSD_SPI_SECTORSIZE)) return false;

  // CRC
  SPI_TransferByte(0xFF);
  SPI_TransferByte(0xFF);

  XBYTE response = SPI_TransferByte(0xFF);

  return ((response & 0x1F) == 0x05) ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XBYTE XESP32_FATSD_SPI::SD_SendCmd(XBYTE cmd, XDWORD arg)
* @brief      Send a command and read its response
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  cmd : cmd value.
* @param[in]  arg : arg value.
* 
* @return     XBYTE : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XBYTE XESP32_FATSD_SPI::SD_SendCmd(XBYTE cmd, XDWORD arg)
{
  if(cmd != XESP32_FATSD_SPI_CMD12)
    {
      CS_Deselect();
      if(!CS_Select()) return 0xFF;
    }

  XBYTE crc = 0x01;

  if(cmd == XESP32_FATSD_SPI_CMD0) crc = 0x95;
  if(cmd == XESP32_FATSD_SPI_CMD8) crc = 0x87;

  SPI_TransferByte(cmd);
  SPI_TransferByte((XBYTE)(arg >> 24));
  SPI_TransferByte((XBYTE)(arg >> 16));
  SPI_TransferByte((XBYTE)(arg >> 8));
  SPI_TransferByte((XBYTE)arg);
  SPI_TransferByte(crc);

  if(cmd == XESP32_FATSD_SPI_CMD12) SPI_TransferByte(0xFF);

  XBYTE response;
  int   n = 10;

  do{ response = SPI_TransferByte(0xFF);

    } while((response & 0x80) && --n);

  return response;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XBYTE XESP32_FATSD_SPI::SD_SendAppCmd(XBYTE cmd, XDWORD arg)
* @brief      Send an application command
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  cmd : cmd value.
* @param[in]  arg : arg value.
* 
* @return     XBYTE : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XBYTE XESP32_FATSD_SPI::SD_SendAppCmd(XBYTE cmd, XDWORD arg)
{
  XBYTE response = SD_SendCmd(XESP32_FATSD_SPI_CMD55, 0);
  if(response > 1) return response;

  return SD_SendCmd(cmd, arg);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XESP32_FATSD_SPI::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XESP32_FATSD_SPI::Clean()
{
  deviceinit  = NULL;
  devicedata  = NULL;
  device      = NULL;
  xtimer      = NULL;
  pinCS       = GEN_ESP32_BOARD_PIN_NONE;
  pindetect   = GEN_ESP32_BOARD_PIN_NONE;
  timeout     = XESP32_FATSD_SPI_DEFAULT_TIMEOUT;
  status      = STA_NOINIT;
  cardtype    = 0;
  isbus       = false;
}


extern "C"
{

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DSTATUS GEN_ESP32_Disk_Status(BYTE pdrv)
* @brief      Forward the diskio call to the active SD driver
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  pdrv : pdrv value.
* 
* @return     DSTATUS : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DSTATUS GEN_ESP32_Disk_Status(BYTE pdrv)
{
  XESP32_FATSD_SPI* fatsd = XESP32_FATSD_SPI::GetActive();
  if(!fatsd) return STA_NOINIT;

  return fatsd->Disk_Status((XBYTE)pdrv);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DSTATUS GEN_ESP32_Disk_Initialize(BYTE pdrv)
* @brief      Forward the diskio call to the active SD driver
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  pdrv : pdrv value.
* 
* @return     DSTATUS : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DSTATUS GEN_ESP32_Disk_Initialize(BYTE pdrv)
{
  XESP32_FATSD_SPI* fatsd = XESP32_FATSD_SPI::GetActive();
  if(!fatsd) return STA_NOINIT;

  return fatsd->Disk_Initialize((XBYTE)pdrv);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DRESULT GEN_ESP32_Disk_Read(BYTE pdrv, BYTE* buff, LBA_t sector, UINT count)
* @brief      Forward the diskio call to the active SD driver
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  pdrv : pdrv value.
* @param[in]  buff : buff value.
* @param[in]  sector : sector value.
* @param[in]  count : count value.
* 
* @return     DRESULT : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DRESULT GEN_ESP32_Disk_Read(BYTE pdrv, BYTE* buff, LBA_t sector, UINT count)
{
  XESP32_FATSD_SPI* fatsd = XESP32_FATSD_SPI::GetActive();
  if(!fatsd) return RES_NOTRDY;

  return fatsd->Disk_Read((XBYTE)pdrv, (XBYTE*)buff, (XDWORD)sector, (XDWORD)count);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DRESULT GEN_ESP32_Disk_Write(BYTE pdrv, const BYTE* buff, LBA_t sector, UINT count)
* @brief      Forward the diskio call to the active SD driver
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  pdrv : pdrv value.
* @param[in]  buff : buff value.
* @param[in]  sector : sector value.
* @param[in]  count : count value.
* 
* @return     DRESULT : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DRESULT GEN_ESP32_Disk_Write(BYTE pdrv, const BYTE* buff, LBA_t sector, UINT count)
{
  XESP32_FATSD_SPI* fatsd = XESP32_FATSD_SPI::GetActive();
  if(!fatsd) return RES_NOTRDY;

  return fatsd->Disk_Write((XBYTE)pdrv, (const XBYTE*)buff, (XDWORD)sector, (XDWORD)count);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DRESULT GEN_ESP32_Disk_Ioctl(BYTE pdrv, BYTE cmd, void* buff)
* @brief      Forward the diskio call to the active SD driver
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  pdrv : pdrv value.
* @param[in]  cmd : cmd value.
* @param[in]  buff : buff value.
* 
* @return     DRESULT : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DRESULT GEN_ESP32_Disk_Ioctl(BYTE pdrv, BYTE cmd, void* buff)
{
  XESP32_FATSD_SPI* fatsd = XESP32_FATSD_SPI::GetActive();
  if(!fatsd) return RES_NOTRDY;

  return fatsd->Disk_Ioctl((XBYTE)pdrv, (XBYTE)cmd, buff);
}


}


#endif
