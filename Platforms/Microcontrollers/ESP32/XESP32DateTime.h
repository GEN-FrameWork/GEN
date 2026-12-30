/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       XESP32DateTime.h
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

#pragma once

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XDateTime.h"


/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define XESP32DATETIME_SNTPSERVER             "pool.ntp.org"
#define XESP32DATETIME_FATMINYEAR             1980
#define XESP32DATETIME_FATMAXYEAR             2107
#define XESP32DATETIME_FATDEFAULTYEAR         2022


/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class XESP32DATETIME : public XDATETIME
{
  public:
                        XESP32DATETIME                  ();
    virtual            ~XESP32DATETIME                  ();

    virtual bool        Read                            (bool islocal = true);
    virtual bool        Write                           (bool islocal = true);

    virtual int         GetMeridianDifference           ();

    virtual bool        IsDayLigthSavingTime            (int* bias = NULL);

    #ifdef ESP32_SNTP_ACTIVE
    static bool         SNTP_Ini                        (char* server = NULL);
    static void         SNTP_End                        ();
    static bool         SNTP_IsIni                      ();
    #endif

  private:

    void                GetActualDateTime               (bool islocal = true);
    bool                SetActualDateTime               (bool islocal = true);
    XQWORD              GetUTCSeconds                   ();

    #ifdef ESP32_SNTP_ACTIVE
    static bool         issntp;
    #endif
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/
