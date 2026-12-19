/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       MainProcESP32.cpp
* 
* @class      MAINPROCESP32
* @brief      Main Proc ESP32 class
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

#include "MainProcESP32.h"

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

#include "XESP32Factory.h"
#include "XESP32System.h"
#include "XESP32Rand.h"
#include "XESP32Sleep.h"
#include "XESP32Trace.h"
#include "XESP32EEPROMMemoryManager.h"

#ifdef DIO_ACTIVE
#include "DIOESP32Factory.h"

  #ifdef DIO_GPIO_ACTIVE
  #include "DIOGPIO.h"
  #include "DIOESP32GPIO.h"
  #endif

#endif

#include "VersionFrameWork.h"

#include "XThreadListNonPreemptive.h"
#include "XTranslation_GEN.h"
#include "XTranslation.h"
#include "XPublisher.h"

#include "APPFlowBase.h"
#include "APPFlowMain.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

#ifdef XTRACE_ACTIVE
XESP32TRACE      ESP32trace;
#endif
MAINPROCESP32    mainprocesp32;


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         MAINPROCESP32::MAINPROCESP32()
* @brief      Constructor of class
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
MAINPROCESP32::MAINPROCESP32()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         MAINPROCESP32::~MAINPROCESP32()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
MAINPROCESP32::~MAINPROCESP32()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool MAINPROCESP32::Ini(APPFLOWMAIN* appmain)
* @brief      Initialize the object
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  appmain : Appmain pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool MAINPROCESP32::Ini(APPFLOWMAIN* appmain)
{
  this->appmain = appmain;

  if(!Factorys_Ini()) return false;

  #ifdef APPFLOW_ACTIVE

  if(!appmain)            return false;
  if(!appmain->Create())  return false;
  if(!appmain->Ini(this)) return false;

  #else

  if(Main_Proc_PlatformIni)
    {
      if(!Main_Proc_PlatformIni(this)) return false;
    }

  if(Main_Proc_Ini)
    {
      if(!Main_Proc_Ini(this)) return false;
    }

  #endif

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool MAINPROCESP32::Update()
* @brief      Update
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool MAINPROCESP32::Update()
{
  #ifdef APPFLOW_ACTIVE
  if(appmain)
    {
      if(!appmain->Update()) return false;
    }
  #else
  if(Main_Proc_Update)
    {
      if(!Main_Proc_Update(this)) return false;
    }
  #endif

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool MAINPROCESP32::End()
* @brief      End the object
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool MAINPROCESP32::End()
{
  #ifdef APPFLOW_ACTIVE

  if(appmain) appmain->End();

  #else

  if(Main_Proc_End)
    {
      if(!Main_Proc_End(this)) return false;
    }

  #endif

	#ifndef MICROCONTROLLER
  DeleteAllExecParams();
	#endif

  Factorys_End();

  #ifdef APPFLOW_ACTIVE

  if(appmain) appmain->Delete();

  #else

  if(Main_Proc_PlatformEnd)
    {
      if(!Main_Proc_PlatformEnd(this)) return false;
    }

  #endif

  VERSION::DelInstance();

  XFILE_DISPLAYNOTCLOSEFILES
  XFEEDBACK_CONTROL_DISPLAYFEEDBACK
  XFEEDBACK_CONTROL_DELETERESOURCES
  XMEMORY_CONTROL_DISPLAYMEMORYLEAKS

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool MAINPROCESP32::Factorys_Ini()
* @brief      Factorys ini
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool MAINPROCESP32::Factorys_Ini()
{
  if(!XFACTORY::SetInstance(GEN_NEW XESP32FACTORY())) return false;

  #ifdef XSYSTEM_ACTIVE  
  if(!XSYSTEM::SetInstance(GEN_NEW XESP32SYSTEM()))  return false;
  XBUFFER::SetHardwareUseLittleEndian(GEN_XSYSTEM.HardwareUseLittleEndian());
  #endif

  #ifdef XSLEEP_ACTIVE
  if(!XSLEEP::SetInstance(GEN_NEW XESP32SLEEP())) return false;
  #endif

  if(!XRAND::SetInstance(GEN_NEW XESP32RAND())) return false;


  #ifdef XEEPROMMEMORYMANAGER_ACTIVE  
  XEEPROMMEMORYMANAGER::SetInstance(GEN_NEW XESP32EEPROMMEMORYMANAGER());
  if(!XEEPROMMEMORYMANAGER::GetIsInstanced()) return false;  
  #endif

  #ifdef DIO_ACTIVE
  DIOFACTORY::SetInstance(GEN_NEW DIOESP32FACTORY());
  if(!DIOFACTORY::GetIsInstanced()) return false;

    #ifdef DIO_GPIO_ACTIVE
    DIOGPIO::SetInstance(GEN_NEW DIOESP32GPIO());
    if(!DIOGPIO::GetIsInstanced()) return false;

    if(!DIOGPIO::GetInstance().Ini()) return false;
    #endif

  #endif

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool MAINPROCESP32::Factorys_End()
* @brief      Factorys end
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool MAINPROCESP32::Factorys_End()
{
  #ifdef DIO_ACTIVE

    #ifdef DIO_GPIO_ACTIVE
    if(DIOGPIO::GetIsInstanced())
      {
        DIOGPIO::GetInstance().End();
        DIOGPIO::DelInstance();
      }
    #endif

  if(DIOFACTORY::GetIsInstanced()) DIOFACTORY::DelInstance();
  #endif

  #ifdef XEEPROMMEMORYMANAGER_ACTIVE    
  if(XEEPROMMEMORYMANAGER::GetIsInstanced()) XEEPROMMEMORYMANAGER::DelInstance();
  #endif

  #ifdef XEEPROMMEMORYMANAGER_ACTIVE
  XEEPROMMEMORYMANAGER::DelInstance();
  #endif

  XPATHSMANAGER::DelInstance();

  XTRANSLATION::DelInstance();
  XTRANSLATION_GEN::DelInstance();

  XRAND::DelInstance();

  #ifdef XSLEEP_ACTIVE
  XSLEEP::DelInstance();
  #endif

  #ifdef XSYSTEM_ACTIVE  
  XSYSTEM::DelInstance();
  #endif

  #ifdef XPUBLISHER_ACTIVE
  XPUBLISHER::DelInstance();
  #endif

  #ifdef XTHREADCOLLECTED_ACTIVE
  XTHREADSCOLLECTEDMANAGER::DelInstance();
  #endif

  XFACTORY::DelInstance();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void MAINPROCESP32::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void MAINPROCESP32::Clean()
{

}


/*---- MAIN FUNCTIONS ------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int main()
* @brief      main
* @ingroup    PLATFORM_ESP32
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int main()
{
  int status = 0;


  #ifdef APPFLOW_ACTIVE
  if(!mainprocesp32.Ini(&GEN_appmain, APPFLOWBASE_MODE_TYPE_APPLICATION))
  #else
  if(!mainprocesp32.Ini())
  #endif
    {
      while(mainprocesp32.Update())
        {

        }

    } else status = 1;

  if(!mainprocesp32.End()) status = 1;

  return status;
}

