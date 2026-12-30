/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       XESP32Trace.cpp
* 
* @class      XESP32TRACE
* @brief      eXtended utils ESP32 timer class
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

#ifdef XTRACE_ACTIVE

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XESP32Trace.h"

#include <string.h>

#include "XESP32_HAL.h"

#include "XBase.h"
#include "XBuffer.h"
#include "XSleep.h"
#include "XTrace.h"

#include "XESP32DateTime.h"

#if defined(DIO_ACTIVE) && defined(DIO_STREAMUDP_ACTIVE)
#include "DIOIP.h"
#include "DIOESP32Network.h"
#endif


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XESP32TRACE::XESP32TRACE()
* @brief      Constructor of class
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
XESP32TRACE::XESP32TRACE()
{
  Clean();

  XTRACE::instance = this;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XESP32TRACE::~XESP32TRACE()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
XESP32TRACE::~XESP32TRACE()
{
  Clean();

  XTRACE::instance = NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XESP32TRACE::PrintSpecial(XTRACE_TARGET* target, XBYTE level, XCHAR* string)
* @brief      Print special
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  target : target to print the debug
* @param[in]  level : level of debug
* @param[in]  string : string with the line
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XESP32TRACE::PrintSpecial(XTRACE_TARGET* target, XBYTE level, XCHAR* string)
{
  static bool      reenter = false;

  if(uartport == XESP32TRACE_UARTPORT_NONE) return;

  if(reenter)
    {
      XBUFFER          xbufferpackettmp;
      XESP32DATETIME   xdatetime;

      SetTraceTextToXBuffer(0xFFFFFFFF, 0xFFFFFFFF, level, sequence, &xdatetime, string, xbufferpackettmp);      

      xbuffercache.Add(xbufferpackettmp);
    }
   else
    {
      reenter = true;

      if(xbuffercache.GetSize())
        {
          Send(xbuffercache);
          xbuffercache.Delete();
        }

      XBUFFER          xbufferpacket;
      XESP32DATETIME   xdatetime;

      SetTraceTextToXBuffer(0xFFFFFFFF, 0xFFFFFFFF, level, sequence, &xdatetime, string, xbufferpacket);
      Send(xbufferpacket);

      reenter = false;
    }
}


#if defined(DIO_ACTIVE) && defined(DIO_STREAMUDP_ACTIVE)

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XESP32TRACE::PrintNet(XTRACE_TARGET* target, XBYTE level, XCHAR* string)
* @brief      Print a trace line over UDP
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  target : target value.
* @param[in]  level : level value.
* @param[in]  string : string value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XESP32TRACE::PrintNet(XTRACE_TARGET* target, XBYTE level, XCHAR* string)
{
  static bool reenter = false;

  if(!target) return;
  if(reenter) return;

  int handle = (int)target->GetNETHandle();
  if(handle <= 0) return;

  reenter = true;

  if(!localIP) ObtainLocalIP();

  XBUFFER         xbufferpacket(false);
  XESP32DATETIME  xdatetime;

  xdatetime.Read();

  #ifdef XTRACE_NOINTERNET
  XDWORD publicIP = 0;
  #endif

  SetTraceTextToXBuffer(publicIP, localIP, level, sequence, &xdatetime, string, xbufferpacket);

  if(DIOESP32NETWORK::Socket_Send(handle, xbufferpacket.Get(), xbufferpacket.GetSize()) > 0) target->AddNSendings();

  reenter = false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32TRACE::GetHandleNet(XTRACE_TARGET* target)
* @brief      Open the UDP socket of a network trace target
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  target : target value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32TRACE::GetHandleNet(XTRACE_TARGET* target)
{
  if(!target)             return false;
  if(!target->GetIP()[0]) return false;

  DIOIP IP;
  bool  broadcast = (target->GetIP()[0] == '*');

  if(broadcast) IP.Set(255, 255, 255, 255);
   else         if(!IP.Set(target->GetIP())) return false;

  int handle = DIOESP32NETWORK::Socket_CreateUDP();
  if(handle < 0) return false;

  if(broadcast) DIOESP32NETWORK::Socket_SetBroadcast(handle);

  if(!DIOESP32NETWORK::Socket_Connect(handle, &IP, target->GetPort()))
    {
      DIOESP32NETWORK::Socket_Close(handle);
      return false;
    }

  target->SetNETHandle((XQWORD)handle);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32TRACE::CloseHandleNet(XTRACE_TARGET* target)
* @brief      Close the UDP socket of a network trace target
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  target : target value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32TRACE::CloseHandleNet(XTRACE_TARGET* target)
{
  if(!target) return false;

  int handle = (int)target->GetNETHandle();
  if(handle <= 0) return false;

  DIOESP32NETWORK::Socket_Close(handle);
  target->SetNETHandle(0);

  return true;
}


#endif


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int XESP32TRACE::GetUARTPort()
* @brief      Get UART port
* @ingroup    PLATFORM_ESP32
* 
* @return     int : UART port used for the trace; XESP32TRACE_UARTPORT_NONE if it is not set.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int XESP32TRACE::GetUARTPort()
{
  return uartport;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32TRACE::SetUARTPort(int uartport, int pintx, int pinrx, int baudrate)
* @brief      Set and configure the UART port used for the trace
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  uartport : UART port number.
* @param[in]  pintx : GPIO used for transmission.
* @param[in]  pinrx : GPIO used for reception.
* @param[in]  baudrate : Baud rate value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32TRACE::SetUARTPort(int uartport, int pintx, int pinrx, int baudrate)
{
  this->uartport = XESP32TRACE_UARTPORT_NONE;

  if((uartport < 0) || (uartport >= UART_NUM_MAX)) return false;

  uart_port_t   port = (uart_port_t)uartport;
  uart_config_t config;

  memset(&config, 0, sizeof(config));

  config.baud_rate  = baudrate;
  config.data_bits  = UART_DATA_8_BITS;
  config.parity     = UART_PARITY_DISABLE;
  config.stop_bits  = UART_STOP_BITS_1;
  config.flow_ctrl  = UART_HW_FLOWCTRL_DISABLE;
  config.source_clk = UART_SCLK_DEFAULT;

  if(!uart_is_driver_installed(port))
    {
      if(uart_driver_install(port, XESP32TRACE_UARTRXBUFFERSIZE, 0, 0, NULL, 0) != ESP_OK) return false;
    }

  if(uart_param_config(port, &config) != ESP_OK) return false;
  if(uart_set_pin(port, pintx, pinrx, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE) != ESP_OK) return false;

  this->uartport = uartport;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XESP32TRACE::Send(XBUFFER& xbuffer)
* @brief      Send a trace packet through the UART
* @note       INTERNAL
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  xbuffer : Packet to send.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XESP32TRACE::Send(XBUFFER& xbuffer)
{
  if(!xbuffer.GetSize()) return;

  uart_write_bytes((uart_port_t)uartport, xbuffer.Get(), xbuffer.GetSize());
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XESP32TRACE::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XESP32TRACE::Clean()
{
  uartport = XESP32TRACE_UARTPORT_NONE;
}


#endif

