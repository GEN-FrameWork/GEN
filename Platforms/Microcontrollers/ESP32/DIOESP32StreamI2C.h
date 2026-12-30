/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOESP32StreamI2C.h
* 
* @class      DIOESP32STREAMI2C
* @brief      Data Input/Output ESP32 Stream I2C class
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

#if defined(DIO_ACTIVE) && defined(DIO_STREAMI2C_ACTIVE)

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "driver/i2c_master.h"

#include "XFSMachine.h"
#include "XThreadCollected.h"

#include "DIOStreamI2C.h"


/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define DIOESP32STREAMI2C_TIMEOUT             100
#define DIOESP32STREAMI2C_STRETCHTIMEOUT      10000


/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class DIOESP32STREAMI2C : public DIOSTREAMI2C
{
  public:
                                DIOESP32STREAMI2C             ();
    virtual                    ~DIOESP32STREAMI2C             ();

    bool                        Open                          ();

    bool                        WaitToFilledReadingBuffer     (int filledto = DIOSTREAM_SOMETHINGTOREAD, int timeout = XTIMER_INFINITE);

    XDWORD                      ReadDirect                    (XBYTE* buffer, XDWORD size);
    XDWORD                      WriteDirect                   (XBYTE* buffer, XDWORD size);

    bool                        Disconnect                    ();
    bool                        Close                         ();

  private:

    bool                        UpdateAddress                 ();
    void                        ReleaseDriver                 ();

    static void                 ThreadConnection              (void* param);

    void                        Clean                         ();

    int                         i2cport;
    i2c_master_dev_handle_t     device;
    int                         address;
    int                         maxaddress;
    XDWORD                      sizeread;
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/


#endif
