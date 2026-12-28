/**-------------------------------------------------------------------------------------------------------------------
*
* @file       DIOANDROIDStreamBluetoothLE.cpp
*
* @class      DIOANDROIDSTREAMBLUETOOTHLE
* @brief      ANDROID Data Input/Output Stream Bluetooth LE class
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

#include "DIOANDROIDStreamBluetoothLE.h"

#include "XFactory.h"
#include "XBuffer.h"
#include "XSleep.h"
#include "XString.h"

#include "ANDROIDJNI.h"
#include "DIOANDROIDStreamBluetoothJNI.h"
#include "DIOStreamBluetoothLEConfig.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

#define DIOANDROIDSTREAMBLUETOOTHLE_STATECONNECTED     2
#define DIOANDROIDSTREAMBLUETOOTHLE_STATEDISCONNECTED  0
#define DIOANDROIDSTREAMBLUETOOTHLE_GATTSUCCESS        0
#define DIOANDROIDSTREAMBLUETOOTHLE_PROPERTYREAD       0x02
#define DIOANDROIDSTREAMBLUETOOTHLE_PROPERTYNOTIFY     0x10
#define DIOANDROIDSTREAMBLUETOOTHLE_PROPERTYINDICATE   0x20


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOANDROIDSTREAMBLUETOOTHLE::DIOANDROIDSTREAMBLUETOOTHLE() : DIOSTREAMBLUETOOTHLE()
* @brief      Constructor of class
* @ingroup    PLATFORM_ANDROID
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOANDROIDSTREAMBLUETOOTHLE::DIOANDROIDSTREAMBLUETOOTHLE() : DIOSTREAMBLUETOOTHLE()
{
  Clean();

  threadconnection = CREATEXTHREAD(XTHREADGROUPID_DIOSTREAMBLUETOOTH, NL("DIOANDROIDSTREAMBLUETOOTHLE::DIOANDROIDSTREAMBLUETOOTHLE"), ThreadConnection, (void*)this);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOANDROIDSTREAMBLUETOOTHLE::~DIOANDROIDSTREAMBLUETOOTHLE()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ANDROID
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOANDROIDSTREAMBLUETOOTHLE::~DIOANDROIDSTREAMBLUETOOTHLE()
{
  Close();

  if(threadconnection)
    {
      DELETEXTHREAD(XTHREADGROUPID_DIOSTREAMBLUETOOTH, threadconnection);
      threadconnection = NULL;
    }

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOANDROIDSTREAMBLUETOOTHLE::OnValue(XBYTE* data, XDWORD size)
* @brief      On value
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  data : Data pointer to use.
* @param[in]  size : Size value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOANDROIDSTREAMBLUETOOTHLE::OnValue(XBYTE* data, XDWORD size)
{
  if(!data || !size) return;
  if(!inbuffer) return;

  inbuffer->SetBlocked(true);
  inbuffer->Add(data, size);
  inbuffer->SetBlocked(false);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTHLE::Open()
* @brief      Open
* @ingroup    PLATFORM_ANDROID
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTHLE::Open()
{
  int  timeout;
  int  properties;
  bool hasnotify;
  bool hasindicate;

  if(!config) return false;
  if(!threadconnection) return false;
  if(config->GetRemoteMAC()->IsZero()) return false;
  if(config->GetCharacteristicUUID()->IsEmpty()) return false;
  if(!DIOANDROIDSTREAMBLUETOOTHJNI::IsReady()) return false;

  timeout = config->GetConnectTimeout();
  if(timeout <= 0) timeout = 10000;

  closerrequested = false;
  status          = DIOSTREAMSTATUS_GETTINGCONNECTION;

  xmutexgatt = GEN_XFACTORY.Create_Mutex();
  if(!xmutexgatt) return false;

  if(!ConnectGatt())
    {
      Close();
      return false;
    }

  if(!WaitConnection(timeout))
    {
      Close();
      return false;
    }

  if(xmutexgatt) xmutexgatt->Lock();

  bool discovered = CallClientBoolean("discoverServices", "()Z");

  if(xmutexgatt) xmutexgatt->UnLock();

  if(!discovered || !WaitOperation(timeout))
    {
      Close();
      return false;
    }

  JNIEnv* env = ANDROIDJNI::GetJNIEnv();
  jclass  clientclass = (env && javaclient) ? env->GetObjectClass((jobject)javaclient) : NULL;
  jmethodID servicesready = clientclass ? env->GetMethodID(clientclass, "isServicesReady", "()Z") : NULL;
  jboolean  ready = JNI_FALSE;

  if(servicesready) ready = env->CallBooleanMethod((jobject)javaclient, servicesready);
  if(clientclass) env->DeleteLocalRef(clientclass);
  DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending();

  if(!ready)
    {
      Close();
      return false;
    }

  if(!FindCharacteristic())
    {
      Close();
      return false;
    }

  properties  = CallClientInt("getProperties", "()I");
  hasnotify   = ((properties & DIOANDROIDSTREAMBLUETOOTHLE_PROPERTYNOTIFY) == DIOANDROIDSTREAMBLUETOOTHLE_PROPERTYNOTIFY);
  hasindicate = ((properties & DIOANDROIDSTREAMBLUETOOTHLE_PROPERTYINDICATE) == DIOANDROIDSTREAMBLUETOOTHLE_PROPERTYINDICATE);

  if(hasnotify || hasindicate)
    {
      if(!EnableNotify(hasindicate && !hasnotify) || !WaitOperation(timeout) || (CallClientInt("getLastStatus", "()I") != DIOANDROIDSTREAMBLUETOOTHLE_GATTSUCCESS))
        {
          Close();
          return false;
        }

      isnotify = true;
    }
   else
    {
      XBUFFER value;

      if(!ReadCharacteristic(value))
        {
          Close();
          return false;
        }

      if(inbuffer) inbuffer->Add(value);
    }

  status = DIOSTREAMSTATUS_CONNECTED;

  ResetXBuffers();
  ResetConnectionStatistics();

  return threadconnection->Ini();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTHLE::Disconnect()
* @brief      Disconnect
* @ingroup    PLATFORM_ANDROID
*
* @return     bool : true if the condition is met; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTHLE::Disconnect()
{
  if((GetStatus() == DIOSTREAMSTATUS_GETTINGCONNECTION) || (GetStatus() == DIOSTREAMSTATUS_CONNECTED))
    {
      closerrequested = true;
      return Close();
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTHLE::Close()
* @brief      Close
* @ingroup    PLATFORM_ANDROID
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTHLE::Close()
{
  closerrequested = true;

  if(threadconnection) threadconnection->End();

  if(xmutexgatt) xmutexgatt->Lock();

  CloseGatt();

  isnotify = false;

  if(xmutexgatt)
    {
      xmutexgatt->UnLock();
      GEN_XFACTORY.Delete_Mutex(xmutexgatt);
      xmutexgatt = NULL;
    }

  status = DIOSTREAMSTATUS_DISCONNECTED;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTHLE::ConnectGatt()
* @brief      Connect GATT
* @ingroup    PLATFORM_ANDROID
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTHLE::ConnectGatt()
{
  JNIEnv* env     = ANDROIDJNI::GetJNIEnv();
  jobject context = DIOANDROIDSTREAMBLUETOOTHJNI::GetContext();
  XSTRING macstring;

  if(!env || !context || !config) return false;
  if(!config->GetRemoteMAC()->GetXString(macstring)) return false;

  javaadapter = DIOANDROIDSTREAMBLUETOOTHJNI::GetAdapter();
  if(!javaadapter) return false;

  jclass clientclass = DIOANDROIDSTREAMBLUETOOTHJNI::FindApplicationClass("com.gen.bluetooth.GENBluetoothGattClient");
  if(!clientclass) return false;

  jmethodID constructor = env->GetMethodID(clientclass, "<init>", "()V");
  if(!constructor || DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending())
    {
      env->DeleteLocalRef(clientclass);
      return false;
    }

  jobject localclient = env->NewObject(clientclass, constructor);
  if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending() || !localclient)
    {
      env->DeleteLocalRef(clientclass);
      return false;
    }

  javaclient = env->NewGlobalRef(localclient);
  env->DeleteLocalRef(localclient);

  jmethodID connect = env->GetMethodID(clientclass, "connect", "(Landroid/content/Context;Landroid/bluetooth/BluetoothAdapter;Ljava/lang/String;)Z");
  env->DeleteLocalRef(clientclass);

  if(!connect || DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending() || !javaclient) return false;

  jstring  jmac      = DIOANDROIDSTREAMBLUETOOTHJNI::NewJString(macstring);
  jboolean connected = env->CallBooleanMethod((jobject)javaclient, connect, context, (jobject)javaadapter, jmac);

  if(jmac) env->DeleteLocalRef(jmac);

  if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending() || !connected) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTHLE::WaitConnection(int timeout)
* @brief      Wait connection
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  timeout : Timeout value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTHLE::WaitConnection(int timeout)
{
  int waited = 0;

  while(waited < timeout)
    {
      int state;

      if(closerrequested) return false;

      state = CallClientInt("getConnectionState", "()I");
      if(state == DIOANDROIDSTREAMBLUETOOTHLE_STATECONNECTED) return true;
      if((waited > 0) && (state == DIOANDROIDSTREAMBLUETOOTHLE_STATEDISCONNECTED) && CallClientBoolean("isOpDone", "()Z")) return false;

      GEN_XSLEEP.MilliSeconds(50);
      waited += 50;
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTHLE::WaitOperation(int timeout)
* @brief      Wait operation
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  timeout : Timeout value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTHLE::WaitOperation(int timeout)
{
  int waited = 0;

  while(waited < timeout)
    {
      if(closerrequested) return false;
      if(CallClientBoolean("isOpDone", "()Z")) return true;

      GEN_XSLEEP.MilliSeconds(50);
      waited += 50;
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTHLE::EnableNotify(bool indicate)
* @brief      Enable notify
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  indicate : Indicate value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTHLE::EnableNotify(bool indicate)
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();
  if(!env || !javaclient) return false;

  if(xmutexgatt) xmutexgatt->Lock();

  jclass    clientclass = env->GetObjectClass((jobject)javaclient);
  jmethodID enablenotify = clientclass ? env->GetMethodID(clientclass, "enableNotify", "(Z)Z") : NULL;
  jboolean  started = JNI_FALSE;

  if(enablenotify) started = env->CallBooleanMethod((jobject)javaclient, enablenotify, indicate ? JNI_TRUE : JNI_FALSE);

  if(clientclass) env->DeleteLocalRef(clientclass);

  if(xmutexgatt) xmutexgatt->UnLock();

  if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending()) return false;

  return started ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTHLE::ReadCharacteristic(XBUFFER& value)
* @brief      Read characteristic
* @ingroup    PLATFORM_ANDROID
*
* @param[out] value : Value buffer.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTHLE::ReadCharacteristic(XBUFFER& value)
{
  int timeout = config ? config->GetConnectTimeout() : 10000;
  if(timeout <= 0) timeout = 10000;

  if(xmutexgatt) xmutexgatt->Lock();

  bool started = CallClientBoolean("readCharacteristic", "()Z");

  if(xmutexgatt) xmutexgatt->UnLock();

  if(!started || !WaitOperation(timeout)) return false;
  if(CallClientInt("getLastStatus", "()I") != DIOANDROIDSTREAMBLUETOOTHLE_GATTSUCCESS) return false;

  JNIEnv* env = ANDROIDJNI::GetJNIEnv();
  if(!env || !javaclient) return false;

  jclass    clientclass = env->GetObjectClass((jobject)javaclient);
  jmethodID getvalue    = clientclass ? env->GetMethodID(clientclass, "getLastValue", "()[B") : NULL;
  jbyteArray array      = getvalue ? (jbyteArray)env->CallObjectMethod((jobject)javaclient, getvalue) : NULL;

  if(clientclass) env->DeleteLocalRef(clientclass);

  if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending()) return false;

  bool copied = CopyJavaBytes(array, value);
  if(array) env->DeleteLocalRef(array);

  return copied;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTHLE::WriteCharacteristic(XBUFFER& value)
* @brief      Write characteristic
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  value : Value buffer.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTHLE::WriteCharacteristic(XBUFFER& value)
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();
  if(!env || !javaclient) return false;
  if(!value.GetSize() || !value.Get()) return false;

  if(xmutexgatt) xmutexgatt->Lock();

  jbyteArray array = env->NewByteArray((jsize)value.GetSize());
  if(!array)
    {
      if(xmutexgatt) xmutexgatt->UnLock();
      return false;
    }

  env->SetByteArrayRegion(array, 0, (jsize)value.GetSize(), (jbyte*)value.Get());

  jclass    clientclass = env->GetObjectClass((jobject)javaclient);
  jmethodID writechar   = clientclass ? env->GetMethodID(clientclass, "writeCharacteristic", "([B)Z") : NULL;
  jboolean  started     = JNI_FALSE;

  if(writechar) started = env->CallBooleanMethod((jobject)javaclient, writechar, array);

  if(clientclass) env->DeleteLocalRef(clientclass);
  env->DeleteLocalRef(array);

  if(xmutexgatt) xmutexgatt->UnLock();

  if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending() || !started) return false;
  if(!WaitOperation(5000)) return false;
  if(CallClientInt("getLastStatus", "()I") != DIOANDROIDSTREAMBLUETOOTHLE_GATTSUCCESS) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTHLE::FindCharacteristic()
* @brief      Find characteristic
* @ingroup    PLATFORM_ANDROID
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTHLE::FindCharacteristic()
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();
  if(!env || !javaclient || !config) return false;

  if(xmutexgatt) xmutexgatt->Lock();

  jclass    clientclass = env->GetObjectClass((jobject)javaclient);
  jmethodID findchar    = clientclass ? env->GetMethodID(clientclass, "findCharacteristic", "(Ljava/lang/String;Ljava/lang/String;)Z") : NULL;
  jstring   service     = DIOANDROIDSTREAMBLUETOOTHJNI::NewJString((*config->GetServiceUUID()));
  jstring   characteristic = DIOANDROIDSTREAMBLUETOOTHJNI::NewJString((*config->GetCharacteristicUUID()));
  jboolean  found       = JNI_FALSE;

  if(findchar) found = env->CallBooleanMethod((jobject)javaclient, findchar, service, characteristic);

  if(service) env->DeleteLocalRef(service);
  if(characteristic) env->DeleteLocalRef(characteristic);
  if(clientclass) env->DeleteLocalRef(clientclass);

  if(xmutexgatt) xmutexgatt->UnLock();

  if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending()) return false;

  return found ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTHLE::CallClientBoolean(const char* name, const char* signature)
* @brief      Call client boolean
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  name : Name to use.
* @param[in]  signature : Signature to use.
*
* @return     bool : true if the condition is met; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTHLE::CallClientBoolean(const char* name, const char* signature)
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();
  if(!env || !javaclient || !name || !signature) return false;

  jclass    clientclass = env->GetObjectClass((jobject)javaclient);
  jmethodID method      = clientclass ? env->GetMethodID(clientclass, name, signature) : NULL;
  jboolean  result      = JNI_FALSE;

  if(method) result = env->CallBooleanMethod((jobject)javaclient, method);
  if(clientclass) env->DeleteLocalRef(clientclass);

  if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending()) return false;

  return result ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int DIOANDROIDSTREAMBLUETOOTHLE::CallClientInt(const char* name, const char* signature)
* @brief      Call client int
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  name : Name to use.
* @param[in]  signature : Signature to use.
*
* @return     int : Requested value.
*
* --------------------------------------------------------------------------------------------------------------------*/
int DIOANDROIDSTREAMBLUETOOTHLE::CallClientInt(const char* name, const char* signature)
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();
  if(!env || !javaclient || !name || !signature) return 0;

  jclass    clientclass = env->GetObjectClass((jobject)javaclient);
  jmethodID method      = clientclass ? env->GetMethodID(clientclass, name, signature) : NULL;
  jint      result      = 0;

  if(method) result = env->CallIntMethod((jobject)javaclient, method);
  if(clientclass) env->DeleteLocalRef(clientclass);

  DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending();

  return (int)result;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTHLE::CopyJavaBytes(void* javaarray, XBUFFER& value)
