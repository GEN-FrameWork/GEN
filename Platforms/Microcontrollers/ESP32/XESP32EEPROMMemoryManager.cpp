/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       XESP32EEPROMMemoryManager.cpp
* 
* @class      XESP32EEPROMMEMORYMANAGER
* @brief      eXtended ESP32 EEPROM Memory Manager class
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

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XESP32EEPROMMemoryManager.h"

#include <stdio.h>
#include <string.h>

#include "nvs_flash.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XESP32EEPROMMEMORYMANAGER::XESP32EEPROMMEMORYMANAGER()
* @brief      Constructor of class
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
XESP32EEPROMMEMORYMANAGER::XESP32EEPROMMEMORYMANAGER()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XESP32EEPROMMEMORYMANAGER::~XESP32EEPROMMEMORYMANAGER()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
XESP32EEPROMMEMORYMANAGER::~XESP32EEPROMMEMORYMANAGER()
{
  if(isopen) End();

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32EEPROMMEMORYMANAGER::Ini()
* @brief      Open the NVS namespace that stores the EEPROM
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32EEPROMMEMORYMANAGER::Ini()
{
  if(isopen) return true;

  esp_err_t result = nvs_flash_init();

  if((result == ESP_ERR_NVS_NO_FREE_PAGES) || (result == ESP_ERR_NVS_NEW_VERSION_FOUND))
    {
      if(nvs_flash_erase() != ESP_OK) return false;
      result = nvs_flash_init();
    }

  if(result != ESP_OK) return false;

  if(nvs_open(XESP32EEPROMMEMORYMANAGER_NAMESPACE, NVS_READWRITE, &handle) != ESP_OK) return false;

  isopen = true;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32EEPROMMEMORYMANAGER::End()
* @brief      Close the NVS namespace
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32EEPROMMEMORYMANAGER::End()
{
  if(!isopen) return false;

  bool status = (nvs_commit(handle) == ESP_OK) ? true : false;

  nvs_close(handle);

  handle = 0;
  isopen = false;

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32EEPROMMEMORYMANAGER::Read(XDWORD offset, XBYTE* data, XDWORD size)
* @brief      Read bytes from the EEPROM
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  offset : offset value.
* @param[in]  data : data value.
* @param[in]  size : size value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32EEPROMMEMORYMANAGER::Read(XDWORD offset, XBYTE* data, XDWORD size)
{
  XBYTE block[XESP32EEPROMMEMORYMANAGER_BLOCKSIZE];

  if(!isopen) return false;
  if((offset > XESP32EEPROMMEMORYMANAGER_MAXSIZE) || (size > (XESP32EEPROMMEMORYMANAGER_MAXSIZE - offset))) return false;
  if(!size)   return true;
  if(!data)   return false;

  while(size)
    {
      XDWORD index = offset / XESP32EEPROMMEMORYMANAGER_BLOCKSIZE;
      XDWORD start = offset % XESP32EEPROMMEMORYMANAGER_BLOCKSIZE;
      XDWORD count = XESP32EEPROMMEMORYMANAGER_BLOCKSIZE - start;

      if(count > size) count = size;

      if(!ReadBlock(index, block)) return false;

      memcpy(data, block + start, count);

      data   += count;
      offset += count;
      size   -= count;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32EEPROMMEMORYMANAGER::Write(XDWORD offset, XBYTE* data, XDWORD size)
* @brief      Write bytes to the EEPROM and commit them
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  offset : offset value.
* @param[in]  data : data value.
* @param[in]  size : size value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32EEPROMMEMORYMANAGER::Write(XDWORD offset, XBYTE* data, XDWORD size)
{
  XBYTE block[XESP32EEPROMMEMORYMANAGER_BLOCKSIZE];

  if(!isopen) return false;
  if((offset > XESP32EEPROMMEMORYMANAGER_MAXSIZE) || (size > (XESP32EEPROMMEMORYMANAGER_MAXSIZE - offset))) return false;
  if(!size)   return true;
  if(!data)   return false;

  while(size)
    {
      XDWORD index = offset / XESP32EEPROMMEMORYMANAGER_BLOCKSIZE;
      XDWORD start = offset % XESP32EEPROMMEMORYMANAGER_BLOCKSIZE;
      XDWORD count = XESP32EEPROMMEMORYMANAGER_BLOCKSIZE - start;

      if(count > size) count = size;

      if(!ReadBlock(index, block)) return false;

      if(memcmp(block + start, data, count))
        {
          memcpy(block + start, data, count);

          if(!WriteBlock(index, block)) return false;
        }

      data   += count;
      offset += count;
      size   -= count;
    }

  return (nvs_commit(handle) == ESP_OK) ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32EEPROMMEMORYMANAGER::EraseAll()
* @brief      Erase the whole EEPROM
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32EEPROMMEMORYMANAGER::EraseAll()
{
  if(!isopen) return false;

  if(nvs_erase_all(handle) != ESP_OK) return false;

  return (nvs_commit(handle) == ESP_OK) ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32EEPROMMEMORYMANAGER::ReadBlock(XDWORD block, XBYTE* buffer)
* @brief      Read one EEPROM block from NVS
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  block : block value.
* @param[in]  buffer : buffer value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32EEPROMMEMORYMANAGER::ReadBlock(XDWORD block, XBYTE* buffer)
{
  char   key[16];
  size_t size = XESP32EEPROMMEMORYMANAGER_BLOCKSIZE;

  snprintf(key, sizeof(key), "b%u", (unsigned int)block);

  esp_err_t result = nvs_get_blob(handle, key, buffer, &size);

  if(result == ESP_ERR_NVS_NOT_FOUND)
    {
      memset(buffer, XESP32EEPROMMEMORYMANAGER_ERASED, XESP32EEPROMMEMORYMANAGER_BLOCKSIZE);
      return true;
    }

  return ((result == ESP_OK) && (size == XESP32EEPROMMEMORYMANAGER_BLOCKSIZE)) ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32EEPROMMEMORYMANAGER::WriteBlock(XDWORD block, XBYTE* buffer)
* @brief      Write one EEPROM block to NVS
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  block : block value.
* @param[in]  buffer : buffer value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32EEPROMMEMORYMANAGER::WriteBlock(XDWORD block, XBYTE* buffer)
{
  char key[16];

  snprintf(key, sizeof(key), "b%u", (unsigned int)block);

  return (nvs_set_blob(handle, key, buffer, XESP32EEPROMMEMORYMANAGER_BLOCKSIZE) == ESP_OK) ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XESP32EEPROMMEMORYMANAGER::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XESP32EEPROMMEMORYMANAGER::Clean()
{
  handle = 0;
  isopen = false;
}
