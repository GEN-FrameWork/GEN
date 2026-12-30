/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOESP32LedNeoPixelWS2812B.cpp
* 
* @class      DIOESP32LEDNEOPIXELWS2812B
* @brief      PLATFORM_ESP32 Data Input/Output Led NeoPixel WS2812B class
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

#ifdef DIO_LEDNEOPIXELWS2812B_ACTIVE

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOESP32LedNeoPixelWS2812B.h"

#include <string.h>

#include "XESP32_HAL.h"
#include "GEN_ESP32_Board.h"
#include "driver/rmt_tx.h"
#include "driver/rmt_encoder.h"

#include "DIOGPIO.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32LEDNEOPIXELWS2812B::DIOESP32LEDNEOPIXELWS2812B()
* @brief      Constructor of class
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32LEDNEOPIXELWS2812B::DIOESP32LEDNEOPIXELWS2812B()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32LEDNEOPIXELWS2812B::~DIOESP32LEDNEOPIXELWS2812B()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32LEDNEOPIXELWS2812B::~DIOESP32LEDNEOPIXELWS2812B()
{
  Release();
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32LEDNEOPIXELWS2812B::Ini(XDWORD nled)
* @brief      Initialize the RMT channel of the LED strip
* @note       VIRTUAL
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  nled : nled value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32LEDNEOPIXELWS2812B::Ini(XDWORD nled)
{
  if(!nled || (nled > DIOESP32LEDNEOPIXELWS2812B_MAXLED)) return false;

  Release();

  DIOGPIO_ENTRY* entry = GEN_DIOGPIO.GPIOEntry_GetByID(GPIOentryID);
  if(!entry) return false;

  int pin = entry->GetPin();
  if(!GEN_ESP32_IsPinAvailable(pin) || !GPIO_IS_VALID_OUTPUT_GPIO(pin)) return false;

  this->nled = nled;

  if(!databuffer.Resize(nled * 3) || !sendbuffer.Resize(nled * 3)) return false;
  databuffer.FillBuffer(0);

  rmt_tx_channel_config_t channelconfig;
  memset(&channelconfig, 0, sizeof(channelconfig));

  channelconfig.gpio_num          = (gpio_num_t)pin;
  channelconfig.clk_src           = RMT_CLK_SRC_DEFAULT;
  channelconfig.resolution_hz     = DIOESP32LEDNEOPIXELWS2812B_RESOLUTION;
  channelconfig.mem_block_symbols = SOC_RMT_MEM_WORDS_PER_CHANNEL;
  channelconfig.trans_queue_depth = 1;

  rmt_channel_handle_t newchannel = NULL;
  if(rmt_new_tx_channel(&channelconfig, &newchannel) != ESP_OK) return false;
  channel = newchannel;

  rmt_bytes_encoder_config_t encoderconfig;
  memset(&encoderconfig, 0, sizeof(encoderconfig));

  encoderconfig.bit0.level0    = 1;
  encoderconfig.bit0.duration0 = DIOESP32LEDNEOPIXELWS2812B_T0H;
  encoderconfig.bit0.level1    = 0;
  encoderconfig.bit0.duration1 = DIOESP32LEDNEOPIXELWS2812B_T0L;

  encoderconfig.bit1.level0    = 1;
  encoderconfig.bit1.duration0 = DIOESP32LEDNEOPIXELWS2812B_T1H;
  encoderconfig.bit1.level1    = 0;
  encoderconfig.bit1.duration1 = DIOESP32LEDNEOPIXELWS2812B_T1L;

  encoderconfig.flags.msb_first = 1;

  rmt_encoder_handle_t newencoder = NULL;
  if(rmt_new_bytes_encoder(&encoderconfig, &newencoder) != ESP_OK)
    {
      Release();
      return false;
    }
  encoder = newencoder;

  if(rmt_enable(newchannel) != ESP_OK)
    {
      Release();
      return false;
    }
  isenabled = true;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32LEDNEOPIXELWS2812B::Send()
* @brief      Send the LED data through RMT
* @note       VIRTUAL
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32LEDNEOPIXELWS2812B::Send()
{
  if(!isenabled || !encoder) return false;

  XDWORD size = databuffer.GetSize();
  if(!size || (sendbuffer.GetSize() < size)) return false;

  XBYTE* source = databuffer.Get();
  XBYTE* target = sendbuffer.Get();

  for(XDWORD c=0; c<size; c++)
    {
      target[c] = (XBYTE)(((XDWORD)source[c] * (XDWORD)brightnesslevel) / 255);
    }

  rmt_transmit_config_t transmitconfig;
  memset(&transmitconfig, 0, sizeof(transmitconfig));

  rmt_channel_handle_t txchannel = (rmt_channel_handle_t)channel;

  if(rmt_transmit(txchannel, (rmt_encoder_handle_t)encoder, target, size, &transmitconfig) != ESP_OK) return false;

  if(rmt_tx_wait_all_done(txchannel, DIOESP32LEDNEOPIXELWS2812B_TIMEOUT) != ESP_OK)
    {
      // Stop the transfer before the buffer can be reused.
      Release();
      return false;
    }

  // Keep the line low so the strip latches the data.
  esp_rom_delay_us(DIOESP32LEDNEOPIXELWS2812B_RESET);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32LEDNEOPIXELWS2812B::End()
* @brief      Turn off the LED strip and release the RMT channel
* @note       VIRTUAL
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32LEDNEOPIXELWS2812B::End()
{
  if(!channel) return false;

  databuffer.FillBuffer(0);
  Send();

  Release();

  return DIOLEDNEOPIXELWS2812B::End();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32LEDNEOPIXELWS2812B::Release()
* @brief      Release the RMT resources
* @note       INTERNAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32LEDNEOPIXELWS2812B::Release()
{
  if(channel)
    {
      if(isenabled) rmt_disable((rmt_channel_handle_t)channel);
      rmt_del_channel((rmt_channel_handle_t)channel);
      channel   = NULL;
      isenabled = false;
    }

  if(encoder)
    {
      rmt_del_encoder((rmt_encoder_handle_t)encoder);
      encoder = NULL;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32LEDNEOPIXELWS2812B::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32LEDNEOPIXELWS2812B::Clean()
{
  channel   = NULL;
  encoder   = NULL;
  isenabled = false;
}


#endif
