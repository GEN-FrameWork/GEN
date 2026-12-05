/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOWINDOWSMicEnumDevices.cpp
* 
* @class      DIOWINDOWSMICENUMDEVICES
* @brief      WINDOWS Data Input/Output Mic Enum Devices class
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



#ifdef DIO_MIC_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include <windows.h>
#include <mmdeviceapi.h>
#include <functiondiscoverykeys_devpkey.h>

#include "DIOWINDOWSMicEnumDevices.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOWINDOWSMICENUMDEVICES::DIOWINDOWSMICENUMDEVICES()
* @brief      Constructor of class
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOWINDOWSMICENUMDEVICES::DIOWINDOWSMICENUMDEVICES()
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOWINDOWSMICENUMDEVICES::~DIOWINDOWSMICENUMDEVICES()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOWINDOWSMICENUMDEVICES::~DIOWINDOWSMICENUMDEVICES()
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSMICENUMDEVICES::Search()
* @brief      Search
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSMICENUMDEVICES::Search()
{
  DeleteAllDevices();

  HRESULT hr = CoInitializeEx(NULL, COINIT_MULTITHREADED);
  bool    couninit = SUCCEEDED(hr);
  if(hr == RPC_E_CHANGED_MODE) couninit = false;

  IMMDeviceEnumerator* enumerator = NULL;
  hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), NULL, CLSCTX_ALL, __uuidof(IMMDeviceEnumerator), (void**)&enumerator);
  if(FAILED(hr) || !enumerator)
    {
      if(couninit) CoUninitialize();
      return false;
    }

  IMMDeviceCollection* collection = NULL;
  hr = enumerator->EnumAudioEndpoints(eCapture, DEVICE_STATE_ACTIVE, &collection);
  if(FAILED(hr) || !collection)
    {
      enumerator->Release();
      if(couninit) CoUninitialize();
      return false;
    }

  UINT count = 0;
  collection->GetCount(&count);

  for(UINT i=0; i<count; i++)
    {
      IMMDevice* endpoint = NULL;
      if(FAILED(collection->Item(i, &endpoint)) || !endpoint) continue;

      LPWSTR idw = NULL;
      endpoint->GetId(&idw);

      IPropertyStore* props = NULL;
      PROPVARIANT     varName;
      PropVariantInit(&varName);

      DIOMICDEVICE* device = GEN_NEW DIOMICDEVICE();
      if(device)
        {
          device->SetType(DIOMIC_TYPE_WINDOWS);
          if(idw) device->GetID()->Set(idw);

          if(SUCCEEDED(endpoint->OpenPropertyStore(STGM_READ, &props)) && props)
            {
              if(SUCCEEDED(props->GetValue(PKEY_Device_FriendlyName, &varName)) && varName.vt == VT_LPWSTR && varName.pwszVal)
                {
                  device->GetName()->Set(varName.pwszVal);
                }
              props->Release();
            }

          if(device->GetName()->IsEmpty() && idw) device->GetName()->Set(idw);
          devices.Add(device);
        }

      PropVariantClear(&varName);
      if(idw) CoTaskMemFree(idw);
      endpoint->Release();
    }

  collection->Release();
  enumerator->Release();
  if(couninit) CoUninitialize();

  return !devices.IsEmpty();
}


#endif
