/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOESP32StreamTCPIPServer.cpp
* 
* @class      DIOESP32STREAMTCPIPSERVER
* @brief      ESP32 multisocket TCP/IP server stream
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

#include "DIOESP32StreamTCPIPServer.h"

#include "XFactory.h"
#include "XBuffer.h"
#include "XTimer.h"

#include "DIOIP.h"
#include "DIOStream_XEvent.h"
#include "DIOStreamEnumServers.h"
#include "DIOStreamTCPIPConfig.h"

#ifdef DIO_STREAMTLS_ACTIVE
#include "DIOStreamTLSConfig.h"
#include "DIOStreamTLS.h"
#endif

#include "DIOESP32Network.h"
#include "DIOESP32StreamTCPIP.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32STREAMTCPIPSERVER::DIOESP32STREAMTCPIPSERVER()
* @brief      Constructor of class
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32STREAMTCPIPSERVER::DIOESP32STREAMTCPIPSERVER() : DIOSTREAMTCPIPSERVER()
{
  Clean();

  threadconnection = CREATEXTHREAD(XTHREADGROUPID_DIOSTREAMTCPIP, NL("DIOESP32STREAMTCPIPSERVER::DIOESP32STREAMTCPIPSERVER"), ThreadConnection, (void*)this);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32STREAMTCPIPSERVER::~DIOESP32STREAMTCPIPSERVER()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32STREAMTCPIPSERVER::~DIOESP32STREAMTCPIPSERVER()
{
  if(!closing) Close();

  if(threadconnection) DELETEXTHREAD(XTHREADGROUPID_DIOSTREAMTCPIP, threadconnection);

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMTCPIPSERVER::Open()
* @brief      Open the server stream
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMTCPIPSERVER::Open()
{
  if(!config)           return false;
  if(!threadconnection) return false;

  if(!closing) Close();

  bool isaddrinuse  = false;
  int  handleserver = DIOESP32NETWORK::Socket_Listen(config->GetLocalIP(), config->GetRemotePort(), isaddrinuse);
  if(handleserver < 0)
    {
      SetLastDIOError(isaddrinuse ? DIOSTREAMERROR_ADDRINUSE : DIOSTREAMERROR_UNKNOWN);
      return false;
    }

  config->SetHandleMultiServer(handleserver);
  closing = false;

  if(enumservers && enumservers->GetXTimer()) enumservers->GetXTimer()->AddSeconds(DIOSTREAMTCPIP_TIMEOUTENUMSERVERSIGNAL);

  if(!CreateStream() || !threadconnection->Ini())
    {
      Close();
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMTCPIPSERVER::Disconnect()
* @brief      Disconnect the accepted clients
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMTCPIPSERVER::Disconnect()
{
  for(XDWORD c=0; c<multisocketstreams.GetSize(); c++)
    {
      DIOESP32STREAMTCPIP* diostream = (DIOESP32STREAMTCPIP*)multisocketstreams.Get(c);
      if(!diostream) continue;

      if(diostream->GetHandleSocket() >= 0)
        {
          DIOSTREAM_XEVENT xevent(diostream, DIOSTREAM_XEVENT_TYPE_DISCONNECTED);
          xevent.SetDIOStream(diostream);
          PostEvent(&xevent);
        }

      diostream->SetStatus(DIOSTREAMSTATUS_DISCONNECTED);
    }

  return DeleteAllStream();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMTCPIPSERVER::HaltThreads()
* @brief      Stop the server thread
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMTCPIPSERVER::HaltThreads()
{
  closing = true;

  if(threadconnection) threadconnection->End();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMTCPIPSERVER::Close()
* @brief      Close the server stream
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMTCPIPSERVER::Close()
{
  if(!threadconnection) return false;

  HaltThreads();
  Disconnect();

  if(config)
    {
      int handleserver = config->GetHandleMultiServer();
      DIOESP32NETWORK::Socket_Close(handleserver);
      config->SetHandleMultiServer(-1);
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAM* DIOESP32STREAMTCPIPSERVER::CreateStream()
* @brief      Create the stream that waits for the next client
* @ingroup    PLATFORM_ESP32
* 
* @return     DIOSTREAM* : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAM* DIOESP32STREAMTCPIPSERVER::CreateStream()
{
  DIOESP32STREAMTCPIP*  diostream = NULL;
  DIOSTREAMTCPIPCONFIG* childconfig = NULL;

  #ifdef DIO_STREAMTLS_ACTIVE
  if(config->IsTLS())
    {
      DIOSTREAMTLSCONFIG* parenttls = dynamic_cast<DIOSTREAMTLSCONFIG*>(config);
      DIOSTREAMTLSCONFIG* childcfg  = GEN_NEW DIOSTREAMTLSCONFIG();
      if(!parenttls || !childcfg)
        {
          GEN_DELETE childcfg;
          return NULL;
        }
      childcfg->SetMode(DIOSTREAMMODE_SERVER);
      childcfg->SetRemotePort(config->GetRemotePort());
      childcfg->SetMinVersion(parenttls->GetMinVersion());
      childcfg->SetMaxVersion(parenttls->GetMaxVersion());
      childcfg->CipherSuites_AddRecommendedProfile();
      if(parenttls->GetSupportedGroups())
        {
          for(XDWORD c=0; c<parenttls->GetSupportedGroups()->GetSize(); c++)
            {
              childcfg->SupportedGroup_Add(parenttls->GetSupportedGroups()->Get(c));
            }
        }
      if(parenttls->GetSignatureSchemes())
        {
          for(XDWORD c=0; c<parenttls->GetSignatureSchemes()->GetSize(); c++)
            {
              childcfg->SignatureScheme_Add(parenttls->GetSignatureSchemes()->Get(c));
            }
        }
      if(parenttls->GetCertificateSignatureSchemes())
        {
          for(XDWORD c=0; c<parenttls->GetCertificateSignatureSchemes()->GetSize(); c++)
            {
              childcfg->CertificateSignatureScheme_Add(parenttls->GetCertificateSignatureSchemes()->Get(c));
            }
        }
      if(parenttls->GetLocalCertificateChain())
        {
          for(XDWORD c=0; c<parenttls->GetLocalCertificateChain()->GetSize(); c++)
            {
              XBUFFER* certificate = parenttls->GetLocalCertificateChain()->Get(c);
              if(certificate)
                {
                  childcfg->LocalCertificate_Add((*certificate));
                }
            }
        }
      if(parenttls->GetLocalPrivateKey())
        {
          childcfg->SetLocalPrivateKey(parenttls->GetLocalPrivateKey());
        }
      childcfg->SetClientAuthenticationMode(parenttls->GetClientAuthenticationMode());
      if(parenttls->GetClientTrustedRoots())
        {
          for(XDWORD c=0; c<parenttls->GetClientTrustedRoots()->GetSize(); c++)
            {
              XBUFFER* root = parenttls->GetClientTrustedRoots()->Get(c);
              if(root)
                {
                  childcfg->ClientTrustedRoot_Add((*root));
                }
            }
        }

      childconfig = childcfg;
      diostream   = GEN_NEW DIOSTREAMTLS<DIOESP32STREAMTCPIP>();
    }
   else
  #endif
    {
      if(config->IsTLS()) return NULL;

      childconfig = GEN_NEW DIOSTREAMTCPIPCONFIG();
      if(!childconfig) return NULL;

      childconfig->SetMode(DIOSTREAMMODE_SERVER);
      childconfig->SetRemotePort(config->GetRemotePort());

      diostream = GEN_NEW DIOESP32STREAMTCPIP();
    }

  if(!diostream)
    {
      GEN_DELETE childconfig;
      return NULL;
    }

  diostream->SetConfig(childconfig);
  diostream->SetType(DIOSTREAMTYPE_TCPIP);
  diostream->SetCurrentState(DIOESP32TCPIPFSMSTATE_GETTINGCONNECTION);
  diostream->SetStatus(DIOSTREAMSTATUS_GETTINGCONNECTION);
  diostream->ResetXBuffers();
  diostream->ResetConnectionStatistics();

  multisocketstreams.Add(diostream);

  return diostream;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMTCPIPSERVER::DeleteStream(XDWORD index)
* @brief      Delete a client stream
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  index : index value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMTCPIPSERVER::DeleteStream(XDWORD index)
{
  DIOESP32STREAMTCPIP* diostream = (DIOESP32STREAMTCPIP*)multisocketstreams.Get(index);
  if(!diostream) return false;

  DIOSTREAMCONFIG* childconfig = diostream->GetConfig();

  multisocketstreams.DeleteIndex(index);

  diostream->Close();
  GEN_DELETE diostream;
  if(childconfig) GEN_DELETE childconfig;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMTCPIPSERVER::DeleteAllStreamDisconnected()
* @brief      Delete the disconnected client streams
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMTCPIPSERVER::DeleteAllStreamDisconnected()
{
  XDWORD index = 0;

  while(index < multisocketstreams.GetSize())
    {
      DIOSTREAMTCPIP* diostream = multisocketstreams.Get(index);
      if(diostream && (diostream->GetStatus() == DIOSTREAMSTATUS_DISCONNECTED))
        {
          DeleteStream(index);
          continue;
        }
      index++;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMTCPIPSERVER::DeleteAllStream()
* @brief      Delete all client streams
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMTCPIPSERVER::DeleteAllStream()
{
  while(multisocketstreams.GetSize())
    {
      if(!DeleteStream(0)) multisocketstreams.DeleteIndex(0);
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32STREAMTCPIPSERVER::ThreadConnection(void* param)
* @brief      Accept clients and exchange their data
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  param : param value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32STREAMTCPIPSERVER::ThreadConnection(void* param)
{
  DIOESP32STREAMTCPIPSERVER* server = (DIOESP32STREAMTCPIPSERVER*)param;
  if(!server)          return;
  if(server->closing)  return;

  server->DeleteAllStreamDisconnected();

  if(server->enumservers && server->enumservers->GetXTimer())
    {
      if(server->enumservers->GetXTimer()->GetMeasureSeconds() >= DIOSTREAMTCPIP_TIMEOUTENUMSERVERSIGNAL)
        {
          server->enumservers->SendSignal();
          server->enumservers->GetXTimer()->Reset();
        }
    }

  bool iswaiting = false;

  for(XDWORD c=0; c<server->multisocketstreams.GetSize(); c++)
    {
      DIOESP32STREAMTCPIP* diostream = (DIOESP32STREAMTCPIP*)server->multisocketstreams.Get(c);
      if(!diostream) continue;

      if(diostream->GetCurrentState() == DIOESP32TCPIPFSMSTATE_GETTINGCONNECTION)
        {
          int handle = DIOESP32NETWORK::Socket_Accept(server->config->GetHandleMultiServer(), &server->clientIP);
          if(handle < 0)
            {
              iswaiting = true;
              continue;
            }

          diostream->SetHandleSocket(handle);
          diostream->GetClientIP()->Set(server->clientIP.Get());

          bool accepted = true;

          #ifdef DIO_STREAMTLS_ACTIVE
          if(diostream->GetConfig()->IsTLS())
            {
              DIOSTREAMTLS<DIOESP32STREAMTCPIP>* tlsstream = (DIOSTREAMTLS<DIOESP32STREAMTCPIP>*)diostream;

              tlsstream->SetHandshakeSiblingPump(HandshakeSiblingPump, server);
              accepted = tlsstream->Handshake_ServerAccepted();
              tlsstream->SetHandshakeSiblingPump(NULL, NULL);
            }
          #endif

          if(!accepted)
            {
              diostream->SetStatus(DIOSTREAMSTATUS_DISCONNECTED);
              continue;
            }

          diostream->SetCurrentState(DIOESP32TCPIPFSMSTATE_WAITINGTOREAD);
          diostream->SetStatus(DIOSTREAMSTATUS_CONNECTED);

          DIOSTREAM_XEVENT xevent(diostream, DIOSTREAM_XEVENT_TYPE_CONNECTED);
          xevent.SetDIOStream(diostream);
          server->PostEvent(&xevent);

          continue;
        }

      XDWORD nread  = diostream->GetNBytesRead();
      XDWORD nwrite = diostream->GetNBytesWrite();

      bool result = diostream->SocketBuffers_Exchange();

      server->nbytesread  += (diostream->GetNBytesRead()  - nread);
      server->nbyteswrite += (diostream->GetNBytesWrite() - nwrite);

      if(!result)
        {
          DIOSTREAM_XEVENT xevent(diostream, DIOSTREAM_XEVENT_TYPE_DISCONNECTED);
          xevent.SetDIOStream(diostream);
          server->PostEvent(&xevent);

          diostream->SetStatus(DIOSTREAMSTATUS_DISCONNECTED);
        }
    }

  if(!iswaiting && (server->multisocketstreams.GetSize() < DIOESP32STREAMTCPIPSERVER_MAXCLIENTS))
    {
      server->CreateStream();
    }
}


#ifdef DIO_STREAMTLS_ACTIVE

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32STREAMTCPIPSERVER::HandshakeSiblingPump(void* context, void* selfstream)
* @brief      Exchange the data of the other clients during a TLS handshake
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  context : context value.
* @param[in]  selfstream : selfstream value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32STREAMTCPIPSERVER::HandshakeSiblingPump(void* context, void* selfstream)
{
  DIOESP32STREAMTCPIPSERVER* server = (DIOESP32STREAMTCPIPSERVER*)context;
  if(!server) return;

  for(XDWORD c=0; c<server->multisocketstreams.GetSize(); c++)
    {
      DIOESP32STREAMTCPIP* diostream = (DIOESP32STREAMTCPIP*)server->multisocketstreams.Get(c);
      if(!diostream || ((void*)diostream == selfstream)) continue;

      if(diostream->GetCurrentState() == DIOESP32TCPIPFSMSTATE_WAITINGTOREAD) diostream->SocketBuffers_Exchange();
    }
}


#endif


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32STREAMTCPIPSERVER::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32STREAMTCPIPSERVER::Clean()
{
  threadconnection = NULL;
  closing          = true;
}


#endif
