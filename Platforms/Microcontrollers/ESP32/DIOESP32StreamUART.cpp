/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOESP32StreamUART.cpp
* 
* @class      DIOESP32STREAMUART
* @brief      Data Input/Output ESP32 Stream UART class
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

#if defined(DIO_ACTIVE) && defined(DIO_STREAMUART_ACTIVE)

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOESP32StreamUART.h"

#include <string.h>

#include "GEN_ESP32_Board.h"

#include "XFactory.h"
#include "XThreadCollected.h"

#include "DIOStream_XEvent.h"
#include "DIOStreamUARTConfig.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32STREAMUART::DIOESP32STREAMUART() : DIOSTREAMUART(), XFSMACHINE(0)
* @brief      Constructor of class
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32STREAMUART::DIOESP32STREAMUART() : DIOSTREAMUART(), XFSMACHINE(0)
{
  Clean();

  AddState( DIOESP32UARTFSMSTATE_NONE             ,
            DIOESP32UARTFSMEVENT_CONNECTED        , DIOESP32UARTFSMSTATE_CONNECTED         ,
            DIOESP32UARTFSMEVENT_DISCONNECTING    , DIOESP32UARTFSMSTATE_DISCONNECTING     ,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOESP32UARTFSMSTATE_CONNECTED        ,
            DIOESP32UARTFSMEVENT_WAITINGTOREAD    , DIOESP32UARTFSMSTATE_WAITINGTOREAD     ,
            DIOESP32UARTFSMEVENT_DISCONNECTING    , DIOESP32UARTFSMSTATE_DISCONNECTING     ,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOESP32UARTFSMSTATE_WAITINGTOREAD    ,
            DIOESP32UARTFSMEVENT_CONNECTED        , DIOESP32UARTFSMSTATE_CONNECTED         ,
            DIOESP32UARTFSMEVENT_DISCONNECTING    , DIOESP32UARTFSMSTATE_DISCONNECTING     ,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOESP32UARTFSMSTATE_DISCONNECTING    ,
            DIOESP32UARTFSMEVENT_CONNECTED        , DIOESP32UARTFSMSTATE_CONNECTED         ,
            DIOESP32UARTFSMEVENT_WAITINGTOREAD    , DIOESP32UARTFSMSTATE_WAITINGTOREAD     ,
            XFSMACHINESTATE_EVENTDEFEND);

  threadconnection = CREATEXTHREAD(XTHREADGROUPID_DIOSTREAMUART, NL("DIOESP32STREAMUART::DIOESP32STREAMUART"), ThreadConnection, (void*)this);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32STREAMUART::~DIOESP32STREAMUART()
* @brief      Destructor of class
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32STREAMUART::~DIOESP32STREAMUART()
{
  Close();

  if(threadconnection) DELETEXTHREAD(XTHREADGROUPID_DIOSTREAMUART, threadconnection);

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAMSTATUS DIOESP32STREAMUART::GetStatus()
* @brief      Get status
* @ingroup    PLATFORM_ESP32
* 
* @return     DIOSTREAMSTATUS : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMSTATUS DIOESP32STREAMUART::GetStatus()
{
  if(!config) return DIOSTREAMSTATUS_DISCONNECTED;

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMUART::Open()
* @brief      Open the board UART
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMUART::Open()
{
  if(!config)           return false;
  if(!threadconnection) return false;
  if(!inbuffer)         return false;
  if(!outbuffer)        return false;
  if(uartport >= 0)     return false;

  // Port 0 (default) and port 1 select the application UART of the board.
  int port = config->GetPort();
  if((port < 0) || (port > 1)) return false;

  int index = GEN_ESP32_BOARD_UART;
  if((index < 0) || (index >= XESP32_HAL_UARTCOUNT)) return false;
  if(index == GEN_ESP32_BOARD_TRACE_UART)            return false;

  if(!GEN_ESP32_IsPinAvailable(GEN_ESP32_BOARD_PIN_UART_TX)) return false;
  if(!GEN_ESP32_IsPinAvailable(GEN_ESP32_BOARD_PIN_UART_RX)) return false;

  uart_port_t uart = (uart_port_t)index;

  if(uart_is_driver_installed(uart)) return false;

  if(uart_driver_install(uart, DIOESP32STREAMUART_DRIVERBUFFERSIZE, DIOESP32STREAMUART_DRIVERBUFFERSIZE, 0, NULL, 0) != ESP_OK) return false;

  uartport = index;

  uart_config_t uartconfig;

  memset(&uartconfig, 0, sizeof(uartconfig));

  uartconfig.baud_rate  = GEN_ESP32_BOARD_UART_BAUDRATE;
  uartconfig.data_bits  = UART_DATA_8_BITS;
  uartconfig.parity     = UART_PARITY_DISABLE;
  uartconfig.stop_bits  = UART_STOP_BITS_1;
  uartconfig.flow_ctrl  = UART_HW_FLOWCTRL_DISABLE;
  uartconfig.source_clk = UART_SCLK_DEFAULT;

  if((uart_param_config(uart, &uartconfig) != ESP_OK) ||
     (uart_set_pin(uart, GEN_ESP32_BOARD_PIN_UART_TX, GEN_ESP32_BOARD_PIN_UART_RX, GEN_ESP32_BOARD_PIN_UART_RTS, GEN_ESP32_BOARD_PIN_UART_CTS) != ESP_OK) ||
     !Config(DIOSTREAMUARTMASK_ALL))
    {
      ReleaseDriver();
      return false;
    }

  uart_flush_input(uart);

  SetCurrentState(DIOESP32UARTFSMSTATE_NONE);
  SetEvent(DIOESP32UARTFSMEVENT_CONNECTED);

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
* @fn         bool DIOESP32STREAMUART::Config(XWORD mask)
* @brief      Apply the UART configuration
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  mask : mask value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMUART::Config(XWORD mask)
{
  if(!config)       return false;
  if(uartport < 0)  return false;

  uart_port_t uart = (uart_port_t)uartport;

  if(mask & DIOSTREAMUARTMASK_BAUDRATE)
    {
      int baudrate = config->GetBaudRate();
      if(baudrate < 0)  return false;
      if(baudrate == 0) baudrate = GEN_ESP32_BOARD_UART_BAUDRATE;

      if(uart_set_baudrate(uart, (uint32_t)baudrate) != ESP_OK) return false;
    }

  if(mask & DIOSTREAMUARTMASK_DATABITS)
    {
      uart_word_length_t databits;

      switch(config->GetDataBits())
        {
          case DIOSTREAMUARTDATABIT_5 : databits = UART_DATA_5_BITS;  break;
          case DIOSTREAMUARTDATABIT_6 : databits = UART_DATA_6_BITS;  break;
          case DIOSTREAMUARTDATABIT_7 : databits = UART_DATA_7_BITS;  break;
          case DIOSTREAMUARTDATABIT_8 : databits = UART_DATA_8_BITS;  break;
          default                     : return false;
        }

      if(uart_set_word_length(uart, databits) != ESP_OK) return false;
    }

  if(mask & DIOSTREAMUARTMASK_PARITY)
    {
      uart_parity_t parity;

      switch(config->GetParity())
        {
          case DIOSTREAMUARTPARITY_NONE : parity = UART_PARITY_DISABLE;  break;
          case DIOSTREAMUARTPARITY_ODD  : parity = UART_PARITY_ODD;      break;
          case DIOSTREAMUARTPARITY_EVEN : parity = UART_PARITY_EVEN;     break;
          default                       : return false;
        }

      if(uart_set_parity(uart, parity) != ESP_OK) return false;
    }

  if(mask & DIOSTREAMUARTMASK_STOPBITS)
    {
      uart_stop_bits_t stopbits;

      switch(config->GetStopBits())
        {
          case DIOSTREAMUARTSTOPBITS_ONE          : stopbits = UART_STOP_BITS_1;    break;
          case DIOSTREAMUARTSTOPBITS_ONEANDAHALF  : stopbits = UART_STOP_BITS_1_5;  break;
          case DIOSTREAMUARTSTOPBITS_TWO          : stopbits = UART_STOP_BITS_2;    break;
          default                                 : return false;
        }

      if(uart_set_stop_bits(uart, stopbits) != ESP_OK) return false;
    }

  if(mask & DIOSTREAMUARTMASK_FLOWCONTROL)
    {
      uart_hw_flowcontrol_t hwflow = UART_HW_FLOWCTRL_DISABLE;
      bool                  swflow = false;

      switch(config->GetFlowControl())
        {
          case DIOSTREAMUARTFLOWCONTROL_NONE : break;
          case DIOSTREAMUARTFLOWCONTROL_HARD : if(!GEN_ESP32_IsPinAvailable(GEN_ESP32_BOARD_PIN_UART_RTS)) return false;
                                               if(!GEN_ESP32_IsPinAvailable(GEN_ESP32_BOARD_PIN_UART_CTS)) return false;
                                               hwflow = UART_HW_FLOWCTRL_CTS_RTS;
                                               break;
          case DIOSTREAMUARTFLOWCONTROL_SOFT : swflow = true;
                                               break;
          default                            : return false;
        }

      if(uart_set_hw_flow_ctrl(uart, hwflow, SOC_UART_FIFO_LEN - 16) != ESP_OK) return false;
      if(uart_set_sw_flow_ctrl(uart, swflow, 16, SOC_UART_FIFO_LEN - 16) != ESP_OK) return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOESP32STREAMUART::ReadDirect(XBYTE* buffer, XDWORD size)
* @brief      Read the bytes available in the driver buffer
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  buffer : buffer value.
* @param[in]  size : size value.
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOESP32STREAMUART::ReadDirect(XBYTE* buffer, XDWORD size)
{
  if(uartport < 0)  return 0;
  if(!buffer)       return 0;
  if(!size)         return 0;

  int br = uart_read_bytes((uart_port_t)uartport, buffer, size, 0);

  return (br > 0) ? (XDWORD)br : 0;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOESP32STREAMUART::WriteDirect(XBYTE* buffer, XDWORD size)
* @brief      Write bytes to the UART driver
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  buffer : buffer value.
* @param[in]  size : size value.
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOESP32STREAMUART::WriteDirect(XBYTE* buffer, XDWORD size)
{
  if(uartport < 0)  return 0;
  if(!buffer)       return 0;
  if(!size)         return 0;

  int bw = uart_write_bytes((uart_port_t)uartport, buffer, size);

  return (bw > 0) ? (XDWORD)bw : 0;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMUART::Disconnect()
* @brief      Disconnect the stream
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMUART::Disconnect()
{
  if(uartport < 0) return false;

  return SetEvent(DIOESP32UARTFSMEVENT_DISCONNECTING);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMUART::Close()
* @brief      Close the UART and release the driver
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMUART::Close()
{
  if(!threadconnection) return false;

  threadconnection->End();

  ReleaseDriver();

  SetEvent(DIOESP32UARTFSMEVENT_NONE);
  SetCurrentState(DIOESP32UARTFSMSTATE_NONE);

  status = DIOSTREAMSTATUS_DISCONNECTED;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMUART::GetCTS()
* @brief      Get CTS line
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMUART::GetCTS()
{
  int pin = GEN_ESP32_BOARD_PIN_UART_CTS;

  if((uartport < 0) || !GEN_ESP32_IsPinAvailable(pin)) return false;

  return gpio_get_level((gpio_num_t)pin) ? false : true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMUART::GetDSR()
* @brief      Get DSR line
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMUART::GetDSR()
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMUART::GetRing()
* @brief      Get ring line
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMUART::GetRing()
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMUART::GetRLSD()
* @brief      Get RLSD line
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMUART::GetRLSD()
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMUART::SetRTS(bool on)
* @brief      Set RTS line
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  on : on value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMUART::SetRTS(bool on)
{
  int pin = GEN_ESP32_BOARD_PIN_UART_RTS;

  if((uartport < 0) || !GEN_ESP32_IsPinAvailable(pin)) return false;

  return (uart_set_rts((uart_port_t)uartport, on ? 1 : 0) == ESP_OK) ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMUART::SetDTR(bool on)
* @brief      Set DTR line
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  on : on value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMUART::SetDTR(bool on)
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMUART::CleanBuffers()
* @brief      Clean the stream and driver buffers
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMUART::CleanBuffers()
{
  if(uartport < 0) return false;

  ResetXBuffers();

  return (uart_flush_input((uart_port_t)uartport) == ESP_OK) ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32STREAMUART::ReleaseDriver()
* @brief      Release the UART driver and its pins
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32STREAMUART::ReleaseDriver()
{
  if(uartport < 0) return;

  uart_port_t uart = (uart_port_t)uartport;

  uart_wait_tx_done(uart, pdMS_TO_TICKS(100));
  uart_driver_delete(uart);

  gpio_reset_pin((gpio_num_t)GEN_ESP32_BOARD_PIN_UART_TX);
  gpio_reset_pin((gpio_num_t)GEN_ESP32_BOARD_PIN_UART_RX);

  int rts = GEN_ESP32_BOARD_PIN_UART_RTS;
  int cts = GEN_ESP32_BOARD_PIN_UART_CTS;

  if(GEN_ESP32_IsPinAvailable(rts)) gpio_reset_pin((gpio_num_t)rts);
  if(GEN_ESP32_IsPinAvailable(cts)) gpio_reset_pin((gpio_num_t)cts);

  uartport = -1;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32STREAMUART::ThreadConnection(void* param)
* @brief      Cooperative thread of the UART stream
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  param : param value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32STREAMUART::ThreadConnection(void* param)
{
  DIOESP32STREAMUART* diostream = (DIOESP32STREAMUART*)param;
  if(!diostream) return;

  if(diostream->GetEvent() == DIOESP32UARTFSMEVENT_NONE) // No hay nuevos Eventos
    {
      switch(diostream->GetCurrentState())
        {
          case DIOESP32UARTFSMSTATE_NONE                    : break;
          case DIOESP32UARTFSMSTATE_CONNECTED               : break;
          case DIOESP32UARTFSMSTATE_WAITINGTOREAD           : { if(diostream->uartport < 0) break;

                                                                if(!diostream->IsBlockRead() && !diostream->inbuffer->IsBlocked())
                                                                  {
                                                                    XDWORD br = diostream->ReadDirect(diostream->buffer, DIOESP32STREAMUART_CHUNKSIZE);
                                                                    if(br) diostream->inbuffer->Add(diostream->buffer, br);
                                                                  }

                                                                if(!diostream->IsBlockWrite() && !diostream->outbuffer->IsBlocked())
                                                                  {
                                                                    XDWORD size = diostream->outbuffer->GetSize();
                                                                    if(size > DIOESP32STREAMUART_CHUNKSIZE) size = DIOESP32STREAMUART_CHUNKSIZE;

                                                                    if(size)
                                                                      {
                                                                        diostream->outbuffer->Get(diostream->buffer, (int)size, 0);

                                                                        XDWORD bw = diostream->WriteDirect(diostream->buffer, size);
                                                                        if(bw) diostream->outbuffer->Extract(NULL, 0, bw);
                                                                      }
                                                                  }
                                                              }
                                                              break;
          case DIOESP32UARTFSMSTATE_DISCONNECTING           : break;
        }
    }
   else
    {
      if(diostream->GetEvent() < DIOESP32UART_LASTEVENT)
        {
          diostream->CheckTransition();

          switch(diostream->GetCurrentState())
            {
              case DIOESP32UARTFSMSTATE_NONE                : break;
              case DIOESP32UARTFSMSTATE_CONNECTED           : { DIOSTREAM_XEVENT xevent(diostream, DIOSTREAM_XEVENT_TYPE_CONNECTED);
                                                                xevent.SetDIOStream(diostream);
                                                                diostream->PostEvent(&xevent);

                                                                diostream->SetEvent(DIOESP32UARTFSMEVENT_WAITINGTOREAD);
                                                              }
                                                              break;
              case DIOESP32UARTFSMSTATE_WAITINGTOREAD       : break;
              case DIOESP32UARTFSMSTATE_DISCONNECTING       : { DIOSTREAM_XEVENT xevent(diostream, DIOSTREAM_XEVENT_TYPE_DISCONNECTED);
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
* @fn         void DIOESP32STREAMUART::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32STREAMUART::Clean()
{
  threadconnection = NULL;
  uartport         = -1;
}


#endif
