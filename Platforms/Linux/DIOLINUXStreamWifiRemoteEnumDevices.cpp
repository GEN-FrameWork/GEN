/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOLINUXStreamWifiRemoteEnumDevices.cpp
* 
* @class      DIOLINUXSTREAMWIFIREMOTEENUMDEVICES
* @brief      LINUX Data Input/Output Stream Wifi Remote Enum Devices class
* @ingroup    PLATFORM_LINUX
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


#if defined(DIO_ACTIVE) && defined(DIO_STREAMTWIFI_ACTIVE)


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOLINUXStreamWifiRemoteEnumDevices.h"

#include "XFactory.h"
#include "XVector.h"
#include "XString.h"
#include "XThreadCollected.h"
#include "XTrace.h"
#include "XSleep.h"
#include "XBuffer.h"
#include "XFile.h"
#include "XProcessManager.h"

#include "DIOFactory.h"
#include "DIOStream.h"
#include "DIOStreamDeviceWifi.h"
#include "DIOStreamDeviceIP.h"
#include "DIOStreamIPLocalEnumDevices.h"

#ifdef LINUX_DIO_NETWORKMANAGER_ACTIVE
#include "DIOLINUXDBusNetManager.h"
#endif



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"



/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOLINUXSTREAMWIFIREMOTEENUMDEVICES::DIOLINUXSTREAMWIFIREMOTEENUMDEVICES() : DIOSTREAMWIFIREMOTEENUMDEVICES() , XFSMACHINE(0)
* @brief      Constructor of class
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXSTREAMWIFIREMOTEENUMDEVICES::DIOLINUXSTREAMWIFIREMOTEENUMDEVICES() : DIOSTREAMWIFIREMOTEENUMDEVICES() , XFSMACHINE(0)
{
  Clean();

  AddState( DIOLINUXWIFIENUMFSMSTATE_NONE               ,
            DIOLINUXWIFIENUMFSMEVENT_SEARCH             , DIOLINUXWIFIENUMFSMSTATE_SEARCH           ,
            DIOLINUXWIFIENUMFSMEVENT_SEARCHEND          , DIOLINUXWIFIENUMFSMSTATE_SEARCHEND        ,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOLINUXWIFIENUMFSMSTATE_SEARCH             ,
            DIOLINUXWIFIENUMFSMEVENT_SEARCHEND          , DIOLINUXWIFIENUMFSMSTATE_SEARCHEND        ,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOLINUXWIFIENUMFSMSTATE_SEARCHEND          ,
            DIOLINUXWIFIENUMFSMEVENT_SEARCH             , DIOLINUXWIFIENUMFSMSTATE_SEARCH           ,
            XFSMACHINESTATE_EVENTDEFEND);

  threadenumdevices = CREATEXTHREAD(XTHREADGROUPID_DIOSTREAMWIFI, NL("DIOLINUXSTREAMWIFIREMOTEENUMDEVICES::DIOLINUXSTREAMWIFIREMOTEENUMDEVICES"), ThreadEnumDevices, (void*)this);
  if(threadenumdevices) threadenumdevices->Ini();
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOLINUXSTREAMWIFIREMOTEENUMDEVICES::~DIOLINUXSTREAMWIFIREMOTEENUMDEVICES()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXSTREAMWIFIREMOTEENUMDEVICES::~DIOLINUXSTREAMWIFIREMOTEENUMDEVICES()
{
  StopSearch(true);

  if(threadenumdevices)
    {
      threadenumdevices->End();
      DELETEXTHREAD(XTHREADGROUPID_DIOSTREAMWIFI, threadenumdevices);
    }

  Clean();
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXSTREAMWIFIREMOTEENUMDEVICES::Search()
* @brief      Search
* @ingroup    PLATFORM_LINUX
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXSTREAMWIFIREMOTEENUMDEVICES::Search()
{
  if(!threadenumdevices) return false;

  DelAllDevices();

  SetEvent(DIOLINUXWIFIENUMFSMEVENT_SEARCH);

  threadenumdevices->Run(true);

  return true;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXSTREAMWIFIREMOTEENUMDEVICES::StopSearch(bool waitend)
* @brief      Stop search
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  waitend : Waitend value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXSTREAMWIFIREMOTEENUMDEVICES::StopSearch(bool waitend)
{
  if(IsSearching())
    {
      SetEvent(DIOLINUXWIFIENUMFSMEVENT_SEARCHEND);

      if(waitend)
        {
          while(GetCurrentState() != DIOLINUXWIFIENUMFSMSTATE_SEARCHEND)
            {
              GEN_XSLEEP.MilliSeconds(10);
            }
        }
    }

  if(threadenumdevices) threadenumdevices->Run(false);

  return true;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXSTREAMWIFIREMOTEENUMDEVICES::IsSearching()
* @brief      Is searching
* @ingroup    PLATFORM_LINUX
* 
* @return     bool : true if the condition is met; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXSTREAMWIFIREMOTEENUMDEVICES::IsSearching()
{
  if(!threadenumdevices)              return false;
  if(!threadenumdevices->IsRunning()) return false;

  if(GetCurrentState()!=DIOLINUXWIFIENUMFSMSTATE_SEARCH) return false;

  return true;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOLINUXSTREAMWIFIREMOTEENUMDEVICES::ThreadEnumDevices(void* param)
* @brief      Thread enum devices
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  param : Param pointer to use.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXSTREAMWIFIREMOTEENUMDEVICES::ThreadEnumDevices(void* param)
{
  DIOLINUXSTREAMWIFIREMOTEENUMDEVICES* enumeration = (DIOLINUXSTREAMWIFIREMOTEENUMDEVICES*)param;
  if(!enumeration) return;

  if(enumeration->GetEvent()==DIOLINUXWIFIENUMFSMEVENT_NONE)
    {
      switch(enumeration->GetCurrentState())
        {
          case DIOLINUXWIFIENUMFSMSTATE_NONE            : break;

          case DIOLINUXWIFIENUMFSMSTATE_SEARCH          : enumeration->SetEvent(DIOLINUXWIFIENUMFSMEVENT_SEARCHEND);
                                                          break;

          case DIOLINUXWIFIENUMFSMSTATE_SEARCHEND       : break;
        }
    }
   else
    {
      if(enumeration->GetEvent()<DIOLINUXWIFIENUM_LASTEVENT)
        {
          enumeration->CheckTransition();

          switch(enumeration->GetCurrentState())
            {
              case DIOLINUXWIFIENUMFSMSTATE_NONE            : break;

              case DIOLINUXWIFIENUMFSMSTATE_SEARCH          : { XSTRING iface;
                                                                bool    scanned = false;

                                                                enumeration->ResolveInterface(iface);

                                                                #ifdef LINUX_DIO_NETWORKMANAGER_ACTIVE
                                                                if(!scanned)
                                                                  {
                                                                    DIOLINUXDBUSNETMANAGER netmanager;
                                                                    if(netmanager.Ini())
                                                                      {
                                                                        if(netmanager.IsAvailable())
                                                                          {
                                                                            XVECTOR<DIOSTREAMDEVICEWIFI*> devices;
                                                                            if(netmanager.Wifi_Scan(iface.Get(), devices))
                                                                              {
                                                                                for(XDWORD c=0; c<devices.GetSize(); c++)
                                                                                  {
                                                                                    enumeration->AddDevice(devices.Get(c));
                                                                                  }

                                                                                devices.DeleteAll();
                                                                                scanned = true;
                                                                              }
                                                                             else
                                                                              {
                                                                                devices.DeleteContents();
                                                                                devices.DeleteAll();
                                                                              }
                                                                          }

                                                                        netmanager.End();
                                                                      }
                                                                  }
                                                                #endif

                                                                if(!scanned) enumeration->ScanByWPA(iface);
                                                              }
                                                              break;

              case DIOLINUXWIFIENUMFSMSTATE_SEARCHEND       : break;
           }
        }
    }
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXSTREAMWIFIREMOTEENUMDEVICES::ResolveInterface(XSTRING& netinterface)
* @brief      Resolve interface
* @ingroup    PLATFORM_LINUX
* 
* @param[out] netinterface : Netinterface value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXSTREAMWIFIREMOTEENUMDEVICES::ResolveInterface(XSTRING& netinterface)
{
  DIOSTREAMENUMDEVICES* enumdevices = NULL;

  netinterface.Empty();

  enumdevices = GEN_DIOFACTORY.CreateStreamEnumDevices(DIOSTREAMENUMTYPE_IP_LOCAL);
  if(!enumdevices) return false;

  enumdevices->Search();
  while(enumdevices->IsSearching())
    {
      GEN_XSLEEP.MilliSeconds(10);
    }

  for(int c=0; c<(int)enumdevices->GetDevices()->GetSize(); c++)
    {
      DIOSTREAMDEVICEIP* deviceIP = (DIOSTREAMDEVICEIP*)enumdevices->GetDevices()->Get(c);
      if(!deviceIP) continue;
      if(deviceIP->GetIPType() != DIOSTREAMIPDEVICE_TYPE_WIFI) continue;

      netinterface = deviceIP->GetName()->Get();
      break;
    }

  GEN_DIOFACTORY.DeleteStreamEnumDevices(enumdevices);

  return !netinterface.IsEmpty();
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXSTREAMWIFIREMOTEENUMDEVICES::ScanByWPA(XSTRING& netinterface)
* @brief      Scan by WPA
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  netinterface : Netinterface value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXSTREAMWIFIREMOTEENUMDEVICES::ScanByWPA(XSTRING& netinterface)
{
  XSTRING command;
  XSTRING output;
  XSTRING wpacli;
  XFILE*  xfile = NULL;
  int     index = 0;
  int     line  = 0;

  if(netinterface.IsEmpty()) return false;

  xfile = GEN_XFACTORY.Create_File();
  if(xfile)
    {
      if(xfile->Exist(NL("/sbin/wpa_cli")))           wpacli = NL("/sbin/wpa_cli");
       else if(xfile->Exist(NL("/usr/sbin/wpa_cli"))) wpacli = NL("/usr/sbin/wpa_cli");
       else if(xfile->Exist(NL("/usr/bin/wpa_cli")))  wpacli = NL("/usr/bin/wpa_cli");

      GEN_XFACTORY.Delete_File(xfile);
    }

  if(wpacli.IsEmpty()) wpacli = NL("/sbin/wpa_cli");

  command.Format(NL("-i %s scan"), netinterface.Get());
  {
    XBUFFER outputbuffer;
    int     returncode = 0;

    GEN_XPROCESSMANAGER.Application_Execute(wpacli.Get(), command.Get(), NULL, &outputbuffer, &returncode);
  }

  GEN_XSLEEP.Seconds(3);

  command.Format(NL("-i %s scan_results"), netinterface.Get());
  {
    XBUFFER outputbuffer;
    int     returncode = 0;

    GEN_XPROCESSMANAGER.Application_Execute(wpacli.Get(), command.Get(), NULL, &outputbuffer, &returncode);
    outputbuffer.Add((XBYTE)0x00);
    output.Set((char*)outputbuffer.Get());
  }

  line = output.Find(NL("\n"), true);
  if(line == XSTRING_NOTFOUND) return false;

  index = line + 1;

  while(index < (int)output.GetSize())
    {
      XSTRING linestr;
      int     next = output.Find(NL("\n"), true, index);

      if(next == XSTRING_NOTFOUND) next = (int)output.GetSize();

      output.Copy(index, next, linestr);
      index = next + 1;

      if(linestr.IsEmpty()) continue;

      XSTRING bssid;
      XSTRING flags;
      XSTRING ssid;
      int     rssi  = 0;
      int     tab1  = linestr.FindCharacter(_C('\t'));
      int     tab2  = (tab1 == XSTRING_NOTFOUND) ? XSTRING_NOTFOUND : linestr.FindCharacter(_C('\t'), tab1 + 1);
      int     tab3  = (tab2 == XSTRING_NOTFOUND) ? XSTRING_NOTFOUND : linestr.FindCharacter(_C('\t'), tab2 + 1);
      int     tab4  = (tab3 == XSTRING_NOTFOUND) ? XSTRING_NOTFOUND : linestr.FindCharacter(_C('\t'), tab3 + 1);

      if((tab1 == XSTRING_NOTFOUND) || (tab2 == XSTRING_NOTFOUND) || (tab3 == XSTRING_NOTFOUND)) continue;

      linestr.Copy(0, tab1, bssid);

      {
        XSTRING rssistr;
        linestr.Copy(tab2 + 1, tab3, rssistr);
        rssi = rssistr.ConvertToInt();
      }

      if(tab4 != XSTRING_NOTFOUND)
        {
          linestr.Copy(tab3 + 1, tab4, flags);
          linestr.Copy(tab4 + 1, ssid);
        }
       else
        {
          linestr.Copy(tab3 + 1, flags);
        }

      DIOSTREAMDEVICEWIFI* device = GEN_NEW DIOSTREAMDEVICEWIFI();
      if(!device) continue;

      device->SetIndex((int)devices.GetSize());
      if(ssid.IsEmpty()) device->GetName()->Set(bssid);
       else              device->GetName()->Set(ssid);
      device->GetMAC()->Set(bssid);
      device->SetTransmisionPower(rssi);
      device->SetHasSecurity((flags.Find(NL("WPA"), true) != XSTRING_NOTFOUND) || (flags.Find(NL("WEP"), true) != XSTRING_NOTFOUND) || (flags.Find(NL("RSN"), true) != XSTRING_NOTFOUND));

      AddDevice(device);
    }

  return true;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOLINUXSTREAMWIFIREMOTEENUMDEVICES::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXSTREAMWIFIREMOTEENUMDEVICES::Clean()
{
  threadenumdevices = NULL;
}



#endif
