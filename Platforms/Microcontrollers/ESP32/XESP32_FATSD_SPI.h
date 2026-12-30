/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       XESP32_FATSD_SPI.h
* 
* @class      XESP32_FATSD_SPI
* @brief      eXtended ESP32 FatFs SD SPI class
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

#ifdef THIRDPARTYLIBRARIES_FATFS_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "ff.h"
#include "diskio.h"

#include "driver/spi_master.h"

#include "XBase.h"


/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define XESP32_FATSD_SPI_DEFAULT_TIMEOUT      1000
#define XESP32_FATSD_SPI_READY_TIMEOUT        500
#define XESP32_FATSD_SPI_TOKEN_TIMEOUT        200
#define XESP32_FATSD_SPI_SECTORSIZE           512

// Card types
#define XESP32_FATSD_SPI_TYPE_MMC             0x01
#define XESP32_FATSD_SPI_TYPE_SD1             0x02
#define XESP32_FATSD_SPI_TYPE_SD2             0x04
#define XESP32_FATSD_SPI_TYPE_SDC             (XESP32_FATSD_SPI_TYPE_SD1 | XESP32_FATSD_SPI_TYPE_SD2)
#define XESP32_FATSD_SPI_TYPE_BLOCK           0x08

// Definitions for MMC/SDC command
#define XESP32_FATSD_SPI_CMD0     (0x40 +  0)    // GO_IDLE_STATE
#define XESP32_FATSD_SPI_CMD1     (0x40 +  1)    // SEND_OP_COND
#define XESP32_FATSD_SPI_CMD8     (0x40 +  8)    // SEND_IF_COND
#define XESP32_FATSD_SPI_CMD9     (0x40 +  9)    // SEND_CSD
#define XESP32_FATSD_SPI_CMD10    (0x40 + 10)    // SEND_CID
#define XESP32_FATSD_SPI_CMD12    (0x40 + 12)    // STOP_TRANSMISSION
#define XESP32_FATSD_SPI_CMD16    (0x40 + 16)    // SET_BLOCKLEN
#define XESP32_FATSD_SPI_CMD17    (0x40 + 17)    // READ_SINGLE_BLOCK
#define XESP32_FATSD_SPI_CMD18    (0x40 + 18)    // READ_MULTIPLE_BLOCK
#define XESP32_FATSD_SPI_CMD23    (0x40 + 23)    // SET_BLOCK_COUNT (ACMD)
#define XESP32_FATSD_SPI_CMD24    (0x40 + 24)    // WRITE_BLOCK
#define XESP32_FATSD_SPI_CMD25    (0x40 + 25)    // WRITE_MULTIPLE_BLOCK
#define XESP32_FATSD_SPI_CMD41    (0x40 + 41)    // SEND_OP_COND (ACMD)
#define XESP32_FATSD_SPI_CMD55    (0x40 + 55)    // APP_CMD
#define XESP32_FATSD_SPI_CMD58    (0x40 + 58)    // READ_OCR


/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class XTIMER;

class XESP32_FATSD_SPI
{
  public:
                                XESP32_FATSD_SPI        ();
    virtual                    ~XESP32_FATSD_SPI        ();

    bool                        Ini                     (int pinCS, int pindetect = -1, XDWORD timeout = XESP32_FATSD_SPI_DEFAULT_TIMEOUT);
    bool                        End                     ();

    bool                        Disk_IsInserted         ();
    DSTATUS                     Disk_Initialize         (XBYTE drive);
    DSTATUS                     Disk_Status             (XBYTE drive);
    DRESULT                     Disk_Read               (XBYTE drive, XBYTE* buffer, XDWORD sector, XDWORD count);
    DRESULT                     Disk_Write              (XBYTE drive, const XBYTE* buffer, XDWORD sector, XDWORD count);
    DRESULT                     Disk_Ioctl              (XBYTE drive, XBYTE ctrl, void* buffer);

    static void                 Attach                  (XESP32_FATSD_SPI* fatsd);
    static XESP32_FATSD_SPI*    GetActive               ();

    static bool                 Mount                   ();
    static bool                 Unmount                 ();

  private:

    bool                        Bus_Begin               ();
    void                        Bus_End                 ();
    bool                        CS_Select               ();
    void                        CS_Deselect             ();

    XBYTE                       SPI_TransferByte        (XBYTE data);
    bool                        SPI_ReadBuffer          (XBYTE* buffer, XDWORD size);
    bool                        SPI_WriteBuffer         (const XBYTE* buffer, XDWORD size);

    bool                        SD_ReadyWait            (XDWORD milliseconds);
    bool                        SD_ReadDataBlock        (XBYTE* buffer, XDWORD size);
    bool                        SD_WriteDataBlock       (const XBYTE* buffer, XBYTE token);
    XBYTE                       SD_SendCmd              (XBYTE cmd, XDWORD arg);
    XBYTE                       SD_SendAppCmd           (XBYTE cmd, XDWORD arg);

    void                        Clean                   ();

    spi_device_handle_t         deviceinit;
    spi_device_handle_t         devicedata;
    spi_device_handle_t         device;
    XTIMER*                     xtimer;
    int                         pinCS;
    int                         pindetect;
    XDWORD                      timeout;
    DSTATUS                     status;
    XBYTE                       cardtype;
    bool                        isbus;
    XBYTE                       dummy[XESP32_FATSD_SPI_SECTORSIZE];
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/


#endif
