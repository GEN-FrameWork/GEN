/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOLINUXDBusNetManager.cpp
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

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOLINUXDBusNetManager.h"

#include <NetworkManager.h>

#include "XFactory.h"
#include "XSleep.h"
#include "XTimer.h"
#include "XTrace.h"
#include "XBuffer.h"

#include "DIOStreamDeviceWifi.h"

#include "DIOLINUXDBus_XEvent.h"
#include "DIOLINUXDBus.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOLINUXDBUSNETMANAGER::DIOLINUXDBUSNETMANAGER()
* @brief      Constructor of class
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUSNETMANAGER::DIOLINUXDBUSNETMANAGER()
{ 
  Clean();   

  dbus_destination = DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_DESTINATION;
  dbus_path        = DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_PATH;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOLINUXDBUSNETMANAGER::~DIOLINUXDBUSNETMANAGER()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUSNETMANAGER::~DIOLINUXDBUSNETMANAGER()    
{ 
  End();

  Clean();                            
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXDBUSNETMANAGER::Ini()
* @brief      Initialize the object
* @ingroup    PLATFORM_LINUX
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSNETMANAGER::Ini()
{
  bool status;

  dbus = GEN_NEW DIOLINUXDBUS();
  if(!dbus) return false;

  status = dbus->Ini();  
  if(status)
    {
      SubscribeEvent(DIOLINUXDBUS_XEVENT_TYPE_SIGNAL  , dbus);    
    }

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXDBUSNETMANAGER::Enable(bool on)
* @brief      Enable
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  on : On value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSNETMANAGER::Enable(bool on)
{
  DIOLINUXDBUS_MESSAGE  message;  
  DIOLINUXDBUS_MESSAGE  reply;  
  bool                  status = false;

  if(!dbus) return false;

  message.GetDestination()->Set(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_DESTINATION);
  message.GetPath()->Set(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_PATH);
  message.GetIFace()->Set(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_IFACE_MAIN);

  message.GetMethod()->Set(NL("Enable"));

  status = message.Create();
  if(status)
    {        
      DIOLINUXDBUS_ARGUMENTS arguments(true, &message);

      arguments.Append(on);

      status = dbus->CallMethod(message, reply);                       
      if(status) 
        {

        }   

      reply.Delete();

      message.Delete();
    }
    else 
    {
      XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[DBUS] Error create message [%s] [%s]"), message.GetIFace()->Get(), message.GetMethod()->Get());
    }

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOLINUXDBUSNETMANAGER_STATE DIOLINUXDBUSNETMANAGER::GetConnectionState()
* @brief      Get connection state
* @ingroup    PLATFORM_LINUX
* 
* @return     DIOLINUXDBUSNETMANAGER_STATE : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUSNETMANAGER_STATE DIOLINUXDBUSNETMANAGER::GetConnectionState()
{
  DIOLINUXDBUS_MESSAGE          message;  
  DIOLINUXDBUS_MESSAGE          reply; 
  DIOLINUXDBUSNETMANAGER_STATE  state   = DIOLINUXDBUSNETMANAGER_STATE_UNKNOWN;
  bool                          status  = false;

  if(!dbus) return state;

  message.GetDestination()->Set(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_DESTINATION);
  message.GetPath()->Set(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_PATH);
  message.GetIFace()->Set(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_IFACE_MAIN);

  message.GetMethod()->Set(NL("state"));

  status = message.Create();
  if(status)
    {                  
      status = dbus->CallMethod(message, reply);                       
      if(status) 
        {
          XDWORD result = 0;

          reply.GetResult(result);

          switch(result)
            {
              case NM_STATE_UNKNOWN           : state = DIOLINUXDBUSNETMANAGER_STATE_UNKNOWN;           break;
              case NM_STATE_ASLEEP            : state = DIOLINUXDBUSNETMANAGER_STATE_ASLEEP;            break; 
              case NM_STATE_DISCONNECTED      : state = DIOLINUXDBUSNETMANAGER_STATE_DISCONNECTED;      break;
              case NM_STATE_DISCONNECTING     : state = DIOLINUXDBUSNETMANAGER_STATE_DISCONNECTING;     break;
              case NM_STATE_CONNECTING        : state = DIOLINUXDBUSNETMANAGER_STATE_CONNECTING;        break;
              case NM_STATE_CONNECTED_LOCAL   : state = DIOLINUXDBUSNETMANAGER_STATE_CONNECTED_LOCAL;   break;
              case NM_STATE_CONNECTED_SITE    : state = DIOLINUXDBUSNETMANAGER_STATE_CONNECTED_SITE;    break;
              case NM_STATE_CONNECTED_GLOBAL  : state = DIOLINUXDBUSNETMANAGER_STATE_CONNECTED_GLOBAL;  break;
                                 default      : break; 
            }
        }   

      reply.Delete();

      message.Delete();
    }
    else 
    {
      XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[DBUS] Error create message [%s] [%s]"), message.GetIFace()->Get(), message.GetMethod()->Get());
    }

  return state;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXDBUSNETMANAGER::GetDevices(XVECTOR<DIOSTREAMDEVICEIP*>& devices)
* @brief      Get devices
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  devices : Devices pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSNETMANAGER::GetDevices(XVECTOR<DIOSTREAMDEVICEIP*>& devices)
{
  XVECTOR<XSTRING*> pathdevices;
  XVARIANT          value;
  XSTRING           valuestr;

  if(!dbus) return false;

  GetDevicePathList(pathdevices);  

  for(XDWORD c=0; c<pathdevices.GetSize(); c++)
    {    
      DIOSTREAMDEVICEIP* deviceIP =  GEN_NEW DIOSTREAMDEVICEIP();
      if(deviceIP)
        {      
          deviceIP->SetIndex(c);

          GetProperty(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_IFACE_DEVICE, pathdevices.Get(c)->Get(), NL("DeviceType") , value);  
          XDWORD devicetype = value;

          deviceIP->SetIPType(DIOSTREAMIPDEVICE_TYPE_UNKNOWN);

          switch(devicetype)
            {
              case NM_DEVICE_TYPE_UNKNOWN       : // unknown device
                                                  break;

              case NM_DEVICE_TYPE_GENERIC       : // generic support for unrecognized device types
                                                  deviceIP->SetIPType(DIOSTREAMIPDEVICE_TYPE_LOOPBACK);
                                                  break;

              case NM_DEVICE_TYPE_ETHERNET      : // a wired ethernet device 
                                                  deviceIP->SetIPType(DIOSTREAMIPDEVICE_TYPE_ETHERNET);
                                                  break;

              case NM_DEVICE_TYPE_WIFI          : // an 802.11 Wi-Fi device
                                                  deviceIP->SetIPType(DIOSTREAMIPDEVICE_TYPE_WIFI);
                                                  break;


              case NM_DEVICE_TYPE_UNUSED1       : // not used
              case NM_DEVICE_TYPE_UNUSED2       : // not used
              case NM_DEVICE_TYPE_BT            : // a Bluetooth device supporting PAN or DUN access protocols
              case NM_DEVICE_TYPE_OLPC_MESH     : // an OLPC XO mesh networking device
              case NM_DEVICE_TYPE_WIMAX         : // an 802.16e Mobile WiMAX broadband device
              case NM_DEVICE_TYPE_MODEM         : // a modem supporting analog telephone, CDMA/EVDO, GSM/UMTS, or LTE network access protocols
              case NM_DEVICE_TYPE_INFINIBAND    : // an IP-over-InfiniBand device
              case NM_DEVICE_TYPE_BOND          : // a bond master interface
              case NM_DEVICE_TYPE_VLAN          : // an 802.1Q VLAN interface
              case NM_DEVICE_TYPE_ADSL          : // ADSL modem
              case NM_DEVICE_TYPE_BRIDGE        : // a bridge master interface
              case NM_DEVICE_TYPE_TEAM          : // a team master interface
              case NM_DEVICE_TYPE_TUN           : // a TUN or TAP interface
              case NM_DEVICE_TYPE_IP_TUNNEL     : // a IP tunnel interface
              case NM_DEVICE_TYPE_MACVLAN       : // a MACVLAN interface
              case NM_DEVICE_TYPE_VXLAN         : // a VXLAN interface
              case NM_DEVICE_TYPE_VETH          : // a VETH interface
            //case NM_DEVICE_TYPE_MACSE         : // a MACsec interface
            //case NM_DEVICE_TYPE_DUMMY         : // a dummy interface                                                  
                                                  break;
              // case NM_DEVICE_TYPE_PPP           : // a PPP interface
              // deviceIP->SetIPType(DIOSTREAMIPDEVICE_TYPE_PPP);
              // break;
              // case NM_DEVICE_TYPE_OVS_INTERFACE : // a Open vSwitch interface
              // case NM_DEVICE_TYPE_OVS_PORT      : // a Open vSwitch port
              // case NM_DEVICE_TYPE_OVS_BRIDGE    : // a Open vSwitch bridge
              // case NM_DEVICE_TYPE_WPAN          : // a IEEE 802.15.4 (WPAN) MAC Layer Device
              // case NM_DEVICE_TYPE_6LOWPAN       : // 6LoWPAN interface
              // case NM_DEVICE_TYPE_WIREGUARD     : // a WireGuard interface
              // case NM_DEVICE_TYPE_WIFI_P2P      : // an 802.11 Wi-Fi P2P device. Since: 1.16.
              // case NM_DEVICE_TYPE_VRF           : // A VRF (Virtual Routing and Forwarding) interface. Since: 1.24.
              // break;
                                   default      : break; 
            }

          GetProperty(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_IFACE_DEVICE, pathdevices.Get(c)->Get(), NL("Interface"), value); 
          value.ToString(valuestr);
          deviceIP->GetName()->Set(valuestr.Get());
          value.Set();

          GetProperty(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_IFACE_DEVICE, pathdevices.Get(c)->Get(), NL("Udi") , value);  
          value.ToString(valuestr);
          deviceIP->GetResource()->Set(valuestr.Get());


          GetProperty(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_IFACE_DEVICE, pathdevices.Get(c)->Get(), NL("Ip4Config") , value);  
          value.ToString(valuestr);
          GetProperty(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_IFACE_IP4CONFIG, valuestr.Get(), NL("Gateway"), value);        
          GetProperty(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_IFACE_IP4CONFIG, valuestr.Get(), NL("AddressData"), value);  

          devices.Add(deviceIP);
        }          
    }       

  pathdevices.DeleteContents();
  pathdevices.DeleteAll();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXDBUSNETMANAGER::IsAvailable()
* @brief      Is available
* @ingroup    PLATFORM_LINUX
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSNETMANAGER::IsAvailable()
{
  bool hasowner = false;

  if(!dbus) return false;
  if(!dbus->NameHasOwner(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_DESTINATION, hasowner)) return false;

  return hasowner;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXDBUSNETMANAGER::Wifi_GetDevicePath(XCHAR* netinterface, XSTRING& devicepath)
* @brief      Wifi get device path
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  netinterface : Netinterface pointer to use.
* @param[out] devicepath : Devicepath value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSNETMANAGER::Wifi_GetDevicePath(XCHAR* netinterface, XSTRING& devicepath)
{
  XVECTOR<XSTRING*> pathdevices;
  XVARIANT          value;
  XSTRING           valuestr;
  bool              status = false;

  devicepath.Empty();

  if(!dbus) return false;
  if(!GetDevicePathList(pathdevices)) return false;

  for(XDWORD c=0; c<pathdevices.GetSize(); c++)
    {
      GetProperty(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_IFACE_DEVICE, pathdevices.Get(c)->Get(), NL("DeviceType"), value);

      if(((XDWORD)value) != DIOLINUXDBUSNETMANAGER_NM_DEVICE_TYPE_WIFI) continue;

      GetProperty(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_IFACE_DEVICE, pathdevices.Get(c)->Get(), NL("Interface"), value);
      value.ToString(valuestr);

      if(netinterface && netinterface[0])
        {
          if(valuestr.Compare(netinterface, true)) continue;
        }

      devicepath = pathdevices.Get(c)->Get();
      status     = true;
      break;
    }

  pathdevices.DeleteContents();
  pathdevices.DeleteAll();

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXDBUSNETMANAGER::Wifi_Scan(XCHAR* netinterface, XVECTOR<DIOSTREAMDEVICEWIFI*>& devices)
* @brief      Wifi scan
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  netinterface : Netinterface pointer to use.
* @param[out] devices : Devices pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSNETMANAGER::Wifi_Scan(XCHAR* netinterface, XVECTOR<DIOSTREAMDEVICEWIFI*>& devices)
{
  XSTRING           devicepath;
  XVECTOR<XSTRING*> accesspoints;
  bool              status = false;

  devices.DeleteContents();
  devices.DeleteAll();

  if(!Wifi_GetDevicePath(netinterface, devicepath)) return false;

  Wifi_RequestScan(devicepath.Get());

  GEN_XSLEEP.Seconds(DIOLINUXDBUSNETMANAGER_WIFI_SCAN_TIMEOUT);

  if(!Wifi_GetAccessPointPaths(devicepath.Get(), accesspoints)) return false;

  for(XDWORD c=0; c<accesspoints.GetSize(); c++)
    {
      DIOSTREAMDEVICEWIFI* device = GEN_NEW DIOSTREAMDEVICEWIFI();
      if(!device) continue;

      device->SetIndex((int)c);

      if(Wifi_FillDevice(accesspoints.Get(c)->Get(), device))
        {
          devices.Add(device);
          status = true;
        }
       else
        {
          GEN_DELETE device;
        }
    }

  accesspoints.DeleteContents();
  accesspoints.DeleteAll();

  if(!accesspoints.GetSize() && !devices.GetSize()) status = true;

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXDBUSNETMANAGER::Wifi_Connect(XCHAR* netinterface, XCHAR* SSID, XCHAR* password, bool serialize)
* @brief      Wifi connect
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  netinterface : Netinterface pointer to use.
* @param[in]  SSID : SSID pointer to use.
* @param[in]  password : Password text.
* @param[in]  serialize : Serialize value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSNETMANAGER::Wifi_Connect(XCHAR* netinterface, XCHAR* SSID, XCHAR* password, bool serialize)
{
  XSTRING devicepath;
  XSTRING accesspointpath;

  if(!SSID) return false;
  if(!Wifi_GetDevicePath(netinterface, devicepath)) return false;

  Wifi_RequestScan(devicepath.Get());
  GEN_XSLEEP.Seconds(2);

  if(!Wifi_FindAccessPoint(devicepath.Get(), SSID, accesspointpath)) accesspointpath = NL("/");

  if(!Wifi_AddAndActivate(devicepath.Get(), accesspointpath.Get(), SSID, password, serialize)) return false;

  return Wifi_WaitActivated(devicepath.Get());
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXDBUSNETMANAGER::Wifi_Disconnect(XCHAR* netinterface)
* @brief      Wifi disconnect
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  netinterface : Netinterface pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSNETMANAGER::Wifi_Disconnect(XCHAR* netinterface)
{
  DIOLINUXDBUS_MESSAGE message;
  DIOLINUXDBUS_MESSAGE reply;
  XSTRING              devicepath;
  bool                 status = false;

  if(!dbus) return false;
  if(!Wifi_GetDevicePath(netinterface, devicepath)) return false;

  message.GetDestination()->Set(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_DESTINATION);
  message.GetPath()->Set(devicepath.Get());
  message.GetIFace()->Set(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_IFACE_DEVICE);
  message.GetMethod()->Set(NL("Disconnect"));

  status = message.Create();
  if(status)
    {
      status = dbus->CallMethod(message, reply);
      reply.Delete();
      message.Delete();
    }

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXDBUSNETMANAGER::Wifi_IsDisconnected(XCHAR* netinterface)
* @brief      Wifi is disconnected
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  netinterface : Netinterface pointer to use.
* 
* @return     bool : true if the condition is met; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSNETMANAGER::Wifi_IsDisconnected(XCHAR* netinterface)
{
  XSTRING  devicepath;
  XVARIANT value;

  if(!Wifi_GetDevicePath(netinterface, devicepath)) return true;

  if(!GetProperty(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_IFACE_DEVICE, devicepath.Get(), NL("State"), value)) return true;

  if(((XDWORD)value) == DIOLINUXDBUSNETMANAGER_NM_DEVICE_STATE_ACTIVATED) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXDBUSNETMANAGER::Wifi_GetRSSI(XCHAR* netinterface, int& rssi)
* @brief      Wifi get RSSI
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  netinterface : Netinterface pointer to use.
* @param[out] rssi : Rssi value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSNETMANAGER::Wifi_GetRSSI(XCHAR* netinterface, int& rssi)
{
  XSTRING  devicepath;
  XVARIANT value;
  XSTRING  accesspointpath;
  XBYTE    strength = 0;

  rssi = 0;

  if(Wifi_IsDisconnected(netinterface)) return false;
  if(!Wifi_GetDevicePath(netinterface, devicepath)) return false;

  if(!GetProperty(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_IFACE_WIRELESS, devicepath.Get(), NL("ActiveAccessPoint"), value)) return false;

  value.ToString(accesspointpath);
  if(accesspointpath.IsEmpty()) return false;
  if(!accesspointpath.Compare(NL("/"), true)) return false;

  if(!GetProperty(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_IFACE_ACCESSPOINT, accesspointpath.Get(), NL("Strength"), value)) return false;

  strength = (XBYTE)((int)value);
  rssi     = ((int)strength / 2) - 100;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXDBUSNETMANAGER::Signal_Add(XCHAR* type, XCHAR* name)
* @brief      Signal add
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  type : Type value.
* @param[in]  name : Name to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSNETMANAGER::Signal_Add(XCHAR* type, XCHAR* name)
{
  if(!dbus)                 return false;
  if(!dbus->IsConnected())  return false;  

  return dbus->Signal_Add(type, name);  
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXDBUSNETMANAGER::Signal_Add(XSTRING& type, XSTRING& name)
* @brief      Signal add
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  type : Type value.
* @param[in]  name : Name to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSNETMANAGER::Signal_Add(XSTRING& type, XSTRING& name)
{
  return Signal_Add(type.Get(), name.Get());
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXDBUSNETMANAGER::End()
* @brief      End the object
* @ingroup    PLATFORM_LINUX
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSNETMANAGER::End()
{
  if(dbus)
    {
      UnSubscribeEvent(DIOLINUXDBUS_XEVENT_TYPE_SIGNAL  , dbus);    

      dbus->End();            
      GEN_DELETE dbus;

      dbus = NULL;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXDBUSNETMANAGER::GetDevicePathList(XVECTOR<XSTRING*>& pathdevices)
* @brief      Get device path list
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  pathdevices : Pathdevices pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSNETMANAGER::GetDevicePathList(XVECTOR<XSTRING*>& pathdevices)  
{
  DIOLINUXDBUS_MESSAGE  message;  
  DIOLINUXDBUS_MESSAGE  reply;   
  bool                  status  = false;

  pathdevices.DeleteContents();
  pathdevices.DeleteAll();

  message.GetDestination()->Set(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_DESTINATION);
  message.GetPath()->Set(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_PATH);
  message.GetIFace()->Set(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_IFACE_MAIN);

  message.GetMethod()->Set(NL("GetDevices"));

  status = message.Create();
  if(!status) return false;

  status = dbus->CallMethod(message, reply);                       
  if(status)
    {       
      status = reply.GetResult(pathdevices);
      if(status)
        {         
          for(int c=0; c<pathdevices.GetSize(); c++)
            {
              XTRACE_PRINTCOLOR((status?XTRACE_COLOR_BLUE:XTRACE_COLOR_RED), NL("%s"), pathdevices.Get(c)->Get());
            }          
        }
       else
        {
          XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[DBUS] Error get result ..."));    
        } 

      reply.Delete();
    }   

  message.Delete();

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXDBUSNETMANAGER::GetProperty(XCHAR* iface, XCHAR* pathdevice, XCHAR* propertyname, XVARIANT& result)
* @brief      Get property
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  iface : Iface pointer to use.
* @param[in]  pathdevice : Pathdevice pointer to use.
* @param[in]  propertyname : Propertyname pointer to use.
* @param[in]  result : Output result.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSNETMANAGER::GetProperty(XCHAR* iface, XCHAR* pathdevice, XCHAR* propertyname, XVARIANT& result)
{
  DIOLINUXDBUS_MESSAGE  message;  
  DIOLINUXDBUS_MESSAGE  reply; 
  bool                  status  = false;

  message.GetDestination()->Set(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_DESTINATION);
  message.GetPath()->Set(pathdevice);
  message.GetIFace()->Set(DIOLINUXDBUS_IFACE_PROPERTIES);
  message.GetMethod()->Set("Get");

  status = message.Create();
  if(status) 
    {  
      DIOLINUXDBUS_ARGUMENTS arg_in(true, &message);

      arg_in.AppendIterator(iface);
      arg_in.AppendIterator(propertyname);

      status = dbus->CallMethod(message, reply);                       
      if(status)
        {    
          DIOLINUXDBUS_ARGUMENTS arg_out(false, &reply);   

          arg_out.GetResultInteractor(result);

          //--------------------------------------------------------------------          

          switch(result.GetType())
            {
              case XVARIANT_TYPE_NULL           : break;

              case XVARIANT_TYPE_INTEGER        : { XDWORD value;
                                                    value = (XDWORD)result;

                                                    XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, NL("Property INTEGER : %08X"), value);      
                                                  } 
                                                  break;

              case XVARIANT_TYPE_DOUBLEINTEGER  :
              case XVARIANT_TYPE_FLOAT          :
              case XVARIANT_TYPE_DOUBLE         : break;

              case XVARIANT_TYPE_CHAR           : 
              case XVARIANT_TYPE_XCHAR          : 
              case XVARIANT_TYPE_STRING         : { XSTRING value;
                                                    result.ToString(value);

                                                    XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, NL("Property STRING : %s"), value.Get());      
                                                  } 
                                                  break;

              case XVARIANT_TYPE_DATE           :
              case XVARIANT_TYPE_TIME           :
              case XVARIANT_TYPE_DATETIME       : break;

                                   default      : break; 
            }           

          //--------------------------------------------------------------------

        }
    }

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXDBUSNETMANAGER::Wifi_RequestScan(XCHAR* devicepath)
* @brief      Wifi request scan
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  devicepath : Devicepath pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSNETMANAGER::Wifi_RequestScan(XCHAR* devicepath)
{
  DIOLINUXDBUS_MESSAGE message;
  DIOLINUXDBUS_MESSAGE reply;
  bool                 status = false;

  if(!dbus)       return false;
  if(!devicepath) return false;

  message.GetDestination()->Set(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_DESTINATION);
  message.GetPath()->Set(devicepath);
  message.GetIFace()->Set(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_IFACE_WIRELESS);
  message.GetMethod()->Set(NL("RequestScan"));

  status = message.Create();
  if(status)
    {
      DIOLINUXDBUS_ARGUMENTS arguments(true, &message);
      DBusMessageIter        dictiter;

      arguments.OpenContainer(DBUS_TYPE_ARRAY, NL("{sv}"), dictiter);
      arguments.CloseContainer(dictiter);

      status = dbus->CallMethod(message, reply);
      reply.Delete();
      message.Delete();
    }

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXDBUSNETMANAGER::Wifi_GetAccessPointPaths(XCHAR* devicepath, XVECTOR<XSTRING*>& accesspoints)
* @brief      Wifi get access point paths
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  devicepath : Devicepath pointer to use.
* @param[out] accesspoints : Accesspoints pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSNETMANAGER::Wifi_GetAccessPointPaths(XCHAR* devicepath, XVECTOR<XSTRING*>& accesspoints)
{
  DIOLINUXDBUS_MESSAGE message;
  DIOLINUXDBUS_MESSAGE reply;
  bool                 status = false;

  accesspoints.DeleteContents();
  accesspoints.DeleteAll();

  if(!dbus)       return false;
  if(!devicepath) return false;

  message.GetDestination()->Set(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_DESTINATION);
  message.GetPath()->Set(devicepath);
  message.GetIFace()->Set(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_IFACE_WIRELESS);
  message.GetMethod()->Set(NL("GetAccessPoints"));

  status = message.Create();
  if(!status) return false;

  status = dbus->CallMethod(message, reply);
  if(status) status = reply.GetResult(accesspoints);

  reply.Delete();
  message.Delete();

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXDBUSNETMANAGER::Wifi_FillDevice(XCHAR* accesspointpath, DIOSTREAMDEVICEWIFI* device)
* @brief      Wifi fill device
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  accesspointpath : Accesspointpath pointer to use.
* @param[in]  device : Device pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSNETMANAGER::Wifi_FillDevice(XCHAR* accesspointpath, DIOSTREAMDEVICEWIFI* device)
{
  DIOLINUXDBUS_PROPERTIES properties;
  XBUFFER                 ssid;
  XSTRING                 hwaddress;
  XSTRING                 name;
  int                     strength = 0;
  XDWORD                  flags    = 0;
  XDWORD                  wpaflags = 0;
  XDWORD                  rsnflags = 0;

  if(!dbus)            return false;
  if(!accesspointpath) return false;
  if(!device)          return false;

  if(!dbus->Properties_GetAll(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_DESTINATION, accesspointpath, DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_IFACE_ACCESSPOINT, properties)) return false;

  properties.Get(NL("Ssid"), ssid);
  properties.Get(NL("HwAddress"), hwaddress);
  properties.Get(NL("Strength"), strength);
  properties.Get(NL("Flags"), flags);
  properties.Get(NL("WpaFlags"), wpaflags);
  properties.Get(NL("RsnFlags"), rsnflags);

  if(ssid.GetSize())
    {
      name.ConvertFromUTF8(ssid);
    }
   else
    {
      name = hwaddress;
    }

  device->GetName()->Set(name);
  device->GetMAC()->Set(hwaddress);
  device->SetTransmisionPower((strength / 2) - 100);
  device->SetHasSecurity((flags & 0x1) || wpaflags || rsnflags);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXDBUSNETMANAGER::Wifi_FindAccessPoint(XCHAR* devicepath, XCHAR* SSID, XSTRING& accesspointpath)
* @brief      Wifi find access point
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  devicepath : Devicepath pointer to use.
* @param[in]  SSID : SSID pointer to use.
* @param[out] accesspointpath : Accesspointpath value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSNETMANAGER::Wifi_FindAccessPoint(XCHAR* devicepath, XCHAR* SSID, XSTRING& accesspointpath)
{
  XVECTOR<XSTRING*> accesspoints;
  bool              status = false;

  accesspointpath.Empty();

  if(!SSID) return false;
  if(!Wifi_GetAccessPointPaths(devicepath, accesspoints)) return false;

  for(XDWORD c=0; c<accesspoints.GetSize(); c++)
    {
      DIOSTREAMDEVICEWIFI device;

      if(!Wifi_FillDevice(accesspoints.Get(c)->Get(), &device)) continue;
      if(device.GetName()->Compare(SSID, true)) continue;

      accesspointpath = accesspoints.Get(c)->Get();
      status          = true;
      break;
    }

  accesspoints.DeleteContents();
  accesspoints.DeleteAll();

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXDBUSNETMANAGER::Wifi_AddAndActivate(XCHAR* devicepath, XCHAR* accesspointpath, XCHAR* SSID, XCHAR* password, bool serialize)
* @brief      Wifi add and activate
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  devicepath : Devicepath pointer to use.
* @param[in]  accesspointpath : Accesspointpath pointer to use.
* @param[in]  SSID : SSID pointer to use.
* @param[in]  password : Password text.
* @param[in]  serialize : Serialize value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSNETMANAGER::Wifi_AddAndActivate(XCHAR* devicepath, XCHAR* accesspointpath, XCHAR* SSID, XCHAR* password, bool serialize)
{
  DIOLINUXDBUS_MESSAGE message;
  DIOLINUXDBUS_MESSAGE reply;
  DBusMessageIter      iter;
  DBusMessageIter      settingiter;
  DBusMessageIter      dictiter;
  DBusMessageIter      variantiter;
  DBusMessageIter      arrayiter;
  XBUFFER              ssidutf8;
  XSTRING              ssidstring;
  XSTRING              passwordstring;
  XSTRING              typestring;
  XSTRING              modestring;
  XSTRING              keymgmt;
  bool                 status = false;

  if(!dbus)       return false;
  if(!devicepath) return false;
  if(!SSID)       return false;

  ssidstring     = SSID;
  passwordstring = password;
  typestring     = NL("802-11-wireless");
  modestring     = NL("infrastructure");
  keymgmt        = password ? NL("wpa-psk") : NL("none");

  ssidstring.ConvertToUTF8(ssidutf8, false);

  message.GetDestination()->Set(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_DESTINATION);
  message.GetPath()->Set(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_PATH);
  message.GetIFace()->Set(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_IFACE_MAIN);
  message.GetMethod()->Set(NL("AddAndActivateConnection"));

  status = message.Create();
  if(!status) return false;

  dbus_message_iter_init_append(message.GetHandler(), &iter);

  dbus_message_iter_open_container(&iter, DBUS_TYPE_ARRAY, "{sa{sv}}", &settingiter);

  {
    DBusMessageIter entryiter;
    DBusMessageIter inneriter;
    const char*     keyconnection = "connection";
    const char*     keytype       = "type";
    const char*     keyid         = "id";
    const char*     keyauto       = "autoconnect";
    const char*     keyiface      = "interface-name";
    XBUFFER         idascii;
    XBUFFER         typeascii;
    char*           idptr;
    char*           typeptr;
    dbus_bool_t     autoconnect = serialize ? TRUE : FALSE;

    ssidstring.ConvertToASCII(idascii);
    typestring.ConvertToASCII(typeascii);
    idptr   = idascii.GetPtrChar();
    typeptr = typeascii.GetPtrChar();

    dbus_message_iter_open_container(&settingiter, DBUS_TYPE_DICT_ENTRY, NULL, &entryiter);
    dbus_message_iter_append_basic(&entryiter, DBUS_TYPE_STRING, &keyconnection);
    dbus_message_iter_open_container(&entryiter, DBUS_TYPE_ARRAY, "{sv}", &inneriter);

    dbus_message_iter_open_container(&inneriter, DBUS_TYPE_DICT_ENTRY, NULL, &dictiter);
    dbus_message_iter_append_basic(&dictiter, DBUS_TYPE_STRING, &keytype);
    dbus_message_iter_open_container(&dictiter, DBUS_TYPE_VARIANT, "s", &variantiter);
    dbus_message_iter_append_basic(&variantiter, DBUS_TYPE_STRING, &typeptr);
    dbus_message_iter_close_container(&dictiter, &variantiter);
    dbus_message_iter_close_container(&inneriter, &dictiter);

    dbus_message_iter_open_container(&inneriter, DBUS_TYPE_DICT_ENTRY, NULL, &dictiter);
    dbus_message_iter_append_basic(&dictiter, DBUS_TYPE_STRING, &keyid);
    dbus_message_iter_open_container(&dictiter, DBUS_TYPE_VARIANT, "s", &variantiter);
    dbus_message_iter_append_basic(&variantiter, DBUS_TYPE_STRING, &idptr);
    dbus_message_iter_close_container(&dictiter, &variantiter);
    dbus_message_iter_close_container(&inneriter, &dictiter);

    dbus_message_iter_open_container(&inneriter, DBUS_TYPE_DICT_ENTRY, NULL, &dictiter);
    dbus_message_iter_append_basic(&dictiter, DBUS_TYPE_STRING, &keyauto);
    dbus_message_iter_open_container(&dictiter, DBUS_TYPE_VARIANT, "b", &variantiter);
    dbus_message_iter_append_basic(&variantiter, DBUS_TYPE_BOOLEAN, &autoconnect);
    dbus_message_iter_close_container(&dictiter, &variantiter);
    dbus_message_iter_close_container(&inneriter, &dictiter);

    dbus_message_iter_close_container(&entryiter, &inneriter);
    dbus_message_iter_close_container(&settingiter, &entryiter);
  }

  {
    DBusMessageIter entryiter;
    DBusMessageIter inneriter;
    const char*     keywireless = "802-11-wireless";
    const char*     keyssid     = "ssid";
    const char*     keymode     = "mode";
    XBUFFER         modeascii;
    char*           modeptr;
    XBYTE*          ssiddata;
    int             ssidsize;

    modestring.ConvertToASCII(modeascii);
    modeptr  = modeascii.GetPtrChar();
    ssiddata = ssidutf8.Get();
    ssidsize = (int)ssidutf8.GetSize();

    dbus_message_iter_open_container(&settingiter, DBUS_TYPE_DICT_ENTRY, NULL, &entryiter);
    dbus_message_iter_append_basic(&entryiter, DBUS_TYPE_STRING, &keywireless);
    dbus_message_iter_open_container(&entryiter, DBUS_TYPE_ARRAY, "{sv}", &inneriter);

    dbus_message_iter_open_container(&inneriter, DBUS_TYPE_DICT_ENTRY, NULL, &dictiter);
    dbus_message_iter_append_basic(&dictiter, DBUS_TYPE_STRING, &keyssid);
    dbus_message_iter_open_container(&dictiter, DBUS_TYPE_VARIANT, "ay", &variantiter);
    dbus_message_iter_open_container(&variantiter, DBUS_TYPE_ARRAY, "y", &arrayiter);
    if(ssiddata && ssidsize) dbus_message_iter_append_fixed_array(&arrayiter, DBUS_TYPE_BYTE, &ssiddata, ssidsize);
    dbus_message_iter_close_container(&variantiter, &arrayiter);
    dbus_message_iter_close_container(&dictiter, &variantiter);
    dbus_message_iter_close_container(&inneriter, &dictiter);

    dbus_message_iter_open_container(&inneriter, DBUS_TYPE_DICT_ENTRY, NULL, &dictiter);
    dbus_message_iter_append_basic(&dictiter, DBUS_TYPE_STRING, &keymode);
    dbus_message_iter_open_container(&dictiter, DBUS_TYPE_VARIANT, "s", &variantiter);
    dbus_message_iter_append_basic(&variantiter, DBUS_TYPE_STRING, &modeptr);
    dbus_message_iter_close_container(&dictiter, &variantiter);
    dbus_message_iter_close_container(&inneriter, &dictiter);

    dbus_message_iter_close_container(&entryiter, &inneriter);
    dbus_message_iter_close_container(&settingiter, &entryiter);
  }

  if(password && password[0])
    {
      DBusMessageIter entryiter;
      DBusMessageIter inneriter;
      const char*     keysecurity = "802-11-wireless-security";
      const char*     keymgmtname = "key-mgmt";
      const char*     keypsk      = "psk";
      XBUFFER         keymgascii;
      XBUFFER         pskascii;
      char*           keymgmtptr;
      char*           pskptr;

      keymgmt.ConvertToASCII(keymgascii);
      passwordstring.ConvertToASCII(pskascii);
      keymgmtptr = keymgascii.GetPtrChar();
      pskptr     = pskascii.GetPtrChar();

      dbus_message_iter_open_container(&settingiter, DBUS_TYPE_DICT_ENTRY, NULL, &entryiter);
      dbus_message_iter_append_basic(&entryiter, DBUS_TYPE_STRING, &keysecurity);
      dbus_message_iter_open_container(&entryiter, DBUS_TYPE_ARRAY, "{sv}", &inneriter);

      dbus_message_iter_open_container(&inneriter, DBUS_TYPE_DICT_ENTRY, NULL, &dictiter);
      dbus_message_iter_append_basic(&dictiter, DBUS_TYPE_STRING, &keymgmtname);
      dbus_message_iter_open_container(&dictiter, DBUS_TYPE_VARIANT, "s", &variantiter);
      dbus_message_iter_append_basic(&variantiter, DBUS_TYPE_STRING, &keymgmtptr);
      dbus_message_iter_close_container(&dictiter, &variantiter);
      dbus_message_iter_close_container(&inneriter, &dictiter);

      dbus_message_iter_open_container(&inneriter, DBUS_TYPE_DICT_ENTRY, NULL, &dictiter);
      dbus_message_iter_append_basic(&dictiter, DBUS_TYPE_STRING, &keypsk);
      dbus_message_iter_open_container(&dictiter, DBUS_TYPE_VARIANT, "s", &variantiter);
      dbus_message_iter_append_basic(&variantiter, DBUS_TYPE_STRING, &pskptr);
      dbus_message_iter_close_container(&dictiter, &variantiter);
      dbus_message_iter_close_container(&inneriter, &dictiter);

      dbus_message_iter_close_container(&entryiter, &inneriter);
      dbus_message_iter_close_container(&settingiter, &entryiter);
    }

  {
    DBusMessageIter entryiter;
    DBusMessageIter inneriter;
    const char*     keyipv4   = "ipv4";
    const char*     keymethod = "method";
    const char*     methodptr = "auto";

    dbus_message_iter_open_container(&settingiter, DBUS_TYPE_DICT_ENTRY, NULL, &entryiter);
    dbus_message_iter_append_basic(&entryiter, DBUS_TYPE_STRING, &keyipv4);
    dbus_message_iter_open_container(&entryiter, DBUS_TYPE_ARRAY, "{sv}", &inneriter);

    dbus_message_iter_open_container(&inneriter, DBUS_TYPE_DICT_ENTRY, NULL, &dictiter);
    dbus_message_iter_append_basic(&dictiter, DBUS_TYPE_STRING, &keymethod);
    dbus_message_iter_open_container(&dictiter, DBUS_TYPE_VARIANT, "s", &variantiter);
    dbus_message_iter_append_basic(&variantiter, DBUS_TYPE_STRING, &methodptr);
    dbus_message_iter_close_container(&dictiter, &variantiter);
    dbus_message_iter_close_container(&inneriter, &dictiter);

    dbus_message_iter_close_container(&entryiter, &inneriter);
    dbus_message_iter_close_container(&settingiter, &entryiter);
  }

  dbus_message_iter_close_container(&iter, &settingiter);

  {
    XBUFFER deviceascii;
    XBUFFER apascii;
    XSTRING devicepathstring;
    XSTRING accesspointstring;
    char*   deviceptr;
    char*   apptr;

    devicepathstring   = devicepath;
    accesspointstring  = accesspointpath ? accesspointpath : NL("/");
    devicepathstring.ConvertToASCII(deviceascii);
    accesspointstring.ConvertToASCII(apascii);
    deviceptr = deviceascii.GetPtrChar();
    apptr     = apascii.GetPtrChar();

    dbus_message_iter_append_basic(&iter, DBUS_TYPE_OBJECT_PATH, &deviceptr);
    dbus_message_iter_append_basic(&iter, DBUS_TYPE_OBJECT_PATH, &apptr);
  }

  status = dbus->CallMethod(message, reply);

  reply.Delete();
  message.Delete();

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXDBUSNETMANAGER::Wifi_WaitActivated(XCHAR* devicepath)
* @brief      Wifi wait activated
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  devicepath : Devicepath pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSNETMANAGER::Wifi_WaitActivated(XCHAR* devicepath)
{
  XTIMER*  xtimer = NULL;
  XVARIANT value;
  bool     status = false;

  if(!devicepath) return false;

  xtimer = GEN_XFACTORY.CreateTimer();
  if(!xtimer) return false;

  while(xtimer->GetMeasureSeconds() <= DIOLINUXDBUSNETMANAGER_WIFI_CONNECT_TIMEOUT)
    {
      if(GetProperty(DIOLINUXDBUSNETMANAGER_DEFAULT_DBUS_IFACE_DEVICE, devicepath, NL("State"), value))
        {
          if(((XDWORD)value) == DIOLINUXDBUSNETMANAGER_NM_DEVICE_STATE_ACTIVATED)
            {
              status = true;
              break;
            }
        }

      GEN_XSLEEP.MilliSeconds(200);
    }

  GEN_XFACTORY.DeleteTimer(xtimer);

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOLINUXDBUSNETMANAGER::HandleEvent_Signal(DIOLINUXDBUS_XEVENT* event)
* @brief      Handle event signal
* @note       INTERNAL
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  event : Event to process.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXDBUSNETMANAGER::HandleEvent_Signal(DIOLINUXDBUS_XEVENT* event)
{  
  switch(event->GetEventType())
    {
      case DIOLINUXDBUS_XEVENT_TYPE_SIGNAL      : { DIOLINUXDBUS_SIGNAL* signal = event->GetSignal();
                                                    if(signal)
                                                      { 
                                                        XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, NL("[Network Manager] Signal [%s] [%s]"), signal->GetType()->Get(), signal->GetName()->Get()); 
                                                      }
                                                  }
                                                  break;

                                   default      : break; 
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOLINUXDBUSNETMANAGER::HandleEvent(XEVENT* xevent)
* @brief      Handle event
* @note       INTERNAL
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  xevent : Xevent pointer to use.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXDBUSNETMANAGER::HandleEvent(XEVENT* xevent)
{
  if(!xevent) return;

  switch(xevent->GetEventFamily())
    {
      case XEVENT_TYPE_LINUX_DBUS      : { DIOLINUXDBUS_XEVENT* event = (DIOLINUXDBUS_XEVENT*)xevent;
                                           if(!event) return;

                                           HandleEvent_Signal(event);                                            
                                         }
                                         break;

                          default      : break; 

    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOLINUXDBUSNETMANAGER::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXDBUSNETMANAGER::Clean()
{
  dbus      = NULL;

  dbus_destination.Empty();
  dbus_path.Empty();
}

