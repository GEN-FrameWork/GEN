/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOLINUXCameraEnumDevices.cpp
* 
* @class      DIOLINUXCAMERAENUMDEVICES
* @brief      LINUX Data Input/Output Camera Enum Devices class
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



#ifdef DIO_CAMERA_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/videodev2.h>

#include "DIOLINUXCameraEnumDevices.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOLINUXCAMERAENUMDEVICES::DIOLINUXCAMERAENUMDEVICES()
* @brief      Constructor of class
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXCAMERAENUMDEVICES::DIOLINUXCAMERAENUMDEVICES()
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOLINUXCAMERAENUMDEVICES::~DIOLINUXCAMERAENUMDEVICES()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXCAMERAENUMDEVICES::~DIOLINUXCAMERAENUMDEVICES()
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXCAMERAENUMDEVICES::Search()
* @brief      Search
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXCAMERAENUMDEVICES::Search()
{
  DeleteAllDevices();

  for(int i=0; i<64; i++)
    {
      char path[64];
      snprintf(path, sizeof(path), "/dev/video%d", i);

      int fd = open(path, O_RDONLY | O_CLOEXEC);
      if(fd < 0) continue;

      struct v4l2_capability cap;
      memset(&cap, 0, sizeof(cap));
      bool ok = (ioctl(fd, VIDIOC_QUERYCAP, &cap) == 0);
      close(fd);

      if(!ok) continue;

      // Prefer device_caps when present: metadata nodes often still set VIDEO_CAPTURE on
      // the legacy capabilities bitmask and would duplicate/hang if opened as a camera.
      const __u32 usable = (cap.capabilities & V4L2_CAP_DEVICE_CAPS) ? cap.device_caps : cap.capabilities;
      if(!(usable & V4L2_CAP_VIDEO_CAPTURE)) continue;
      if((usable & V4L2_CAP_META_CAPTURE) && !(usable & V4L2_CAP_VIDEO_CAPTURE)) continue;

      DIOCAMERADEVICE* device = GEN_NEW DIOCAMERADEVICE();
      if(!device) continue;

      device->SetType(DIOCAMERA_TYPE_USB_WEB);
      device->GetID()->Set(path);
      device->GetName()->Set((char*)cap.card);

      devices.Add(device);
    }

  return (devices.GetSize() > 0);
}

#endif
