/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOESP32StreamI2C.cpp
* 
* @class      DIOESP32STREAMI2C
* @brief      Data Input/Output ESP32 Stream I2C class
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

#if defined(DIO_ACTIVE) && defined(DIO_STREAMI2C_ACTIVE)

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOESP32StreamI2C.h"

#include <string.h>

#include "GEN_ESP32_Board.h"

#include "XFactory.h"
#include "XBuffer.h"
#include "XThreadCollected.h"

#include "DIOStream_XEvent.h"
#include "DIOStreamI2CConfig.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

// One shared master bus per I2C port.
static i2c_master_bus_handle_t  DIOESP32STREAMI2C_bus[XESP32_HAL_I2CCOUNT];
static XDWORD                   DIOESP32STREAMI2C_counterref[XESP32_HAL_I2CCOUNT];


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32STREAMI2C::DIOESP32STREAMI2C() : DIOSTREAMI2C()
* @brief      Constructor of class
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32STREAMI2C::DIOESP32STREAMI2C() : DIOSTREAMI2C()
{
  Clean();

  threadconnection = CREATEXTHREAD(XTHREADGROUPID_DIOSTREAMI2C, NL("DIOESP32STREAMI2C::DIOESP32STREAMI2C"), ThreadConnection, (void*)this);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32STREAMI2C::~DIOESP32STREAMI2C()
* @brief      Destructor of class
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32STREAMI2C::~DIOESP32STREAMI2C()
{
  Close();

  if(threadconnection)
    {
      DELETEXTHREAD(XTHREADGROUPID_DIOSTREAMI2C, threadconnection);
      threadconnection = NULL;
    }

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMI2C::Open()
* @brief      Open an I2C device on the board bus
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMI2C::Open()
{
  if(!config)           return false;
  if(!threadconnection) return false;
  if(!inbuffer)         return false;
  if(!outbuffer)        return false;
  if(device)            return false;

  if(config->GetMode() == DIOSTREAMMODE_SLAVE) return false;

  // Port 0 (default) and port 1 select the I2C bus of the board.
  int port = config->GetPort();
  if((port < 0) || (port > 1)) return false;

  int index = GEN_ESP32_BOARD_I2C;
  if((index < 0) || (index >= XESP32_HAL_I2CCOUNT)) return false;

  if(!GEN_ESP32_IsPinAvailable(GEN_ESP32_BOARD_PIN_I2C_SDA)) return false;
  if(!GEN_ESP32_IsPinAvailable(GEN_ESP32_BOARD_PIN_I2C_SCL)) return false;

  i2c_device_config_t deviceconfig;

  memset(&deviceconfig, 0, sizeof(deviceconfig));

  switch(config->GetAddressSize())
    {
      case DIOSTREAMI2CCONFIG_ADDRESSSIZE_DEFAULT :
      case DIOSTREAMI2CCONFIG_ADDRESSSIZE_7BITS   : deviceconfig.dev_addr_length = I2C_ADDR_BIT_LEN_7;
                                                    maxaddress = 0x7F;
                                                    break;
      #if SOC_I2C_SUPPORT_10BIT_ADDR
      case DIOSTREAMI2CCONFIG_ADDRESSSIZE_10BITS  : deviceconfig.dev_addr_length = I2C_ADDR_BIT_LEN_10;
                                                    maxaddress = 0x3FF;
                                                    break;
      #endif
      default                                     : return false;
    }

  int remoteaddress = config->GetRemoteAddress();
  if((remoteaddress < 0) || (remoteaddress > maxaddress)) return false;

  if(!DIOESP32STREAMI2C_counterref[index])
    {
      i2c_master_bus_config_t busconfig;

      memset(&busconfig, 0, sizeof(busconfig));

      busconfig.i2c_port                     = index;
      busconfig.sda_io_num                   = (gpio_num_t)GEN_ESP32_BOARD_PIN_I2C_SDA;
      busconfig.scl_io_num                   = (gpio_num_t)GEN_ESP32_BOARD_PIN_I2C_SCL;
      busconfig.clk_source                   = I2C_CLK_SRC_DEFAULT;
      busconfig.glitch_ignore_cnt            = 7;
      busconfig.flags.enable_internal_pullup = 1;

      if(i2c_new_master_bus(&busconfig, &DIOESP32STREAMI2C_bus[index]) != ESP_OK)
        {
          DIOESP32STREAMI2C_bus[index] = NULL;
          return false;
        }
    }

  DIOESP32STREAMI2C_counterref[index]++;
  i2cport = index;

  deviceconfig.device_address = (uint16_t)remoteaddress;
  deviceconfig.scl_speed_hz   = GEN_ESP32_BOARD_I2C_SPEED;
  deviceconfig.scl_wait_us    = config->IsStretchActive() ? DIOESP32STREAMI2C_STRETCHTIMEOUT : 0;

  if(i2c_master_bus_add_device(DIOESP32STREAMI2C_bus[index], &deviceconfig, &device) != ESP_OK)
    {
      device = NULL;
      ReleaseDriver();
      return false;
    }

  address  = remoteaddress;
  sizeread = 0;

  SetCurrentState(DIOSTREAMI2C_FSMSTATE_NONE);
  SetEvent(DIOSTREAMI2C_FSMEVENT_CONNECTED);

  status = DIOSTREAMSTATUS_CONNECTED;

  ResetXBuffers();
  ResetConnectionStatistics();

  if(!threadconnection->Ini())
    {
      Close();
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMI2C::WaitToFilledReadingBuffer(int filledto, int timeout)
* @brief      Request a read and wait until the input buffer is filled
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  filledto : filledto value.
* @param[in]  timeout : timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMI2C::WaitToFilledReadingBuffer(int filledto, int timeout)
{
  if(!device) return false;

  if(filledto == DIOSTREAM_SOMETHINGTOREAD) filledto = 1;
  if(filledto <= 0) return false;

  sizeread = (XDWORD)filledto;

  bool result = DIOSTREAM::WaitToFilledReadingBuffer(filledto, timeout);

  sizeread = 0;

  return result;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOESP32STREAMI2C::ReadDirect(XBYTE* buffer, XDWORD size)
* @brief      Read bytes from the I2C device
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  buffer : buffer value.
* @param[in]  size : size value.
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOESP32STREAMI2C::ReadDirect(XBYTE* buffer, XDWORD size)
{
  if(!buffer || !size)  return 0;
  if(!UpdateAddress())  return 0;

  if(i2c_master_receive(device, buffer, size, DIOESP32STREAMI2C_TIMEOUT + (int)(size / 4)) != ESP_OK) return 0;

  return size;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOESP32STREAMI2C::WriteDirect(XBYTE* buffer, XDWORD size)
* @brief      Write bytes to the I2C device
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  buffer : buffer value.
* @param[in]  size : size value.
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOESP32STREAMI2C::WriteDirect(XBYTE* buffer, XDWORD size)
{
  if(!buffer || !size)  return 0;
  if(!UpdateAddress())  return 0;

  if(i2c_master_transmit(device, buffer, size, DIOESP32STREAMI2C_TIMEOUT + (int)(size / 4)) != ESP_OK) return 0;

  return size;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMI2C::Disconnect()
* @brief      Disconnect the stream
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMI2C::Disconnect()
{
  if(!device) return false;

  return SetEvent(DIOSTREAMI2C_FSMEVENT_DISCONNECTING);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMI2C::Close()
* @brief      Close the I2C device and release the bus reference
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMI2C::Close()
{
  if(!threadconnection) return false;

  threadconnection->End();

  ReleaseDriver();

  SetEvent(DIOSTREAMI2C_FSMEVENT_NONE);
  SetCurrentState(DIOSTREAMI2C_FSMSTATE_NONE);

  status   = DIOSTREAMSTATUS_DISCONNECTED;
  sizeread = 0;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMI2C::UpdateAddress()
* @brief      Apply the remote address currently set in the configuration
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMI2C::UpdateAddress()
{
  if(!config || !device) return false;

  int remoteaddress = config->GetRemoteAddress();
  if((remoteaddress < 0) || (remoteaddress > maxaddress)) return false;

  if(remoteaddress == address) return true;

  if(i2c_master_device_change_address(device, (uint16_t)remoteaddress, DIOESP32STREAMI2C_TIMEOUT) != ESP_OK) return false;

  address = remoteaddress;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32STREAMI2C::ReleaseDriver()
* @brief      Release the I2C device and its bus reference
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32STREAMI2C::ReleaseDriver()
{
  if(device)
    {
      i2c_master_bus_rm_device(device);
      device = NULL;
    }

  if(i2cport >= 0)
    {
      if(DIOESP32STREAMI2C_counterref[i2cport]) DIOESP32STREAMI2C_counterref[i2cport]--;

      if(!DIOESP32STREAMI2C_counterref[i2cport] && DIOESP32STREAMI2C_bus[i2cport])
        {
          i2c_del_master_bus(DIOESP32STREAMI2C_bus[i2cport]);
          DIOESP32STREAMI2C_bus[i2cport] = NULL;
        }

      i2cport = -1;
    }

  address = DIOSTREAMI2CCONFIG_ADDRESSINVALID;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32STREAMI2C::ThreadConnection(void* param)
* @brief      Cooperative thread of the I2C stream
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  param : param value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32STREAMI2C::ThreadConnection(void* param)
{
  DIOESP32STREAMI2C* diostream = (DIOESP32STREAMI2C*)param;
  if(!diostream) return;

  if(diostream->GetEvent() == DIOSTREAMI2C_FSMEVENT_NONE) // No hay nuevos Eventos
    {
      switch(diostream->GetCurrentState())
        {
          case DIOSTREAMI2C_FSMSTATE_NONE                     : break;
          case DIOSTREAMI2C_FSMSTATE_CONNECTED                : break;
          case DIOSTREAMI2C_FSMSTATE_WAITINGTOREAD            : {
                                                                  if(!diostream->IsBlockWrite() && !diostream->outbuffer->IsBlocked())
                                                                    {
                                                                      XDWORD size = diostream->outbuffer->GetSize();
                                                                      if(size)
                                                                        {
                                                                          diostream->outbuffer->SetBlocked(true);
                                                                          XDWORD bw = diostream->WriteDirect(diostream->outbuffer->Get(), size);
                                                                          diostream->outbuffer->SetBlocked(false);

                                                                          if(bw) diostream->outbuffer->Extract(NULL, 0, bw);
                                                                        }
                                                                    }

                                                                  if(!diostream->IsBlockRead() && diostream->sizeread)
                                                                    {
                                                                      XBYTE* data = GEN_NEW XBYTE[diostream->sizeread];
                                                                      if(data)
                                                                        {
                                                                          if(diostream->ReadDirect(data, diostream->sizeread))
                                                                            {
                                                                              diostream->inbuffer->Add(data, diostream->sizeread);
                                                                              diostream->sizeread = 0;
                                                                            }

                                                                          GEN_DELETE_ARRAY data;
                                                                        }
                                                                    }
                                                                }
                                                                break;
          case DIOSTREAMI2C_FSMSTATE_SENDINGDATA              : break;
          case DIOSTREAMI2C_FSMSTATE_DISCONNECTING            : break;
        }
    }
   else
    {
      if(diostream->GetEvent() < DIOSTREAMI2C_LASTEVENT)
        {
          diostream->CheckTransition();

          switch(diostream->GetCurrentState())
            {
              case DIOSTREAMI2C_FSMSTATE_NONE                 : break;
              case DIOSTREAMI2C_FSMSTATE_CONNECTED            : { DIOSTREAM_XEVENT xevent(diostream, DIOSTREAM_XEVENT_TYPE_CONNECTED);
                                                                  xevent.SetDIOStream(diostream);
                                                                  diostream->PostEvent(&xevent);

                                                                  diostream->SetEvent(DIOSTREAMI2C_FSMEVENT_WAITINGTOREAD);
                                                                }
                                                                break;
              case DIOSTREAMI2C_FSMSTATE_WAITINGTOREAD        : break;
              case DIOSTREAMI2C_FSMSTATE_SENDINGDATA          : break;
              case DIOSTREAMI2C_FSMSTATE_DISCONNECTING        : { DIOSTREAM_XEVENT xevent(diostream, DIOSTREAM_XEVENT_TYPE_DISCONNECTED);
                                                                  xevent.SetDIOStream(diostream);
                                                                  diostream->PostEvent(&xevent);

                                                                  diostream->threadconnection->Run(false);
                                                                  diostream->status = DIOSTREAMSTATUS_DISCONNECTED;
                                                                }
                                                                break;
            }
        }
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32STREAMI2C::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32STREAMI2C::Clean()
{
  i2cport     = -1;
  device      = NULL;
  address     = DIOSTREAMI2CCONFIG_ADDRESSINVALID;
  maxaddress  = 0x7F;
  sizeread    = 0;
}


#endif
