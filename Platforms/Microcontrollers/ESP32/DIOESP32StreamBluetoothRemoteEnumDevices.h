/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOESP32StreamBluetoothRemoteEnumDevices.h
* 
* @class      DIOESP32STREAMBLUETOOTHREMOTEENUMDEVICES
* @brief      ESP32 classic Bluetooth devices enumeration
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

#include "DIOStreamBluetoothRemoteEnumDevices.h"
#include "DIOESP32Bluetooth.h"


/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class DIOESP32STREAMBLUETOOTHREMOTEENUMDEVICES : public DIOSTREAMBLUETOOTHREMOTEENUMDEVICES
{
  public:
                                DIOESP32STREAMBLUETOOTHREMOTEENUMDEVICES();
    virtual                    ~DIOESP32STREAMBLUETOOTHREMOTEENUMDEVICES();

    bool                        Search                        ();
    bool                        StopSearch                    (bool waitend);
    bool                        IsSearching                   ();

  private:

    void                        AddFound                      (DIOESP32BLUETOOTH_DEVICE& found);
    static void                 ThreadEnumDevices             (void* param);

    void                        Clean                         ();

    XTHREADCOLLECTED*           threadenumdevices;
    bool                        issearching;
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/


#endif
