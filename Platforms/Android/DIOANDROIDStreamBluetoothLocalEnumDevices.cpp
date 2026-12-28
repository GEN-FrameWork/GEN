/**-------------------------------------------------------------------------------------------------------------------
*
* @file       DIOANDROIDStreamBluetoothLocalEnumDevices.cpp
*
* @class      DIOANDROIDSTREAMBLUETOOTHLOCALENUMDEVICES
* @brief      ANDROID Data Input/Output Bluetooth Local Enum Devices class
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

#include "DIOANDROIDStreamBluetoothLocalEnumDevices.h"

#include "ANDROIDJNI.h"
#include "DIOANDROIDStreamBluetoothJNI.h"
#include "DIOStreamDeviceBluetooth.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOANDROIDSTREAMBLUETOOTHLOCALENUMDEVICES::DIOANDROIDSTREAMBLUETOOTHLOCALENUMDEVICES() : DIOSTREAMBLUETOOTHLOCALENUMDEVICES()
* @brief      Constructor of class
* @ingroup    PLATFORM_ANDROID
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOANDROIDSTREAMBLUETOOTHLOCALENUMDEVICES::DIOANDROIDSTREAMBLUETOOTHLOCALENUMDEVICES() : DIOSTREAMBLUETOOTHLOCALENUMDEVICES()
{

}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOANDROIDSTREAMBLUETOOTHLOCALENUMDEVICES::~DIOANDROIDSTREAMBLUETOOTHLOCALENUMDEVICES()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ANDROID
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOANDROIDSTREAMBLUETOOTHLOCALENUMDEVICES::~DIOANDROIDSTREAMBLUETOOTHLOCALENUMDEVICES()
{

}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTHLOCALENUMDEVICES::Search()
* @brief      Search
* @ingroup    PLATFORM_ANDROID
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTHLOCALENUMDEVICES::Search()
{
  DelAllDevices();

  if(!DIOANDROIDSTREAMBLUETOOTHJNI::IsReady()) return false;

  JNIEnv* env     = ANDROIDJNI::GetJNIEnv();
  jobject adapter = DIOANDROIDSTREAMBLUETOOTHJNI::GetAdapter();
  if(!env || !adapter) return false;

  jclass    adapterclass = env->GetObjectClass(adapter);
  jmethodID getname      = adapterclass ? env->GetMethodID(adapterclass, "getName", "()Ljava/lang/String;") : NULL;
  jmethodID getaddress   = adapterclass ? env->GetMethodID(adapterclass, "getAddress", "()Ljava/lang/String;") : NULL;
  jmethodID isenabled    = adapterclass ? env->GetMethodID(adapterclass, "isEnabled", "()Z") : NULL;

  if(!getname || !getaddress || !isenabled || DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending())
    {
      if(adapterclass) env->DeleteLocalRef(adapterclass);
      DIOANDROIDSTREAMBLUETOOTHJNI::Release(adapter);
      return false;
    }

  jboolean enabled = env->CallBooleanMethod(adapter, isenabled);
  if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending() || !enabled)
    {
      env->DeleteLocalRef(adapterclass);
      DIOANDROIDSTREAMBLUETOOTHJNI::Release(adapter);
      return false;
    }

  jstring jname    = (jstring)env->CallObjectMethod(adapter, getname);
  jstring jaddress = (jstring)env->CallObjectMethod(adapter, getaddress);

  if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending())
    {
      if(jname)    env->DeleteLocalRef(jname);
      if(jaddress) env->DeleteLocalRef(jaddress);
      env->DeleteLocalRef(adapterclass);
      DIOANDROIDSTREAMBLUETOOTHJNI::Release(adapter);
      return false;
    }

  DIOSTREAMDEVICEBLUETOOTH* device = GEN_NEW DIOSTREAMDEVICEBLUETOOTH();
  if(device)
    {
      XSTRING name;
      XSTRING mac;

      device->SetIndex(0);
      DIOANDROIDSTREAMBLUETOOTHJNI::JStringToXString(jname, name);
      DIOANDROIDSTREAMBLUETOOTHJNI::JStringToXString(jaddress, mac);

      device->GetName()->Set(name);
      device->GetMAC()->Set(mac);
      device->SetIsVisible(true);

      devices.Add(device);
    }

  if(jname)    env->DeleteLocalRef(jname);
  if(jaddress) env->DeleteLocalRef(jaddress);
  env->DeleteLocalRef(adapterclass);
  DIOANDROIDSTREAMBLUETOOTHJNI::Release(adapter);

  return device ? true : false;
}


#endif
