/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOANDROIDStreamUSBJNI.cpp
* 
* @class      DIOANDROIDSTREAMUSBJNI
* @brief      ANDROID USB host JNI bridge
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


#if defined(DIO_ACTIVE) && defined(DIO_STREAMUSB_ACTIVE)


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOANDROIDStreamUSBJNI.h"

#include "ANDROIDJNI.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOANDROIDSTREAMUSBJNI::DIOANDROIDSTREAMUSBJNI()
* @brief      Constructor of class
* @ingroup    PLATFORM_ANDROID
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOANDROIDSTREAMUSBJNI::DIOANDROIDSTREAMUSBJNI()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOANDROIDSTREAMUSBJNI::~DIOANDROIDSTREAMUSBJNI()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ANDROID
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOANDROIDSTREAMUSBJNI::~DIOANDROIDSTREAMUSBJNI()
{
  Close();

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDSTREAMUSBJNI::Open(XDWORD vendorID, XDWORD productID, XSTRING* resource)
* @brief      Open
* @ingroup    PLATFORM_ANDROID
* 
* @param[in]  vendorID : Vendor ID value.
* @param[in]  productID : Product ID value.
* @param[in]  resource : Resource to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMUSBJNI::Open(XDWORD vendorID, XDWORD productID, XSTRING* resource)
{
  JNIEnv*  env           = ANDROIDJNI::GetJNIEnv();
  jobject  activity      = ANDROIDJNI::GetActivity();
  jobject  usbmanager    = NULL;
  jobject  devicemap     = NULL;
  jobject  deviceset     = NULL;
  jobject  iterator      = NULL;
  jobject  usbdevice     = NULL;
  jclass   contextclass  = NULL;
  jclass   managerclass  = NULL;
  jclass   mapclass      = NULL;
  jclass   setclass      = NULL;
  jclass   iteratorclass = NULL;
  jclass   deviceclass   = NULL;
  bool     status        = false;

  if(!env)      return false;
  if(!activity) return false;

  contextclass = env->GetObjectClass(activity);
  if(!contextclass) return false;

  jmethodID getsystemservice = env->GetMethodID(contextclass, "getSystemService", "(Ljava/lang/String;)Ljava/lang/Object;");
  if(!getsystemservice) return false;

  jstring servicename = env->NewStringUTF("usb");
  usbmanager = env->CallObjectMethod(activity, getsystemservice, servicename);
  env->DeleteLocalRef(servicename);
  if(!usbmanager || ANDROIDJNI::CheckJavaException()) return false;

  managerclass = env->GetObjectClass(usbmanager);
  jmethodID getdevicelist = env->GetMethodID(managerclass, "getDeviceList", "()Ljava/util/HashMap;");
  if(!getdevicelist) return false;

  devicemap = env->CallObjectMethod(usbmanager, getdevicelist);
  if(!devicemap) return false;

  mapclass = env->GetObjectClass(devicemap);
  jmethodID values = env->GetMethodID(mapclass, "values", "()Ljava/util/Collection;");
  deviceset = env->CallObjectMethod(devicemap, values);
  if(!deviceset) return false;

  setclass = env->GetObjectClass(deviceset);
  jmethodID iteratorid = env->GetMethodID(setclass, "iterator", "()Ljava/util/Iterator;");
  iterator = env->CallObjectMethod(deviceset, iteratorid);
  if(!iterator) return false;

  iteratorclass = env->GetObjectClass(iterator);
  jmethodID hasnext = env->GetMethodID(iteratorclass, "hasNext", "()Z");
  jmethodID next    = env->GetMethodID(iteratorclass, "next", "()Ljava/lang/Object;");

  deviceclass = env->FindClass("android/hardware/usb/UsbDevice");
  jmethodID getvendor  = env->GetMethodID(deviceclass, "getVendorId", "()I");
  jmethodID getproduct = env->GetMethodID(deviceclass, "getProductId", "()I");
  jmethodID getname    = env->GetMethodID(deviceclass, "getDeviceName", "()Ljava/lang/String;");

  while(env->CallBooleanMethod(iterator, hasnext))
    {
      jobject candidate = env->CallObjectMethod(iterator, next);
      if(!candidate) continue;

      jint vid = env->CallIntMethod(candidate, getvendor);
      jint pid = env->CallIntMethod(candidate, getproduct);

      bool match = false;
      if(vendorID && productID && ((XDWORD)vid == vendorID) && ((XDWORD)pid == productID)) match = true;

      if(!match && resource && !resource->IsEmpty())
        {
          jstring devicename = (jstring)env->CallObjectMethod(candidate, getname);
          if(devicename)
            {
              const char* namestr = env->GetStringUTFChars(devicename, NULL);
              XSTRING     current;
              current = namestr;
              env->ReleaseStringUTFChars(devicename, namestr);
              env->DeleteLocalRef(devicename);
              if(!current.Compare(resource->Get(), true)) match = true;
            }
        }

      if(match)
        {
          usbdevice = candidate;
          break;
        }

      env->DeleteLocalRef(candidate);
    }

  if(!usbdevice) return false;

  jmethodID haspermission = env->GetMethodID(managerclass, "hasPermission", "(Landroid/hardware/usb/UsbDevice;)Z");
  if(!haspermission) return false;
  if(!env->CallBooleanMethod(usbmanager, haspermission, usbdevice)) return false;

  jmethodID opendevice = env->GetMethodID(managerclass, "openDevice", "(Landroid/hardware/usb/UsbDevice;)Landroid/hardware/usb/UsbDeviceConnection;");
  jobject connection = env->CallObjectMethod(usbmanager, opendevice, usbdevice);
  if(!connection || ANDROIDJNI::CheckJavaException()) return false;

  usbconnection = env->NewGlobalRef(connection);

  jmethodID getinterfacecount = env->GetMethodID(deviceclass, "getInterfaceCount", "()I");
  jmethodID getinterface      = env->GetMethodID(deviceclass, "getInterface", "(I)Landroid/hardware/usb/UsbInterface;");
  if(env->CallIntMethod(usbdevice, getinterfacecount) > 0)
    {
      jobject iface = env->CallObjectMethod(usbdevice, getinterface, 0);
      if(iface)
        {
          usbinterface = env->NewGlobalRef(iface);

          jclass ifaceclass = env->GetObjectClass(iface);
          jmethodID getendpointcount = env->GetMethodID(ifaceclass, "getEndpointCount", "()I");
          jmethodID getendpoint      = env->GetMethodID(ifaceclass, "getEndpoint", "(I)Landroid/hardware/usb/UsbEndpoint;");
          jint endpointcount = env->CallIntMethod(iface, getendpointcount);

          for(jint c=0; c<endpointcount; c++)
            {
              jobject endpoint = env->CallObjectMethod(iface, getendpoint, c);
              if(!endpoint) continue;

              jclass endpointclass = env->GetObjectClass(endpoint);
              jmethodID getaddress = env->GetMethodID(endpointclass, "getAddress", "()I");
              jmethodID gettype    = env->GetMethodID(endpointclass, "getType", "()I");
              jmethodID getmax     = env->GetMethodID(endpointclass, "getMaxPacketSize", "()I");

              jint type    = env->CallIntMethod(endpoint, gettype);
              jint address = env->CallIntMethod(endpoint, getaddress);
              jint maxpacket = env->CallIntMethod(endpoint, getmax);

              if(type == 2)
                {
                  if(address & 0x80)
                    {
                      bulkinendpoint    = (XBYTE)address;
                      bulkmaxpacketsize = (XWORD)maxpacket;
                    }
                   else
                    {
                      bulkoutendpoint = (XBYTE)address;
                    }
                }

              env->DeleteLocalRef(endpoint);
            }

          env->DeleteLocalRef(iface);
        }
    }

  status = ClaimInterface(0);

  env->DeleteLocalRef(connection);
  env->DeleteLocalRef(usbdevice);
  env->DeleteLocalRef(iterator);
  env->DeleteLocalRef(deviceset);
  env->DeleteLocalRef(devicemap);
  env->DeleteLocalRef(usbmanager);

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDSTREAMUSBJNI::Close()
* @brief      Close
* @ingroup    PLATFORM_ANDROID
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMUSBJNI::Close()
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();

  if(usbconnection && usbinterface) ReleaseInterface(0);

  if(env && usbconnection)
    {
      jclass connectionclass = env->GetObjectClass((jobject)usbconnection);
      jmethodID closeid = env->GetMethodID(connectionclass, "close", "()V");
      if(closeid) env->CallVoidMethod((jobject)usbconnection, closeid);

      env->DeleteGlobalRef((jobject)usbconnection);
      usbconnection = NULL;
    }

  if(env && usbinterface)
    {
      env->DeleteGlobalRef((jobject)usbinterface);
      usbinterface = NULL;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDSTREAMUSBJNI::ClaimInterface(int interfaceindex)
* @brief      Claim interface
* @ingroup    PLATFORM_ANDROID
* 
* @param[in]  interfaceindex : Interfaceindex value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMUSBJNI::ClaimInterface(int interfaceindex)
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();

  if(!env)            return false;
  if(!usbconnection)  return false;
  if(!usbinterface)   return false;

  jclass connectionclass = env->GetObjectClass((jobject)usbconnection);
  jmethodID claim = env->GetMethodID(connectionclass, "claimInterface", "(Landroid/hardware/usb/UsbInterface;Z)Z");
  if(!claim) return false;

  return env->CallBooleanMethod((jobject)usbconnection, claim, (jobject)usbinterface, JNI_TRUE) ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOANDROIDSTREAMUSBJNI::ReleaseInterface(int interfaceindex)
* @brief      Release interface
* @ingroup    PLATFORM_ANDROID
* 
* @param[in]  interfaceindex : Interfaceindex value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMUSBJNI::ReleaseInterface(int interfaceindex)
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();

  if(!env)            return false;
  if(!usbconnection)  return false;
  if(!usbinterface)   return false;

  jclass connectionclass = env->GetObjectClass((jobject)usbconnection);
  jmethodID release = env->GetMethodID(connectionclass, "releaseInterface", "(Landroid/hardware/usb/UsbInterface;)Z");
  if(!release) return false;

  return env->CallBooleanMethod((jobject)usbconnection, release, (jobject)usbinterface) ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOANDROIDSTREAMUSBJNI::ControlTransfer(XBYTE requesttype, XBYTE request, XWORD value, XWORD index, XBYTE* buffer, XWORD size, int timeout)
* @brief      Control transfer
* @ingroup    PLATFORM_ANDROID
* 
* @param[in]  requesttype : Requesttype value.
* @param[in]  request : Request value.
* @param[in]  value : Value value.
* @param[in]  index : Index value.
* @param[in]  buffer : Buffer to use.
* @param[in]  size : Size value.
* @param[in]  timeout : Timeout value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOANDROIDSTREAMUSBJNI::ControlTransfer(XBYTE requesttype, XBYTE request, XWORD value, XWORD index, XBYTE* buffer, XWORD size, int timeout)
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();
  int     result = -1;

  if(!env)           return -1;
  if(!usbconnection) return -1;

  jbyteArray array = env->NewByteArray(size);
  if(!array) return -1;

  if(buffer && size && !(requesttype & 0x80)) env->SetByteArrayRegion(array, 0, size, (jbyte*)buffer);

  jclass connectionclass = env->GetObjectClass((jobject)usbconnection);
  jmethodID control = env->GetMethodID(connectionclass, "controlTransfer", "(IIII[BII)I");
  if(control) result = env->CallIntMethod((jobject)usbconnection, control, (jint)requesttype, (jint)request, (jint)value, (jint)index, array, (jint)size, (jint)timeout);

  if(buffer && size && (requesttype & 0x80) && (result > 0)) env->GetByteArrayRegion(array, 0, result, (jbyte*)buffer);

  env->DeleteLocalRef(array);

  return result;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOANDROIDSTREAMUSBJNI::BulkTransfer(XBYTE endpoint, XBYTE* buffer, XDWORD size, int timeout)
* @brief      Bulk transfer
* @ingroup    PLATFORM_ANDROID
* 
* @param[in]  endpoint : Endpoint value.
* @param[in]  buffer : Buffer to use.
* @param[in]  size : Size value.
* @param[in]  timeout : Timeout value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOANDROIDSTREAMUSBJNI::BulkTransfer(XBYTE endpoint, XBYTE* buffer, XDWORD size, int timeout)
{
  JNIEnv* env    = ANDROIDJNI::GetJNIEnv();
  int     result = -1;

  if(!env)           return -1;
  if(!usbconnection) return -1;
  if(!usbinterface)  return -1;
  if(!buffer)        return -1;

  jclass ifaceclass = env->GetObjectClass((jobject)usbinterface);
  jmethodID getendpointcount = env->GetMethodID(ifaceclass, "getEndpointCount", "()I");
  jmethodID getendpoint      = env->GetMethodID(ifaceclass, "getEndpoint", "(I)Landroid/hardware/usb/UsbEndpoint;");
  jint endpointcount = env->CallIntMethod((jobject)usbinterface, getendpointcount);
  jobject foundendpoint = NULL;

  for(jint c=0; c<endpointcount; c++)
    {
      jobject candidate = env->CallObjectMethod((jobject)usbinterface, getendpoint, c);
      if(!candidate) continue;

      jclass endpointclass = env->GetObjectClass(candidate);
      jmethodID getaddress = env->GetMethodID(endpointclass, "getAddress", "()I");
      jint address = env->CallIntMethod(candidate, getaddress);
      if((XBYTE)address == endpoint)
        {
          foundendpoint = candidate;
          break;
        }

      env->DeleteLocalRef(candidate);
    }

  if(!foundendpoint) return -1;

  jbyteArray array = env->NewByteArray((jsize)size);
  if(!array)
    {
      env->DeleteLocalRef(foundendpoint);
      return -1;
    }

  if(!(endpoint & 0x80)) env->SetByteArrayRegion(array, 0, (jsize)size, (jbyte*)buffer);

  jclass connectionclass = env->GetObjectClass((jobject)usbconnection);
  jmethodID bulk = env->GetMethodID(connectionclass, "bulkTransfer", "(Landroid/hardware/usb/UsbEndpoint;[BII)I");
  if(bulk) result = env->CallIntMethod((jobject)usbconnection, bulk, foundendpoint, array, (jint)size, (jint)timeout);

  if((endpoint & 0x80) && (result > 0)) env->GetByteArrayRegion(array, 0, result, (jbyte*)buffer);

  env->DeleteLocalRef(array);
  env->DeleteLocalRef(foundendpoint);

  return result;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XBYTE DIOANDROIDSTREAMUSBJNI::GetBulkInEndpoint()
* @brief      Get bulk in endpoint
* @ingroup    PLATFORM_ANDROID
* 
* @return     XBYTE : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XBYTE DIOANDROIDSTREAMUSBJNI::GetBulkInEndpoint()
{
  return bulkinendpoint;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XBYTE DIOANDROIDSTREAMUSBJNI::GetBulkOutEndpoint()
* @brief      Get bulk out endpoint
* @ingroup    PLATFORM_ANDROID
* 
* @return     XBYTE : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XBYTE DIOANDROIDSTREAMUSBJNI::GetBulkOutEndpoint()
{
  return bulkoutendpoint;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XWORD DIOANDROIDSTREAMUSBJNI::GetBulkMaxPacketSize()
* @brief      Get bulk max packet size
* @ingroup    PLATFORM_ANDROID
* 
* @return     XWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XWORD DIOANDROIDSTREAMUSBJNI::GetBulkMaxPacketSize()
{
  return bulkmaxpacketsize;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOANDROIDSTREAMUSBJNI::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_ANDROID
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOANDROIDSTREAMUSBJNI::Clean()
{
  usbconnection     = NULL;
  usbinterface      = NULL;
  bulkinendpoint    = 0x81;
  bulkoutendpoint   = 0x02;
  bulkmaxpacketsize = 512;
}


#endif
