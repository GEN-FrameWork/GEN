/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       XESP32DateTime.cpp
* 
* @class      XESP32DATETIME
* @brief      PLATFORM_ESP32 eXtended Date Time class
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

#include "XESP32DateTime.h"

#include <string.h>
#include <time.h>
#include <sys/time.h>

#ifdef THIRDPARTYLIBRARIES_FATFS_ACTIVE
#include "ff.h"
#endif

#ifdef ESP32_SNTP_ACTIVE
#include "esp_netif.h"
#include "esp_netif_sntp.h"
#endif

#include "XFactory.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

#ifdef ESP32_SNTP_ACTIVE
bool XESP32DATETIME::issntp = false;
#endif


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XESP32DATETIME::XESP32DATETIME()
* @brief      Constructor of class
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
XESP32DATETIME::XESP32DATETIME()
{
  GetActualDateTime();
  SetIsLocal(true);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XESP32DATETIME::~XESP32DATETIME()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
XESP32DATETIME::~XESP32DATETIME()
{
  
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32DATETIME::Read(bool islocal)
* @brief      Read the system clock
* @note       VIRTUAL
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  islocal : islocal value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32DATETIME::Read(bool islocal)
{
  GetActualDateTime(islocal);

  bool status = IsValidDate();
  if(status) SetIsLocal(islocal);

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32DATETIME::Write(bool islocal)
* @brief      Write the system clock
* @note       VIRTUAL
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  islocal : islocal value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32DATETIME::Write(bool islocal)
{
  if(!IsValidDate())          return false;
  if(IsLocal() != islocal)    return false;

  return SetActualDateTime(islocal);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int XESP32DATETIME::GetMeridianDifference()
* @brief      Get the local time offset in minutes
* @note       VIRTUAL
* @ingroup    PLATFORM_ESP32
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int XESP32DATETIME::GetMeridianDifference()
{
  time_t    now = time(NULL);
  struct tm local;
  struct tm utc;

  if(!localtime_r(&now, &local)) return 0;
  if(!gmtime_r(&now, &utc))      return 0;

  int days = local.tm_yday - utc.tm_yday;
  if(local.tm_year > utc.tm_year) days = 1;
  if(local.tm_year < utc.tm_year) days = -1;

  int difference = (days * 1440) + ((local.tm_hour - utc.tm_hour) * 60) + (local.tm_min - utc.tm_min);

  if(local.tm_isdst > 0) difference -= 60;

  return difference;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32DATETIME::IsDayLigthSavingTime(int* bias)
* @brief      Is daylight saving time
* @note       VIRTUAL
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  bias : bias value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32DATETIME::IsDayLigthSavingTime(int* bias)
{
  time_t    now = time(NULL);
  struct tm local;

  if(bias) (*bias) = 0;

  if(!localtime_r(&now, &local)) return false;

  if(local.tm_isdst <= 0) return false;

  if(bias) (*bias) = -60;

  return true;
}


#ifdef ESP32_SNTP_ACTIVE

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32DATETIME::SNTP_Ini(char* server)
* @brief      Start the SNTP synchronization of the system clock
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  server : server value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32DATETIME::SNTP_Ini(char* server)
{
  if(issntp) return true;

  if(esp_netif_init() != ESP_OK) return false;

  esp_sntp_config_t config = ESP_NETIF_SNTP_DEFAULT_CONFIG(server ? server : XESP32DATETIME_SNTPSERVER);

  if(esp_netif_sntp_init(&config) != ESP_OK) return false;

  issntp = true;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XESP32DATETIME::SNTP_End()
* @brief      Stop the SNTP synchronization
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XESP32DATETIME::SNTP_End()
{
  if(!issntp) return;

  esp_netif_sntp_deinit();
  issntp = false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32DATETIME::SNTP_IsIni()
* @brief      Is SNTP synchronization started
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32DATETIME::SNTP_IsIni()
{
  return issntp;
}


#endif


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XESP32DATETIME::GetActualDateTime(bool islocal)
* @brief      Get the system clock
* @note       INTERNAL
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  islocal : islocal value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XESP32DATETIME::GetActualDateTime(bool islocal)
{
  struct timeval now;
  struct tm      date;

  if(gettimeofday(&now, NULL)) return;

  time_t seconds_now = now.tv_sec;

  if(islocal)
    {
      if(!localtime_r(&seconds_now, &date)) return;
    }
   else
    {
      if(!gmtime_r(&seconds_now, &date)) return;
    }

  year          = date.tm_year + 1900;
  month         = date.tm_mon + 1;
  day           = date.tm_mday;
  hours         = date.tm_hour;
  minutes       = date.tm_min;
  seconds       = date.tm_sec;
  milliseconds  = (int)(now.tv_usec / 1000);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32DATETIME::SetActualDateTime(bool islocal)
* @brief      Set the system clock
* @note       INTERNAL
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  islocal : islocal value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32DATETIME::SetActualDateTime(bool islocal)
{
  struct timeval now;

  if(year < 1970) return false;

  if(islocal)
    {
      struct tm date;

      memset(&date, 0, sizeof(date));

      date.tm_year  = year - 1900;
      date.tm_mon   = month - 1;
      date.tm_mday  = day;
      date.tm_hour  = hours;
      date.tm_min   = minutes;
      date.tm_sec   = seconds;
      date.tm_isdst = -1;

      now.tv_sec = mktime(&date);
      if(now.tv_sec == (time_t)-1) return false;
    }
   else now.tv_sec = (time_t)GetUTCSeconds();

  now.tv_usec = (suseconds_t)(milliseconds * 1000);
  if((now.tv_usec < 0) || (now.tv_usec > 999999)) now.tv_usec = 0;

  return (settimeofday(&now, NULL) == 0);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XQWORD XESP32DATETIME::GetUTCSeconds()
* @brief      Get the seconds since 1970 of this UTC date
* @note       INTERNAL
* @ingroup    PLATFORM_ESP32
* 
* @return     XQWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XQWORD XESP32DATETIME::GetUTCSeconds()
{
  XDATETIME origin;

  origin.SetToZero();
  origin.SetDay(1);
  origin.SetMonth(1);
  origin.SetYear(1970);

  return GetSeconsFromDate(false) - origin.GetSeconsFromDate(false);
}


#ifdef THIRDPARTYLIBRARIES_FATFS_ACTIVE

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DWORD get_fattime(void)
* @brief      Get the packed FAT date and time from the system clock
* @ingroup    PLATFORM_ESP32
* 
* @return     DWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DWORD get_fattime(void)
{
  int year    = XESP32DATETIME_FATDEFAULTYEAR;
  int month   = 1;
  int day     = 1;
  int hours   = 0;
  int minutes = 0;
  int seconds = 0;

  XDATETIME* datetime = GEN_XFACTORY.CreateDateTime();
  if(datetime)
    {
      if(datetime->Read() && (datetime->GetYear() >= XESP32DATETIME_FATMINYEAR) && (datetime->GetYear() <= XESP32DATETIME_FATMAXYEAR))
        {
          year    = datetime->GetYear();
          month   = datetime->GetMonth();
          day     = datetime->GetDay();
          hours   = datetime->GetHours();
          minutes = datetime->GetMinutes();
          seconds = datetime->GetSeconds();
        }

      GEN_XFACTORY.DeleteDateTime(datetime);
    }

  return ((DWORD)(year - XESP32DATETIME_FATMINYEAR) << 25) |
         ((DWORD)month << 21) |
         ((DWORD)day << 16) |
         ((DWORD)hours << 11) |
         ((DWORD)minutes << 5) |
         ((DWORD)(seconds / 2));
}


#endif
