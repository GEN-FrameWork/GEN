/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       XANDROIDDebugTrace.cpp
* 
* @class      XANDROIDDEBUGTRACE
* @brief      ANDROID eXtended Debug Trace class
* @ingroup    PLATFORM_ANDROID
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


#ifdef XDEBUG_TRACE


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XANDROIDDebugTrace.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <android/log.h>


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XANDROIDDEBUGTRACE::XANDROIDDEBUGTRACE()
* @brief      Constructor of class
* @ingroup    PLATFORM_ANDROID
* 
* --------------------------------------------------------------------------------------------------------------------*/
XANDROIDDEBUGTRACE::XANDROIDDEBUGTRACE()
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XANDROIDDEBUGTRACE::~XANDROIDDEBUGTRACE()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ANDROID
* 
* --------------------------------------------------------------------------------------------------------------------*/
XANDROIDDEBUGTRACE::~XANDROIDDEBUGTRACE()
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XANDROIDDEBUGTRACE::PrintSpecial(XDEBUGTRACE_TARGET* target, XBYTE level, XCHAR* string)
* @brief      Print special
* @ingroup    PLATFORM_ANDROID
* 
* @param[in]  target : target to print the debug
* @param[in]  level : level of debug
* @param[in]  string : string with the line
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XANDROIDDEBUGTRACE::PrintSpecial(XDEBUGTRACE_TARGET* target, XBYTE level, XCHAR* string)
{
  if(!target)              return;
  if(!target->GetAim()[0]) return;

  Lock();

  XSTRING line;
  line = string;

  const char test[] = "prueba";

  XBUFFER charstr;

  line.ConvertToASCII(charstr);

  switch(level)
    {
      case  0 : XANDROIDDEBUG_LOG_INFO((const char*)charstr.GetPtrChar());      break;
      case  1 : XANDROIDDEBUG_LOG_ERROR((const char*)charstr.GetPtrChar());     break;
      case  2 : XANDROIDDEBUG_LOG_WARNING((const char*)charstr.GetPtrChar());   break;
      case  3 :
      default : XANDROIDDEBUG_LOG_DEBUG((char*)charstr.GetPtrChar());           break;
    }

  UnLock();
}


#endif

