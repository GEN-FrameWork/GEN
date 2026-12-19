/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       APPFlowMain.cpp
* 
* @class      APPFLOWMAIN
* @brief      Application Flow Main Base class
* @ingroup    APPFLOW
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


#ifdef APPFLOW_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "APPFlowMain.h"

#include "XFactory.h"
#include "XString.h"
#include "XDir.h"

#include "APPFlowBase.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

APPFLOWMAIN  GEN_appmain;


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         APPFLOWMAIN::APPFLOWMAIN()
* @brief      Constructor of class
* @ingroup    APPFLOW
* 
* --------------------------------------------------------------------------------------------------------------------*/
APPFLOWMAIN::APPFLOWMAIN()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         APPFLOWMAIN::~APPFLOWMAIN()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    APPFLOW
* 
* --------------------------------------------------------------------------------------------------------------------*/
APPFLOWMAIN::~APPFLOWMAIN()
{
  End();

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         APPFLOWBASE* APPFLOWMAIN::GetApplication()
* @brief      Get application
* @ingroup    APPFLOW
* 
* @return     APPFLOWBASE* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
APPFLOWBASE* APPFLOWMAIN::GetApplication()
{
  return application;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool APPFLOWMAIN::Create()
* @brief      Create resource
* @ingroup    APPFLOW
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool APPFLOWMAIN::Create()
{
  application  = APPFLOWBASE::Create();
  if(!application) return false;

  return application->AppProc_PlatformIni();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool APPFLOWMAIN::Ini(MAINPROC* mainproc, APPFLOWBASE_MODE_TYPE applicationmode)
* @brief      Initialize the object
* @ingroup    APPFLOW
* 
* @param[in]  mainproc : Mainproc pointer to use.
* @param[in]  applicationmode : Applicationmode value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool APPFLOWMAIN::Ini(MAINPROC* mainproc, APPFLOWBASE_MODE_TYPE applicationmode)
{
  if(!mainproc) 
    {
      return false;
    }

  if(!application) 
    {
      return false;
    }

  this->mainproc = mainproc;

  application->Application_SetMode(applicationmode);
  application->Application_SetHandle(mainproc->GetHandle());

	#if !defined(MICROCONTROLLER) && !defined(ANDROID) 

    XPATH nameexecutable;

    nameexecutable = mainproc->GetXPathExec()->Get();
    nameexecutable.SetOnlyNamefileExt();
    if(!nameexecutable.IsEmpty()) 
      {
        application->Application_SetExecutable(nameexecutable.Get());
      }

    mainproc->GetXPathExec()->SetOnlyDriveAndPath();

    if(mainproc->GetXPathExec()->IsEmpty())
      {
        XDIR* xdir=GEN_XFACTORY.Create_Dir();
        if(xdir)
          {
            XPATH xpathactual;
            if(xdir->GetActual(xpathactual))  mainproc->GetXPathExec()->Set(xpathactual);

            GEN_XFACTORY.Delete_Dir(xdir);
          }
      }


    GEN_XPATHSMANAGER.GetAppExecPath()->Set(mainproc->GetXPathExec()->Get());
    GEN_XPATHSMANAGER.AddPathSection(XPATHSMANAGERSECTIONTYPE_ROOT , (*mainproc->GetXPathExec()));

	  if(!application->Ini(mainproc->GetExecParams())) 
      {
        return false;
      }

  #else

    if(!application->Ini(NULL)) 
      {
        return false;
      }

  #endif

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool APPFLOWMAIN::Update()
* @brief      Update
* @ingroup    APPFLOW
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool APPFLOWMAIN::Update()
{
  if(!application) 
    {
      return false;
    }

  if(!application->UpdateStep())
    {
      application->SetExitType(APPFLOWBASE_EXITTYPE_BY_SERIOUSERROR);
    }

  if(application->GetExitType() != APPFLOWBASE_EXITTYPE_UNKNOWN) 
    {
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool APPFLOWMAIN::End()
* @brief      End the object
* @ingroup    APPFLOW
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool APPFLOWMAIN::End()
{
  if(!mainproc) 
    {
      return false;
    }

  if(application)
    {
      application->End();
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool APPFLOWMAIN::Delete()
* @brief      Delete resource
* @ingroup    APPFLOW
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool APPFLOWMAIN::Delete()
{
  if(!mainproc) return false;

  if(application)
    {
      application->AppProc_PlatformEnd();
      GEN_DELETE application;
      application = NULL;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void APPFLOWMAIN::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    APPFLOW
* 
* --------------------------------------------------------------------------------------------------------------------*/
void APPFLOWMAIN::Clean()
{
  mainproc = NULL;
}


#endif

