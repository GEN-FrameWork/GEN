/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOESP32WifiManagerMode.cpp
* 
* @class      DIOESP32WIFIMANAGERMODE
* @brief      ESP32 Wi-Fi manager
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

#ifdef DIO_WIFIMANAGERMODE_ACTIVE

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOESP32WifiManagerMode.h"

#include <string.h>

#include "XSleep.h"

#include "DIOESP32Network.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32WIFIMANAGERMODE::DIOESP32WIFIMANAGERMODE()
* @brief      Constructor of class
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32WIFIMANAGERMODE::DIOESP32WIFIMANAGERMODE() : DIOWIFIMANAGERMODE()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32WIFIMANAGERMODE::~DIOESP32WIFIMANAGERMODE()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32WIFIMANAGERMODE::~DIOESP32WIFIMANAGERMODE()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32WIFIMANAGERMODE::SetMode_AP(XCHAR* SSID, XCHAR* password, bool serialize)
* @brief      Start the Wi-Fi access point
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  SSID : SSID value.
* @param[in]  password : password value.
* @param[in]  serialize : serialize value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32WIFIMANAGERMODE::SetMode_AP(XCHAR* SSID, XCHAR* password, bool serialize)
{
  if(!SSID) return false;

  return DIOESP32NETWORK::Wifi_StartAP(SSID, password, serialize);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32WIFIMANAGERMODE::SetMode_Client(XCHAR* SSID, XCHAR* password, bool serialize)
* @brief      Connect to a Wi-Fi access point
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  SSID : SSID value.
* @param[in]  password : password value.
* @param[in]  serialize : serialize value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32WIFIMANAGERMODE::SetMode_Client(XCHAR* SSID, XCHAR* password, bool serialize)
{
  if(!SSID) return false;

  return DIOESP32NETWORK::Wifi_ConnectClient(SSID, password, serialize);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32WIFIMANAGERMODE::IsDisconnected()
* @brief      Is the Wi-Fi disconnected
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32WIFIMANAGERMODE::IsDisconnected()
{
  return !DIOESP32NETWORK::Wifi_IsConnected();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32WIFIMANAGERMODE::Disconnect()
* @brief      Disconnect the Wi-Fi
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32WIFIMANAGERMODE::Disconnect()
{
  return DIOESP32NETWORK::Wifi_Disconnect();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32WIFIMANAGERMODE::APList_Reload()
* @brief      Reload the list of access points
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32WIFIMANAGERMODE::APList_Reload()
{
  nameAPs.DeleteContents();
  nameAPs.DeleteAll();

  if(!DIOESP32NETWORK::Wifi_ScanStart()) return false;

  int waited = 0;
  while(DIOESP32NETWORK::Wifi_IsScanning() && (waited < DIOESP32NETWORK_SCANTIMEOUT))
    {
      GEN_XSLEEP.MilliSeconds(10);
      waited += 10;
    }

  if(DIOESP32NETWORK::Wifi_IsScanning())
    {
      DIOESP32NETWORK::Wifi_ScanStop();
      DIOESP32NETWORK::Wifi_ScanEnd();
      return false;
    }

  DIOESP32NETWORK_AP ap;

  while(DIOESP32NETWORK::Wifi_ScanGetNext(ap))
    {
      XDWORD size = (XDWORD)strlen((char*)ap.SSID);
      if(!size) continue;

      XSTRING* name = GEN_NEW XSTRING();
      if(!name) break;

      name->ConvertFromUTF8(ap.SSID, size);
      nameAPs.Add(name);
    }

  DIOESP32NETWORK::Wifi_ScanEnd();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32WIFIMANAGERMODE::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32WIFIMANAGERMODE::Clean()
{
  
}


#endif
