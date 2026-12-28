/**-------------------------------------------------------------------------------------------------------------------
*
* @file       DIOANDROIDStreamBluetoothLERemoteEnumDevices.cpp
*
* @class      DIOANDROIDSTREAMBLUETOOTHLEREMOTEENUMDEVICES
* @brief      ANDROID Data Input/Output Bluetooth LE REMOTE Enum Devices class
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


#if defined(DIO_ACTIVE) && defined(DIO_STREAMBLUETOOTHLE_ACTIVE)


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOANDROIDStreamBluetoothLERemoteEnumDevices.h"

#include "XFactory.h"
#include "XSleep.h"
#include "XVector.h"
#include "XString.h"
#include "XBuffer.h"

#include "ANDROIDJNI.h"
#include "DIOANDROIDStreamBluetoothJNI.h"
#include "DIOStreamDeviceBluetoothLE.h"
#include "DIOStreamBluetoothLERemoteEnumDevices_XEvent.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

static DIOANDROIDSTREAMBLUETOOTHLEREMOTEENUMDEVICES* DIOANDROIDBTLE_ACTIVESEARCH = NULL;


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOANDROIDBTLE_OnScanResult(JNIEnv* env, jobject, jstring address, jstring name, jint rssi, jbyteArray record)
* @brief      Receives one Bluetooth LE scan result from the Android scanner callback.
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  env : JNI environment pointer to use.
* @param[in]  address : Device address Java string.
* @param[in]  name : Device name Java string.
* @param[in]  rssi : Signal strength value.
* @param[in]  record : Advertising record Java array.
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
extern "C" void DIOANDROIDBTLE_OnScanResult(JNIEnv* env, jobject, jstring address, jstring name, jint rssi, jbyteArray record)
{
  if(!DIOANDROIDBTLE_ACTIVESEARCH) return;
  if(!DIOANDROIDBTLE_ACTIVESEARCH->IsSearching()) return;

  XSTRING mac;
  XSTRING devicename;
  XBUFFER advertising;

  DIOANDROIDSTREAMBLUETOOTHJNI::JStringToXString(address, mac);
  DIOANDROIDSTREAMBLUETOOTHJNI::JStringToXString(name, devicename);

  if(env && record)
    {
      jsize  size  = env->GetArrayLength(record);
      jbyte* bytes = env->GetByteArrayElements(record, NULL);

      if(bytes && (size > 0)) advertising.Add((XBYTE*)bytes, (XDWORD)size);
      if(bytes) env->ReleaseByteArrayElements(record, bytes, JNI_ABORT);
    }

  DIOANDROIDBTLE_ACTIVESEARCH->AddOrUpdateDevice(mac.Get(), devicename.Get(), (int)rssi, &advertising);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOANDROIDSTREAMBLUETOOTHLEREMOTEENUMDEVICES::DIOANDROIDSTREAMBLUETOOTHLEREMOTEENUMDEVICES() : DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES()
* @brief      Constructor of class
* @ingroup    PLATFORM_ANDROID
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOANDROIDSTREAMBLUETOOTHLEREMOTEENUMDEVICES::DIOANDROIDSTREAMBLUETOOTHLEREMOTEENUMDEVICES() : DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES()
{
  Clean();

  RegisterEvent(DIOSTREAMBLUETOOTH_XEVENT_TYPE_ENUMREMOTEBLUETOOTHLE_DEVICEFOUND);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOANDROIDSTREAMBLUETOOTHLEREMOTEENUMDEVICES::~DIOANDROIDSTREAMBLUETOOTHLEREMOTEENUMDEVICES()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ANDROID
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOANDROIDSTREAMBLUETOOTHLEREMOTEENUMDEVICES::~DIOANDROIDSTREAMBLUETOOTHLEREMOTEENUMDEVICES()
{
  DeRegisterEvent(DIOSTREAMBLUETOOTH_XEVENT_TYPE_ENUMREMOTEBLUETOOTHLE_DEVICEFOUND);

  StopSearch(false);

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTHLEREMOTEENUMDEVICES::AddOrUpdateDevice(XCHAR* address, XCHAR* name, int rssi, XBUFFER* advertising)
* @brief      Add or update device
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  address : Address pointer to use.
* @param[in]  name : Name pointer to use.
* @param[in]  rssi : RSSI value.
* @param[in]  advertising : Advertising pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTHLEREMOTEENUMDEVICES::AddOrUpdateDevice(XCHAR* address, XCHAR* name, int rssi, XBUFFER* advertising)
{
  DIOSTREAMDEVICEBLUETOOTHLE* device      = NULL;
  bool                        isnewdevice = false;
  XDWORD                      searchmode  = GetSearchMode();

  if(!address) return false;

  if(searchmode == DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES_SEARCHMODE_NONE)
    {
      searchmode = DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES_SEARCHMODE_ADDLIST;
    }

  if(xmutexdevices) xmutexdevices->Lock();

  if(searchmode & DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES_SEARCHMODE_ADDLIST)
    {
      device = (DIOSTREAMDEVICEBLUETOOTHLE*)GetDeviceByMAC(address);
      if(!device)
        {
          device = GEN_NEW DIOSTREAMDEVICEBLUETOOTHLE();
          isnewdevice = true;
        }

      if(device)
        {
          XSTRING macstring;
          macstring = address;
          device->GetMAC()->Set(macstring);
          device->SetRSSI(rssi);
          if(name && name[0]) device->GetName()->Set(name);
          if(advertising)
            {
              device->GetAdvertisingData()->Delete();
              device->GetAdvertisingData()->Add((*advertising));
            }

          device->GetLastScanTimer()->Reset();
          device->SetIsReadLastScan(false);

          if(isnewdevice) GetDevices()->Add(device);
        }
    }

  if(xmutexdevices) xmutexdevices->UnLock();

  if(searchmode & DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES_SEARCHMODE_EVENT)
    {
      DIOSTREAMDEVICEBLUETOOTHLE* device_event = GEN_NEW DIOSTREAMDEVICEBLUETOOTHLE();
      if(device_event)
        {
          XSTRING macstringevent;
          macstringevent = address;
          device_event->GetMAC()->Set(macstringevent);
          device_event->SetRSSI(rssi);
          if(name && name[0]) device_event->GetName()->Set(name);
          if(advertising) device_event->GetAdvertisingData()->Add((*advertising));

          if(xmutexdevicesevent)
            {
              xmutexdevicesevent->Lock();
              devicesevent.Add(device_event);
              xmutexdevicesevent->UnLock();
            }
           else GEN_DELETE device_event;
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTHLEREMOTEENUMDEVICES::Search()
* @brief      Search
* @ingroup    PLATFORM_ANDROID
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTHLEREMOTEENUMDEVICES::Search()
{
  if(issearching) return false;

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

  xmutexdevices = GEN_XFACTORY.Create_Mutex();
  if(!xmutexdevices)
    {
      StopSearch(false);
      return false;
    }

  xmutexdevicesevent = GEN_XFACTORY.Create_Mutex();
  if(!xmutexdevicesevent)
    {
      StopSearch(false);
      return false;
    }

  issearching = true;
  DIOANDROIDBTLE_ACTIVESEARCH = this;

  if(!StartScan())
    {
      StopSearch(false);
      return false;
    }

  if(GetSearchMode() & DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES_SEARCHMODE_EVENT)
    {
      threadenumdevicesevent = CREATEXTHREAD(XTHREADGROUPID_DIOSTREAMBLUETOOTH, NL("DIOANDROIDSTREAMBLUETOOTHLEREMOTEENUMDEVICES::SearchEvent"), ThreadEnumDevicesEvent, (void*)this);
      if(!threadenumdevicesevent)
        {
          StopSearch(false);
          return false;
        }

      if(!threadenumdevicesevent->Ini())
        {
          StopSearch(false);
          return false;
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTHLEREMOTEENUMDEVICES::StopSearch(bool waitend)
* @brief      Stop search
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  waitend : Waitend value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTHLEREMOTEENUMDEVICES::StopSearch(bool waitend)
{
  issearching = false;

  if(DIOANDROIDBTLE_ACTIVESEARCH == this) DIOANDROIDBTLE_ACTIVESEARCH = NULL;

  if(threadenumdevicesevent)
    {
      threadenumdevicesevent->End();
      DELETEXTHREAD(XTHREADGROUPID_DIOSTREAMBLUETOOTH, threadenumdevicesevent);
      threadenumdevicesevent = NULL;
    }

  StopScan();

  if(javaadapter)
    {
      DIOANDROIDSTREAMBLUETOOTHJNI::Release((jobject)javaadapter);
      javaadapter = NULL;
    }

  if(xmutexdevicesevent)
    {
      xmutexdevicesevent->Lock();
      devicesevent.DeleteContents();
      devicesevent.DeleteAll();
      xmutexdevicesevent->UnLock();

      GEN_XFACTORY.Delete_Mutex(xmutexdevicesevent);
      xmutexdevicesevent = NULL;
    }

  if(xmutexdevices)
    {
      GEN_XFACTORY.Delete_Mutex(xmutexdevices);
      xmutexdevices = NULL;
    }

  (void)waitend;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTHLEREMOTEENUMDEVICES::IsSearching()
* @brief      Is searching
* @ingroup    PLATFORM_ANDROID
*
* @return     bool : true if the condition is met; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTHLEREMOTEENUMDEVICES::IsSearching()
{
  return issearching;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTHLEREMOTEENUMDEVICES::StartScan()
* @brief      Start scan
* @ingroup    PLATFORM_ANDROID
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTHLEREMOTEENUMDEVICES::StartScan()
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();
  if(!env || !javaadapter) return false;

  jclass    adapterclass = env->GetObjectClass((jobject)javaadapter);
  jmethodID getscanner   = adapterclass ? env->GetMethodID(adapterclass, "getBluetoothLeScanner", "()Landroid/bluetooth/le/BluetoothLeScanner;") : NULL;
  jobject   localscanner = getscanner ? env->CallObjectMethod((jobject)javaadapter, getscanner) : NULL;

  if(adapterclass) env->DeleteLocalRef(adapterclass);

  if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending() || !localscanner) return false;

  javascanner = env->NewGlobalRef(localscanner);
  env->DeleteLocalRef(localscanner);

  if(!javascanner) return false;

  jclass callbackclass = DIOANDROIDSTREAMBLUETOOTHJNI::FindApplicationClass("com.gen.bluetooth.GENBluetoothLEScanCallback");
  if(!callbackclass) return false;

  JNINativeMethod methods[1];

  methods[0].name      = (char*)"OnScanResult";
  methods[0].signature = (char*)"(Ljava/lang/String;Ljava/lang/String;I[B)V";
  methods[0].fnPtr     = (void*)DIOANDROIDBTLE_OnScanResult;

  if(env->RegisterNatives(callbackclass, methods, 1) != 0)
    {
      DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending();
      env->DeleteLocalRef(callbackclass);
      return false;
    }

  jmethodID constructor = env->GetMethodID(callbackclass, "<init>", "()V");
  if(!constructor || DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending())
    {
      env->DeleteLocalRef(callbackclass);
      return false;
    }

  jobject localcallback = env->NewObject(callbackclass, constructor);
  env->DeleteLocalRef(callbackclass);

  if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending() || !localcallback) return false;

  javacallback = env->NewGlobalRef(localcallback);
  env->DeleteLocalRef(localcallback);

  if(!javacallback) return false;

  jclass    scannerclass = env->GetObjectClass((jobject)javascanner);
  jmethodID startscan    = scannerclass ? env->GetMethodID(scannerclass, "startScan", "(Landroid/bluetooth/le/ScanCallback;)V") : NULL;

  if(startscan) env->CallVoidMethod((jobject)javascanner, startscan, (jobject)javacallback);
  if(scannerclass) env->DeleteLocalRef(scannerclass);

  if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending() || !startscan) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOANDROIDSTREAMBLUETOOTHLEREMOTEENUMDEVICES::StopScan()
* @brief      Stop scan
* @ingroup    PLATFORM_ANDROID
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOANDROIDSTREAMBLUETOOTHLEREMOTEENUMDEVICES::StopScan()
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();

  if(env && javascanner && javacallback)
    {
      jclass    scannerclass = env->GetObjectClass((jobject)javascanner);
      jmethodID stopscan     = scannerclass ? env->GetMethodID(scannerclass, "stopScan", "(Landroid/bluetooth/le/ScanCallback;)V") : NULL;

      if(stopscan) env->CallVoidMethod((jobject)javascanner, stopscan, (jobject)javacallback);
      DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending();

      if(scannerclass) env->DeleteLocalRef(scannerclass);
    }

  if(javacallback)
    {
      DIOANDROIDSTREAMBLUETOOTHJNI::Release((jobject)javacallback);
      javacallback = NULL;
    }

  if(javascanner)
    {
      DIOANDROIDSTREAMBLUETOOTHJNI::Release((jobject)javascanner);
      javascanner = NULL;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOANDROIDSTREAMBLUETOOTHLEREMOTEENUMDEVICES::ThreadEnumDevicesEvent(void* param)
* @brief      Thread enum devices event
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  param : Param pointer to use.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOANDROIDSTREAMBLUETOOTHLEREMOTEENUMDEVICES::ThreadEnumDevicesEvent(void* param)
{
  DIOANDROIDSTREAMBLUETOOTHLEREMOTEENUMDEVICES* LEremotedevices = (DIOANDROIDSTREAMBLUETOOTHLEREMOTEENUMDEVICES*)param;
  if(!LEremotedevices) return;
  if(!LEremotedevices->xmutexdevicesevent) return;

  DIOSTREAMDEVICEBLUETOOTHLE* device_event = NULL;

  LEremotedevices->xmutexdevicesevent->Lock();
  device_event = (DIOSTREAMDEVICEBLUETOOTHLE*)LEremotedevices->devicesevent.Get(0);
  LEremotedevices->xmutexdevicesevent->UnLock();

  if(device_event)
    {
      DIOSTREAMBLUETOOTHLEREMOTEENUMDEVICES_XEVENT xevent(LEremotedevices, XEVENT_TYPE_BLUETOOTH, DIOSTREAMBLUETOOTH_XEVENT_TYPE_ENUMREMOTEBLUETOOTHLE_DEVICEFOUND);
      xevent.SetDeviceSearch(device_event);

      LEremotedevices->PostEvent(&xevent);

      LEremotedevices->xmutexdevicesevent->Lock();
      LEremotedevices->devicesevent.Delete(device_event);
      LEremotedevices->xmutexdevicesevent->UnLock();

      GEN_DELETE device_event;
    }
   else
    {
      GEN_XSLEEP.MilliSeconds(50);
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOANDROIDSTREAMBLUETOOTHLEREMOTEENUMDEVICES::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_ANDROID
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOANDROIDSTREAMBLUETOOTHLEREMOTEENUMDEVICES::Clean()
{
  javaadapter             = NULL;
  javascanner             = NULL;
  javacallback            = NULL;
  issearching             = false;
  threadenumdevicesevent  = NULL;
  xmutexdevices           = NULL;
  xmutexdevicesevent      = NULL;
}


#endif
