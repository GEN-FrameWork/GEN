/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       INPWINDOWSFactory.cpp
* 
* @class      INPWINDOWSFACTORY
* @brief      WINDOWS Input factory class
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


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "INPWINDOWSFactory.h"

#include "INPWINDOWSDeviceKeyboard.h"
#include "INPWINDOWSDeviceMouse.h"

#include "INPWINDOWSSimulate.h"
#include "INPWINDOWSCapture.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         INPDEVICE* INPWINDOWSFACTORY::CreateDevice(INPDEVICE_TYPE type, void* param)
* @brief      Create device
* @ingroup    PLATFORM_WINDOWS
* 
* @param[in]  type : device type of the input device
* @param[in]  param : param to create device (in windows need handle to windows)
* 
* @return     INPDEVICE* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
INPDEVICE* INPWINDOWSFACTORY::CreateDevice(INPDEVICE_TYPE type, void* param)
{
  INPDEVICE* inpdevice = NULL;

  switch(type)
    {
      case INPDEVICE_TYPE_NONE          :

      case INPDEVICE_TYPE_JOSTICK       :
      case INPDEVICE_TYPE_TOUCHSCREEN   :
      case INPDEVICE_TYPE_WIIMOTE       : break;

      case INPDEVICE_TYPE_KEYBOARD      : { INPWINDOWSDEVICEKEYBOARD* keyboard = GEN_NEW INPWINDOWSDEVICEKEYBOARD();
                                            if(keyboard)
                                              {
                                                keyboard->SetScreen(param);
                                                inpdevice = keyboard;
                                              }
                                          }
                                          break;

      case INPDEVICE_TYPE_MOUSE         : { INPWINDOWSDEVICEMOUSE* mouse = GEN_NEW INPWINDOWSDEVICEMOUSE();
                                            if(mouse)
                                              {
                                                mouse->SetScreen(param);
                                                inpdevice = mouse;
                                              }
                                          }
                                          break;

    }

  return inpdevice;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool INPWINDOWSFACTORY::DeleteDevice(INPDEVICE* device)
* @brief      Delete device
* @ingroup    PLATFORM_WINDOWS
* 
* @param[in]  device : device to delete
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool INPWINDOWSFACTORY::DeleteDevice(INPDEVICE* device)
{
  if(!device)  return false;

  GEN_DELETE device;

  return true;
}


#ifdef INP_SIMULATE_ACTIVE
/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         INPSIMULATE* INPWINDOWSFACTORY::CreateSimulator()
* @brief      Create simulator
* @ingroup    PLATFORM_WINDOWS
* 
* @return     INPSIMULATE* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
INPSIMULATE* INPWINDOWSFACTORY::CreateSimulator()
{
  INPSIMULATE* inpsimulated = (INPSIMULATE*)GEN_NEW INPWINDOWSSIMULATE();

  return inpsimulated;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool INPWINDOWSFACTORY::DeleteSimulator(INPSIMULATE* inputsimulated)
* @brief      Delete simulator
* @ingroup    PLATFORM_WINDOWS
* 
* @param[in]  inputsimulated : Inputsimulated pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool INPWINDOWSFACTORY::DeleteSimulator(INPSIMULATE* inputsimulated)
{
  INPWINDOWSSIMULATE* inpsimulated = (INPWINDOWSSIMULATE*)inputsimulated;

  if(!inpsimulated)
    {
      return false;
    }

  GEN_DELETE inpsimulated;

  return true;
}
#endif


#ifdef INP_CAPTURE_ACTIVE
/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         INPCAPTURE* INPWINDOWSFACTORY::CreateCapture()
* @brief      Create capture
* @ingroup    PLATFORM_WINDOWS
* 
* @return     INPCAPTURE* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
INPCAPTURE* INPWINDOWSFACTORY::CreateCapture()
{
  INPCAPTURE* inpcapture = (INPCAPTURE*)GEN_NEW INPWINDOWSCAPTURE();

  return inpcapture;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool INPWINDOWSFACTORY::DeleteCapture(INPCAPTURE* inputcapture)
* @brief      Delete capture
* @ingroup    PLATFORM_WINDOWS
* 
* @param[in]  inputcapture : Inputcapture pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool INPWINDOWSFACTORY::DeleteCapture(INPCAPTURE* inputcapture)
{
  INPWINDOWSCAPTURE* inpcapture = (INPWINDOWSCAPTURE*)inputcapture;

  if(!inpcapture)
    {
      return false;
    }

  GEN_DELETE inpcapture;

  return true;
}

#endif

