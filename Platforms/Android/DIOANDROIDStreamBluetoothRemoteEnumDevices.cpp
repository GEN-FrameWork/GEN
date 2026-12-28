/**-------------------------------------------------------------------------------------------------------------------
*
* @file       DIOANDROIDStreamBluetoothRemoteEnumDevices.cpp
*
* @class      DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES
* @brief      ANDROID Data Input/Output Bluetooth Remote Enum Devices class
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


#if defined(DIO_ACTIVE) && defined(DIO_STREAMBLUETOOTH_ACTIVE)


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOANDROIDStreamBluetoothRemoteEnumDevices.h"

#include "XFactory.h"
#include "XSleep.h"
#include "XThreadCollected.h"

#include "ANDROIDJNI.h"
#include "DIOANDROIDStreamBluetoothJNI.h"
#include "DIOStreamDeviceBluetooth.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

static DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES* DIOANDROIDBT_ACTIVESEARCH = NULL;


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOANDROIDBT_OnDeviceFound(JNIEnv* env, jclass, jstring address, jstring name, jint rssi)
* @brief      Receives one classic Bluetooth device from the Android discovery callback.
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  env : JNI environment pointer to use.
* @param[in]  address : Device address Java string.
* @param[in]  name : Device name Java string.
* @param[in]  rssi : Signal strength value.
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
extern "C" void DIOANDROIDBT_OnDeviceFound(JNIEnv* env, jclass, jstring address, jstring name, jint rssi)
{
  if(!DIOANDROIDBT_ACTIVESEARCH) return;

  XSTRING mac;
  XSTRING devicename;

  DIOANDROIDSTREAMBLUETOOTHJNI::JStringToXString(address, mac);
  DIOANDROIDSTREAMBLUETOOTHJNI::JStringToXString(name, devicename);

  DIOANDROIDBT_ACTIVESEARCH->AddFoundDevice(mac, devicename, (int)rssi);

  (void)env;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOANDROIDBT_OnDiscoveryFinished(JNIEnv* env, jclass)
* @brief      Marks the classic Bluetooth discovery as finished.
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  env : JNI environment pointer to use.
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
extern "C" void DIOANDROIDBT_OnDiscoveryFinished(JNIEnv* env, jclass)
{
  if(DIOANDROIDBT_ACTIVESEARCH) DIOANDROIDBT_ACTIVESEARCH->SetDiscoveryFinished(true);

  (void)env;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES() : DIOSTREAMBLUETOOTHREMOTEENUMDEVICES()
* @brief      Constructor of class
* @ingroup    PLATFORM_ANDROID
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES() : DIOSTREAMBLUETOOTHREMOTEENUMDEVICES()
{
  Clean();

  xmutexdevices = GEN_XFACTORY.Create_Mutex();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::~DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ANDROID
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::~DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES()
{
  StopSearch(true);

  if(xmutexdevices)
    {
      GEN_XFACTORY.Delete_Mutex(xmutexdevices);
      xmutexdevices = NULL;
    }

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::Search()
* @brief      Search
* @ingroup    PLATFORM_ANDROID
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::Search()
{
  if(threadenumdevices) return false;

  DelAllDevices();

  if(!DIOANDROIDSTREAMBLUETOOTHJNI::IsReady()) return false;

  javaadapter = DIOANDROIDSTREAMBLUETOOTHJNI::GetAdapter();
  if(!javaadapter) return false;

  JNIEnv* env = ANDROIDJNI::GetJNIEnv();
  if(!env)
    {
      StopSearch(false);
      return false;
    }

  jclass    adapterclass = env->GetObjectClass((jobject)javaadapter);
  jmethodID isenabled    = adapterclass ? env->GetMethodID(adapterclass, "isEnabled", "()Z") : NULL;
  jboolean  enabled      = JNI_FALSE;

  if(isenabled) enabled = env->CallBooleanMethod((jobject)javaadapter, isenabled);

  if(adapterclass) env->DeleteLocalRef(adapterclass);

  if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending() || !enabled)
    {
      StopSearch(false);
      return false;
    }

  if(!RegisterReceiver())
    {
      StopSearch(false);
      return false;
    }

  DIOANDROIDBT_ACTIVESEARCH = this;
  discoveryfinished         = false;

  AddBondedDevices();

  if(!StartDiscovery())
    {
      StopSearch(false);
      return false;
    }

  threadenumdevices = CREATEXTHREAD(XTHREADGROUPID_DIOSTREAMBLUETOOTH, NL("DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::Search"), ThreadEnumDevices, (void*)this);
  if(!threadenumdevices)
    {
      StopSearch(false);
      return false;
    }

  if(!threadenumdevices->Ini())
    {
      StopSearch(false);
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::StopSearch(bool waitend)
* @brief      Stop search
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  waitend : Waitend value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::StopSearch(bool waitend)
{
  CancelDiscovery();
  UnregisterReceiver();

  if(threadenumdevices)
    {
      threadenumdevices->End();
      DELETEXTHREAD(XTHREADGROUPID_DIOSTREAMBLUETOOTH, threadenumdevices);
      threadenumdevices = NULL;
    }

  if(DIOANDROIDBT_ACTIVESEARCH == this) DIOANDROIDBT_ACTIVESEARCH = NULL;

  if(javaadapter)
    {
      DIOANDROIDSTREAMBLUETOOTHJNI::Release((jobject)javaadapter);
      javaadapter = NULL;
    }

  discoveryfinished = false;

  (void)waitend;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::IsSearching()
* @brief      Is searching
* @ingroup    PLATFORM_ANDROID
*
* @return     bool : true if the condition is met; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::IsSearching()
{
  if(!threadenumdevices) return false;
  if(!threadenumdevices->IsRunning()) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::AddFoundDevice(XSTRING& mac, XSTRING& name, int rssi)
* @brief      Add found device
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  mac : Mac address.
* @param[in]  name : Device name.
* @param[in]  rssi : RSSI value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::AddFoundDevice(XSTRING& mac, XSTRING& name, int rssi)
{
  if(mac.IsEmpty()) return;

  if(xmutexdevices) xmutexdevices->Lock();

  if(!DeviceExists(mac))
    {
      DIOSTREAMDEVICEBLUETOOTH* device = GEN_NEW DIOSTREAMDEVICEBLUETOOTH();
      if(device)
        {
          device->SetIndex((int)devices.GetSize());
          device->GetName()->Set(name);
          device->GetMAC()->Set(mac);
          device->SetRSSI(rssi);
          device->SetIsVisible(true);
          devices.Add(device);
        }
    }

  if(xmutexdevices) xmutexdevices->UnLock();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::SetDiscoveryFinished(bool finished)
* @brief      Set discovery finished
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  finished : Finished value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::SetDiscoveryFinished(bool finished)
{
  discoveryfinished = finished;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::RegisterReceiver()
* @brief      Register receiver
* @ingroup    PLATFORM_ANDROID
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::RegisterReceiver()
{
  JNIEnv* env     = ANDROIDJNI::GetJNIEnv();
  jobject context = DIOANDROIDSTREAMBLUETOOTHJNI::GetContext();
  jclass  receiverclass;

  if(!env || !context) return false;

  receiverclass = DIOANDROIDSTREAMBLUETOOTHJNI::FindApplicationClass("com.gen.bluetooth.GENBluetoothDiscoveryReceiver");
  if(!receiverclass) return false;

  JNINativeMethod methods[2];

  methods[0].name      = (char*)"OnDeviceFound";
  methods[0].signature = (char*)"(Ljava/lang/String;Ljava/lang/String;I)V";
  methods[0].fnPtr     = (void*)DIOANDROIDBT_OnDeviceFound;

  methods[1].name      = (char*)"OnDiscoveryFinished";
  methods[1].signature = (char*)"()V";
  methods[1].fnPtr     = (void*)DIOANDROIDBT_OnDiscoveryFinished;

  if(env->RegisterNatives(receiverclass, methods, 2) != 0)
    {
      DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending();
      env->DeleteLocalRef(receiverclass);
      return false;
    }

  jmethodID regist = env->GetStaticMethodID(receiverclass, "Register", "(Landroid/content/Context;)Lcom/gen/bluetooth/GENBluetoothDiscoveryReceiver;");
  if(!regist || DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending())
    {
      env->DeleteLocalRef(receiverclass);
      return false;
    }

  jobject localreceiver = env->CallStaticObjectMethod(receiverclass, regist, context);
  env->DeleteLocalRef(receiverclass);

  if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending() || !localreceiver) return false;

  javareceiver = env->NewGlobalRef(localreceiver);
  env->DeleteLocalRef(localreceiver);

  return javareceiver ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::UnregisterReceiver()
* @brief      Unregister receiver
* @ingroup    PLATFORM_ANDROID
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::UnregisterReceiver()
{
  JNIEnv* env     = ANDROIDJNI::GetJNIEnv();
  jobject context = DIOANDROIDSTREAMBLUETOOTHJNI::GetContext();

  if(!javareceiver) return;

  if(env && context)
    {
      jclass receiverclass = DIOANDROIDSTREAMBLUETOOTHJNI::FindApplicationClass("com.gen.bluetooth.GENBluetoothDiscoveryReceiver");
      if(receiverclass)
        {
          jmethodID unregist = env->GetStaticMethodID(receiverclass, "Unregister", "(Landroid/content/Context;Lcom/gen/bluetooth/GENBluetoothDiscoveryReceiver;)V");
          if(unregist) env->CallStaticVoidMethod(receiverclass, unregist, context, (jobject)javareceiver);
          DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending();
          env->DeleteLocalRef(receiverclass);
        }
    }

  DIOANDROIDSTREAMBLUETOOTHJNI::Release((jobject)javareceiver);
  javareceiver = NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::AddBondedDevices()
* @brief      Add bonded devices
* @ingroup    PLATFORM_ANDROID
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::AddBondedDevices()
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();
  if(!env || !javaadapter) return false;

  jclass    adapterclass = env->GetObjectClass((jobject)javaadapter);
  jmethodID getbonded    = adapterclass ? env->GetMethodID(adapterclass, "getBondedDevices", "()Ljava/util/Set;") : NULL;
  if(!getbonded)
    {
      if(adapterclass) env->DeleteLocalRef(adapterclass);
      return false;
    }

  jobject set = env->CallObjectMethod((jobject)javaadapter, getbonded);
  if(adapterclass) env->DeleteLocalRef(adapterclass);

  if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending() || !set) return false;

  jclass    setclass  = env->FindClass("java/util/Set");
  jmethodID iterator  = setclass ? env->GetMethodID(setclass, "iterator", "()Ljava/util/Iterator;") : NULL;
  jobject   it        = iterator ? env->CallObjectMethod(set, iterator) : NULL;

  if(setclass) env->DeleteLocalRef(setclass);
  env->DeleteLocalRef(set);

  if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending() || !it) return false;

  jclass    itclass = env->FindClass("java/util/Iterator");
  jmethodID hasnext = itclass ? env->GetMethodID(itclass, "hasNext", "()Z") : NULL;
  jmethodID next    = itclass ? env->GetMethodID(itclass, "next", "()Ljava/lang/Object;") : NULL;

  while(hasnext && next && env->CallBooleanMethod(it, hasnext))
    {
      jobject device = env->CallObjectMethod(it, next);
      if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending() || !device) break;

      jclass    deviceclass = env->GetObjectClass(device);
      jmethodID getname     = deviceclass ? env->GetMethodID(deviceclass, "getName", "()Ljava/lang/String;") : NULL;
      jmethodID getaddress  = deviceclass ? env->GetMethodID(deviceclass, "getAddress", "()Ljava/lang/String;") : NULL;
      jstring   jname       = getname ? (jstring)env->CallObjectMethod(device, getname) : NULL;
      jstring   jaddress    = getaddress ? (jstring)env->CallObjectMethod(device, getaddress) : NULL;
      XSTRING   name;
      XSTRING   mac;

      DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending();
      DIOANDROIDSTREAMBLUETOOTHJNI::JStringToXString(jaddress, mac);
      DIOANDROIDSTREAMBLUETOOTHJNI::JStringToXString(jname, name);
      AddFoundDevice(mac, name, 0);

      if(jname)        env->DeleteLocalRef(jname);
      if(jaddress)     env->DeleteLocalRef(jaddress);
      if(deviceclass)  env->DeleteLocalRef(deviceclass);
      env->DeleteLocalRef(device);
    }

  if(itclass) env->DeleteLocalRef(itclass);
  env->DeleteLocalRef(it);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::StartDiscovery()
* @brief      Start discovery
* @ingroup    PLATFORM_ANDROID
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::StartDiscovery()
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();
  if(!env || !javaadapter) return false;

  jclass    adapterclass = env->GetObjectClass((jobject)javaadapter);
  jmethodID startdisc    = adapterclass ? env->GetMethodID(adapterclass, "startDiscovery", "()Z") : NULL;
  jboolean  started      = JNI_FALSE;

  if(startdisc) started = env->CallBooleanMethod((jobject)javaadapter, startdisc);
  if(adapterclass) env->DeleteLocalRef(adapterclass);

  if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending()) return false;

  return started ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::CancelDiscovery()
* @brief      Cancel discovery
* @ingroup    PLATFORM_ANDROID
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::CancelDiscovery()
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();
  if(!env || !javaadapter) return;

  jclass    adapterclass = env->GetObjectClass((jobject)javaadapter);
  jmethodID canceldisc   = adapterclass ? env->GetMethodID(adapterclass, "cancelDiscovery", "()Z") : NULL;

  if(canceldisc) env->CallBooleanMethod((jobject)javaadapter, canceldisc);
  DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending();

  if(adapterclass) env->DeleteLocalRef(adapterclass);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::DeviceExists(XSTRING& mac)
* @brief      Device exists
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  mac : Mac address.
*
* @return     bool : true if the condition is met; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::DeviceExists(XSTRING& mac)
{
  for(XDWORD c=0; c<devices.GetSize(); c++)
    {
      DIOSTREAMDEVICEBLUETOOTH* device = (DIOSTREAMDEVICEBLUETOOTH*)devices.Get(c);
      if(!device) continue;

      XSTRING current;
      device->GetMAC()->GetXString(current);
      if(!current.Compare(mac, true)) return true;
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::ThreadEnumDevices(void* param)
* @brief      Thread enum devices
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  param : Param pointer to use.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::ThreadEnumDevices(void* param)
{
  DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES* remotedevices = (DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES*)param;
  if(!remotedevices) return;

  if(remotedevices->discoveryfinished)
    {
      remotedevices->discoveryfinished = false;
      if(!remotedevices->StartDiscovery()) remotedevices->discoveryfinished = true;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_ANDROID
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOANDROIDSTREAMBLUETOOTHREMOTEENUMDEVICES::Clean()
{
  threadenumdevices = NULL;
  xmutexdevices     = NULL;
  javaadapter       = NULL;
  javareceiver      = NULL;
  discoveryfinished = false;
}


#endif
