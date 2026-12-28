/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOWINDOWSStreamBluetoothLEWinRT.cpp
* 
* @class      DIOWINDOWSBLUETOOTHLEWINRT
* @brief      WINDOWS Data Input/Output Bluetooth LE WinRT helpers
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

#include "DIOWINDOWSStreamBluetoothLEWinRT.h"

#include <windows.h>
#include <objbase.h>

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Devices.Bluetooth.h>
#include <winrt/Windows.Devices.Radios.h>
#include <winrt/Windows.Storage.Streams.h>

#include <vector>


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOWINDOWSBLUETOOTHLEWINRT_IniApartment()
* @brief      Ini apartment
* @ingroup    PLATFORM_WINDOWS
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSBLUETOOTHLEWINRT_IniApartment()
{
  try
    {
      winrt::init_apartment(winrt::apartment_type::multi_threaded);
    }
   catch(winrt::hresult_error const& error)
    {
      if(error.code() != RPC_E_CHANGED_MODE) return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOWINDOWSBLUETOOTHLEWINRT_HasAdapter()
* @brief      Has adapter
* @ingroup    PLATFORM_WINDOWS
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSBLUETOOTHLEWINRT_HasAdapter()
{
  if(!DIOWINDOWSBLUETOOTHLEWINRT_IniApartment()) return false;

  try
    {
      winrt::Windows::Devices::Bluetooth::BluetoothAdapter adapter = winrt::Windows::Devices::Bluetooth::BluetoothAdapter::GetDefaultAsync().get();
      if(!adapter) return false;
      if(!adapter.IsLowEnergySupported()) return false;

      winrt::Windows::Devices::Radios::Radio radio = adapter.GetRadioAsync().get();
      if(radio && (radio.State() != winrt::Windows::Devices::Radios::RadioState::On)) return false;

      return true;
    }
   catch(...)
    {
      return false;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOWINDOWSBLUETOOTHLEWINRT_AddressToString(XQWORD address, XSTRING& mac)
* @brief      Address to string
* @ingroup    PLATFORM_WINDOWS
*
* @param[in]  address : address value.
* @param[in]  mac : mac reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSBLUETOOTHLEWINRT_AddressToString(XQWORD address, XSTRING& mac)
{
  mac.Format(NL("%02X:%02X:%02X:%02X:%02X:%02X") ,
             (XBYTE)((address >> 40) & 0xFF)    ,
             (XBYTE)((address >> 32) & 0xFF)    ,
             (XBYTE)((address >> 24) & 0xFF)    ,
             (XBYTE)((address >> 16) & 0xFF)    ,
             (XBYTE)((address >>  8) & 0xFF)    ,
             (XBYTE)( address        & 0xFF));

  return !mac.IsEmpty();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOWINDOWSBLUETOOTHLEWINRT_MACToAddress(DIOMAC* mac, XQWORD& address)
* @brief      MAC to address
* @ingroup    PLATFORM_WINDOWS
*
* @param[in]  mac : mac pointer to use.
* @param[in]  address : address reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSBLUETOOTHLEWINRT_MACToAddress(DIOMAC* mac, XQWORD& address)
{
  XBYTE* bytes;

  address = 0;
  if(!mac) return false;

  bytes = mac->Get();
  if(!bytes) return false;

  address = ((XQWORD)bytes[0] << 40) |
            ((XQWORD)bytes[1] << 32) |
            ((XQWORD)bytes[2] << 24) |
            ((XQWORD)bytes[3] << 16) |
            ((XQWORD)bytes[4] <<  8) |
            ((XQWORD)bytes[5]);

  return (address != 0);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOWINDOWSBLUETOOTHLEWINRT_AppendBuffer(void* buffer, XBUFFER& data)
* @brief      Append buffer
* @ingroup    PLATFORM_WINDOWS
*
* @param[in]  buffer : buffer pointer to use.
* @param[in]  data : data reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSBLUETOOTHLEWINRT_AppendBuffer(void* buffer, XBUFFER& data)
{
  winrt::Windows::Storage::Streams::IBuffer ibuffer{ nullptr };

  if(!buffer) return false;

  try
    {
      winrt::copy_from_abi(ibuffer, buffer);
      if(!ibuffer || (ibuffer.Length() == 0)) return false;

      winrt::Windows::Storage::Streams::DataReader reader = winrt::Windows::Storage::Streams::DataReader::FromBuffer(ibuffer);
      std::vector<uint8_t> bytes(reader.UnconsumedBufferLength());
      if(bytes.empty()) return false;
      reader.ReadBytes(winrt::array_view<uint8_t>(bytes.data(), bytes.data() + bytes.size()));

      if(!bytes.empty()) data.Add((XBYTE*)bytes.data(), (XDWORD)bytes.size());

      return true;
    }
   catch(...)
    {
      return false;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOWINDOWSBLUETOOTHLEWINRT_UUIDFromString(XSTRING& uuid, void* guid)
* @brief      UUID from string
* @ingroup    PLATFORM_WINDOWS
*
* @param[in]  uuid : uuid reference.
* @param[in]  guid : guid pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSBLUETOOTHLEWINRT_UUIDFromString(XSTRING& uuid, void* guid)
{
  XSTRING text;
  CLSID   clsid;

  if(!guid) return false;
  if(uuid.IsEmpty()) return false;

  text = uuid;
  if(text.Get()[0] != _C('{'))
    {
      XSTRING wrapped;
      wrapped.Format(NL("{%s}"), text.Get());
      text = wrapped;
    }

  if(FAILED(CLSIDFromString((LPCOLESTR)text.Get(), &clsid))) return false;

  *((winrt::guid*)guid) = winrt::guid(clsid);

  return true;
}


#endif
