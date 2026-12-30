/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOESP32StreamUDP.cpp
* 
* @class      DIOESP32STREAMUDP
* @brief      ESP32 UDP stream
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

#ifdef DIO_STREAMUDP_ACTIVE

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOESP32StreamUDP.h"

#include <string.h>

#include "XFactory.h"
#include "XBuffer.h"

#include "DIOIP.h"
#include "DIOURL.h"
#include "DIOStream_XEvent.h"
#include "DIOStreamUDPConfig.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32STREAMUDP::DIOESP32STREAMUDP()
* @brief      Constructor of class
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32STREAMUDP::DIOESP32STREAMUDP() : DIOSTREAMUDP(), XFSMACHINE(0)
{
  Clean();

  AddState( DIOESP32UDPFSMSTATE_NONE,
            DIOESP32UDPFSMEVENT_GETTINGCONNECTION, DIOESP32UDPFSMSTATE_GETTINGCONNECTION,
            DIOESP32UDPFSMEVENT_CONNECTED, DIOESP32UDPFSMSTATE_CONNECTED,
            DIOESP32UDPFSMEVENT_WAITINGTOREAD, DIOESP32UDPFSMSTATE_WAITINGTOREAD,
            DIOESP32UDPFSMEVENT_DISCONNECTING, DIOESP32UDPFSMSTATE_DISCONNECTING,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOESP32UDPFSMSTATE_GETTINGCONNECTION,
            DIOESP32UDPFSMEVENT_CONNECTED, DIOESP32UDPFSMSTATE_CONNECTED,
            DIOESP32UDPFSMEVENT_WAITINGTOREAD, DIOESP32UDPFSMSTATE_WAITINGTOREAD,
            DIOESP32UDPFSMEVENT_DISCONNECTING, DIOESP32UDPFSMSTATE_DISCONNECTING,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOESP32UDPFSMSTATE_CONNECTED,
            DIOESP32UDPFSMEVENT_GETTINGCONNECTION, DIOESP32UDPFSMSTATE_GETTINGCONNECTION,
            DIOESP32UDPFSMEVENT_WAITINGTOREAD, DIOESP32UDPFSMSTATE_WAITINGTOREAD,
            DIOESP32UDPFSMEVENT_DISCONNECTING, DIOESP32UDPFSMSTATE_DISCONNECTING,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOESP32UDPFSMSTATE_WAITINGTOREAD,
            DIOESP32UDPFSMEVENT_GETTINGCONNECTION, DIOESP32UDPFSMSTATE_GETTINGCONNECTION,
            DIOESP32UDPFSMEVENT_CONNECTED, DIOESP32UDPFSMSTATE_CONNECTED,
            DIOESP32UDPFSMEVENT_DISCONNECTING, DIOESP32UDPFSMSTATE_DISCONNECTING,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOESP32UDPFSMSTATE_DISCONNECTING,
            DIOESP32UDPFSMEVENT_GETTINGCONNECTION, DIOESP32UDPFSMSTATE_GETTINGCONNECTION,
            DIOESP32UDPFSMEVENT_CONNECTED, DIOESP32UDPFSMSTATE_CONNECTED,
            DIOESP32UDPFSMEVENT_WAITINGTOREAD, DIOESP32UDPFSMSTATE_WAITINGTOREAD,
            XFSMACHINESTATE_EVENTDEFEND);

  threadconnection = CREATEXTHREAD(XTHREADGROUPID_DIOSTREAMUDP, NL("DIOESP32STREAMUDP::DIOESP32STREAMUDP"), ThreadConnection, (void*)this);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32STREAMUDP::~DIOESP32STREAMUDP()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32STREAMUDP::~DIOESP32STREAMUDP()
{
  if(isopen) Close();

  if(threadconnection) DELETEXTHREAD(XTHREADGROUPID_DIOSTREAMUDP, threadconnection);

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMUDP::Open()
* @brief      Open the stream
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMUDP::Open()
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

  handle = DIOESP32NETWORK::Socket_CreateUDP();
  if(handle < 0)
    {
      SetLastDIOError(DIOSTREAMERROR_UNKNOWN);
      return false;
    }

  isopen = true;

  lastaddress.Empty();
  lastport = 0;

  if(config->IsServer() || !config->GetLocalIP()->IsEmpty())
    {
      if(!DIOESP32NETWORK::Socket_Bind(handle, config->GetLocalIP(), config->GetRemotePort()))
        {
          SetLastDIOError(DIOSTREAMERROR_ADDRINUSE);
          Close();
          return false;
        }
    }

  if(config->IsBroadcastModeActive()) DIOESP32NETWORK::Socket_SetBroadcast(handle);

  ResetXBuffers();
  ResetConnectionStatistics();

  // A datagram socket is ready as soon as it is created.
  SetCurrentState(DIOESP32UDPFSMSTATE_WAITINGTOREAD);
  SetEvent(DIOESP32UDPFSMEVENT_NONE);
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
* @fn         bool DIOESP32STREAMUDP::Disconnect()
* @brief      Disconnect the stream
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMUDP::Disconnect()
{
  if(!threadconnection) return false;

  if((status == DIOSTREAMSTATUS_CONNECTED) || (status == DIOSTREAMSTATUS_GETTINGCONNECTION))
    {
      // Cooperative threads cannot wait for themselves, so the transition runs here.
      SetEvent(DIOESP32UDPFSMEVENT_DISCONNECTING);
      ThreadConnection((void*)this);
      status = DIOSTREAMSTATUS_DISCONNECTED;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMUDP::Close()
* @brief      Close the stream
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMUDP::Close()
{
  if(!threadconnection) return false;

  if(isopen) Disconnect();

  threadconnection->End();

  DIOESP32NETWORK::Socket_Close(handle);

  SetEvent(DIOESP32UDPFSMEVENT_NONE);
  SetCurrentState(DIOESP32UDPFSMSTATE_NONE);

  isopen = false;
  status = DIOSTREAMSTATUS_DISCONNECTED;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMUDP::Exchange()
* @brief      Exchange the datagrams with the stream buffers
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMUDP::Exchange()
{
  if(handle < 0) return false;

  if(!IsBlockRead() && !inbuffer->IsBlocked())
    {
      bool canread = config->IsUsedDatagrams() ? (GetDatagramsVector()->GetSize() < DIOESP32NETWORK_MAXDATAGRAMS)
                                               : (inbuffer->GetSize() < DIOESP32NETWORK_MAXINBUFFER);
      if(canread)
        {
          XSTRING address;
          XWORD   port = 0;

          int size = DIOESP32NETWORK::Socket_ReceiveFrom(handle, buffer, sizeof(buffer), address, port);
          if(size < 0) return false;

          if(size)
            {
              lastaddress = address;
              lastport    = port;

              if(config->IsUsedDatagrams()) AddDatagram(false, address.Get(), port, buffer, (XDWORD)size);
               else                         inbuffer->Add(buffer, (XDWORD)size);
            }
        }
    }

  if(!IsBlockWrite() && !outbuffer->IsBlocked())
    {
      if(config->IsUsedDatagrams())
        {
          int index = GetFirstDatagram(true);
          if(index != DIOSTREAMUDP_NOTFOUND)
            {
              DIOSTREAMUDPDATAGRAM* datagram = GetDatagram(index);
              if(datagram)
                {
                  if(!datagram->GetAddress()->IsEmpty()) config->GetResolvedRemoteURL()->Set(datagram->GetAddress()->Get());

                  int    port = datagram->GetPort() ? datagram->GetPort() : config->GetRemotePort();
                  XDWORD size = datagram->GetData()->GetSize();

                  int sent = DIOESP32NETWORK::Socket_SendTo(handle, datagram->GetData()->Get(), size, config->GetResolvedRemoteURL()->Get(), port, config->IsBroadcastModeActive());
                  if(sent < 0) return false;

                  if(sent || !size)
                    {
                      outbuffer->Extract(NULL, 0, size);
                      DeleteDatagram(index);
                    }
                }
            }
        }
       else
        {
          XDWORD size = outbuffer->GetSize();
          if(size > DIOESP32NETWORK_MAXDATAGRAM) size = DIOESP32NETWORK_MAXDATAGRAM;

          if(size)
            {
              XCHAR* address = config->GetResolvedRemoteURL()->Get();
              int    port    = config->GetRemotePort();

              // A server without a remote address answers the last sender.
              if(config->GetResolvedRemoteURL()->IsEmpty() && !lastaddress.IsEmpty())
                {
                  address = lastaddress.Get();
                  port    = lastport;
                }

              int sent = DIOESP32NETWORK::Socket_SendTo(handle, outbuffer->Get(), size, address, port, config->IsBroadcastModeActive());
              if(sent < 0) return false;

              if(sent) outbuffer->Extract(NULL, 0, (XDWORD)sent);
            }
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32STREAMUDP::ThreadConnection(void* param)
* @brief      Run the connection state machine
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  param : param value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32STREAMUDP::ThreadConnection(void* param)
{
  DIOESP32STREAMUDP* diostream = (DIOESP32STREAMUDP*)param;
  if(!diostream) return;

  if(diostream->GetEvent() == DIOESP32UDPFSMEVENT_NONE)
    {
      switch(diostream->GetCurrentState())
        {
          case DIOESP32UDPFSMSTATE_NONE : break;
          case DIOESP32UDPFSMSTATE_GETTINGCONNECTION : break;
          case DIOESP32UDPFSMSTATE_CONNECTED : break;
          case DIOESP32UDPFSMSTATE_WAITINGTOREAD :
            {
              if(!diostream->Exchange()) diostream->SetEvent(DIOESP32UDPFSMEVENT_DISCONNECTING);
            }
            break;

          case DIOESP32UDPFSMSTATE_DISCONNECTING : break;
        }
    }
   else
    {
      if(diostream->GetEvent() < DIOESP32UDP_LASTEVENT)
        {
          diostream->CheckTransition();

          switch(diostream->GetCurrentState())
            {
              case DIOESP32UDPFSMSTATE_NONE : break;
              case DIOESP32UDPFSMSTATE_GETTINGCONNECTION : break;
              case DIOESP32UDPFSMSTATE_CONNECTED :
                {
                  DIOSTREAM_XEVENT xevent(diostream, DIOSTREAM_XEVENT_TYPE_CONNECTED);
                  xevent.SetDIOStream(diostream);
                  diostream->PostEvent(&xevent);

                  diostream->SetEvent(DIOESP32UDPFSMEVENT_WAITINGTOREAD);
                }
                break;

              case DIOESP32UDPFSMSTATE_WAITINGTOREAD : break;
              case DIOESP32UDPFSMSTATE_DISCONNECTING :
                {
                  DIOSTREAM_XEVENT xevent(diostream, DIOSTREAM_XEVENT_TYPE_DISCONNECTED);
                  xevent.SetDIOStream(diostream);
                  diostream->PostEvent(&xevent);

                  diostream->threadconnection->Run(false);
                  diostream->status = DIOSTREAMSTATUS_DISCONNECTED;
                  diostream->config->GetResolvedRemoteURL()->Empty();
                }
                break;

            }
        }
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32STREAMUDP::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32STREAMUDP::Clean()
{
  threadconnection = NULL;
  handle           = -1;
  isopen           = false;
  lastaddress.Empty();
  lastport         = 0;
  memset(buffer, 0, sizeof(buffer));
}


#endif
