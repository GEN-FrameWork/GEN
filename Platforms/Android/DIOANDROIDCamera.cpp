/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOANDROIDCamera.cpp
* 
* @class      DIOANDROIDCAMERA
* @brief      ANDROID Data Input/Output Camera class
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
#ifdef DIO_CAMERA_ANDROID_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include <string.h>

#include <camera/NdkCameraManager.h>
#include <camera/NdkCameraDevice.h>
#include <camera/NdkCameraCaptureSession.h>
#include <media/NdkImageReader.h>

#include "DIOANDROIDCamera.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/





/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOANDROIDCAMERA::DIOANDROIDCAMERA()
* @brief      Constructor of class
* @ingroup    PLATFORM_ANDROID
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOANDROIDCAMERA::DIOANDROIDCAMERA()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOANDROIDCAMERA::~DIOANDROIDCAMERA()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ANDROID
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOANDROIDCAMERA::~DIOANDROIDCAMERA()
{
  End();
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDCAMERA::OpenDevice()
* @brief      Open device exclusive NDK Camera2
* @ingroup    PLATFORM_ANDROID
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDCAMERA::OpenDevice()
{
  if(!config) return false;

  manager = ACameraManager_create();
  if(!manager)
    {
      SetLastError(1, _L("ACameraManager_create failed."));
      return false;
    }

  ACameraIdList* idlist = NULL;
  camera_status_t st = ACameraManager_getCameraIdList(manager, &idlist);
  if(st != ACAMERA_OK || !idlist || idlist->numCameras <= 0)
    {
      SetLastError((XDWORD)st, _L("No Android cameras available."));
      CloseDevice();
      return false;
    }

  const char* camid = idlist->cameraIds[0];
  if(!config->GetDeviceID()->IsEmpty())
    {
      XBUFFER ascii;
      config->GetDeviceID()->ConvertToASCII(ascii);
      for(int i=0; i<idlist->numCameras; i++)
        {
          if(!strcmp(idlist->cameraIds[i], (char*)ascii.Get()))
            {
              camid = idlist->cameraIds[i];
              break;
            }
        }
    }

  ACameraDevice_StateCallbacks callbacks;
  memset(&callbacks, 0, sizeof(callbacks));
  callbacks.context        = this;
  callbacks.onDisconnected = DIOANDROIDCAMERA::DIOANDROIDCAMERA_OnDisconnected;
  callbacks.onError        = DIOANDROIDCAMERA::DIOANDROIDCAMERA_OnError;

  // Exclusive open: fails if another client already holds the device.
  st = ACameraManager_openCamera(manager, camid, &callbacks, &device);
  ACameraManager_deleteCameraIdList(idlist);

  if(st != ACAMERA_OK || !device)
    {
      SetLastError((XDWORD)st, _L("ACameraManager_openCamera failed (device may be locked)."));
      CloseDevice();
      return false;
    }

  width  = config->GetWidth()  ? config->GetWidth()  : 640;
  height = config->GetHeight() ? config->GetHeight() : 480;

  media_status_t mst = AImageReader_new((int32_t)width, (int32_t)height, AIMAGE_FORMAT_YUV_420_888, 4, &imagereader);
  if(mst != AMEDIA_OK || !imagereader)
    {
      SetLastError((XDWORD)mst, _L("AImageReader_new failed."));
      CloseDevice();
      return false;
    }

  AImageReader_getWindow(imagereader, &nativewindow);
  if(!nativewindow)
    {
      SetLastError(2, _L("AImageReader_getWindow failed."));
      CloseDevice();
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDCAMERA::CloseDevice()
* @brief      Close device
* @ingroup    PLATFORM_ANDROID
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDCAMERA::CloseDevice()
{
  if(session)
    {
      ACameraCaptureSession_close(session);
      session = NULL;
    }

  if(device)
    {
      ACameraDevice_close(device);
      device = NULL;
    }

  if(imagereader)
    {
      AImageReader_delete(imagereader);
      imagereader = NULL;
      nativewindow = NULL;
    }

  if(manager)
    {
      ACameraManager_delete(manager);
      manager = NULL;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDCAMERA::CaptureOneFrame(DIOCAMERAFRAME& frame)
* @brief      Capture one frame
* @ingroup    PLATFORM_ANDROID
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDCAMERA::CaptureOneFrame(DIOCAMERAFRAME& frame)
{
  if(!imagereader) return false;

  AImage* image = NULL;
  media_status_t st = AImageReader_acquireLatestImage(imagereader, &image);
  if(st != AMEDIA_OK || !image) return false;

  int32_t w = 0;
  int32_t h = 0;
  AImage_getWidth(image, &w);
  AImage_getHeight(image, &h);

  uint8_t* ydata = NULL;
  int      ylen  = 0;
  AImage_getPlaneData(image, 0, &ydata, &ylen);

  frame.SetWidth((XDWORD)w);
  frame.SetHeight((XDWORD)h);
  frame.SetStride((XDWORD)w);
  frame.SetPixelFormat(DIOCAMERA_PIXELFORMAT_NV12);
  frame.GetBuffer()->Delete();
  if(ydata && ylen > 0) frame.GetBuffer()->Add((XBYTE*)ydata, (XDWORD)ylen);

  AImage_delete(image);
  return (frame.GetBuffer()->GetSize() > 0);
}


void DIOANDROIDCAMERA::DIOANDROIDCAMERA_OnDisconnected(void* context, ACameraDevice* device)
{
  (void)context;
  (void)device;
}

void DIOANDROIDCAMERA::DIOANDROIDCAMERA_OnError(void* context, ACameraDevice* device, int error)
{
  (void)context;
  (void)device;
  (void)error;
}
/**-------------------------------------------------------------------------------------------------------------------
* 

* @fn         void DIOANDROIDCAMERA::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_ANDROID
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOANDROIDCAMERA::Clean()
{
  manager      = NULL;
  device       = NULL;
  session      = NULL;
  imagereader = NULL;
  nativewindow = NULL;
  width        = 0;
  height       = 0;
}


#endif
#endif
