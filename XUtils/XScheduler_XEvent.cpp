/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       XScheduler_XEvent.cpp
* 
* @class      XSCHEDULER_XEVENT
* @brief      eXtended Utils Scheduler Event class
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

#include "XScheduler_XEvent.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSCHEDULER_XEVENT::XSCHEDULER_XEVENT(XSUBJECT* subject, XDWORD type, XDWORD family) : XEVENT(subject, type, family)
* @brief      Constructor of class
* @ingroup    XUTILS
* 
* @param[in]  subject : Subject pointer to use.
* @param[in]  type : Type value.
* @param[in]  family : Family value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSCHEDULER_XEVENT::XSCHEDULER_XEVENT(XSUBJECT* subject, XDWORD type, XDWORD family) : XEVENT(subject, type, family)
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSCHEDULER_XEVENT::~XSCHEDULER_XEVENT()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    XUTILS
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSCHEDULER_XEVENT::~XSCHEDULER_XEVENT()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSCHEDULER* XSCHEDULER_XEVENT::GetScheduler()
* @brief      Get scheduler
* @ingroup    XUTILS
* 
* @return     XSCHEDULER* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSCHEDULER*  XSCHEDULER_XEVENT::GetScheduler()
{
  return xscheduler;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XSCHEDULER_XEVENT::SetScheduler(XSCHEDULER* xscheduler)
* @brief      Set scheduler
* @ingroup    XUTILS
* 
* @param[in]  xscheduler : Xscheduler pointer to use.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XSCHEDULER_XEVENT::SetScheduler(XSCHEDULER* xscheduler)
{
  this->xscheduler = xscheduler;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSCHEDULERTASK* XSCHEDULER_XEVENT::GetTask()
* @brief      Get task
* @ingroup    XUTILS
* 
* @return     XSCHEDULERTASK* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSCHEDULERTASK* XSCHEDULER_XEVENT::GetTask()
{
  return xtask;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XSCHEDULER_XEVENT::SetTask(XSCHEDULERTASK* xtask)
* @brief      Set task
* @ingroup    XUTILS
* 
* @param[in]  xtask : Xtask pointer to use.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XSCHEDULER_XEVENT::SetTask(XSCHEDULERTASK* xtask)
{
  this->xtask = xtask;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDATETIME* XSCHEDULER_XEVENT::GetDateTime()
* @brief      Get date time
* @ingroup    XUTILS
* 
* @return     XDATETIME* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDATETIME* XSCHEDULER_XEVENT::GetDateTime()
{
  return xdatetime;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XSCHEDULER_XEVENT::SetDateTime(XDATETIME* xdatetime)
* @brief      Set date time
* @ingroup    XUTILS
* 
* @param[in]  xdatetime : Xdatetime pointer to use.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XSCHEDULER_XEVENT::SetDateTime(XDATETIME* xdatetime)
{
  this->xdatetime = xdatetime;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XSCHEDULER_XEVENT::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    XUTILS
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XSCHEDULER_XEVENT::Clean()
{
  xscheduler  = NULL;
  xtask       = NULL;
  xdatetime   = NULL;
  xtimer      = NULL;
}

