/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOSPIEPAPERDisplaySSD1681.h
* 
* @class      DIOSPIEPAPERDISPLAYSSD1681
* @brief      Data Input/Output SPI Display e-Paper SSD1681 class
* @ingroup    DATAIO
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

#include <stdio.h>

#include "DIOGPIO.h"
#include "DIODeviceSPI.h"
#include "DIODisplayDevice.h"


/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/


#define DIOSPIEPAPERDISPLAYSSD1681_WIDTH                 200
#define DIOSPIEPAPERDISPLAYSSD1681_HEIGHT                200

#define DIOSPIEPAPERDISPLAYSSD1681_COLOR_BLACK           0
#define DIOSPIEPAPERDISPLAYSSD1681_COLOR_WHITE           1

#define DIOSPIEPAPERDISPLAYSSD1681_ROTATION_0            DIODISPLAYDEVICE_ROTATION_0
#define DIOSPIEPAPERDISPLAYSSD1681_ROTATION_90           DIODISPLAYDEVICE_ROTATION_90
#define DIOSPIEPAPERDISPLAYSSD1681_ROTATION_180          DIODISPLAYDEVICE_ROTATION_180
#define DIOSPIEPAPERDISPLAYSSD1681_ROTATION_270          DIODISPLAYDEVICE_ROTATION_270

#define DIOSPIEPAPERDISPLAYSSD1681_CMD_DRIVER_OUTPUT     0x01
#define DIOSPIEPAPERDISPLAYSSD1681_CMD_GATE_VOLTAGE      0x03
#define DIOSPIEPAPERDISPLAYSSD1681_CMD_SOURCE_VOLTAGE    0x04
#define DIOSPIEPAPERDISPLAYSSD1681_CMD_DEEP_SLEEP        0x10
#define DIOSPIEPAPERDISPLAYSSD1681_CMD_DATA_ENTRY        0x11
#define DIOSPIEPAPERDISPLAYSSD1681_CMD_SWRESET           0x12
#define DIOSPIEPAPERDISPLAYSSD1681_CMD_TEMP_SENSOR       0x18
#define DIOSPIEPAPERDISPLAYSSD1681_CMD_MASTER_ACTIVATE   0x20
#define DIOSPIEPAPERDISPLAYSSD1681_CMD_UPDATE_CTRL       0x22
#define DIOSPIEPAPERDISPLAYSSD1681_CMD_WRITE_RAM         0x24
#define DIOSPIEPAPERDISPLAYSSD1681_CMD_WRITE_VCOM        0x2C
#define DIOSPIEPAPERDISPLAYSSD1681_CMD_WRITE_LUT         0x32
#define DIOSPIEPAPERDISPLAYSSD1681_CMD_BORDER            0x3C
#define DIOSPIEPAPERDISPLAYSSD1681_CMD_END_OPTION        0x3F
#define DIOSPIEPAPERDISPLAYSSD1681_CMD_RAM_X             0x44
#define DIOSPIEPAPERDISPLAYSSD1681_CMD_RAM_Y             0x45
#define DIOSPIEPAPERDISPLAYSSD1681_CMD_RAM_X_COUNT       0x4E
#define DIOSPIEPAPERDISPLAYSSD1681_CMD_RAM_Y_COUNT       0x4F

#define DIOSPIEPAPERDISPLAYSSD1681_BUSY_TIMEOUT          10000


/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class DIOSPIEPAPERDISPLAYSSD1681 : public DIODISPLAYDEVICE, public DIODEVICESPI
{
  public:
                            DIOSPIEPAPERDISPLAYSSD1681      (XDWORD width, XDWORD height);
    virtual                ~DIOSPIEPAPERDISPLAYSSD1681      ();

    bool                    IniDevice                       ();

    bool                    Clear                           (XBYTE color = DIOSPIEPAPERDISPLAYSSD1681_COLOR_WHITE);
    bool                    Update                          (XBYTE* buffer);
    bool                    UpdateLegacy                    (XBYTE* buffer);
    bool                    PutPixel                        (XWORD x, XWORD y, bool color = true);

    bool                    End                             ();

    bool                    SetRotation                     (int rotate);
    int                     GetRotation                     ();

    bool                    GetBusyRoseOnReset              ();
    bool                    GetBusyRoseOnInit               ();
    int                     GetBusyHighSamples              ();
    bool                    GetResetWentLow                 ();

    bool                    Restart                         (XBYTE spimode);

  private:

    void                    Clean                           ();

    bool                    Initializate                    ();
    bool                    Reset                           ();
    bool                    WaitUntilIdle                   ();
    bool                    SetMemoryArea                   ();
    bool                    SetLut                          (const XBYTE* lut);
    bool                    Refresh                         ();

    bool                    SendCommand                     (XBYTE command);
    bool                    SendData                        (XBYTE data);
    bool                    SendData                        (XBYTE* data, int size);

    void                    MapPixel                        (int x, int y, int& nativex, int& nativey);

    bool                    SampleBusy                      (int milliseconds);

    XBYTE                   rotation;
    XDWORD                  nativewidth;
    XDWORD                  nativeheight;
    bool                    busyroseonreset;
    bool                    busyroseoninit;
    int                     busyhighsamples;
    bool                    resetwentlow;
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/
