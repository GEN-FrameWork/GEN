/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOANDROIDWifiManagerMode.h
* 
* @class      DIOANDROIDWIFIMANAGERMODE
* @brief      ANDROID Data Input/Output Wifi Manager Mode class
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

#pragma once

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOWifiManagerMode.h"



/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/



/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class DIOANDROIDWIFIMANAGERMODE : public DIOWIFIMANAGERMODE
{
  public:
                                      DIOANDROIDWIFIMANAGERMODE     ();
    virtual                          ~DIOANDROIDWIFIMANAGERMODE     ();

    bool                              SetMode_AP                    (XCHAR* SSID, XCHAR* password, bool serialize);
    bool                              SetMode_Client                (XCHAR* SSID, XCHAR* password, bool serialize);    

    bool                              IsDisconnected                ();
    bool                              Disconnect                    ();  

    bool                              APList_Reload                 ();

  private:

    bool                              SetMode_ClientConfiguration   (XCHAR* SSID, XCHAR* password, bool serialize);
    bool                              SetMode_ClientSpecifier       (XCHAR* SSID, XCHAR* password);

    bool                              RegisterSpecifierNatives      ();
    void                              ReleaseSpecifier              ();

    bool                              IsConnected                   ();

    void                              Clean                         ();

    bool                              specifieractive;
    bool                              specifieravailable;
    XSTRING                           ssidclient;
};



/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/
