/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOESP32StreamTCPIPServer.h
* 
* @class      DIOESP32STREAMTCPIPSERVER
* @brief      ESP32 multisocket TCP/IP server stream
* @ingroup    PLATFORM_ESP32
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

#ifdef DIO_STREAMTCPIP_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XThreadCollected.h"

#include "DIOStreamTCPIPServer.h"


/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define DIOESP32STREAMTCPIPSERVER_MAXCLIENTS  4


/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class DIOESP32STREAMTCPIPSERVER : public DIOSTREAMTCPIPSERVER
{
  public:
                                DIOESP32STREAMTCPIPSERVER     ();
    virtual                    ~DIOESP32STREAMTCPIPSERVER     ();

    bool                        Open                          ();
    bool                        Disconnect                    ();
    bool                        HaltThreads                   ();
    bool                        Close                         ();

  private:

    DIOSTREAM*                  CreateStream                  ();
    bool                        DeleteStream                  (XDWORD index);
    bool                        DeleteAllStreamDisconnected   ();
    bool                        DeleteAllStream               ();
    static void                 ThreadConnection              (void* param);
    #ifdef DIO_STREAMTLS_ACTIVE
    static void                 HandshakeSiblingPump          (void* context, void* selfstream);
    #endif

    void                        Clean                         ();

    XTHREADCOLLECTED*           threadconnection;
    bool                        closing;
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/


#endif
