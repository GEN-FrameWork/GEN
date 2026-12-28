/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOLINUXStreamBluetoothLERemoteEnumDevices.cpp
* 
* @class      DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES
* @brief      LINUX Data Input/Output Stream Bluetooth Remote Enum Devices class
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


#if defined(DIO_ACTIVE) && defined(DIO_STREAMBLUETOOTHLE_ACTIVE)


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOLINUXStreamBluetoothLERemoteEnumDevices.h"

#include "XFactory.h"
#include "XSleep.h"
#include "XVector.h"
#include "XString.h"

#include "DIOStreamDeviceBluetoothLE.h"
#include "DIOStreamBluetoothLERemoteEnumDevices_XEvent.h"

#include "DIOLINUXDBusBlueZ.h"
#include "DIOLINUXDBus_XEvent.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES::DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES() : DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES()
* @brief      Constructor of class
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES::DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES() : DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES()
{
  Clean();

  RegisterEvent(DIOSTREAMBLUETOOTH_XEVENT_TYPE_ENUMREMOTEBLUETOOTHLE_DEVICEFOUND);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES::~DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES::~DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES()
{
  DeRegisterEvent(DIOSTREAMBLUETOOTH_XEVENT_TYPE_ENUMREMOTEBLUETOOTHLE_DEVICEFOUND);

  StopSearch(false);

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES::AddOrUpdateDevice(XCHAR* address, XCHAR* name, int rssi, XBUFFER* advertising)
* @brief      Add or update device
* @ingroup    PLATFORM_LINUX
*
* @param[in]  address : address pointer to use.
* @param[in]  name : name pointer to use.
* @param[in]  rssi : rssi value.
* @param[in]  advertising : advertising pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES::AddOrUpdateDevice(XCHAR* address, XCHAR* name, int rssi, XBUFFER* advertising)
{
  DIOSTREAMDEVICEBLUETOOTHLE* device     = NULL;
  bool                        isnewdevice = false;
  XDWORD                      searchmode  = GetSearchMode();

  if(!address) return false;

  if(searchmode == DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES_SEARCHMODE_NONE)
    {
      searchmode = DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES_SEARCHMODE_ADDLIST;
    }

  if(searchmode & DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES_SEARCHMODE_ADDLIST)
    {
      device = (DIOSTREAMDEVICEBLUETOOTHLE*)GetDeviceByMAC(address);
      if(!device)
        {
          device = GEN_NEW DIOSTREAMDEVICEBLUETOOTHLE();
          isnewdevice = true;
        }

      if(device)
        {
          XSTRING macstring;
          macstring = address;
          device->GetMAC()->Set(macstring);
          device->SetRSSI(rssi);
          if(name) device->GetName()->Set(name);
          if(advertising)
            {
              device->GetAdvertisingData()->Delete();
              device->GetAdvertisingData()->Add((*advertising));
            }

          device->GetLastScanTimer()->Reset();
          device->SetIsReadLastScan(false);

          if(isnewdevice) GetDevices()->Add(device);
        }
    }

  if(searchmode & DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES_SEARCHMODE_EVENT)
    {
      DIOSTREAMDEVICEBLUETOOTHLE* device_event = GEN_NEW DIOSTREAMDEVICEBLUETOOTHLE();
      if(device_event)
        {
          XSTRING macstringevent;
          macstringevent = address;
          device_event->GetMAC()->Set(macstringevent);
          device_event->SetRSSI(rssi);
          if(name) device_event->GetName()->Set(name);
          if(advertising) device_event->GetAdvertisingData()->Add((*advertising));

          if(xmutexdevicesevent)
            {
              xmutexdevicesevent->Lock();
              devicesevent.Add(device_event);
              xmutexdevicesevent->UnLock();
            }
           else GEN_DELETE device_event;
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES::RefreshDevices()
* @brief      Refresh devices
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES::RefreshDevices()
{
  XVECTOR<DIOLINUXDBUSBLUEZ_DEVICE*> devices;

  if(!dbusbluez) return false;
  if(!dbusbluez->GetDevices(&devices)) return false;

  for(XDWORD c=0; c<devices.GetSize(); c++)
    {
      DIOLINUXDBUSBLUEZ_DEVICE* dbusbluezdevice = devices.Get(c);
      if(dbusbluezdevice)
        {
          AddOrUpdateDevice(dbusbluezdevice->GetAddress()->Get(), dbusbluezdevice->GetName()->Get(), dbusbluezdevice->GetRSSI(), dbusbluezdevice->GetAdvertisingData());
        }
    }

  devices.DeleteContents();
  devices.DeleteAll();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES::Search()
* @brief      Search
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES::Search()
{
  if(threadenumdevices) return false;

  DelAllDevices();

  dbusbluez = GEN_NEW DIOLINUXDBUSBLUEZ();
  if(!dbusbluez) return false;

  if(!dbusbluez->Ini())
    {
      GEN_DELETE dbusbluez;
      dbusbluez = NULL;
      return false;
    }

  SubscribeEvent(DIOLINUXDBUS_XEVENT_TYPE_SIGNAL, dbusbluez->GetDBus());

  xmutexdevicesevent = GEN_XFACTORY.Create_Mutex();
  if(!xmutexdevicesevent)
    {
      StopSearch(false);
      return false;
    }

  RefreshDevices();

  if(!dbusbluez->Adapter_StartDiscovery())
    {
      StopSearch(false);
      return false;
    }

  threadenumdevices = CREATEXTHREAD(XTHREADGROUPID_DIOSTREAMBLUETOOTH, NL("DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES::Search"), ThreadEnumDevices, (void*)this);
  if(!threadenumdevices)
    {
      StopSearch(false);
      return false;
    }

  if(!threadenumdevices->Ini())
    {
      StopSearch(false);
      return false;
    }

  if(GetSearchMode() & DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES_SEARCHMODE_EVENT)
    {
      threadenumdevicesevent = CREATEXTHREAD(XTHREADGROUPID_DIOSTREAMBLUETOOTH, NL("DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES::SearchEvent"), ThreadEnumDevicesEvent, (void*)this);
      if(!threadenumdevicesevent)
        {
          StopSearch(false);
          return false;
        }

      if(!threadenumdevicesevent->Ini())
        {
          StopSearch(false);
          return false;
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES::StopSearch(bool waitend)
* @brief      Stop search
* @ingroup    PLATFORM_LINUX
*
* @param[in]  waitend : waitend value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES::StopSearch(bool waitend)
{
  if(threadenumdevicesevent)
    {
      threadenumdevicesevent->End();
      DELETEXTHREAD(XTHREADGROUPID_DIOSTREAMBLUETOOTH, threadenumdevicesevent);
      threadenumdevicesevent = NULL;
    }

  if(threadenumdevices)
    {
      threadenumdevices->End();
      DELETEXTHREAD(XTHREADGROUPID_DIOSTREAMBLUETOOTH, threadenumdevices);
      threadenumdevices = NULL;
    }

  if(dbusbluez)
    {
      UnSubscribeEvent(DIOLINUXDBUS_XEVENT_TYPE_SIGNAL, dbusbluez->GetDBus());
      dbusbluez->Adapter_StopDiscovery();
      dbusbluez->End();
      GEN_DELETE dbusbluez;
      dbusbluez = NULL;
    }

  if(xmutexdevicesevent)
    {
      xmutexdevicesevent->Lock();
      devicesevent.DeleteContents();
      devicesevent.DeleteAll();
      xmutexdevicesevent->UnLock();

      GEN_XFACTORY.Delete_Mutex(xmutexdevicesevent);
      xmutexdevicesevent = NULL;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES::IsSearching()
* @brief      Is searching
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES::IsSearching()
{
  if(!threadenumdevices) return false;
  if(!threadenumdevices->IsRunning()) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES::HandleEvent(XEVENT* xevent)
* @brief      Handle event
* @ingroup    PLATFORM_LINUX
*
* @param[in]  xevent : xevent pointer to use.
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES::HandleEvent(XEVENT* xevent)
{
  if(!xevent) return;

  if(xevent->GetEventFamily() == XEVENT_TYPE_LINUX_DBUS)
    {
      RefreshDevices();
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES::ThreadEnumDevices(void* param)
* @brief      Thread enum devices
* @ingroup    PLATFORM_LINUX
*
* @param[in]  param : param pointer to use.
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES::ThreadEnumDevices(void* param)
{
  DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES* LEremotedevices = (DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES*)param;
  if(!LEremotedevices) return;

  LEremotedevices->RefreshDevices();
  GEN_XSLEEP.MilliSeconds(250);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES::ThreadEnumDevicesEvent(void* param)
* @brief      Thread enum devices event
* @ingroup    PLATFORM_LINUX
*
* @param[in]  param : param pointer to use.
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES::ThreadEnumDevicesEvent(void* param)
{
  DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES* LEremotedevices = (DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES*)param;
  if(!LEremotedevices) return;
  if(!LEremotedevices->xmutexdevicesevent) return;

  DIOSTREAMDEVICEBLUETOOTHLE* device_event = NULL;

  LEremotedevices->xmutexdevicesevent->Lock();
  device_event = (DIOSTREAMDEVICEBLUETOOTHLE*)LEremotedevices->devicesevent.Get(0);
  LEremotedevices->xmutexdevicesevent->UnLock();

  if(device_event)
    {
      DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES_XEVENT xevent(LEremotedevices, XEVENT_TYPE_BLUETOOTH, DIOSTREAMBLUETOOTH_XEVENT_TYPE_ENUMREMOTEBLUETOOTHLE_DEVICEFOUND);
      xevent.SetDeviceSearch(device_event);

      LEremotedevices->PostEvent(&xevent);

      LEremotedevices->xmutexdevicesevent->Lock();
      LEremotedevices->devicesevent.Delete(device_event);
      LEremotedevices->xmutexdevicesevent->UnLock();

      GEN_DELETE device_event;
    }
   else
    {
      GEN_XSLEEP.MilliSeconds(50);
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES::Clean()
* @brief      Clean
* @ingroup    PLATFORM_LINUX
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXSTREAMBLUETOOTHLEREMOTEENUMDEVICES::Clean()
{
  dbusbluez                   = NULL;
  threadenumdevices       = NULL;
  threadenumdevicesevent  = NULL;
  xmutexdevicesevent      = NULL;
}


#endif
