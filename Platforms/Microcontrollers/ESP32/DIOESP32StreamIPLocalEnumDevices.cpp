/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOESP32StreamIPLocalEnumDevices.cpp
* 
* @class      DIOESP32STREAMIPLOCALENUMDEVICES
* @brief      ESP32 local IP interfaces enumeration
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

#include "DIOESP32StreamIPLocalEnumDevices.h"

#include <string.h>

#include "DIOStreamDeviceIP.h"

#include "DIOESP32Network.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32STREAMIPLOCALENUMDEVICES::DIOESP32STREAMIPLOCALENUMDEVICES()
* @brief      Constructor of class
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32STREAMIPLOCALENUMDEVICES::DIOESP32STREAMIPLOCALENUMDEVICES() : DIOSTREAMIPLOCALENUMDEVICES()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32STREAMIPLOCALENUMDEVICES::~DIOESP32STREAMIPLOCALENUMDEVICES()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32STREAMIPLOCALENUMDEVICES::~DIOESP32STREAMIPLOCALENUMDEVICES()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMIPLOCALENUMDEVICES::Search()
* @brief      List the local network interfaces
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMIPLOCALENUMDEVICES::Search()
{
  DelAllDevices();

  DIOESP32NETWORK_INTERFACE interfaces[DIOESP32NETWORK_MAXINTERFACES];
  int count = DIOESP32NETWORK::GetInterfaces(interfaces, DIOESP32NETWORK_MAXINTERFACES);

  for(int c=0; c<count; c++)
    {
      DIOSTREAMDEVICEIP* device = GEN_NEW DIOSTREAMDEVICEIP();
      if(!device) return false;

      device->SetIndex(c);
      device->GetName()->Set(interfaces[c].key);
      device->GetDescription()->Set(NL(""));
      device->GetMAC()->Set(interfaces[c].MAC);
      device->GetIP()->Set(interfaces[c].IP);
      device->GetIP()->GetMask()->Set(interfaces[c].mask);

      DIOSTREAMIPDEVICE_TYPE type = DIOSTREAMIPDEVICE_TYPE_UNKNOWN;
      if(!strncmp(interfaces[c].key, "WIFI", 4)) type = DIOSTREAMIPDEVICE_TYPE_WIFI;
      if(!strncmp(interfaces[c].key, "ETH" , 3)) type = DIOSTREAMIPDEVICE_TYPE_ETHERNET;
      if(!strncmp(interfaces[c].key, "PPP" , 3)) type = DIOSTREAMIPDEVICE_TYPE_PPP;
      device->SetIPType(type);

      for(int d=0; d<DIOESP32NETWORK_MAXDNS; d++)
        {
          DIOIP dns;
          dns.Set(interfaces[c].DNS[d]);
          if(dns.IsEmpty()) continue;

          XSTRING* dnsstring = GEN_NEW XSTRING();
          if(dnsstring)
            {
              dns.GetXString((*dnsstring));
              device->GetDNSservers()->Add(dnsstring);
            }
        }

      device->SetIsActive(interfaces[c].isup && !device->GetIP()->IsEmpty());

      devices.Add(device);
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMIPLOCALENUMDEVICES::StopSearch(bool waitend)
* @brief      Stop the search
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  waitend : waitend value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMIPLOCALENUMDEVICES::StopSearch(bool waitend)
{
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMIPLOCALENUMDEVICES::IsSearching()
* @brief      Is searching
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMIPLOCALENUMDEVICES::IsSearching()
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32STREAMIPLOCALENUMDEVICES::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32STREAMIPLOCALENUMDEVICES::Clean()
{
  
}
