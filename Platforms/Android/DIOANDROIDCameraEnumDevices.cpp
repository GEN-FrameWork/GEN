/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOANDROIDCameraEnumDevices.cpp
* 
* @class      DIOANDROIDCAMERAENUMDEVICES
* @brief      ANDROID Data Input/Output Camera Enum Devices class
* @ingroup    PLATFORM_ANDROID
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

#include <camera/NdkCameraManager.h>

#include "DIOCameraDevice.h"
#include "DIOANDROIDCameraEnumDevices.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOANDROIDCAMERAENUMDEVICES::DIOANDROIDCAMERAENUMDEVICES()
* @brief      Constructor of class
* @ingroup    PLATFORM_ANDROID
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOANDROIDCAMERAENUMDEVICES::DIOANDROIDCAMERAENUMDEVICES()
{
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOANDROIDCAMERAENUMDEVICES::~DIOANDROIDCAMERAENUMDEVICES()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ANDROID
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOANDROIDCAMERAENUMDEVICES::~DIOANDROIDCAMERAENUMDEVICES()
{
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDCAMERAENUMDEVICES::Search()
* @brief      Search
* @ingroup    PLATFORM_ANDROID
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDCAMERAENUMDEVICES::Search()
{
  DeleteAllDevices();

  ACameraManager* manager = ACameraManager_create();
  if(!manager) return false;

  ACameraIdList* idlist = NULL;
  camera_status_t st = ACameraManager_getCameraIdList(manager, &idlist);
  if(st != ACAMERA_OK || !idlist)
    {
      ACameraManager_delete(manager);
      return false;
    }

  for(int i=0; i<idlist->numCameras; i++)
    {
      DIOCAMERADEVICE* device = GEN_NEW DIOCAMERADEVICE();
      if(!device) continue;

      device->SetType(DIOCAMERA_TYPE_ANDROID);
      device->GetID()->Set(idlist->cameraIds[i]);
      device->GetName()->Format(_L("Android Camera %d"), i);
      devices.Add(device);
    }

  ACameraManager_deleteCameraIdList(idlist);
  ACameraManager_delete(manager);
  return true;
}

#endif
