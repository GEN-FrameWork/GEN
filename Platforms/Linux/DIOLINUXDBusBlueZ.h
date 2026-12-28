/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOLINUXDBusBlueZ.h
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

#pragma once

#if defined(DIO_ACTIVE) && defined(LINUX_DIO_DBUS_ACTIVE)

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XObserver.h"
#include "XString.h"
#include "XVector.h"
#include "XBuffer.h"
#include "XVariant.h"

#include "DIOLINUXDBus.h"

/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define DIOLINUXDBUSBLUEZ_DESTINATION                     NL("org.bluez")
#define DIOLINUXDBUSBLUEZ_PATH                            NL("/")
#define DIOLINUXDBUSBLUEZ_IFACE_ADAPTER                   NL("org.bluez.Adapter1")
#define DIOLINUXDBUSBLUEZ_IFACE_DEVICE                    NL("org.bluez.Device1")
#define DIOLINUXDBUSBLUEZ_IFACE_GATTSERVICE               NL("org.bluez.GattService1")
#define DIOLINUXDBUSBLUEZ_IFACE_GATTCHAR                  NL("org.bluez.GattCharacteristic1")
#define DIOLINUXDBUSBLUEZ_IFACE_AGENT                     NL("org.bluez.Agent1")
#define DIOLINUXDBUSBLUEZ_IFACE_AGENTMANAGER              NL("org.bluez.AgentManager1")
#define DIOLINUXDBUSBLUEZ_AGENTPATH                       NL("/com/endorasoft/gen/agent")
#define DIOLINUXDBUSBLUEZ_GATTMTUDEFAULT                  23
#define DIOLINUXDBUSBLUEZ_GATTWRITEDEFAULT                20

/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class XMUTEX;

class DIOLINUXDBUSBLUEZ_AGENT : public DIOLINUXDBUS_METHODHANDLER
{
  public:
                                        DIOLINUXDBUSBLUEZ_AGENT         ();
    virtual                            ~DIOLINUXDBUSBLUEZ_AGENT         ();

    static DIOLINUXDBUSBLUEZ_AGENT&     GetInstance                 ();

    bool                                AddRef                      ();
    bool                                Release                     ();

    bool                                SetPIN                      (XSTRING& pin);
    bool                                ClearPIN                    ();

    virtual bool                        HandleMethod                (DIOLINUXDBUS* dbus, DIOLINUXDBUS_MESSAGE& call, DIOLINUXDBUS_MESSAGE& reply);

  private:

    bool                                Register                    ();
    bool                                UnRegister                  ();

    void                                Clean                       ();

    DIOLINUXDBUS*                       dbus;
    XMUTEX*                             xmutex;
    XSTRING                             pin;
    int                                 refcount;
    bool                                registered;
};


class DIOLINUXDBUSBLUEZ_DEVICE
{
  public:
                                        DIOLINUXDBUSBLUEZ_DEVICE        ();
    virtual                            ~DIOLINUXDBUSBLUEZ_DEVICE        ();

    XSTRING*                            GetPath                     ();
    XSTRING*                            GetAddress                  ();
    XSTRING*                            GetName                     ();
    int                                 GetRSSI                     ();
    void                                SetRSSI                     (int rssi);
    bool                                IsConnected                 ();
    void                                SetIsConnected              (bool isconnected);
    bool                                IsServicesResolved          ();
    void                                SetIsServicesResolved       (bool isservicesresolved);
    XBUFFER*                            GetAdvertisingData          ();
    XVECTOR<XSTRING*>*                  GetUUIDs                    ();

  private:

    void                                Clean                       ();

    XSTRING                             path;
    XSTRING                             address;
    XSTRING                             name;
    int                                 rssi;
    bool                                isconnected;
    bool                                isservicesresolved;
    XBUFFER                             advertisingdata;
    XVECTOR<XSTRING*>                   uuids;
};


class DIOLINUXDBUSBLUEZ : public XOBSERVER
{
  public:
                                        DIOLINUXDBUSBLUEZ               ();
    virtual                            ~DIOLINUXDBUSBLUEZ               ();

    bool                                Ini                         ();
    bool                                End                         ();

    bool                                IsAvailable                 ();

    DIOLINUXDBUS*                       GetDBus                     ();

    bool                                GetAdapterPath              (XSTRING& path);
    bool                                Adapter_SetPowered          (bool powered);
    bool                                Adapter_IsPowered           ();
    bool                                Adapter_GetAddress         (XSTRING& address);
    bool                                Adapter_GetName             (XSTRING& name);
    bool                                Adapter_SetDiscoveryFilter  (XCHAR* transport);
    bool                                Adapter_SetDiscoveryFilterLE();
    bool                                Adapter_StartDiscovery      ();
    bool                                Adapter_StartDiscoveryBR    ();
    bool                                Adapter_StopDiscovery       ();
    bool                                Adapter_IsDiscovering       ();

    bool                                GetAdapters                 (XVECTOR<DIOLINUXDBUSBLUEZ_DEVICE*>* adapters);
    bool                                GetDevices                  (XVECTOR<DIOLINUXDBUSBLUEZ_DEVICE*>* devices);
    bool                                GetDevices                  (XVECTOR<DIOLINUXDBUSBLUEZ_DEVICE*>* devices, bool onlyle);
    bool                                GetClassicDevices           (XVECTOR<DIOLINUXDBUSBLUEZ_DEVICE*>* devices);
    bool                                FindDeviceByAddress         (XCHAR* address, XSTRING& path);
    bool                                Device_Connect              (XCHAR* path);
    bool                                Device_Pair                 (XCHAR* path);
    bool                                Device_Disconnect           (XCHAR* path);
    bool                                Device_WaitServicesResolved (XCHAR* path, int timeoutms);

    bool                                FindCharacteristic          (XCHAR* devicepath, XCHAR* uuid, XSTRING& charpath);
    bool                                FindCharacteristic          (XCHAR* devicepath, XCHAR* serviceuuid, XCHAR* charuuid, XSTRING& charpath);
    bool                                Gatt_Read                   (XCHAR* charpath, XBUFFER& value);
    bool                                Gatt_Write                  (XCHAR* charpath, XBUFFER& value);
    bool                                Gatt_StartNotify            (XCHAR* charpath);
    bool                                Gatt_StopNotify             (XCHAR* charpath);
    bool                                Gatt_HasNotify              (XCHAR* charpath);
    bool                                Gatt_GetMTU                 (XCHAR* charpath, XWORD& mtu);

    static bool                         Device_IsLE                 (DIOLINUXDBUS_PROPERTIES* properties);
    static bool                         Device_IsClassic            (DIOLINUXDBUS_PROPERTIES* properties);
    static bool                         Device_FillAdvertising      (DIOLINUXDBUS_PROPERTIES* properties, XBUFFER& data);

    virtual void                        HandleEvent                 (XEVENT* xevent);

  private:

    bool                                CallEmpty                   (XCHAR* path, XCHAR* iface, XCHAR* method);
    bool                                RefreshManagedObjects       ();
    bool                                FillDeviceFromObject        (DIOLINUXDBUS_MANAGEDOBJECT* object, DIOLINUXDBUSBLUEZ_DEVICE& device);
    bool                                FindServicePath             (XCHAR* devicepath, XCHAR* serviceuuid, XSTRING& servicepath);

    void                                Clean                       ();

    DIOLINUXDBUS*                       dbus;
    XSTRING                             adapterpath;
    bool                                agentacquired;
    XVECTOR<DIOLINUXDBUS_MANAGEDOBJECT*> managedobjects;
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/

#endif
