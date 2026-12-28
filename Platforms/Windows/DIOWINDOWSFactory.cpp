/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOWINDOWSFactory.cpp
* 
* @class      DIOWINDOWSFACTORY
* @brief      WINDOWS Data Input/Output Factory class
* @ingroup    PLATFORM_WINDOWS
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

#if(_MSC_VER >= 1700) && defined(_USING_V110_SDK71_)
#else

  #include <string>
  #include <vector>
  #include <new>

  #include <atlpath.h>
  #include <Shlobj.h>
  #include <propkey.h>
  #include <wrl.h>

#endif

#include <winsock2.h>
#include <windows.h>

#include "DIOWINDOWSFactory.h"

#include "XFactoryMacros.h"

#ifdef DIO_STREAMUART_ACTIVE
#include "DIOStreamUARTConfig.h"
#include "DIOWINDOWSStreamUARTLocalEnumDevices.h"
#include "DIOWINDOWSStreamUART.h"
#endif

#ifdef DIO_STREAMUSB_ACTIVE
#include "DIOStreamUSBConfig.h"
#include "DIOWINDOWSStreamUSBLocalEnumDevices.h"
#include "DIOWINDOWSStreamUSB.h"
#endif

#if defined(DIO_STREAMUDP_ACTIVE) || defined(DIO_STREAMTCPIP_ACTIVE)
#include "DIOWINDOWSStreamIPLocalEnumDevices.h"
#endif

#ifdef DIO_STREAMICMP_ACTIVE
#include "DIOStreamICMPConfig.h"
#include "DIOWINDOWSStreamICMP.h"
#endif

#ifdef DIO_STREAMUDP_ACTIVE
#include "DIOStreamUDPConfig.h"
#include "DIOWINDOWSStreamUDP.h"
#endif

#ifdef DIO_STREAMTCPIP_ACTIVE
#include "DIOStreamTCPIPConfig.h"
#include "DIOWINDOWSStreamTCPIP.h"
#include "DIOWINDOWSStreamTCPIPServer.h"
#include "DIOStreamTLSConfig.h"
#include "DIOStreamTLS.h"
#endif

#if (defined(DIO_STREAMBLUETOOTH_ACTIVE) || defined(DIO_STREAMBLUETOOTHLE_ACTIVE))
#include "DIOStreamBluetoothConfig.h"
#include "DIOWINDOWSStreamBluetoothLocalEnumDevices.h"
#include "DIOWINDOWSStreamBluetooth.h"
#endif

#ifdef DIO_STREAMBLUETOOTH_ACTIVE
#include "DIOWINDOWSStreamBluetoothRemoteEnumDevices.h"
#endif

#ifdef DIO_STREAMBLUETOOTHLE_ACTIVE
#include "DIOWINDOWSStreamBluetoothLERemoteEnumDevices.h"
#include "DIOWINDOWSStreamBluetoothLE.h"
#endif

#ifdef DIO_STREAMTWIFI_ACTIVE
#include "DIOWINDOWSStreamWifiRemoteEnumDevices.h"
#endif

#ifdef DIO_WIFIMANAGERMODE_ACTIVE
#include "DIOWINDOWSWifiManagerMode.h"
#endif

#ifdef DIO_STREAMSPI_ACTIVE
#include "DIOStreamSPIConfig.h"
#include "DIOWINDOWSStreamSPI.h"
#ifdef DIO_STREAMMPSSESPI_ACTIVE
#include "DIOStreamSPIMPSSE.h"
#include "DIOMPSSE.h"
#endif
#endif

#ifdef DIO_STREAMI2C_ACTIVE
#include "DIOStreamI2CConfig.h"
#include "DIOWINDOWSStreamI2C.h"
#ifdef DIO_STREAMMPSSEI2C_ACTIVE
#include "DIOStreamI2CMPSSE.h"
#include "DIOMPSSE.h"
#endif
#endif

#ifdef DIO_PING_ACTIVE
#include "DIOWINDOWSPing.h"
#endif

