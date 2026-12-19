/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       INPANDROIDFactory.cpp
* 
* @class      INPANDROIDFACTORY
* @brief      ANDROID input factory class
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


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "INPANDROIDFactory.h"

#include "XTrace.h"

#include "GRPScreen.h"

#include "INPANDROIDDeviceKeyboard.h"
#include "INPANDROIDDeviceMouse.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         INPDEVICE* INPANDROIDFACTORY::CreateDevice(INPDEVICE_TYPE type, void* param)
* @brief      Create device
* @ingroup    PLATFORM_ANDROID
* 
* @param[in]  type : device type of the input device
* @param[in]  param : param to create device (in windows need handle to windows)
* 
* @return     INPDEVICE* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
INPDEVICE* INPANDROIDFACTORY::CreateDevice(INPDEVICE_TYPE type, void* param)
{
  INPDEVICE* inpdevice    = NULL;

  switch(type)
    {
      case INPDEVICE_TYPE_KEYBOARD :  { INPANDROIDDEVICEKEYBOARD* keyboard = GEN_NEW INPANDROIDDEVICEKEYBOARD();
                                        if(keyboard)
                                          {
                                            keyboard->SetScreen(param);
                                            inpdevice = keyboard;
                                          }
                                      }
                                      break;

      case INPDEVICE_TYPE_MOUSE    :  { INPANDROIDDEVICEMOUSE* mouse = GEN_NEW INPANDROIDDEVICEMOUSE();
                                        if(mouse)
                                          {
                                            mouse->SetScreen(param);
                                            inpdevice = mouse;
                                          }
                                      }
                                      break;

                       default     :  break;

    }

  return inpdevice;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool INPANDROIDFACTORY::DeleteDevice(INPDEVICE* device)
* @brief      Delete device
* @ingroup    PLATFORM_ANDROID
* 
* @param[in]  device : device to delete
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool INPANDROIDFACTORY::DeleteDevice(INPDEVICE* device)
{
  if(!device)  return false;

  INPDEVICE* inpdevice    = NULL;

  switch(device->GetType())
    {
      case INPDEVICE_TYPE_KEYBOARD :  { INPANDROIDDEVICEKEYBOARD* keyboard = GEN_NEW INPANDROIDDEVICEKEYBOARD();
                                        if(keyboard) GEN_DELETE keyboard;                                          
                                      }
                                      break;

      case INPDEVICE_TYPE_MOUSE    :  { INPANDROIDDEVICEMOUSE* mouse = GEN_NEW INPANDROIDDEVICEMOUSE();
                                        if(mouse) GEN_DELETE mouse;                                        
                                      }
                                      break;

                       default     :  break;
    }


  return true;
}

