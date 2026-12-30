/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOESP32StreamBluetooth.h
* 
* @class      DIOESP32STREAMBLUETOOTH
* @brief      ESP32 classic Bluetooth serial stream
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

#ifdef DIO_STREAMBLUETOOTH_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XThreadCollected.h"

#include "DIOStreamBluetooth.h"
#include "DIOESP32Bluetooth.h"


/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class DIOESP32STREAMBLUETOOTH : public DIOSTREAMBLUETOOTH
{
  public:
                                DIOESP32STREAMBLUETOOTH();
    virtual                    ~DIOESP32STREAMBLUETOOTH();

    bool                        Open                          ();
    bool                        Disconnect                    ();
    bool                        Close                         ();

  private:

    static void                 ThreadConnection              (void* param);

    void                        Clean                         ();

    XTHREADCOLLECTED*           threadconnection;
    bool                        isopen;
    XBYTE                       buffer[DIOESP32BLUETOOTH_TXCHUNKSIZE];
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/


#endif