* @brief      Copy java bytes
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  javaarray : Javaarray pointer to use.
* @param[out] value : Value buffer.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTHLE::CopyJavaBytes(void* javaarray, XBUFFER& value)
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();
  if(!env) return false;

  value.Delete();

  if(!javaarray) return true;

  jbyteArray array = (jbyteArray)javaarray;
  jsize      size  = env->GetArrayLength(array);
  jbyte*     bytes = env->GetByteArrayElements(array, NULL);

  if(bytes && (size > 0)) value.Add((XBYTE*)bytes, (XDWORD)size);
  if(bytes) env->ReleaseByteArrayElements(array, bytes, JNI_ABORT);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOANDROIDSTREAMBLUETOOTHLE::PumpNotify()
* @brief      Pump notify
* @ingroup    PLATFORM_ANDROID
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOANDROIDSTREAMBLUETOOTHLE::PumpNotify()
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();
  if(!env || !javaclient) return;

  while(true)
    {
      jclass     clientclass = env->GetObjectClass((jobject)javaclient);
      jmethodID  pollnotify  = clientclass ? env->GetMethodID(clientclass, "pollNotify", "()[B") : NULL;
      jbyteArray array       = pollnotify ? (jbyteArray)env->CallObjectMethod((jobject)javaclient, pollnotify) : NULL;
      XBUFFER    value;

      if(clientclass) env->DeleteLocalRef(clientclass);

      if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending() || !array) break;

      CopyJavaBytes(array, value);
      env->DeleteLocalRef(array);

      if(value.GetSize()) OnValue(value.Get(), value.GetSize());
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOANDROIDSTREAMBLUETOOTHLE::CloseGatt()
* @brief      Close GATT
* @ingroup    PLATFORM_ANDROID
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOANDROIDSTREAMBLUETOOTHLE::CloseGatt()
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();

  if(env && javaclient)
    {
      jclass    clientclass = env->GetObjectClass((jobject)javaclient);
      jmethodID closeclient = clientclass ? env->GetMethodID(clientclass, "close", "()V") : NULL;

      if(closeclient) env->CallVoidMethod((jobject)javaclient, closeclient);
      DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending();

      if(clientclass) env->DeleteLocalRef(clientclass);
    }

  if(javaclient)
    {
      DIOANDROIDSTREAMBLUETOOTHJNI::Release((jobject)javaclient);
      javaclient = NULL;
    }

  if(javaadapter)
    {
      DIOANDROIDSTREAMBLUETOOTHJNI::Release((jobject)javaadapter);
      javaadapter = NULL;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOANDROIDSTREAMBLUETOOTHLE::ThreadConnection(void* param)
* @brief      Thread connection
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  param : Param pointer to use.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOANDROIDSTREAMBLUETOOTHLE::ThreadConnection(void* param)
{
  DIOANDROIDSTREAMBLUETOOTHLE* diostream = (DIOANDROIDSTREAMBLUETOOTHLE*)param;
  if(!diostream) return;

  if(diostream->closerrequested) return;

  if(diostream->CallClientInt("getConnectionState", "()I") != DIOANDROIDSTREAMBLUETOOTHLE_STATECONNECTED)
    {
      diostream->status = DIOSTREAMSTATUS_DISCONNECTED;
      return;
    }

  if(diostream->isnotify) diostream->PumpNotify();

  if(diostream->outbuffer && (diostream->GetStatus() == DIOSTREAMSTATUS_CONNECTED))
    {
      XDWORD size = diostream->outbuffer->GetSize();
      if(size)
        {
          XDWORD chunk = size;
          if(chunk > DIOANDROIDSTREAMBLUETOOTHLE_GATTWRITEDEFAULT) chunk = DIOANDROIDSTREAMBLUETOOTHLE_GATTWRITEDEFAULT;

          XBUFFER data;

          diostream->outbuffer->SetBlocked(true);
          data.Add(diostream->outbuffer->Get(), chunk);
          diostream->outbuffer->SetBlocked(false);

          if(diostream->WriteCharacteristic(data))
            {
              diostream->outbuffer->SetBlocked(true);
              diostream->outbuffer->Extract(NULL, 0, chunk);
              diostream->outbuffer->SetBlocked(false);
            }
        }
    }

  GEN_XSLEEP.MilliSeconds(20);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOANDROIDSTREAMBLUETOOTHLE::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_ANDROID
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOANDROIDSTREAMBLUETOOTHLE::Clean()
{
  javaadapter      = NULL;
  javaclient       = NULL;
  threadconnection = NULL;
  xmutexgatt       = NULL;
  isnotify         = false;
  closerrequested  = false;
}


#endif
