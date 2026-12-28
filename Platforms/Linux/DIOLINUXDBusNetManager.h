/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOLINUXDBusNetManager.h
* 
* @class      DIOLINUXDBUSNETMANAGER
* @brief      LINUX Data Input/Output DBus Network Manager class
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

#pragma once

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XString.h"
#include "XObserver.h"
#include "XVariant.h"
#include "XVector.h"

#include "DIOStreamDeviceIP.h"



/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

enum DIOLINUXDBUSNETMANAGER_STATE
{
  DIOLINUXDBUSNETMANAGER_STATE_UNKNOWN            = 0 ,  // networking state is unknown
  DIOLINUXDBUSNETMANAGER_STATE_ASLEEP                 ,  // networking is not enabled 
  DIOLINUXDBUSNETMANAGER_STATE_DISCONNECTED           ,  // there is no active network connection
  DIOLINUXDBUSNETMANAGER_STATE_DISCONNECTING          ,  // network connections are being cleaned up
  DIOLINUXDBUSNETMANAGER_STATE_CONNECTING             ,  // a network connection is being started
  DIOLINUXDBUSNETMANAGER_STATE_CONNECTED_LOCAL        ,  // there is only local IPv4 and/or IPv6 connectivity
  DIOLINUXDBUSNETMANAGER_STATE_CONNECTED_SITE         ,  // there is only site-wide IPv4 and/or IPv6 connectivity
  DIOLINUXDBUSNETMANAGER_STATE_CONNECTED_GLOBAL       ,  // there is global IPv4 and/or IPv6 Internet connectivity
};

#define DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_DESTINATION        NL("org.freedesktop.NetworkManager")
#define DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_PATH               NL("/org/freedesktop/NetworkManager")
#define DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_IFACE_MAIN         NL("org.freedesktop.NetworkManager")
#define DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_IFACE_DEVICE       NL("org.freedesktop.NetworkManager.Device")
#define DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_IFACE_WIRELESS     NL("org.freedesktop.NetworkManager.Device.Wireless")
#define DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_IFACE_ACCESSPOINT  NL("org.freedesktop.NetworkManager.AccessPoint")
#define DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_IFACE_IP4CONFIG    NL("org.freedesktop.NetworkManager.IP4Config")

#define DIOLINUXDBUSNETMANAGER_NM_DEVICE_TYPE_WIFI             2
#define DIOLINUXDBUSNETMANAGER_NM_DEVICE_STATE_ACTIVATED       100
#define DIOLINUXDBUSNETMANAGER_WIFI_SCAN_TIMEOUT               8
#define DIOLINUXDBUSNETMANAGER_WIFI_CONNECT_TIMEOUT            20



/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class DIOLINUXDBUS_XEVENT;
class DIOLINUXDBUS;
class DIOSTREAMDEVICEWIFI;

class DIOLINUXDBUSNETMANAGER : public XOBSERVER
{
  public:
                                    DIOLINUXDBUSNETMANAGER      ();
    virtual                        ~DIOLINUXDBUSNETMANAGER      ();

    bool                            Ini                         ();

    bool                            Enable                      (bool on);  
    DIOLINUXDBUSNETMANAGER_STATE    GetConnectionState          ();

    bool                            GetDevices                  (XVECTOR<DIOSTREAMDEVICEIP*>& devices);  

    bool                            IsAvailable                 ();

    bool                            Wifi_GetDevicePath          (XCHAR* netinterface, XSTRING& devicepath);
    bool                            Wifi_Scan                   (XCHAR* netinterface, XVECTOR<DIOSTREAMDEVICEWIFI*>& devices);
    bool                            Wifi_Connect                (XCHAR* netinterface, XCHAR* SSID, XCHAR* password, bool serialize);
    bool                            Wifi_Disconnect             (XCHAR* netinterface);
    bool                            Wifi_IsDisconnected         (XCHAR* netinterface);
    bool                            Wifi_GetRSSI                (XCHAR* netinterface, int& rssi);

    bool                            Signal_Add                  (XCHAR* type, XCHAR* name);  
    bool                            Signal_Add                  (XSTRING& type, XSTRING& name);  

    bool                            End                         ();

  private:       

    bool                            GetDevicePathList           (XVECTOR<XSTRING*>& pathdevices);  
    bool                            GetProperty                 (XCHAR* iface, XCHAR* pathdevice, XCHAR* propertyname, XVARIANT& variant);  

    bool                            Wifi_RequestScan            (XCHAR* devicepath);
    bool                            Wifi_GetAccessPointPaths    (XCHAR* devicepath, XVECTOR<XSTRING*>& accesspoints);
    bool                            Wifi_FillDevice             (XCHAR* accesspointpath, DIOSTREAMDEVICEWIFI* device);
    bool                            Wifi_FindAccessPoint        (XCHAR* devicepath, XCHAR* SSID, XSTRING& accesspointpath);
    bool                            Wifi_AddAndActivate         (XCHAR* devicepath, XCHAR* accesspointpath, XCHAR* SSID, XCHAR* password, bool serialize);
    bool                            Wifi_WaitActivated          (XCHAR* devicepath);

    void                            HandleEvent_Signal          (DIOLINUXDBUS_XEVENT* event);
    void                            HandleEvent                 (XEVENT* xevent);

    void                            Clean                       ();       

    DIOLINUXDBUS*                   dbus;
    XSTRING                         dbus_destination;
    XSTRING                         dbus_path;
};



/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/
