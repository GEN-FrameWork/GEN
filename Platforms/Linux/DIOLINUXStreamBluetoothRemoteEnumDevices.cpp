/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOLINUXStreamBluetoothRemoteEnumDevices.cpp
* 
* @class      DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES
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


#if defined(DIO_ACTIVE) && defined(DIO_STREAMBLUETOOTH_ACTIVE)


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOLINUXStreamBluetoothRemoteEnumDevices.h"

#include "XFactory.h"
#include "XSleep.h"
#include "XVector.h"
#include "XString.h"

#include "DIOStreamDeviceBluetooth.h"

#include "DIOLINUXDBusBlueZ.h"
#include "DIOLINUXDBus_XEvent.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES::DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES() : DIOSTREAMBLUETOOTHREMOTEENUMDEVICES()
* @brief      Constructor of class
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES::DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES() : DIOSTREAMBLUETOOTHREMOTEENUMDEVICES()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES::~DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES::~DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES()
{
  StopSearch(false);

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XDWORD DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES::ServiceIDFromUUID(XSTRING& uuid)
* @brief      Service ID from UUID
* @ingroup    PLATFORM_LINUX
*
* @param[in]  uuid : uuid reference.
*
* @return     XDWORD : Requested value.
*
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES::ServiceIDFromUUID(XSTRING& uuid)
{
  XDWORD id = 0;

  if(uuid.GetSize() < 8) return 0;

  for(int c=0; c<8; c++)
    {
      XCHAR character = uuid[c];
      XDWORD nibble   = 0;

      if((character >= _C('0')) && (character <= _C('9'))) nibble = (XDWORD)(character - _C('0'));
       else if((character >= _C('a')) && (character <= _C('f'))) nibble = (XDWORD)(10 + character - _C('a'));
       else if((character >= _C('A')) && (character <= _C('F'))) nibble = (XDWORD)(10 + character - _C('A'));
       else return 0;

      id = (id << 4) | nibble;
    }

  return (id & 0xFFFF);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES::FillDeviceServices(DIOSTREAMDEVICEBLUETOOTH* device, XVECTOR<XSTRING*>* uuids)
* @brief      Fill device services
* @ingroup    PLATFORM_LINUX
*
* @param[in]  device : device pointer to use.
* @param[in]  uuids : uuids pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES::FillDeviceServices(DIOSTREAMDEVICEBLUETOOTH* device, XVECTOR<XSTRING*>* uuids)
{
  if(!device) return false;

  device->Service_DeleteAll();

  if(!uuids) return true;

  for(XDWORD c=0; c<uuids->GetSize(); c++)
    {
      XSTRING* uuid = uuids->Get(c);
      if(uuid)
        {
          XDWORD serviceid = ServiceIDFromUUID((*uuid));
          if(serviceid)
            {
              DIOSTREAMDEVICEBLUETOOTHSDPSERVICE* service = GEN_NEW DIOSTREAMDEVICEBLUETOOTHSDPSERVICE();
              if(service)
                {
                  DIOSTREAMDEVICEBLUETOOTHSDPSERVICEPROTOCOL* protocol = service->GetProtocol(0);

                  service->SetID(serviceid);
                  if(protocol)
                    {
                      protocol->SetType(DIOSTREAMDEVICEBLUETOOTHPROTOCOLTYPE_RFCOMM);
                      protocol->SetChannel(0);
                      service->SetNProtocols(1);
                    }

                  device->Service_Add(service);
                }
            }
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES::AddOrUpdateDevice(XCHAR* address, XCHAR* name, int rssi, XVECTOR<XSTRING*>* uuids)
* @brief      Add or update device
* @ingroup    PLATFORM_LINUX
*
* @param[in]  address : address pointer to use.
* @param[in]  name : name pointer to use.
* @param[in]  rssi : rssi value.
* @param[in]  uuids : uuids pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES::AddOrUpdateDevice(XCHAR* address, XCHAR* name, int rssi, XVECTOR<XSTRING*>* uuids)
{
  DIOSTREAMDEVICEBLUETOOTH* device = NULL;
  bool                      isnewdevice = false;

  if(!address) return false;

  for(XDWORD c=0; c<devices.GetSize(); c++)
    {
      DIOSTREAMDEVICEBLUETOOTH* current = (DIOSTREAMDEVICEBLUETOOTH*)devices.Get(c);
      if(current)
        {
          XSTRING macstring;
          current->GetMAC()->GetXString(macstring);
          if(macstring.Compare(address, true) == 0)
            {
              device = current;
              break;
            }
        }
    }

  if(!device)
    {
      device = GEN_NEW DIOSTREAMDEVICEBLUETOOTH();
      isnewdevice = true;
    }

  if(device)
    {
      XSTRING macstring;
      macstring = address;
      device->GetMAC()->Set(macstring);
      device->SetRSSI(rssi);
      if(name) device->GetName()->Set(name);
      FillDeviceServices(device, uuids);

      if(isnewdevice) devices.Add(device);
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES::RefreshDevices()
* @brief      Refresh devices
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES::RefreshDevices()
{
  XVECTOR<DIOLINUXDBUSBLUEZ_DEVICE*> founddevices;

  if(!dbusbluez) return false;
  if(!dbusbluez->GetClassicDevices(&founddevices)) return false;

  for(XDWORD c=0; c<founddevices.GetSize(); c++)
    {
      DIOLINUXDBUSBLUEZ_DEVICE* dbusbluezdevice = founddevices.Get(c);
      if(dbusbluezdevice)
        {
          AddOrUpdateDevice(dbusbluezdevice->GetAddress()->Get(), dbusbluezdevice->GetName()->Get(), dbusbluezdevice->GetRSSI(), dbusbluezdevice->GetUUIDs());
        }
    }

  founddevices.DeleteContents();
  founddevices.DeleteAll();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES::Search()
* @brief      Search
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES::Search()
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

  RefreshDevices();

  if(!dbusbluez->Adapter_StartDiscoveryBR())
    {
      StopSearch(false);
      return false;
    }

  threadenumdevices = CREATEXTHREAD(XTHREADGROUPID_DIOSTREAMBLUETOOTH, NL("DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES::Search"), ThreadEnumDevices, (void*)this);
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

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES::StopSearch(bool waitend)
* @brief      Stop search
* @ingroup    PLATFORM_LINUX
*
* @param[in]  waitend : waitend value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES::StopSearch(bool waitend)
{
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

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES::IsSearching()
* @brief      Is searching
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES::IsSearching()
{
  if(!threadenumdevices) return false;
  if(!threadenumdevices->IsRunning()) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES::HandleEvent(XEVENT* xevent)
* @brief      Handle event
* @ingroup    PLATFORM_LINUX
*
* @param[in]  xevent : xevent pointer to use.
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES::HandleEvent(XEVENT* xevent)
{
  if(!xevent) return;

  if(xevent->GetEventFamily() == XEVENT_TYPE_LINUX_DBUS)
    {
      RefreshDevices();
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES::ThreadEnumDevices(void* param)
* @brief      Thread enum devices
* @ingroup    PLATFORM_LINUX
*
* @param[in]  param : param pointer to use.
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES::ThreadEnumDevices(void* param)
{
  DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES* remotedevices = (DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES*)param;
  if(!remotedevices) return;

  remotedevices->RefreshDevices();
  GEN_XSLEEP.MilliSeconds(250);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES::Clean()
* @brief      Clean
* @ingroup    PLATFORM_LINUX
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXSTREAMBLUETOOTHREMOTEENUMDEVICES::Clean()
{
  dbusbluez         = NULL;
  threadenumdevices = NULL;
}


#endif
