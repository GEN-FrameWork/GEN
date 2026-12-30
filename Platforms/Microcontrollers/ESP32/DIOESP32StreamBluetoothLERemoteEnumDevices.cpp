/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOESP32StreamBluetoothLERemoteEnumDevices.cpp
* 
* @class      DIOESP32STREAMBLUETOOTHLEREMOTEENUMDEVICES
* @brief      ESP32 Bluetooth LE devices enumeration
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

#ifdef DIO_STREAMBLUETOOTHLE_ACTIVE

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOESP32StreamBluetoothLERemoteEnumDevices.h"

#include <string.h>

#include "XFactory.h"
#include "XSleep.h"
#include "XTimer.h"
#include "XBuffer.h"

#include "DIOStreamDeviceBluetoothLE.h"
#include "DIOStreamBluetoothLERemoteEnumDevices_XEvent.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32STREAMBLUETOOTHLEREMOTEENUMDEVICES::DIOESP32STREAMBLUETOOTHLEREMOTEENUMDEVICES()
* @brief      Constructor of class
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32STREAMBLUETOOTHLEREMOTEENUMDEVICES::DIOESP32STREAMBLUETOOTHLEREMOTEENUMDEVICES() : DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES()
{
  Clean();

  RegisterEvent(DIOSTREAMBLUETOOTH_XEVENT_TYPE_ENUMREMOTEBLUETOOTHLE_DEVICEFOUND);

  threadenumdevices = CREATEXTHREAD(XTHREADGROUPID_DIOSTREAMBLUETOOTH, NL("DIOESP32STREAMBLUETOOTHLEREMOTEENUMDEVICES::DIOESP32STREAMBLUETOOTHLEREMOTEENUMDEVICES"), ThreadEnumDevices, (void*)this);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32STREAMBLUETOOTHLEREMOTEENUMDEVICES::~DIOESP32STREAMBLUETOOTHLEREMOTEENUMDEVICES()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32STREAMBLUETOOTHLEREMOTEENUMDEVICES::~DIOESP32STREAMBLUETOOTHLEREMOTEENUMDEVICES()
{
  StopSearch(false);

  if(threadenumdevices) DELETEXTHREAD(XTHREADGROUPID_DIOSTREAMBLUETOOTH, threadenumdevices);

  DeRegisterEvent(DIOSTREAMBLUETOOTH_XEVENT_TYPE_ENUMREMOTEBLUETOOTHLE_DEVICEFOUND);

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMBLUETOOTHLEREMOTEENUMDEVICES::Search()
* @brief      Start searching for devices
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMBLUETOOTHLEREMOTEENUMDEVICES::Search()
{
  if(!threadenumdevices) return false;
  if(issearching)        return false;

  DelAllDevices();

  if(!DIOESP32BLUETOOTH::BLE_ScanStart()) return false;

  issearching = true;

  if(!threadenumdevices->Ini())
    {
      StopSearch(false);
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMBLUETOOTHLEREMOTEENUMDEVICES::StopSearch(bool waitend)
* @brief      Stop searching for devices
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  waitend : waitend value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMBLUETOOTHLEREMOTEENUMDEVICES::StopSearch(bool waitend)
{
  if(!issearching) return true;

  if(waitend)
    {
      for(int waited=0; issearching && (waited < 15000); waited += 10) GEN_XSLEEP.MilliSeconds(10);
    }

  if(issearching)
    {
      DIOESP32BLUETOOTH::BLE_ScanStop();
      issearching = false;
      threadenumdevices->End();
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMBLUETOOTHLEREMOTEENUMDEVICES::IsSearching()
* @brief      Is searching for devices
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMBLUETOOTHLEREMOTEENUMDEVICES::IsSearching()
{
  return issearching;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32STREAMBLUETOOTHLEREMOTEENUMDEVICES::AddFound(DIOESP32BLUETOOTH_DEVICE& found)
* @brief      Add a device found while searching
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  found : found value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32STREAMBLUETOOTHLEREMOTEENUMDEVICES::AddFound(DIOESP32BLUETOOTH_DEVICE& found)
{
  XDWORD searchmode = GetSearchMode();
  if(searchmode == DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES_SEARCHMODE_NONE) searchmode = DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES_SEARCHMODE_ADDLIST;

  DIOMAC MAC;
  MAC.Set(found.MAC);

  XDWORD size = (XDWORD)strlen((char*)found.name);

  if(searchmode & DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES_SEARCHMODE_ADDLIST)
    {
      DIOSTREAMDEVICEBLUETOOTHLE* device = (DIOSTREAMDEVICEBLUETOOTHLE*)GetDeviceByMAC(&MAC);

      if(!device)
        {
          device = GEN_NEW DIOSTREAMDEVICEBLUETOOTHLE();
          if(!device) return;

          device->SetIndex((int)devices.GetSize());
          device->GetMAC()->Set(found.MAC);
          devices.Add(device);
        }

      device->SetRSSI(found.rssi);
      device->SetIsVisible(true);
      if(size) device->GetName()->ConvertFromUTF8(found.name, size);

      device->GetAdvertisingData()->Delete();
      if(found.advsize) device->GetAdvertisingData()->Add(found.adv, (XDWORD)found.advsize);

      if(device->GetLastScanTimer()) device->GetLastScanTimer()->Reset();
      device->SetIsReadLastScan(false);
    }

  if(searchmode & DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES_SEARCHMODE_EVENT)
    {
      DIOSTREAMDEVICEBLUETOOTHLE* device = GEN_NEW DIOSTREAMDEVICEBLUETOOTHLE();
      if(!device) return;

      device->GetMAC()->Set(found.MAC);
      device->SetRSSI(found.rssi);
      device->SetIsVisible(true);
      if(size) device->GetName()->ConvertFromUTF8(found.name, size);
      if(found.advsize) device->GetAdvertisingData()->Add(found.adv, (XDWORD)found.advsize);

      DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES_XEVENT xevent(this, XEVENT_TYPE_BLUETOOTH, DIOSTREAMBLUETOOTH_XEVENT_TYPE_ENUMREMOTEBLUETOOTHLE_DEVICEFOUND);
      xevent.SetDeviceSearch(device);
      PostEvent(&xevent);

      GEN_DELETE device;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32STREAMBLUETOOTHLEREMOTEENUMDEVICES::ThreadEnumDevices(void* param)
* @brief      Collect the devices found while searching
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  param : param value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32STREAMBLUETOOTHLEREMOTEENUMDEVICES::ThreadEnumDevices(void* param)
{
  DIOESP32STREAMBLUETOOTHLEREMOTEENUMDEVICES* enumeration = (DIOESP32STREAMBLUETOOTHLEREMOTEENUMDEVICES*)param;
  if(!enumeration || !enumeration->issearching) return;

  bool scanning = DIOESP32BLUETOOTH::BLE_IsScanning();

  DIOESP32BLUETOOTH_DEVICE found;
  while(DIOESP32BLUETOOTH::BLE_ScanGetNext(found)) enumeration->AddFound(found);

  if(!scanning)
    {
      enumeration->issearching = false;
      enumeration->threadenumdevices->End();
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32STREAMBLUETOOTHLEREMOTEENUMDEVICES::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32STREAMBLUETOOTHLEREMOTEENUMDEVICES::Clean()
{
  threadenumdevices = NULL;
  issearching       = false;
}


#endif