#ifdef DIO_PCAP_ACTIVE
#include "DIOWINDOWSPCap.h"
#endif

#ifdef DIO_WINDOWSWFP_ACTIVE
#include "DIOWINDOWSWFP.h"
#endif

#include "DIOWINDOWSNotificationsManager.h"

#ifdef DIO_CAMERA_ACTIVE
#include "DIOCameraConfig.h"
#include "DIOWINDOWSCameraEnumDevices.h"
  #ifdef DIO_CAMERA_USB_ACTIVE
  #include "DIOWINDOWSCameraMF.h"
  #endif
  #ifdef DIO_CAMERA_IP_ACTIVE
  #include "DIOCameraIP.h"
  #endif
#endif

#ifdef DIO_MIC_ACTIVE
#include "DIOMicConfig.h"
#include "DIOWINDOWSMicEnumDevices.h"
#include "DIOWINDOWSMic.h"
#endif


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef ANYTYPEOFDIOSTREAMIO


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAMENUMDEVICES* DIOWINDOWSFACTORY::CreateStreamEnumDevices(DIOSTREAMENUMTYPE type)
* @brief      Create stream enum devices
* @ingroup    PLATFORM_WINDOWS
* 
* @param[in]  type : enum type to created
* 
* @return     DIOSTREAMENUMDEVICES* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMENUMDEVICES* DIOWINDOWSFACTORY::CreateStreamEnumDevices(DIOSTREAMENUMTYPE type)
{
  DIOSTREAMENUMDEVICES* _class = NULL;

  switch(type)
    {
      case DIOSTREAMENUMTYPE_UNKNOWN            : return NULL;

      #ifdef DIO_STREAMUART_ACTIVE
      case DIOSTREAMENUMTYPE_UART_LOCAL         : _class = GEN_NEW DIOWINDOWSSTREAMUARTLOCALENUMDEVICES();                break;
      #endif

      #ifdef DIO_STREAMUSB_ACTIVE
      case DIOSTREAMENUMTYPE_USB_LOCAL          : _class = GEN_NEW DIOWINDOWSSTREAMUSBLOCALENUMDEVICES();                 break;
      #endif

      #if defined(DIO_STREAMUDP_ACTIVE) || defined(DIO_STREAMTCPIP_ACTIVE)
      case DIOSTREAMENUMTYPE_IP_LOCAL           : _class = GEN_NEW DIOWINDOWSSTREAMIPLOCALENUMDEVICES();                  break;
      #endif

      #if defined(DIO_STREAMBLUETOOTH_ACTIVE) || defined(DIO_STREAMBLUETOOTHLE_ACTIVE)
      case DIOSTREAMENUMTYPE_BLUETOOTH_LOCAL    : _class = GEN_NEW DIOWINDOWSSTREAMBLUETOOTHLOCALENUMDEVICES();           break;
      #endif

      #ifdef DIO_STREAMBLUETOOTH_ACTIVE
      case DIOSTREAMENUMTYPE_BLUETOOTH_REMOTE   : _class = GEN_NEW DIOWINDOWSSTREAMBLUETOOTHREMOTEENUMDEVICES();          break;
      #endif

      #ifdef DIO_STREAMBLUETOOTHLE_ACTIVE
      case DIOSTREAMENUMTYPE_BLUETOOTHLE_REMOTE : _class = GEN_NEW DIOWINDOWSSTREAMBLUETOOTHLEREMOTEENUMDEVICES();        break;
      #endif

      #ifdef DIO_STREAMTWIFI_ACTIVE
      case DIOSTREAMENUMTYPE_WIFI_REMOTE        : _class = GEN_NEW DIOWINDOWSSTREAMWIFIREMOTEENUMDEVICES();               break;
      #endif

                                      default   : return NULL;
    }

  if(_class)_class->SetType(type);

  return _class;
};


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSFACTORY::DeleteStreamEnumDevices(DIOSTREAMENUMDEVICES* enumdevices)
* @brief      Delete stream enum devices
* @ingroup    PLATFORM_WINDOWS
* 
* @param[in]  enumdevices : enum to delete
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSFACTORY::DeleteStreamEnumDevices(DIOSTREAMENUMDEVICES* enumdevices)
{
  if(!enumdevices)  return false;

  GEN_DELETE enumdevices;

  return true;
};


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAM* DIOWINDOWSFACTORY::CreateStreamIO(DIOSTREAMCONFIG* config)
* @brief      Create stream IO
* @ingroup    PLATFORM_WINDOWS
* 
* @param[in]  config : Configuration object to use.
* 
* @return     DIOSTREAM* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAM* DIOWINDOWSFACTORY::CreateStreamIO(DIOSTREAMCONFIG* config)
{
  if(!config)
    {
       return NULL;
    }

  DIOSTREAM* _class = NULL;

  if(!config->IsTLS())
    {
      switch(config->GetType())
        {
          case DIOSTREAMTYPE_UNKNOWN    : return NULL;

          #ifdef DIO_STREAMUART_ACTIVE
          case DIOSTREAMTYPE_UART       : _class = GEN_NEW DIOWINDOWSSTREAMUART();        
                                          break;
          #endif

          #ifdef DIO_STREAMUSB_ACTIVE
          case DIOSTREAMTYPE_USB        : _class = GEN_NEW DIOWINDOWSSTREAMUSB();         
                                          break;
          #endif

          #ifdef DIO_STREAMICMP_ACTIVE
          case DIOSTREAMTYPE_ICMP       : _class = GEN_NEW DIOWINDOWSSTREAMICMP();        
                                          break;
          #endif

          #ifdef DIO_STREAMUDP_ACTIVE
          case DIOSTREAMTYPE_UDP        : _class = GEN_NEW DIOWINDOWSSTREAMUDP();         
                                          break;
          #endif

          #ifdef DIO_STREAMTCPIP_ACTIVE
          case DIOSTREAMTYPE_TCPIP      : if(config->GetMode() == DIOSTREAMMODE_SERVERMULTISOCKET)
                                            {
                                              _class = GEN_NEW DIOWINDOWSSTREAMTCPIPSERVER();
                                            }                                      
                                           else
                                            {
                                              _class = GEN_NEW DIOWINDOWSSTREAMTCPIP();
                                            } 
                                          break;
          #endif

          #if defined(DIO_STREAMBLUETOOTH_ACTIVE) || defined(DIO_STREAMBLUETOOTHLE_ACTIVE)
          case DIOSTREAMTYPE_BLUETOOTH  : _class = GEN_NEW DIOWINDOWSSTREAMBLUETOOTH();   
                                          break;
          #endif

          #ifdef DIO_STREAMBLUETOOTHLE_ACTIVE
          case DIOSTREAMTYPE_BLUETOOTHLE: _class = GEN_NEW DIOWINDOWSSTREAMBLUETOOTHLE();
                                          break;
          #endif

          #ifdef DIO_STREAMSPI_ACTIVE
          case DIOSTREAMTYPE_SPI        : {
                                            #ifdef DIO_STREAMMPSSESPI_ACTIVE
                                            DIOSTREAMSPICONFIG* spicfg = (DIOSTREAMSPICONFIG*)config;
                                            if(DIOMPSSE::IsCableName(spicfg->GetLocalDeviceName())) _class = GEN_NEW DIOSTREAMSPIMPSSE();
                                             else
                                            #endif
                                              _class = GEN_NEW DIOWINDOWSSTREAMSPI();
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
                                              _class = GEN_NEW DIOWINDOWSSTREAMI2C();
                                          }
                                          break;
          #endif

                            default     : return NULL;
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
                                              _class = GEN_NEW DIOWINDOWSSTREAMTCPIPSERVER();
                                            }                                      
                                           else
                                            {
                                              _class = GEN_NEW DIOSTREAMTLS<DIOWINDOWSSTREAMTCPIP>();
                                            } 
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

  return _class;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSFACTORY::DeleteStreamIO(DIOSTREAM* diostream)
* @brief      Delete stream IO
* @ingroup    PLATFORM_WINDOWS
* 
* @param[in]  diostream : stream IO to delete
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSFACTORY::DeleteStreamIO(DIOSTREAM* diostream)
{
  if(!diostream)  return false;

  GEN_DELETE diostream;

  return true;
}

#endif


#ifdef DIO_WIFIMANAGERMODE_ACTIVE

CREATEFUNC(DIOWINDOWSFACTORY, DIOWIFIMANAGERMODE  , DIOWINDOWSWIFIMANAGERMODE    , CreateWifiManagerMode)
DELETEFUNC(DIOWINDOWSFACTORY, DIOWIFIMANAGERMODE  , DIOWINDOWSWIFIMANAGERMODE    , DeleteWifiManagerMode)

#endif


#ifdef DIO_PCAP_ACTIVE

CREATEFUNC(DIOWINDOWSFACTORY, DIOPCAP   , DIOWINDOWSPCAP    , CreatePCap)
DELETEFUNC(DIOWINDOWSFACTORY, DIOPCAP   , DIOWINDOWSPCAP    , DeletePCap)

#endif


#ifdef DIO_WINDOWSWFP_ACTIVE

CREATEFUNC(DIOWINDOWSFACTORY, DIOWINDOWSWFP   , DIOWINDOWSWFP    , CreateWFP)
DELETEFUNC(DIOWINDOWSFACTORY, DIOWINDOWSWFP   , DIOWINDOWSWFP    , DeleteWFP)

#endif


CREATEFUNC(DIOWINDOWSFACTORY, DIONOTIFICATIONSMANAGER   , DIOWINDOWSNOTIFICATIONSMANAGER    , CreateNotificationsManager)
DELETEFUNC(DIOWINDOWSFACTORY, DIONOTIFICATIONSMANAGER   , DIOWINDOWSNOTIFICATIONSMANAGER    , DeleteNotificationsManager)


#ifdef DIO_CAMERA_ACTIVE

/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOCAMERAENUMDEVICES* DIOWINDOWSFACTORY::CreateCameraEnumDevices()
* @brief      Create camera enum devices
* @ingroup    PLATFORM_WINDOWS
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOCAMERAENUMDEVICES* DIOWINDOWSFACTORY::CreateCameraEnumDevices()
{
  return GEN_NEW DIOWINDOWSCAMERAENUMDEVICES();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOCAMERA* DIOWINDOWSFACTORY::CreateCamera(DIOCAMERACONFIG* config)
* @brief      Create camera (USB -> DIOWINDOWSCAMERAMF, IP -> DIOCAMERAIP)
* @ingroup    PLATFORM_WINDOWS
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOCAMERA* DIOWINDOWSFACTORY::CreateCamera(DIOCAMERACONFIG* config)
{
  if(!config) return NULL;

  DIOCAMERA* camera = NULL;

  switch(config->GetType())
    {
      case DIOCAMERA_TYPE_USB_WEB :
                                    #ifdef DIO_CAMERA_USB_ACTIVE
                                    camera = GEN_NEW DIOWINDOWSCAMERAMF();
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
* @fn         DIOMICENUMDEVICES* DIOWINDOWSFACTORY::CreateMicEnumDevices()
* @brief      Create mic enum devices
* @ingroup    PLATFORM_WINDOWS
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOMICENUMDEVICES* DIOWINDOWSFACTORY::CreateMicEnumDevices()
{
  return GEN_NEW DIOWINDOWSMICENUMDEVICES();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOMIC* DIOWINDOWSFACTORY::CreateMic(DIOMICCONFIG* config)
* @brief      Create mic
* @ingroup    PLATFORM_WINDOWS
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOMIC* DIOWINDOWSFACTORY::CreateMic(DIOMICCONFIG* config)
{
  DIOMIC* mic = GEN_NEW DIOWINDOWSMIC();
  if(mic)
    {
      if(config)
        {
          if(config->GetType() == DIOMIC_TYPE_UNKNOWN) config->SetType(DIOMIC_TYPE_WINDOWS);
          mic->SetConfig(config);
        }
    }

  return mic;
}

#endif


#endif

