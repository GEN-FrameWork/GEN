/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       XESP32System.cpp
* 
* @class      XESP32SYSTEM
* @brief      eXtended utils ESP32 system class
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

#include "XESP32System.h"

#include <stdio.h>

#include "XESP32_HAL.h"
#include "esp_heap_caps.h"

#include "XString.h"

#if defined(DIO_WIFIMANAGERMODE_ACTIVE) || defined(DIO_STREAMTWIFI_ACTIVE)
#include "DIOESP32Network.h"
#endif


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XESP32SYSTEM::XESP32SYSTEM() : XSYSTEM()
* @brief      Constructor of class
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
XESP32SYSTEM::XESP32SYSTEM() : XSYSTEM()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XESP32SYSTEM::~XESP32SYSTEM()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
XESP32SYSTEM::~XESP32SYSTEM()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSYSTEM_HARDWARETYPE XESP32SYSTEM::GetTypeHardware(int* revision)
* @brief      Get type hardware
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  revision : Revision pointer to use.
* 
* @return     XSYSTEM_HARDWARETYPE : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSYSTEM_HARDWARETYPE XESP32SYSTEM::GetTypeHardware(int* revision)
{
  if(revision)
    {
      esp_chip_info_t chipinfo;
      esp_chip_info(&chipinfo);

      (*revision) = (int)chipinfo.revision;
    }

  return XSYSTEM_HARDWARETYPE_MICRO_ESP32;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSYSTEM_PLATFORM XESP32SYSTEM::GetPlatform(XSTRING* namestring)
* @brief      Get platform
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  namestring : Namestring pointer to use.
* 
* @return     XSYSTEM_PLATFORM : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSYSTEM_PLATFORM XESP32SYSTEM::GetPlatform(XSTRING* namestring)
{
  if(namestring)
    {
      esp_chip_info_t chipinfo;
      esp_chip_info(&chipinfo);

      switch(chipinfo.model)
        {
          case CHIP_ESP32   : namestring->Set(NL("ESP32"));     break;
          case CHIP_ESP32S2 : namestring->Set(NL("ESP32-S2"));  break;
          case CHIP_ESP32S3 : namestring->Set(NL("ESP32-S3"));  break;
          case CHIP_ESP32C2 : namestring->Set(NL("ESP32-C2"));  break;
          case CHIP_ESP32C3 : namestring->Set(NL("ESP32-C3"));  break;
          case CHIP_ESP32C5 : namestring->Set(NL("ESP32-C5"));  break;
          case CHIP_ESP32C6 : namestring->Set(NL("ESP32-C6"));  break;
          case CHIP_ESP32C61: namestring->Set(NL("ESP32-C61")); break;
          case CHIP_ESP32H2 : namestring->Set(NL("ESP32-H2"));  break;
          case CHIP_ESP32P4 : namestring->Set(NL("ESP32-P4"));  break;
          case CHIP_ESP32S31: namestring->Set(NL("ESP32-S31")); break;
          case CHIP_ESP32H4 : namestring->Set(NL("ESP32-H4"));  break;
          case CHIP_ESP32H21: namestring->Set(NL("ESP32-H21")); break;
                     default: namestring->Set(NL("ESP32"));     break;
        }

      XSTRING revisionstring;
      revisionstring.Format(NL(" v%d.%d"), (int)(chipinfo.revision / 100), (int)(chipinfo.revision % 100));
      namestring->Add(revisionstring);
    }

  return XSYSTEM_PLATFORM_ESP32;  
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32SYSTEM::GetMemoryInfo(XDWORD& total, XDWORD& free)
* @brief      Get memory info
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  total : Total value.
* @param[in]  free : Free value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32SYSTEM::GetMemoryInfo(XDWORD& total, XDWORD& free)
{
  // Values are in KB, as on the other platforms.
  total = (XDWORD)(heap_caps_get_total_size(MALLOC_CAP_DEFAULT) / 1024);
  free  = (XDWORD)(heap_caps_get_free_size(MALLOC_CAP_DEFAULT) / 1024);

  return (total != 0);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool XESP32SYSTEM::ShutDown(XSYSTEM_CHANGESTATUSTYPE type)
* @brief      Shut down
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  type : Type value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool XESP32SYSTEM::ShutDown(XSYSTEM_CHANGESTATUSTYPE type)
{
  switch(type)
    {
      case XSYSTEM_CHANGESTATUSTYPE_REBOOT            : esp_restart();
                                                        break;

      case XSYSTEM_CHANGESTATUSTYPE_SESSION_LOGOFF    :
      case XSYSTEM_CHANGESTATUSTYPE_POWEROFF          :
                                              default : return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int XESP32SYSTEM::GetWifiRSSILevel()
* @brief      Get Wi-Fi RSSI level
* @ingroup    PLATFORM_ESP32
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int XESP32SYSTEM::GetWifiRSSILevel()
{
  int level = -1;

  #if defined(DIO_WIFIMANAGERMODE_ACTIVE) || defined(DIO_STREAMTWIFI_ACTIVE)
  int rssi = 0;

  if(DIOESP32NETWORK::Wifi_GetRSSI(rssi))
    {
      level = 4;
      if(rssi < -67) level = 3;
      if(rssi < -70) level = 2;
      if(rssi < -80) level = 1;
    }
  #endif

  return level;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void XESP32SYSTEM::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void XESP32SYSTEM::Clean()
{

}

