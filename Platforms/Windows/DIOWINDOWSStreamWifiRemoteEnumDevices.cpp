/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOWINDOWSStreamWifiRemoteEnumDevices.cpp
* 
* @class      DIOWINDOWSSTREAMWIFIREMOTEENUMDEVICES
* @brief      WINDOWS Data Input/Output Stream Wi-Fi remote Enum Devices class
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


#if defined(DIO_ACTIVE) && defined(DIO_STREAMTWIFI_ACTIVE)


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOWINDOWSStreamWifiRemoteEnumDevices.h"

#include <stdio.h>
#include <stdlib.h>

#include "XFactory.h"
#include "XTrace.h"
#include "XFileXML.h"
#include "XBuffer.h"

#include "DIOStream.h"
#include "DIOStreamDeviceWifi.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"



/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


void    WLanCallback      (WLAN_NOTIFICATION_DATA *scannotificationdata, PVOID context);



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOWINDOWSSTREAMWIFIREMOTEENUMDEVICES::DIOWINDOWSSTREAMWIFIREMOTEENUMDEVICES() : DIOSTREAMWIFIREMOTEENUMDEVICES()
* @brief      Constructor of class
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOWINDOWSSTREAMWIFIREMOTEENUMDEVICES::DIOWINDOWSSTREAMWIFIREMOTEENUMDEVICES() : DIOSTREAMWIFIREMOTEENUMDEVICES()
{
  Clean();
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOWINDOWSSTREAMWIFIREMOTEENUMDEVICES::~DIOWINDOWSSTREAMWIFIREMOTEENUMDEVICES()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOWINDOWSSTREAMWIFIREMOTEENUMDEVICES::~DIOWINDOWSSTREAMWIFIREMOTEENUMDEVICES()
{
  StopSearch(true);

  Clean();
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSSTREAMWIFIREMOTEENUMDEVICES::Search()
* @brief      Search
* @ingroup    PLATFORM_WINDOWS
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSSTREAMWIFIREMOTEENUMDEVICES::Search()
{
  HANDLE                        handleclient      = NULL;
  DWORD                         max_client        = 2;
  DWORD                         current_version   = 0;
  DWORD                         result            = 0;
  PWLAN_INTERFACE_INFO_LIST     interfacelist     = NULL;
  PWLAN_INTERFACE_INFO          interfacelinfo    = NULL;
  PWLAN_BSS_LIST                bsslist           = NULL;
  PWLAN_BSS_ENTRY               bssentry          = NULL;
  PWLAN_AVAILABLE_NETWORK_LIST  networklist       = NULL;
  bool                          status            = false;

  DelAllDevices();

  issearching = true;

  result = WlanOpenHandle(max_client, NULL, &current_version, &handleclient);
  if(result != ERROR_SUCCESS)
    {
      issearching = false;
      return false;
    }

  result = WlanEnumInterfaces(handleclient, NULL, &interfacelist);
  if(result != ERROR_SUCCESS)
    {
      WlanCloseHandle(handleclient, NULL);
      issearching = false;
      return false;
    }

  for(int i = 0; i < (int)interfacelist->dwNumberOfItems; i++)
    {
      WLAN_CALLBACK_INFO callbackinfo;

      interfacelinfo = (WLAN_INTERFACE_INFO *) &interfacelist->InterfaceInfo[i];

      result = WlanScan(handleclient, &interfacelinfo->InterfaceGuid, NULL, NULL, NULL);
      if(result != ERROR_SUCCESS) continue;

      memset(&callbackinfo, 0, sizeof(WLAN_CALLBACK_INFO));

      callbackinfo.interfaceGUID = interfacelist->InterfaceInfo[i].InterfaceGuid;
      callbackinfo.scanevent     = CreateEvent(NULL, FALSE, FALSE, NULL);

      WlanRegisterNotification(handleclient, WLAN_NOTIFICATION_SOURCE_ALL, TRUE, (WLAN_NOTIFICATION_CALLBACK)WLanCallback, (PVOID)&callbackinfo, NULL, NULL);

      WaitForSingleObject(callbackinfo.scanevent, 20000);

      WlanRegisterNotification(handleclient, WLAN_NOTIFICATION_SOURCE_NONE, TRUE, NULL, NULL, NULL, NULL);

      if(callbackinfo.scanevent)
        {
          CloseHandle(callbackinfo.scanevent);
          callbackinfo.scanevent = NULL;
        }

      if(bsslist)
        {
          WlanFreeMemory(bsslist);
          bsslist = NULL;
        }

      result = WlanGetNetworkBssList(handleclient, &interfacelinfo->InterfaceGuid, NULL, dot11_BSS_type_any, TRUE, NULL, &bsslist);
      if(result != ERROR_SUCCESS) continue;

      if(networklist)
        {
          WlanFreeMemory(networklist);
          networklist = NULL;
        }

      WlanGetAvailableNetworkList(handleclient, &interfacelinfo->InterfaceGuid, 0, NULL, &networklist);

      for(XDWORD j = 0; j<bsslist->dwNumberOfItems; j++)
        {
          bssentry = (WLAN_BSS_ENTRY*)&bsslist->wlanBssEntries[j];
          if(!bssentry) continue;

          DIOSTREAMDEVICEWIFI* wifidevice = GEN_NEW DIOSTREAMDEVICEWIFI();
          if(!wifidevice) continue;

          XSTRING name;
          XBUFFER ssidbuffer;
          bool    hassecurity = false;

          if(bsslist->wlanBssEntries[j].dot11Ssid.uSSIDLength)
            {
              ssidbuffer.Add((XBYTE*)bsslist->wlanBssEntries[j].dot11Ssid.ucSSID, bsslist->wlanBssEntries[j].dot11Ssid.uSSIDLength);
              name.ConvertFromUTF8(ssidbuffer);
            }

          if(networklist)
            {
              for(XDWORD n=0; n<networklist->dwNumberOfItems; n++)
                {
                  if(networklist->Network[n].dot11Ssid.uSSIDLength != bsslist->wlanBssEntries[j].dot11Ssid.uSSIDLength) continue;
                  if(memcmp(networklist->Network[n].dot11Ssid.ucSSID, bsslist->wlanBssEntries[j].dot11Ssid.ucSSID, bsslist->wlanBssEntries[j].dot11Ssid.uSSIDLength)) continue;

                  hassecurity = networklist->Network[n].bSecurityEnabled ? true : false;
                  break;
                }
            }

          wifidevice->SetIndex((int)devices.GetSize());
          wifidevice->GetName()->Set(name);
          wifidevice->GetMAC()->Set((XBYTE*)bsslist->wlanBssEntries[j].dot11Bssid);
          wifidevice->SetHasSecurity(hassecurity);
          wifidevice->SetTransmisionPower((int)bsslist->wlanBssEntries[j].lRssi);

          AddDevice(wifidevice);
        }

      status = true;
    }

  if(bsslist)
    {
      WlanFreeMemory(bsslist);
      bsslist = NULL;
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

  if(handleclient)
    {
      WlanCloseHandle(handleclient, NULL);
      handleclient = NULL;
    }

  issearching = false;

  return status;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSSTREAMWIFIREMOTEENUMDEVICES::SetAllConnectionInAutomaticMode(bool automaticmodeactive)
* @brief      Set all connection in automatic mode
* @ingroup    PLATFORM_WINDOWS
* 
* @param[in]  automaticmodeactive : Automaticmodeactive value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSSTREAMWIFIREMOTEENUMDEVICES::SetAllConnectionInAutomaticMode(bool automaticmodeactive)
{
  HANDLE                        handleclient      = NULL;
  DWORD                         max_client        = 2;
  DWORD                         current_version   = 0;
  DWORD                         result            = 0;
  PWLAN_INTERFACE_INFO_LIST     interfacelist     = NULL;
  PWLAN_INTERFACE_INFO          interfacelinfo    = NULL;
  PWLAN_PROFILE_INFO_LIST       profilelist       = NULL;
  PWLAN_PROFILE_INFO            profileinfo       = NULL;
  bool                          status            = true;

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
      interfacelinfo = (WLAN_INTERFACE_INFO *) &interfacelist->InterfaceInfo[i];

      if(profilelist)
        {
          WlanFreeMemory(profilelist);
          profilelist = NULL;
        }

      result = WlanGetProfileList(handleclient, &interfacelinfo->InterfaceGuid, NULL, &profilelist);
      if(result != ERROR_SUCCESS) continue;

      for(XDWORD j=0; j<profilelist->dwNumberOfItems; j++)
        {
          XFILEXML          filexml;
          XSTRING           profileXML;
          LPWSTR            originalprofileXML = NULL;
          DWORD             flags              = 0;
          DWORD             grantedaccess      = 0;
          WLAN_REASON_CODE  wlanreason         = 0;
          int               index              = 0;
          XSTRING           nameelement;

          profileinfo = (WLAN_PROFILE_INFO*)&profilelist->ProfileInfo[j];

          result = WlanGetProfile(handleclient, &interfacelinfo->InterfaceGuid, profileinfo->strProfileName, NULL, &originalprofileXML, &flags, &grantedaccess);
          if((result != ERROR_SUCCESS) || (!originalprofileXML))
            {
              status = false;
              continue;
            }

          profileXML = originalprofileXML;

          filexml.AddLine(profileXML);
          filexml.DecodeAllLines();

          nameelement = NL("connectionMode");
          XFILEXMLELEMENT* element = filexml.SearchElement(nameelement, index, NULL);
          if(element) element->SetValue(automaticmodeactive?NL("auto"):NL("manual"));

          filexml.EncodeAllLines(false);
          profileXML.Empty();
          filexml.GetAllInOneLine(profileXML);

          result = WlanSetProfile(handleclient, &interfacelinfo->InterfaceGuid, 0, profileXML.Get(), NULL, TRUE, NULL, &wlanreason);
          if(result != ERROR_SUCCESS) status = false;

          WlanFreeMemory(originalprofileXML);
          originalprofileXML = NULL;
        }
    }

  if(profilelist)
    {
      WlanFreeMemory(profilelist);
      profilelist = NULL;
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
* @fn         bool DIOWINDOWSSTREAMWIFIREMOTEENUMDEVICES::SetAllConnectionStatus(bool activate)
* @brief      Set all connection status
* @ingroup    PLATFORM_WINDOWS
* 
* @param[in]  activate : Activate value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSSTREAMWIFIREMOTEENUMDEVICES::SetAllConnectionStatus(bool activate)
{
  HANDLE                      handleclient        = NULL;
  DWORD                       max_client          = 2;
  DWORD                       current_version     = 0;
  DWORD                       result              = 0;  
  PWLAN_INTERFACE_INFO_LIST   interfacelist       = NULL;
  PWLAN_INTERFACE_INFO        interfacelinfo      = NULL;  
  PWLAN_INTERFACE_CAPABILITY  interfacecapability = NULL;

  result = WlanOpenHandle(max_client, NULL, &current_version, &handleclient);
  if(result != ERROR_SUCCESS) return false;

  result = WlanEnumInterfaces(handleclient, NULL, &interfacelist);
  if(result != ERROR_SUCCESS)
    {
      WlanCloseHandle(handleclient, NULL);
      return false;
    }

  for(DWORD c=0; c<interfacelist->dwNumberOfItems; c++)
    {
      bool needactivated = false;

      interfacelinfo = (WLAN_INTERFACE_INFO*)&interfacelist->InterfaceInfo[c];

      switch(interfacelinfo->isState) 
        {
          case wlan_interface_state_not_ready             : break;
          case wlan_interface_state_connected             : break;
          case wlan_interface_state_ad_hoc_network_formed : break;
          case wlan_interface_state_disconnecting         : break;
          case wlan_interface_state_disconnected          : needactivated = true;
                                                            break;
          case wlan_interface_state_associating           : break;
          case wlan_interface_state_discovering           : break;
          case wlan_interface_state_authenticating        : break;
                                          default         : break;
        }

      if(needactivated)
        {
          result = WlanGetInterfaceCapability(handleclient, &interfacelinfo->InterfaceGuid, NULL, &interfacecapability);
          if(result == ERROR_SUCCESS)
            {                
              for(DWORD d=0; d<interfacecapability->dwNumberOfSupportedPhys; d++)
                {
                  WLAN_PHY_RADIO_STATE  wlanphyradiostate;

                  wlanphyradiostate.dwPhyIndex = d;

                  if(activate)    
                    {
                      wlanphyradiostate.dot11SoftwareRadioState = dot11_radio_state_on;    
                      wlanphyradiostate.dot11HardwareRadioState = dot11_radio_state_on;    
                    }                                    
                   else 
                    {
                      wlanphyradiostate.dot11SoftwareRadioState = dot11_radio_state_off;
                      wlanphyradiostate.dot11HardwareRadioState = dot11_radio_state_off;
                    }    

                  PVOID pdata = &wlanphyradiostate;

                  result = WlanSetInterface(handleclient, &interfacelinfo->InterfaceGuid, wlan_intf_opcode_radio_state, sizeof(WLAN_PHY_RADIO_STATE), pdata, NULL);
                }

              if(interfacecapability)
                {
                  WlanFreeMemory(interfacecapability);
                  interfacecapability = NULL;
                }
            }         
        }
    }

  if(interfacelist)
    {
      WlanFreeMemory(interfacelist);
      interfacelist = NULL;
    }

  WlanCloseHandle(handleclient, NULL);

  return result?false:true;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSSTREAMWIFIREMOTEENUMDEVICES::StopSearch(bool waitend)
* @brief      Stop search
* @ingroup    PLATFORM_WINDOWS
* 
* @param[in]  waitend : Waitend value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSSTREAMWIFIREMOTEENUMDEVICES::StopSearch(bool waitend)
{
  if(!IsSearching()) return false;

  issearching = false;

  return true;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSSTREAMWIFIREMOTEENUMDEVICES::IsSearching()
* @brief      Is searching
* @ingroup    PLATFORM_WINDOWS
* 
* @return     bool : true if the condition is met; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSSTREAMWIFIREMOTEENUMDEVICES::IsSearching()
{
  return issearching;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOWINDOWSSTREAMWIFIREMOTEENUMDEVICES::TriggerScan(HANDLE wlanhandle, WLAN_INTERFACE_INFO_LIST* interfaces)
* @brief      Trigger scan
* @ingroup    PLATFORM_WINDOWS
* 
* @param[in]  wlanhandle : Wlanhandle value.
* @param[in]  interfaces : Interfaces pointer to use.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOWINDOWSSTREAMWIFIREMOTEENUMDEVICES::TriggerScan(HANDLE wlanhandle, WLAN_INTERFACE_INFO_LIST* interfaces)
{
  if(!wlanhandle)  return;
  if(!interfaces)  return;

  for(ULONG i=0; i<interfaces->dwNumberOfItems; i++)
    {
      WLAN_CALLBACK_INFO callbackinfo;

      memset(&callbackinfo, 0, sizeof(WLAN_CALLBACK_INFO));

      callbackinfo.interfaceGUID = interfaces->InterfaceInfo[i].InterfaceGuid;
      callbackinfo.scanevent     = CreateEvent(NULL, FALSE, FALSE, NULL);

      WlanRegisterNotification(wlanhandle, WLAN_NOTIFICATION_SOURCE_ALL, TRUE, (WLAN_NOTIFICATION_CALLBACK)WLanCallback, (PVOID)&callbackinfo, NULL, NULL);

      WlanScan(wlanhandle, &(interfaces->InterfaceInfo[i].InterfaceGuid), NULL, NULL, NULL);

      WaitForSingleObject(callbackinfo.scanevent, 15000);

      WlanRegisterNotification(wlanhandle, WLAN_NOTIFICATION_SOURCE_NONE, TRUE, NULL, NULL, NULL, NULL);

      if(callbackinfo.scanevent)
        {
          CloseHandle(callbackinfo.scanevent);
          callbackinfo.scanevent = NULL;
        }
    }
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void WLanCallback(WLAN_NOTIFICATION_DATA *scannotificationdata, PVOID context)
* @brief      LanCallback
* @ingroup    PLATFORM_WINDOWS
* 
* @param[in]  scannotificationdata : Scannotificationdata pointer to use.
* @param[in]  context : Context object to use.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void WLanCallback(WLAN_NOTIFICATION_DATA *scannotificationdata, PVOID context)
{
  WLAN_CALLBACK_INFO* callbackinfo = (WLAN_CALLBACK_INFO*)context;
  if(!callbackinfo)               return;
  if(!scannotificationdata)       return;

  if(memcmp(&callbackinfo->interfaceGUID, &scannotificationdata->InterfaceGuid, sizeof(GUID)) != 0) return;

  if((scannotificationdata->NotificationCode == wlan_notification_acm_scan_complete) || (scannotificationdata->NotificationCode == wlan_notification_acm_scan_fail))
    {
      callbackinfo->callbackreason = scannotificationdata->NotificationCode;
      SetEvent(callbackinfo->scanevent);
    }
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOWINDOWSSTREAMWIFIREMOTEENUMDEVICES::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOWINDOWSSTREAMWIFIREMOTEENUMDEVICES::Clean()
{
  issearching = false;
}



#endif
