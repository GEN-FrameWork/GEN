/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       GRPLINUXFactory.cpp
* 
* @class      GRPLINUXFACTORY
* @brief      LINUX Graphics factory class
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


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "GRPLINUXFactory.h"

#include "XFactoryMacros.h"
#include "XString.h"
#include "XTrace.h"

#ifdef LINUX_X11_ACTIVE
#include "GRPLINUXScreenX11.h"
#elif defined(LINUX_WAYLAND_ACTIVE)
#include "GRPLINUXScreenWayland.h"
#else
#include "GRPLINUXScreenFrameBuffer.h"
#endif

#ifdef GRP_DESKTOPMANAGER_ACTIVE
#include "GRPLINUXDesktopManager.h"
#endif


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRPSCREEN* GRPLINUXFACTORY::CreateScreen()
* @brief      Create screen
* @ingroup    PLATFORM_LINUX
* 
* @return     GRPSCREEN* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRPSCREEN* GRPLINUXFACTORY::CreateScreen()
{
  GRPSCREEN* screen = NULL;

  #ifdef LINUX_X11_ACTIVE
  screen =  (GRPSCREEN*)GEN_NEW GRPLINUXSCREENX11;
  #elif defined(LINUX_WAYLAND_ACTIVE)
  screen =  (GRPSCREEN*)GEN_NEW GRPLINUXSCREENWAYLAND;
  #else
  screen =  (GRPSCREEN*)GEN_NEW GRPLINUXSCREENFRAMEBUFFER;
  #endif

  return screen;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPLINUXFACTORY::DeleteScreen(GRPSCREEN* screen)
* @brief      Delete screen
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  screen : Screen object to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPLINUXFACTORY::DeleteScreen(GRPSCREEN* screen)
{
  if(!screen) return false;

  GEN_DELETE screen;

  return true;
}


#ifdef GRP_DESKTOPMANAGER_ACTIVE
CREATEFUNC(GRPLINUXFACTORY, GRPDESKTOPMANAGER    , GRPLINUXDESKTOPMANAGER    , CreateDesktopManager)
DELETEFUNC(GRPLINUXFACTORY, GRPDESKTOPMANAGER     , GRPLINUXDESKTOPMANAGER    , DeleteDesktopManager)
#endif

