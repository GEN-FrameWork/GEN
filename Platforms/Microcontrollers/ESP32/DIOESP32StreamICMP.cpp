/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOESP32StreamICMP.cpp
* 
* @class      DIOESP32STREAMICMP
* @brief      ESP32 ICMP stream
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

#ifdef DIO_STREAMICMP_ACTIVE

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOESP32StreamICMP.h"

#include <string.h>

#include "XFactory.h"
#include "XBuffer.h"

#include "DIOIP.h"
#include "DIOURL.h"
#include "DIOStream_XEvent.h"
#include "DIOStreamICMPConfig.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32STREAMICMP::DIOESP32STREAMICMP()
* @brief      Constructor of class
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32STREAMICMP::DIOESP32STREAMICMP() : DIOSTREAMICMP(), XFSMACHINE(0)
{
  Clean();

  AddState( DIOESP32ICMPFSMSTATE_NONE,
            DIOESP32ICMPFSMEVENT_GETTINGCONNECTION, DIOESP32ICMPFSMSTATE_GETTINGCONNECTION,
            DIOESP32ICMPFSMEVENT_CONNECTED, DIOESP32ICMPFSMSTATE_CONNECTED,
            DIOESP32ICMPFSMEVENT_WAITINGTOREAD, DIOESP32ICMPFSMSTATE_WAITINGTOREAD,
            DIOESP32ICMPFSMEVENT_DISCONNECTING, DIOESP32ICMPFSMSTATE_DISCONNECTING,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOESP32ICMPFSMSTATE_GETTINGCONNECTION,
            DIOESP32ICMPFSMEVENT_CONNECTED, DIOESP32ICMPFSMSTATE_CONNECTED,
            DIOESP32ICMPFSMEVENT_WAITINGTOREAD, DIOESP32ICMPFSMSTATE_WAITINGTOREAD,
            DIOESP32ICMPFSMEVENT_DISCONNECTING, DIOESP32ICMPFSMSTATE_DISCONNECTING,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOESP32ICMPFSMSTATE_CONNECTED,
            DIOESP32ICMPFSMEVENT_GETTINGCONNECTION, DIOESP32ICMPFSMSTATE_GETTINGCONNECTION,
            DIOESP32ICMPFSMEVENT_WAITINGTOREAD, DIOESP32ICMPFSMSTATE_WAITINGTOREAD,
            DIOESP32ICMPFSMEVENT_DISCONNECTING, DIOESP32ICMPFSMSTATE_DISCONNECTING,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOESP32ICMPFSMSTATE_WAITINGTOREAD,
            DIOESP32ICMPFSMEVENT_GETTINGCONNECTION, DIOESP32ICMPFSMSTATE_GETTINGCONNECTION,
            DIOESP32ICMPFSMEVENT_CONNECTED, DIOESP32ICMPFSMSTATE_CONNECTED,
            DIOESP32ICMPFSMEVENT_DISCONNECTING, DIOESP32ICMPFSMSTATE_DISCONNECTING,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOESP32ICMPFSMSTATE_DISCONNECTING,
            DIOESP32ICMPFSMEVENT_GETTINGCONNECTION, DIOESP32ICMPFSMSTATE_GETTINGCONNECTION,
            DIOESP32ICMPFSMEVENT_CONNECTED, DIOESP32ICMPFSMSTATE_CONNECTED,
            DIOESP32ICMPFSMEVENT_WAITINGTOREAD, DIOESP32ICMPFSMSTATE_WAITINGTOREAD,
            XFSMACHINESTATE_EVENTDEFEND);

  threadconnection = CREATEXTHREAD(XTHREADGROUPID_DIOSTREAMICMP, NL("DIOESP32STREAMICMP::DIOESP32STREAMICMP"), ThreadConnection, (void*)this);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32STREAMICMP::~DIOESP32STREAMICMP()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32STREAMICMP::~DIOESP32STREAMICMP()
{
  if(isopen) Close();

  if(threadconnection) DELETEXTHREAD(XTHREADGROUPID_DIOSTREAMICMP, threadconnection);

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMICMP::Open()
* @brief      Open the stream
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMICMP::Open()
{
  if(!config)           return false;
  if(!threadconnection) return false;
  if(!inbuffer)         return false;
  if(!outbuffer)        return false;

  if(isopen) Close();

  if(!DIOESP32NETWORK::Ini()) return false;

  config->GetResolvedRemoteURL()->Empty();

  if(!config->IsServer())
    {
      if(config->GetRemoteURL()->IsEmpty())
        {
          SetLastDIOError(DIOSTREAMERROR_URLNOTVALID);
          return false;
        }

      if(config->GetRemoteURL()->IsAURL())
        {
          if(!config->GetRemoteURL()->ResolveURL((*config->GetResolvedRemoteURL())))
            {
              SetLastDIOError(DIOSTREAMERROR_DNS);
              return false;
            }
        }
       else config->GetResolvedRemoteURL()->Set(config->GetRemoteURL()->Get());
    }

  handle = DIOESP32NETWORK::Socket_CreateICMP();
  if(handle < 0)
    {
      SetLastDIOError(DIOSTREAMERROR_UNKNOWN);
      return false;
    }

  isopen = true;

  if(config->IsServer() || !config->GetLocalIP()->IsEmpty())
    {
      if(!DIOESP32NETWORK::Socket_Bind(handle, config->GetLocalIP(), 0))
        {
          SetLastDIOError(DIOSTREAMERROR_UNKNOWN);
          Close();
          return false;
        }
    }

  ResetXBuffers();
  ResetConnectionStatistics();

  // A datagram socket is ready as soon as it is created.
  SetCurrentState(DIOESP32ICMPFSMSTATE_WAITINGTOREAD);
  SetEvent(DIOESP32ICMPFSMEVENT_NONE);
  status = DIOSTREAMSTATUS_CONNECTED;

  if(!threadconnection->Ini())
    {
      Close();
      return false;
    }

  DIOSTREAM_XEVENT xevent(this, DIOSTREAM_XEVENT_TYPE_CONNECTED);
  xevent.SetDIOStream(this);
  PostEvent(&xevent);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMICMP::Disconnect()
* @brief      Disconnect the stream
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMICMP::Disconnect()
{
  if(!threadconnection) return false;

  if((status == DIOSTREAMSTATUS_CONNECTED) || (status == DIOSTREAMSTATUS_GETTINGCONNECTION))
    {
      // Cooperative threads cannot wait for themselves, so the transition runs here.
      SetEvent(DIOESP32ICMPFSMEVENT_DISCONNECTING);
      ThreadConnection((void*)this);
      status = DIOSTREAMSTATUS_DISCONNECTED;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMICMP::Close()
* @brief      Close the stream
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMICMP::Close()
{
  if(!threadconnection) return false;

  if(isopen) Disconnect();

  threadconnection->End();

  DIOESP32NETWORK::Socket_Close(handle);

  SetEvent(DIOESP32ICMPFSMEVENT_NONE);
  SetCurrentState(DIOESP32ICMPFSMSTATE_NONE);

  isopen = false;
  status = DIOSTREAMSTATUS_DISCONNECTED;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMICMP::Exchange()
* @brief      Exchange the ICMP packets with the stream buffers
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMICMP::Exchange()
{
  if(handle < 0) return false;

  if(!IsBlockRead() && !inbuffer->IsBlocked() && (GetDatagramsVector()->GetSize() < DIOESP32NETWORK_MAXDATAGRAMS))
    {
      XSTRING address;
      XWORD   port = 0;

      // Raw sockets deliver the IP header with the ICMP packet.
      int size = DIOESP32NETWORK::Socket_ReceiveFrom(handle, buffer, sizeof(buffer), address, port);
      if(size < 0) return false;

      if(size && !config->IsServer())
        {
          // Loopback traffic also delivers the echo requests sent by this host.
          int headersize = (buffer[0] & 0x0F) * 4;
          if((size > headersize) && (buffer[headersize] == 8)) size = 0;
        }

      if(size)
        {
          AddDatagram(false, address.Get(), buffer, (XDWORD)size);
          inbuffer->Add(buffer, (XDWORD)size);
        }
    }

  if(!IsBlockWrite() && !outbuffer->IsBlocked())
    {
      int index = GetFirstDatagram(true);
      if(index != DIOSTREAMICMP_NOTFOUND)
        {
          DIOSTREAMICMPDATAGRAM* datagram = GetDatagram(index);
          if(datagram)
            {
              XCHAR* address = datagram->GetAddress()->IsEmpty() ? config->GetResolvedRemoteURL()->Get() : datagram->GetAddress()->Get();
              XDWORD size    = datagram->GetData()->GetSize();

              int sent = DIOESP32NETWORK::Socket_SendTo(handle, datagram->GetData()->Get(), size, address, 0, false);
              if(sent < 0) return false;

              if(sent || !size)
                {
                  outbuffer->Extract(NULL, 0, size);
                  DeleteDatagram(index);
                }
            }
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32STREAMICMP::ThreadConnection(void* param)
* @brief      Run the connection state machine
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  param : param value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32STREAMICMP::ThreadConnection(void* param)
{
  DIOESP32STREAMICMP* diostream = (DIOESP32STREAMICMP*)param;
  if(!diostream) return;

  if(diostream->GetEvent() == DIOESP32ICMPFSMEVENT_NONE)
    {
      switch(diostream->GetCurrentState())
        {
          case DIOESP32ICMPFSMSTATE_NONE : break;
          case DIOESP32ICMPFSMSTATE_GETTINGCONNECTION : break;
          case DIOESP32ICMPFSMSTATE_CONNECTED : break;
          case DIOESP32ICMPFSMSTATE_WAITINGTOREAD :
            {
              if(!diostream->Exchange()) diostream->SetEvent(DIOESP32ICMPFSMEVENT_DISCONNECTING);
            }
            break;

          case DIOESP32ICMPFSMSTATE_DISCONNECTING : break;
        }
    }
   else
    {
      if(diostream->GetEvent() < DIOESP32ICMP_LASTEVENT)
        {
          diostream->CheckTransition();

          switch(diostream->GetCurrentState())
            {
              case DIOESP32ICMPFSMSTATE_NONE : break;
              case DIOESP32ICMPFSMSTATE_GETTINGCONNECTION : break;
              case DIOESP32ICMPFSMSTATE_CONNECTED :
                {
                  DIOSTREAM_XEVENT xevent(diostream, DIOSTREAM_XEVENT_TYPE_CONNECTED);
                  xevent.SetDIOStream(diostream);
                  diostream->PostEvent(&xevent);

                  diostream->SetEvent(DIOESP32ICMPFSMEVENT_WAITINGTOREAD);
                }
                break;

              case DIOESP32ICMPFSMSTATE_WAITINGTOREAD : break;
              case DIOESP32ICMPFSMSTATE_DISCONNECTING :
                {
                  DIOSTREAM_XEVENT xevent(diostream, DIOSTREAM_XEVENT_TYPE_DISCONNECTED);
                  xevent.SetDIOStream(diostream);
                  diostream->PostEvent(&xevent);

                  diostream->threadconnection->Run(false);
                  diostream->status = DIOSTREAMSTATUS_DISCONNECTED;
                }
                break;

            }
        }
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32STREAMICMP::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32STREAMICMP::Clean()
{
  threadconnection = NULL;
  handle           = -1;
  isopen           = false;
  memset(buffer, 0, sizeof(buffer));
}


#endif
