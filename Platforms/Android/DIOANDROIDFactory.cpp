/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOANDROIDFactory.cpp
* 
* @class      DIOANDROIDFACTORY
* @brief      ANDROID Data Input/Output Factory class
* @ingroup    PLATFORM_ANDROID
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

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"


#ifdef DIO_ACTIVE


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOANDROIDFactory.h"

#include "XFactoryMacros.h"

#ifdef DIO_STREAMUART_ACTIVE
#include "DIOStreamUARTConfig.h"
#include "DIOANDROIDStreamUARTLocalEnumDevices.h"
#include "DIOANDROIDStreamUART.h"
#endif

#ifdef DIO_STREAMUSB_ACTIVE
#include "DIOStreamUSBConfig.h"
#include "DIOANDROIDStreamUSBLocalEnumDevices.h"
#include "DIOANDROIDStreamUSB.h"
#endif

#if defined(DIO_STREAMICMP_ACTIVE) || defined(DIO_STREAMUDP_ACTIVE) || defined(DIO_STREAMTCPIP_ACTIVE)
#include "DIOANDROIDStreamIPLocalEnumDevices.h"
#endif

#ifdef DIO_STREAMICMP_ACTIVE
#include "DIOStreamICMPConfig.h"
#include "DIOANDROIDStreamICMP.h"
#endif

#ifdef DIO_STREAMUDP_ACTIVE
#include "DIOStreamUDPConfig.h"
#include "DIOANDROIDStreamUDP.h"
#endif

#ifdef DIO_STREAMTCPIP_ACTIVE
#include "DIOStreamTCPIPConfig.h"
#include "DIOANDROIDStreamTCPIP.h"
#endif

#if defined(DIO_STREAMTCPIP_ACTIVE) && defined(DIO_STREAMTLS_ACTIVE)
#include "DIOStreamTLS.h"
#endif

#if defined(DIO_STREAMBLUETOOTH_ACTIVE) || defined(DIO_STREAMBLUETOOTHLE_ACTIVE)
#include "DIOStreamBluetoothConfig.h"
#endif

#ifdef DIO_STREAMBLUETOOTH_ACTIVE
#include "DIOANDROIDStreamBluetoothLocalEnumDevices.h"
#include "DIOANDROIDStreamBluetoothRemoteEnumDevices.h"
#include "DIOANDROIDStreamBluetooth.h"
#endif

#ifdef DIO_STREAMBLUETOOTHLE_ACTIVE
#include "DIOStreamBluetoothLEConfig.h"
#include "DIOANDROIDStreamBluetoothLERemoteEnumDevices.h"
#include "DIOANDROIDStreamBluetoothLE.h"
#endif

#ifdef DIO_STREAMTWIFI_ACTIVE
#include "DIOANDROIDStreamWifiRemoteEnumDevices.h"
#endif

#ifdef DIO_WIFIMANAGERMODE_ACTIVE
#include "DIOANDROIDWifiManagerMode.h"
#endif

#ifdef DIO_STREAMSPI_ACTIVE
#include "DIOStreamSPIConfig.h"
#include "DIOANDROIDStreamSPI.h"
#ifdef DIO_STREAMMPSSESPI_ACTIVE
#include "DIOStreamSPIMPSSE.h"
#include "DIOMPSSE.h"
#endif
#endif

#ifdef DIO_STREAMI2C_ACTIVE
#include "DIOStreamI2CConfig.h"
#include "DIOANDROIDStreamI2C.h"
#ifdef DIO_STREAMMPSSEI2C_ACTIVE
#include "DIOStreamI2CMPSSE.h"
#include "DIOMPSSE.h"
#endif
#endif

#ifdef DIO_PING_ACTIVE
#include "DIOANDROIDPing.h"
#endif

#ifdef DIO_PCAP_ACTIVE
#include "DIOANDROIDPCap.h"
#endif

#ifdef DIO_GPIO_ACTIVE
#include "DIOANDROIDGPIO.h"
#endif

#ifdef DIO_CAMERA_ACTIVE
#include "DIOCameraConfig.h"
#include "DIOANDROIDCameraEnumDevices.h"
  #ifdef DIO_CAMERA_ANDROID_ACTIVE
  #include "DIOANDROIDCamera.h"
  #endif
  #ifdef DIO_CAMERA_IP_ACTIVE
  #include "DIOCameraIP.h"
  #endif
#endif

