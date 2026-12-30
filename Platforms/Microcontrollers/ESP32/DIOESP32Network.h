/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOESP32Network.h
* 
* @class      DIOESP32NETWORK
* @brief      ESP32 shared network and Wi-Fi driver services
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

#pragma once

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XBase.h"
#include "XString.h"

#include "DIOIP.h"


/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define DIOESP32NETWORK_MAXINTERFACES         4
#define DIOESP32NETWORK_MAXDNS                2
#define DIOESP32NETWORK_MAXKEY                32
#define DIOESP32NETWORK_MAXSSID               32
#define DIOESP32NETWORK_MAXPASSWORD           64
#define DIOESP32NETWORK_CONNECTTIMEOUT        20000   // milliseconds
#define DIOESP32NETWORK_SCANTIMEOUT           10000   // milliseconds
#define DIOESP32NETWORK_CONNECTRETRIES        3
#define DIOESP32NETWORK_MAXLISTEN             4
#define DIOESP32NETWORK_MAXINBUFFER           16384
#define DIOESP32NETWORK_MAXDATAGRAM           1472
#define DIOESP32NETWORK_MAXDATAGRAMS          16
#define DIOESP32NETWORK_APMAXCONNECTIONS      4

typedef struct
{
  char                  key[DIOESP32NETWORK_MAXKEY];
  XBYTE                 MAC[6];
  XBYTE                 IP[4];
  XBYTE                 mask[4];
  XBYTE                 DNS[DIOESP32NETWORK_MAXDNS][4];
  bool                  isup;
} DIOESP32NETWORK_INTERFACE;

typedef struct
{
  XBYTE                 SSID[DIOESP32NETWORK_MAXSSID + 1];
  XBYTE                 BSSID[6];
  int                   rssi;
  bool                  hassecurity;
} DIOESP32NETWORK_AP;


/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class DIOESP32NETWORK
{
  public:
    static bool                         Ini                           ();
    static bool                         IsIni                         ();
    static int                          GetInterfaces                 (DIOESP32NETWORK_INTERFACE* interfaces, int maxinterfaces);

    static int                          Socket_Create                 (int type, int protocol);
    static void                         Socket_Close                  (int& handle);
    static bool                         Socket_Bind                   (int handle, DIOIP* IP, int port);
    static int                          Socket_Listen                 (DIOIP* IP, int port, bool& isaddrinuse);
    static int                          Socket_Accept                 (int handle, DIOIP* clientIP);
    static bool                         Socket_Connect                (int handle, DIOIP* IP, int port);
    static int                          Socket_IsConnected            (int handle);
    static int                          Socket_Receive                (int handle, XBYTE* buffer, XDWORD size);
    static int                          Socket_Send                   (int handle, XBYTE* buffer, XDWORD size);
    static int                          Socket_ReceiveFrom            (int handle, XBYTE* buffer, XDWORD size, XSTRING& address, XWORD& port);
    static int                          Socket_SendTo                 (int handle, XBYTE* buffer, XDWORD size, XCHAR* address, int port, bool broadcast);
    static bool                         Socket_SetBroadcast           (int handle);
    static bool                         Socket_SetKeepAlive           (int handle);

    static int                          Socket_CreateTCP              ();
    static int                          Socket_CreateUDP              ();
    static int                          Socket_CreateICMP             ();

    #if defined(DIO_WIFIMANAGERMODE_ACTIVE) || defined(DIO_STREAMTWIFI_ACTIVE)
    static bool                         Wifi_Ini                      ();
    static bool                         Wifi_IsIni                    ();
    static bool                         Wifi_ConnectClient            (XCHAR* SSID, XCHAR* password, bool serialize);
    static bool                         Wifi_StartAP                  (XCHAR* SSID, XCHAR* password, bool serialize);
    static bool                         Wifi_Disconnect               ();
    static bool                         Wifi_IsConnected              ();
    static bool                         Wifi_GetRSSI                  (int& rssi);
    static bool                         Wifi_ScanStart                ();
    static bool                         Wifi_IsScanning               ();
    static void                         Wifi_ScanStop                 ();
    static bool                         Wifi_ScanGetNext              (DIOESP32NETWORK_AP& ap);
    static void                         Wifi_ScanEnd                  ();
    #endif

  private:
                                        DIOESP32NETWORK               ();
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/
