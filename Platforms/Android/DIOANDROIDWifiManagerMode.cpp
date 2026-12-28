/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOANDROIDWifiManagerMode.cpp
* 
* @class      DIOANDROIDWIFIMANAGERMODE
* @brief      ANDROID Data Input/Output Wifi Manager Mode class
* @ingroup    PLATFORM_ANDROID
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


#if defined(DIO_ACTIVE) && defined(DIO_WIFIMANAGERMODE_ACTIVE)


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOANDROIDWifiManagerMode.h"

#include "XFactory.h"
#include "XSleep.h"
#include "XTimer.h"
#include "XTrace.h"

#include "ANDROIDJNI.h"
#include "DIOANDROIDStreamWifiJNI.h"
#include "DIOStreamDeviceWifi.h"
#include "DIOStreamWifiRemoteEnumDevices.h"
#include "DIOFactory.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"



/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

static bool DIOANDROIDWIFI_SPECIFIERAVAILABLE = false;
static bool DIOANDROIDWIFI_SPECIFIERFINISHED  = false;



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/



/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOANDROIDWIFI_OnSpecifierAvailable(JNIEnv* env, jclass)
* @brief      Receives the Android WiFi specifier available callback.
* @ingroup    PLATFORM_ANDROID
*
* --------------------------------------------------------------------------------------------------------------------*/
extern "C" void DIOANDROIDWIFI_OnSpecifierAvailable(JNIEnv* env, jclass)
{
  DIOANDROIDWIFI_SPECIFIERAVAILABLE = true;
  DIOANDROIDWIFI_SPECIFIERFINISHED  = true;
}



/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOANDROIDWIFI_OnSpecifierUnavailable(JNIEnv* env, jclass)
* @brief      Receives the Android WiFi specifier unavailable callback.
* @ingroup    PLATFORM_ANDROID
*
* --------------------------------------------------------------------------------------------------------------------*/
extern "C" void DIOANDROIDWIFI_OnSpecifierUnavailable(JNIEnv* env, jclass)
{
  DIOANDROIDWIFI_SPECIFIERAVAILABLE = false;
  DIOANDROIDWIFI_SPECIFIERFINISHED  = true;
}



