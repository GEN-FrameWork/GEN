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

#include "XESP32_HAL.h"
#include "GEN_ESP32_Board.h"

#include "XESP32Factory.h"
#include "XESP32Thread.h"
#ifdef XSYSTEM_ACTIVE
#include "XESP32System.h"
#endif
#include "XESP32Rand.h"
#ifdef XSLEEP_ACTIVE
#include "XESP32Sleep.h"
#endif
#ifdef XTRACE_ACTIVE
#include "XESP32Trace.h"
#endif
#ifdef XEEPROMMEMORYMANAGER_ACTIVE
#include "XESP32EEPROMMemoryManager.h"
#endif
#ifdef THIRDPARTYLIBRARIES_FATFS_ACTIVE
#include "XESP32_FATSD_SPI.h"
#endif

#ifdef DIO_ACTIVE
#include "DIOESP32Factory.h"

  #ifdef DIO_GPIO_ACTIVE
  #include "DIOGPIO.h"
  #include "DIOESP32GPIO.h"
  #endif

  #ifdef DIO_PING_ACTIVE
  #include "DIOESP32Ping.h"
  #endif

  #ifdef DIO_DNSRESOLVER_ACTIVE
  #include "DIODNSResolver.h"
  #endif

#endif

#include "VersionFrameWork.h"

#include "XBuffer.h"
#include "XPath.h"
#include "XPathsManager.h"
#include "XThreadListNonPreemptive.h"
#ifdef XTHREADCOLLECTED_ACTIVE
#include "XThreadCollected.h"
#endif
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

  GEN_ESP32_BoardInit();

  #ifdef XTRACE_ACTIVE
  if(ESP32trace.SetUARTPort(GEN_ESP32_BOARD_TRACE_UART, GEN_ESP32_BOARD_PIN_TRACE_TX, GEN_ESP32_BOARD_PIN_TRACE_RX, GEN_ESP32_BOARD_TRACE_BAUDRATE))
    {
      ESP32trace.AddTarget(XTRACE_TYPE_SPECIAL, XTRACE_DEFAULT_SPECIALAIM);
    }
  #endif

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

  XPATH xpathroot;
  xpathroot.Set(NL(""));
  GEN_XPATHSMANAGER.AddPathSection(XPATHSMANAGERSECTIONTYPE_ROOT, xpathroot);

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
  XESP32THREAD::ExecuteFunctions();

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

  VERSIONFRAMEWORK::DelInstance();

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
  XBUFFER::SetGlobalHardwareUseLittleEndian(GEN_XSYSTEM.HardwareUseLittleEndian());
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

    #ifdef DIO_PING_ACTIVE
    if(!DIOPING::SetInstance(GEN_NEW DIOESP32PING())) return false;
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
  #ifdef THIRDPARTYLIBRARIES_FATFS_ACTIVE
  XESP32_FATSD_SPI::Unmount();
  #endif

  #ifdef DIO_ACTIVE

    #ifdef DIO_GPIO_ACTIVE
    if(DIOGPIO::GetIsInstanced())
      {
        DIOGPIO::GetInstance().End();
        DIOGPIO::DelInstance();
      }
    #endif

    #ifdef DIO_DNSRESOLVER_ACTIVE
    DIODNSRESOLVER::DelInstance();
    #endif

    #ifdef DIO_PING_ACTIVE
    DIOPING::DelInstance();
    #endif

  if(DIOFACTORY::GetIsInstanced()) DIOFACTORY::DelInstance();
  #endif

  #ifdef XEEPROMMEMORYMANAGER_ACTIVE    
  if(XEEPROMMEMORYMANAGER::GetIsInstanced()) XEEPROMMEMORYMANAGER::DelInstance();
  #endif

  XPATHSMANAGER::DelInstance();

  #ifdef XTRANSLATION_ACTIVE
  XTRANSLATION::DelInstance();
  #endif
  #ifdef XTRANSLATION_GEN_ACTIVE
  XTRANSLATION_GEN::DelInstance();
  #endif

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

  XTHREADLISTNONPREEMPTIVE::DelInstance();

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
* @fn         void app_main(void)
* @brief      ESP-IDF application entry point
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
extern "C" void app_main(void)
{
  #ifdef APPFLOW_ACTIVE
  if(mainprocesp32.Ini(&GEN_appmain))
  #else
  if(mainprocesp32.Ini())
  #endif
    {
      while(mainprocesp32.Update())
        {
          // Let the FreeRTOS idle task run between updates.
          vTaskDelay(1);
        }
    }

  mainprocesp32.End();

  // The application has finished: keep this task in a cooperative wait.
  while(true)
    {
      vTaskDelay(portMAX_DELAY);
    }
}

