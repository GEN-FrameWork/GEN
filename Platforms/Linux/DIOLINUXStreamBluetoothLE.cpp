/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOLINUXStreamBluetoothLE.cpp
* 
* @class      DIOLINUXSTREAMBLUETOOTHLE
* @brief      LINUX Data Input/Output Stream Bluetooth LE class
* @ingroup    PLATFORM_LINUX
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

#include "DIOLINUXStreamBluetoothLE.h"

#include "XFactory.h"
#include "XBuffer.h"
#include "XSleep.h"
#include "XTrace.h"

#include "DIOStreamBluetoothLEConfig.h"
#include "DIOStream_XEvent.h"

#include "DIOLINUXDBusBlueZ.h"
#include "DIOLINUXDBus.h"
#include "DIOLINUXDBus_XEvent.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXSTREAMBLUETOOTHLE::DIOLINUXSTREAMBLUETOOTHLE() : DIOSTREAMBLUETOOTHLE()
* @brief      Constructor of class
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXSTREAMBLUETOOTHLE::DIOLINUXSTREAMBLUETOOTHLE() : DIOSTREAMBLUETOOTHLE()
{
  Clean();

  threadconnection = CREATEXTHREAD(XTHREADGROUPID_DIOSTREAMBLUETOOTH, NL("DIOLINUXSTREAMBLUETOOTHLE::DIOLINUXSTREAMBLUETOOTHLE"), ThreadConnection, (void*)this);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXSTREAMBLUETOOTHLE::~DIOLINUXSTREAMBLUETOOTHLE()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXSTREAMBLUETOOTHLE::~DIOLINUXSTREAMBLUETOOTHLE()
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
* @fn         bool DIOLINUXSTREAMBLUETOOTHLE::Open()
* @brief      Open
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXSTREAMBLUETOOTHLE::Open()
{
  XSTRING macstring;

  if(!config) return false;
  if(!threadconnection) return false;

  if(!config->GetRemoteMAC()->GetXString(macstring)) return false;
  if(config->GetCharacteristicUUID()->IsEmpty()) return false;

  status = DIOSTREAMSTATUS_GETTINGCONNECTION;

  dbusbluez = GEN_NEW DIOLINUXDBUSBLUEZ();
  if(!dbusbluez) return false;

  if(!dbusbluez->Ini())
    {
      Close();
      return false;
    }

  SubscribeEvent(DIOLINUXDBUS_XEVENT_TYPE_SIGNAL, dbusbluez->GetDBus());

  if(!dbusbluez->FindDeviceByAddress(macstring.Get(), devicepath))
    {
      dbusbluez->Adapter_StartDiscovery();
      GEN_XSLEEP.MilliSeconds(2000);
      dbusbluez->Adapter_StopDiscovery();

      if(!dbusbluez->FindDeviceByAddress(macstring.Get(), devicepath))
        {
          Close();
          return false;
        }
    }

  if(!dbusbluez->Device_Connect(devicepath.Get()))
    {
      Close();
      return false;
    }

  if(!dbusbluez->Device_WaitServicesResolved(devicepath.Get(), config->GetConnectTimeout()))
    {
      Close();
      return false;
    }

  if(!dbusbluez->FindCharacteristic(devicepath.Get(), config->GetServiceUUID()->Get(), config->GetCharacteristicUUID()->Get(), characteristicpath))
    {
      Close();
      return false;
    }

  if(dbusbluez->Gatt_HasNotify(characteristicpath.Get()))
    {
      if(!dbusbluez->Gatt_StartNotify(characteristicpath.Get()))
        {
          Close();
          return false;
        }
    }
   else
    {
      XBUFFER value;

      if(!dbusbluez->Gatt_Read(characteristicpath.Get(), value))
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
* @fn         bool DIOLINUXSTREAMBLUETOOTHLE::Disconnect()
* @brief      Disconnect
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXSTREAMBLUETOOTHLE::Disconnect()
{
  if((GetStatus() == DIOSTREAMSTATUS_GETTINGCONNECTION) || (GetStatus() == DIOSTREAMSTATUS_CONNECTED))
    {
      return Close();
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXSTREAMBLUETOOTHLE::Close()
* @brief      Close
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXSTREAMBLUETOOTHLE::Close()
{
  if(threadconnection) threadconnection->End();

  if(dbusbluez)
    {
      if(dbusbluez->GetDBus()) UnSubscribeEvent(DIOLINUXDBUS_XEVENT_TYPE_SIGNAL, dbusbluez->GetDBus());

      if(!characteristicpath.IsEmpty()) dbusbluez->Gatt_StopNotify(characteristicpath.Get());
      if(!devicepath.IsEmpty())         dbusbluez->Device_Disconnect(devicepath.Get());

      dbusbluez->End();
      GEN_DELETE dbusbluez;
      dbusbluez = NULL;
    }

  status = DIOSTREAMSTATUS_DISCONNECTED;

  devicepath.Empty();
  characteristicpath.Empty();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOLINUXSTREAMBLUETOOTHLE::HandleEvent(XEVENT* xevent)
* @brief      Handle event
* @ingroup    PLATFORM_LINUX
*
* @param[in]  xevent : xevent pointer to use.
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXSTREAMBLUETOOTHLE::HandleEvent(XEVENT* xevent)
{
  DIOLINUXDBUS_XEVENT* dbusevent;
  XSTRING              iface;
  DIOLINUXDBUS_PROPERTIES properties;
  XBUFFER              value;

  if(!xevent) return;
  if(xevent->GetEventFamily() != XEVENT_TYPE_LINUX_DBUS) return;

  dbusevent = (DIOLINUXDBUS_XEVENT*)xevent;
  if(!dbusevent->GetMessage()) return;
  if(!dbusevent->GetPath()) return;

  if(!DIOLINUXDBUS::ParsePropertiesChanged((*dbusevent->GetMessage()), iface, properties)) return;

  if((!devicepath.IsEmpty()) && (dbusevent->GetPath()->Compare(devicepath) == 0) && (iface.Compare(DIOLINUXDBUSBLUEZ_IFACE_DEVICE, true) == 0))
    {
      bool connected = true;

      if(properties.Get(NL("Connected"), connected) && !connected)
        {
          status = DIOSTREAMSTATUS_DISCONNECTED;
        }

      return;
    }

  if(characteristicpath.IsEmpty()) return;
  if(dbusevent->GetPath()->Compare(characteristicpath) != 0) return;
  if(iface.Compare(DIOLINUXDBUSBLUEZ_IFACE_GATTCHAR, true) != 0) return;

  if(properties.Get(NL("Value"), value))
    {
      if(inbuffer) inbuffer->Add(value);
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOLINUXSTREAMBLUETOOTHLE::ThreadConnection(void* param)
* @brief      Thread connection
* @ingroup    PLATFORM_LINUX
*
* @param[in]  param : param pointer to use.
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXSTREAMBLUETOOTHLE::ThreadConnection(void* param)
{
  DIOLINUXSTREAMBLUETOOTHLE* diostream = (DIOLINUXSTREAMBLUETOOTHLE*)param;
  if(!diostream) return;

  if(diostream->outbuffer && diostream->dbusbluez && !diostream->characteristicpath.IsEmpty())
    {
      XDWORD size = diostream->outbuffer->GetSize();
      if(size)
        {
          XBUFFER data;

          diostream->outbuffer->SetBlocked(true);
          data.Add(diostream->outbuffer->Get(), size);
          diostream->outbuffer->SetBlocked(false);

          if(diostream->dbusbluez->Gatt_Write(diostream->characteristicpath.Get(), data))
            {
              diostream->outbuffer->Extract(NULL, 0, size);
            }
        }
    }

  GEN_XSLEEP.MilliSeconds(20);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOLINUXSTREAMBLUETOOTHLE::Clean()
* @brief      Clean
* @ingroup    PLATFORM_LINUX
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXSTREAMBLUETOOTHLE::Clean()
{
  dbusbluez              = NULL;
  threadconnection   = NULL;
  devicepath.Empty();
  characteristicpath.Empty();
}


#endif
