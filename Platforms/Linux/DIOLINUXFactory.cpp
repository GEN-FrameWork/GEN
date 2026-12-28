/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOLINUXFactory.cpp
* 
* @class      DIOLINUXFACTORY
* @brief      LINUX Data Input/Output Factory class
* @ingroup    PLATFORM_LINUX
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


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOLINUXFactory.h"

#include "XFactoryMacros.h"
#include "XTrace.h"

#ifdef DIO_STREAMUART_ACTIVE
#include "DIOStreamUARTConfig.h"
#include "DIOLINUXStreamUARTLocalEnumDevices.h"
#include "DIOLINUXStreamUART.h"
#endif

#ifdef DIO_STREAMUSB_ACTIVE
#include "DIOStreamUSBConfig.h"
#include "DIOLINUXStreamUSBLocalEnumDevices.h"
#include "DIOLINUXStreamUSB.h"
#endif

#if defined(DIO_STREAMICMP_ACTIVE) || defined(DIO_STREAMUDP_ACTIVE) || defined(DIO_STREAMTCPIP_ACTIVE)
#include "DIOLINUXStreamIPLocalEnumDevices.h"
#endif

#ifdef DIO_STREAMICMP_ACTIVE
#include "DIOStreamICMPConfig.h"
#include "DIOLINUXStreamICMP.h"
#endif

#ifdef DIO_STREAMUDP_ACTIVE
#include "DIOStreamUDPConfig.h"
#include "DIOLINUXStreamUDP.h"
#endif

#ifdef DIO_STREAMTCPIP_ACTIVE
#include "DIOStreamTCPIPConfig.h"
#include "DIOLINUXStreamTCPIP.h"
#include "DIOLINUXStreamTCPIPServer.h"
#include "DIOStreamTLSConfig.h"
#include "DIOStreamTLS.h"
#endif

#if defined(DIO_STREAMBLUETOOTH_ACTIVE) || defined(DIO_STREAMBLUETOOTHLE_ACTIVE)
#include "DIOStreamBluetoothConfig.h"
#include "DIOLINUXStreamBluetooth.h"
#include "DIOLINUXStreamBluetoothLocalEnumDevices.h"
#endif

#ifdef DIO_STREAMBLUETOOTH_ACTIVE
#include "DIOLINUXStreamBluetoothRemoteEnumDevices.h"
#endif

#ifdef DIO_STREAMBLUETOOTHLE_ACTIVE
#include "DIOLINUXStreamBluetoothLERemoteEnumDevices.h"
#include "DIOStreamBluetoothLEConfig.h"
#include "DIOLINUXStreamBluetoothLE.h"
#endif

#ifdef DIO_STREAMTWIFI_ACTIVE
#include "DIOLINUXStreamWifiRemoteEnumDevices.h"
#endif

#ifdef DIO_WIFIMANAGERMODE_ACTIVE
#include "DIOLINUXWifiManagerMode.h"
#endif

#ifdef DIO_STREAMSPI_ACTIVE
#include "DIOStreamSPIConfig.h"
#include "DIOLINUXStreamSPI.h"
#ifdef DIO_STREAMMPSSESPI_ACTIVE
#include "DIOStreamSPIMPSSE.h"
#include "DIOMPSSE.h"
#endif
#endif

#ifdef DIO_STREAMI2C_ACTIVE
#include "DIOStreamI2CConfig.h"
#include "DIOLINUXStreamI2C.h"
#ifdef DIO_STREAMMPSSEI2C_ACTIVE
#include "DIOStreamI2CMPSSE.h"
#include "DIOMPSSE.h"
#endif
#endif

#ifdef DIO_PING_ACTIVE
#include "DIOLINUXPing.h"
#endif

#ifdef DIO_PCAP_ACTIVE
#include "DIOLINUXPCap.h"
#endif


#ifdef DIO_LEDNEOPIXELWS2812B_ACTIVE 

#include "DIOLedNeoPixelWS2812B.h"

  #ifdef HW_INTEL    
  #endif  

  #ifdef HW_RASPBERRYPI
  #include "DIOLINUXLedNeoPixelWS2812BRPi.h"
  #endif

  #if defined(HW_ARM) || defined(HW_ARM64)  
  #endif

#endif