/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOANDROIDWIFI_OnSpecifierLost(JNIEnv* env, jclass)
* @brief      Receives the Android WiFi specifier lost callback.
* @ingroup    PLATFORM_ANDROID
*
* --------------------------------------------------------------------------------------------------------------------*/
extern "C" void DIOANDROIDWIFI_OnSpecifierLost(JNIEnv* env, jclass)
{
  DIOANDROIDWIFI_SPECIFIERAVAILABLE = false;
  DIOANDROIDWIFI_SPECIFIERFINISHED  = true;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOANDROIDWIFIMANAGERMODE::DIOANDROIDWIFIMANAGERMODE()
* @brief      Constructor of class
* @ingroup    PLATFORM_ANDROID
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOANDROIDWIFIMANAGERMODE::DIOANDROIDWIFIMANAGERMODE()    
{ 
  Clean();                            
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOANDROIDWIFIMANAGERMODE::~DIOANDROIDWIFIMANAGERMODE()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ANDROID
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOANDROIDWIFIMANAGERMODE::~DIOANDROIDWIFIMANAGERMODE()    
{ 
  ReleaseSpecifier();

  Clean();                            
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDWIFIMANAGERMODE::SetMode_AP(XCHAR* SSID, XCHAR* password, bool serialize)
* @brief      Set mode AP
* @ingroup    PLATFORM_ANDROID
* 
* @param[in]  SSID : SSID pointer to use.
* @param[in]  password : Password text.
* @param[in]  serialize : Serialize value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDWIFIMANAGERMODE::SetMode_AP(XCHAR* SSID, XCHAR* password, bool serialize)
{
  JNIEnv* env     = ANDROIDJNI::GetJNIEnv();
  jobject manager = DIOANDROIDSTREAMWIFIJNI::GetWifiManager();
  bool    status  = false;

  if(!env || !manager) return false;

  jclass    managerclass = env->GetObjectClass(manager);
  jmethodID starthotspot = managerclass ? env->GetMethodID(managerclass, "startLocalOnlyHotspot", "(Landroid/net/wifi/WifiManager$LocalOnlyHotspotCallback;Landroid/os/Handler;)V") : NULL;

  if(starthotspot)
    {
      env->CallVoidMethod(manager, starthotspot, NULL, NULL);
      if(!DIOANDROIDSTREAMWIFIJNI::ExceptionPending()) status = true;
    }

  if(managerclass) env->DeleteLocalRef(managerclass);

  DIOANDROIDSTREAMWIFIJNI::Release(manager);

  return status;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDWIFIMANAGERMODE::SetMode_Client(XCHAR* SSID, XCHAR* password, bool serialize)
* @brief      Set mode client
* @ingroup    PLATFORM_ANDROID
* 
* @param[in]  SSID : SSID pointer to use.
* @param[in]  password : Password text.
* @param[in]  serialize : Serialize value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDWIFIMANAGERMODE::SetMode_Client(XCHAR* SSID, XCHAR* password, bool serialize)
{
  if(!SSID) return false;

  if(DIOANDROIDSTREAMWIFIJNI::GetSDKInt() >= 29) return SetMode_ClientSpecifier(SSID, password);

  return SetMode_ClientConfiguration(SSID, password, serialize);
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDWIFIMANAGERMODE::IsDisconnected()
* @brief      Is disconnected
* @ingroup    PLATFORM_ANDROID
* 
* @return     bool : true if the condition is met; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDWIFIMANAGERMODE::IsDisconnected()
{
  return !IsConnected();
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDWIFIMANAGERMODE::Disconnect()
* @brief      Disconnect
* @ingroup    PLATFORM_ANDROID
* 
* @return     bool : true if the condition is met; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDWIFIMANAGERMODE::Disconnect()
{
  JNIEnv* env     = ANDROIDJNI::GetJNIEnv();
  jobject manager = DIOANDROIDSTREAMWIFIJNI::GetWifiManager();
  bool    status  = false;

  if(specifieractive)
    {
      ReleaseSpecifier();
      if(manager) DIOANDROIDSTREAMWIFIJNI::Release(manager);
      return true;
    }

  if(!env || !manager) return false;

  jclass    managerclass = env->GetObjectClass(manager);
  jmethodID disconnect   = managerclass ? env->GetMethodID(managerclass, "disconnect", "()Z") : NULL;

  if(disconnect)
    {
      status = env->CallBooleanMethod(manager, disconnect) ? true : false;
      DIOANDROIDSTREAMWIFIJNI::ExceptionPending();
    }

  if(managerclass) env->DeleteLocalRef(managerclass);

  DIOANDROIDSTREAMWIFIJNI::Release(manager);

  return status;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDWIFIMANAGERMODE::APList_Reload()
* @brief      AP list reload
* @ingroup    PLATFORM_ANDROID
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDWIFIMANAGERMODE::APList_Reload()
{
  DIOSTREAMENUMDEVICES* enumdevices = NULL;
  bool                  status      = false;

  nameAPs.DeleteContents();
  nameAPs.DeleteAll();

  enumdevices = GEN_DIOFACTORY.CreateStreamEnumDevices(DIOSTREAMENUMTYPE_WIFI_REMOTE);
  if(!enumdevices) return false;

  enumdevices->Search();
  while(enumdevices->IsSearching())
    {
      GEN_XSLEEP.MilliSeconds(20);
    }

  for(int c=0; c<(int)enumdevices->GetDevices()->GetSize(); c++)
    {
      DIOSTREAMDEVICEWIFI* device = (DIOSTREAMDEVICEWIFI*)enumdevices->GetDevices()->Get(c);
      if(!device) continue;

      XSTRING* name = GEN_NEW XSTRING();
      if(!name) continue;

      name->Set(device->GetName()->Get());
      nameAPs.Add(name);
      status = true;
    }

  GEN_DIOFACTORY.DeleteStreamEnumDevices(enumdevices);

  return status;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDWIFIMANAGERMODE::SetMode_ClientConfiguration(XCHAR* SSID, XCHAR* password, bool serialize)
* @brief      Set mode client configuration
* @ingroup    PLATFORM_ANDROID
* 
* @param[in]  SSID : SSID pointer to use.
* @param[in]  password : Password text.
* @param[in]  serialize : Serialize value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDWIFIMANAGERMODE::SetMode_ClientConfiguration(XCHAR* SSID, XCHAR* password, bool serialize)
{
  JNIEnv* env     = ANDROIDJNI::GetJNIEnv();
  jobject manager = DIOANDROIDSTREAMWIFIJNI::GetWifiManager();
  bool    status  = false;
  int     netid   = -1;

  if(!SSID) return false;
  if(!env || !manager) return false;

  jclass configclass = env->FindClass("android/net/wifi/WifiConfiguration");
  if(!configclass || DIOANDROIDSTREAMWIFIJNI::ExceptionPending())
    {
      DIOANDROIDSTREAMWIFIJNI::Release(manager);
      return false;
    }

  jmethodID configctor = env->GetMethodID(configclass, "<init>", "()V");
  jobject   config     = configctor ? env->NewObject(configclass, configctor) : NULL;

  if(config)
    {
      jfieldID ssidfield = env->GetFieldID(configclass, "SSID", "Ljava/lang/String;");
      jfieldID pskfield  = env->GetFieldID(configclass, "preSharedKey", "Ljava/lang/String;");
      XSTRING  ssidquoted;
      XSTRING  pskquoted;
      XSTRING  ssidstring;
      XSTRING  passwordstring;

      ssidstring     = SSID;
      passwordstring = password;

      ssidquoted.Format(NL("\"%s\""), ssidstring.Get());
      pskquoted.Format(NL("\"%s\""), passwordstring.Get());

      if(ssidfield) env->SetObjectField(config, ssidfield, DIOANDROIDSTREAMWIFIJNI::NewJString(ssidquoted));
      if(password && pskfield) env->SetObjectField(config, pskfield, DIOANDROIDSTREAMWIFIJNI::NewJString(pskquoted));

      jclass    managerclass = env->GetObjectClass(manager);
      jmethodID addnetwork   = managerclass ? env->GetMethodID(managerclass, "addNetwork", "(Landroid/net/wifi/WifiConfiguration;)I") : NULL;
      jmethodID enablenet    = managerclass ? env->GetMethodID(managerclass, "enableNetwork", "(IZ)Z") : NULL;
      jmethodID reconnect    = managerclass ? env->GetMethodID(managerclass, "reconnect", "()Z") : NULL;
      jmethodID savenet      = managerclass ? env->GetMethodID(managerclass, "saveConfiguration", "()Z") : NULL;

      if(addnetwork) netid = env->CallIntMethod(manager, addnetwork, config);
      DIOANDROIDSTREAMWIFIJNI::ExceptionPending();

      if((netid >= 0) && enablenet)
        {
          env->CallBooleanMethod(manager, enablenet, netid, JNI_TRUE);
          DIOANDROIDSTREAMWIFIJNI::ExceptionPending();
        }

      if(reconnect)
        {
          env->CallBooleanMethod(manager, reconnect);
          DIOANDROIDSTREAMWIFIJNI::ExceptionPending();
        }

      if(serialize && savenet)
        {
          env->CallBooleanMethod(manager, savenet);
          DIOANDROIDSTREAMWIFIJNI::ExceptionPending();
        }

      if(managerclass) env->DeleteLocalRef(managerclass);
      env->DeleteLocalRef(config);
    }

  env->DeleteLocalRef(configclass);
  DIOANDROIDSTREAMWIFIJNI::Release(manager);

  if(netid < 0) return false;

  XTIMER* xtimer = GEN_XFACTORY.CreateTimer();
  if(xtimer)
    {
      while(!IsConnected())
        {
          if(xtimer->GetMeasureSeconds() > 15) break;
          GEN_XSLEEP.MilliSeconds(200);
        }

      GEN_XFACTORY.DeleteTimer(xtimer);
    }

  status = IsConnected();

  return status;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDWIFIMANAGERMODE::SetMode_ClientSpecifier(XCHAR* SSID, XCHAR* password)
* @brief      Set mode client specifier
* @ingroup    PLATFORM_ANDROID
* 
* @param[in]  SSID : SSID pointer to use.
* @param[in]  password : Password text.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDWIFIMANAGERMODE::SetMode_ClientSpecifier(XCHAR* SSID, XCHAR* password)
{
  JNIEnv* env     = ANDROIDJNI::GetJNIEnv();
  jobject context = DIOANDROIDSTREAMWIFIJNI::GetContext();
  jclass  connectorclass;
  bool    status  = false;

  if(!SSID) return false;
  if(!env || !context) return false;
  if(!RegisterSpecifierNatives()) return false;

  ReleaseSpecifier();

  connectorclass = DIOANDROIDSTREAMWIFIJNI::FindApplicationClass("com.gen.wifi.GENWifiConnector");
  if(!connectorclass) return false;

  jmethodID request = env->GetStaticMethodID(connectorclass, "Request", "(Landroid/content/Context;Ljava/lang/String;Ljava/lang/String;I)Z");
  if(!request || DIOANDROIDSTREAMWIFIJNI::ExceptionPending())
    {
      env->DeleteLocalRef(connectorclass);
      return false;
    }

  XSTRING ssidstring;
  XSTRING passwordstring;
  jstring ssidjava;
  jstring passwordjava = NULL;

  ssidstring = SSID;
  ssidjava   = DIOANDROIDSTREAMWIFIJNI::NewJString(ssidstring);

  if(password)
    {
      passwordstring = password;
      passwordjava   = DIOANDROIDSTREAMWIFIJNI::NewJString(passwordstring);
    }

  DIOANDROIDWIFI_SPECIFIERAVAILABLE = false;
  DIOANDROIDWIFI_SPECIFIERFINISHED  = false;

  status = env->CallStaticBooleanMethod(connectorclass, request, context, ssidjava, passwordjava, 30000) ? true : false;
  DIOANDROIDSTREAMWIFIJNI::ExceptionPending();

  if(ssidjava) env->DeleteLocalRef(ssidjava);
  if(passwordjava) env->DeleteLocalRef(passwordjava);
  env->DeleteLocalRef(connectorclass);

  if(!status) return false;

  specifieractive = true;
  ssidclient      = SSID;

  XTIMER* xtimer = GEN_XFACTORY.CreateTimer();
  if(xtimer)
    {
      while(!DIOANDROIDWIFI_SPECIFIERFINISHED)
        {
          if(xtimer->GetMeasureSeconds() > 30) break;
          GEN_XSLEEP.MilliSeconds(200);
        }

      GEN_XFACTORY.DeleteTimer(xtimer);
    }

  specifieravailable = DIOANDROIDWIFI_SPECIFIERAVAILABLE;

  if(!specifieravailable)
    {
      ReleaseSpecifier();
      return false;
    }

  return true;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDWIFIMANAGERMODE::RegisterSpecifierNatives()
* @brief      Register specifier natives
* @ingroup    PLATFORM_ANDROID
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDWIFIMANAGERMODE::RegisterSpecifierNatives()
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();
  jclass  connectorclass;

  if(!env) return false;

  connectorclass = DIOANDROIDSTREAMWIFIJNI::FindApplicationClass("com.gen.wifi.GENWifiConnector");
  if(!connectorclass) return false;

  JNINativeMethod methods[3];

  methods[0].name      = (char*)"OnAvailable";
  methods[0].signature = (char*)"()V";
  methods[0].fnPtr     = (void*)DIOANDROIDWIFI_OnSpecifierAvailable;

  methods[1].name      = (char*)"OnUnavailable";
  methods[1].signature = (char*)"()V";
  methods[1].fnPtr     = (void*)DIOANDROIDWIFI_OnSpecifierUnavailable;

  methods[2].name      = (char*)"OnLost";
  methods[2].signature = (char*)"()V";
  methods[2].fnPtr     = (void*)DIOANDROIDWIFI_OnSpecifierLost;

  if(env->RegisterNatives(connectorclass, methods, 3) != 0)
    {
      DIOANDROIDSTREAMWIFIJNI::ExceptionPending();
      env->DeleteLocalRef(connectorclass);
      return false;
    }

  env->DeleteLocalRef(connectorclass);

  return true;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOANDROIDWIFIMANAGERMODE::ReleaseSpecifier()
* @brief      Release specifier
* @ingroup    PLATFORM_ANDROID
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOANDROIDWIFIMANAGERMODE::ReleaseSpecifier()
{
  JNIEnv* env     = ANDROIDJNI::GetJNIEnv();
  jobject context = DIOANDROIDSTREAMWIFIJNI::GetContext();
  jclass  connectorclass;

  specifieractive    = false;
  specifieravailable = false;
  ssidclient.Empty();

  DIOANDROIDWIFI_SPECIFIERAVAILABLE = false;
  DIOANDROIDWIFI_SPECIFIERFINISHED  = false;

  if(DIOANDROIDSTREAMWIFIJNI::GetSDKInt() < 29) return;
  if(!env || !context) return;

  connectorclass = DIOANDROIDSTREAMWIFIJNI::FindApplicationClass("com.gen.wifi.GENWifiConnector");
  if(!connectorclass) return;

  jmethodID release = env->GetStaticMethodID(connectorclass, "Release", "(Landroid/content/Context;)V");
  if(release && !DIOANDROIDSTREAMWIFIJNI::ExceptionPending())
    {
      env->CallStaticVoidMethod(connectorclass, release, context);
      DIOANDROIDSTREAMWIFIJNI::ExceptionPending();
    }

  env->DeleteLocalRef(connectorclass);
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDWIFIMANAGERMODE::IsConnected()
* @brief      Is connected
* @ingroup    PLATFORM_ANDROID
* 
* @return     bool : true if the condition is met; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDWIFIMANAGERMODE::IsConnected()
{
  JNIEnv* env     = NULL;
  jobject manager = NULL;
  bool    status  = false;

  if(specifieractive) return specifieravailable && DIOANDROIDWIFI_SPECIFIERAVAILABLE;

  env     = ANDROIDJNI::GetJNIEnv();
  manager = DIOANDROIDSTREAMWIFIJNI::GetWifiManager();

  if(!env || !manager) return false;

  jclass    managerclass = env->GetObjectClass(manager);
  jmethodID getinfo      = managerclass ? env->GetMethodID(managerclass, "getConnectionInfo", "()Landroid/net/wifi/WifiInfo;") : NULL;
  jobject   info         = getinfo ? env->CallObjectMethod(manager, getinfo) : NULL;

  if(!DIOANDROIDSTREAMWIFIJNI::ExceptionPending() && info)
    {
      jclass    infoclass = env->GetObjectClass(info);
      jmethodID getssid   = infoclass ? env->GetMethodID(infoclass, "getSSID", "()Ljava/lang/String;") : NULL;
      jmethodID getnetid  = infoclass ? env->GetMethodID(infoclass, "getNetworkId", "()I") : NULL;
      int       netid     = getnetid ? env->CallIntMethod(info, getnetid) : -1;
      jstring   ssid      = getssid ? (jstring)env->CallObjectMethod(info, getssid) : NULL;
      XSTRING   ssidstring;

      DIOANDROIDSTREAMWIFIJNI::JStringToXString(ssid, ssidstring);

      if((netid != -1) && !ssidstring.IsEmpty() && ssidstring.Compare(NL("<unknown ssid>"), true)) status = true;

      if(ssid) env->DeleteLocalRef(ssid);
      if(infoclass) env->DeleteLocalRef(infoclass);
      env->DeleteLocalRef(info);
    }

  if(managerclass) env->DeleteLocalRef(managerclass);

  DIOANDROIDSTREAMWIFIJNI::Release(manager);

  return status;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOANDROIDWIFIMANAGERMODE::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_ANDROID
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOANDROIDWIFIMANAGERMODE::Clean()
{
  specifieractive    = false;
  specifieravailable = false;
  ssidclient.Empty();
}



#endif
