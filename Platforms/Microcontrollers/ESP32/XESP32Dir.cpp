/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       XESP32Dir.cpp
* 
* @class      XESP32DIR
* @brief      eXtended ESP32 Directory class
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

#include "XESP32Dir.h"

#include <string.h>

#include "XESP32_FATSD_SPI.h"
#include "XESP32File.h"

#include "XBuffer.h"
#include "XPath.h"
#include "XString.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XESP32DIR::XESP32DIR(): XDIR()
* @brief      Constructor of class
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  XDIR : XDIR value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XESP32DIR::XESP32DIR(): XDIR()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XESP32DIR::~XESP32DIR()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
XESP32DIR::~XESP32DIR()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32DIR::Exist(XCHAR* path)
* @brief      Check whether a directory exists
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  path : path value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32DIR::Exist(XCHAR* path)
{
  XBUFFER xbuffer;
  DIR     dir;

  if(!path) return false;

  // The root section of XPATHSMANAGER is empty.
  if(!path[0]) path = NL("/");

  if(!XESP32FILE::ConvertPath(path, xbuffer)) return false;
  if(!XESP32_FATSD_SPI::Mount())              return false;

  if(f_opendir(&dir, (const TCHAR*)xbuffer.Get()) != FR_OK) return false;

  return (f_closedir(&dir) == FR_OK) ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32DIR::Make(XCHAR* path, bool recursive)
* @brief      Create a directory
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  path : path value.
* @param[in]  recursive : recursive value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32DIR::Make(XCHAR* path, bool recursive)
{
  XBUFFER xbuffer;

  if(!path) return false;
  if(!path[0]) path = NL("/");

  if(!XESP32FILE::ConvertPath(path, xbuffer)) return false;
  if(!XESP32_FATSD_SPI::Mount())              return false;

  if(Exist(path)) return true;

  char* fatpath = (char*)xbuffer.Get();

  if(recursive)
    {
      for(int c=1; fatpath[c]; c++)
        {
          if(fatpath[c] != '/') continue;

          fatpath[c] = 0;

          FRESULT fresult = f_mkdir(fatpath);

          fatpath[c] = '/';

          if((fresult != FR_OK) && (fresult != FR_EXIST)) return false;
        }
    }

  FRESULT fresult = f_mkdir(fatpath);

  return ((fresult == FR_OK) || ((fresult == FR_EXIST) && Exist(path))) ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32DIR::ChangeTo(XCHAR* path)
* @brief      Change the current directory
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  path : path value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32DIR::ChangeTo(XCHAR* path)
{
  XBUFFER xbuffer;

  if(!XESP32FILE::ConvertPath(path, xbuffer)) return false;
  if(!XESP32_FATSD_SPI::Mount())              return false;

  return (f_chdir((const TCHAR*)xbuffer.Get()) == FR_OK) ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32DIR::Delete(XCHAR* path, bool all)
* @brief      Delete a directory
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  path : path value.
* @param[in]  all : all value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32DIR::Delete(XCHAR* path, bool all)
{
  XBUFFER xbuffer;

  if(!path || !path[0] || !Exist(path))       return false;
  if(!XESP32FILE::ConvertPath(path, xbuffer)) return false;

  if(all)
    {
      XDIRELEMENT search;
      XPATH       xpathname;

      if(FirstSearch(path, NL("*"), &search))
        {
          do{ xpathname = path;
              xpathname.Slash_Add();
              xpathname += search.GetNameFile()->Get();

              bool status = false;

              if(search.GetType() == XDIRELEMENTTYPE_DIR)
                {
                  status = Delete(xpathname.Get(), all);
                }
               else
                {
                  XBUFFER xbufferfile;

                  if(XESP32FILE::ConvertPath(xpathname.Get(), xbufferfile)) status = (f_unlink((const TCHAR*)xbufferfile.Get()) == FR_OK) ? true : false;
                }

              if(!status)
                {
                  EndSearch(&search);
                  return false;
                }

            } while(NextSearch(&search));
        }
    }

  return (f_unlink((const TCHAR*)xbuffer.Get()) == FR_OK) ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32DIR::GetActual(XPATH& xpath)
* @brief      Get the current directory
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  xpath : xpath value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32DIR::GetActual(XPATH& xpath)
{
  TCHAR buffer[_MAXPATH];

  xpath.Empty();

  if(!XESP32_FATSD_SPI::Mount()) return false;

  memset(buffer, 0, sizeof(buffer));

  if(f_getcwd(buffer, _MAXPATH) != FR_OK) return false;

  // Drop the "0:" drive prefix.
  TCHAR* current = strchr(buffer, ':');
  current = current ? (current + 1) : buffer;

  return xpath.ConvertFromUTF8((XBYTE*)current, (XDWORD)strlen(current));
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32DIR::FirstSearch(XCHAR* xpath, XCHAR* patternsearch, XDIRELEMENT* searchelement)
* @brief      Start a directory search
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  xpath : xpath value.
* @param[in]  patternsearch : patternsearch value.
* @param[in]  searchelement : searchelement value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32DIR::FirstSearch(XCHAR* xpath, XCHAR* patternsearch, XDIRELEMENT* searchelement)
{
  XBUFFER xbufferpath;
  XBUFFER xbufferpattern;

  if(!xpath || !patternsearch || !searchelement) return false;
  if(!XESP32_FATSD_SPI::Mount())                 return false;

  if(xpath[0])
    {
      if(!XESP32FILE::ConvertPath(xpath, xbufferpath)) return false;
    }
   else if(!XESP32FILE::ConvertPath(NL("."), xbufferpath)) return false;

  XSTRING pattern;

  pattern = patternsearch[0] ? patternsearch : NL("*");
  if(!pattern.ConvertToUTF8(xbufferpattern)) return false;
  if(xbufferpattern.GetSize() > _MAXPATH)    return false;

  EndSearch(searchelement);

  XBYTE* findfiledata = GEN_NEW XBYTE[sizeof(XESP32DIR_SEARCHINFO)];
  if(!findfiledata) return false;

  memset(findfiledata, 0, sizeof(XESP32DIR_SEARCHINFO));

  XESP32DIR_SEARCHINFO* searchinfo = (XESP32DIR_SEARCHINFO*)findfiledata;

  memcpy(searchinfo->pattern, xbufferpattern.Get(), xbufferpattern.GetSize());

  if(f_opendir(&searchinfo->dir, (const TCHAR*)xbufferpath.Get()) != FR_OK)
    {
      GEN_DELETE_ARRAY findfiledata;
      return false;
    }

  searchelement->SetFindFileData(findfiledata);
  searchelement->GetPathSearch()->Set(xpath);
  searchelement->GetPatternSearch()->Set(pattern);

  return NextSearch(searchelement);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32DIR::NextSearch(XDIRELEMENT* searchelement)
* @brief      Get the next directory entry
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  searchelement : searchelement value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32DIR::NextSearch(XDIRELEMENT* searchelement)
{
  if(!searchelement) return false;

  XESP32DIR_SEARCHINFO* searchinfo = (XESP32DIR_SEARCHINFO*)searchelement->GetFindFileData();
  if(!searchinfo) return false;

  searchinfo->dir.pat = searchinfo->pattern;

  while(true)
    {
      if((f_findnext(&searchinfo->dir, &searchinfo->fileinfo) != FR_OK) || !searchinfo->fileinfo.fname[0])
        {
          EndSearch(searchelement);
          return false;
        }

      if(!strcmp(searchinfo->fileinfo.fname, ".") || !strcmp(searchinfo->fileinfo.fname, "..")) continue;

      return ReconvertSearchData(searchelement, &searchinfo->fileinfo);
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32DIR::ReconvertSearchData(XDIRELEMENT* searchelement, FILINFO* fileinfo)
* @brief      Copy a FatFs entry into a XDIRELEMENT
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  searchelement : searchelement value.
* @param[in]  fileinfo : fileinfo value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32DIR::ReconvertSearchData(XDIRELEMENT* searchelement, FILINFO* fileinfo)
{
  if(!searchelement || !fileinfo) return false;

  searchelement->GetNameFile()->ConvertFromUTF8((XBYTE*)fileinfo->fname, (XDWORD)strlen(fileinfo->fname));

  XDATETIME* datetime = searchelement->GetDateTimeFile_Modificated();
  XWORD      date     = fileinfo->fdate;
  XWORD      time     = fileinfo->ftime;

  datetime->SetYear(((date >> 9) & 0x7F) + 1980);
  datetime->SetMonth((date >> 5) & 0x0F);
  datetime->SetDay(date & 0x1F);
  datetime->SetHours((time >> 11) & 0x1F);
  datetime->SetMinutes((time >> 5) & 0x3F);
  datetime->SetSeconds((time & 0x1F) * 2);

  searchelement->SetType((fileinfo->fattrib & AM_DIR) ? XDIRELEMENTTYPE_DIR : XDIRELEMENTTYPE_FILE);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XESP32DIR::EndSearch(XDIRELEMENT* searchelement)
* @brief      Close a directory search
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  searchelement : searchelement value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XESP32DIR::EndSearch(XDIRELEMENT* searchelement)
{
  XESP32DIR_SEARCHINFO* searchinfo = (XESP32DIR_SEARCHINFO*)searchelement->GetFindFileData();
  if(!searchinfo) return;

  f_closedir(&searchinfo->dir);

  searchelement->DeleteFindFileData();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XESP32DIR::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XESP32DIR::Clean()
{

}
