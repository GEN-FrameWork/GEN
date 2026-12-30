/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       diskio_esp32.c
* 
* @class      diskio_esp32
* @brief      ESP32-S3 DevKitC-1 FatFs disk glue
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

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "ff.h"
#include "diskio.h"


/*---- PROTOTYPES ----------------------------------------------------------------------------------------------------*/

DSTATUS GEN_ESP32_Disk_Status      (BYTE pdrv);
DSTATUS GEN_ESP32_Disk_Initialize  (BYTE pdrv);
DRESULT GEN_ESP32_Disk_Read        (BYTE pdrv, BYTE* buff, LBA_t sector, UINT count);
DRESULT GEN_ESP32_Disk_Write       (BYTE pdrv, const BYTE* buff, LBA_t sector, UINT count);
DRESULT GEN_ESP32_Disk_Ioctl       (BYTE pdrv, BYTE cmd, void* buff);


/*---- FUNCTIONS -----------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DSTATUS disk_status(BYTE pdrv)
* @brief      Get disk status
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  pdrv : pdrv value.
* 
* @return     DSTATUS : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DSTATUS disk_status(BYTE pdrv)
{
  return GEN_ESP32_Disk_Status(pdrv);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DSTATUS disk_initialize(BYTE pdrv)
* @brief      Initialize disk
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  pdrv : pdrv value.
* 
* @return     DSTATUS : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DSTATUS disk_initialize(BYTE pdrv)
{
  return GEN_ESP32_Disk_Initialize(pdrv);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DRESULT disk_read(BYTE pdrv, BYTE* buff, LBA_t sector, UINT count)
* @brief      Read sectors
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  pdrv : pdrv value.
* @param[in]  buff : buff value.
* @param[in]  sector : sector value.
* @param[in]  count : count value.
* 
* @return     DRESULT : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DRESULT disk_read(BYTE pdrv, BYTE* buff, LBA_t sector, UINT count)
{
  return GEN_ESP32_Disk_Read(pdrv, buff, sector, count);
}


#if FF_FS_READONLY == 0
/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DRESULT disk_write(BYTE pdrv, const BYTE* buff, LBA_t sector, UINT count)
* @brief      Write sectors
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  pdrv : pdrv value.
* @param[in]  buff : buff value.
* @param[in]  sector : sector value.
* @param[in]  count : count value.
* 
* @return     DRESULT : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DRESULT disk_write(BYTE pdrv, const BYTE* buff, LBA_t sector, UINT count)
{
  return GEN_ESP32_Disk_Write(pdrv, buff, sector, count);
}


#endif


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DRESULT disk_ioctl(BYTE pdrv, BYTE cmd, void* buff)
* @brief      Disk control
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  pdrv : pdrv value.
* @param[in]  cmd : cmd value.
* @param[in]  buff : buff value.
* 
* @return     DRESULT : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DRESULT disk_ioctl(BYTE pdrv, BYTE cmd, void* buff)
{
  return GEN_ESP32_Disk_Ioctl(pdrv, cmd, buff);
}
