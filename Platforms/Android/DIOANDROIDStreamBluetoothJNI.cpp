/**-------------------------------------------------------------------------------------------------------------------
*
* @file       DIOANDROIDStreamBluetoothJNI.cpp
*
* @class      DIOANDROIDSTREAMBLUETOOTHJNI
* @brief      ANDROID Data Input/Output Stream Bluetooth JNI helpers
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


#if defined(DIO_ACTIVE) && (defined(DIO_STREAMBLUETOOTH_ACTIVE) || defined(DIO_STREAMBLUETOOTHLE_ACTIVE))


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOANDROIDStreamBluetoothJNI.h"

#include "ANDROIDJNI.h"

#include "XBuffer.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTHJNI::IsReady()
* @brief      Is ready
* @ingroup    PLATFORM_ANDROID
*
* @return     bool : true if the condition is met; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTHJNI::IsReady()
{
  if(!ANDROIDJNI::GetActivity()) return false;
  if(!ANDROIDJNI::GetJNIEnv())   return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         jobject DIOANDROIDSTREAMBLUETOOTHJNI::GetContext()
* @brief      Get context
* @ingroup    PLATFORM_ANDROID
*
* @return     jobject : Activity context; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
jobject DIOANDROIDSTREAMBLUETOOTHJNI::GetContext()
{
  return ANDROIDJNI::GetActivity();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         jobject DIOANDROIDSTREAMBLUETOOTHJNI::GetAdapter()
* @brief      Get adapter
* @ingroup    PLATFORM_ANDROID
*
* @return     jobject : Global reference to BluetoothAdapter; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
jobject DIOANDROIDSTREAMBLUETOOTHJNI::GetAdapter()
{
  JNIEnv* env     = ANDROIDJNI::GetJNIEnv();
  jobject context = GetContext();
  jobject adapter = NULL;

  if(!env || !context) return NULL;

  jclass    contextclass = env->FindClass("android/content/Context");
  jmethodID getservice   = contextclass ? env->GetMethodID(contextclass, "getSystemService", "(Ljava/lang/String;)Ljava/lang/Object;") : NULL;

  if(getservice)
    {
      jstring servicename = env->NewStringUTF("bluetooth");
      jobject manager     = env->CallObjectMethod(context, getservice, servicename);

      env->DeleteLocalRef(servicename);

      if(!ExceptionPending() && manager)
        {
          jclass    managerclass = env->GetObjectClass(manager);
          jmethodID getadapter   = managerclass ? env->GetMethodID(managerclass, "getAdapter", "()Landroid/bluetooth/BluetoothAdapter;") : NULL;

          if(getadapter)
            {
              jobject localadapter = env->CallObjectMethod(manager, getadapter);
              if(!ExceptionPending() && localadapter)
                {
                  adapter = env->NewGlobalRef(localadapter);
                  env->DeleteLocalRef(localadapter);
                }
            }

          if(managerclass) env->DeleteLocalRef(managerclass);
          env->DeleteLocalRef(manager);
        }
    }

  if(contextclass) env->DeleteLocalRef(contextclass);

  if(adapter) return adapter;

  jclass adapterclass = env->FindClass("android/bluetooth/BluetoothAdapter");
  if(!adapterclass || ExceptionPending()) return NULL;

  jmethodID getdefault = env->GetStaticMethodID(adapterclass, "getDefaultAdapter", "()Landroid/bluetooth/BluetoothAdapter;");
  if(!getdefault || ExceptionPending())
    {
      env->DeleteLocalRef(adapterclass);
      return NULL;
    }

  jobject localadapter = env->CallStaticObjectMethod(adapterclass, getdefault);
  env->DeleteLocalRef(adapterclass);

  if(ExceptionPending() || !localadapter) return NULL;

  adapter = env->NewGlobalRef(localadapter);
  env->DeleteLocalRef(localadapter);

  return adapter;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOANDROIDSTREAMBLUETOOTHJNI::Release(jobject object)
* @brief      Release
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  object : Object pointer to use.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOANDROIDSTREAMBLUETOOTHJNI::Release(jobject object)
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();
  if(!env || !object) return;

  env->DeleteGlobalRef(object);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending()
* @brief      Exception pending
* @ingroup    PLATFORM_ANDROID
*
* @return     bool : true if the condition is met; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending()
{
  return ANDROIDJNI::CheckJavaException();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTHJNI::JStringToXString(jstring value, XSTRING& result)
* @brief      JString to X string
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  value : Value to use.
* @param[out] result : Result string.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTHJNI::JStringToXString(jstring value, XSTRING& result)
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();

  result.Empty();

  if(!env || !value) return false;

  const char* utf = env->GetStringUTFChars(value, NULL);
  if(!utf) return false;

  result.Set(utf);
  env->ReleaseStringUTFChars(value, utf);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         jstring DIOANDROIDSTREAMBLUETOOTHJNI::NewJString(XSTRING& value)
* @brief      New J string
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  value : Value to use.
*
* @return     jstring : Requested string; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
jstring DIOANDROIDSTREAMBLUETOOTHJNI::NewJString(XSTRING& value)
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();
  if(!env) return NULL;

  XBUFFER cstr;
  value.ConvertToASCII(cstr);

  return env->NewStringUTF(cstr.Get() ? (char*)cstr.Get() : "");
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         jobject DIOANDROIDSTREAMBLUETOOTHJNI::CreateSPPUUID()
* @brief      Create SPP UUID
* @ingroup    PLATFORM_ANDROID
*
* @return     jobject : Global reference to the SPP UUID; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
jobject DIOANDROIDSTREAMBLUETOOTHJNI::CreateSPPUUID()
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();
  if(!env) return NULL;

  jclass uuidclass = env->FindClass("java/util/UUID");
  if(!uuidclass || ExceptionPending()) return NULL;

  jmethodID fromstring = env->GetStaticMethodID(uuidclass, "fromString", "(Ljava/lang/String;)Ljava/util/UUID;");
  if(!fromstring || ExceptionPending())
    {
      env->DeleteLocalRef(uuidclass);
      return NULL;
    }

  jstring text  = env->NewStringUTF(DIOANDROIDSTREAMBLUETOOTHJNI_SPPUUID);
  jobject local = env->CallStaticObjectMethod(uuidclass, fromstring, text);

  env->DeleteLocalRef(text);
  env->DeleteLocalRef(uuidclass);

  if(ExceptionPending() || !local) return NULL;

  jobject uuid = env->NewGlobalRef(local);
  env->DeleteLocalRef(local);

  return uuid;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         jclass DIOANDROIDSTREAMBLUETOOTHJNI::FindClass(const char* name)
* @brief      Find class
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  name : Name to use.
*
* @return     jclass : Requested class; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
jclass DIOANDROIDSTREAMBLUETOOTHJNI::FindClass(const char* name)
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();
  if(!env || !name) return NULL;

  jclass found = env->FindClass(name);
  if(ExceptionPending()) return NULL;

  return found;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         jclass DIOANDROIDSTREAMBLUETOOTHJNI::FindApplicationClass(const char* name)
* @brief      Find application class
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  name : Name to use.
*
* @return     jclass : Requested class; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
jclass DIOANDROIDSTREAMBLUETOOTHJNI::FindApplicationClass(const char* name)
{
  if(!name) return NULL;

  jclass found = ANDROIDJNI::FindJNIClass(name);
  if(ExceptionPending()) return NULL;

  return found;
}


#endif