#ifdef DIO_CAMERA_ACTIVE
#include "DIOCameraConfig.h"
#include "DIOLINUXCameraEnumDevices.h"
  #ifdef DIO_CAMERA_USB_ACTIVE
  #include "DIOLINUXCameraV4L2.h"
  #endif
  #ifdef DIO_CAMERA_RPI_ACTIVE
  #include "DIOLINUXCameraLibCamera.h"
  #endif
  #ifdef DIO_CAMERA_IP_ACTIVE
  #include "DIOCameraIP.h"
  #endif
#endif

#ifdef DIO_MIC_ACTIVE
#include "DIOMicConfig.h"
#include "DIOLINUXMicEnumDevices.h"
#include "DIOLINUXMic.h"
#endif

#ifdef DIO_NOTIFICATIONS_MANAGER_ACTIVE
#include "DIOLINUXNotificationsManager.h"
#endif


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


#ifdef ANYTYPEOFDIOSTREAMIO


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAMENUMDEVICES* DIOLINUXFACTORY::CreateStreamEnumDevices(DIOSTREAMENUMTYPE type)
* @brief      Create stream enum devices
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  type : type of enum to create
* 
* @return     DIOSTREAMENUMDEVICES* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMENUMDEVICES* DIOLINUXFACTORY::CreateStreamEnumDevices(DIOSTREAMENUMTYPE type)
{
  DIOSTREAMENUMDEVICES* _class = NULL;

  switch(type)
    {
      #ifdef DIO_STREAMUART_ACTIVE
      case DIOSTREAMENUMTYPE_UART_LOCAL           : _class = GEN_NEW DIOLINUXSTREAMUARTLOCALENUMDEVICES();                      break;
      #endif

      #ifdef DIO_STREAMUSB_ACTIVE
      case DIOSTREAMENUMTYPE_USB_LOCAL            : _class = GEN_NEW DIOLINUXSTREAMUSBLOCALENUMDEVICES();                       break;
      #endif

      #if defined(DIO_STREAMUDP_ACTIVE) || defined(DIO_STREAMTCPIP_ACTIVE)
      case DIOSTREAMENUMTYPE_IP_LOCAL             :  _class = GEN_NEW DIOLINUXSTREAMIPLOCALENUMDEVICES();                       break;
      #endif

      #if defined(DIO_STREAMBLUETOOTH_ACTIVE) || defined(DIO_STREAMBLUETOOTHLE_ACTIVE)
      case DIOSTREAMENUMTYPE_BLUETOOTH_LOCAL      :  _class = GEN_NEW DIOLINUXSTREAMBLUETOOTHLOCALENUMDEVICES();                break;
      #endif

      #if DIO_STREAMBLUETOOTH_ACTIVE
      case DIOSTREAMENUMTYPE_BLUETOOTH_REMOTE     :  _class = GEN_NEW DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES();               break;
      #endif

      #if DIO_STREAMBLUETOOTHLE_ACTIVE
      case DIOSTREAMENUMTYPE_BLUETOOTHLE_REMOTE   :  _class = GEN_NEW DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES();             break;
      #endif

      #ifdef DIO_STREAMTWIFI_ACTIVE
      case DIOSTREAMENUMTYPE_WIFI_REMOTE          :  _class = GEN_NEW DIOLINUXSTREAMWIFIREMOTEENUMDEVICES();                    break;
      #endif
                                        default   : break;
    }

  if(_class) _class->SetType(type);

  return _class;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXFACTORY::DeleteStreamEnumDevices(DIOSTREAMENUMDEVICES* enumdevices)
* @brief      Delete stream enum devices
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  enumdevices : enumdevices to delete
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXFACTORY::DeleteStreamEnumDevices(DIOSTREAMENUMDEVICES* enumdevices)
{
  if(!enumdevices)  return false;

  GEN_DELETE enumdevices;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAM* DIOLINUXFACTORY::CreateStreamIO(DIOSTREAMCONFIG* config)
* @brief      Create stream IO
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  config : Configuration object to use.
* 
* @return     DIOSTREAM* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAM* DIOLINUXFACTORY::CreateStreamIO(DIOSTREAMCONFIG* config)
{
  if(!config) 
    {
      return NULL;
    }

  DIOSTREAM* _class=NULL;


  if(!config->IsTLS())
    {
      switch(config->GetType())
        {
          case DIOSTREAMTYPE_UNKNOWN    : return NULL;

          #ifdef DIO_STREAMUART_ACTIVE
          case DIOSTREAMTYPE_UART       : _class = GEN_NEW DIOLINUXSTREAMUART();        
                                          break;
          #endif

          #ifdef DIO_STREAMUSB_ACTIVE
          case DIOSTREAMTYPE_USB        : _class = GEN_NEW DIOLINUXSTREAMUSB();         
                                          break;
          #endif

          #ifdef DIO_STREAMICMP_ACTIVE
          case DIOSTREAMTYPE_ICMP       : _class = GEN_NEW DIOLINUXSTREAMICMP();        
                                          break;
          #endif

          #ifdef DIO_STREAMUDP_ACTIVE
          case DIOSTREAMTYPE_UDP        : _class = GEN_NEW DIOLINUXSTREAMUDP();         
                                          break;
          #endif

          #ifdef DIO_STREAMTCPIP_ACTIVE
          case DIOSTREAMTYPE_TCPIP      : if(config->GetMode() == DIOSTREAMMODE_SERVERMULTISOCKET)
                                            {
                                              _class = GEN_NEW DIOLINUXSTREAMTCPIPSERVER();
                                            }                                      
                                           else
                                            {
                                              _class = GEN_NEW DIOLINUXSTREAMTCPIP();
                                            } 
                                          break;
          #endif

          #if (defined(DIO_STREAMBLUETOOTH_ACTIVE) || defined(DIO_STREAMBLUETOOTHLE_ACTIVE))
          case DIOSTREAMTYPE_BLUETOOTH  : _class = GEN_NEW DIOLINUXSTREAMBLUETOOTH();   break;
          #endif

          #ifdef DIO_STREAMBLUETOOTHLE_ACTIVE
          case DIOSTREAMTYPE_BLUETOOTHLE: _class = GEN_NEW DIOLINUXSTREAMBLUETOOTHLE(); break;
          #endif

          #ifdef DIO_STREAMSPI_ACTIVE
          case DIOSTREAMTYPE_SPI        : {
                                            #ifdef DIO_STREAMMPSSESPI_ACTIVE
                                            DIOSTREAMSPICONFIG* spicfg = (DIOSTREAMSPICONFIG*)config;
                                            if(DIOMPSSE::IsCableName(spicfg->GetLocalDeviceName())) _class = GEN_NEW DIOSTREAMSPIMPSSE();
                                             else
                                            #endif
                                              _class = GEN_NEW DIOLINUXSTREAMSPI();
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
                                              _class = GEN_NEW DIOLINUXSTREAMI2C();
                                          }
                                          break;
          #endif
                              default   : break;
        }
    }
   else
    {
      switch(config->GetType())
        {
          case DIOSTREAMTYPE_UNKNOWN    : return NULL;

          #if defined(DIO_STREAMTCPIP_ACTIVE) && defined(DIO_STREAMTLS_ACTIVE)
          case DIOSTREAMTYPE_TCPIP      : if(config->GetMode() == DIOSTREAMMODE_SERVERMULTISOCKET)
                                            {
                                              // Listener is plain TCP accept; each accepted client is wrapped as TLS in CreateStream().
                                              _class = GEN_NEW DIOLINUXSTREAMTCPIPSERVER();
                                            }                                      
                                           else
                                            {
                                              _class = GEN_NEW DIOSTREAMTLS<DIOLINUXSTREAMTCPIP>();
                                            } 
                                          break;
          #endif

                            default     : return NULL;
        }

    }


  if(_class)
    {
      _class->SetType   (config->GetType());
      _class->SetConfig (config);
    }

  return  _class;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXFACTORY::DeleteStreamIO(DIOSTREAM* diostream)
* @brief      Delete stream IO
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  diostream : diostream to delete
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXFACTORY::DeleteStreamIO(DIOSTREAM* diostream)
{
  if(!diostream) return false;

  delete(diostream);

  return true;
}


#endif


#ifdef DIO_WIFIMANAGERMODE_ACTIVE

CREATEFUNC(DIOLINUXFACTORY, DIOWIFIMANAGERMODE  , DIOLINUXWIFIMANAGERMODE    , CreateWifiManagerMode)
DELETEFUNC(DIOLINUXFACTORY, DIOWIFIMANAGERMODE  , DIOLINUXWIFIMANAGERMODE    , DeleteWifiManagerMode)

#endif


#ifdef DIO_PCAP_ACTIVE

CREATEFUNC(DIOLINUXFACTORY, DIOPCAP   , DIOLINUXPCAP    , CreatePCap)
DELETEFUNC(DIOLINUXFACTORY, DIOPCAP   , DIOLINUXPCAP    , DeletePCap)

#endif


#ifdef DIO_NOTIFICATIONS_MANAGER_ACTIVE

CREATEFUNC(DIOLINUXFACTORY, DIONOTIFICATIONSMANAGER, DIOLINUXNOTIFICATIONSMANAGER, CreateNotificationsManager)
DELETEFUNC(DIOLINUXFACTORY, DIONOTIFICATIONSMANAGER, DIOLINUXNOTIFICATIONSMANAGER, DeleteNotificationsManager)

#endif


#ifdef DIO_LEDNEOPIXELWS2812B_ACTIVE 

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOLEDNEOPIXELWS2812B* DIOLINUXFACTORY::CreateLedNeopixelWS2812B()
* @brief      Create led neopixel WS2812B
* @ingroup    PLATFORM_LINUX
* 
* @return     DIOLEDNEOPIXELWS2812B* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOLEDNEOPIXELWS2812B* DIOLINUXFACTORY::CreateLedNeopixelWS2812B()
{
  #ifdef HW_RASPBERRYPI
  DIOLINUXLEDNEOPIXELWS2812BRPI* ledneopixelws2812b = GEN_NEW DIOLINUXLEDNEOPIXELWS2812BRPI();
  return ledneopixelws2812b;
  #else
  DIOLEDNEOPIXELWS2812B* ledneopixelws2812b = GEN_NEW DIOLEDNEOPIXELWS2812B();
  return ledneopixelws2812b;
  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXFACTORY::DeleteLedNeopixelWS2812B(DIOLEDNEOPIXELWS2812B* ledneopixelws2812b)
* @brief      Delete led neopixel WS2812B
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  ledneopixelws2812b : Ledneopixelws2812b pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXFACTORY::DeleteLedNeopixelWS2812B(DIOLEDNEOPIXELWS2812B* ledneopixelws2812b)
{
  if(!ledneopixelws2812b) return false;

  GEN_DELETE ledneopixelws2812b;
  ledneopixelws2812b = NULL;

  return true;
}


#endif


#ifdef DIO_CAMERA_ACTIVE

/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOCAMERAENUMDEVICES* DIOLINUXFACTORY::CreateCameraEnumDevices()
* @brief      Create camera enum devices
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOCAMERAENUMDEVICES* DIOLINUXFACTORY::CreateCameraEnumDevices()
{
  return GEN_NEW DIOLINUXCAMERAENUMDEVICES();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOCAMERA* DIOLINUXFACTORY::CreateCamera(DIOCAMERACONFIG* config)
* @brief      Create camera (USB -> DIOLINUXCAMERAV4L2, RPI -> DIOLINUXCAMERALIBCAMERA, IP -> DIOCAMERAIP)
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOCAMERA* DIOLINUXFACTORY::CreateCamera(DIOCAMERACONFIG* config)
{
  if(!config) return NULL;

  DIOCAMERA* camera = NULL;

  switch(config->GetType())
    {
      case DIOCAMERA_TYPE_USB_WEB :
                                    #ifdef DIO_CAMERA_USB_ACTIVE
                                    camera = GEN_NEW DIOLINUXCAMERAV4L2();
                                    #endif
                                    break;

      case DIOCAMERA_TYPE_RPI     :
                                    #ifdef DIO_CAMERA_RPI_ACTIVE
                                    camera = GEN_NEW DIOLINUXCAMERALIBCAMERA();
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
* @fn         DIOMICENUMDEVICES* DIOLINUXFACTORY::CreateMicEnumDevices()
* @brief      Create mic enum devices
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOMICENUMDEVICES* DIOLINUXFACTORY::CreateMicEnumDevices()
{
  return GEN_NEW DIOLINUXMICENUMDEVICES();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOMIC* DIOLINUXFACTORY::CreateMic(DIOMICCONFIG* config)
* @brief      Create mic
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOMIC* DIOLINUXFACTORY::CreateMic(DIOMICCONFIG* config)
{
  DIOMIC* mic = GEN_NEW DIOLINUXMIC();
  if(mic)
    {
      if(config)
        {
          if(config->GetType() == DIOMIC_TYPE_UNKNOWN) config->SetType(DIOMIC_TYPE_LINUX);
          mic->SetConfig(config);
        }
    }

  return mic;
}

#endif

