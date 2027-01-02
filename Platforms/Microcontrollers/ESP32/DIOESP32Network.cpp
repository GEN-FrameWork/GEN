/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOESP32Network.cpp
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

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOESP32Network.h"

#include <string.h>
#include <errno.h>
#include <fcntl.h>

#include "esp_netif.h"
#include "esp_event.h"
#include "lwip/sockets.h"

#if defined(DIO_WIFIMANAGERMODE_ACTIVE) || defined(DIO_STREAMTWIFI_ACTIVE)
#include "esp_wifi.h"
#include "esp_wifi_default.h"
#include "nvs_flash.h"
#endif

#include "XBuffer.h"
#include "XSleep.h"

#include "XESP32Rand.h"

#ifdef ESP32_SNTP_ACTIVE
#include "XESP32DateTime.h"
#endif

#ifdef DIO_DNSRESOLVER_ACTIVE
#include "DIODNSResolver.h"
#endif


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

static bool           DIOESP32NETWORK_isini           = false;

#if defined(DIO_WIFIMANAGERMODE_ACTIVE) || defined(DIO_STREAMTWIFI_ACTIVE)
static bool           DIOESP32NETWORK_iswifi          = false;
static bool           DIOESP32NETWORK_isstarted       = false;
static bool           DIOESP32NETWORK_isap            = false;
static volatile bool  DIOESP32NETWORK_isconnected     = false;
static volatile bool  DIOESP32NETWORK_wantconnection  = false;
static volatile bool  DIOESP32NETWORK_isscanning      = false;
static volatile int   DIOESP32NETWORK_retries         = 0;
#endif


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32NETWORK::Ini()
* @brief      Initialize the lwIP stack and the network interfaces
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32NETWORK::Ini()
{
  if(DIOESP32NETWORK_isini) return true;

  if(esp_netif_init() != ESP_OK) return false;

  esp_err_t result = esp_event_loop_create_default();
  if((result != ESP_OK) && (result != ESP_ERR_INVALID_STATE)) return false;

  DIOESP32NETWORK_isini = true;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32NETWORK::IsIni()
* @brief      Is the network stack initialized
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32NETWORK::IsIni()
{
  return DIOESP32NETWORK_isini;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOESP32NETWORK::GetInterfaces(DIOESP32NETWORK_INTERFACE* interfaces, int maxinterfaces)
* @brief      Get the registered network interfaces
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  interfaces : interfaces value.
* @param[in]  maxinterfaces : maxinterfaces value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOESP32NETWORK::GetInterfaces(DIOESP32NETWORK_INTERFACE* interfaces, int maxinterfaces)
{
  if(!interfaces) return 0;
  if(!Ini())      return 0;

  int          count = 0;
  esp_netif_t* netif = esp_netif_next_unsafe(NULL);

  while(netif && (count < maxinterfaces))
    {
      DIOESP32NETWORK_INTERFACE* item = &interfaces[count];
      esp_netif_ip_info_t        info;

      memset(item, 0, sizeof(DIOESP32NETWORK_INTERFACE));
      memset(&info, 0, sizeof(info));

      const char* key = esp_netif_get_ifkey(netif);
      if(key) strncpy(item->key, key, DIOESP32NETWORK_MAXKEY - 1);

      esp_netif_get_mac(netif, item->MAC);

      if(esp_netif_get_ip_info(netif, &info) == ESP_OK)
        {
          memcpy(item->IP  , &info.ip.addr     , 4);
          memcpy(item->mask, &info.netmask.addr, 4);
        }

      for(int c=0; c<DIOESP32NETWORK_MAXDNS; c++)
        {
          esp_netif_dns_info_t dns;
          memset(&dns, 0, sizeof(dns));

          if(esp_netif_get_dns_info(netif, (esp_netif_dns_type_t)c, &dns) == ESP_OK)
            {
              if(dns.ip.type == ESP_IPADDR_TYPE_V4) memcpy(item->DNS[c], &dns.ip.u_addr.ip4.addr, 4);
            }
        }

      item->isup = esp_netif_is_netif_up(netif);

      count++;
      netif = esp_netif_next_unsafe(netif);
    }

  return count;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         static void DIOESP32NETWORK_SetAddress(struct sockaddr_in* address, XBYTE* IP, int port)
* @brief      Fill an IPv4 socket address
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  address : address value.
* @param[in]  IP : IP value.
* @param[in]  port : port value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
static void DIOESP32NETWORK_SetAddress(struct sockaddr_in* address, XBYTE* IP, int port)
{
  memset(address, 0, sizeof(struct sockaddr_in));

  address->sin_family = AF_INET;
  address->sin_port   = lwip_htons((u16_t)port);

  if(IP) memcpy(&address->sin_addr.s_addr, IP, 4);
   else  address->sin_addr.s_addr = lwip_htonl(INADDR_ANY);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         static bool DIOESP32NETWORK_IsWouldBlock()
* @brief      Is the last socket error a temporary condition
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
static bool DIOESP32NETWORK_IsWouldBlock()
{
  return ((errno == EAGAIN) || (errno == EWOULDBLOCK) || (errno == EINTR) || (errno == ENOMEM));
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         static bool DIOESP32NETWORK_SetNonBlocking(int handle)
* @brief      Set a socket to non blocking mode
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  handle : handle value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
static bool DIOESP32NETWORK_SetNonBlocking(int handle)
{
  int flags = lwip_fcntl(handle, F_GETFL, 0);
  if(flags < 0) return false;

  return (lwip_fcntl(handle, F_SETFL, flags | O_NONBLOCK) >= 0);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOESP32NETWORK::Socket_Create(int type, int protocol)
* @brief      Create a non blocking IPv4 socket
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  type : type value.
* @param[in]  protocol : protocol value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOESP32NETWORK::Socket_Create(int type, int protocol)
{
  if(!Ini()) return -1;

  int handle = lwip_socket(AF_INET, type, protocol);
  if(handle < 0) return -1;

  if(!DIOESP32NETWORK_SetNonBlocking(handle))
    {
      lwip_close(handle);
      return -1;
    }

  return handle;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOESP32NETWORK::Socket_CreateTCP()
* @brief      Create a TCP socket
* @ingroup    PLATFORM_ESP32
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOESP32NETWORK::Socket_CreateTCP()
{
  return Socket_Create(SOCK_STREAM, IPPROTO_TCP);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOESP32NETWORK::Socket_CreateUDP()
* @brief      Create a UDP socket
* @ingroup    PLATFORM_ESP32
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOESP32NETWORK::Socket_CreateUDP()
{
  return Socket_Create(SOCK_DGRAM, IPPROTO_UDP);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOESP32NETWORK::Socket_CreateICMP()
* @brief      Create a raw ICMP socket
* @ingroup    PLATFORM_ESP32
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOESP32NETWORK::Socket_CreateICMP()
{
  return Socket_Create(SOCK_RAW, IPPROTO_ICMP);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32NETWORK::Socket_Close(int& handle)
* @brief      Close a socket
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  handle : handle value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32NETWORK::Socket_Close(int& handle)
{
  if(handle < 0) return;

  lwip_close(handle);
  handle = -1;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32NETWORK::Socket_Bind(int handle, DIOIP* IP, int port)
* @brief      Bind a socket to a local address
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  handle : handle value.
* @param[in]  IP : IP value.
* @param[in]  port : port value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32NETWORK::Socket_Bind(int handle, DIOIP* IP, int port)
{
  struct sockaddr_in address;
  int                option = 1;

  lwip_setsockopt(handle, SOL_SOCKET, SO_REUSEADDR, &option, sizeof(option));

  DIOESP32NETWORK_SetAddress(&address, (IP && !IP->IsEmpty()) ? IP->Get() : NULL, port);

  return (lwip_bind(handle, (struct sockaddr*)&address, sizeof(address)) >= 0);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOESP32NETWORK::Socket_Listen(DIOIP* IP, int port, bool& isaddrinuse)
* @brief      Create a listening TCP socket
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  IP : IP value.
* @param[in]  port : port value.
* @param[in]  isaddrinuse : isaddrinuse value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOESP32NETWORK::Socket_Listen(DIOIP* IP, int port, bool& isaddrinuse)
{
  isaddrinuse = false;

  int handle = Socket_CreateTCP();
  if(handle < 0) return -1;

  if(!Socket_Bind(handle, IP, port))
    {
      isaddrinuse = (errno == EADDRINUSE);
      Socket_Close(handle);
      return -1;
    }

  if(lwip_listen(handle, DIOESP32NETWORK_MAXLISTEN) < 0)
    {
      Socket_Close(handle);
      return -1;
    }

  return handle;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOESP32NETWORK::Socket_Accept(int handle, DIOIP* clientIP)
* @brief      Accept a pending TCP connection
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  handle : handle value.
* @param[in]  clientIP : clientIP value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOESP32NETWORK::Socket_Accept(int handle, DIOIP* clientIP)
{
  if(handle < 0) return -1;

  struct sockaddr_in address;
  socklen_t          size = sizeof(address);

  memset(&address, 0, sizeof(address));

  int accepted = lwip_accept(handle, (struct sockaddr*)&address, &size);
  if(accepted < 0) return -1;

  if(!DIOESP32NETWORK_SetNonBlocking(accepted))
    {
      lwip_close(accepted);
      return -1;
    }

  Socket_SetKeepAlive(accepted);

  if(clientIP) clientIP->Set((XBYTE*)&address.sin_addr.s_addr);

  return accepted;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32NETWORK::Socket_Connect(int handle, DIOIP* IP, int port)
* @brief      Start a non blocking TCP connection
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  handle : handle value.
* @param[in]  IP : IP value.
* @param[in]  port : port value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32NETWORK::Socket_Connect(int handle, DIOIP* IP, int port)
{
  if((handle < 0) || !IP) return false;

  struct sockaddr_in address;

  DIOESP32NETWORK_SetAddress(&address, IP->Get(), port);

  Socket_SetKeepAlive(handle);

  if(lwip_connect(handle, (struct sockaddr*)&address, sizeof(address)) < 0)
    {
      if((errno != EINPROGRESS) && (errno != EWOULDBLOCK) && (errno != EALREADY)) return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOESP32NETWORK::Socket_IsConnected(int handle)
* @brief      Check a pending connection: 1 connected, 0 pending, -1 failed
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  handle : handle value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOESP32NETWORK::Socket_IsConnected(int handle)
{
  if(handle < 0) return -1;

  fd_set         writeflags;
  fd_set         errorflags;
  struct timeval timeout;

  FD_ZERO(&writeflags);
  FD_ZERO(&errorflags);
  FD_SET(handle, &writeflags);
  FD_SET(handle, &errorflags);

  timeout.tv_sec  = 0;
  timeout.tv_usec = 0;

  int result = lwip_select(handle + 1, NULL, &writeflags, &errorflags, &timeout);
  if(result < 0) return -1;
  if(!result)    return 0;

  int       error = 0;
  socklen_t size  = sizeof(error);

  if(lwip_getsockopt(handle, SOL_SOCKET, SO_ERROR, &error, &size) < 0) return -1;
  if(error) return -1;

  if(FD_ISSET(handle, &errorflags)) return -1;

  return FD_ISSET(handle, &writeflags) ? 1 : 0;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOESP32NETWORK::Socket_Receive(int handle, XBYTE* buffer, XDWORD size)
* @brief      Receive TCP data: bytes read, 0 if none, -1 if closed
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  handle : handle value.
* @param[in]  buffer : buffer value.
* @param[in]  size : size value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOESP32NETWORK::Socket_Receive(int handle, XBYTE* buffer, XDWORD size)
{
  int result = (int)lwip_recv(handle, buffer, size, 0);

  if(result < 0) return DIOESP32NETWORK_IsWouldBlock() ? 0 : -1;
  if(!result)    return -1;

  return result;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOESP32NETWORK::Socket_Send(int handle, XBYTE* buffer, XDWORD size)
* @brief      Send TCP data: bytes sent, 0 if none, -1 if closed
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  handle : handle value.
* @param[in]  buffer : buffer value.
* @param[in]  size : size value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOESP32NETWORK::Socket_Send(int handle, XBYTE* buffer, XDWORD size)
{
  int result = (int)lwip_send(handle, buffer, size, 0);

  if(result < 0) return DIOESP32NETWORK_IsWouldBlock() ? 0 : -1;

  return result;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOESP32NETWORK::Socket_ReceiveFrom(int handle, XBYTE* buffer, XDWORD size, XSTRING& address, XWORD& port)
* @brief      Receive a datagram: bytes read, 0 if none, -1 if failed
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  handle : handle value.
* @param[in]  buffer : buffer value.
* @param[in]  size : size value.
* @param[in]  address : address value.
* @param[in]  port : port value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOESP32NETWORK::Socket_ReceiveFrom(int handle, XBYTE* buffer, XDWORD size, XSTRING& address, XWORD& port)
{
  struct sockaddr_in origin;
  socklen_t          originsize = sizeof(origin);

  memset(&origin, 0, sizeof(origin));

  int result = (int)lwip_recvfrom(handle, buffer, size, 0, (struct sockaddr*)&origin, &originsize);

  if(result < 0) return DIOESP32NETWORK_IsWouldBlock() ? 0 : -1;

  XBYTE* IP = (XBYTE*)&origin.sin_addr.s_addr;
  address.Format(NL("%d.%d.%d.%d"), (int)IP[0], (int)IP[1], (int)IP[2], (int)IP[3]);
  port = lwip_ntohs(origin.sin_port);

  return result;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOESP32NETWORK::Socket_SendTo(int handle, XBYTE* buffer, XDWORD size, XCHAR* address, int port, bool broadcast)
* @brief      Send a datagram: bytes sent, 0 if busy, -1 if failed
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  handle : handle value.
* @param[in]  buffer : buffer value.
* @param[in]  size : size value.
* @param[in]  address : address value.
* @param[in]  port : port value.
* @param[in]  broadcast : broadcast value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOESP32NETWORK::Socket_SendTo(int handle, XBYTE* buffer, XDWORD size, XCHAR* address, int port, bool broadcast)
{
  struct sockaddr_in target;

  if(broadcast)
    {
      DIOESP32NETWORK_SetAddress(&target, NULL, port);
      target.sin_addr.s_addr = lwip_htonl(INADDR_BROADCAST);
    }
   else
    {
      DIOIP IP;

      if(!address || !address[0]) return -1;
      if(!IP.Set(address))        return -1;

      DIOESP32NETWORK_SetAddress(&target, IP.Get(), port);
    }

  int result = (int)lwip_sendto(handle, buffer, size, 0, (struct sockaddr*)&target, sizeof(target));

  if(result < 0) return DIOESP32NETWORK_IsWouldBlock() ? 0 : -1;

  return result;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32NETWORK::Socket_SetBroadcast(int handle)
* @brief      Allow broadcast datagrams
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  handle : handle value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32NETWORK::Socket_SetBroadcast(int handle)
{
  int option = 1;
  return (lwip_setsockopt(handle, SOL_SOCKET, SO_BROADCAST, &option, sizeof(option)) >= 0);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32NETWORK::Socket_SetKeepAlive(int handle)
* @brief      Enable TCP keep alive
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  handle : handle value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32NETWORK::Socket_SetKeepAlive(int handle)
{
  int option = 1;
  return (lwip_setsockopt(handle, SOL_SOCKET, SO_KEEPALIVE, &option, sizeof(option)) >= 0);
}


#if defined(DIO_WIFIMANAGERMODE_ACTIVE) || defined(DIO_STREAMTWIFI_ACTIVE)

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         static void DIOESP32NETWORK_WifiEvent(void* arg, esp_event_base_t base, int32_t ID, void* data)
* @brief      Handle the Wi-Fi driver events
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  arg : arg value.
* @param[in]  base : base value.
* @param[in]  ID : ID value.
* @param[in]  data : data value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
static void DIOESP32NETWORK_WifiEvent(void* arg, esp_event_base_t base, int32_t ID, void* data)
{
  if(base == WIFI_EVENT)
    {
      switch(ID)
        {
          case WIFI_EVENT_SCAN_DONE         : DIOESP32NETWORK_isscanning = false;
                                              break;

          case WIFI_EVENT_STA_DISCONNECTED  : { DIOESP32NETWORK_isconnected = false;

                                                if(DIOESP32NETWORK_wantconnection)
                                                  {
                                                    if(DIOESP32NETWORK_retries < DIOESP32NETWORK_CONNECTRETRIES)
                                                      {
                                                        DIOESP32NETWORK_retries++;
                                                        esp_wifi_connect();
                                                      }
                                                     else DIOESP32NETWORK_wantconnection = false;
                                                  }
                                              }
                                              break;

                                    default : break;
        }
    }
   else
    {
      if(base == IP_EVENT)
        {
          if(ID == IP_EVENT_STA_GOT_IP)
            {
              DIOESP32NETWORK_isconnected = true;
              DIOESP32NETWORK_retries     = 0;
            }

          if(ID == IP_EVENT_STA_LOST_IP) DIOESP32NETWORK_isconnected = false;
        }
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         static int DIOESP32NETWORK_CopyText(XCHAR* text, uint8_t* target, int maxtarget)
* @brief      Copy a GEN string as UTF-8 bytes
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  text : text value.
* @param[in]  target : target value.
* @param[in]  maxtarget : maxtarget value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
static int DIOESP32NETWORK_CopyText(XCHAR* text, uint8_t* target, int maxtarget)
{
  memset(target, 0, maxtarget);

  if(!text || !text[0]) return 0;

  XSTRING string;
  XBUFFER utf8;

  string = text;
  if(!string.ConvertToUTF8(utf8, false)) return -1;

  int size = (int)utf8.GetSize();
  if(size > maxtarget) return -1;

  memcpy(target, utf8.Get(), size);

  return size;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32NETWORK::Wifi_Ini()
* @brief      Initialize the Wi-Fi driver
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32NETWORK::Wifi_Ini()
{
  if(DIOESP32NETWORK_iswifi) return true;

  if(!Ini()) return false;

  esp_err_t result = nvs_flash_init();
  if((result == ESP_ERR_NVS_NO_FREE_PAGES) || (result == ESP_ERR_NVS_NEW_VERSION_FOUND))
    {
      if(nvs_flash_erase() != ESP_OK) return false;
      result = nvs_flash_init();
    }
  if(result != ESP_OK) return false;

  if(!esp_netif_get_handle_from_ifkey("WIFI_STA_DEF"))
    {
      if(!esp_netif_create_default_wifi_sta()) return false;
    }

  if(!esp_netif_get_handle_from_ifkey("WIFI_AP_DEF"))
    {
      if(!esp_netif_create_default_wifi_ap()) return false;
    }

  wifi_init_config_t config = WIFI_INIT_CONFIG_DEFAULT();
  if(esp_wifi_init(&config) != ESP_OK) return false;

  esp_wifi_set_storage(WIFI_STORAGE_RAM);

  if(esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &DIOESP32NETWORK_WifiEvent, NULL) != ESP_OK)
    {
      esp_wifi_deinit();
      return false;
    }

  if(esp_event_handler_register(IP_EVENT, ESP_EVENT_ANY_ID, &DIOESP32NETWORK_WifiEvent, NULL) != ESP_OK)
    {
      esp_event_handler_unregister(WIFI_EVENT, ESP_EVENT_ANY_ID, &DIOESP32NETWORK_WifiEvent);
      esp_wifi_deinit();
      return false;
    }

  DIOESP32NETWORK_iswifi = true;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32NETWORK::Wifi_IsIni()
* @brief      Is the Wi-Fi driver initialized
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32NETWORK::Wifi_IsIni()
{
  return DIOESP32NETWORK_iswifi;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         static bool DIOESP32NETWORK_WifiStart(wifi_mode_t mode)
* @brief      Start the Wi-Fi driver in a mode
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  mode : mode value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
static bool DIOESP32NETWORK_WifiStart(wifi_mode_t mode)
{
  wifi_mode_t current = WIFI_MODE_NULL;

  if(DIOESP32NETWORK_isstarted)
    {
      esp_wifi_get_mode(&current);
      if(current == mode) return true;

      esp_wifi_stop();
      DIOESP32NETWORK_isstarted = false;
      XESP32RAND::SetRadioActive(XESP32RAND_RADIO_WIFI, false);
    }

  XESP32RAND::PrepareRadioStart();

  if(esp_wifi_set_mode(mode) != ESP_OK)
    {
      if(!DIOESP32NETWORK_isstarted) XESP32RAND::SetRadioActive(XESP32RAND_RADIO_WIFI, false);
      return false;
    }
  if(esp_wifi_start() != ESP_OK)
    {
      XESP32RAND::SetRadioActive(XESP32RAND_RADIO_WIFI, false);
      return false;
    }

  DIOESP32NETWORK_isstarted = true;
  XESP32RAND::SetRadioActive(XESP32RAND_RADIO_WIFI, true);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         static bool DIOESP32NETWORK_WifiConfigure(wifi_mode_t mode, wifi_interface_t iface, wifi_config_t* config, bool serialize)
* @brief      Apply a Wi-Fi configuration and start the driver
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  mode : mode value.
* @param[in]  iface : iface value.
* @param[in]  config : config value.
* @param[in]  serialize : serialize value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
static bool DIOESP32NETWORK_WifiConfigure(wifi_mode_t mode, wifi_interface_t iface, wifi_config_t* config, bool serialize)
{
  if(DIOESP32NETWORK_isstarted)
    {
      esp_wifi_stop();
      DIOESP32NETWORK_isstarted = false;
      XESP32RAND::SetRadioActive(XESP32RAND_RADIO_WIFI, false);
    }

  XESP32RAND::PrepareRadioStart();

  if(esp_wifi_set_storage(serialize ? WIFI_STORAGE_FLASH : WIFI_STORAGE_RAM) != ESP_OK)
    {
      XESP32RAND::SetRadioActive(XESP32RAND_RADIO_WIFI, false);
      return false;
    }
  if(esp_wifi_set_mode(mode) != ESP_OK)
    {
      XESP32RAND::SetRadioActive(XESP32RAND_RADIO_WIFI, false);
      return false;
    }
  if(esp_wifi_set_config(iface, config) != ESP_OK)
    {
      XESP32RAND::SetRadioActive(XESP32RAND_RADIO_WIFI, false);
      return false;
    }
  if(esp_wifi_start() != ESP_OK)
    {
      XESP32RAND::SetRadioActive(XESP32RAND_RADIO_WIFI, false);
      return false;
    }

  DIOESP32NETWORK_isstarted = true;
  XESP32RAND::SetRadioActive(XESP32RAND_RADIO_WIFI, true);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32NETWORK::Wifi_ConnectClient(XCHAR* SSID, XCHAR* password, bool serialize)
* @brief      Connect to an access point and wait for an IP address
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  SSID : SSID value.
* @param[in]  password : password value.
* @param[in]  serialize : serialize value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32NETWORK::Wifi_ConnectClient(XCHAR* SSID, XCHAR* password, bool serialize)
{
  wifi_config_t config;
  memset(&config, 0, sizeof(config));

  if(DIOESP32NETWORK_CopyText(SSID, config.sta.ssid, sizeof(config.sta.ssid)) <= 0)            return false;
  if(DIOESP32NETWORK_CopyText(password, config.sta.password, sizeof(config.sta.password)) < 0) return false;

  Wifi_Disconnect();
  if(!Wifi_Ini()) return false;

  if(!DIOESP32NETWORK_WifiConfigure(WIFI_MODE_STA, WIFI_IF_STA, &config, serialize)) return false;

  DIOESP32NETWORK_retries        = 0;
  DIOESP32NETWORK_wantconnection = true;

  if(esp_wifi_connect() != ESP_OK)
    {
      DIOESP32NETWORK_wantconnection = false;
      return false;
    }

  int waited = 0;
  while(!DIOESP32NETWORK_isconnected && DIOESP32NETWORK_wantconnection && (waited < DIOESP32NETWORK_CONNECTTIMEOUT))
    {
      GEN_XSLEEP.MilliSeconds(10);
      waited += 10;
    }

  if(!DIOESP32NETWORK_isconnected)
    {
      Wifi_Disconnect();
      return false;
    }

  #ifdef DIO_DNSRESOLVER_ACTIVE
  DIOESP32NETWORK_INTERFACE interfaces[DIOESP32NETWORK_MAXINTERFACES];
  int count = GetInterfaces(interfaces, DIOESP32NETWORK_MAXINTERFACES);

  for(int c=0; c<count; c++)
    {
      if(strcmp(interfaces[c].key, "WIFI_STA_DEF")) continue;

      for(int d=0; d<DIOESP32NETWORK_MAXDNS; d++)
        {
          DIOIP dns;
          dns.Set(interfaces[c].DNS[d]);
          if(!dns.IsEmpty()) GEN_DIODNSRESOLVER.DNSServer_AddDNSServer(dns, 0);
        }
    }
  #endif

  #ifdef ESP32_SNTP_ACTIVE
  XESP32DATETIME::SNTP_Ini();
  #endif

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32NETWORK::Wifi_StartAP(XCHAR* SSID, XCHAR* password, bool serialize)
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
bool DIOESP32NETWORK::Wifi_StartAP(XCHAR* SSID, XCHAR* password, bool serialize)
{
  wifi_config_t config;
  memset(&config, 0, sizeof(config));

  int ssidsize     = DIOESP32NETWORK_CopyText(SSID, config.ap.ssid, sizeof(config.ap.ssid));
  int passwordsize = DIOESP32NETWORK_CopyText(password, config.ap.password, sizeof(config.ap.password));

  if(ssidsize <= 0)     return false;
  if(passwordsize < 0)  return false;
  if(passwordsize && (passwordsize < 8)) return false;

  config.ap.ssid_len       = (uint8_t)ssidsize;
  config.ap.authmode       = passwordsize ? WIFI_AUTH_WPA2_PSK : WIFI_AUTH_OPEN;
  config.ap.max_connection = DIOESP32NETWORK_APMAXCONNECTIONS;

  Wifi_Disconnect();
  if(!Wifi_Ini()) return false;

  if(!DIOESP32NETWORK_WifiConfigure(WIFI_MODE_AP, WIFI_IF_AP, &config, serialize)) return false;

  DIOESP32NETWORK_isap = true;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32NETWORK::Wifi_Disconnect()
* @brief      Disconnect the Wi-Fi client or stop the access point
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32NETWORK::Wifi_Disconnect()
{
  if(!DIOESP32NETWORK_iswifi) return false;

  DIOESP32NETWORK_wantconnection = false;

  #ifdef ESP32_SNTP_ACTIVE
  XESP32DATETIME::SNTP_End();
  #endif

  if(DIOESP32NETWORK_isstarted)
    {
      wifi_mode_t mode = WIFI_MODE_NULL;
      esp_wifi_get_mode(&mode);

      if(mode == WIFI_MODE_STA) esp_wifi_disconnect();

      esp_wifi_stop();
      DIOESP32NETWORK_isstarted = false;
      XESP32RAND::SetRadioActive(XESP32RAND_RADIO_WIFI, false);
    }

  DIOESP32NETWORK_isconnected = false;
  DIOESP32NETWORK_isap        = false;
  DIOESP32NETWORK_isscanning  = false;

  // Release the driver memory. The next connection or scan starts it again.
  esp_event_handler_unregister(WIFI_EVENT, ESP_EVENT_ANY_ID, &DIOESP32NETWORK_WifiEvent);
  esp_event_handler_unregister(IP_EVENT, ESP_EVENT_ANY_ID, &DIOESP32NETWORK_WifiEvent);

  if(esp_wifi_deinit() != ESP_OK) return false;

  DIOESP32NETWORK_iswifi = false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32NETWORK::Wifi_IsConnected()
* @brief      Is the Wi-Fi client connected or the access point running
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32NETWORK::Wifi_IsConnected()
{
  return (DIOESP32NETWORK_isconnected || DIOESP32NETWORK_isap);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32NETWORK::Wifi_GetRSSI(int& rssi)
* @brief      Get the signal strength of the connected access point
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  rssi : rssi value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32NETWORK::Wifi_GetRSSI(int& rssi)
{
  rssi = 0;

  if(!DIOESP32NETWORK_isconnected) return false;

  return (esp_wifi_sta_get_rssi(&rssi) == ESP_OK);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32NETWORK::Wifi_ScanStart()
* @brief      Start an asynchronous scan of the access points
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32NETWORK::Wifi_ScanStart()
{
  if(!Wifi_Ini()) return false;

  if(DIOESP32NETWORK_isscanning) return false;

  if(!DIOESP32NETWORK_isstarted)
    {
      if(!DIOESP32NETWORK_WifiStart(WIFI_MODE_STA)) return false;
    }
   else
    {
      wifi_mode_t mode = WIFI_MODE_NULL;
      esp_wifi_get_mode(&mode);

      // Scanning needs the station interface.
      if(mode == WIFI_MODE_AP)
        {
          if(esp_wifi_set_mode(WIFI_MODE_APSTA) != ESP_OK) return false;
        }
    }

  DIOESP32NETWORK_isscanning = true;

  if(esp_wifi_scan_start(NULL, false) != ESP_OK)
    {
      DIOESP32NETWORK_isscanning = false;
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32NETWORK::Wifi_IsScanning()
* @brief      Is a scan in progress
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32NETWORK::Wifi_IsScanning()
{
  return DIOESP32NETWORK_isscanning;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32NETWORK::Wifi_ScanStop()
* @brief      Stop the scan in progress
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32NETWORK::Wifi_ScanStop()
{
  if(!DIOESP32NETWORK_isscanning) return;

  esp_wifi_scan_stop();
  DIOESP32NETWORK_isscanning = false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32NETWORK::Wifi_ScanGetNext(DIOESP32NETWORK_AP& ap)
* @brief      Get the next access point found by the last scan
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  ap : ap value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32NETWORK::Wifi_ScanGetNext(DIOESP32NETWORK_AP& ap)
{
  wifi_ap_record_t record;

  if(!DIOESP32NETWORK_iswifi) return false;
  if(esp_wifi_scan_get_ap_record(&record) != ESP_OK) return false;

  memset(&ap, 0, sizeof(ap));
  memcpy(ap.SSID, record.ssid, DIOESP32NETWORK_MAXSSID);
  memcpy(ap.BSSID, record.bssid, 6);
  ap.rssi        = record.rssi;
  ap.hassecurity = (record.authmode != WIFI_AUTH_OPEN);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32NETWORK::Wifi_ScanEnd()
* @brief      Release the results of the last scan
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32NETWORK::Wifi_ScanEnd()
{
  if(DIOESP32NETWORK_isstarted) esp_wifi_clear_ap_list();
}


#endif
