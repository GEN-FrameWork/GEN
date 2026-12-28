/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOWINDOWSStreamBluetoothLE.cpp
* 
* @class      DIOWINDOWSSTREAMBLUETOOTHLE
* @brief      WINDOWS Data Input/Output Stream Bluetooth LE class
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

#include "DIOWINDOWSStreamBluetoothLE.h"

#include "XFactory.h"
#include "XBuffer.h"
#include "XSleep.h"

#include "DIOStreamBluetoothLEConfig.h"

#include "DIOWINDOWSStreamBluetoothLEWinRT.h"

#include <vector>
#include <chrono>

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Devices.Bluetooth.h>
#include <winrt/Windows.Devices.Bluetooth.Advertisement.h>
#include <winrt/Windows.Devices.Bluetooth.GenericAttributeProfile.h>
#include <winrt/Windows.Storage.Streams.h>


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


class DIOWINDOWSSTREAMBLUETOOTHLE_IMPL
{
  public:

    winrt::Windows::Devices::Bluetooth::BluetoothLEDevice                                                         device{ nullptr };
    winrt::Windows::Devices::Bluetooth::GenericAttributeProfile::GattDeviceService                                  service{ nullptr };
    winrt::Windows::Devices::Bluetooth::GenericAttributeProfile::GattCharacteristic                                 characteristic{ nullptr };
    winrt::event_token                                                                                            valuechangedtoken{};
    winrt::event_token                                                                                            connectiontoken{};
    bool                                                                                                          valuechanged  = false;
    bool                                                                                                          connectionon  = false;
};


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         template<typename ASYNC> static bool DIOWINDOWSSTREAMBLUETOOTHLE_WaitAsync(ASYNC const& async, int timeout)
* @brief      Wait async
* @ingroup    PLATFORM_WINDOWS
*
* @param[in]  async : async reference.
* @param[in]  timeout : timeout value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
template<typename ASYNC>
static bool DIOWINDOWSSTREAMBLUETOOTHLE_WaitAsync(ASYNC const& async, int timeout)
{
  if(!async) return false;

  if(async.wait_for(std::chrono::milliseconds(timeout)) != winrt::Windows::Foundation::AsyncStatus::Completed)
    {
      try { async.Cancel(); } catch(...) {}
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         static bool DIOWINDOWSSTREAMBLUETOOTHLE_ReadBuffer(winrt::Windows::Storage::Streams::IBuffer const& buffer, XBUFFER& data)
* @brief      Read buffer
* @ingroup    PLATFORM_WINDOWS
*
* @param[in]  buffer : buffer reference.
* @param[in]  data : data reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
static bool DIOWINDOWSSTREAMBLUETOOTHLE_ReadBuffer(winrt::Windows::Storage::Streams::IBuffer const& buffer, XBUFFER& data)
{
  if(!buffer) return false;
  if(buffer.Length() == 0) return true;

  try
    {
      winrt::Windows::Storage::Streams::DataReader reader = winrt::Windows::Storage::Streams::DataReader::FromBuffer(buffer);
      std::vector<uint8_t> bytes(reader.UnconsumedBufferLength());
      if(bytes.empty()) return true;

      reader.ReadBytes(winrt::array_view<uint8_t>(bytes.data(), bytes.data() + bytes.size()));
      data.Add((XBYTE*)bytes.data(), (XDWORD)bytes.size());
      return true;
    }
   catch(...)
    {
      return false;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         static winrt::Windows::Storage::Streams::IBuffer DIOWINDOWSSTREAMBLUETOOTHLE_WriteBuffer(XBYTE* data, XDWORD size)
* @brief      Write buffer
* @ingroup    PLATFORM_WINDOWS
*
* @param[in]  data : data pointer to use.
* @param[in]  size : size value.
*
* @return     winrt::Windows::Storage::Streams::IBuffer : Requested value.
*
* --------------------------------------------------------------------------------------------------------------------*/
static winrt::Windows::Storage::Streams::IBuffer DIOWINDOWSSTREAMBLUETOOTHLE_WriteBuffer(XBYTE* data, XDWORD size)
{
  winrt::Windows::Storage::Streams::DataWriter writer;

  writer.WriteBytes(winrt::array_view<uint8_t const>((uint8_t const*)data, (uint8_t const*)data + size));

  return writer.DetachBuffer();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         static bool DIOWINDOWSSTREAMBLUETOOTHLE_FindByScan(XQWORD address, int timeout)
* @brief      Find by scan
* @ingroup    PLATFORM_WINDOWS
*
* @param[in]  address : address value.
* @param[in]  timeout : timeout value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
static bool DIOWINDOWSSTREAMBLUETOOTHLE_FindByScan(XQWORD address, int timeout)
{
  bool found = false;
  XQWORD start;
  winrt::Windows::Devices::Bluetooth::Advertisement::BluetoothLEAdvertisementWatcher watcher{ nullptr };
  winrt::event_token token{};

  try
    {
      watcher = winrt::Windows::Devices::Bluetooth::Advertisement::BluetoothLEAdvertisementWatcher();
      watcher.ScanningMode(winrt::Windows::Devices::Bluetooth::Advertisement::BluetoothLEScanningMode::Active);

      token = watcher.Received([&](winrt::Windows::Devices::Bluetooth::Advertisement::BluetoothLEAdvertisementWatcher const&, winrt::Windows::Devices::Bluetooth::Advertisement::BluetoothLEAdvertisementReceivedEventArgs const& args)
      {
        if(args.BluetoothAddress() == address) found = true;
      });

      watcher.Start();

      start = 0;
      while((!found) && ((int)start < timeout))
        {
          GEN_XSLEEP.MilliSeconds(100);
          start += 100;
        }

      watcher.Received(token);
      watcher.Stop();
    }
   catch(...)
    {
      return false;
    }

  return found;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOWINDOWSSTREAMBLUETOOTHLE::DIOWINDOWSSTREAMBLUETOOTHLE() : DIOSTREAMBLUETOOTHLE()
* @brief      Constructor of class
* @ingroup    PLATFORM_WINDOWS
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOWINDOWSSTREAMBLUETOOTHLE::DIOWINDOWSSTREAMBLUETOOTHLE() : DIOSTREAMBLUETOOTHLE()
{
  Clean();

  threadconnection = CREATEXTHREAD(XTHREADGROUPID_DIOSTREAMBLUETOOTH, NL("DIOWINDOWSSTREAMBLUETOOTHLE::DIOWINDOWSSTREAMBLUETOOTHLE"), ThreadConnection, (void*)this);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOWINDOWSSTREAMBLUETOOTHLE::~DIOWINDOWSSTREAMBLUETOOTHLE()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_WINDOWS
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOWINDOWSSTREAMBLUETOOTHLE::~DIOWINDOWSSTREAMBLUETOOTHLE()
{
  Close();

  if(threadconnection)
    {
      DELETEXTHREAD(XTHREADGROUPID_DIOSTREAMBLUETOOTH, threadconnection);
      threadconnection = NULL;
    }

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOWINDOWSSTREAMBLUETOOTHLE::OnValue(XBYTE* data, XDWORD size)
* @brief      On value
* @ingroup    PLATFORM_WINDOWS
*
* @param[in]  data : data pointer to use.
* @param[in]  size : size value.
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOWINDOWSSTREAMBLUETOOTHLE::OnValue(XBYTE* data, XDWORD size)
{
  if(!data || !size) return;
  if(!inbuffer) return;

  inbuffer->SetBlocked(true);
  inbuffer->Add(data, size);
  inbuffer->SetBlocked(false);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOWINDOWSSTREAMBLUETOOTHLE::OnConnection(bool connected)
* @brief      On connection
* @ingroup    PLATFORM_WINDOWS
*
* @param[in]  connected : connected value.
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOWINDOWSSTREAMBLUETOOTHLE::OnConnection(bool connected)
{
  if(!connected) status = DIOSTREAMSTATUS_DISCONNECTED;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOWINDOWSSTREAMBLUETOOTHLE::Open()
* @brief      Open
* @ingroup    PLATFORM_WINDOWS
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSSTREAMBLUETOOTHLE::Open()
{
  DIOWINDOWSSTREAMBLUETOOTHLE_IMPL* gatt;
  XQWORD                            address = 0;
  int                               timeout;
  winrt::guid                       serviceguid{};
  winrt::guid                       characteristicguid{};
  bool                              hasservice = false;

  if(!config) return false;
  if(!threadconnection) return false;
  if(config->GetRemoteMAC()->IsZero()) return false;
  if(config->GetCharacteristicUUID()->IsEmpty()) return false;
  if(!DIOWINDOWSBLUETOOTHLEWINRT_MACToAddress(config->GetRemoteMAC(), address)) return false;
  if(!DIOWINDOWSBLUETOOTHLEWINRT_UUIDFromString((*config->GetCharacteristicUUID()), &characteristicguid)) return false;
  if(!config->GetServiceUUID()->IsEmpty())
    {
      if(!DIOWINDOWSBLUETOOTHLEWINRT_UUIDFromString((*config->GetServiceUUID()), &serviceguid)) return false;
      hasservice = true;
    }

  if(!DIOWINDOWSBLUETOOTHLEWINRT_HasAdapter()) return false;

  timeout = config->GetConnectTimeout();
  if(timeout <= 0) timeout = 10000;

  status = DIOSTREAMSTATUS_GETTINGCONNECTION;

  xmutexgatt = GEN_XFACTORY.Create_Mutex();
  if(!xmutexgatt) return false;

  gatt = GEN_NEW DIOWINDOWSSTREAMBLUETOOTHLE_IMPL();
  if(!gatt)
    {
      Close();
      return false;
    }

  impl = gatt;

  try
    {
      auto fromaddress = winrt::Windows::Devices::Bluetooth::BluetoothLEDevice::FromBluetoothAddressAsync(address);
      if(!DIOWINDOWSSTREAMBLUETOOTHLE_WaitAsync(fromaddress, timeout))
        {
          Close();
          return false;
        }

      gatt->device = fromaddress.GetResults();
      if(!gatt->device)
        {
          if(!DIOWINDOWSSTREAMBLUETOOTHLE_FindByScan(address, timeout))
            {
              Close();
              return false;
            }

          fromaddress = winrt::Windows::Devices::Bluetooth::BluetoothLEDevice::FromBluetoothAddressAsync(address);
          if(!DIOWINDOWSSTREAMBLUETOOTHLE_WaitAsync(fromaddress, timeout))
            {
              Close();
              return false;
            }

          gatt->device = fromaddress.GetResults();
        }

      if(!gatt->device)
        {
          Close();
          return false;
        }

      gatt->connectiontoken = gatt->device.ConnectionStatusChanged([this](winrt::Windows::Devices::Bluetooth::BluetoothLEDevice const& device, winrt::Windows::Foundation::IInspectable const&)
      {
        OnConnection(device.ConnectionStatus() == winrt::Windows::Devices::Bluetooth::BluetoothConnectionStatus::Connected);
      });
      gatt->connectionon = true;

      winrt::Windows::Devices::Bluetooth::GenericAttributeProfile::GattDeviceServicesResult servicesresult{ nullptr };

      if(hasservice)
        {
          auto servicesop = gatt->device.GetGattServicesForUuidAsync(serviceguid, winrt::Windows::Devices::Bluetooth::BluetoothCacheMode::Uncached);
          if(!DIOWINDOWSSTREAMBLUETOOTHLE_WaitAsync(servicesop, timeout))
            {
              Close();
              return false;
            }
          servicesresult = servicesop.GetResults();
        }
       else
        {
          auto servicesop = gatt->device.GetGattServicesAsync(winrt::Windows::Devices::Bluetooth::BluetoothCacheMode::Uncached);
          if(!DIOWINDOWSSTREAMBLUETOOTHLE_WaitAsync(servicesop, timeout))
            {
              Close();
              return false;
            }
          servicesresult = servicesop.GetResults();
        }

      if((!servicesresult) || (servicesresult.Status() != winrt::Windows::Devices::Bluetooth::GenericAttributeProfile::GattCommunicationStatus::Success))
        {
          Close();
          return false;
        }

      for(auto const& service : servicesresult.Services())
        {
          auto characteristicsop = service.GetCharacteristicsAsync(winrt::Windows::Devices::Bluetooth::BluetoothCacheMode::Uncached);
          if(!DIOWINDOWSSTREAMBLUETOOTHLE_WaitAsync(characteristicsop, timeout)) continue;

          auto characteristicsresult = characteristicsop.GetResults();
          if((!characteristicsresult) || (characteristicsresult.Status() != winrt::Windows::Devices::Bluetooth::GenericAttributeProfile::GattCommunicationStatus::Success)) continue;

          for(auto const& characteristic : characteristicsresult.Characteristics())
            {
              if(characteristic.Uuid() == characteristicguid)
                {
                  gatt->service        = service;
                  gatt->characteristic = characteristic;
                  break;
                }
            }

          if(gatt->characteristic) break;
        }

      if(!gatt->characteristic)
        {
          Close();
          return false;
        }

      auto properties = gatt->characteristic.CharacteristicProperties();
      bool hasnotify  = ((properties & winrt::Windows::Devices::Bluetooth::GenericAttributeProfile::GattCharacteristicProperties::Notify) == winrt::Windows::Devices::Bluetooth::GenericAttributeProfile::GattCharacteristicProperties::Notify);
      bool hasindicate = ((properties & winrt::Windows::Devices::Bluetooth::GenericAttributeProfile::GattCharacteristicProperties::Indicate) == winrt::Windows::Devices::Bluetooth::GenericAttributeProfile::GattCharacteristicProperties::Indicate);

      gatt->valuechangedtoken = gatt->characteristic.ValueChanged([this](winrt::Windows::Devices::Bluetooth::GenericAttributeProfile::GattCharacteristic const&, winrt::Windows::Devices::Bluetooth::GenericAttributeProfile::GattValueChangedEventArgs const& args)
      {
        XBUFFER value;
        if(DIOWINDOWSSTREAMBLUETOOTHLE_ReadBuffer(args.CharacteristicValue(), value) && value.GetSize())
          {
            OnValue(value.Get(), value.GetSize());
          }
      });
      gatt->valuechanged = true;

      if(hasnotify || hasindicate)
        {
          auto cccd = hasnotify ? winrt::Windows::Devices::Bluetooth::GenericAttributeProfile::GattClientCharacteristicConfigurationDescriptorValue::Notify
                                : winrt::Windows::Devices::Bluetooth::GenericAttributeProfile::GattClientCharacteristicConfigurationDescriptorValue::Indicate;
          auto cccdop = gatt->characteristic.WriteClientCharacteristicConfigurationDescriptorAsync(cccd);
          if(!DIOWINDOWSSTREAMBLUETOOTHLE_WaitAsync(cccdop, timeout) || (cccdop.GetResults() != winrt::Windows::Devices::Bluetooth::GenericAttributeProfile::GattCommunicationStatus::Success))
            {
              Close();
              return false;
            }

          isnotify = true;
        }
       else
        {
          auto readop = gatt->characteristic.ReadValueAsync(winrt::Windows::Devices::Bluetooth::BluetoothCacheMode::Uncached);
          if(!DIOWINDOWSSTREAMBLUETOOTHLE_WaitAsync(readop, timeout))
            {
              Close();
              return false;
            }

          auto readresult = readop.GetResults();
          if((!readresult) || (readresult.Status() != winrt::Windows::Devices::Bluetooth::GenericAttributeProfile::GattCommunicationStatus::Success))
            {
              Close();
              return false;
            }

          XBUFFER value;
          if(DIOWINDOWSSTREAMBLUETOOTHLE_ReadBuffer(readresult.Value(), value) && inbuffer) inbuffer->Add(value);
        }
    }
   catch(...)
    {
      Close();
      return false;
    }

  status = DIOSTREAMSTATUS_CONNECTED;

  ResetXBuffers();
  ResetConnectionStatistics();

  return threadconnection->Ini();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOWINDOWSSTREAMBLUETOOTHLE::Disconnect()
* @brief      Disconnect
* @ingroup    PLATFORM_WINDOWS
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSSTREAMBLUETOOTHLE::Disconnect()
{
  if((GetStatus() == DIOSTREAMSTATUS_GETTINGCONNECTION) || (GetStatus() == DIOSTREAMSTATUS_CONNECTED))
    {
      return Close();
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOWINDOWSSTREAMBLUETOOTHLE::Close()
* @brief      Close
* @ingroup    PLATFORM_WINDOWS
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSSTREAMBLUETOOTHLE::Close()
{
  DIOWINDOWSSTREAMBLUETOOTHLE_IMPL* gatt = (DIOWINDOWSSTREAMBLUETOOTHLE_IMPL*)impl;

  if(threadconnection) threadconnection->End();

  if(xmutexgatt) xmutexgatt->Lock();

  if(gatt)
    {
      try
        {
          if(gatt->characteristic && gatt->valuechanged)
            {
              gatt->characteristic.ValueChanged(gatt->valuechangedtoken);
              gatt->valuechanged = false;
            }

          if(gatt->characteristic && isnotify)
            {
              auto stopop = gatt->characteristic.WriteClientCharacteristicConfigurationDescriptorAsync(winrt::Windows::Devices::Bluetooth::GenericAttributeProfile::GattClientCharacteristicConfigurationDescriptorValue::None);
              stopop.get();
            }

          if(gatt->device && gatt->connectionon)
            {
              gatt->device.ConnectionStatusChanged(gatt->connectiontoken);
              gatt->connectionon = false;
            }

          if(gatt->service)
            {
              gatt->service.as<winrt::Windows::Foundation::IClosable>().Close();
              gatt->service = nullptr;
            }

          if(gatt->device)
            {
              gatt->device.as<winrt::Windows::Foundation::IClosable>().Close();
              gatt->device = nullptr;
            }
        }
       catch(...)
        {
        }

      GEN_DELETE gatt;
      impl = NULL;
    }

  isnotify = false;

  if(xmutexgatt)
    {
      xmutexgatt->UnLock();
      GEN_XFACTORY.Delete_Mutex(xmutexgatt);
      xmutexgatt = NULL;
    }

  status = DIOSTREAMSTATUS_DISCONNECTED;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOWINDOWSSTREAMBLUETOOTHLE::ThreadConnection(void* param)
* @brief      Thread connection
* @ingroup    PLATFORM_WINDOWS
*
* @param[in]  param : param pointer to use.
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOWINDOWSSTREAMBLUETOOTHLE::ThreadConnection(void* param)
{
  DIOWINDOWSSTREAMBLUETOOTHLE*      diostream = (DIOWINDOWSSTREAMBLUETOOTHLE*)param;
  DIOWINDOWSSTREAMBLUETOOTHLE_IMPL* gatt;

  if(!diostream) return;

  gatt = (DIOWINDOWSSTREAMBLUETOOTHLE_IMPL*)diostream->impl;

  if(diostream->outbuffer && gatt && gatt->characteristic && (diostream->GetStatus() == DIOSTREAMSTATUS_CONNECTED))
    {
      XDWORD size = diostream->outbuffer->GetSize();
      if(size)
        {
          XDWORD chunk = size;
          if(chunk > DIOWINDOWSBLUETOOTHLEWINRT_GATTWRITEDEFAULT) chunk = DIOWINDOWSBLUETOOTHLEWINRT_GATTWRITEDEFAULT;

          XBUFFER data;

          diostream->outbuffer->SetBlocked(true);
          data.Add(diostream->outbuffer->Get(), chunk);
          diostream->outbuffer->SetBlocked(false);

          bool written = false;

          if(diostream->xmutexgatt) diostream->xmutexgatt->Lock();

          try
            {
              auto writeop = gatt->characteristic.WriteValueAsync(DIOWINDOWSSTREAMBLUETOOTHLE_WriteBuffer(data.Get(), data.GetSize()));
              if(DIOWINDOWSSTREAMBLUETOOTHLE_WaitAsync(writeop, 5000) && (writeop.GetResults() == winrt::Windows::Devices::Bluetooth::GenericAttributeProfile::GattCommunicationStatus::Success))
                {
                  written = true;
                }
            }
           catch(...)
            {
              written = false;
            }

          if(diostream->xmutexgatt) diostream->xmutexgatt->UnLock();

          if(written)
            {
              diostream->outbuffer->SetBlocked(true);
              diostream->outbuffer->Extract(NULL, 0, chunk);
              diostream->outbuffer->SetBlocked(false);
            }
        }
    }

  GEN_XSLEEP.MilliSeconds(20);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOWINDOWSSTREAMBLUETOOTHLE::Clean()
* @brief      Clean
* @ingroup    PLATFORM_WINDOWS
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOWINDOWSSTREAMBLUETOOTHLE::Clean()
{
  impl               = NULL;
  threadconnection   = NULL;
  xmutexgatt         = NULL;
  isnotify           = false;
}


#endif
