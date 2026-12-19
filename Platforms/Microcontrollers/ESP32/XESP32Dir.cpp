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

#include "XBase.h"
#include "XFactory.h"
#include "XFile.h"
#include "XString.h"
#include "XPath.h"
#include "XTrace.h"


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
* @brief      Exist
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  path : Path to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32DIR::Exist(XCHAR* path)
{   
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32DIR::Make(XCHAR* path, bool recursive)
* @brief      Make
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  path : Path to use.
* @param[in]  recursive : Recursive value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32DIR::Make(XCHAR* path, bool recursive)
{
  return false;  
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32DIR::ChangeTo(XCHAR* path)
* @brief      Change to
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  path : Path to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32DIR::ChangeTo(XCHAR* path)
{  
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32DIR::Delete(XCHAR* path, bool all)
* @brief      Delete resource
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  path : Path to use.
* @param[in]  all : All value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32DIR::Delete(XCHAR* path, bool all)
{
   return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32DIR::GetActual(XPATH& xpath)
* @brief      Get actual
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  xpath : Path to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32DIR::GetActual(XPATH& xpath)
{       
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32DIR::FirstSearch(XCHAR* xpath, XCHAR* patternsearch, XDIRELEMENT* searchelement)
* @brief      First search
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  xpath : Path to use.
* @param[in]  patternsearch : Patternsearch pointer to use.
* @param[in]  searchelement : Searchelement pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32DIR::FirstSearch(XCHAR* xpath, XCHAR* patternsearch, XDIRELEMENT* searchelement)
{    
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32DIR::NextSearch(XDIRELEMENT* searchelement)
* @brief      Next search
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  searchelement : Searchelement pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32DIR::NextSearch(XDIRELEMENT* searchelement)
{ 
  return false;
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

