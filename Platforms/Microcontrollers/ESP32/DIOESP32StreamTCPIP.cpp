/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOESP32StreamTCPIP.cpp
* 
* @class      DIOESP32STREAMTCPIP
* @brief      ESP32 TCP/IP stream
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

#ifdef DIO_STREAMTCPIP_ACTIVE

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOESP32StreamTCPIP.h"

#include <string.h>

#include "XFactory.h"
#include "XBuffer.h"
#include "XTimer.h"

#include "DIOIP.h"
#include "DIOURL.h"
#include "DIOStream_XEvent.h"
#include "DIOStreamEnumServers.h"
#include "DIOStreamTCPIPConfig.h"

#include "DIOESP32Network.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32STREAMTCPIP::DIOESP32STREAMTCPIP()
* @brief      Constructor of class
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32STREAMTCPIP::DIOESP32STREAMTCPIP() : DIOSTREAMTCPIP(), XFSMACHINE(0)
{
  Clean();

  AddState( DIOESP32TCPIPFSMSTATE_NONE,
            DIOESP32TCPIPFSMEVENT_GETTINGCONNECTION, DIOESP32TCPIPFSMSTATE_GETTINGCONNECTION,
            DIOESP32TCPIPFSMEVENT_CONNECTED, DIOESP32TCPIPFSMSTATE_CONNECTED,
            DIOESP32TCPIPFSMEVENT_WAITINGTOREAD, DIOESP32TCPIPFSMSTATE_WAITINGTOREAD,
            DIOESP32TCPIPFSMEVENT_DISCONNECTING, DIOESP32TCPIPFSMSTATE_DISCONNECTING,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOESP32TCPIPFSMSTATE_GETTINGCONNECTION,
            DIOESP32TCPIPFSMEVENT_CONNECTED, DIOESP32TCPIPFSMSTATE_CONNECTED,
            DIOESP32TCPIPFSMEVENT_WAITINGTOREAD, DIOESP32TCPIPFSMSTATE_WAITINGTOREAD,
            DIOESP32TCPIPFSMEVENT_DISCONNECTING, DIOESP32TCPIPFSMSTATE_DISCONNECTING,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOESP32TCPIPFSMSTATE_CONNECTED,
            DIOESP32TCPIPFSMEVENT_GETTINGCONNECTION, DIOESP32TCPIPFSMSTATE_GETTINGCONNECTION,
            DIOESP32TCPIPFSMEVENT_WAITINGTOREAD, DIOESP32TCPIPFSMSTATE_WAITINGTOREAD,
            DIOESP32TCPIPFSMEVENT_DISCONNECTING, DIOESP32TCPIPFSMSTATE_DISCONNECTING,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOESP32TCPIPFSMSTATE_WAITINGTOREAD,
            DIOESP32TCPIPFSMEVENT_GETTINGCONNECTION, DIOESP32TCPIPFSMSTATE_GETTINGCONNECTION,
            DIOESP32TCPIPFSMEVENT_CONNECTED, DIOESP32TCPIPFSMSTATE_CONNECTED,
            DIOESP32TCPIPFSMEVENT_DISCONNECTING, DIOESP32TCPIPFSMSTATE_DISCONNECTING,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOESP32TCPIPFSMSTATE_DISCONNECTING,
            DIOESP32TCPIPFSMEVENT_GETTINGCONNECTION, DIOESP32TCPIPFSMSTATE_GETTINGCONNECTION,
            DIOESP32TCPIPFSMEVENT_CONNECTED, DIOESP32TCPIPFSMSTATE_CONNECTED,
            DIOESP32TCPIPFSMEVENT_WAITINGTOREAD, DIOESP32TCPIPFSMSTATE_WAITINGTOREAD,
            XFSMACHINESTATE_EVENTDEFEND);

  threadconnection = CREATEXTHREAD(XTHREADGROUPID_DIOSTREAMTCPIP, NL("DIOESP32STREAMTCPIP::DIOESP32STREAMTCPIP"), ThreadConnection, (void*)this);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32STREAMTCPIP::~DIOESP32STREAMTCPIP()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32STREAMTCPIP::~DIOESP32STREAMTCPIP()
{
  if(isopen) Close();
   else      DIOESP32NETWORK::Socket_Close(handlesocket);

  if(threadconnection) DELETEXTHREAD(XTHREADGROUPID_DIOSTREAMTCPIP, threadconnection);

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMTCPIP::Open()
* @brief      Open the stream
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMTCPIP::Open()
{
  if(!config)           return false;
  if(!threadconnection) return false;
  if(!inbuffer)         return false;
  if(!outbuffer)        return false;

  if(isopen) Close();

  SetLastDIOError(DIOSTREAMERROR_NONE);

  if(!DIOESP32NETWORK::Ini())
    {
      SetLastDIOError(DIOSTREAMERROR_TCPCONNECTION);
      return false;
    }

  ResetXBuffers();
  ResetConnectionStatistics();

  isopen = true;
  status = DIOSTREAMSTATUS_GETTINGCONNECTION;

  SetCurrentState(DIOESP32TCPIPFSMSTATE_GETTINGCONNECTION);
  SetEvent(DIOESP32TCPIPFSMEVENT_NONE);

  bool result;

  if(config->IsServer())
    {
      config->SetCounterMultiServer(config->GetCounterMultiServer() + 1);
      countedmultiserver = true;

      if(enumservers && enumservers->GetXTimer()) enumservers->GetXTimer()->AddSeconds(DIOSTREAMTCPIP_TIMEOUTENUMSERVERSIGNAL);

      result = GetHandleServer();
    }
   else
    {
      // DNS resolution needs the cooperative threads, so it runs outside them.
      result = GetHandleClient();
    }

  if(!result || !threadconnection->Ini())
    {
      Close();
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMTCPIP::Disconnect()
* @brief      Disconnect the stream
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMTCPIP::Disconnect()
{
  if(!threadconnection) return false;

  if((status == DIOSTREAMSTATUS_CONNECTED) || (status == DIOSTREAMSTATUS_GETTINGCONNECTION))
    {
      // Cooperative threads cannot wait for themselves, so the transition runs here.
      SetEvent(DIOESP32TCPIPFSMEVENT_DISCONNECTING);
      ThreadConnection((void*)this);
      status = DIOSTREAMSTATUS_DISCONNECTED;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMTCPIP::Close()
* @brief      Close the stream
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMTCPIP::Close()
{
  if(!threadconnection) return false;

  if(isopen) Disconnect();

  threadconnection->End();

  if(countedmultiserver && config)
    {
      countedmultiserver = false;
      config->SetCounterMultiServer(config->GetCounterMultiServer() - 1);

      if(config->GetCounterMultiServer() <= 0)
        {
          int handleserver = config->GetHandleMultiServer();
          DIOESP32NETWORK::Socket_Close(handleserver);
          config->SetHandleMultiServer(-1);
          config->SetCounterMultiServer(0);
        }
    }

  DIOESP32NETWORK::Socket_Close(handlesocket);

  SetEvent(DIOESP32TCPIPFSMEVENT_NONE);
  SetCurrentState(DIOESP32TCPIPFSMSTATE_NONE);

  isopen = false;
  status = DIOSTREAMSTATUS_DISCONNECTED;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOESP32STREAMTCPIP::GetHandleSocket()
* @brief      Get the socket handle
* @ingroup    PLATFORM_ESP32
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOESP32STREAMTCPIP::GetHandleSocket()
{
  return handlesocket;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32STREAMTCPIP::SetHandleSocket(int handlesocket)
* @brief      Set the socket handle
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  handlesocket : handlesocket value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32STREAMTCPIP::SetHandleSocket(int handlesocket)
{
  this->handlesocket = handlesocket;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMTCPIP::SocketBuffers_Exchange()
* @brief      Exchange the socket data with the stream buffers
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMTCPIP::SocketBuffers_Exchange()
{
  return Exchange(true);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMTCPIP::Exchange(bool addstatistics)
* @brief      Exchange the socket data with the stream buffers
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  addstatistics : addstatistics value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMTCPIP::Exchange(bool addstatistics)
{
  if(handlesocket < 0) return false;

  if(!IsBlockRead() && inbuffer && !inbuffer->IsBlocked())
    {
      XDWORD drained = 0;

      while((drained < DIOESP32STREAMTCPIP_MAXEXCHANGE) && (inbuffer->GetSize() < DIOESP32NETWORK_MAXINBUFFER))
        {
          int size = DIOESP32NETWORK::Socket_Receive(handlesocket, buffer, sizeof(buffer));
          if(size < 0) return false;
          if(!size)    break;

          inbuffer->Add(buffer, (XDWORD)size);
          if(addstatistics) AddNBytesRead((XDWORD)size);

          drained += (XDWORD)size;
          if(size < (int)sizeof(buffer)) break;
        }
    }

  if(!IsBlockWrite() && outbuffer && !outbuffer->IsBlocked())
    {
      XDWORD pending = outbuffer->GetSize();
      if(pending > DIOESP32STREAMTCPIP_MAXEXCHANGE) pending = DIOESP32STREAMTCPIP_MAXEXCHANGE;

      if(pending)
        {
          int size = DIOESP32NETWORK::Socket_Send(handlesocket, outbuffer->Get(), pending);
          if(size < 0) return false;

          if(size)
            {
              outbuffer->Extract(NULL, 0, (XDWORD)size);
              if(addstatistics) AddNBytesWrite((XDWORD)size);
            }
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMTCPIP::GetHandleServer()
* @brief      Create the listening socket and accept a client
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMTCPIP::GetHandleServer()
{
  int handleserver = config->GetHandleMultiServer();

  if(handleserver < 0)
    {
      bool isaddrinuse = false;

      handleserver = DIOESP32NETWORK::Socket_Listen(config->GetLocalIP(), config->GetRemotePort(), isaddrinuse);
      if(handleserver < 0)
        {
          SetLastDIOError(isaddrinuse ? DIOSTREAMERROR_ADDRINUSE : DIOSTREAMERROR_UNKNOWN);
          return false;
        }

      config->SetHandleMultiServer(handleserver);
    }

  if(enumservers && enumservers->GetXTimer())
    {
      if(enumservers->GetXTimer()->GetMeasureSeconds() >= DIOSTREAMTCPIP_TIMEOUTENUMSERVERSIGNAL)
        {
          enumservers->SendSignal();
          enumservers->GetXTimer()->Reset();
        }
    }

  handlesocket = DIOESP32NETWORK::Socket_Accept(handleserver, &clientIP);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMTCPIP::GetHandleClient()
* @brief      Resolve the remote address and start the connection
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMTCPIP::GetHandleClient()
{
  if(config->GetConnectionURL()->IsEmpty())
    {
      SetLastDIOError(DIOSTREAMERROR_URLNOTVALID);
      return false;
    }

  DIOIP remoteIP;

  if(!config->GetConnectionURL()->ResolveURL(remoteIP))
    {
      SetLastDIOError(DIOSTREAMERROR_DNS);
      return false;
    }

  handlesocket = DIOESP32NETWORK::Socket_CreateTCP();
  if(handlesocket < 0)
    {
      SetLastDIOError(DIOSTREAMERROR_TCPCONNECTION);
      return false;
    }

  if(!config->GetLocalIP()->IsEmpty())
    {
      if(!DIOESP32NETWORK::Socket_Bind(handlesocket, config->GetLocalIP(), 0))
        {
          SetLastDIOError(DIOSTREAMERROR_TCPCONNECTION);
          return false;
        }
    }

  clientIP.Set(remoteIP.Get());

  if(!DIOESP32NETWORK::Socket_Connect(handlesocket, &remoteIP, config->GetConnectionPort()))
    {
      SetLastDIOError(DIOSTREAMERROR_TCPCONNECTION);
      return false;
    }

  DIOSTREAM_XEVENT xevent(this, DIOSTREAM_XEVENT_TYPE_GETTINGCONNECTION);
  xevent.SetDIOStream(this);
  PostEvent(&xevent);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32STREAMTCPIP::ThreadConnection(void* param)
* @brief      Run the connection state machine
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  param : param value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32STREAMTCPIP::ThreadConnection(void* param)
{
  DIOESP32STREAMTCPIP* diostream = (DIOESP32STREAMTCPIP*)param;
  if(!diostream) return;

  if(diostream->GetEvent() == DIOESP32TCPIPFSMEVENT_NONE)
    {
      switch(diostream->GetCurrentState())
        {
          case DIOESP32TCPIPFSMSTATE_NONE : break;
          case DIOESP32TCPIPFSMSTATE_GETTINGCONNECTION :
            {
              if(diostream->handlesocket < 0)
                {
                  if(!diostream->config->IsServer() || !diostream->GetHandleServer())
                    {
                      diostream->SetEvent(DIOESP32TCPIPFSMEVENT_DISCONNECTING);
                    }
                  break;
                }

              int ready = diostream->config->IsServer() ? 1 : DIOESP32NETWORK::Socket_IsConnected(diostream->handlesocket);

              if(ready < 0)
                {
                  diostream->SetLastDIOError(DIOSTREAMERROR_TCPCONNECTION);
                  diostream->SetEvent(DIOESP32TCPIPFSMEVENT_DISCONNECTING);
                }
               else
                {
                  if(ready > 0)
                    {
                      diostream->SetEvent(DIOESP32TCPIPFSMEVENT_CONNECTED);
                      diostream->status = DIOSTREAMSTATUS_CONNECTED;
                    }
                }
            }
            break;

          case DIOESP32TCPIPFSMSTATE_CONNECTED : break;
          case DIOESP32TCPIPFSMSTATE_WAITINGTOREAD :
            {
              if(!diostream->Exchange(false)) diostream->SetEvent(DIOESP32TCPIPFSMEVENT_DISCONNECTING);
            }
            break;

          case DIOESP32TCPIPFSMSTATE_DISCONNECTING : break;
        }
    }
   else
    {
      if(diostream->GetEvent() < DIOESP32TCPIP_LASTEVENT)
        {
          diostream->CheckTransition();

          switch(diostream->GetCurrentState())
            {
              case DIOESP32TCPIPFSMSTATE_NONE : break;
              case DIOESP32TCPIPFSMSTATE_GETTINGCONNECTION : break;
              case DIOESP32TCPIPFSMSTATE_CONNECTED :
                {
                  DIOSTREAM_XEVENT xevent(diostream, DIOSTREAM_XEVENT_TYPE_CONNECTED);
                  xevent.SetDIOStream(diostream);
                  diostream->PostEvent(&xevent);

                  diostream->SetEvent(DIOESP32TCPIPFSMEVENT_WAITINGTOREAD);
                }
                break;

              case DIOESP32TCPIPFSMSTATE_WAITINGTOREAD : break;
              case DIOESP32TCPIPFSMSTATE_DISCONNECTING :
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
* @fn         void DIOESP32STREAMTCPIP::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32STREAMTCPIP::Clean()
{
  threadconnection   = NULL;
  handlesocket       = -1;
  countedmultiserver = false;
  isopen             = false;
  memset(buffer, 0, sizeof(buffer));
}


#endif
