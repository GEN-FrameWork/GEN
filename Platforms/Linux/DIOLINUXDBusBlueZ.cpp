/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOLINUXDBusBlueZ.cpp
* 
* @class      DIOLINUXDBUSBLUEZ
* @brief      LINUX Data Input/Output DBus BlueZ class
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


#if defined(DIO_ACTIVE) && defined(LINUX_DIO_DBUS_ACTIVE)


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOLINUXDBusBlueZ.h"

#include "XFactory.h"
#include "XTrace.h"
#include "XSleep.h"
#include "XVariant.h"
#include "XThreadCollected.h"

#include "DIOLINUXDBus_XEvent.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXDBUSBLUEZ_AGENT::DIOLINUXDBUSBLUEZ_AGENT()
* @brief      Constructor of class
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUSBLUEZ_AGENT::DIOLINUXDBUSBLUEZ_AGENT()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXDBUSBLUEZ_AGENT::~DIOLINUXDBUSBLUEZ_AGENT()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUSBLUEZ_AGENT::~DIOLINUXDBUSBLUEZ_AGENT()
{
  UnRegister();

  if(xmutex)
    {
      GEN_XFACTORY.Delete_Mutex(xmutex);
      xmutex = NULL;
    }

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXDBUSBLUEZ_AGENT& DIOLINUXDBUSBLUEZ_AGENT::GetInstance()
* @brief      Get instance
* @ingroup    PLATFORM_LINUX
*
* @return     DIOLINUXDBUSBLUEZ_AGENT& : Requested value.
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUSBLUEZ_AGENT& DIOLINUXDBUSBLUEZ_AGENT::GetInstance()
{
  static DIOLINUXDBUSBLUEZ_AGENT instance;

  return instance;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ_AGENT::AddRef()
* @brief      Add reference
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ_AGENT::AddRef()
{
  if(!xmutex) xmutex = GEN_XFACTORY.Create_Mutex();
  if(!xmutex) return false;

  xmutex->Lock();

  if(refcount == 0)
    {
      if(!Register())
        {
          xmutex->UnLock();
          return false;
        }
    }

  refcount++;
  xmutex->UnLock();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ_AGENT::Release()
* @brief      Release
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ_AGENT::Release()
{
  if(!xmutex) return true;

  xmutex->Lock();

  if(refcount > 0) refcount--;
  if(refcount == 0) UnRegister();

  xmutex->UnLock();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ_AGENT::Register()
* @brief      Register
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ_AGENT::Register()
{
  DIOLINUXDBUS_MESSAGE message;
  DIOLINUXDBUS_MESSAGE reply;
  bool                 status = false;

  if(registered) return true;

  dbus = GEN_NEW DIOLINUXDBUS();
  if(!dbus) return false;

  if(!dbus->Ini(DBUS_BUS_SYSTEM))
    {
      UnRegister();
      return false;
    }

  if(!dbus->Object_Register(DIOLINUXDBUSBLUEZ_AGENTPATH, this))
    {
      UnRegister();
      return false;
    }

  message.GetDestination()->Set(DIOLINUXDBUSBLUEZ_DESTINATION);
  message.GetPath()->Set(NL("/org/bluez"));
  message.GetIFace()->Set(DIOLINUXDBUSBLUEZ_IFACE_AGENTMANAGER);
  message.GetMethod()->Set(NL("RegisterAgent"));

  if(!message.Create())
    {
      UnRegister();
      return false;
    }

  DIOLINUXDBUS_ARGUMENTS arguments(true, &message);
  arguments.AppendIteratorObjectPath(DIOLINUXDBUSBLUEZ_AGENTPATH);
  arguments.AppendIterator(NL("NoInputNoOutput"));

  status = dbus->CallMethod(message, reply);
  reply.Delete();
  message.Delete();

  if(!status)
    {
      UnRegister();
      return false;
    }

  message.GetDestination()->Set(DIOLINUXDBUSBLUEZ_DESTINATION);
  message.GetPath()->Set(NL("/org/bluez"));
  message.GetIFace()->Set(DIOLINUXDBUSBLUEZ_IFACE_AGENTMANAGER);
  message.GetMethod()->Set(NL("RequestDefaultAgent"));

  if(!message.Create())
    {
      UnRegister();
      return false;
    }

  DIOLINUXDBUS_ARGUMENTS argumentsdefault(true, &message);
  argumentsdefault.AppendIteratorObjectPath(DIOLINUXDBUSBLUEZ_AGENTPATH);

  status = dbus->CallMethod(message, reply);
  reply.Delete();
  message.Delete();

  registered = status;
  if(!registered) UnRegister();

  return registered;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ_AGENT::UnRegister()
* @brief      Unregister
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ_AGENT::UnRegister()
{
  DIOLINUXDBUS_MESSAGE message;
  DIOLINUXDBUS_MESSAGE reply;

  if(dbus && registered)
    {
      message.GetDestination()->Set(DIOLINUXDBUSBLUEZ_DESTINATION);
      message.GetPath()->Set(NL("/org/bluez"));
      message.GetIFace()->Set(DIOLINUXDBUSBLUEZ_IFACE_AGENTMANAGER);
      message.GetMethod()->Set(NL("UnregisterAgent"));

      if(message.Create())
        {
          DIOLINUXDBUS_ARGUMENTS arguments(true, &message);
          arguments.AppendIteratorObjectPath(DIOLINUXDBUSBLUEZ_AGENTPATH);
          dbus->CallMethod(message, reply);
          reply.Delete();
          message.Delete();
        }
    }

  if(dbus)
    {
      dbus->End();
      GEN_DELETE dbus;
      dbus = NULL;
    }

  registered = false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ_AGENT::HandleMethod(DIOLINUXDBUS* dbus, DIOLINUXDBUS_MESSAGE& call, DIOLINUXDBUS_MESSAGE& reply)
* @brief      Handle method
* @ingroup    PLATFORM_LINUX
*
* @param[in]  dbus : dbus pointer to use.
* @param[in]  call : call reference.
* @param[in]  reply : reply reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ_AGENT::HandleMethod(DIOLINUXDBUS* dbus, DIOLINUXDBUS_MESSAGE& call, DIOLINUXDBUS_MESSAGE& reply)
{
  XSTRING method;

  if(!call.GetMethod()) return false;

  method = (*call.GetMethod());

  if(!reply.CreateReturn(call.GetHandler())) return false;

  if(!method.Compare(NL("RequestPinCode")))
    {
      DIOLINUXDBUS_ARGUMENTS arguments(true, &reply);
      XSTRING                pinreply;

      if(xmutex) xmutex->Lock();
      pinreply = pin;
      if(xmutex) xmutex->UnLock();

      if(pinreply.IsEmpty()) pinreply = NL("0000");
      arguments.Append(pinreply.Get());
      return true;
    }

  if(!method.Compare(NL("RequestPasskey")))
    {
      DIOLINUXDBUS_ARGUMENTS arguments(true, &reply);
      arguments.Append((XDWORD)0);
      return true;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ_AGENT::SetPIN(XSTRING& pin)
* @brief      Set PIN
* @ingroup    PLATFORM_LINUX
*
* @param[in]  pin : pin reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ_AGENT::SetPIN(XSTRING& pin)
{
  if(!xmutex) xmutex = GEN_XFACTORY.Create_Mutex();
  if(!xmutex) return false;

  xmutex->Lock();
  this->pin = pin;
  xmutex->UnLock();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ_AGENT::ClearPIN()
* @brief      Clear PIN
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ_AGENT::ClearPIN()
{
  XSTRING empty;

  return SetPIN(empty);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOLINUXDBUSBLUEZ_AGENT::Clean()
* @brief      Clean
* @ingroup    PLATFORM_LINUX
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXDBUSBLUEZ_AGENT::Clean()
{
  dbus       = NULL;
  xmutex     = NULL;
  pin        = NL("0000");
  refcount   = 0;
  registered = false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXDBUSBLUEZ_DEVICE::DIOLINUXDBUSBLUEZ_DEVICE()
* @brief      Constructor of class
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUSBLUEZ_DEVICE::DIOLINUXDBUSBLUEZ_DEVICE()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXDBUSBLUEZ_DEVICE::~DIOLINUXDBUSBLUEZ_DEVICE()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUSBLUEZ_DEVICE::~DIOLINUXDBUSBLUEZ_DEVICE()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* DIOLINUXDBUSBLUEZ_DEVICE::GetPath()
* @brief      Get path
* @ingroup    PLATFORM_LINUX
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOLINUXDBUSBLUEZ_DEVICE::GetPath()
{
  return &path;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* DIOLINUXDBUSBLUEZ_DEVICE::GetAddress()
* @brief      Get address
* @ingroup    PLATFORM_LINUX
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOLINUXDBUSBLUEZ_DEVICE::GetAddress()
{
  return &address;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* DIOLINUXDBUSBLUEZ_DEVICE::GetName()
* @brief      Get name
* @ingroup    PLATFORM_LINUX
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOLINUXDBUSBLUEZ_DEVICE::GetName()
{
  return &name;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int DIOLINUXDBUSBLUEZ_DEVICE::GetRSSI()
* @brief      Get RSSI
* @ingroup    PLATFORM_LINUX
*
* @return     int : Requested value.
*
* --------------------------------------------------------------------------------------------------------------------*/
int DIOLINUXDBUSBLUEZ_DEVICE::GetRSSI()
{
  return rssi;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOLINUXDBUSBLUEZ_DEVICE::SetRSSI(int rssi)
* @brief      Set RSSI
* @ingroup    PLATFORM_LINUX
*
* @param[in]  rssi : rssi value.
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXDBUSBLUEZ_DEVICE::SetRSSI(int rssi)
{
  this->rssi = rssi;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ_DEVICE::IsConnected()
* @brief      Is connected
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ_DEVICE::IsConnected()
{
  return isconnected;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOLINUXDBUSBLUEZ_DEVICE::SetIsConnected(bool isconnected)
* @brief      Set is connected
* @ingroup    PLATFORM_LINUX
*
* @param[in]  isconnected : isconnected value.
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXDBUSBLUEZ_DEVICE::SetIsConnected(bool isconnected)
{
  this->isconnected = isconnected;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ_DEVICE::IsServicesResolved()
* @brief      Is services resolved
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ_DEVICE::IsServicesResolved()
{
  return isservicesresolved;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOLINUXDBUSBLUEZ_DEVICE::SetIsServicesResolved(bool isservicesresolved)
* @brief      Set is services resolved
* @ingroup    PLATFORM_LINUX
*
* @param[in]  isservicesresolved : isservicesresolved value.
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXDBUSBLUEZ_DEVICE::SetIsServicesResolved(bool isservicesresolved)
{
  this->isservicesresolved = isservicesresolved;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XBUFFER* DIOLINUXDBUSBLUEZ_DEVICE::GetAdvertisingData()
* @brief      Get advertising data
* @ingroup    PLATFORM_LINUX
*
* @return     XBUFFER* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
XBUFFER* DIOLINUXDBUSBLUEZ_DEVICE::GetAdvertisingData()
{
  return &advertisingdata;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XVECTOR<XSTRING*>* DIOLINUXDBUSBLUEZ_DEVICE::GetUUIDs()
* @brief      Get UUIDs
* @ingroup    PLATFORM_LINUX
*
* @return     XVECTOR<XSTRING*>* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
XVECTOR<XSTRING*>* DIOLINUXDBUSBLUEZ_DEVICE::GetUUIDs()
{
  return &uuids;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOLINUXDBUSBLUEZ_DEVICE::Clean()
* @brief      Clean
* @ingroup    PLATFORM_LINUX
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXDBUSBLUEZ_DEVICE::Clean()
{
  path.Empty();
  address.Empty();
  name.Empty();
  rssi                 = 0;
  isconnected          = false;
  isservicesresolved   = false;
  advertisingdata.Delete();
  uuids.DeleteContents();
  uuids.DeleteAll();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXDBUSBLUEZ::DIOLINUXDBUSBLUEZ()
* @brief      Constructor of class
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUSBLUEZ::DIOLINUXDBUSBLUEZ()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXDBUSBLUEZ::~DIOLINUXDBUSBLUEZ()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUSBLUEZ::~DIOLINUXDBUSBLUEZ()
{
  End();
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::Ini()
* @brief      Ini
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::Ini()
{
  End();

  dbus = GEN_NEW DIOLINUXDBUS();
  if(!dbus) return false;

  if(!dbus->Ini(DBUS_BUS_SYSTEM))
    {
      End();
      return false;
    }

  SubscribeEvent(DIOLINUXDBUS_XEVENT_TYPE_SIGNAL, dbus);

  dbus->Signal_Add(NL("org.freedesktop.DBus.ObjectManager"), NL("InterfacesAdded"));
  dbus->Signal_Add(NL("org.freedesktop.DBus.ObjectManager"), NL("InterfacesRemoved"));
  dbus->Signal_Add(NL("org.freedesktop.DBus.Properties")   , NL("PropertiesChanged"));

  if(!IsAvailable())
    {
      End();
      return false;
    }

  if(!GetAdapterPath(adapterpath))
    {
      End();
      return false;
    }

  if(!Adapter_IsPowered())
    {
      if(!Adapter_SetPowered(true) || !Adapter_IsPowered())
        {
          End();
          return false;
        }
    }

  if(!DIOLINUXDBUSBLUEZ_AGENT::GetInstance().AddRef())
    {
      End();
      return false;
    }

  agentacquired = true;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::End()
* @brief      End
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::End()
{
  if(agentacquired)
    {
      DIOLINUXDBUSBLUEZ_AGENT::GetInstance().Release();
      agentacquired = false;
    }

  if(dbus)
    {
      UnSubscribeEvent(DIOLINUXDBUS_XEVENT_TYPE_SIGNAL, dbus);
      dbus->End();
      GEN_DELETE dbus;
      dbus = NULL;
    }

  managedobjects.DeleteContents();
  managedobjects.DeleteAll();

  adapterpath.Empty();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::IsAvailable()
* @brief      Is available
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::IsAvailable()
{
  bool hasowner = false;

  if(!dbus) return false;
  if(!dbus->NameHasOwner(DIOLINUXDBUSBLUEZ_DESTINATION, hasowner)) return false;

  return hasowner;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXDBUS* DIOLINUXDBUSBLUEZ::GetDBus()
* @brief      Get DBus
* @ingroup    PLATFORM_LINUX
*
* @return     DIOLINUXDBUS* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUS* DIOLINUXDBUSBLUEZ::GetDBus()
{
  return dbus;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::RefreshManagedObjects()
* @brief      Refresh managed objects
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::RefreshManagedObjects()
{
  if(!dbus) return false;

  managedobjects.DeleteContents();
  managedobjects.DeleteAll();

  return dbus->ObjectManager_GetManagedObjects(DIOLINUXDBUSBLUEZ_DESTINATION, DIOLINUXDBUSBLUEZ_PATH, &managedobjects);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::GetAdapterPath(XSTRING& path)
* @brief      Get adapter path
* @ingroup    PLATFORM_LINUX
*
* @param[out]  path : path reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::GetAdapterPath(XSTRING& path)
{
  path.Empty();

  if(!RefreshManagedObjects()) return false;

  for(XDWORD c=0; c<managedobjects.GetSize(); c++)
    {
      DIOLINUXDBUS_MANAGEDOBJECT* object = managedobjects.Get(c);
      if(object && object->GetInterface(DIOLINUXDBUSBLUEZ_IFACE_ADAPTER))
        {
          path = (*object->GetPath());
          adapterpath = path;
          return true;
        }
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::Adapter_SetPowered(bool powered)
* @brief      Adapter set powered
* @ingroup    PLATFORM_LINUX
*
* @param[in]  powered : powered value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::Adapter_SetPowered(bool powered)
{
  XVARIANT value;

  if(!dbus || adapterpath.IsEmpty()) return false;

  value = powered;

  return dbus->Properties_Set(DIOLINUXDBUSBLUEZ_DESTINATION, adapterpath.Get(), DIOLINUXDBUSBLUEZ_IFACE_ADAPTER, NL("Powered"), value);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::Adapter_IsPowered()
* @brief      Adapter is powered
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::Adapter_IsPowered()
{
  XVARIANT value;
  bool     powered = false;

  if(!dbus || adapterpath.IsEmpty()) return false;

  if(!dbus->Properties_Get(DIOLINUXDBUSBLUEZ_DESTINATION, adapterpath.Get(), DIOLINUXDBUSBLUEZ_IFACE_ADAPTER, NL("Powered"), value)) return false;

  powered = (bool)value;

  return powered;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::Adapter_GetAddress(XSTRING& address)
* @brief      Adapter get address
* @ingroup    PLATFORM_LINUX
*
* @param[in]  address : address reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::Adapter_GetAddress(XSTRING& address)
{
  XVARIANT value;

  address.Empty();
  if(!dbus || adapterpath.IsEmpty()) return false;
  if(!dbus->Properties_Get(DIOLINUXDBUSBLUEZ_DESTINATION, adapterpath.Get(), DIOLINUXDBUSBLUEZ_IFACE_ADAPTER, NL("Address"), value)) return false;

  return value.ToString(address);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::Adapter_GetName(XSTRING& name)
* @brief      Adapter get name
* @ingroup    PLATFORM_LINUX
*
* @param[in]  name : name reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::Adapter_GetName(XSTRING& name)
{
  XVARIANT value;

  name.Empty();
  if(!dbus || adapterpath.IsEmpty()) return false;

  if(!dbus->Properties_Get(DIOLINUXDBUSBLUEZ_DESTINATION, adapterpath.Get(), DIOLINUXDBUSBLUEZ_IFACE_ADAPTER, NL("Name"), value))
    {
      if(!dbus->Properties_Get(DIOLINUXDBUSBLUEZ_DESTINATION, adapterpath.Get(), DIOLINUXDBUSBLUEZ_IFACE_ADAPTER, NL("Alias"), value)) return false;
    }

  return value.ToString(name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::Adapter_SetDiscoveryFilter(XCHAR* transport)
* @brief      Adapter set discovery filter
* @ingroup    PLATFORM_LINUX
*
* @param[in]  transport : transport pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::Adapter_SetDiscoveryFilter(XCHAR* transport)
{
  DIOLINUXDBUS_MESSAGE message;
  DIOLINUXDBUS_MESSAGE reply;
  DBusMessageIter      dictiter;
  XBUFFER              transportascii;
  bool                 status = false;
  XSTRING              transportstr;

  if(!dbus || adapterpath.IsEmpty() || !transport) return false;

  transportstr = transport;
  transportstr.ConvertToASCII(transportascii);
  if(!transportascii.GetPtrChar()) return false;

  message.GetDestination()->Set(DIOLINUXDBUSBLUEZ_DESTINATION);
  message.GetPath()->Set(adapterpath);
  message.GetIFace()->Set(DIOLINUXDBUSBLUEZ_IFACE_ADAPTER);
  message.GetMethod()->Set(NL("SetDiscoveryFilter"));

  if(!message.Create()) return false;

  DIOLINUXDBUS_ARGUMENTS arguments(true, &message);
  if(!arguments.OpenContainer(DBUS_TYPE_ARRAY, NL("{sv}"), dictiter))
    {
      message.Delete();
      return false;
    }

  {
    DBusMessageIter entryiter;
    DBusMessageIter variantiter;
    const char*     key = "Transport";
    const char*     val = transportascii.GetPtrChar();

    dbus_message_iter_open_container(&dictiter, DBUS_TYPE_DICT_ENTRY, NULL, &entryiter);
    dbus_message_iter_append_basic(&entryiter, DBUS_TYPE_STRING, &key);
    dbus_message_iter_open_container(&entryiter, DBUS_TYPE_VARIANT, "s", &variantiter);
    dbus_message_iter_append_basic(&variantiter, DBUS_TYPE_STRING, &val);
    dbus_message_iter_close_container(&entryiter, &variantiter);
    dbus_message_iter_close_container(&dictiter, &entryiter);
  }

  arguments.CloseContainer(dictiter);

  status = dbus->CallMethod(message, reply);

  reply.Delete();
  message.Delete();

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::Adapter_SetDiscoveryFilterLE()
* @brief      Adapter set discovery filter LE
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::Adapter_SetDiscoveryFilterLE()
{
  return Adapter_SetDiscoveryFilter(NL("le"));
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::CallEmpty(XCHAR* path, XCHAR* iface, XCHAR* method)
* @brief      Call empty
* @ingroup    PLATFORM_LINUX
*
* @param[in]  path : path pointer to use.
* @param[in]  iface : iface pointer to use.
* @param[in]  method : method pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::CallEmpty(XCHAR* path, XCHAR* iface, XCHAR* method)
{
  DIOLINUXDBUS_MESSAGE message;
  DIOLINUXDBUS_MESSAGE reply;
  bool                 status = false;

  if(!dbus || !path || !iface || !method) return false;

  message.GetDestination()->Set(DIOLINUXDBUSBLUEZ_DESTINATION);
  message.GetPath()->Set(path);
  message.GetIFace()->Set(iface);
  message.GetMethod()->Set(method);

  if(!message.Create()) return false;

  status = dbus->CallMethod(message, reply);

  reply.Delete();
  message.Delete();

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::Adapter_StartDiscovery()
* @brief      Adapter start discovery
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::Adapter_StartDiscovery()
{
  if(adapterpath.IsEmpty() && !GetAdapterPath(adapterpath)) return false;

  if(!Adapter_SetDiscoveryFilterLE()) return false;

  return CallEmpty(adapterpath.Get(), DIOLINUXDBUSBLUEZ_IFACE_ADAPTER, NL("StartDiscovery"));
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::Adapter_StartDiscoveryBR()
* @brief      Adapter start discovery BR
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::Adapter_StartDiscoveryBR()
{
  if(adapterpath.IsEmpty() && !GetAdapterPath(adapterpath)) return false;

  if(!Adapter_SetDiscoveryFilter(NL("bredr"))) return false;

  return CallEmpty(adapterpath.Get(), DIOLINUXDBUSBLUEZ_IFACE_ADAPTER, NL("StartDiscovery"));
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::Adapter_StopDiscovery()
* @brief      Adapter stop discovery
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::Adapter_StopDiscovery()
{
  if(adapterpath.IsEmpty()) return false;

  return CallEmpty(adapterpath.Get(), DIOLINUXDBUSBLUEZ_IFACE_ADAPTER, NL("StopDiscovery"));
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::Adapter_IsDiscovering()
* @brief      Adapter is discovering
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::Adapter_IsDiscovering()
{
  XVARIANT value;
  bool     discovering = false;

  if(!dbus || adapterpath.IsEmpty()) return false;

  if(!dbus->Properties_Get(DIOLINUXDBUSBLUEZ_DESTINATION, adapterpath.Get(), DIOLINUXDBUSBLUEZ_IFACE_ADAPTER, NL("Discovering"), value)) return false;

  discovering = (bool)value;

  return discovering;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::Device_IsLE(DIOLINUXDBUS_PROPERTIES* properties)
* @brief      Device is LE
* @ingroup    PLATFORM_LINUX
*
* @param[in]  properties : properties pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::Device_IsLE(DIOLINUXDBUS_PROPERTIES* properties)
{
  XSTRING addresstype;
  int     rssi = 0;

  if(!properties) return false;

  if(properties->IsExist(NL("Appearance")))         return true;
  if(properties->IsExist(NL("ManufacturerData")))   return true;
  if(properties->IsExist(NL("ServiceData")))        return true;
  if(properties->IsExist(NL("AdvertisingFlags")))   return true;
  if(properties->IsExist(NL("AdvertisingData")))    return true;

  if(properties->Get(NL("AddressType"), addresstype) && (addresstype.Compare(NL("random"), true) == 0)) return true;

  if(properties->IsExist(NL("Class"))) return false;

  if(properties->Get(NL("RSSI"), rssi)) return true;

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::Device_IsClassic(DIOLINUXDBUS_PROPERTIES* properties)
* @brief      Device is classic
* @ingroup    PLATFORM_LINUX
*
* @param[in]  properties : properties pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::Device_IsClassic(DIOLINUXDBUS_PROPERTIES* properties)
{
  if(!properties) return false;

  return properties->IsExist(NL("Class"));
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::Device_FillAdvertising(DIOLINUXDBUS_PROPERTIES* properties, XBUFFER& data)
* @brief      Device fill advertising
* @ingroup    PLATFORM_LINUX
*
* @param[in]  properties : properties pointer to use.
* @param[in]  data : data reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::Device_FillAdvertising(DIOLINUXDBUS_PROPERTIES* properties, XBUFFER& data)
{
  XVARIANT value;

  data.Delete();

  if(!properties) return false;

  if(properties->Get(NL("ManufacturerData"), value)) DIOLINUXDBUS::FlattenDictBuffers(value, data);
  if(properties->Get(NL("ServiceData"), value))      DIOLINUXDBUS::FlattenDictBuffers(value, data);
  if(properties->Get(NL("AdvertisingData"), value))  DIOLINUXDBUS::FlattenDictBuffers(value, data);

  return (data.GetSize() > 0);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::FillDeviceFromObject(DIOLINUXDBUS_MANAGEDOBJECT* object, DIOLINUXDBUSBLUEZ_DEVICE& device)
* @brief      Fill device from object
* @ingroup    PLATFORM_LINUX
*
* @param[in]  object : object pointer to use.
* @param[in]  device : device reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::FillDeviceFromObject(DIOLINUXDBUS_MANAGEDOBJECT* object, DIOLINUXDBUSBLUEZ_DEVICE& device)
{
  DIOLINUXDBUS_PROPERTIES* properties;
  XSTRING                  text;
  bool                     flag = false;
  int                      rssi = 0;

  if(!object) return false;

  properties = object->GetProperties(DIOLINUXDBUSBLUEZ_IFACE_DEVICE);
  if(!properties) return false;

  device.GetPath()->Set((*object->GetPath()));

  if(properties->Get(NL("Address"), text)) device.GetAddress()->Set(text);
  if(properties->Get(NL("Name"), text))    device.GetName()->Set(text);
  if(properties->Get(NL("Alias"), text) && device.GetName()->IsEmpty()) device.GetName()->Set(text);

  if(properties->Get(NL("RSSI"), rssi)) device.SetRSSI(rssi);

  if(properties->Get(NL("Connected"), flag)) device.SetIsConnected(flag);
  if(properties->Get(NL("ServicesResolved"), flag)) device.SetIsServicesResolved(flag);

  Device_FillAdvertising(properties, (*device.GetAdvertisingData()));

  {
    XVARIANT uuids;

    device.GetUUIDs()->DeleteContents();
    device.GetUUIDs()->DeleteAll();

    if(properties->Get(NL("UUIDs"), uuids) && (uuids.GetType() == XVARIANT_TYPE_MULTIPLE))
      {
        for(XDWORD c=0; c<uuids.Multiple_GetSize(); c++)
          {
            XVARIANT* item = uuids.Multiple_Get(c);
            if(item)
              {
                XSTRING  uuidtext;
                XSTRING* uuid = GEN_NEW XSTRING();

                if(uuid && item->ToString(uuidtext))
                  {
                    (*uuid) = uuidtext;
                    device.GetUUIDs()->Add(uuid);
                  }
                 else
                  {
                    if(uuid) GEN_DELETE uuid;
                  }
              }
          }
      }
  }

  return !device.GetAddress()->IsEmpty();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::GetDevices(XVECTOR<DIOLINUXDBUSBLUEZ_DEVICE*>* devices)
* @brief      Get devices
* @ingroup    PLATFORM_LINUX
*
* @param[in]  devices : devices pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::GetDevices(XVECTOR<DIOLINUXDBUSBLUEZ_DEVICE*>* devices)
{
  return GetDevices(devices, true);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::GetDevices(XVECTOR<DIOLINUXDBUSBLUEZ_DEVICE*>* devices, bool onlyle)
* @brief      Get devices
* @ingroup    PLATFORM_LINUX
*
* @param[in]  devices : devices pointer to use.
* @param[in]  onlyle : onlyle value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::GetDevices(XVECTOR<DIOLINUXDBUSBLUEZ_DEVICE*>* devices, bool onlyle)
{
  if(!devices) return false;

  devices->DeleteContents();
  devices->DeleteAll();

  if(!RefreshManagedObjects()) return false;

  for(XDWORD c=0; c<managedobjects.GetSize(); c++)
    {
      DIOLINUXDBUS_MANAGEDOBJECT* object = managedobjects.Get(c);
      if(object && object->GetInterface(DIOLINUXDBUSBLUEZ_IFACE_DEVICE))
        {
          DIOLINUXDBUS_PROPERTIES* properties = object->GetProperties(DIOLINUXDBUSBLUEZ_IFACE_DEVICE);

          if(onlyle && !Device_IsLE(properties)) continue;

          DIOLINUXDBUSBLUEZ_DEVICE* device = GEN_NEW DIOLINUXDBUSBLUEZ_DEVICE();
          if(device)
            {
              if(FillDeviceFromObject(object, (*device))) devices->Add(device);
                else GEN_DELETE device;
            }
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::GetClassicDevices(XVECTOR<DIOLINUXDBUSBLUEZ_DEVICE*>* devices)
* @brief      Get classic devices
* @ingroup    PLATFORM_LINUX
*
* @param[in]  devices : devices pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::GetClassicDevices(XVECTOR<DIOLINUXDBUSBLUEZ_DEVICE*>* devices)
{
  if(!devices) return false;

  devices->DeleteContents();
  devices->DeleteAll();

  if(!RefreshManagedObjects()) return false;

  for(XDWORD c=0; c<managedobjects.GetSize(); c++)
    {
      DIOLINUXDBUS_MANAGEDOBJECT* object = managedobjects.Get(c);
      if(object && object->GetInterface(DIOLINUXDBUSBLUEZ_IFACE_DEVICE))
        {
          DIOLINUXDBUS_PROPERTIES* properties = object->GetProperties(DIOLINUXDBUSBLUEZ_IFACE_DEVICE);

          if(!Device_IsClassic(properties)) continue;

          DIOLINUXDBUSBLUEZ_DEVICE* device = GEN_NEW DIOLINUXDBUSBLUEZ_DEVICE();
          if(device)
            {
              if(FillDeviceFromObject(object, (*device))) devices->Add(device);
                else GEN_DELETE device;
            }
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::GetAdapters(XVECTOR<DIOLINUXDBUSBLUEZ_DEVICE*>* adapters)
* @brief      Get adapters
* @ingroup    PLATFORM_LINUX
*
* @param[in]  adapters : adapters pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::GetAdapters(XVECTOR<DIOLINUXDBUSBLUEZ_DEVICE*>* adapters)
{
  if(!adapters) return false;

  adapters->DeleteContents();
  adapters->DeleteAll();

  if(!RefreshManagedObjects()) return false;

  for(XDWORD c=0; c<managedobjects.GetSize(); c++)
    {
      DIOLINUXDBUS_MANAGEDOBJECT* object = managedobjects.Get(c);
      if(object && object->GetInterface(DIOLINUXDBUSBLUEZ_IFACE_ADAPTER))
        {
          DIOLINUXDBUS_PROPERTIES*  properties = object->GetProperties(DIOLINUXDBUSBLUEZ_IFACE_ADAPTER);
          DIOLINUXDBUSBLUEZ_DEVICE* adapter    = GEN_NEW DIOLINUXDBUSBLUEZ_DEVICE();

          if(adapter && properties)
            {
              XSTRING text;

              adapter->GetPath()->Set((*object->GetPath()));
              if(properties->Get(NL("Address"), text)) adapter->GetAddress()->Set(text);
              if(properties->Get(NL("Name"), text))    adapter->GetName()->Set(text);
              if(properties->Get(NL("Alias"), text) && adapter->GetName()->IsEmpty()) adapter->GetName()->Set(text);

              if(!adapter->GetAddress()->IsEmpty()) adapters->Add(adapter);
                else GEN_DELETE adapter;
            }
           else
            {
              if(adapter) GEN_DELETE adapter;
            }
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::FindDeviceByAddress(XCHAR* address, XSTRING& path)
* @brief      Find device by address
* @ingroup    PLATFORM_LINUX
*
* @param[in]  address : address pointer to use.
* @param[out]  path : path reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::FindDeviceByAddress(XCHAR* address, XSTRING& path)
{
  XVECTOR<DIOLINUXDBUSBLUEZ_DEVICE*> devices;
  bool                               found = false;

  path.Empty();
  if(!address) return false;

  if(!GetDevices(&devices, false)) return false;

  for(XDWORD c=0; c<devices.GetSize(); c++)
    {
      DIOLINUXDBUSBLUEZ_DEVICE* device = devices.Get(c);
      if(device && (device->GetAddress()->Compare(address, true) == 0))
        {
          path = (*device->GetPath());
          found = true;
          break;
        }
    }

  devices.DeleteContents();
  devices.DeleteAll();

  return found;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::Device_Connect(XCHAR* path)
* @brief      Device connect
* @ingroup    PLATFORM_LINUX
*
* @param[in]  path : path pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::Device_Connect(XCHAR* path)
{
  return CallEmpty(path, DIOLINUXDBUSBLUEZ_IFACE_DEVICE, NL("Connect"));
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::Device_Pair(XCHAR* path)
* @brief      Device pair
* @ingroup    PLATFORM_LINUX
*
* @param[in]  path : path pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::Device_Pair(XCHAR* path)
{
  return CallEmpty(path, DIOLINUXDBUSBLUEZ_IFACE_DEVICE, NL("Pair"));
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::Device_Disconnect(XCHAR* path)
* @brief      Device disconnect
* @ingroup    PLATFORM_LINUX
*
* @param[in]  path : path pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::Device_Disconnect(XCHAR* path)
{
  return CallEmpty(path, DIOLINUXDBUSBLUEZ_IFACE_DEVICE, NL("Disconnect"));
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::Device_WaitServicesResolved(XCHAR* path, int timeoutms)
* @brief      Device wait services resolved
* @ingroup    PLATFORM_LINUX
*
* @param[in]  path : path pointer to use.
* @param[in]  timeoutms : timeoutms value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::Device_WaitServicesResolved(XCHAR* path, int timeoutms)
{
  int elapsed = 0;

  if(!path) return false;

  while(elapsed <= timeoutms)
    {
      XVARIANT value;

      if(dbus->Properties_Get(DIOLINUXDBUSBLUEZ_DESTINATION, path, DIOLINUXDBUSBLUEZ_IFACE_DEVICE, NL("ServicesResolved"), value))
        {
          if((bool)value) return true;
        }

      GEN_XSLEEP.MilliSeconds(100);
      elapsed += 100;
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::FindServicePath(XCHAR* devicepath, XCHAR* serviceuuid, XSTRING& servicepath)
* @brief      Find service path
* @ingroup    PLATFORM_LINUX
*
* @param[in]  devicepath : devicepath pointer to use.
* @param[in]  serviceuuid : serviceuuid pointer to use.
* @param[in]  servicepath : servicepath reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::FindServicePath(XCHAR* devicepath, XCHAR* serviceuuid, XSTRING& servicepath)
{
  servicepath.Empty();

  if(!devicepath || !serviceuuid) return false;

  for(XDWORD c=0; c<managedobjects.GetSize(); c++)
    {
      DIOLINUXDBUS_MANAGEDOBJECT* object = managedobjects.Get(c);
      if(object && object->GetPath() && object->GetInterface(DIOLINUXDBUSBLUEZ_IFACE_GATTSERVICE))
        {
          if(object->GetPath()->Find(devicepath, false) != XSTRING_NOTFOUND)
            {
              DIOLINUXDBUS_PROPERTIES* properties = object->GetProperties(DIOLINUXDBUSBLUEZ_IFACE_GATTSERVICE);
              XSTRING                  uuid;

              if(properties && properties->Get(NL("UUID"), uuid) && (uuid.Compare(serviceuuid, true) == 0))
                {
                  servicepath = (*object->GetPath());
                  return true;
                }
            }
        }
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::FindCharacteristic(XCHAR* devicepath, XCHAR* uuid, XSTRING& charpath)
* @brief      Find characteristic
* @ingroup    PLATFORM_LINUX
*
* @param[in]  devicepath : devicepath pointer to use.
* @param[in]  uuid : uuid pointer to use.
* @param[in]  charpath : charpath reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::FindCharacteristic(XCHAR* devicepath, XCHAR* uuid, XSTRING& charpath)
{
  return FindCharacteristic(devicepath, NULL, uuid, charpath);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::FindCharacteristic(XCHAR* devicepath, XCHAR* serviceuuid, XCHAR* charuuid, XSTRING& charpath)
* @brief      Find characteristic
* @ingroup    PLATFORM_LINUX
*
* @param[in]  devicepath : devicepath pointer to use.
* @param[in]  serviceuuid : serviceuuid pointer to use.
* @param[in]  charuuid : charuuid pointer to use.
* @param[in]  charpath : charpath reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::FindCharacteristic(XCHAR* devicepath, XCHAR* serviceuuid, XCHAR* charuuid, XSTRING& charpath)
{
  XSTRING servicepath;

  charpath.Empty();

  if(!devicepath || !charuuid) return false;
  if(!RefreshManagedObjects()) return false;

  if(serviceuuid && serviceuuid[0])
    {
      if(!FindServicePath(devicepath, serviceuuid, servicepath)) return false;
    }

  for(XDWORD c=0; c<managedobjects.GetSize(); c++)
    {
      DIOLINUXDBUS_MANAGEDOBJECT* object = managedobjects.Get(c);
      if(object && object->GetPath() && object->GetInterface(DIOLINUXDBUSBLUEZ_IFACE_GATTCHAR))
        {
          if(object->GetPath()->Find(devicepath, false) != XSTRING_NOTFOUND)
            {
              DIOLINUXDBUS_PROPERTIES* properties = object->GetProperties(DIOLINUXDBUSBLUEZ_IFACE_GATTCHAR);
              XSTRING                  uuid;
              XSTRING                  service;

              if(!properties || !properties->Get(NL("UUID"), uuid)) continue;
              if(uuid.Compare(charuuid, true) != 0) continue;

              if(!servicepath.IsEmpty())
                {
                  if(!properties->Get(NL("Service"), service)) continue;
                  if(service.Compare(servicepath) != 0) continue;
                }

              charpath = (*object->GetPath());
              return true;
            }
        }
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::Gatt_Read(XCHAR* charpath, XBUFFER& value)
* @brief      GATT read
* @ingroup    PLATFORM_LINUX
*
* @param[in]  charpath : charpath pointer to use.
* @param[in]  value : value reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::Gatt_Read(XCHAR* charpath, XBUFFER& value)
{
  DIOLINUXDBUS_MESSAGE message;
  DIOLINUXDBUS_MESSAGE reply;
  DBusMessageIter      dictiter;
  bool                 status = false;

  value.Delete();

  if(!dbus || !charpath) return false;

  message.GetDestination()->Set(DIOLINUXDBUSBLUEZ_DESTINATION);
  message.GetPath()->Set(charpath);
  message.GetIFace()->Set(DIOLINUXDBUSBLUEZ_IFACE_GATTCHAR);
  message.GetMethod()->Set(NL("ReadValue"));

  if(!message.Create()) return false;

  DIOLINUXDBUS_ARGUMENTS arguments(true, &message);
  arguments.OpenContainer(DBUS_TYPE_ARRAY, NL("{sv}"), dictiter);
  arguments.CloseContainer(dictiter);

  status = dbus->CallMethod(message, reply);
  if(status) status = reply.GetResult(value);

  reply.Delete();
  message.Delete();

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::Gatt_GetMTU(XCHAR* charpath, XWORD& mtu)
* @brief      GATT get MTU
* @ingroup    PLATFORM_LINUX
*
* @param[in]  charpath : charpath pointer to use.
* @param[in]  mtu : mtu reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::Gatt_GetMTU(XCHAR* charpath, XWORD& mtu)
{
  XVARIANT value;

  mtu = DIOLINUXDBUSBLUEZ_GATTMTUDEFAULT;

  if(!dbus || !charpath) return false;

  if(!dbus->Properties_Get(DIOLINUXDBUSBLUEZ_DESTINATION, charpath, DIOLINUXDBUSBLUEZ_IFACE_GATTCHAR, NL("MTU"), value)) return false;

  mtu = (XWORD)value;
  if(mtu < 23) mtu = DIOLINUXDBUSBLUEZ_GATTMTUDEFAULT;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::Gatt_HasNotify(XCHAR* charpath)
* @brief      GATT has notify
* @ingroup    PLATFORM_LINUX
*
* @param[in]  charpath : charpath pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::Gatt_HasNotify(XCHAR* charpath)
{
  XVARIANT value;

  if(!dbus || !charpath) return false;

  if(!dbus->Properties_Get(DIOLINUXDBUSBLUEZ_DESTINATION, charpath, DIOLINUXDBUSBLUEZ_IFACE_GATTCHAR, NL("Flags"), value)) return false;

  if(value.GetType() == XVARIANT_TYPE_STRING)
    {
      XSTRING flag;
      value.ToString(flag);
      if((flag.Compare(NL("notify"), true) == 0) || (flag.Compare(NL("indicate"), true) == 0)) return true;
    }

  if(value.GetType() == XVARIANT_TYPE_MULTIPLE)
    {
      for(XDWORD c=0; c<value.Multiple_GetSize(); c++)
        {
          XVARIANT* item = value.Multiple_Get(c);
          XSTRING   flag;

          if(!item) continue;
          item->ToString(flag);
          if((flag.Compare(NL("notify"), true) == 0) || (flag.Compare(NL("indicate"), true) == 0)) return true;
        }
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::Gatt_Write(XCHAR* charpath, XBUFFER& value)
* @brief      GATT write
* @ingroup    PLATFORM_LINUX
*
* @param[in]  charpath : charpath pointer to use.
* @param[in]  value : value reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::Gatt_Write(XCHAR* charpath, XBUFFER& value)
{
  XWORD  mtu     = DIOLINUXDBUSBLUEZ_GATTMTUDEFAULT;
  XDWORD payload = DIOLINUXDBUSBLUEZ_GATTWRITEDEFAULT;
  XDWORD offset  = 0;
  XDWORD size    = value.GetSize();

  if(!dbus || !charpath) return false;
  if(!size) return true;

  if(Gatt_GetMTU(charpath, mtu) && (mtu > 3)) payload = (XDWORD)(mtu - 3);
  if(!payload) payload = DIOLINUXDBUSBLUEZ_GATTWRITEDEFAULT;

  while(offset < size)
    {
      DIOLINUXDBUS_MESSAGE message;
      DIOLINUXDBUS_MESSAGE reply;
      DBusMessageIter      dictiter;
      XBUFFER              chunk;
      XDWORD               chunksize = payload;
      bool                 status    = false;

      if((offset + chunksize) > size) chunksize = (size - offset);

      chunk.Add(value.Get() + offset, chunksize);

      message.GetDestination()->Set(DIOLINUXDBUSBLUEZ_DESTINATION);
      message.GetPath()->Set(charpath);
      message.GetIFace()->Set(DIOLINUXDBUSBLUEZ_IFACE_GATTCHAR);
      message.GetMethod()->Set(NL("WriteValue"));

      if(!message.Create()) return false;

      DIOLINUXDBUS_ARGUMENTS arguments(true, &message);
      arguments.AppendIteratorBuffer(chunk);
      arguments.OpenContainer(DBUS_TYPE_ARRAY, NL("{sv}"), dictiter);
      arguments.CloseContainer(dictiter);

      status = dbus->CallMethod(message, reply);

      reply.Delete();
      message.Delete();

      if(!status) return false;

      offset += chunksize;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::Gatt_StartNotify(XCHAR* charpath)
* @brief      GATT start notify
* @ingroup    PLATFORM_LINUX
*
* @param[in]  charpath : charpath pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::Gatt_StartNotify(XCHAR* charpath)
{
  return CallEmpty(charpath, DIOLINUXDBUSBLUEZ_IFACE_GATTCHAR, NL("StartNotify"));
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUSBLUEZ::Gatt_StopNotify(XCHAR* charpath)
* @brief      GATT stop notify
* @ingroup    PLATFORM_LINUX
*
* @param[in]  charpath : charpath pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUSBLUEZ::Gatt_StopNotify(XCHAR* charpath)
{
  return CallEmpty(charpath, DIOLINUXDBUSBLUEZ_IFACE_GATTCHAR, NL("StopNotify"));
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOLINUXDBUSBLUEZ::HandleEvent(XEVENT* xevent)
* @brief      Handle event
* @ingroup    PLATFORM_LINUX
*
* @param[in]  xevent : xevent pointer to use.
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXDBUSBLUEZ::HandleEvent(XEVENT* xevent)
{
  if(!xevent) return;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOLINUXDBUSBLUEZ::Clean()
* @brief      Clean
* @ingroup    PLATFORM_LINUX
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXDBUSBLUEZ::Clean()
{
  dbus          = NULL;
  agentacquired = false;
  adapterpath.Empty();
}


#endif
