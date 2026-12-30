/**
  ******************************************************************************
  * @file    diskio_stm32.c
  * @brief   FatFs disk glue for GEN STM32. Forwards to the SD SPI driver.
  ******************************************************************************
  */

#include "ff.h"
#include "diskio.h"

#ifdef __cplusplus
extern "C" {
#endif

DSTATUS GEN_STM32_Disk_Status(BYTE pdrv);
DSTATUS GEN_STM32_Disk_Initialize(BYTE pdrv);
DRESULT GEN_STM32_Disk_Read(BYTE pdrv, BYTE* buff, LBA_t sector, UINT count);
DRESULT GEN_STM32_Disk_Write(BYTE pdrv, const BYTE* buff, LBA_t sector, UINT count);
DRESULT GEN_STM32_Disk_Ioctl(BYTE pdrv, BYTE cmd, void* buff);

#ifdef __cplusplus
}
#endif

DSTATUS disk_status(BYTE pdrv)
{
  return GEN_STM32_Disk_Status(pdrv);
}

DSTATUS disk_initialize(BYTE pdrv)
{
  return GEN_STM32_Disk_Initialize(pdrv);
}

DRESULT disk_read(BYTE pdrv, BYTE *buff, LBA_t sector, UINT count)
{
  return GEN_STM32_Disk_Read(pdrv, buff, sector, count);
}

#if FF_FS_READONLY == 0
DRESULT disk_write(BYTE pdrv, const BYTE *buff, LBA_t sector, UINT count)
{
  return GEN_STM32_Disk_Write(pdrv, buff, sector, count);
}
#endif

DRESULT disk_ioctl(BYTE pdrv, BYTE cmd, void *buff)
{
  return GEN_STM32_Disk_Ioctl(pdrv, cmd, buff);
}
