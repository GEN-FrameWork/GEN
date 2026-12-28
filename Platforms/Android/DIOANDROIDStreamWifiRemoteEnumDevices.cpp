/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOANDROIDStreamWifiRemoteEnumDevices.cpp
* 
* @class      DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES
* @brief      ANDROID Data Input/Output Stream Wifi Remote Enum Devices class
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


#if defined(DIO_ACTIVE) && defined(DIO_STREAMTWIFI_ACTIVE)


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOANDROIDStreamWifiRemoteEnumDevices.h"

#include "XFactory.h"
#include "XVector.h"
#include "XString.h"
#include "XThreadCollected.h"
#include "XTrace.h"
#include "XSleep.h"
#include "XTimer.h"

#include "ANDROIDJNI.h"
#include "DIOANDROIDStreamWifiJNI.h"
#include "DIOStream.h"
#include "DIOStreamDeviceWifi.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"



/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

static DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES* DIOANDROIDWIFI_ACTIVESEARCH = NULL;



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/



/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOANDROIDWIFI_OnScanResultsAvailable(JNIEnv* env, jclass)
* @brief      Receives the Android WiFi scan completed callback.
* @ingroup    PLATFORM_ANDROID
*
* --------------------------------------------------------------------------------------------------------------------*/
extern "C" void DIOANDROIDWIFI_OnScanResultsAvailable(JNIEnv* env, jclass)
{
  if(!DIOANDROIDWIFI_ACTIVESEARCH) return;

  DIOANDROIDWIFI_ACTIVESEARCH->SetScanCompleted();
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES::DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES() : DIOSTREAMWIFIREMOTEENUMDEVICES() , XFSMACHINE(0)
* @brief      Constructor of class
* @ingroup    PLATFORM_ANDROID
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES::DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES() : DIOSTREAMWIFIREMOTEENUMDEVICES() , XFSMACHINE(0)
{
  Clean();

  AddState( DIOANDROIDWIFIENUMFSMSTATE_NONE               ,
            DIOANDROIDWIFIENUMFSMEVENT_SEARCH             , DIOANDROIDWIFIENUMFSMSTATE_SEARCH           ,
            DIOANDROIDWIFIENUMFSMEVENT_SEARCHEND          , DIOANDROIDWIFIENUMFSMSTATE_SEARCHEND        ,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOANDROIDWIFIENUMFSMSTATE_SEARCH             ,
            DIOANDROIDWIFIENUMFSMEVENT_SEARCHEND          , DIOANDROIDWIFIENUMFSMSTATE_SEARCHEND        ,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOANDROIDWIFIENUMFSMSTATE_SEARCHEND          ,
            DIOANDROIDWIFIENUMFSMEVENT_SEARCH             , DIOANDROIDWIFIENUMFSMSTATE_SEARCH           ,
            XFSMACHINESTATE_EVENTDEFEND);

  threadenumdevices = CREATEXTHREAD(XTHREADGROUPID_DIOSTREAMWIFI, NL("DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES::DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES"), ThreadEnumDevices, (void*)this);
  if(threadenumdevices) threadenumdevices->Ini();
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES::~DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ANDROID
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES::~DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES()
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
* @fn         bool DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES::Search()
* @brief      Search
* @ingroup    PLATFORM_ANDROID
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES::Search()
{
  if(!threadenumdevices) return false;

  DelAllDevices();

  scancompleted = false;
  DIOANDROIDWIFI_ACTIVESEARCH = this;

  SetEvent(DIOANDROIDWIFIENUMFSMEVENT_SEARCH);

  threadenumdevices->Run(true);

  return true;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES::StopSearch(bool waitend)
* @brief      Stop search
* @ingroup    PLATFORM_ANDROID
* 
* @param[in]  waitend : Waitend value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES::StopSearch(bool waitend)
{
  if(IsSearching())
    {
      SetEvent(DIOANDROIDWIFIENUMFSMEVENT_SEARCHEND);

      if(waitend)
        {
          while(GetCurrentState() != DIOANDROIDWIFIENUMFSMSTATE_SEARCHEND)
            {
              GEN_XSLEEP.MilliSeconds(10);
            }
        }
    }

  if(threadenumdevices) threadenumdevices->Run(false);

  if(DIOANDROIDWIFI_ACTIVESEARCH == this) DIOANDROIDWIFI_ACTIVESEARCH = NULL;

  return true;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES::IsSearching()
* @brief      Is searching
* @ingroup    PLATFORM_ANDROID
* 
* @return     bool : true if the condition is met; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES::IsSearching()
{
  if(!threadenumdevices)              return false;
  if(!threadenumdevices->IsRunning()) return false;

  if(GetCurrentState()!=DIOANDROIDWIFIENUMFSMSTATE_SEARCH) return false;

  return true;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES::SetScanCompleted()
* @brief      Set scan completed
* @ingroup    PLATFORM_ANDROID
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES::SetScanCompleted()
{
  scancompleted = true;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES::ThreadEnumDevices(void* param)
* @brief      Thread enum devices
* @ingroup    PLATFORM_ANDROID
* 
* @param[in]  param : Param pointer to use.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES::ThreadEnumDevices(void* param)
{
  DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES* enumeration = (DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES*)param;
  if(!enumeration) return;

  if(enumeration->GetEvent()==DIOANDROIDWIFIENUMFSMEVENT_NONE)
    {
      switch(enumeration->GetCurrentState())
        {
          case DIOANDROIDWIFIENUMFSMSTATE_NONE            : break;

          case DIOANDROIDWIFIENUMFSMSTATE_SEARCH          : enumeration->SetEvent(DIOANDROIDWIFIENUMFSMEVENT_SEARCHEND);
                                                            break;

          case DIOANDROIDWIFIENUMFSMSTATE_SEARCHEND       : break;
        }
    }
   else
    {
      if(enumeration->GetEvent()<DIOANDROIDWIFIENUM_LASTEVENT)
        {
          enumeration->CheckTransition();

          switch(enumeration->GetCurrentState())
            {
              case DIOANDROIDWIFIENUMFSMSTATE_NONE            : break;

              case DIOANDROIDWIFIENUMFSMSTATE_SEARCH          : { XTIMER* xtimer = GEN_XFACTORY.CreateTimer();

                                                                enumeration->RegisterReceiver();
                                                                enumeration->StartScan();

                                                                if(xtimer)
                                                                  {
                                                                    while((!enumeration->scancompleted) && (xtimer->GetMeasureSeconds() < 8))
                                                                      {
                                                                        GEN_XSLEEP.MilliSeconds(50);
                                                                      }

                                                                    GEN_XFACTORY.DeleteTimer(xtimer);
                                                                  }

                                                                enumeration->ReadScanResults();
                                                                enumeration->UnregisterReceiver();
                                                              }
                                                              break;

              case DIOANDROIDWIFIENUMFSMSTATE_SEARCHEND       : break;
           }
        }
    }
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES::RegisterReceiver()
* @brief      Register receiver
* @ingroup    PLATFORM_ANDROID
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES::RegisterReceiver()
{
  JNIEnv* env     = ANDROIDJNI::GetJNIEnv();
  jobject context = DIOANDROIDSTREAMWIFIJNI::GetContext();
  jclass  receiverclass;

  if(!env || !context) return false;

  receiverclass = DIOANDROIDSTREAMWIFIJNI::FindApplicationClass("com.gen.wifi.GENWifiScanReceiver");
  if(!receiverclass) return false;

  JNINativeMethod methods[1];

  methods[0].name      = (char*)"OnScanResultsAvailable";
  methods[0].signature = (char*)"()V";
  methods[0].fnPtr     = (void*)DIOANDROIDWIFI_OnScanResultsAvailable;

  if(env->RegisterNatives(receiverclass, methods, 1) != 0)
    {
      DIOANDROIDSTREAMWIFIJNI::ExceptionPending();
      env->DeleteLocalRef(receiverclass);
      return false;
    }

  jmethodID regist = env->GetStaticMethodID(receiverclass, "Register", "(Landroid/content/Context;)Lcom/gen/wifi/GENWifiScanReceiver;");
  if(!regist || DIOANDROIDSTREAMWIFIJNI::ExceptionPending())
    {
      env->DeleteLocalRef(receiverclass);
      return false;
    }

  jobject localreceiver = env->CallStaticObjectMethod(receiverclass, regist, context);
  env->DeleteLocalRef(receiverclass);

  if(DIOANDROIDSTREAMWIFIJNI::ExceptionPending() || !localreceiver) return false;

  receiver = env->NewGlobalRef(localreceiver);
  env->DeleteLocalRef(localreceiver);

  return receiver ? true : false;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES::UnregisterReceiver()
* @brief      Unregister receiver
* @ingroup    PLATFORM_ANDROID
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES::UnregisterReceiver()
{
  JNIEnv* env     = ANDROIDJNI::GetJNIEnv();
  jobject context = DIOANDROIDSTREAMWIFIJNI::GetContext();
  jclass  receiverclass;

  if(!receiver) return true;
  if(!env || !context)
    {
      DIOANDROIDSTREAMWIFIJNI::Release((jobject)receiver);
      receiver = NULL;
      return false;
    }

  receiverclass = DIOANDROIDSTREAMWIFIJNI::FindApplicationClass("com.gen.wifi.GENWifiScanReceiver");
  if(receiverclass)
    {
      jmethodID unregist = env->GetStaticMethodID(receiverclass, "Unregister", "(Landroid/content/Context;Lcom/gen/wifi/GENWifiScanReceiver;)V");
      if(unregist && !DIOANDROIDSTREAMWIFIJNI::ExceptionPending())
        {
          env->CallStaticVoidMethod(receiverclass, unregist, context, (jobject)receiver);
          DIOANDROIDSTREAMWIFIJNI::ExceptionPending();
        }

      env->DeleteLocalRef(receiverclass);
    }

  DIOANDROIDSTREAMWIFIJNI::Release((jobject)receiver);
  receiver = NULL;

  return true;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES::StartScan()
* @brief      Start scan
* @ingroup    PLATFORM_ANDROID
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES::StartScan()
{
  JNIEnv* env     = ANDROIDJNI::GetJNIEnv();
  jobject manager = DIOANDROIDSTREAMWIFIJNI::GetWifiManager();
  bool    status  = false;

  if(!env || !manager) return false;

  jclass    managerclass = env->GetObjectClass(manager);
  jmethodID startscan    = managerclass ? env->GetMethodID(managerclass, "startScan", "()Z") : NULL;

  if(startscan)
    {
      status = env->CallBooleanMethod(manager, startscan) ? true : false;
      DIOANDROIDSTREAMWIFIJNI::ExceptionPending();
    }

  if(managerclass) env->DeleteLocalRef(managerclass);

  DIOANDROIDSTREAMWIFIJNI::Release(manager);

  return status;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES::ReadScanResults()
* @brief      Read scan results
* @ingroup    PLATFORM_ANDROID
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES::ReadScanResults()
{
  JNIEnv* env     = ANDROIDJNI::GetJNIEnv();
  jobject manager = DIOANDROIDSTREAMWIFIJNI::GetWifiManager();
  bool    status  = false;

  if(!env || !manager) return false;

  jclass    managerclass = env->GetObjectClass(manager);
  jmethodID getresults   = managerclass ? env->GetMethodID(managerclass, "getScanResults", "()Ljava/util/List;") : NULL;
  jobject   list         = NULL;

  if(getresults) list = env->CallObjectMethod(manager, getresults);

  if(!DIOANDROIDSTREAMWIFIJNI::ExceptionPending() && list)
    {
      jclass    listclass = env->GetObjectClass(list);
      jmethodID size      = listclass ? env->GetMethodID(listclass, "size", "()I") : NULL;
      jmethodID get       = listclass ? env->GetMethodID(listclass, "get", "(I)Ljava/lang/Object;") : NULL;
      int       nresults  = (size && get) ? env->CallIntMethod(list, size) : 0;

      for(int c=0; c<nresults; c++)
        {
          jobject scanresult = env->CallObjectMethod(list, get, c);
          if(DIOANDROIDSTREAMWIFIJNI::ExceptionPending() || !scanresult) continue;

          jclass    resultclass = env->GetObjectClass(scanresult);
          jfieldID  ssidfield   = resultclass ? env->GetFieldID(resultclass, "SSID", "Ljava/lang/String;") : NULL;
          jfieldID  bssidfield  = resultclass ? env->GetFieldID(resultclass, "BSSID", "Ljava/lang/String;") : NULL;
          jfieldID  levelfield  = resultclass ? env->GetFieldID(resultclass, "level", "I") : NULL;
          jfieldID  capfield    = resultclass ? env->GetFieldID(resultclass, "capabilities", "Ljava/lang/String;") : NULL;

          XSTRING ssid;
          XSTRING bssid;
          XSTRING capabilities;
          int     level = 0;

          if(ssidfield)
            {
              jstring jssid = (jstring)env->GetObjectField(scanresult, ssidfield);
              DIOANDROIDSTREAMWIFIJNI::JStringToXString(jssid, ssid);
              if(jssid) env->DeleteLocalRef(jssid);
            }

          if(bssidfield)
            {
              jstring jbssid = (jstring)env->GetObjectField(scanresult, bssidfield);
              DIOANDROIDSTREAMWIFIJNI::JStringToXString(jbssid, bssid);
              if(jbssid) env->DeleteLocalRef(jbssid);
            }

          if(levelfield) level = env->GetIntField(scanresult, levelfield);

          if(capfield)
            {
              jstring jcap = (jstring)env->GetObjectField(scanresult, capfield);
              DIOANDROIDSTREAMWIFIJNI::JStringToXString(jcap, capabilities);
              if(jcap) env->DeleteLocalRef(jcap);
            }

          DIOSTREAMDEVICEWIFI* device = GEN_NEW DIOSTREAMDEVICEWIFI();
          if(device)
            {
              device->SetIndex((int)devices.GetSize());
              if(ssid.IsEmpty()) device->GetName()->Set(bssid);
               else              device->GetName()->Set(ssid);
              device->GetMAC()->Set(bssid);
              device->SetTransmisionPower(level);
              device->SetHasSecurity((capabilities.Find(NL("WPA"), true) != XSTRING_NOTFOUND) || (capabilities.Find(NL("WEP"), true) != XSTRING_NOTFOUND) || (capabilities.Find(NL("RSN"), true) != XSTRING_NOTFOUND) || (capabilities.Find(NL("SAE"), true) != XSTRING_NOTFOUND));
              AddDevice(device);
              status = true;
            }

          if(resultclass) env->DeleteLocalRef(resultclass);
          env->DeleteLocalRef(scanresult);
        }

      if(listclass) env->DeleteLocalRef(listclass);
      env->DeleteLocalRef(list);
    }

  if(managerclass) env->DeleteLocalRef(managerclass);

  DIOANDROIDSTREAMWIFIJNI::Release(manager);

  return status;
}



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_ANDROID
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOANDROIDSTREAMWIFIREMOTEENUMDEVICES::Clean()
{
  threadenumdevices = NULL;
  receiver          = NULL;
  scancompleted     = false;
}



#endif
