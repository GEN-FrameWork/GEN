/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOESP32StreamTCPIP.h
* 
* @class      DIOESP32STREAMTCPIP
* @brief      ESP32 TCP/IP stream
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

#include "XFSMachine.h"
#include "XThreadCollected.h"

#include "DIOStreamTCPIP.h"


/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

enum DIOESP32TCPIPFSMEVENTS
{
  DIOESP32TCPIPFSMEVENT_NONE = 0,
  DIOESP32TCPIPFSMEVENT_GETTINGCONNECTION,
  DIOESP32TCPIPFSMEVENT_CONNECTED,
  DIOESP32TCPIPFSMEVENT_WAITINGTOREAD,
  DIOESP32TCPIPFSMEVENT_DISCONNECTING,

  DIOESP32TCPIP_LASTEVENT
};


enum DIOESP32TCPIPFSMSTATES
{
  DIOESP32TCPIPFSMSTATE_NONE = 0,
  DIOESP32TCPIPFSMSTATE_GETTINGCONNECTION,
  DIOESP32TCPIPFSMSTATE_CONNECTED,
  DIOESP32TCPIPFSMSTATE_WAITINGTOREAD,
  DIOESP32TCPIPFSMSTATE_DISCONNECTING,

  DIOESP32TCPIP_LASTSTATE
};


#define DIOESP32STREAMTCPIP_CHUNKSIZE         512
#define DIOESP32STREAMTCPIP_MAXEXCHANGE       4096


/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class DIOESP32STREAMTCPIP : public DIOSTREAMTCPIP, public XFSMACHINE
{
  public:
                                DIOESP32STREAMTCPIP();
    virtual                    ~DIOESP32STREAMTCPIP();

    bool                        Open                          ();
    bool                        Disconnect                    ();
    bool                        Close                         ();

    int                         GetHandleSocket               ();
    void                        SetHandleSocket               (int handlesocket);
    bool                        SocketBuffers_Exchange        ();

  private:

    bool                        GetHandleServer               ();
    bool                        GetHandleClient               ();
    bool                        Exchange                      (bool addstatistics);
    static void                 ThreadConnection              (void* param);
    void                        Clean                         ();

    XTHREADCOLLECTED*           threadconnection;
    int                         handlesocket;
    bool                        countedmultiserver;
    bool                        isopen;
    XBYTE                       buffer[DIOESP32STREAMTCPIP_CHUNKSIZE];
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/


#endif