#ifdef DIO_MIC_ACTIVE
#include "DIOMicConfig.h"
#include "DIOANDROIDMicEnumDevices.h"
  #ifdef DIO_MIC_ANDROID_ACTIVE
  #include "DIOANDROIDMic.h"
  #endif
#endif


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


#ifdef ANYTYPEOFDIOSTREAMIO
/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAMENUMDEVICES* DIOANDROIDFACTORY::CreateStreamEnumDevices(DIOSTREAMENUMTYPE type)
* @brief      Create stream enum devices
* @ingroup    PLATFORM_ANDROID
* 
* @param[in]  type : Type value.
* 
* @return     DIOSTREAMENUMDEVICES* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMENUMDEVICES* DIOANDROIDFACTORY::CreateStreamEnumDevices(DIOSTREAMENUMTYPE type)
{
  DIOSTREAMENUMDEVICES* _class = NULL;

  switch(type)
    {
      #ifdef DIO_STREAMUART_ACTIVE
      case DIOSTREAMENUMTYPE_UART_LOCAL         : _class = GEN_NEW DIOANDROIDSTREAMUARTLOCALENUMDEVICES();                break;
      #endif

      #ifdef DIO_STREAMUSB_ACTIVE
      case DIOSTREAMENUMTYPE_USB_LOCAL          : _class = GEN_NEW DIOANDROIDSTREAMUSBLOCALENUMDEVICES();                 break;
      #endif

      #if defined(DIO_STREAMUDP_ACTIVE) || defined(DIO_STREAMTCPIP_ACTIVE)
      case DIOSTREAMENUMTYPE_IP_LOCAL           : _class = GEN_NEW DIOANDROIDSTREAMIPLOCALENUMDEVICES();                  break;
      #endif

      #ifdef DIO_STREAMBLUETOOTH_ACTIVE
      case DIOSTREAMENUMTYPE_BLUETOOTH_LOCAL    : _class = GEN_NEW DIOANDROIDSTREAMBLUETOOTHLOCALENUMDEVICES();           break;
      case DIOSTREAMENUMTYPE_BLUETOOTH_REMOTE   : _class = GEN_NEW DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES();          break;
      #endif

      #ifdef DIO_STREAMBLUETOOTHLE_ACTIVE
      case DIOSTREAMENUMTYPE_BLUETOOTHLE_REMOTE : _class = GEN_NEW DIOANDROIDSTREAMBLUETOOTHLEREMOTEENUMDEVICES();         break;
      #endif

      #ifdef DIO_STREAMTWIFI_ACTIVE
      case DIOSTREAMENUMTYPE_WIFI_REMOTE        : _class = GEN_NEW DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES();               break;
      #endif
                                    default     : break;

    }

  if(_class)_class->SetType(type);

  return _class;
};


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDFACTORY::DeleteStreamEnumDevices(DIOSTREAMENUMDEVICES* enumdevices)
* @brief      Delete stream enum devices
* @ingroup    PLATFORM_ANDROID
* 
* @param[in]  enumdevices : Enumdevices pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDFACTORY::DeleteStreamEnumDevices(DIOSTREAMENUMDEVICES* enumdevices)
{
  if(!enumdevices)  return false;

  GEN_DELETE enumdevices;

  return true;
};


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAM* DIOANDROIDFACTORY::CreateStreamIO(DIOSTREAMCONFIG* config)
* @brief      Create stream IO
* @ingroup    PLATFORM_ANDROID
* 
* @param[in]  config : Configuration object to use.
* 
* @return     DIOSTREAM* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAM* DIOANDROIDFACTORY::CreateStreamIO(DIOSTREAMCONFIG* config)
{
  if(!config) return NULL;

  DIOSTREAM*_class = NULL;

  if(!config->IsTLS())
    {
      switch(config->GetType())
        {
          case DIOSTREAMTYPE_UNKNOWN    : return NULL;

          #ifdef DIO_STREAMUART_ACTIVE
          case DIOSTREAMTYPE_UART       : _class = GEN_NEW DIOANDROIDSTREAMUART();        break;
          #endif

          #ifdef DIO_STREAMUSB_ACTIVE
          case DIOSTREAMTYPE_USB        : _class = GEN_NEW DIOANDROIDSTREAMUSB();         break;
          #endif

          #ifdef DIO_STREAMICMP_ACTIVE
          case DIOSTREAMTYPE_ICMP       : _class = GEN_NEW DIOANDROIDSTREAMICMP();        break;
          #endif

          #ifdef DIO_STREAMUDP_ACTIVE
          case DIOSTREAMTYPE_UDP        : _class = GEN_NEW DIOANDROIDSTREAMUDP();         break;
          #endif

          #ifdef DIO_STREAMTCPIP_ACTIVE
          case DIOSTREAMTYPE_TCPIP      : _class = GEN_NEW DIOANDROIDSTREAMTCPIP();       break;
          #endif

          #ifdef DIO_STREAMBLUETOOTH_ACTIVE
          case DIOSTREAMTYPE_BLUETOOTH  : _class = GEN_NEW DIOANDROIDSTREAMBLUETOOTH();   break;
          #endif

          #ifdef DIO_STREAMBLUETOOTHLE_ACTIVE
          case DIOSTREAMTYPE_BLUETOOTHLE: _class = GEN_NEW DIOANDROIDSTREAMBLUETOOTHLE(); break;
          #endif

          #ifdef DIO_STREAMSPI_ACTIVE
          case DIOSTREAMTYPE_SPI        : {
                                            #ifdef DIO_STREAMMPSSESPI_ACTIVE
                                            DIOSTREAMSPICONFIG* spicfg = (DIOSTREAMSPICONFIG*)config;
                                            if(DIOMPSSE::IsCableName(spicfg->GetLocalDeviceName())) _class = GEN_NEW DIOSTREAMSPIMPSSE();
                                             else
                                            #endif
                                              _class = GEN_NEW DIOANDROIDSTREAMSPI();
                                          }
                                          break;
          #endif

          #ifdef DIO_STREAMI2C_ACTIVE
          case DIOSTREAMTYPE_I2C        : {
                                            #ifdef DIO_STREAMMPSSEI2C_ACTIVE
                                            DIOSTREAMI2CCONFIG* i2ccfg = (DIOSTREAMI2CCONFIG*)config;
                                            if(DIOMPSSE::IsCableName(i2ccfg->GetLocalDeviceName())) _class = GEN_NEW DIOSTREAMI2CMPSSE();
                                             else
                                            #endif
                                              _class = GEN_NEW DIOANDROIDSTREAMI2C();
                                          }
                                          break;
          #endif
                            default     : break;
        }
    }
   else
    {
      switch(config->GetType())
        {
          case DIOSTREAMTYPE_UNKNOWN    : return NULL;

          #if defined(DIO_STREAMTCPIP_ACTIVE) && defined(DIO_STREAMTLS_ACTIVE)
          case DIOSTREAMTYPE_TCPIP      : _class = GEN_NEW DIOSTREAMTLS<DIOANDROIDSTREAMTCPIP>();
                                          break;
          #endif

                            default     : return NULL;
        }
    }

  if(_class)
    {
      _class->SetType(config->GetType());
      _class->SetConfig(config);
    }

  return  _class;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDFACTORY::DeleteStreamIO(DIOSTREAM* diostream)
* @brief      Delete stream IO
* @ingroup    PLATFORM_ANDROID
* 
* @param[in]  diostream : Diostream pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDFACTORY::DeleteStreamIO(DIOSTREAM* diostream)
{
  if(!diostream) return false;
  GEN_DELETE diostream;
  return true;
}
#endif


#ifdef DIO_PING_ACTIVE
/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOPING* DIOANDROIDFACTORY::CreatePing()
* @brief      Create ping
* @ingroup    PLATFORM_ANDROID
* 
* @return     DIOPING* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOPING* DIOANDROIDFACTORY::CreatePing()
{
  DIOANDROIDPING* _class = GEN_NEW DIOANDROIDPING();

  return (DIOPING*)_class;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDFACTORY::DeletePing(DIOPING* ping)
* @brief      Delete ping
* @ingroup    PLATFORM_ANDROID
* 
* @param[in]  ping : Ping pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDFACTORY::DeletePing(DIOPING* ping)
{
  if(!ping) return false;

  DIOANDROIDPING* _ping = (DIOANDROIDPING*)ping;
  GEN_DELETE _ping;

  return true;

}
#endif


#ifdef DIO_PCAP_ACTIVE
/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOPCAP* DIOANDROIDFACTORY::CreatePCap()
* @brief      Create P cap
* @ingroup    PLATFORM_ANDROID
* 
* @return     DIOPCAP* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOPCAP* DIOANDROIDFACTORY::CreatePCap()
{
  DIOANDROIDPCAP* _class = GEN_NEW DIOANDROIDPCAP();

  return (DIOPCAP*)_class;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDFACTORY::DeletePCap(DIOPCAP* pcap)
* @brief      Delete P cap
* @ingroup    PLATFORM_ANDROID
* 
* @param[in]  pcap : Pcap pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDFACTORY::DeletePCap(DIOPCAP* pcap)
{
  if(!pcap) return false;

  DIOANDROIDPCAP* _pcap = (DIOANDROIDPCAP*)pcap;
  GEN_DELETE _pcap;

  return true;
}
#endif


#ifdef DIO_GPIO_ACTIVE
/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOGPIO* DIOANDROIDFACTORY::CreateGPIO()
* @brief      Create GPIO
* @ingroup    PLATFORM_ANDROID
* 
* @return     DIOGPIO* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOGPIO* DIOANDROIDFACTORY::CreateGPIO()
{
  DIOANDROIDGPIO* _class = GEN_NEW DIOANDROIDGPIO();

  return (DIOGPIO*)_class;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDFACTORY::DeleteGPIO(DIOGPIO* port)
* @brief      Delete GPIO
* @ingroup    PLATFORM_ANDROID
* 
* @param[in]  port : Port number to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDFACTORY::DeleteGPIO(DIOGPIO* port)
{
  if(!port) return false;

  DIOANDROIDGPIO* _port = (DIOANDROIDGPIO*)port;
  GEN_DELETE _port;

  return true;
}
#endif


#ifdef DIO_CAMERA_ACTIVE

/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOCAMERAENUMDEVICES* DIOANDROIDFACTORY::CreateCameraEnumDevices()
* @brief      Create camera enum devices
* @ingroup    PLATFORM_ANDROID
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOCAMERAENUMDEVICES* DIOANDROIDFACTORY::CreateCameraEnumDevices()
{
  return GEN_NEW DIOANDROIDCAMERAENUMDEVICES();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOCAMERA* DIOANDROIDFACTORY::CreateCamera(DIOCAMERACONFIG* config)
* @brief      Create camera
* @ingroup    PLATFORM_ANDROID
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOCAMERA* DIOANDROIDFACTORY::CreateCamera(DIOCAMERACONFIG* config)
{
  if(!config) return NULL;

  DIOCAMERA* camera = NULL;

  switch(config->GetType())
    {
      case DIOCAMERA_TYPE_ANDROID :
                                    #ifdef DIO_CAMERA_ANDROID_ACTIVE
                                    camera = GEN_NEW DIOANDROIDCAMERA();
                                    #endif
                                    break;

      case DIOCAMERA_TYPE_IP_MJPEG:
                                    #ifdef DIO_CAMERA_IP_ACTIVE
                                    camera = GEN_NEW DIOCAMERAIP();
                                    #endif
                                    break;

                          default : break;
    }

  if(camera) camera->SetConfig(config);
  return camera;
}

#endif


#ifdef DIO_MIC_ACTIVE

/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOMICENUMDEVICES* DIOANDROIDFACTORY::CreateMicEnumDevices()
* @brief      Create mic enum devices
* @ingroup    PLATFORM_ANDROID
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOMICENUMDEVICES* DIOANDROIDFACTORY::CreateMicEnumDevices()
{
  return GEN_NEW DIOANDROIDMICENUMDEVICES();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOMIC* DIOANDROIDFACTORY::CreateMic(DIOMICCONFIG* config)
* @brief      Create mic
* @ingroup    PLATFORM_ANDROID
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOMIC* DIOANDROIDFACTORY::CreateMic(DIOMICCONFIG* config)
{
  DIOMIC* mic = NULL;

  #ifdef DIO_MIC_ANDROID_ACTIVE
  mic = GEN_NEW DIOANDROIDMIC();
  #endif

  if(mic)
    {
      if(config)
        {
          if(config->GetType() == DIOMIC_TYPE_UNKNOWN) config->SetType(DIOMIC_TYPE_ANDROID);
          mic->SetConfig(config);
        }
    }

  return mic;
}

#endif


#ifdef DIO_WIFIMANAGERMODE_ACTIVE

CREATEFUNC(DIOANDROIDFACTORY, DIOWIFIMANAGERMODE  , DIOANDROIDWIFIMANAGERMODE    , CreateWifiManagerMode)
DELETEFUNC(DIOANDROIDFACTORY, DIOWIFIMANAGERMODE  , DIOANDROIDWIFIMANAGERMODE    , DeleteWifiManagerMode)

#endif


#endif

