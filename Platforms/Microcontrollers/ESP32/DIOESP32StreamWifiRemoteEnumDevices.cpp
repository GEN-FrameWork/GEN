/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOESP32StreamWifiRemoteEnumDevices.cpp
* 
* @class      DIOESP32STREAMWIFIREMOTEENUMDEVICES
* @brief      ESP32 Wi-Fi access points enumeration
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

#ifdef DIO_STREAMTWIFI_ACTIVE

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOESP32StreamWifiRemoteEnumDevices.h"

#include <string.h>

#include "XFactory.h"
#include "XSleep.h"
#include "XTimer.h"

#include "DIOStreamDeviceWifi.h"

#include "DIOESP32Network.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32STREAMWIFIREMOTEENUMDEVICES::DIOESP32STREAMWIFIREMOTEENUMDEVICES()
* @brief      Constructor of class
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32STREAMWIFIREMOTEENUMDEVICES::DIOESP32STREAMWIFIREMOTEENUMDEVICES() : DIOSTREAMWIFIREMOTEENUMDEVICES()
{
  Clean();

  threadenumdevices = CREATEXTHREAD(XTHREADGROUPID_DIOSTREAMWIFI, NL("DIOESP32STREAMWIFIREMOTEENUMDEVICES::DIOESP32STREAMWIFIREMOTEENUMDEVICES"), ThreadEnumDevices, (void*)this);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32STREAMWIFIREMOTEENUMDEVICES::~DIOESP32STREAMWIFIREMOTEENUMDEVICES()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32STREAMWIFIREMOTEENUMDEVICES::~DIOESP32STREAMWIFIREMOTEENUMDEVICES()
{
  if(issearching) Finish(false);

  if(threadenumdevices) DELETEXTHREAD(XTHREADGROUPID_DIOSTREAMWIFI, threadenumdevices);

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMWIFIREMOTEENUMDEVICES::Search()
* @brief      Start scanning the access points
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMWIFIREMOTEENUMDEVICES::Search()
{
  if(!threadenumdevices) return false;
  if(issearching)        return false;

  DelAllDevices();

  if(!DIOESP32NETWORK::Wifi_ScanStart()) return false;

  issearching = true;
  if(xtimerout) xtimerout->Reset();

  if(!threadenumdevices->Ini())
    {
      Finish(false);
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMWIFIREMOTEENUMDEVICES::StopSearch(bool waitend)
* @brief      Stop scanning the access points
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  waitend : waitend value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMWIFIREMOTEENUMDEVICES::StopSearch(bool waitend)
{
  if(!issearching) return true;

  if(waitend)
    {
      int waited = 0;
      while(issearching && (waited < DIOESP32NETWORK_SCANTIMEOUT))
        {
          GEN_XSLEEP.MilliSeconds(10);
          waited += 10;
        }
    }

  if(issearching) Finish(false);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMWIFIREMOTEENUMDEVICES::IsSearching()
* @brief      Is scanning
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMWIFIREMOTEENUMDEVICES::IsSearching()
{
  return issearching;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32STREAMWIFIREMOTEENUMDEVICES::Finish(bool collect)
* @brief      Finish the scan
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  collect : collect value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32STREAMWIFIREMOTEENUMDEVICES::Finish(bool collect)
{
  if(collect)
    {
      DIOESP32NETWORK_AP ap;
      int                index = 0;

      while(DIOESP32NETWORK::Wifi_ScanGetNext(ap))
        {
          DIOSTREAMDEVICEWIFI* device = GEN_NEW DIOSTREAMDEVICEWIFI();
          if(!device) break;

          device->SetIndex(index++);
          device->SetIPType(DIOSTREAMIPDEVICE_TYPE_WIFI);

          XDWORD size = (XDWORD)strlen((char*)ap.SSID);
          if(size) device->GetName()->ConvertFromUTF8(ap.SSID, size);

          device->GetMAC()->Set(ap.BSSID);
          device->SetTransmisionPower(ap.rssi);
          device->SetHasSecurity(ap.hassecurity);

          devices.Add(device);
        }
    }
   else DIOESP32NETWORK::Wifi_ScanStop();

  DIOESP32NETWORK::Wifi_ScanEnd();

  issearching = false;
  threadenumdevices->End();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32STREAMWIFIREMOTEENUMDEVICES::ThreadEnumDevices(void* param)
* @brief      Wait for the end of the scan
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  param : param value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32STREAMWIFIREMOTEENUMDEVICES::ThreadEnumDevices(void* param)
{
  DIOESP32STREAMWIFIREMOTEENUMDEVICES* enumeration = (DIOESP32STREAMWIFIREMOTEENUMDEVICES*)param;
  if(!enumeration || !enumeration->issearching) return;

  if(!DIOESP32NETWORK::Wifi_IsScanning())
    {
      enumeration->Finish(true);
      return;
    }

  if(enumeration->xtimerout && (enumeration->xtimerout->GetMeasureMilliSeconds() > DIOESP32NETWORK_SCANTIMEOUT))
    {
      enumeration->Finish(false);
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32STREAMWIFIREMOTEENUMDEVICES::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32STREAMWIFIREMOTEENUMDEVICES::Clean()
{
  threadenumdevices = NULL;
  issearching       = false;
}


#endif
