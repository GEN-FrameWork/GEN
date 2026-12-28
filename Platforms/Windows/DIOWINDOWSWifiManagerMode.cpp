/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOWINDOWSWifiManagerMode.cpp
* 
* @class      DIOWINDOWSWIFIMANAGERMODE
* @brief      WINDOWS Data Input/Output Wifi Manager Mode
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



/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOWINDOWSWifiManagerMode.h"

#include <windows.h>

#include <wlanapi.h>
#include <Winbase.h>

#include "XFactory.h"
#include "XSleep.h"
#include "XTrace.h"
#include "XTimer.h"
#include "XBuffer.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"



/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOWINDOWSWIFIMANAGERMODE::DIOWINDOWSWIFIMANAGERMODE()
* @brief      Constructor of class
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOWINDOWSWIFIMANAGERMODE::DIOWINDOWSWIFIMANAGERMODE()    
{ 
  Clean();                            
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOWINDOWSWIFIMANAGERMODE::~DIOWINDOWSWIFIMANAGERMODE()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOWINDOWSWIFIMANAGERMODE::~DIOWINDOWSWIFIMANAGERMODE()    
{ 
  Clean();                            
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSWIFIMANAGERMODE::SetMode_AP(XCHAR* SSID, XCHAR* password, bool serialize)
* @brief      Set mode AP
* @ingroup    PLATFORM_WINDOWS
* 
* @param[in]  SSID : SSID pointer to use.
* @param[in]  password : Password text.
* @param[in]  serialize : Serialize value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSWIFIMANAGERMODE::SetMode_AP(XCHAR* SSID, XCHAR* password, bool serialize)
{
  HANDLE                    handleclient    = NULL;
  DWORD                     max_client      = 2;
  DWORD                     current_version = 0;
  DWORD                     result          = 0;
  WLAN_HOSTED_NETWORK_REASON              reason = wlan_hosted_network_reason_success;
  WLAN_HOSTED_NETWORK_CONNECTION_SETTINGS connectionssettings;
  XSTRING                   ssidstring;
  XBUFFER                   ssidutf8;
  bool                      status          = false;

  if(!SSID) return false;

  result = WlanOpenHandle(max_client, NULL, &current_version, &handleclient);
  if(result != ERROR_SUCCESS) return false;

  ssidstring = SSID;
  ssidstring.ConvertToUTF8(ssidutf8, false);

  memset(&connectionssettings, 0, sizeof(WLAN_HOSTED_NETWORK_CONNECTION_SETTINGS));
  connectionssettings.hostedNetworkSSID.uSSIDLength = ssidutf8.GetSize();
  if(connectionssettings.hostedNetworkSSID.uSSIDLength > 32) connectionssettings.hostedNetworkSSID.uSSIDLength = 32;
  if(ssidutf8.Get() && connectionssettings.hostedNetworkSSID.uSSIDLength) memcpy(connectionssettings.hostedNetworkSSID.ucSSID, ssidutf8.Get(), connectionssettings.hostedNetworkSSID.uSSIDLength);
  connectionssettings.dwMaxNumberOfPeers = 8;

  result = WlanHostedNetworkInitSettings(handleclient, NULL, NULL);
  if(result == ERROR_SUCCESS)
    {
      result = WlanHostedNetworkSetProperty(handleclient, wlan_hosted_network_opcode_connection_settings, sizeof(WLAN_HOSTED_NETWORK_CONNECTION_SETTINGS), &connectionssettings, NULL, NULL);
    }

  if((result == ERROR_SUCCESS) && password)
    {
      XSTRING passwordstring;
      XBUFFER passwordascii;
      DWORD   keylength;

      passwordstring = password;
      passwordstring.ConvertToASCII(passwordascii);
      keylength = passwordascii.GetSize();

      result = WlanHostedNetworkSetSecondaryKey(handleclient, keylength, passwordascii.Get(), TRUE, FALSE, NULL, NULL);
    }

  if(result == ERROR_SUCCESS)
    {
      result = WlanHostedNetworkStartUsing(handleclient, &reason, NULL);
      if(result == ERROR_SUCCESS) status = true;
    }

  WlanCloseHandle(handleclient, NULL);

  return status;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSWIFIMANAGERMODE::SetMode_Client(XCHAR* SSID, XCHAR* password, bool serialize)
* @brief      Set mode client
* @ingroup    PLATFORM_WINDOWS
* 
* @param[in]  SSID : SSID pointer to use.
* @param[in]  password : Password text.
* @param[in]  serialize : Serialize value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSWIFIMANAGERMODE::SetMode_Client(XCHAR* SSID, XCHAR* password, bool serialize)
{
  HANDLE                        handleclient      = NULL;
  DWORD                         max_client        = 2;
  DWORD                         current_version   = 0;  
  PWLAN_INTERFACE_INFO_LIST     interfacelist     = NULL;
  PWLAN_INTERFACE_INFO          interfaceinfo     = NULL;
  XSTRING                       profilename; 
  XSTRING                       ssidescaped;
  XSTRING                       passwordescaped;
  DWORD                         result            = 1;
  WLAN_REASON_CODE              wlanreason        = 0;
  bool                          connected         = false;

  if(!SSID)  return false;

  profilename     = SSID;
  ssidescaped     = SSID;
  passwordescaped = password;

  EscapeXML(profilename);
  EscapeXML(ssidescaped);
  EscapeXML(passwordescaped);

  result = WlanOpenHandle(max_client, NULL, &current_version, &handleclient);
  if(result != ERROR_SUCCESS) return false;

  result = WlanEnumInterfaces(handleclient, NULL, &interfacelist);
  if(result != ERROR_SUCCESS)
    {
      WlanCloseHandle(handleclient, NULL);
      return false;
    }

  for(int i = 0; i < (int) interfacelist->dwNumberOfItems; i++)
    {
      interfaceinfo = (WLAN_INTERFACE_INFO *) &interfacelist->InterfaceInfo[i];

      if(!InterfaceMatch(interfaceinfo->strInterfaceDescription)) continue;

      WLAN_CONNECTION_PARAMETERS  wlanconnparams; 
      XSTRING                     profile;

      if(password)
        {
          profile.Format(NL("<?xml version=\"1.0\" encoding=\"US-ASCII\"?>" "<WLANProfile xmlns=\"http://www.microsoft.com/networking/WLAN/profile/v1\">" "<name>%s</name>" "<SSIDConfig>" "<SSID>" "<name>%s</name>" "</SSID>" "</SSIDConfig>" "<connectionType>ESS</connectionType>" "<connectionMode>auto</connectionMode>" "<autoSwitch>false</autoSwitch>" "<MSM>" "<security>" "<authEncryption>" "<authentication>WPA2PSK</authentication>" "<encryption>AES</encryption>" "<useOneX>false</useOneX>" "</authEncryption>" "<sharedKey>" "<keyType>passPhrase</keyType>" "<protected>false</protected>" "<keyMaterial>%s</keyMaterial>" "</sharedKey>" "</security>" "</MSM>" "</WLANProfile>"), profilename.Get(), ssidescaped.Get(), passwordescaped.Get());
        }
        else 
        {              
          profile.Format(NL("<?xml version=\"1.0\" encoding=\"US-ASCII\"?>" "<WLANProfile xmlns=\"http://www.microsoft.com/networking/WLAN/profile/v1\">" "<name>%s</name>" "<SSIDConfig>" "<SSID>" "<name>%s</name>" "</SSID>" "</SSIDConfig>" "<connectionType>ESS</connectionType>" "<connectionMode>auto</connectionMode>" "<autoSwitch>false</autoSwitch>" "<MSM>" "<security>" "<authEncryption>" "<authentication>open</authentication>" "<encryption>none</encryption>" "<useOneX>false</useOneX>" "</authEncryption>" "</security>" "</MSM>" "</WLANProfile>"), profilename.Get(), ssidescaped.Get());
        }

      memset(&wlanconnparams, 0, sizeof(WLAN_CONNECTION_PARAMETERS));

      if(serialize)
        {
          result = WlanSetProfile(handleclient, &interfaceinfo->InterfaceGuid, 0, profile.Get(), NULL, TRUE, NULL, &wlanreason);
          if(result != ERROR_SUCCESS) continue;

          wlanconnparams.wlanConnectionMode = wlan_connection_mode_profile;
          wlanconnparams.strProfile         = profilename.Get();
        }
       else
        {
          wlanconnparams.wlanConnectionMode = wlan_connection_mode_temporary_profile;
          wlanconnparams.strProfile         = profile.Get();
        }

      wlanconnparams.pDot11Ssid        = NULL;
      wlanconnparams.dot11BssType      = dot11_BSS_type_infrastructure;
      wlanconnparams.pDesiredBssidList = NULL;
      wlanconnparams.dwFlags           = 0;

      result = WlanConnect(handleclient, &interfaceinfo->InterfaceGuid, &wlanconnparams, NULL);                  
      if(result == ERROR_SUCCESS) break;
    }

  if(interfacelist)
    {
      WlanFreeMemory(interfacelist);
      interfacelist = NULL;
    }

  WlanCloseHandle(handleclient, NULL);

  if(result == ERROR_SUCCESS) 
    {
      XTIMER* xtimer = GEN_XFACTORY.CreateTimer();
      if(xtimer)
        {       
          while(!IsConnected())
            {
              if(xtimer->GetMeasureSeconds() > 10) 
                {
                  result = ERROR_ACCESS_DENIED;
                  break;
                }

              GEN_XSLEEP.MilliSeconds(100);              
            }

          GEN_XFACTORY.DeleteTimer(xtimer);
        }      
    }

  connected = (result == ERROR_SUCCESS) && IsConnected();

  return connected;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSWIFIMANAGERMODE::IsDisconnected()
* @brief      Is disconnected
* @ingroup    PLATFORM_WINDOWS
* 
* @return     bool : true if the condition is met; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSWIFIMANAGERMODE::IsDisconnected()
{
  return !IsConnected();
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSWIFIMANAGERMODE::Disconnect()
* @brief      Disconnect
* @ingroup    PLATFORM_WINDOWS
* 
* @return     bool : true if the condition is met; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSWIFIMANAGERMODE::Disconnect()
{
  HANDLE                        handleclient      = NULL;
  DWORD                         max_client        = 2;
  DWORD                         current_version   = 0;
  PWLAN_INTERFACE_INFO_LIST     interfacelist     = NULL;
  PWLAN_INTERFACE_INFO          interfaceinfo     = NULL;
  DWORD                         result            = 1;

  result = WlanOpenHandle(max_client, NULL, &current_version, &handleclient);
  if(result != ERROR_SUCCESS) return false;

  result = WlanEnumInterfaces(handleclient, NULL, &interfacelist);
  if(result != ERROR_SUCCESS)
    {
      WlanCloseHandle(handleclient, NULL);
      return false;
    }

  for(int i = 0; i < (int) interfacelist->dwNumberOfItems; i++)
    {
      interfaceinfo = (WLAN_INTERFACE_INFO *) &interfacelist->InterfaceInfo[i];

      if(!InterfaceMatch(interfaceinfo->strInterfaceDescription)) continue;

      result = WlanDisconnect(handleclient, &interfaceinfo->InterfaceGuid, NULL);
      if(result == ERROR_SUCCESS) break;
    } 

  if(interfacelist)
    {
      WlanFreeMemory(interfacelist);
      interfacelist = NULL;
    }

  WlanCloseHandle(handleclient, NULL);

  return (result==ERROR_SUCCESS)?true:false;
}  



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSWIFIMANAGERMODE::APList_Reload()
* @brief      AP list reload
* @ingroup    PLATFORM_WINDOWS
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSWIFIMANAGERMODE::APList_Reload()
{
  HANDLE                        handleclient      = NULL;
  DWORD                         max_client        = 2;
  DWORD                         current_version   = 0;
  DWORD                         result            = 0;
  PWLAN_INTERFACE_INFO_LIST     interfacelist     = NULL;
  PWLAN_INTERFACE_INFO          interfaceinfo     = NULL;
  PWLAN_AVAILABLE_NETWORK_LIST  networklist       = NULL;
  bool                          status            = false;

  nameAPs.DeleteContents();
  nameAPs.DeleteAll();

  result = WlanOpenHandle(max_client, NULL, &current_version, &handleclient);
  if(result != ERROR_SUCCESS) return false;

  result = WlanEnumInterfaces(handleclient, NULL, &interfacelist);
  if(result != ERROR_SUCCESS)
    {
      WlanCloseHandle(handleclient, NULL);
      return false;
    }

  for(int i = 0; i < (int) interfacelist->dwNumberOfItems; i++)
    {
      interfaceinfo = (WLAN_INTERFACE_INFO *) &interfacelist->InterfaceInfo[i];

      if(!InterfaceMatch(interfaceinfo->strInterfaceDescription)) continue;

      if(networklist)
        {
          WlanFreeMemory(networklist);
          networklist = NULL;
        }

      result = WlanGetAvailableNetworkList(handleclient, &interfaceinfo->InterfaceGuid, 0, NULL, &networklist);
      if(result != ERROR_SUCCESS) continue;

      for(XDWORD n=0; n<networklist->dwNumberOfItems; n++)
        {
          XSTRING* name = GEN_NEW XSTRING();
          XBUFFER  ssidbuffer;

          if(!name) continue;

          if(networklist->Network[n].dot11Ssid.uSSIDLength)
            {
              ssidbuffer.Add((XBYTE*)networklist->Network[n].dot11Ssid.ucSSID, networklist->Network[n].dot11Ssid.uSSIDLength);
              name->ConvertFromUTF8(ssidbuffer);
            }

          nameAPs.Add(name);
        }

      status = true;
    }

  if(networklist)
    {
      WlanFreeMemory(networklist);
      networklist = NULL;
    }

  if(interfacelist)
    {
      WlanFreeMemory(interfacelist);
      interfacelist = NULL;
    }

  WlanCloseHandle(handleclient, NULL);

  return status;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSWIFIMANAGERMODE::IsConnected()
* @brief      Is connected
* @ingroup    PLATFORM_WINDOWS
* 
* @return     bool : true if the condition is met; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSWIFIMANAGERMODE::IsConnected()
{
  HANDLE                        handleclient      = NULL;
  DWORD                         max_client        = 2;
  DWORD                         current_version   = 0;
  DWORD                         result            = 0;
  PWLAN_INTERFACE_INFO_LIST     interfacelist     = NULL;
  PWLAN_INTERFACE_INFO          interfacelinfo    = NULL;
  bool                          status            = false;

  result = WlanOpenHandle(max_client, NULL, &current_version, &handleclient);
  if(result != ERROR_SUCCESS) return false;

  result = WlanEnumInterfaces(handleclient, NULL, &interfacelist);
  if(result != ERROR_SUCCESS)
    {
      WlanCloseHandle(handleclient, NULL);
      return false;
    }

  for(int i = 0; i < (int)interfacelist->dwNumberOfItems; i++)
    {
      interfacelinfo = (WLAN_INTERFACE_INFO *) &interfacelist->InterfaceInfo[i];

      if(!InterfaceMatch(interfacelinfo->strInterfaceDescription)) continue;

      if(interfacelinfo->isState == wlan_interface_state_connected)
        {
          status = true;
          break;
        }      
    }

  if(interfacelist)
    {
      WlanFreeMemory(interfacelist);
      interfacelist = NULL;
    }

  WlanCloseHandle(handleclient, NULL);

  return status;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSWIFIMANAGERMODE::EscapeXML(XSTRING& text)
* @brief      Escape XML
* @ingroup    PLATFORM_WINDOWS
* 
* @param[in]  text : Text value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSWIFIMANAGERMODE::EscapeXML(XSTRING& text)
{
  text.Replace(NL("&"), NL("&amp;"));
  text.Replace(NL("<"), NL("&lt;"));
  text.Replace(NL(">"), NL("&gt;"));
  text.Replace(NL("\""), NL("&quot;"));

  return true;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSWIFIMANAGERMODE::InterfaceMatch(XCHAR* description)
* @brief      Interface match
* @ingroup    PLATFORM_WINDOWS
* 
* @param[in]  description : Description text.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSWIFIMANAGERMODE::InterfaceMatch(XCHAR* description)
{
  if(netinterface.IsEmpty()) return true;
  if(!description)           return false;

  if(!netinterface.Compare(description, true)) return true;

  XSTRING descriptionstring;

  descriptionstring = description;
  if(descriptionstring.Find(netinterface.Get(), true) != XSTRING_NOTFOUND) return true;

  return false;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOWINDOWSWIFIMANAGERMODE::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOWINDOWSWIFIMANAGERMODE::Clean()
{

}
