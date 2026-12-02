/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOWINDOWSCameraEnumDevices.cpp
* 
* @class      DIOWINDOWSCAMERAENUMDEVICES
* @brief      WINDOWS Data Input/Output Camera Enum Devices class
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



#ifdef DIO_CAMERA_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include <mfapi.h>
#include <mfidl.h>

#pragma comment(lib, "mfplat.lib")
#pragma comment(lib, "mf.lib")
#pragma comment(lib, "mfuuid.lib")

#include "DIOWINDOWSCameraEnumDevices.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOWINDOWSCAMERAENUMDEVICES::DIOWINDOWSCAMERAENUMDEVICES()
* @brief      Constructor of class
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOWINDOWSCAMERAENUMDEVICES::DIOWINDOWSCAMERAENUMDEVICES()
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOWINDOWSCAMERAENUMDEVICES::~DIOWINDOWSCAMERAENUMDEVICES()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOWINDOWSCAMERAENUMDEVICES::~DIOWINDOWSCAMERAENUMDEVICES()
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSCAMERAENUMDEVICES::Search()
* @brief      Search
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSCAMERAENUMDEVICES::Search()
{
  DeleteAllDevices();

  HRESULT hr = MFStartup(MF_VERSION);
  if(FAILED(hr)) return false;

  IMFAttributes* attr = NULL;
  hr = MFCreateAttributes(&attr, 1);
  if(FAILED(hr)) { MFShutdown(); return false; }

  hr = attr->SetGUID(MF_DEVSOURCE_ATTRIBUTE_SOURCE_TYPE, MF_DEVSOURCE_ATTRIBUTE_SOURCE_TYPE_VIDCAP_GUID);
  if(FAILED(hr)) { attr->Release(); MFShutdown(); return false; }

  IMFActivate** devices = NULL;
  UINT32 count = 0;
  hr = MFEnumDeviceSources(attr, &devices, &count);
  attr->Release();

  if(SUCCEEDED(hr))
    {
      for(UINT32 i=0; i<count; i++)
        {
          WCHAR* name = NULL;
          UINT32 namelen = 0;
          devices[i]->GetAllocatedString(MF_DEVSOURCE_ATTRIBUTE_FRIENDLY_NAME, &name, &namelen);

          DIOCAMERADEVICE* device = GEN_NEW DIOCAMERADEVICE();
          if(device)
            {
              device->SetType(DIOCAMERA_TYPE_USB_WEB);
              device->GetID()->Format(_L("%u"), (XDWORD)i);
              if(name) device->GetName()->Set(name);
              this->devices.Add(device);
            }

          if(name) CoTaskMemFree(name);
          devices[i]->Release();
        }
      CoTaskMemFree(devices);
    }

  MFShutdown();
  return (this->devices.GetSize() > 0);
}

#endif
