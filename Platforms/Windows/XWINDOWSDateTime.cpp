/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       XWINDOWSDateTime.cpp
* 
* @class      XWINDOWSDATETIME
* @brief      WINDOWS eXtended Utils Data Time class
* @ingroup    PLATFORM_WINDOWS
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

#include "XWINDOWSDateTime.h"

#include <cmath>

#include "XString.h"
#include "XTrace.h"
#include "XPath.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XWINDOWSDATETIME::XWINDOWSDATETIME()
* @brief      Constructor of class
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
XWINDOWSDATETIME::XWINDOWSDATETIME()
{
  GetActualDateTime(this);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XWINDOWSDATETIME::~XWINDOWSDATETIME()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
XWINDOWSDATETIME::~XWINDOWSDATETIME()
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XWINDOWSDATETIME::Read(bool islocal)
* @brief      Read
* @ingroup    PLATFORM_WINDOWS
* 
* @param[in]  islocal : Islocal value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XWINDOWSDATETIME::Read(bool islocal)
{
  GetActualDateTime(this, islocal);

  bool status = IsValidDate();  
  if(status)
    {
       SetIsLocal(islocal);
    }

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XWINDOWSDATETIME::Write(bool islocal)
* @brief      Write
* @ingroup    PLATFORM_WINDOWS
* 
* @param[in]  islocal : Islocal value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XWINDOWSDATETIME::Write(bool islocal)
{
  if(!IsValidDate())
    {
      return false;
    }

  if(IsLocal() != islocal)
    {
      return false;
    }

  return SetActualDateTime(this, islocal);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XWINDOWSDATETIME::GetFileDateTime(XPATH& xpath, void* tmzip, XDWORD* dt)
* @brief      Get file date time
* @ingroup    PLATFORM_WINDOWS
* 
* @param[in]  xpath : Path to use.
* @param[in]  tmzip : Tmzip pointer to use.
* @param[in]  dt : Dt pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XWINDOWSDATETIME::GetFileDateTime(XPATH& xpath, void* tmzip, XDWORD* dt)
{
  HANDLE           hfind;
  FILETIME         ftlocal;
  WIN32_FIND_DATA  ff32;

  hfind = FindFirstFile(xpath.Get(), &ff32);
  if(hfind != INVALID_HANDLE_VALUE)
    {
      FileTimeToLocalFileTime(&(ff32.ftLastWriteTime), &ftlocal);
      FileTimeToDosDateTime(&ftlocal, ((LPWORD)dt)+1, ((LPWORD)dt)+0);
      FindClose(hfind);

      return true;
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XWINDOWSDATETIME::GetFileDateTime(XPATH& xpath)
* @brief      Get file date time
* @ingroup    PLATFORM_WINDOWS
* 
* @param[in]  xpath : Path to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XWINDOWSDATETIME::GetFileDateTime(XPATH& xpath)
{
  HANDLE           hfind;
  FILETIME         ftlocal;
  WIN32_FIND_DATA  ff32;
  SYSTEMTIME       systemtime;

  hfind = FindFirstFile(xpath.Get(), &ff32);
  if(hfind != INVALID_HANDLE_VALUE)
    {
      FileTimeToLocalFileTime(&(ff32.ftLastWriteTime), &ftlocal);
      FileTimeToSystemTime(&ftlocal, &systemtime);
      FindClose(hfind);

      year          = systemtime.wYear;
      month         = systemtime.wMonth;
      day           = systemtime.wDay;

      hours         = systemtime.wHour;
      minutes       = systemtime.wMinute;
      seconds       = systemtime.wSecond;
      milliseconds  = systemtime.wMilliseconds;

      return true;
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int XWINDOWSDATETIME::GetMeridianDifference()
* @brief      Get meridian difference
* @ingroup    PLATFORM_WINDOWS
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int XWINDOWSDATETIME::GetMeridianDifference()
{
  TIME_ZONE_INFORMATION timezoneinfo = { 0 };

  ::GetTimeZoneInformation(&timezoneinfo);

  //float difference = -(float(timezoneinfo.Bias)/60);
  //return (int)difference;

  return (int)-timezoneinfo.Bias;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XWINDOWSDATETIME::IsDayLigthSavingTime(int* bias)
* @brief      Is day ligth saving time
* @ingroup    PLATFORM_WINDOWS
* 
* @param[in]  bias : Bias pointer to use.
* 
* @return     bool : true if the condition is met; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XWINDOWSDATETIME::IsDayLigthSavingTime(int* bias)
{
  TIME_ZONE_INFORMATION timezoneinfo = { 0 };

  XDWORD ret = (XDWORD)::GetTimeZoneInformation(&timezoneinfo);

  switch(ret)
    {
      case TIME_ZONE_ID_UNKNOWN   : break;

      case TIME_ZONE_ID_INVALID   :
      case TIME_ZONE_ID_STANDARD  : if(bias)
                                      {
                                        (*bias)  = timezoneinfo.StandardBias;                                       
                                      }
                                    break;

      case TIME_ZONE_ID_DAYLIGHT  : if(bias)
                                      {
                                        (*bias)  = timezoneinfo.DaylightBias;                                        
                                      }
                                    return true;
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XWINDOWSDATETIME::GetActualDateTime(XWINDOWSDATETIME* time, bool islocal)
* @brief      Get actual date time
* @ingroup    PLATFORM_WINDOWS
* 
* @param[in]  time : Time pointer to use.
* @param[in]  islocal : Islocal value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XWINDOWSDATETIME::GetActualDateTime(XWINDOWSDATETIME* time, bool islocal)
{
  SYSTEMTIME st;

  if(islocal)
    {
      GetLocalTime(&st);
    }
   else
    {
      GetSystemTime(&st);
    }
  
  time->year          = st.wYear;
  time->month         = st.wMonth;
  time->day           = st.wDay;

  time->hours         = st.wHour;
  time->minutes       = st.wMinute;
  time->seconds       = st.wSecond;
  time->milliseconds  = st.wMilliseconds;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XWINDOWSDATETIME::SetActualDateTime(XWINDOWSDATETIME* time, bool islocal)
* @brief      Set OS clock (UTC via SetSystemTime, local via SetLocalTime). Enables SE_SYSTEMTIME_NAME first.
* @ingroup    PLATFORM_WINDOWS
* 
* @param[in]  time : Time pointer to use.
* @param[in]  islocal : Islocal value.
* 
* @return     bool : true if the OS accepted the new clock.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XWINDOWSDATETIME::SetActualDateTime(XWINDOWSDATETIME* time, bool islocal)
{
  if(!time) return false;

  SYSTEMTIME st;

  st.wYear          = (WORD)time->year;
  st.wMonth         = (WORD)time->month;
  st.wDay           = (WORD)time->day;
  st.wDayOfWeek     = 0;

  st.wHour          = (WORD)time->hours;
  st.wMinute        = (WORD)time->minutes;
  st.wSecond        = (WORD)time->seconds;
  st.wMilliseconds  = (WORD)time->milliseconds;

  // SetSystemTime / SetLocalTime require SE_SYSTEMTIME_NAME; it is usually present but disabled
  // until AdjustTokenPrivileges (admin or "Change the system time" user right).
  HANDLE           hToken = NULL;
  TOKEN_PRIVILEGES tkp;

  if(OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &hToken))
    {
      if(LookupPrivilegeValue(NULL, SE_SYSTEMTIME_NAME, &tkp.Privileges[0].Luid))
        {
          tkp.PrivilegeCount           = 1;
          tkp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;
          AdjustTokenPrivileges(hToken, FALSE, &tkp, 0, (PTOKEN_PRIVILEGES)NULL, 0);
        }
      CloseHandle(hToken);
    }

  BOOL ok = FALSE;
  if(islocal)
    {
      ok = SetLocalTime(&st);
    }
   else
    {
      ok = SetSystemTime(&st);
    }

  return (ok != FALSE);
}



