/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOLINUXWifiManagerMode.cpp
* 
* @class      DIOLINUXWIFIMANAGERMODE
* @brief      LINUX Data Input/Output Wifi Manager Mode class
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



/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOLINUXWifiManagerMode.h"

#include "XFactory.h"
#include "XTimer.h"
#include "XTrace.h"
#include "XVector.h"
#include "XSleep.h"
#include "XString.h"
#include "XFile.h"
#include "XBuffer.h"
#include "XProcessManager.h"

#include "DIOFactory.h"
#include "DIOIP.h"
#include "DIOStreamDeviceIP.h"
#include "DIOStreamEnumDevices.h"
#include "DIOStreamDeviceWifi.h"

#ifdef LINUX_DIO_NETWORKMANAGER_ACTIVE
#include "DIOLINUXDBusNetManager.h"
#endif



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"



/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOLINUXWIFIMANAGERMODE::DIOLINUXWIFIMANAGERMODE()
* @brief      Constructor of class
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXWIFIMANAGERMODE::DIOLINUXWIFIMANAGERMODE()    
{ 
  Clean();                            
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOLINUXWIFIMANAGERMODE::~DIOLINUXWIFIMANAGERMODE()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXWIFIMANAGERMODE::~DIOLINUXWIFIMANAGERMODE()    
{ 
  Clean();                            
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXWIFIMANAGERMODE::SetMode_AP(XCHAR* SSID, XCHAR* password, bool serialize)
* @brief      Set mode AP
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  SSID : SSID pointer to use.
* @param[in]  password : Password text.
* @param[in]  serialize : Serialize value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXWIFIMANAGERMODE::SetMode_AP(XCHAR* SSID, XCHAR* password, bool serialize)
{    
  if(!ResolveInterface()) return false;

  WPA_RemoveAllNetworks();

  APList_Reload();

  return WPA_SetMode(2, SSID, password, -1, serialize);                                                                                                                      
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXWIFIMANAGERMODE::SetMode_Client(XCHAR* SSID, XCHAR* password, bool serialize)
* @brief      Set mode client
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  SSID : SSID pointer to use.
* @param[in]  password : Password text.
* @param[in]  serialize : Serialize value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXWIFIMANAGERMODE::SetMode_Client(XCHAR* SSID, XCHAR* password, bool serialize)  
{     
  bool status = false;    

  if(!ResolveInterface()) return false;

  switch(modetype)
    {
      case DIOWIFIMANAGER_MODETYPE_DEFAULT              : WPA_RemoveAllNetworks(); 
                                                          status = WPA_SetMode(0, SSID, password, -1, serialize);                                                                                                                       
                                                          break;

      case DIOWIFIMANAGER_MODETYPE_LINUX_CLIENT_NM      : status = NM_SetMode(0, SSID, password, -1, serialize);    
                                                          break;           
    }

  return status;
}    



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXWIFIMANAGERMODE::IsDisconnected()
* @brief      Is disconnected
* @ingroup    PLATFORM_LINUX
* 
* @return     bool : true if the condition is met; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXWIFIMANAGERMODE::IsDisconnected()
{
  bool status = true;    

  ResolveInterface();

  switch(modetype)
    {
      case DIOWIFIMANAGER_MODETYPE_DEFAULT              : status = WPA_IsDisconnected();    break;
      case DIOWIFIMANAGER_MODETYPE_LINUX_CLIENT_NM      : status = NM_IsDisconnected();     break;
    }

  return status;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXWIFIMANAGERMODE::Disconnect()
* @brief      Disconnect
* @ingroup    PLATFORM_LINUX
* 
* @return     bool : true if the condition is met; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXWIFIMANAGERMODE::Disconnect()
{
  bool status = false;    

  ResolveInterface();

  switch(modetype)
    {
      case DIOWIFIMANAGER_MODETYPE_DEFAULT            : status = WPA_Disconnect();    break;
      case DIOWIFIMANAGER_MODETYPE_LINUX_CLIENT_NM    : status = NM_Disconnect();     break;
    }

  return status;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXWIFIMANAGERMODE::APList_Reload()
* @brief      AP list reload
* @ingroup    PLATFORM_LINUX
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXWIFIMANAGERMODE::APList_Reload()
{
  if(!ResolveInterface()) return false;

  if(modetype == DIOWIFIMANAGER_MODETYPE_LINUX_CLIENT_NM) return NM_GetListRemoteAP(nameAPs);

  return WPA_GetListRemoteAP(nameAPs);                                                                                                                          
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXWIFIMANAGERMODE::ResolveInterface()
* @brief      Resolve interface
* @ingroup    PLATFORM_LINUX
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXWIFIMANAGERMODE::ResolveInterface()
{
  DIOSTREAMENUMDEVICES* enumdevices = NULL;

  if(!netinterface.IsEmpty()) return true;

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
* @fn         bool DIOLINUXWIFIMANAGERMODE::ResolveWPACLI(XSTRING& wpacli)
* @brief      Resolve WPACLI
* @ingroup    PLATFORM_LINUX
* 
* @param[out] wpacli : Wpacli value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXWIFIMANAGERMODE::ResolveWPACLI(XSTRING& wpacli)
{
  XFILE* xfile = GEN_XFACTORY.Create_File();

  wpacli.Empty();

  if(xfile)
    {
      if(xfile->Exist(NL("/sbin/wpa_cli")))           wpacli = NL("/sbin/wpa_cli");
       else if(xfile->Exist(NL("/usr/sbin/wpa_cli"))) wpacli = NL("/usr/sbin/wpa_cli");
       else if(xfile->Exist(NL("/usr/bin/wpa_cli")))  wpacli = NL("/usr/bin/wpa_cli");

      GEN_XFACTORY.Delete_File(xfile);
    }

  if(wpacli.IsEmpty()) wpacli = NL("/sbin/wpa_cli");

  this->wpacli = wpacli;

  return true;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXWIFIMANAGERMODE::WPA_SetMode(int mode, XCHAR* SSID, XCHAR* password, int indexnetwork, bool serialize)
* @brief      WPA set mode
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  mode : Mode value.
* @param[in]  SSID : SSID pointer to use.
* @param[in]  password : Password text.
* @param[in]  indexnetwork : Indexnetwork value.
* @param[in]  serialize : Serialize value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXWIFIMANAGERMODE::WPA_SetMode(int mode, XCHAR* SSID, XCHAR* password, int indexnetwork, bool serialize)  
{
  XSTRING   prefixcommand;
  XSTRING   command;
  XSTRING   modestr;
  XSTRING   output;
  int       indexnet;  
  bool      status;

  if(!SSID) return false;
  if(netinterface.IsEmpty()) return false;

  prefixcommand.Format(DIOLINUXWIFIMANAGERMODE_PREFIXCOMMAND, netinterface.Get());

  indexnet = indexnetwork;

  if(indexnet == -1)
    {
      command.Format(NL("%s add_network"), prefixcommand.Get());
      WPA_CLI_Command(command, output, false);

      output.DeleteCharacter(_C('\n'));
      output.DeleteCharacter(_C('\r'));

      indexnet = output.ConvertToInt();
    }

  status = WPA_SetValue(indexnet, NL("ssid"), SSID, true);
  if(!status) return false;

  if(password)
    {
      status = WPA_SetValue(indexnet, NL("psk"), password, true);
      if(!status) return false;
    }
   else
    {
      status = WPA_SetValue(indexnet, NL("key_mgmt"), NL("NONE"), false);
      if(!status) return false;
    }

  modestr.Format(NL("%d"), mode);

  status = WPA_SetValue(indexnet, NL("mode"), modestr.Get(), false);
  if(!status) return false;

  if(mode == 2)
    {
      command.Format(NL("%s ap_scan 1"), prefixcommand.Get());
      WPA_CLI_Command(command, output);
    }  

  command.Format(NL("%s enable_network %d"), prefixcommand.Get(), indexnet);
  status = WPA_CLI_Command(command, output);

  command.Format(NL("%s reconnect"), prefixcommand.Get());
  status = WPA_CLI_Command(command, output);

  if(mode == 0) status = WPA_RequestDHCP();

  if(serialize)
    {
      if(status)
        {
          command.Format(NL("%s save_config"), prefixcommand.Get());
          status = WPA_CLI_Command(command, output);

          if(status)
            {
              command.Format(NL("%s reconfigure"), prefixcommand.Get());
              status = WPA_CLI_Command(command, output);
            }
        }
    }

  return status;
}    



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXWIFIMANAGERMODE::WPA_IsDisconnected()
* @brief      WPA is disconnected
* @ingroup    PLATFORM_LINUX
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXWIFIMANAGERMODE::WPA_IsDisconnected()
{
  XSTRING   prefixcommand;
  XSTRING   command;
  XSTRING   output;

  if(netinterface.IsEmpty()) return true;

  prefixcommand.Format(DIOLINUXWIFIMANAGERMODE_PREFIXCOMMAND, netinterface.Get());

  command.Format(NL("%s status"), prefixcommand.Get());
  if(!WPA_CLI_Command(command, output, false)) return true;
  if(output.IsEmpty()) return true;

  if(output.Find(NL("wpa_state=COMPLETED"), true) != XSTRING_NOTFOUND) return false;

  return true;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXWIFIMANAGERMODE::WPA_Disconnect()
* @brief      WPA disconnect
* @ingroup    PLATFORM_LINUX
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXWIFIMANAGERMODE::WPA_Disconnect()
{
  XSTRING   prefixcommand;
  XSTRING   command;
  XSTRING   output;
  bool      status = false;    

  if(netinterface.IsEmpty()) return false;

  prefixcommand.Format(DIOLINUXWIFIMANAGERMODE_PREFIXCOMMAND, netinterface.Get());

  command.Format(NL("%s disconnect"), prefixcommand.Get());
  status =  WPA_CLI_Command(command, output);

  WPA_RemoveAllNetworks();

  return status;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXWIFIMANAGERMODE::WPA_RemoveAllNetworks()
* @brief      WPA remove all networks
* @ingroup    PLATFORM_LINUX
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXWIFIMANAGERMODE::WPA_RemoveAllNetworks()
{
  XSTRING   prefixcommand;
  XSTRING   command;
  XSTRING   output;
  bool      status = false;

  if(netinterface.IsEmpty()) return false;

  prefixcommand.Format(DIOLINUXWIFIMANAGERMODE_PREFIXCOMMAND, netinterface.Get());

  for(int c=0; c<32; c++)
    {
      command.Format(NL("%s remove_network %d"), prefixcommand.Get(), c);    
      status = WPA_CLI_Command(command, output);     
    } 

  command.Format(NL("%s save_config"), prefixcommand.Get());
  status = WPA_CLI_Command(command, output);

  return status;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXWIFIMANAGERMODE::WPA_SetValue(int indexnetwork, XCHAR* namevalue, XCHAR* value, bool isstring)
* @brief      WPA set value
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  indexnetwork : Indexnetwork value.
* @param[in]  namevalue : Namevalue pointer to use.
* @param[in]  value : Value pointer to use.
* @param[in]  isstring : Isstring value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXWIFIMANAGERMODE::WPA_SetValue(int indexnetwork, XCHAR* namevalue, XCHAR* value, bool isstring)
{
  XSTRING   prefixcommand;
  XSTRING   command;
  XSTRING   output;
  bool      status;

  prefixcommand.Format(DIOLINUXWIFIMANAGERMODE_PREFIXCOMMAND, netinterface.Get());

  if(isstring)  
    {
      command.Format(NL("%s set_network %d %s \"%s\"") , prefixcommand.Get(), indexnetwork, namevalue, value);          
    }
   else  
    {
      command.Format(NL("%s set_network %d %s %s"), prefixcommand.Get(), indexnetwork, namevalue, value);    
    }

  status = WPA_CLI_Command(command, output);

  return status;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXWIFIMANAGERMODE::WPA_SetValue(int indexnetwork, XSTRING& namevalue, XSTRING& value)
* @brief      WPA set value
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  indexnetwork : Indexnetwork value.
* @param[in]  namevalue : Namevalue value.
* @param[in]  value : Value value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXWIFIMANAGERMODE::WPA_SetValue(int indexnetwork, XSTRING& namevalue, XSTRING& value)
{
  return WPA_SetValue(indexnetwork, namevalue.Get(), value.Get());
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXWIFIMANAGERMODE::WPA_GetListRemoteAP(XVECTOR<XSTRING*>& nameAPs)
* @brief      WPA get list remote AP
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  nameAPs : Name A Ps pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXWIFIMANAGERMODE::WPA_GetListRemoteAP(XVECTOR<XSTRING*>& nameAPs)
{ 
  XSTRING   prefixcommand;
  XSTRING   command;
  XSTRING   output;
  bool      status;
  int       index;
  int       indexfr;

  nameAPs.DeleteContents();
  nameAPs.DeleteAll();

  if(netinterface.IsEmpty()) return false;

  prefixcommand.Format(DIOLINUXWIFIMANAGERMODE_PREFIXCOMMAND, netinterface.Get());

  command.Format(NL("%s scan") , prefixcommand.Get());     
  status = WPA_CLI_Command(command, output, false);
  if(!status) return false;

  GEN_XSLEEP.Seconds(3);

  command.Format(NL("%s scan_results") , prefixcommand.Get());     
  status = WPA_CLI_Command(command, output, false);
  if(!status) return false;

  indexfr = output.Find(NL("\n"), true);
  if(indexfr == XSTRING_NOTFOUND) return false;

  indexfr++;

  while(indexfr < (int)output.GetSize())
    {
      XSTRING linestr;
      int     tab4;

      index = output.Find(NL("\n"), true, indexfr);
      if(index == XSTRING_NOTFOUND) index = (int)output.GetSize();
      if(index <= indexfr) break;

      output.Copy(indexfr, index, linestr);
      indexfr = index + 1;

      tab4 = linestr.FindCharacter(_C('\t'));
      if(tab4 != XSTRING_NOTFOUND) tab4 = linestr.FindCharacter(_C('\t'), tab4 + 1);
      if(tab4 != XSTRING_NOTFOUND) tab4 = linestr.FindCharacter(_C('\t'), tab4 + 1);
      if(tab4 != XSTRING_NOTFOUND) tab4 = linestr.FindCharacter(_C('\t'), tab4 + 1);

      if(tab4 != XSTRING_NOTFOUND)
        {
          XSTRING* newstr = GEN_NEW XSTRING();
          if(newstr)
            {
              linestr.Copy(tab4 + 1, (*newstr));
              if(!newstr->IsEmpty()) nameAPs.Add(newstr);
               else                  GEN_DELETE newstr;
            }
        }

    }

  return true;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXWIFIMANAGERMODE::WPA_CLI_Command(XSTRING& command, XSTRING& output, bool needok)
* @brief      WPACLI command
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  command : Command value.
* @param[out] output : Output output.
* @param[in]  needok : Needok value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXWIFIMANAGERMODE::WPA_CLI_Command(XSTRING& command, XSTRING& output, bool needok)
{
  XBUFFER   outputbuffer;
  XSTRING   binary;
  int       returncode = 0;
  bool      status     = false;

  if(command.IsEmpty()) return false;

  output.Empty();

  ResolveWPACLI(binary);

  GEN_XPROCESSMANAGER.Application_Execute(binary.Get(), command.Get(), NULL, &outputbuffer, &returncode);

  outputbuffer.Add((XBYTE)0x00);
  output.Set((char*)outputbuffer.Get());

  if(!needok)
    {
      status = (returncode == 0) && !output.IsEmpty();
    }
   else
    {
      if(output.Find(NL("OK"), true) != XSTRING_NOTFOUND) status = true;
    }

  XTRACE_PRINTCOLOR(XTRACE_COLOR_PURPLE, NL("[WIFI manager] WPA CLI command [%s]: %s"), command.Get(), output.Get()); 

  return status;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXWIFIMANAGERMODE::WPA_RequestDHCP()
* @brief      WPA request DHCP
* @ingroup    PLATFORM_LINUX
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXWIFIMANAGERMODE::WPA_RequestDHCP()
{
  XSTRING param;
  XSTRING output;
  XBUFFER outputbuffer;
  XFILE*  xfile      = NULL;
  XSTRING dhcpbinary;
  int     returncode = 0;
  bool    status     = false;

  if(netinterface.IsEmpty()) return false;

  xfile = GEN_XFACTORY.Create_File();
  if(xfile)
    {
      if(xfile->Exist(NL("/sbin/dhcpcd")))           dhcpbinary = NL("/sbin/dhcpcd");
       else if(xfile->Exist(NL("/usr/sbin/dhcpcd"))) dhcpbinary = NL("/usr/sbin/dhcpcd");
       else if(xfile->Exist(NL("/sbin/dhclient")))   dhcpbinary = NL("/sbin/dhclient");

      GEN_XFACTORY.Delete_File(xfile);
    }

  if(dhcpbinary.IsEmpty()) return CheckNetInterface((DIOIP*)NULL);

  if(dhcpbinary.Find(NL("dhclient"), true) != XSTRING_NOTFOUND) param.Format(NL("%s"), netinterface.Get());
   else                                                         param.Format(NL("-4 -t 15 %s"), netinterface.Get());

  GEN_XPROCESSMANAGER.Application_Execute(dhcpbinary.Get(), param.Get(), NULL, &outputbuffer, &returncode);

  outputbuffer.Add((XBYTE)0x00);
  output.Set((char*)outputbuffer.Get());

  if(output.Find(NL("rebinding lease"), true) != XSTRING_NOTFOUND) status = true;
  if(output.Find(NL("leased"), true) != XSTRING_NOTFOUND)          status = true;
  if(CheckNetInterface((DIOIP*)NULL))                              status = true;

  return status;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXWIFIMANAGERMODE::NM_SetMode(int mode, XCHAR* SSID, XCHAR* password, int indexnetwork, bool serialize)
* @brief      NM set mode
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  mode : Mode value.
* @param[in]  SSID : SSID pointer to use.
* @param[in]  password : Password text.
* @param[in]  indexnetwork : Indexnetwork value.
* @param[in]  serialize : Serialize value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXWIFIMANAGERMODE::NM_SetMode(int mode, XCHAR* SSID, XCHAR* password, int indexnetwork, bool serialize)
{
  bool status = false;

  #ifdef LINUX_DIO_NETWORKMANAGER_ACTIVE
  DIOLINUXDBUSNETMANAGER netmanager;

  if(!SSID) return false;
  if(!netmanager.Ini()) return false;

  status = netmanager.Wifi_Connect(netinterface.Get(), SSID, password, serialize);

  lastSSID.Empty();
  if(status) lastSSID = SSID;

  netmanager.End();
  #endif

  return status;
} 



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXWIFIMANAGERMODE::NM_IsDisconnected()
* @brief      NM is disconnected
* @ingroup    PLATFORM_LINUX
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXWIFIMANAGERMODE::NM_IsDisconnected()
{
  bool status = true;

  #ifdef LINUX_DIO_NETWORKMANAGER_ACTIVE
  DIOLINUXDBUSNETMANAGER netmanager;

  if(!netmanager.Ini()) return true;

  status = netmanager.Wifi_IsDisconnected(netinterface.IsEmpty() ? NULL : netinterface.Get());

  netmanager.End();
  #endif

  return status;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXWIFIMANAGERMODE::NM_Disconnect()
* @brief      NM disconnect
* @ingroup    PLATFORM_LINUX
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXWIFIMANAGERMODE::NM_Disconnect()
{
  bool status = false;

  #ifdef LINUX_DIO_NETWORKMANAGER_ACTIVE
  DIOLINUXDBUSNETMANAGER netmanager;

  if(!netmanager.Ini()) return false;

  status = netmanager.Wifi_Disconnect(netinterface.IsEmpty() ? NULL : netinterface.Get());
  if(status) lastSSID.Empty();

  netmanager.End();
  #endif

  return status;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXWIFIMANAGERMODE::NM_GetListRemoteAP(XVECTOR<XSTRING*>& nameAPs)
* @brief      NM get list remote AP
* @ingroup    PLATFORM_LINUX
* 
* @param[out] nameAPs : Name A Ps pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXWIFIMANAGERMODE::NM_GetListRemoteAP(XVECTOR<XSTRING*>& nameAPs)
{
  bool status = false;

  nameAPs.DeleteContents();
  nameAPs.DeleteAll();

  #ifdef LINUX_DIO_NETWORKMANAGER_ACTIVE
  DIOLINUXDBUSNETMANAGER         netmanager;
  XVECTOR<DIOSTREAMDEVICEWIFI*>  devices;

  if(!netmanager.Ini()) return false;

  status = netmanager.Wifi_Scan(netinterface.IsEmpty() ? NULL : netinterface.Get(), devices);
  if(status)
    {
      for(XDWORD c=0; c<devices.GetSize(); c++)
        {
          XSTRING* name = GEN_NEW XSTRING();
          if(!name) continue;

          name->Set(devices.Get(c)->GetName()->Get());
          nameAPs.Add(name);
        }
    }

  devices.DeleteContents();
  devices.DeleteAll();

  netmanager.End();
  #endif

  return status;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOLINUXWIFIMANAGERMODE::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXWIFIMANAGERMODE::Clean()
{
  prefixcommand.Empty();
  lastSSID.Empty();
  wpacli.Empty();
}
