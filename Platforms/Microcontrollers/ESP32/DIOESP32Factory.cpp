/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOESP32Factory.cpp
* 
* @class      DIOESP32FACTORY
* @brief      Data Input/Output ESP32 class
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

/*---- PRECOMPILATION CONTROL ----------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"

#ifdef DIO_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#ifdef DIO_STREAMUART_ACTIVE
#include "DIOStreamUARTConfig.h"
#include "DIOESP32StreamUART.h"
#endif

#ifdef DIO_STREAMUSB_ACTIVE
#include "DIOStreamUSBConfig.h"
#include "DIOESP32StreamUSB.h"
#endif

#ifdef DIO_STREAMSPI_ACTIVE
#include "DIOStreamSPIConfig.h"
#include "DIOESP32StreamSPI.h"
#endif

#ifdef DIO_STREAMI2C_ACTIVE
#include "DIOStreamI2CConfig.h"
#include "DIOESP32StreamI2C.h"
#endif


#ifdef DIO_LEDNEOPIXELWS2812B_ACTIVE 
#include "DIOESP32LedNeoPixelWS2812B.h"
#endif

#if defined(DIO_STREAMUDP_ACTIVE) || defined(DIO_STREAMTCPIP_ACTIVE) || defined(DIO_STREAMTWIFI_ACTIVE)
#include "DIOESP32StreamIPLocalEnumDevices.h"
#endif

#ifdef DIO_STREAMICMP_ACTIVE
#include "DIOESP32StreamICMP.h"
#endif

#ifdef DIO_STREAMUDP_ACTIVE
#include "DIOESP32StreamUDP.h"
#endif

#ifdef DIO_STREAMTCPIP_ACTIVE
#include "DIOESP32StreamTCPIP.h"
#include "DIOESP32StreamTCPIPServer.h"
#ifdef DIO_STREAMTLS_ACTIVE
#include "DIOStreamTLSConfig.h"
#include "DIOStreamTLS.h"
#endif
#endif

#ifdef DIO_STREAMTWIFI_ACTIVE
#include "DIOESP32StreamWifiRemoteEnumDevices.h"
#endif

#ifdef DIO_WIFIMANAGERMODE_ACTIVE
#include "DIOESP32WifiManagerMode.h"
#endif

#if defined(DIO_STREAMBLUETOOTH_ACTIVE) || defined(DIO_STREAMBLUETOOTHLE_ACTIVE)
#include "DIOESP32StreamBluetoothLocalEnumDevices.h"
#endif

#ifdef DIO_STREAMBLUETOOTH_ACTIVE
#include "DIOESP32StreamBluetooth.h"
#include "DIOESP32StreamBluetoothRemoteEnumDevices.h"
#endif

#ifdef DIO_STREAMBLUETOOTHLE_ACTIVE
#include "DIOESP32StreamBluetoothLE.h"
#include "DIOESP32StreamBluetoothLERemoteEnumDevices.h"
#endif

#include "DIOESP32Factory.h"

#include "XMemory_Control.h"

/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


#ifdef ANYTYPEOFDIOSTREAMIO

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAMENUMDEVICES* DIOESP32FACTORY::CreateStreamEnumDevices(DIOSTREAMENUMTYPE type)
* @brief      Create stream enum devices
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  type : type value.
* 
* @return     DIOSTREAMENUMDEVICES* : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMENUMDEVICES* DIOESP32FACTORY::CreateStreamEnumDevices(DIOSTREAMENUMTYPE type)
{
  DIOSTREAMENUMDEVICES* _class = NULL;

  switch(type)
    {
      #if defined(DIO_STREAMUDP_ACTIVE) || defined(DIO_STREAMTCPIP_ACTIVE) || defined(DIO_STREAMTWIFI_ACTIVE)
      case DIOSTREAMENUMTYPE_IP_LOCAL             : _class = GEN_NEW DIOESP32STREAMIPLOCALENUMDEVICES();            break;
      #endif

      #ifdef DIO_STREAMTWIFI_ACTIVE
      case DIOSTREAMENUMTYPE_WIFI_REMOTE          : _class = GEN_NEW DIOESP32STREAMWIFIREMOTEENUMDEVICES();         break;
      #endif

      #if defined(DIO_STREAMBLUETOOTH_ACTIVE) || defined(DIO_STREAMBLUETOOTHLE_ACTIVE)
      case DIOSTREAMENUMTYPE_BLUETOOTH_LOCAL      : _class = GEN_NEW DIOESP32STREAMBLUETOOTHLOCALENUMDEVICES();     break;
      #endif

      #ifdef DIO_STREAMBLUETOOTH_ACTIVE
      case DIOSTREAMENUMTYPE_BLUETOOTH_REMOTE     : _class = GEN_NEW DIOESP32STREAMBLUETOOTHREMOTEENUMDEVICES();    break;
      #endif

      #ifdef DIO_STREAMBLUETOOTHLE_ACTIVE
      case DIOSTREAMENUMTYPE_BLUETOOTHLE_REMOTE   : _class = GEN_NEW DIOESP32STREAMBLUETOOTHLEREMOTEENUMDEVICES();  break;
      #endif

                                        default   : break;
    }

  if(_class) _class->SetType(type);

  return _class;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32FACTORY::DeleteStreamEnumDevices(DIOSTREAMENUMDEVICES* enumdevices)
* @brief      Delete stream enum devices
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  enumdevices : enumdevices value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32FACTORY::DeleteStreamEnumDevices(DIOSTREAMENUMDEVICES* enumdevices)
{
  if(!enumdevices) return false;

  GEN_DELETE enumdevices;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAM* DIOESP32FACTORY::CreateStreamIO(DIOSTREAMCONFIG* config)
* @brief      Create stream IO
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  config : Configuration object to use.
* 
* @return     DIOSTREAM* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAM* DIOESP32FACTORY::CreateStreamIO(DIOSTREAMCONFIG* config)
{
  if(!config) return NULL;

  DIOSTREAM* _class = NULL;

  // A TLS request is mandatory and must never fall back to an unprotected stream.
  if(config->IsTLS())
    {
      #if defined(DIO_STREAMTCPIP_ACTIVE) && defined(DIO_STREAMTLS_ACTIVE)
      if(config->GetType() == DIOSTREAMTYPE_TCPIP)
        {
          // The listener accepts plain TCP and wraps each client in TLS.
          if(config->GetMode() == DIOSTREAMMODE_SERVERMULTISOCKET) _class = GEN_NEW DIOESP32STREAMTCPIPSERVER();
           else                                                    _class = GEN_NEW DIOSTREAMTLS<DIOESP32STREAMTCPIP>();
        }
      #endif

      if(_class)
        {
          _class->SetType(config->GetType());
          _class->SetConfig(config);
        }

      return _class;
    }

  switch(config->GetType())
    {
      case DIOSTREAMTYPE_UNKNOWN    :
                          default   : return NULL;

      #ifdef DIO_STREAMICMP_ACTIVE
      case DIOSTREAMTYPE_ICMP       : _class = GEN_NEW DIOESP32STREAMICMP();        break;
      #endif

      #ifdef DIO_STREAMUDP_ACTIVE
      case DIOSTREAMTYPE_UDP        : _class = GEN_NEW DIOESP32STREAMUDP();         break;
      #endif

      #ifdef DIO_STREAMTCPIP_ACTIVE
      case DIOSTREAMTYPE_TCPIP      : if(config->GetMode() == DIOSTREAMMODE_SERVERMULTISOCKET) _class = GEN_NEW DIOESP32STREAMTCPIPSERVER();
                                       else                                                    _class = GEN_NEW DIOESP32STREAMTCPIP();
                                      break;
      #endif

      #ifdef DIO_STREAMBLUETOOTH_ACTIVE
      case DIOSTREAMTYPE_BLUETOOTH  : _class = GEN_NEW DIOESP32STREAMBLUETOOTH();   break;
      #endif

      #ifdef DIO_STREAMBLUETOOTHLE_ACTIVE
      case DIOSTREAMTYPE_BLUETOOTHLE: _class = GEN_NEW DIOESP32STREAMBLUETOOTHLE(); break;
      #endif

      #ifdef DIO_STREAMUART_ACTIVE
      case DIOSTREAMTYPE_UART       : _class = GEN_NEW DIOESP32STREAMUART();        break;
      #endif

      #ifdef DIO_STREAMUSB_ACTIVE
      case DIOSTREAMTYPE_USB        : _class = GEN_NEW DIOESP32STREAMUSB();         break;
      #endif

      #ifdef DIO_STREAMSPI_ACTIVE
      case DIOSTREAMTYPE_SPI        : _class = GEN_NEW DIOESP32STREAMSPI();         break;
      #endif

      #ifdef DIO_STREAMI2C_ACTIVE
      case DIOSTREAMTYPE_I2C        : _class = GEN_NEW DIOESP32STREAMI2C();         break;
      #endif
    }

  if(_class)
    {
      _class->SetType(config->GetType());
      _class->SetConfig(config);
    }


  return _class;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32FACTORY::DeleteStreamIO(DIOSTREAM* diostream)
* @brief      Delete stream IO
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  diostream : Diostream pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32FACTORY::DeleteStreamIO(DIOSTREAM* diostream)
{
  if(!diostream) return false;
  GEN_DELETE diostream;

  return true;
}


#ifdef DIO_WIFIMANAGERMODE_ACTIVE

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOWIFIMANAGERMODE* DIOESP32FACTORY::CreateWifiManagerMode()
* @brief      Create Wi-Fi manager mode
* @ingroup    PLATFORM_ESP32
* 
* @return     DIOWIFIMANAGERMODE* : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOWIFIMANAGERMODE* DIOESP32FACTORY::CreateWifiManagerMode()
{
  return GEN_NEW DIOESP32WIFIMANAGERMODE();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32FACTORY::DeleteWifiManagerMode(DIOWIFIMANAGERMODE* wifimanagermode)
* @brief      Delete Wi-Fi manager mode
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  wifimanagermode : wifimanagermode value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32FACTORY::DeleteWifiManagerMode(DIOWIFIMANAGERMODE* wifimanagermode)
{
  if(!wifimanagermode) return false;

  GEN_DELETE wifimanagermode;

  return true;
}


#endif


#ifdef DIO_LEDNEOPIXELWS2812B_ACTIVE 

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOLEDNEOPIXELWS2812B* DIOESP32FACTORY::CreateLedNeopixelWS2812B()
* @brief      Create led neopixel WS2812B
* @ingroup    PLATFORM_ESP32
* 
* @return     DIOLEDNEOPIXELWS2812B* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOLEDNEOPIXELWS2812B* DIOESP32FACTORY::CreateLedNeopixelWS2812B()
{
  DIOESP32LEDNEOPIXELWS2812B* ledneopixelws2812b = GEN_NEW DIOESP32LEDNEOPIXELWS2812B();

  return ledneopixelws2812b;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32FACTORY::DeleteLedNeopixelWS2812B(DIOLEDNEOPIXELWS2812B* ledneopixelws2812b)
* @brief      Delete led neopixel WS2812B
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  ledneopixelws2812b : Ledneopixelws2812b pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32FACTORY::DeleteLedNeopixelWS2812B(DIOLEDNEOPIXELWS2812B* ledneopixelws2812b)
{
  if(!ledneopixelws2812b) return false;

  GEN_DELETE ledneopixelws2812b;
  ledneopixelws2812b = NULL;

  return true;
}


#endif


#endif

#endif
