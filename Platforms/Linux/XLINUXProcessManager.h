/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       XLINUXProcessManager.h
* 
* @class      XLINUXPROCESSMANAGER
* @brief      LINUX eXtended Utils process management class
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

#pragma once

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#ifdef LINUX_X11_ACTIVE
#include <X11/Xlib.h>
#endif

#include "XVector.h"
#include "XString.h"
#include "XProcessManager.h"

/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/


/*---- CLASS ---------------------------------------------------------------------------------------------------------*/


class XLINUXPROCESSMANAGER : public XPROCESSMANAGER
{
  public:
                            XLINUXPROCESSMANAGER            ();
    virtual                ~XLINUXPROCESSMANAGER            ();

    bool                    MakeSystemCommand               (XCHAR* command);    
    bool                    MakeCommand                     (XCHAR* command, XBUFFER* out = NULL, int* returncode = NULL);

    bool                    OpenURL                         (XCHAR* url);

    bool                    Application_Execute             (XCHAR* applicationpath, XCHAR* params = NULL, XBUFFER* in = NULL, XBUFFER* out = NULL, int* returncode = NULL);
    bool                    Application_Execute             (XBUFFER* applicationpath, XBUFFER* params = NULL, XBUFFER* in = NULL, XBUFFER* out = NULL, int* returncode = NULL);

    bool                    Application_IsRunning           (XCHAR* command, XDWORD* ID = NULL);
    bool                    Application_GetRunningList      (XVECTOR<XPROCESS*>& applist, bool onlywithvalidwindow = false);
    bool                    Application_FindWindowAtPoint   (int screenx, int screeny, XPROCESS& outprocess);
    bool                    Application_Terminate           (XDWORD processID, XDWORD exitcode = 0);

  private:


    #ifdef LINUX_X11_ACTIVE
    static int              XLINUXProcessManager_XErrorIgnore(Display* display, XErrorEvent* event);
    static bool             XLINUXProcessManager_GetWindowPid(Display* display, Window window, XDWORD& outpid);
    static bool             XLINUXProcessManager_GetWindowTitle(Display* display, Window window, XSTRING& title);
    static bool             XLINUXProcessManager_GetWindowRect(Display* display, Window window, GRPRECTINT& rect);
    static void             XLINUXProcessManager_CollectWindows(Display* display, Window window, XVECTOR<Window>& windows, int depth);
    static bool             XLINUXProcessManager_FillFromWindow(Display* display, Window window, XPROCESS& process);
    #endif

    void                    Clean                           ();
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/

