/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOESP32StreamBluetooth.cpp
* 
* @class      DIOESP32STREAMBLUETOOTH
* @brief      ESP32 classic Bluetooth serial stream
* @ingroup    PLATFORM_ESP32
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

#ifdef DIO_STREAMBLUETOOTH_ACTIVE

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOESP32StreamBluetooth.h"

#include <string.h>

#include "XFactory.h"
#include "XBuffer.h"
#include "XTimer.h"

#include "DIOStream_XEvent.h"
#include "DIOStreamBluetoothConfig.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32STREAMBLUETOOTH::DIOESP32STREAMBLUETOOTH()
* @brief      Constructor of class
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32STREAMBLUETOOTH::DIOESP32STREAMBLUETOOTH() : DIOSTREAMBLUETOOTH()
{
  Clean();

  threadconnection = CREATEXTHREAD(XTHREADGROUPID_DIOSTREAMBLUETOOTH, NL("DIOESP32STREAMBLUETOOTH::DIOESP32STREAMBLUETOOTH"), ThreadConnection, (void*)this);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32STREAMBLUETOOTH::~DIOESP32STREAMBLUETOOTH()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32STREAMBLUETOOTH::~DIOESP32STREAMBLUETOOTH()
{
  if(isopen) Close();

  if(threadconnection) DELETEXTHREAD(XTHREADGROUPID_DIOSTREAMBLUETOOTH, threadconnection);

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMBLUETOOTH::Open()
* @brief      Open the stream
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMBLUETOOTH::Open()
{
  if(!config)           return false;
  if(!threadconnection) return false;
  if(!inbuffer)         return false;
  if(!outbuffer)        return false;

  if(isopen) Close();

  ResetXBuffers();
  ResetConnectionStatistics();

  SetIsRefusedConnection(false);

  XBYTE localMAC[6];
  if(!DIOESP32BLUETOOTH::GetLocalMAC(localMAC)) return false;
  config->GetLocalMAC()->Set(localMAC);

  if(!config->IsServer() && config->GetRemoteMAC()->IsZero()) return false;

  if(!DIOESP32BLUETOOTH::SPP_Open(config->IsServer(), config->GetRemoteMAC()->Get(), config->GetRemoteChannel(), config->GetPIN())) return false;

  isopen = true;
  status = DIOSTREAMSTATUS_GETTINGCONNECTION;

  if(xtimerconnection) xtimerconnection->Reset();

  if(!threadconnection->Ini())
    {
      Close();
      return false;
    }

  DIOSTREAM_XEVENT xevent(this, DIOSTREAM_XEVENT_TYPE_GETTINGCONNECTION);
  xevent.SetDIOStream(this);
  PostEvent(&xevent);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMBLUETOOTH::Disconnect()
* @brief      Disconnect the stream
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMBLUETOOTH::Disconnect()
{
  if(!isopen) return false;
  if(status == DIOSTREAMSTATUS_DISCONNECTED) return true;

  DIOESP32BLUETOOTH::SPP_Close();

  DIOSTREAM_XEVENT xevent(this, DIOSTREAM_XEVENT_TYPE_DISCONNECTED);
  xevent.SetDIOStream(this);
  PostEvent(&xevent);

  threadconnection->Run(false);
  status = DIOSTREAMSTATUS_DISCONNECTED;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMBLUETOOTH::Close()
* @brief      Close the stream
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMBLUETOOTH::Close()
{
  if(!threadconnection) return false;

  if(isopen) Disconnect();

  threadconnection->End();

  isopen = false;
  status = DIOSTREAMSTATUS_DISCONNECTED;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32STREAMBLUETOOTH::ThreadConnection(void* param)
* @brief      Exchange the stream data
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  param : param value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32STREAMBLUETOOTH::ThreadConnection(void* param)
{
  DIOESP32STREAMBLUETOOTH* diostream = (DIOESP32STREAMBLUETOOTH*)param;
  if(!diostream || !diostream->isopen) return;

  DIOESP32BLUETOOTH_STATE state = DIOESP32BLUETOOTH::SPP_GetState();

  if(diostream->status == DIOSTREAMSTATUS_GETTINGCONNECTION)
    {
      if(state == DIOESP32BLUETOOTH_STATE_CONNECTED)
        {
          diostream->status = DIOSTREAMSTATUS_CONNECTED;

          DIOSTREAM_XEVENT xevent(diostream, DIOSTREAM_XEVENT_TYPE_CONNECTED);
          xevent.SetDIOStream(diostream);
          diostream->PostEvent(&xevent);
        }
       else
        {
          if(state == DIOESP32BLUETOOTH_STATE_CONNECTING)
            {
              return;
            }

          diostream->Disconnect();
          return;
        }
    }

  if(!diostream->IsBlockRead() && !diostream->inbuffer->IsBlocked())
    {
      XDWORD size = DIOESP32BLUETOOTH::SPP_Read(diostream->buffer, sizeof(diostream->buffer));
      if(size) diostream->inbuffer->Add(diostream->buffer, size);
    }

  if(state != DIOESP32BLUETOOTH_STATE_CONNECTED)
    {
      diostream->Disconnect();
      return;
    }

  if(!diostream->IsBlockWrite() && !diostream->outbuffer->IsBlocked())
    {
      XDWORD size = diostream->outbuffer->GetSize();
      if(size)
        {
          size = DIOESP32BLUETOOTH::SPP_Write(diostream->outbuffer->Get(), size);
          if(size) diostream->outbuffer->Extract(NULL, 0, size);
        }
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32STREAMBLUETOOTH::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32STREAMBLUETOOTH::Clean()
{
  threadconnection = NULL;
  isopen           = false;
  memset(buffer, 0, sizeof(buffer));
}


#endif
