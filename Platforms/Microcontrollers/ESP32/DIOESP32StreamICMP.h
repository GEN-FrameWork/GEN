/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOESP32StreamICMP.h
* 
* @class      DIOESP32STREAMICMP
* @brief      ESP32 ICMP stream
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

#ifdef DIO_STREAMICMP_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XFSMachine.h"
#include "XThreadCollected.h"

#include "DIOStreamICMP.h"
#include "DIOESP32Network.h"


/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

enum DIOESP32ICMPFSMEVENTS
{
  DIOESP32ICMPFSMEVENT_NONE = 0,
  DIOESP32ICMPFSMEVENT_GETTINGCONNECTION,
  DIOESP32ICMPFSMEVENT_CONNECTED,
  DIOESP32ICMPFSMEVENT_WAITINGTOREAD,
  DIOESP32ICMPFSMEVENT_DISCONNECTING,

  DIOESP32ICMP_LASTEVENT
};


enum DIOESP32ICMPFSMSTATES
{
  DIOESP32ICMPFSMSTATE_NONE = 0,
  DIOESP32ICMPFSMSTATE_GETTINGCONNECTION,
  DIOESP32ICMPFSMSTATE_CONNECTED,
  DIOESP32ICMPFSMSTATE_WAITINGTOREAD,
  DIOESP32ICMPFSMSTATE_DISCONNECTING,

  DIOESP32ICMP_LASTSTATE
};


/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class DIOESP32STREAMICMP : public DIOSTREAMICMP, public XFSMACHINE
{
  public:
                                DIOESP32STREAMICMP();
    virtual                    ~DIOESP32STREAMICMP();

    bool                        Open                          ();
    bool                        Disconnect                    ();
    bool                        Close                         ();

  private:

    bool                        Exchange                      ();
    static void                 ThreadConnection              (void* param);
    void                        Clean                         ();

    XTHREADCOLLECTED*           threadconnection;
    int                         handle;
    bool                        isopen;
    XBYTE                       buffer[DIOESP32NETWORK_MAXDATAGRAM];
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/


#endif
