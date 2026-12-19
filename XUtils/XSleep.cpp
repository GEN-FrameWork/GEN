/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       XSleep.cpp
* 
* @class      XSLEEP
* @brief      eXtended Utils Sleep class
* @ingroup    XUTILS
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

#include "XSleep.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

XSLEEP* XSLEEP::instance = NULL;


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSLEEP::XSLEEP()
* @brief      Constructor of class
* @ingroup    XUTILS
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSLEEP::XSLEEP()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSLEEP::~XSLEEP()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    XUTILS
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSLEEP::~XSLEEP()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XSLEEP::GetIsInstanced()
* @brief      Get is instanced
* @note       STATIC
* @ingroup    XUTILS
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XSLEEP::GetIsInstanced()
{
  return instance!=NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSLEEP& XSLEEP::GetInstance()
* @brief      Get instance
* @note       STATIC
* @ingroup    XUTILS
* 
* @return     XSLEEP& : Reference to the requested object.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSLEEP& XSLEEP::GetInstance()
{
  if(!instance) instance = GEN_NEW XSLEEP();

  return (*instance);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XSLEEP::SetInstance(XSLEEP* _instance)
* @brief      Set instance
* @note       STATIC
* @ingroup    XUTILS
* 
* @param[in]  _instance : GEN_NEW instance
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XSLEEP::SetInstance(XSLEEP* _instance)
{
  if(!_instance) return false;

  instance = _instance;

  return (instance)?true:false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XSLEEP::DelInstance()
* @brief      Del instance
* @note       STATIC
* @ingroup    XUTILS
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XSLEEP::DelInstance()
{
  if(instance)
    {
      GEN_DELETE instance;
      instance = NULL;

      return true;
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XSLEEP::Seconds(int seconds)
* @brief      Seconds
* @note       VIRTUAL
* @ingroup    XUTILS
* 
* @param[in]  seconds : Seconds value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XSLEEP::Seconds(int seconds)
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XSLEEP::MilliSeconds(int milliseconds)
* @brief      Milli seconds
* @ingroup    XUTILS
* 
* @param[in]  milliseconds : Milliseconds value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XSLEEP::MilliSeconds(int milliseconds)
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XSLEEP::MicroSeconds(int microseconds)
* @brief      Micro seconds
* @note       VIRTUAL
* @ingroup    XUTILS
* 
* @param[in]  microseconds : Microseconds value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XSLEEP::MicroSeconds(int microseconds)
{


}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XSLEEP::NanoSeconds(int nanoseconds)
* @brief      Nano seconds
* @note       VIRTUAL
* @ingroup    XUTILS
* 
* @param[in]  nanoseconds : Nanoseconds value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XSLEEP::NanoSeconds(int nanoseconds)
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XSLEEP::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    XUTILS
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XSLEEP::Clean()
{

}

