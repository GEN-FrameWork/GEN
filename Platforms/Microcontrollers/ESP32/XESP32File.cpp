/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       XESP32File.cpp
* 
* @class      XESP32FILE
* @brief      eXtended ESP32 File class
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

#include "XESP32File.h"

#include <string.h>

#include "XESP32_FATSD_SPI.h"

#include "XBuffer.h"
#include "XPath.h"
#include "XString.h"

#include "Cipher.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XESP32FILE::XESP32FILE(): XFILE()
* @brief      Constructor of class
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  XFILE : XFILE value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XESP32FILE::XESP32FILE(): XFILE()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XESP32FILE::~XESP32FILE()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
XESP32FILE::~XESP32FILE()
{
  if(isopen) Close();

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32FILE::ConvertPath(XCHAR* path, XBUFFER& xbuffer)
* @brief      Convert a GEN path to a FatFs UTF-8 path
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  path : path value.
* @param[in]  xbuffer : xbuffer value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32FILE::ConvertPath(XCHAR* path, XBUFFER& xbuffer)
{
  if(!path || !path[0]) return false;

  XPATH xpath;

  xpath = path;
  xpath.Slash_Normalize(false);

  // Keep the root slash.
  while((xpath.GetSize() > 1) && xpath.Slash_HaveAtLast())
    {
      xpath.Slash_Delete();
    }

  return xpath.ConvertToUTF8(xbuffer);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32FILE::Exist(XCHAR* path)
* @brief      Check whether a file exists
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  path : path value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32FILE::Exist(XCHAR* path)
{
  XBUFFER xbuffer;
  FILINFO fileinfo;

  if(!ConvertPath(path, xbuffer)) return false;
  if(!XESP32_FATSD_SPI::Mount())  return false;

  if(f_stat((const TCHAR*)xbuffer.Get(), &fileinfo) != FR_OK) return false;
  if(fileinfo.fattrib & AM_DIR) return false;

  if(!isopen) cachesize = (XQWORD)fileinfo.fsize;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32FILE::Open(XCHAR* path, bool readonly)
* @brief      Open an existing file
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  path : path value.
* @param[in]  readonly : readonly value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32FILE::Open(XCHAR* path, bool readonly)
{
  return OpenMode(path, readonly ? (FA_OPEN_EXISTING | FA_READ) : (FA_OPEN_EXISTING | FA_READ | FA_WRITE), readonly);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32FILE::Create(XCHAR* path)
* @brief      Create a file
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  path : path value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32FILE::Create(XCHAR* path)
{
  return OpenMode(path, FA_CREATE_ALWAYS | FA_READ | FA_WRITE, false);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32FILE::OpenMode(XCHAR* path, XBYTE mode, bool readonly)
* @brief      Open a file with a FatFs mode
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  path : path value.
* @param[in]  mode : mode value.
* @param[in]  readonly : readonly value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32FILE::OpenMode(XCHAR* path, XBYTE mode, bool readonly)
{
  XBUFFER xbuffer;

  if(!ConvertPath(path, xbuffer)) return false;
  if(!XESP32_FATSD_SPI::Mount())  return false;

  if(isopen) Close();

  if(f_open(&file, (const TCHAR*)xbuffer.Get(), mode) != FR_OK) return false;

  xpathnamefile = path;
  isopen        = true;
  isreadonly    = readonly;
  cachesize     = (XQWORD)f_size(&file);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32FILE::SetSize(XQWORD size)
* @brief      Set the file size
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  size : size value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32FILE::SetSize(XQWORD size)
{
  if(!isopen || isreadonly) return false;
  if(size > 0xFFFFFFFF)     return false;

  if(f_lseek(&file, (FSIZE_t)size) != FR_OK) return false;

  bool status = (f_truncate(&file) == FR_OK) ? true : false;

  cachesize = (XQWORD)f_size(&file);

  return (status && (cachesize == size)) ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32FILE::GetPosition(XQWORD& position)
* @brief      Get the file position
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  position : position value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32FILE::GetPosition(XQWORD& position)
{
  position = 0;

  if(!isopen) return false;

  position = (XQWORD)f_tell(&file);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32FILE::SetPosition(XQWORD position)
* @brief      Set the file position
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  position : position value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32FILE::SetPosition(XQWORD position)
{
  if(!isopen) return false;

  cachesize = (XQWORD)f_size(&file);

  if(position == (XQWORD)XFILE_SEEKEND) position = cachesize;
  if(position > cachesize)              return false;

  return (f_lseek(&file, (FSIZE_t)position) == FR_OK) ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32FILE::Read(XBYTE* buffer, XDWORD size, CIPHER* cipher)
* @brief      Read from the file
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  buffer : buffer value.
* @param[in]  size : size value.
* @param[in]  cipher : cipher value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32FILE::Read(XBYTE* buffer, XDWORD size, CIPHER* cipher)
{
  UINT readsize = 0;

  if(!isopen) return false;
  if(!size)   return true;
  if(!buffer) return false;

  if(f_read(&file, buffer, (UINT)size, &readsize) != FR_OK) return false;
  if(readsize != size) return false;

  if(cipher) cipher->Uncipher(buffer, readsize);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32FILE::Read(XBYTE* buffer, XDWORD* size, CIPHER* cipher)
* @brief      Read from the file and return the bytes read
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  buffer : buffer value.
* @param[in]  size : size value.
* @param[in]  cipher : cipher value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32FILE::Read(XBYTE* buffer, XDWORD* size, CIPHER* cipher)
{
  UINT readsize = 0;

  if(!isopen || !size) return false;

  UINT sizetoread = (UINT)(*size);
  (*size) = 0;

  if(!sizetoread) return true;
  if(!buffer)     return false;

  if(f_read(&file, buffer, sizetoread, &readsize) != FR_OK) return false;

  if(cipher && readsize) cipher->Uncipher(buffer, readsize);

  (*size) = readsize;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32FILE::Write(XBYTE* buffer, XDWORD size, CIPHER* cipher)
* @brief      Write to the file
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  buffer : buffer value.
* @param[in]  size : size value.
* @param[in]  cipher : cipher value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32FILE::Write(XBYTE* buffer, XDWORD size, CIPHER* cipher)
{
  UINT writesize = 0;

  if(!isopen || isreadonly) return false;
  if(!size)                 return true;
  if(!buffer)               return false;

  if(cipher)
    {
      if(!cipher->Cipher(buffer, size)) return false;
      buffer = cipher->GetResult()->Get();
    }

  FRESULT fresult = f_write(&file, buffer, (UINT)size, &writesize);

  cachesize = (XQWORD)f_size(&file);

  return ((fresult == FR_OK) && (writesize == size)) ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32FILE::Flush()
* @brief      Flush the file
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32FILE::Flush()
{
  if(!isopen) return false;

  if(f_sync(&file) != FR_OK) return false;

  cachesize = (XQWORD)f_size(&file);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32FILE::Close()
* @brief      Close the file
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32FILE::Close()
{
  if(!isopen) return false;

  FRESULT fresult = f_close(&file);

  xpathnamefile.Empty();
  isopen    = false;
  cachesize = 0;

  return (fresult == FR_OK) ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32FILE::Erase(XCHAR* path, bool overwrite)
* @brief      Erase a file
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  path : path value.
* @param[in]  overwrite : overwrite value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32FILE::Erase(XCHAR* path, bool overwrite)
{
  XBUFFER xbuffer;

  if(!Exist(path))                return false;
  if(!ConvertPath(path, xbuffer)) return false;

  if(overwrite && !OverwriteContent(path)) return false;

  return (f_unlink((const TCHAR*)xbuffer.Get()) == FR_OK) ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32FILE::Rename(XCHAR* pathold, XCHAR* pathnew)
* @brief      Rename a file
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  pathold : pathold value.
* @param[in]  pathnew : pathnew value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32FILE::Rename(XCHAR* pathold, XCHAR* pathnew)
{
  XBUFFER xbufferold;
  XBUFFER xbuffernew;

  if(!ConvertPath(pathold, xbufferold)) return false;
  if(!ConvertPath(pathnew, xbuffernew)) return false;
  if(!XESP32_FATSD_SPI::Mount())        return false;

  return (f_rename((const TCHAR*)xbufferold.Get(), (const TCHAR*)xbuffernew.Get()) == FR_OK) ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         FILE* XESP32FILE::CreateStructHandle()
* @brief      Create a FILE handle
* @ingroup    PLATFORM_ESP32
* 
* @return     FILE* : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
FILE* XESP32FILE::CreateStructHandle()
{
  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32FILE::DeleteStructHandle()
* @brief      Delete the FILE handle
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32FILE::DeleteStructHandle()
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32FILE::ActualizeSize()
* @brief      Refresh the file size
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32FILE::ActualizeSize()
{
  if(!isopen) return false;

  cachesize = (XQWORD)f_size(&file);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XESP32FILE::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XESP32FILE::Clean()
{
  memset(&file, 0, sizeof(FIL));
}
