/**-------------------------------------------------------------------------------------------------------------------
*
* @file       DIOANDROIDStreamBluetooth.cpp
*
* @class      DIOANDROIDSTREAMBLUETOOTH
* @brief      ANDROID Data Input/Output Stream Bluetooth class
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

#include "DIOANDROIDStreamBluetooth.h"

#include "XFactory.h"
#include "XSleep.h"
#include "XThreadCollected.h"

#include "ANDROIDJNI.h"
#include "DIOANDROIDStreamBluetoothJNI.h"
#include "DIOStreamBluetoothConfig.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOANDROIDSTREAMBLUETOOTH::DIOANDROIDSTREAMBLUETOOTH()
* @brief      Constructor of class
* @ingroup    PLATFORM_ANDROID
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOANDROIDSTREAMBLUETOOTH::DIOANDROIDSTREAMBLUETOOTH() : DIOSTREAMBLUETOOTH()
{
  Clean();

  threadconnection = CREATEXTHREAD(XTHREADGROUPID_DIOSTREAMBLUETOOTH, NL("DIOANDROIDSTREAMBLUETOOTH::DIOANDROIDSTREAMBLUETOOTH"), ThreadConnection, (void*)this);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOANDROIDSTREAMBLUETOOTH::~DIOANDROIDSTREAMBLUETOOTH()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ANDROID
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOANDROIDSTREAMBLUETOOTH::~DIOANDROIDSTREAMBLUETOOTH()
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
* @fn         bool DIOANDROIDSTREAMBLUETOOTH::Open()
* @brief      Open
* @ingroup    PLATFORM_ANDROID
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTH::Open()
{
  if(!threadconnection) return false;
  if(!config)           return false;
  if(!DIOANDROIDSTREAMBLUETOOTHJNI::IsReady()) return false;

  closerrequested = false;
  status          = DIOSTREAMSTATUS_GETTINGCONNECTION;

  ResetXBuffers();

  return threadconnection->Ini();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTH::Disconnect()
* @brief      Disconnect
* @ingroup    PLATFORM_ANDROID
*
* @return     bool : true if the condition is met; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTH::Disconnect()
{
  if((GetStatus() == DIOSTREAMSTATUS_GETTINGCONNECTION) || (GetStatus() == DIOSTREAMSTATUS_CONNECTED))
    {
      closerrequested = true;
      CloseJavaSockets();

      int waited = 0;
      while((GetStatus() != DIOSTREAMSTATUS_DISCONNECTED) && (waited < 200))
        {
          GEN_XSLEEP.MilliSeconds(10);
          waited++;
        }

      status = DIOSTREAMSTATUS_DISCONNECTED;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTH::Close()
* @brief      Close
* @ingroup    PLATFORM_ANDROID
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTH::Close()
{
  if(!threadconnection) return false;

  closerrequested = true;
  CloseJavaSockets();

  threadconnection->End();

  status = DIOSTREAMSTATUS_DISCONNECTED;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTH::ConnectClient()
* @brief      Connect client
* @ingroup    PLATFORM_ANDROID
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTH::ConnectClient()
{
  JNIEnv* env     = ANDROIDJNI::GetJNIEnv();
  jobject adapter = DIOANDROIDSTREAMBLUETOOTHJNI::GetAdapter();
  jobject uuid    = NULL;
  jobject device  = NULL;
  XSTRING mac;

  if(!env || !adapter || !config) 
    {
      if(adapter) DIOANDROIDSTREAMBLUETOOTHJNI::Release(adapter);
      return false;
    }

  config->GetRemoteMAC()->GetXString(mac);
  if(mac.IsEmpty() || config->GetRemoteMAC()->IsZero())
    {
      DIOANDROIDSTREAMBLUETOOTHJNI::Release(adapter);
      return false;
    }

  jclass    adapterclass = env->GetObjectClass(adapter);
  jmethodID canceldisc   = adapterclass ? env->GetMethodID(adapterclass, "cancelDiscovery", "()Z") : NULL;
  jmethodID getremote    = adapterclass ? env->GetMethodID(adapterclass, "getRemoteDevice", "(Ljava/lang/String;)Landroid/bluetooth/BluetoothDevice;") : NULL;

  if(canceldisc) env->CallBooleanMethod(adapter, canceldisc);
  DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending();

  if(!getremote || DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending())
    {
      if(adapterclass) env->DeleteLocalRef(adapterclass);
      DIOANDROIDSTREAMBLUETOOTHJNI::Release(adapter);
      return false;
    }

  jstring jmac = DIOANDROIDSTREAMBLUETOOTHJNI::NewJString(mac);
  device = env->CallObjectMethod(adapter, getremote, jmac);
  if(jmac) env->DeleteLocalRef(jmac);
  if(adapterclass) env->DeleteLocalRef(adapterclass);
  DIOANDROIDSTREAMBLUETOOTHJNI::Release(adapter);

  if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending() || !device) return false;

  jobject globaldevice = env->NewGlobalRef(device);
  env->DeleteLocalRef(device);

  if(!EnsureBond(globaldevice) || closerrequested)
    {
      DIOANDROIDSTREAMBLUETOOTHJNI::Release(globaldevice);
      return false;
    }

  uuid = DIOANDROIDSTREAMBLUETOOTHJNI::CreateSPPUUID();
  if(!uuid)
    {
      DIOANDROIDSTREAMBLUETOOTHJNI::Release(globaldevice);
      return false;
    }

  jclass    deviceclass = env->GetObjectClass(globaldevice);
  jmethodID createsock  = deviceclass ? env->GetMethodID(deviceclass, "createRfcommSocketToServiceRecord", "(Ljava/util/UUID;)Landroid/bluetooth/BluetoothSocket;") : NULL;
  jobject   localsocket = createsock ? env->CallObjectMethod(globaldevice, createsock, uuid) : NULL;

  if(deviceclass) env->DeleteLocalRef(deviceclass);
  DIOANDROIDSTREAMBLUETOOTHJNI::Release(uuid);
  DIOANDROIDSTREAMBLUETOOTHJNI::Release(globaldevice);

  if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending() || !localsocket) return false;

  javasocket = env->NewGlobalRef(localsocket);
  env->DeleteLocalRef(localsocket);

  jclass    socketclass = env->GetObjectClass((jobject)javasocket);
  jmethodID connect     = socketclass ? env->GetMethodID(socketclass, "connect", "()V") : NULL;
  jmethodID getinput    = socketclass ? env->GetMethodID(socketclass, "getInputStream", "()Ljava/io/InputStream;") : NULL;
  jmethodID getoutput   = socketclass ? env->GetMethodID(socketclass, "getOutputStream", "()Ljava/io/OutputStream;") : NULL;

  if(connect) env->CallVoidMethod((jobject)javasocket, connect);

  if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending() || closerrequested)
    {
      if(socketclass) env->DeleteLocalRef(socketclass);
      CloseJavaSockets();
      SetIsRefusedConnection(true);
      return false;
    }

  jobject localinput  = getinput  ? env->CallObjectMethod((jobject)javasocket, getinput)  : NULL;
  jobject localoutput = getoutput ? env->CallObjectMethod((jobject)javasocket, getoutput) : NULL;

  if(socketclass) env->DeleteLocalRef(socketclass);

  if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending() || !localinput || !localoutput)
    {
      if(localinput)  env->DeleteLocalRef(localinput);
      if(localoutput) env->DeleteLocalRef(localoutput);
      CloseJavaSockets();
      return false;
    }

  javainput  = env->NewGlobalRef(localinput);
  javaoutput = env->NewGlobalRef(localoutput);
  env->DeleteLocalRef(localinput);
  env->DeleteLocalRef(localoutput);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTH::AcceptServer()
* @brief      Accept server
* @ingroup    PLATFORM_ANDROID
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTH::AcceptServer()
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();
  if(!env) return false;

  if(!javaserversocket)
    {
      jobject adapter = DIOANDROIDSTREAMBLUETOOTHJNI::GetAdapter();
      jobject uuid    = DIOANDROIDSTREAMBLUETOOTHJNI::CreateSPPUUID();
      XSTRING name;

      if(!adapter || !uuid)
        {
          if(adapter) DIOANDROIDSTREAMBLUETOOTHJNI::Release(adapter);
          if(uuid)    DIOANDROIDSTREAMBLUETOOTHJNI::Release(uuid);
          return false;
        }

      name.Set("GENSPP");

      jclass    adapterclass = env->GetObjectClass(adapter);
      jmethodID listen       = adapterclass ? env->GetMethodID(adapterclass, "listenUsingRfcommWithServiceRecord", "(Ljava/lang/String;Ljava/util/UUID;)Landroid/bluetooth/BluetoothServerSocket;") : NULL;
      jstring   jname        = DIOANDROIDSTREAMBLUETOOTHJNI::NewJString(name);
      jobject   localsocket  = listen ? env->CallObjectMethod(adapter, listen, jname, uuid) : NULL;

      if(jname) env->DeleteLocalRef(jname);
      if(adapterclass) env->DeleteLocalRef(adapterclass);
      DIOANDROIDSTREAMBLUETOOTHJNI::Release(adapter);
      DIOANDROIDSTREAMBLUETOOTHJNI::Release(uuid);

      if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending() || !localsocket) return false;

      javaserversocket = env->NewGlobalRef(localsocket);
      env->DeleteLocalRef(localsocket);
    }

  jclass    serverclass = env->GetObjectClass((jobject)javaserversocket);
  jmethodID accept      = serverclass ? env->GetMethodID(serverclass, "accept", "()Landroid/bluetooth/BluetoothSocket;") : NULL;
  jobject   localsocket = accept ? env->CallObjectMethod((jobject)javaserversocket, accept) : NULL;

  if(serverclass) env->DeleteLocalRef(serverclass);

  if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending() || !localsocket || closerrequested)
    {
      if(localsocket) env->DeleteLocalRef(localsocket);
      return false;
    }

  javasocket = env->NewGlobalRef(localsocket);
  env->DeleteLocalRef(localsocket);

  jclass    socketclass = env->GetObjectClass((jobject)javasocket);
  jmethodID getinput    = socketclass ? env->GetMethodID(socketclass, "getInputStream", "()Ljava/io/InputStream;") : NULL;
  jmethodID getoutput   = socketclass ? env->GetMethodID(socketclass, "getOutputStream", "()Ljava/io/OutputStream;") : NULL;
  jobject   localinput  = getinput  ? env->CallObjectMethod((jobject)javasocket, getinput)  : NULL;
  jobject   localoutput = getoutput ? env->CallObjectMethod((jobject)javasocket, getoutput) : NULL;

  if(socketclass) env->DeleteLocalRef(socketclass);

  if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending() || !localinput || !localoutput)
    {
      if(localinput)  env->DeleteLocalRef(localinput);
      if(localoutput) env->DeleteLocalRef(localoutput);
      CloseJavaSockets();
      return false;
    }

  javainput  = env->NewGlobalRef(localinput);
  javaoutput = env->NewGlobalRef(localoutput);
  env->DeleteLocalRef(localinput);
  env->DeleteLocalRef(localoutput);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTH::PumpIO()
* @brief      Pump IO
* @ingroup    PLATFORM_ANDROID
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTH::PumpIO()
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();
  if(!env || !javainput || !javaoutput) return false;

  if(!IsBlockRead())
    {
      jclass    inputclass = env->GetObjectClass((jobject)javainput);
      jmethodID available  = inputclass ? env->GetMethodID(inputclass, "available", "()I") : NULL;
      jmethodID read       = inputclass ? env->GetMethodID(inputclass, "read", "([B)I") : NULL;
      jint      pending    = available ? env->CallIntMethod((jobject)javainput, available) : 0;

      if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending())
        {
          if(inputclass) env->DeleteLocalRef(inputclass);
          return false;
        }

      if(read && (pending > 0))
        {
          if(pending > DIOSTREAM_MAXBUFFER) pending = DIOSTREAM_MAXBUFFER;

          jbyteArray buffer = env->NewByteArray(pending);
          jint       size   = env->CallIntMethod((jobject)javainput, read, buffer);

          if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending() || (size <= 0))
            {
              if(buffer) env->DeleteLocalRef(buffer);
              if(inputclass) env->DeleteLocalRef(inputclass);
              return false;
            }

          XBYTE* bytes = (XBYTE*)env->GetByteArrayElements(buffer, NULL);
          if(bytes)
            {
              inbuffer->Add(bytes, (XDWORD)size);
              env->ReleaseByteArrayElements(buffer, (jbyte*)bytes, JNI_ABORT);
            }

          env->DeleteLocalRef(buffer);
        }

      if(inputclass) env->DeleteLocalRef(inputclass);
    }

  if(!IsBlockWrite() && outbuffer->GetSize())
    {
      int esize = (int)outbuffer->GetSize();
      if(esize > DIOSTREAM_MAXBUFFER) esize = DIOSTREAM_MAXBUFFER;

      jclass     outputclass = env->GetObjectClass((jobject)javaoutput);
      jmethodID  write       = outputclass ? env->GetMethodID(outputclass, "write", "([BII)V") : NULL;
      jmethodID  flush       = outputclass ? env->GetMethodID(outputclass, "flush", "()V") : NULL;
      jbyteArray buffer      = env->NewByteArray(esize);

      outbuffer->SetBlocked(true);
      env->SetByteArrayRegion(buffer, 0, esize, (jbyte*)outbuffer->Get());
      outbuffer->SetBlocked(false);

      if(write) env->CallVoidMethod((jobject)javaoutput, write, buffer, 0, esize);
      if(flush) env->CallVoidMethod((jobject)javaoutput, flush);

      env->DeleteLocalRef(buffer);
      if(outputclass) env->DeleteLocalRef(outputclass);

      if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending()) return false;

      outbuffer->Extract(NULL, 0, (XDWORD)esize);
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOANDROIDSTREAMBLUETOOTH::EnsureBond(void* javadevice)
* @brief      Ensure bond
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  javadevice : Java BluetoothDevice global reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOANDROIDSTREAMBLUETOOTH::EnsureBond(void* javadevice)
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();
  if(!env || !javadevice) return false;

  jclass    deviceclass = env->GetObjectClass((jobject)javadevice);
  jmethodID getbond     = deviceclass ? env->GetMethodID(deviceclass, "getBondState", "()I") : NULL;
  jmethodID createbond  = deviceclass ? env->GetMethodID(deviceclass, "createBond", "()Z") : NULL;
  jint      bondstate   = getbond ? env->CallIntMethod((jobject)javadevice, getbond) : DIOANDROIDSTREAMBLUETOOTHJNI_BONDNONE;

  if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending())
    {
      if(deviceclass) env->DeleteLocalRef(deviceclass);
      return false;
    }

  if(bondstate == DIOANDROIDSTREAMBLUETOOTHJNI_BONDBONDED)
    {
      if(deviceclass) env->DeleteLocalRef(deviceclass);
      return true;
    }

  if(createbond) env->CallBooleanMethod((jobject)javadevice, createbond);
  if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending())
    {
      if(deviceclass) env->DeleteLocalRef(deviceclass);
      return false;
    }

  int waited = 0;
  while((waited < 200) && !closerrequested)
    {
      bondstate = getbond ? env->CallIntMethod((jobject)javadevice, getbond) : DIOANDROIDSTREAMBLUETOOTHJNI_BONDNONE;
      if(DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending()) break;
      if(bondstate == DIOANDROIDSTREAMBLUETOOTHJNI_BONDBONDED)
        {
          if(deviceclass) env->DeleteLocalRef(deviceclass);
          return true;
        }
      if((bondstate == DIOANDROIDSTREAMBLUETOOTHJNI_BONDNONE) && (waited > 20)) break;

      GEN_XSLEEP.MilliSeconds(100);
      waited++;
    }

  if(deviceclass) env->DeleteLocalRef(deviceclass);

  return (bondstate == DIOANDROIDSTREAMBLUETOOTHJNI_BONDBONDED);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOANDROIDSTREAMBLUETOOTH::CloseJavaSockets()
* @brief      Close java sockets
* @ingroup    PLATFORM_ANDROID
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOANDROIDSTREAMBLUETOOTH::CloseJavaSockets()
{
  JNIEnv* env = ANDROIDJNI::GetJNIEnv();

  if(env)
    {
      if(javainput)
        {
          jclass    inputclass = env->GetObjectClass((jobject)javainput);
          jmethodID closeinput = inputclass ? env->GetMethodID(inputclass, "close", "()V") : NULL;
          if(closeinput) env->CallVoidMethod((jobject)javainput, closeinput);
          DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending();
          if(inputclass) env->DeleteLocalRef(inputclass);
        }

      if(javaoutput)
        {
          jclass    outputclass = env->GetObjectClass((jobject)javaoutput);
          jmethodID closeoutput = outputclass ? env->GetMethodID(outputclass, "close", "()V") : NULL;
          if(closeoutput) env->CallVoidMethod((jobject)javaoutput, closeoutput);
          DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending();
          if(outputclass) env->DeleteLocalRef(outputclass);
        }

      if(javasocket)
        {
          jclass    socketclass = env->GetObjectClass((jobject)javasocket);
          jmethodID closesocket = socketclass ? env->GetMethodID(socketclass, "close", "()V") : NULL;
          if(closesocket) env->CallVoidMethod((jobject)javasocket, closesocket);
          DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending();
          if(socketclass) env->DeleteLocalRef(socketclass);
        }

      if(javaserversocket)
        {
          jclass    serverclass = env->GetObjectClass((jobject)javaserversocket);
          jmethodID closeserver = serverclass ? env->GetMethodID(serverclass, "close", "()V") : NULL;
          if(closeserver) env->CallVoidMethod((jobject)javaserversocket, closeserver);
          DIOANDROIDSTREAMBLUETOOTHJNI::ExceptionPending();
          if(serverclass) env->DeleteLocalRef(serverclass);
        }
    }

  if(javainput)
    {
      DIOANDROIDSTREAMBLUETOOTHJNI::Release((jobject)javainput);
      javainput = NULL;
    }

  if(javaoutput)
    {
      DIOANDROIDSTREAMBLUETOOTHJNI::Release((jobject)javaoutput);
      javaoutput = NULL;
    }

  if(javasocket)
    {
      DIOANDROIDSTREAMBLUETOOTHJNI::Release((jobject)javasocket);
      javasocket = NULL;
    }

  if(javaserversocket)
    {
      DIOANDROIDSTREAMBLUETOOTHJNI::Release((jobject)javaserversocket);
      javaserversocket = NULL;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOANDROIDSTREAMBLUETOOTH::ThreadConnection(void* param)
* @brief      Thread connection
* @ingroup    PLATFORM_ANDROID
*
* @param[in]  param : Param pointer to use.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOANDROIDSTREAMBLUETOOTH::ThreadConnection(void* param)
{
  DIOANDROIDSTREAMBLUETOOTH* diostream = (DIOANDROIDSTREAMBLUETOOTH*)param;
  if(!diostream) return;

  if(diostream->closerrequested)
    {
      diostream->status = DIOSTREAMSTATUS_DISCONNECTED;
      return;
    }

  if(diostream->GetStatus() == DIOSTREAMSTATUS_GETTINGCONNECTION)
    {
      bool connected = false;

      if(diostream->config && diostream->config->IsServer()) connected = diostream->AcceptServer();
       else                                                   connected = diostream->ConnectClient();

      if(diostream->closerrequested)
        {
          diostream->CloseJavaSockets();
          diostream->status = DIOSTREAMSTATUS_DISCONNECTED;
          return;
        }

      if(connected) diostream->status = DIOSTREAMSTATUS_CONNECTED;
       else         diostream->status = DIOSTREAMSTATUS_DISCONNECTED;

      return;
    }

  if(diostream->GetStatus() == DIOSTREAMSTATUS_CONNECTED)
    {
      if(!diostream->PumpIO())
        {
          diostream->CloseJavaSockets();
          diostream->status = DIOSTREAMSTATUS_DISCONNECTED;
        }
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOANDROIDSTREAMBLUETOOTH::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_ANDROID
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOANDROIDSTREAMBLUETOOTH::Clean()
{
  threadconnection  = NULL;
  javasocket        = NULL;
  javaserversocket  = NULL;
  javainput         = NULL;
  javaoutput        = NULL;
  closerrequested   = false;
}


#endif
