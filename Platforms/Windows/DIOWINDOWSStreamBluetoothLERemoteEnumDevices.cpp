/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOWINDOWSStreamBluetoothLERemoteEnumDevices.cpp
* 
* @class      DIOWINDOWSSTREAMBLUETOOTHLEREMOTEENUMDEVICES
* @brief      WINDOWS Data Input/Output Bluetooth LE REMOTE Enum Devices class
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


#if defined(DIO_ACTIVE) && defined(DIO_STREAMBLUETOOTHLE_ACTIVE)


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOWINDOWSStreamBluetoothLERemoteEnumDevices.h"

#include "XFactory.h"
#include "XSleep.h"
#include "XVector.h"
#include "XString.h"
#include "XBuffer.h"

#include "DIOStreamDeviceBluetoothLE.h"
#include "DIOStreamBluetoothLERemoteEnumDevices_XEvent.h"

#include "DIOWINDOWSStreamBluetoothLEWinRT.h"

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Devices.Bluetooth.Advertisement.h>
#include <winrt/Windows.Storage.Streams.h>


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


class DIOWINDOWSSTREAMBLUETOOTHLEREMOTEENUMDEVICES_WATCHER
{
  public:

    winrt::Windows::Devices::Bluetooth::Advertisement::BluetoothLEAdvertisementWatcher  watcher{ nullptr };
    winrt::event_token                                                                  receivedtoken{};
};


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOWINDOWSSTREAMBLUETOOTHLEREMOTEENUMDEVICES::DIOWINDOWSSTREAMBLUETOOTHLEREMOTEENUMDEVICES() : DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES()
* @brief      Constructor of class
* @ingroup    PLATFORM_WINDOWS
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOWINDOWSSTREAMBLUETOOTHLEREMOTEENUMDEVICES::DIOWINDOWSSTREAMBLUETOOTHLEREMOTEENUMDEVICES() : DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES()
{
  Clean();

  RegisterEvent(DIOSTREAMBLUETOOTH_XEVENT_TYPE_ENUMREMOTEBLUETOOTHLE_DEVICEFOUND);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOWINDOWSSTREAMBLUETOOTHLEREMOTEENUMDEVICES::~DIOWINDOWSSTREAMBLUETOOTHLEREMOTEENUMDEVICES()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_WINDOWS
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOWINDOWSSTREAMBLUETOOTHLEREMOTEENUMDEVICES::~DIOWINDOWSSTREAMBLUETOOTHLEREMOTEENUMDEVICES()
{
  DeRegisterEvent(DIOSTREAMBLUETOOTH_XEVENT_TYPE_ENUMREMOTEBLUETOOTHLE_DEVICEFOUND);

  StopSearch(false);

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOWINDOWSSTREAMBLUETOOTHLEREMOTEENUMDEVICES::AddOrUpdateDevice(XCHAR* address, XCHAR* name, int rssi, XBUFFER* advertising)
* @brief      Add or update device
* @ingroup    PLATFORM_WINDOWS
*
* @param[in]  address : address pointer to use.
* @param[in]  name : name pointer to use.
* @param[in]  rssi : rssi value.
* @param[in]  advertising : advertising pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSSTREAMBLUETOOTHLEREMOTEENUMDEVICES::AddOrUpdateDevice(XCHAR* address, XCHAR* name, int rssi, XBUFFER* advertising)
{
  DIOSTREAMDEVICEBLUETOOTHLE* device      = NULL;
  bool                        isnewdevice = false;
  XDWORD                      searchmode  = GetSearchMode();

  if(!address) return false;

  if(searchmode == DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES_SEARCHMODE_NONE)
    {
      searchmode = DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES_SEARCHMODE_ADDLIST;
    }

  if(xmutexdevices) xmutexdevices->Lock();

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
          if(name && name[0]) device->GetName()->Set(name);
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

  if(xmutexdevices) xmutexdevices->UnLock();

  if(searchmode & DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES_SEARCHMODE_EVENT)
    {
      DIOSTREAMDEVICEBLUETOOTHLE* device_event = GEN_NEW DIOSTREAMDEVICEBLUETOOTHLE();
      if(device_event)
        {
          XSTRING macstringevent;
          macstringevent = address;
          device_event->GetMAC()->Set(macstringevent);
          device_event->SetRSSI(rssi);
          if(name && name[0]) device_event->GetName()->Set(name);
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
* @fn         bool DIOWINDOWSSTREAMBLUETOOTHLEREMOTEENUMDEVICES::Search()
* @brief      Search
* @ingroup    PLATFORM_WINDOWS
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSSTREAMBLUETOOTHLEREMOTEENUMDEVICES::Search()
{
  DIOWINDOWSSTREAMBLUETOOTHLEREMOTEENUMDEVICES_WATCHER* watcherimpl;

  if(issearching) return false;

  DelAllDevices();

  if(!DIOWINDOWSBLUETOOTHLEWINRT_HasAdapter()) return false;

  xmutexdevices = GEN_XFACTORY.Create_Mutex();
  if(!xmutexdevices) return false;

  xmutexdevicesevent = GEN_XFACTORY.Create_Mutex();
  if(!xmutexdevicesevent)
    {
      StopSearch(false);
      return false;
    }

  watcherimpl = GEN_NEW DIOWINDOWSSTREAMBLUETOOTHLEREMOTEENUMDEVICES_WATCHER();
  if(!watcherimpl)
    {
      StopSearch(false);
      return false;
    }

  watcher = watcherimpl;

  try
    {
      watcherimpl->watcher = winrt::Windows::Devices::Bluetooth::Advertisement::BluetoothLEAdvertisementWatcher();
      watcherimpl->watcher.ScanningMode(winrt::Windows::Devices::Bluetooth::Advertisement::BluetoothLEScanningMode::Active);

      watcherimpl->receivedtoken = watcherimpl->watcher.Received([this](winrt::Windows::Devices::Bluetooth::Advertisement::BluetoothLEAdvertisementWatcher const&, winrt::Windows::Devices::Bluetooth::Advertisement::BluetoothLEAdvertisementReceivedEventArgs const& args)
      {
        XSTRING  mac;
        XSTRING  name;
        XBUFFER  advertising;
        XQWORD   address = args.BluetoothAddress();
        int      rssi    = args.RawSignalStrengthInDBm();

        if(!issearching) return;
        if(!DIOWINDOWSBLUETOOTHLEWINRT_AddressToString(address, mac)) return;

        name = (XCHAR*)args.Advertisement().LocalName().c_str();

        for(auto const& section : args.Advertisement().DataSections())
          {
            winrt::Windows::Storage::Streams::IBuffer sectiondata = section.Data();
            if(sectiondata) DIOWINDOWSBLUETOOTHLEWINRT_AppendBuffer(winrt::get_abi(sectiondata), advertising);
          }

        AddOrUpdateDevice(mac.Get(), name.Get(), rssi, &advertising);
      });

      watcherimpl->watcher.Start();

      if(watcherimpl->watcher.Status() == winrt::Windows::Devices::Bluetooth::Advertisement::BluetoothLEAdvertisementWatcherStatus::Aborted)
        {
          StopSearch(false);
          return false;
        }
    }
   catch(...)
    {
      StopSearch(false);
      return false;
    }

  issearching = true;

  if(GetSearchMode() & DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES_SEARCHMODE_EVENT)
    {
      threadenumdevicesevent = CREATEXTHREAD(XTHREADGROUPID_DIOSTREAMBLUETOOTH, NL("DIOWINDOWSSTREAMBLUETOOTHLEREMOTEENUMDEVICES::SearchEvent"), ThreadEnumDevicesEvent, (void*)this);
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
* @fn         bool DIOWINDOWSSTREAMBLUETOOTHLEREMOTEENUMDEVICES::StopSearch(bool waitend)
* @brief      Stop search
* @ingroup    PLATFORM_WINDOWS
*
* @param[in]  waitend : waitend value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSSTREAMBLUETOOTHLEREMOTEENUMDEVICES::StopSearch(bool waitend)
{
  DIOWINDOWSSTREAMBLUETOOTHLEREMOTEENUMDEVICES_WATCHER* watcherimpl = (DIOWINDOWSSTREAMBLUETOOTHLEREMOTEENUMDEVICES_WATCHER*)watcher;

  issearching = false;

  if(threadenumdevicesevent)
    {
      threadenumdevicesevent->End();
      DELETEXTHREAD(XTHREADGROUPID_DIOSTREAMBLUETOOTH, threadenumdevicesevent);
      threadenumdevicesevent = NULL;
    }

  if(watcherimpl)
    {
      try
        {
          if(watcherimpl->watcher)
            {
              watcherimpl->watcher.Received(watcherimpl->receivedtoken);
              watcherimpl->watcher.Stop();
            }
        }
       catch(...)
        {
        }

      GEN_DELETE watcherimpl;
      watcher = NULL;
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

  if(xmutexdevices)
    {
      GEN_XFACTORY.Delete_Mutex(xmutexdevices);
      xmutexdevices = NULL;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOWINDOWSSTREAMBLUETOOTHLEREMOTEENUMDEVICES::IsSearching()
* @brief      Is searching
* @ingroup    PLATFORM_WINDOWS
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSSTREAMBLUETOOTHLEREMOTEENUMDEVICES::IsSearching()
{
  return issearching;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOWINDOWSSTREAMBLUETOOTHLEREMOTEENUMDEVICES::ThreadEnumDevicesEvent(void* param)
* @brief      Thread enum devices event
* @ingroup    PLATFORM_WINDOWS
*
* @param[in]  param : param pointer to use.
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOWINDOWSSTREAMBLUETOOTHLEREMOTEENUMDEVICES::ThreadEnumDevicesEvent(void* param)
{
  DIOWINDOWSSTREAMBLUETOOTHLEREMOTEENUMDEVICES* LEremotedevices = (DIOWINDOWSSTREAMBLUETOOTHLEREMOTEENUMDEVICES*)param;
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
* @fn         void DIOWINDOWSSTREAMBLUETOOTHLEREMOTEENUMDEVICES::Clean()
* @brief      Clean
* @ingroup    PLATFORM_WINDOWS
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOWINDOWSSTREAMBLUETOOTHLEREMOTEENUMDEVICES::Clean()
{
  watcher                 = NULL;
  issearching             = false;
  threadenumdevicesevent  = NULL;
  xmutexdevices           = NULL;
  xmutexdevicesevent      = NULL;
}


#endif
