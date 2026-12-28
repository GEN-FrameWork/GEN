/**-------------------------------------------------------------------------------------------------------------------
*
* @file       DIOANDROIDStreamWifiJNI.cpp
*
* @class      DIOANDROIDSTREAMWIFIJNI
* @brief      ANDROID Data Input/Output Stream Wifi JNI helpers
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


#if defined(DIO_ACTIVE) && (defined(DIO_STREAMTWIFI_ACTIVE) || defined(DIO_WIFIMANAGERMODE_ACTIVE))


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOANDROIDStreamWifiJNI.h"

#include "ANDROIDJNI.h"

#include "XBuffer.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"



/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/



/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMWIFIJNI::IsReady()
* @brief      Is ready
* @ingroup    PLATFORM_ANDROID
*
* @return     bool : true if the condition is met; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMWIFIJNI::IsReady()
{
  if(!ANDROIDJNI::GetActivity()) return false;
  if(!ANDROIDJNI::GetJNIEnv())   return false;

  return true;
}



/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         jobject DIOANDROIDSTREAMWIFIJNI::GetContext()
* @brief      Get context
* @ingroup    PLATFORM_ANDROID
*
* @return     jobject : Activity context; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
jobject DIOANDROIDSTREAMWIFIJNI::GetContext()
{
  return ANDROIDJNI::GetActivity();
}



/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         jobject DIOANDROIDSTREAMWIFIJNI::GetWifiManager()
* @brief      Get wifi manager
* @ingroup    PLATFORM_ANDROID
*
* @return     jobject : Global reference to WifiManager; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
jobject DIOANDROIDSTREAMWIFIJNI::GetWifiManager()
{
  JNIEnv* env     = ANDROIDJNI::GetJNIEnv();
  jobject context = GetContext();
  jobject manager = NULL;

  if(!env || !context) return NULL;

  jclass    contextclass = env->FindClass("android/content/Context");
  jmethodID getservice   = contextclass ? env->GetMethodID(contextclass, "getSystemService", "(Ljava/lang/String;)Ljava/lang/Object;") : NULL;

  if(getservice)
    {
      jstring servicename = env->NewStringUTF("wifi");
      jobject local       = env->CallObjectMethod(context, getservice, servicename);

      env->DeleteLocalRef(servicename);

      if(!ExceptionPending() && local)
        {
          manager = env->NewGlobalRef(local);
          env->DeleteLocalRef(local);
        }
    }

  if(contextclass) env->DeleteLocalRef(contextclass);

  return manager;
}



/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOANDROIDSTREAMWIFIJNI::Release(jobject object)
* @brief      Release
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  object : Object pointer to use.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOANDROIDSTREAMWIFIJNI::Release(jobject object)
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();
  if(!env || !object) return;

  env->DeleteGlobalRef(object);
}



/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMWIFIJNI::ExceptionPending()
* @brief      Exception pending
* @ingroup    PLATFORM_ANDROID
*
* @return     bool : true if the condition is met; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMWIFIJNI::ExceptionPending()
{
  return ANDROIDJNI::CheckJavaException();
}



/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMWIFIJNI::JStringToXString(jstring value, XSTRING& result)
* @brief      JString to X string
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  value : Value to use.
* @param[out] result : Result string.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMWIFIJNI::JStringToXString(jstring value, XSTRING& result)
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
* @fn         jstring DIOANDROIDSTREAMWIFIJNI::NewJString(XSTRING& value)
* @brief      New J string
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  value : Value to use.
*
* @return     jstring : Requested string; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
jstring DIOANDROIDSTREAMWIFIJNI::NewJString(XSTRING& value)
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();
  if(!env) return NULL;

  XBUFFER cstr;
  value.ConvertToASCII(cstr);

  return env->NewStringUTF(cstr.Get() ? (char*)cstr.Get() : "");
}



/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         jclass DIOANDROIDSTREAMWIFIJNI::FindClass(const char* name)
* @brief      Find class
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  name : Name to use.
*
* @return     jclass : Requested class; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
jclass DIOANDROIDSTREAMWIFIJNI::FindClass(const char* name)
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();
  if(!env || !name) return NULL;

  jclass found = env->FindClass(name);
  if(ExceptionPending()) return NULL;

  return found;
}



/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         jclass DIOANDROIDSTREAMWIFIJNI::FindApplicationClass(const char* name)
* @brief      Find application class
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  name : Name to use.
*
* @return     jclass : Requested class; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
jclass DIOANDROIDSTREAMWIFIJNI::FindApplicationClass(const char* name)
{
  if(!name) return NULL;

  jclass found = ANDROIDJNI::FindJNIClass(name);
  if(ExceptionPending()) return NULL;

  return found;
}



/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int DIOANDROIDSTREAMWIFIJNI::GetSDKInt()
* @brief      Get SDK int
* @ingroup    PLATFORM_ANDROID
*
* @return     int : Requested value.
*
* --------------------------------------------------------------------------------------------------------------------*/
int DIOANDROIDSTREAMWIFIJNI::GetSDKInt()
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();
  if(!env) return 0;

  jclass versionclass = env->FindClass("android/os/Build$VERSION");
  if(!versionclass || ExceptionPending()) return 0;

  jfieldID sdkint = env->GetStaticFieldID(versionclass, "SDK_INT", "I");
  int      value  = 0;

  if(sdkint && !ExceptionPending()) value = env->GetStaticIntField(versionclass, sdkint);

  env->DeleteLocalRef(versionclass);

  return value;
}



#endif
