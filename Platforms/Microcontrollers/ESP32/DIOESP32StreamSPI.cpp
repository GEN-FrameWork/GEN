/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOESP32StreamSPI.cpp
* 
* @class      DIOESP32STREAMSPI
* @brief      Data Input/Output ESP32 Stream SPI class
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

#if defined(DIO_ACTIVE) && defined(DIO_STREAMSPI_ACTIVE)

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOESP32StreamSPI.h"

#include <string.h>

#include "GEN_ESP32_Board.h"

#include "XBuffer.h"

#include "DIOStreamSPIConfig.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


static const int  DIOESP32STREAMSPI_cspins[GEN_ESP32_BOARD_SPI_CSCOUNT] = GEN_ESP32_BOARD_SPI_CSPINS;


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32STREAMSPI::DIOESP32STREAMSPI() : DIOSTREAMSPI()
* @brief      Constructor of class
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32STREAMSPI::DIOESP32STREAMSPI() : DIOSTREAMSPI()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32STREAMSPI::~DIOESP32STREAMSPI()
* @brief      Destructor of class
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32STREAMSPI::~DIOESP32STREAMSPI()
{
  Close();

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMSPI::Open()
* @brief      Open an SPI device on the board bus
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMSPI::Open()
{
  if(!config) return false;
  if(isopen)  return false;

  if(config->GetMode() == DIOSTREAMMODE_SLAVE) return false;

  if(!config->IsDirectAccess())
    {
      // Port 0 (default) and port 1 select the SPI bus of the board.
      int port = config->GetPort();
      if((port < 0) || (port > 1)) return false;

      int host = GEN_ESP32_BOARD_SPI;
      if((host < SPI2_HOST) || (host >= SOC_SPI_PERIPH_NUM)) return false;

      if(!GEN_ESP32_IsPinAvailable(GEN_ESP32_BOARD_PIN_SPI_SCK))  return false;
      if(!GEN_ESP32_IsPinAvailable(GEN_ESP32_BOARD_PIN_SPI_MOSI)) return false;
      if(!GEN_ESP32_IsPinAvailable(GEN_ESP32_BOARD_PIN_SPI_MISO)) return false;

      spimode = config->GetSPIMode();
      if(spimode & (DIOSTREAMSPI_3WIRE | DIOSTREAMSPI_READY)) return false;

      nbitsword = config->GetNBitsWord();
      if(!nbitsword) nbitsword = 8;
      if((nbitsword < 4) || (nbitsword > 16)) return false;

      int cspin = -1;
      if(!(spimode & DIOSTREAMSPI_NO_CS))
        {
          int chipselect = config->GetChipSelect();
          if((chipselect < 0) || (chipselect >= GEN_ESP32_BOARD_SPI_CSCOUNT)) return false;

          cspin = DIOESP32STREAMSPI_cspins[chipselect];
          if(!GEN_ESP32_IsPinAvailable(cspin) || !GPIO_IS_VALID_OUTPUT_GPIO(cspin)) return false;
        }

      XDWORD speed = config->GetSpeed();
      if(!speed) speed = GEN_ESP32_BOARD_SPI_SPEED;
      if(speed > GEN_ESP32_BOARD_SPI_MAXSPEED) speed = GEN_ESP32_BOARD_SPI_MAXSPEED;

      bool isaligned = ((nbitsword % 8) == 0) ? true : false;

      // DMA cannot receive words that are not a whole number of bytes.
      if(!GEN_ESP32_SPIBus_Acquire(isaligned ? TRUE : FALSE)) return false;

      spihost = host;

      spi_device_interface_config_t deviceconfig;

      memset(&deviceconfig, 0, sizeof(deviceconfig));

      deviceconfig.mode           = spimode & (DIOSTREAMSPI_CPHA | DIOSTREAMSPI_CPOL);
      deviceconfig.clock_source   = SPI_CLK_SRC_DEFAULT;
      deviceconfig.clock_speed_hz = (int)speed;
      deviceconfig.spics_io_num   = cspin;
      deviceconfig.queue_size     = 1;

      if(spimode & DIOSTREAMSPI_CS_HIGH)   deviceconfig.flags |= SPI_DEVICE_POSITIVE_CS;
      if(spimode & DIOSTREAMSPI_LSB_FIRST) deviceconfig.flags |= SPI_DEVICE_BIT_LSBFIRST;

      size_t maxbytes = 0;

      if(spi_bus_add_device((spi_host_device_t)host, &deviceconfig, &device) != ESP_OK)
        {
          device = NULL;
          ReleaseDriver();
          return false;
        }

      if((spi_bus_get_max_transaction_len((spi_host_device_t)host, &maxbytes) != ESP_OK) || (maxbytes < 2))
        {
          ReleaseDriver();
          return false;
        }

      maxtransfer = (XDWORD)maxbytes;
      if(maxtransfer > (XDWORD)(DIOSTREAMSPI_MAXSIZEBUFFER)) maxtransfer = (DIOSTREAMSPI_MAXSIZEBUFFER);
      maxtransfer &= ~((XDWORD)1);
    }

  SetCurrentState(DIOSTREAMSPI_FSMSTATE_NONE);

  if(!DIOSTREAMSPI::Open())
    {
      DIOSTREAMSPI::Close();
      ReleaseDriver();

      SetEvent(DIOSTREAMSPI_FSMEVENT_NONE);
      status = DIOSTREAMSTATUS_DISCONNECTED;

      return false;
    }

  isopen = true;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMSPI::Close()
* @brief      Close the SPI device and release the bus reference
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMSPI::Close()
{
  if(!config) return false;

  bool result = true;

  if(isopen) result = DIOSTREAMSPI::Close();

  ReleaseDriver();

  SetEvent(DIOSTREAMSPI_FSMEVENT_NONE);
  SetCurrentState(DIOSTREAMSPI_FSMSTATE_NONE);

  status = DIOSTREAMSTATUS_DISCONNECTED;
  isopen = false;

  return result;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOESP32STREAMSPI::Write(XBYTE* buffer, XDWORD size)
* @brief      Write a buffer. Write only streams send it at once without copying it.
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  buffer : Buffer to write.
* @param[in]  size : Size value.
* 
* @return     XDWORD : Number of bytes written.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOESP32STREAMSPI::Write(XBYTE* buffer, XDWORD size)
{
  if(!config || !config->IsOnlyWrite() || config->IsDirectAccess()) return DIOSTREAM::Write(buffer, size);
  if(!isopen || !buffer || !size)                                   return 0;
  if(IsBlockWrite() || outbuffer->GetSize())                        return DIOSTREAM::Write(buffer, size);

  if(!Transfer(NULL, buffer, size)) return 0;

  nbyteswrite += size;
  if(xtimernotactivity) xtimernotactivity->Reset();

  return size;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMSPI::TransferBuffer(XBYTE* bufferread, XBYTE* bufferwrite, XDWORD size)
* @brief      Transfer a buffer over SPI
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  bufferread : bufferread value.
* @param[in]  bufferwrite : bufferwrite value.
* @param[in]  size : size value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMSPI::TransferBuffer(XBYTE* bufferread, XBYTE* bufferwrite, XDWORD size)
{
  if(!isopen) return false;

  if(config->IsDirectAccess()) return DIOSTREAMSPI::TransferBuffer(bufferread, bufferwrite, size);

  if(Transfer(bufferread, bufferwrite, size)) return true;

  // The DIOSTREAMSPI thread retries forever, so a failed queued block is dropped.
  if(bufferread && (bufferread == this->bufferread))
    {
      memset(bufferread, 0, size);
      return true;
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMSPI::Transfer(XBYTE* bufferread, XBYTE* bufferwrite, XDWORD size)
* @brief      Run the SPI transactions of a transfer
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  bufferread : bufferread value.
* @param[in]  bufferwrite : bufferwrite value.
* @param[in]  size : size value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMSPI::Transfer(XBYTE* bufferread, XBYTE* bufferwrite, XDWORD size)
{
  if(!device || !bufferwrite) return false;
  if(!size)                   return true;

  if(spimode & DIOSTREAMSPI_LOOP)
    {
      if(bufferread) memcpy(bufferread, bufferwrite, size);
      return true;
    }

  XDWORD wordsize = (nbitsword > 8) ? 2 : 1;
  if(size % wordsize) return false;

  bool   islsb    = (spimode & DIOSTREAMSPI_LSB_FIRST) ? true : false;
  XDWORD blocksize = (nbitsword == 8) ? maxtransfer : wordsize;

  if(spi_device_acquire_bus(device, portMAX_DELAY) != ESP_OK) return false;

  bool   result = true;
  XDWORD offset = 0;

  while(offset < size)
    {
      XDWORD chunk = size - offset;
      if(chunk > blocksize) chunk = blocksize;

      spi_transaction_t transaction;

      memset(&transaction, 0, sizeof(transaction));

      if((offset + chunk) < size) transaction.flags |= SPI_TRANS_CS_KEEP_ACTIVE;

      if(nbitsword == 8)
        {
          transaction.length    = chunk * 8;
          transaction.tx_buffer = bufferwrite + offset;
          transaction.rx_buffer = bufferread ? (bufferread + offset) : NULL;

          if(spi_device_polling_transmit(device, &transaction) != ESP_OK)
            {
              result = false;
              break;
            }
        }
       else
        {
          // Words are right aligned in their bytes, in native little endian order.
          XWORD word = bufferwrite[offset];
          if(wordsize == 2) word |= (XWORD)(bufferwrite[offset + 1] << 8);

          word &= (XWORD)((1UL << nbitsword) - 1);

          transaction.flags   |= SPI_TRANS_USE_TXDATA | SPI_TRANS_USE_RXDATA;
          transaction.length   = nbitsword;
          transaction.rxlength = nbitsword;

          if(islsb)
            {
              transaction.tx_data[0] = (uint8_t)(word & 0xFF);
              transaction.tx_data[1] = (uint8_t)(word >> 8);
            }
           else
            {
              XWORD shifted = (XWORD)(word << (16 - nbitsword));
              transaction.tx_data[0] = (uint8_t)(shifted >> 8);
              transaction.tx_data[1] = (uint8_t)(shifted & 0xFF);
            }

          if(spi_device_polling_transmit(device, &transaction) != ESP_OK)
            {
              result = false;
              break;
            }

          if(bufferread)
            {
              XWORD received;

              if(islsb) received = (XWORD)(transaction.rx_data[0] | (transaction.rx_data[1] << 8));
               else     received = (XWORD)(((transaction.rx_data[0] << 8) | transaction.rx_data[1]) >> (16 - nbitsword));

              received &= (XWORD)((1UL << nbitsword) - 1);

              bufferread[offset] = (XBYTE)(received & 0xFF);
              if(wordsize == 2) bufferread[offset + 1] = (XBYTE)(received >> 8);
            }
        }

      offset += chunk;
    }

  if(config->GetDelay()) esp_rom_delay_us(config->GetDelay());

  spi_device_release_bus(device);

  return result;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32STREAMSPI::ReleaseDriver()
* @brief      Release the SPI device and its bus reference
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32STREAMSPI::ReleaseDriver()
{
  if(device)
    {
      spi_bus_remove_device(device);
      device = NULL;
    }

  if(spihost >= 0)
    {
      GEN_ESP32_SPIBus_Release();

      spihost = -1;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32STREAMSPI::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32STREAMSPI::Clean()
{
  spihost     = -1;
  device      = NULL;
  maxtransfer = 0;
  spimode     = DIOSTREAMSPI_MODE_0;
  nbitsword   = 8;
  isopen      = false;
}


#endif
