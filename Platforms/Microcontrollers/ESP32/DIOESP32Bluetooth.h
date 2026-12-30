/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOESP32Bluetooth.h
* 
* @class      DIOESP32BLUETOOTH
* @brief      ESP32 shared Bluetooth driver services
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

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XBase.h"
#include "XString.h"


/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define DIOESP32BLUETOOTH_DEVICENAME          "GEN ESP32"
#define DIOESP32BLUETOOTH_MAXNAME             32
#define DIOESP32BLUETOOTH_MAXADV              62
#define DIOESP32BLUETOOTH_MAXSCAN             16
#define DIOESP32BLUETOOTH_RXBUFFERSIZE        2048
#define DIOESP32BLUETOOTH_TXCHUNKSIZE         512
#define DIOESP32BLUETOOTH_INITTIMEOUT         5000    // milliseconds
#define DIOESP32BLUETOOTH_INQUIRYLENGTH       8       // units of 1.28 seconds
#define DIOESP32BLUETOOTH_BLESCANTIME         10      // seconds
#define DIOESP32BLUETOOTH_MAXUUID             16

enum DIOESP32BLUETOOTH_STATE
{
  DIOESP32BLUETOOTH_STATE_IDLE            = 0 ,
  DIOESP32BLUETOOTH_STATE_CONNECTING          ,
  DIOESP32BLUETOOTH_STATE_CONNECTED           ,
  DIOESP32BLUETOOTH_STATE_CLOSED
};

typedef struct
{
  XBYTE                 MAC[6];
  XBYTE                 name[DIOESP32BLUETOOTH_MAXNAME + 1];
  int                   rssi;
  XBYTE                 addresstype;
  XBYTE                 adv[DIOESP32BLUETOOTH_MAXADV];
  XBYTE                 advsize;
} DIOESP32BLUETOOTH_DEVICE;


/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class DIOESP32BLUETOOTH
{
  public:
    static bool                         Ini                           ();
    static bool                         GetLocalMAC                   (XBYTE* MAC);

    #ifdef DIO_STREAMBLUETOOTH_ACTIVE
    static bool                         Classic_ScanStart             ();
    static bool                         Classic_IsScanning            ();
    static void                         Classic_ScanStop              ();
    static bool                         Classic_ScanGetNext           (DIOESP32BLUETOOTH_DEVICE& device);

    static bool                         SPP_Open                      (bool isserver, XBYTE* MAC, int channel, XSTRING* PIN);
    static DIOESP32BLUETOOTH_STATE      SPP_GetState                  ();
    static XDWORD                       SPP_Read                      (XBYTE* buffer, XDWORD size);
    static XDWORD                       SPP_Write                     (XBYTE* buffer, XDWORD size);
    static void                         SPP_Close                     ();
    #endif

    #ifdef DIO_STREAMBLUETOOTHLE_ACTIVE
    static bool                         BLE_ScanStart                 ();
    static bool                         BLE_IsScanning                ();
    static void                         BLE_ScanStop                  ();
    static bool                         BLE_ScanGetNext               (DIOESP32BLUETOOTH_DEVICE& device);

    static bool                         GATT_Open                     (XBYTE* MAC, XSTRING* serviceUUID, XSTRING* characteristicUUID);
    static DIOESP32BLUETOOTH_STATE      GATT_GetState                 ();
    static XDWORD                       GATT_Read                     (XBYTE* buffer, XDWORD size);
    static XDWORD                       GATT_Write                    (XBYTE* buffer, XDWORD size);
    static void                         GATT_Close                    ();
    #endif

  private:
                                        DIOESP32BLUETOOTH             ();
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/
