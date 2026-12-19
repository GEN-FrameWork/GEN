/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOWINDOWSStreamTCPIPServer.cpp
* 
* @class      DIOWINDOWSSTREAMTCPIPSERVER
* @brief      WINDOWS Data Input/Output Stream TCP/IP Server class
* @ingroup    PLATFORM_WINDOWS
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



/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include <winsock2.h>
#include <ws2tcpip.h>
#include <iphlpapi.h>
#include <windows.h>

#include "XFactory.h"
#include "XBuffer.h"
#include "XThread.h"
#include "XTrace.h"
#include "XString.h"
#include "XTrace.h"

#include "DIOWINDOWSStreamTCPIPServer.h"

#include "DIOWINDOWSStreamTCPIP.h"

#include "DIOFactory.h"
#include "DIOIP.h"
#include "DIOURL.h"
#include "DIOStream_XEvent.h"
#include "DIOStreamEnumServers.h"
#include "DIOStreamTCPIPConfig.h"

#ifdef DIO_STREAMTLS_ACTIVE
#include "DIOStreamTLSConfig.h"
#include "DIOStreamTLS.h"
#endif




/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

#ifdef DIO_STREAMTLS_ACTIVE
#endif



/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOWINDOWSSTREAMTCPIPSERVER::DIOWINDOWSSTREAMTCPIPSERVER() : DIOSTREAMTCPIPSERVER(), XFSMACHINE(0)
* @brief      Constructor of class
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOWINDOWSSTREAMTCPIPSERVER::DIOWINDOWSSTREAMTCPIPSERVER() : DIOSTREAMTCPIPSERVER(), XFSMACHINE(0)
{
  Clean();

  AddState( DIOWINDOWSTCPIPSERVERFSMSTATE_NONE                ,
            DIOWINDOWSTCPIPSERVERFSMEVENT_GETTINGCONNECTION   , DIOWINDOWSTCPIPSERVERFSMSTATE_GETTINGCONNECTION ,
            DIOWINDOWSTCPIPSERVERFSMEVENT_CONNECTED           , DIOWINDOWSTCPIPSERVERFSMSTATE_CONNECTED         ,
            DIOWINDOWSTCPIPSERVERFSMEVENT_DISCONNECTING       , DIOWINDOWSTCPIPSERVERFSMSTATE_DISCONNECTING     ,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOWINDOWSTCPIPSERVERFSMSTATE_GETTINGCONNECTION   ,
            DIOWINDOWSTCPIPSERVERFSMEVENT_CONNECTED           , DIOWINDOWSTCPIPSERVERFSMSTATE_CONNECTED         ,
            DIOWINDOWSTCPIPSERVERFSMEVENT_WAITINGTOREAD       , DIOWINDOWSTCPIPSERVERFSMSTATE_WAITINGTOREAD     ,
            DIOWINDOWSTCPIPSERVERFSMEVENT_SENDINGDATA         , DIOWINDOWSTCPIPSERVERFSMSTATE_SENDINGDATA       ,
            DIOWINDOWSTCPIPSERVERFSMEVENT_DISCONNECTING       , DIOWINDOWSTCPIPSERVERFSMSTATE_DISCONNECTING     ,

            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOWINDOWSTCPIPSERVERFSMSTATE_CONNECTED           ,
            DIOWINDOWSTCPIPSERVERFSMEVENT_GETTINGCONNECTION   , DIOWINDOWSTCPIPSERVERFSMSTATE_GETTINGCONNECTION ,
            DIOWINDOWSTCPIPSERVERFSMEVENT_WAITINGTOREAD       , DIOWINDOWSTCPIPSERVERFSMSTATE_WAITINGTOREAD     ,
            DIOWINDOWSTCPIPSERVERFSMEVENT_SENDINGDATA         , DIOWINDOWSTCPIPSERVERFSMSTATE_SENDINGDATA       ,
            DIOWINDOWSTCPIPSERVERFSMEVENT_DISCONNECTING       , DIOWINDOWSTCPIPSERVERFSMSTATE_DISCONNECTING     ,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOWINDOWSTCPIPSERVERFSMSTATE_WAITINGTOREAD       ,
            DIOWINDOWSTCPIPSERVERFSMEVENT_GETTINGCONNECTION   , DIOWINDOWSTCPIPSERVERFSMSTATE_GETTINGCONNECTION ,
            DIOWINDOWSTCPIPSERVERFSMEVENT_CONNECTED           , DIOWINDOWSTCPIPSERVERFSMSTATE_CONNECTED        ,
            DIOWINDOWSTCPIPSERVERFSMEVENT_SENDINGDATA         , DIOWINDOWSTCPIPSERVERFSMSTATE_SENDINGDATA      ,
            DIOWINDOWSTCPIPSERVERFSMEVENT_DISCONNECTING       , DIOWINDOWSTCPIPSERVERFSMSTATE_DISCONNECTING    ,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOWINDOWSTCPIPSERVERFSMSTATE_DISCONNECTING       ,
            DIOWINDOWSTCPIPSERVERFSMEVENT_GETTINGCONNECTION   , DIOWINDOWSTCPIPSERVERFSMSTATE_GETTINGCONNECTION ,
            DIOWINDOWSTCPIPSERVERFSMEVENT_CONNECTED           , DIOWINDOWSTCPIPSERVERFSMSTATE_CONNECTED        ,
            DIOWINDOWSTCPIPSERVERFSMEVENT_WAITINGTOREAD       , DIOWINDOWSTCPIPSERVERFSMSTATE_WAITINGTOREAD    ,
            DIOWINDOWSTCPIPSERVERFSMEVENT_SENDINGDATA         , DIOWINDOWSTCPIPSERVERFSMSTATE_SENDINGDATA      ,
            XFSMACHINESTATE_EVENTDEFEND);

  threadconnection = CREATEXTHREAD(XTHREADGROUPID_DIOSTREAMTCPIP, NL("DIOWINDOWSSTREAMTCPIPSERVER::DIOWINDOWSSTREAMTCPIPSERVER"), ThreadConnection, (void*)this);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOWINDOWSSTREAMTCPIPSERVER::~DIOWINDOWSSTREAMTCPIPSERVER()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOWINDOWSSTREAMTCPIPSERVER::~DIOWINDOWSSTREAMTCPIPSERVER()
{
  HaltThreads();

  if(threadconnection)
    {
      DELETEXTHREAD(XTHREADGROUPID_DIOSTREAMTCPIP, threadconnection);
    }

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSSTREAMTCPIPSERVER::Open()
* @brief      Open
* @ingroup    PLATFORM_WINDOWS
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSSTREAMTCPIPSERVER::Open()
{  
  if(!threadconnection)  
   {
      return false;
   }

  closing = false;

  if(!CreateStream())
    {
      return false;
    }

  // Extra accept slots for concurrent CLIENT1+CLIENT2+VIEWER (esp. clients-before-server).
  // Session streams are never freed from DeleteAllStreamDisconnected (AV fix).
  CreateStream();
  CreateStream();
  CreateStream();

  return threadconnection->Ini();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSSTREAMTCPIPSERVER::Disconnect()
* @brief      Disconnect
* @ingroup    PLATFORM_WINDOWS
* 
* @return     bool : true if the condition is met; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSSTREAMTCPIPSERVER::Disconnect()
{
  for(XDWORD c=0; c<GetMultiSocketStreams()->GetSize(); c++)
    {
      DIOWINDOWSSTREAMTCPIP* diostream = (DIOWINDOWSSTREAMTCPIP*)GetMultiSocketStreams()->Get(c);
      if(diostream)
        {
          if(diostream->GetStatus()!=DIOSTREAMSTATUS_DISCONNECTED)
            {
              diostream->SetEvent(DIOWINDOWSTCPIPSERVERFSMEVENT_DISCONNECTING);
              GEN_XSLEEP.MilliSeconds(10);          
            }             
        }
    }
  
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSSTREAMTCPIPSERVER::HaltThreads()
* @brief      Stop the accept thread without destroying session streams
* @ingroup    PLATFORM_WINDOWS
* 
* @return     bool : true if the accept thread has ended; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSSTREAMTCPIPSERVER::HaltThreads()
{
  closing = true;

  if(!threadconnection)
    {
      return true;
    }

  threadconnection->End();

  XDWORD waited = 0;
#ifdef XTHREADCOLLECTED_ACTIVE
  while((threadconnection->GetStatus() != XTHREADSTATUS_END) && (waited < 30000))
#else
  while((threadconnection->GetStatusFunc() != XTHREADSTATUS_END) && (waited < 30000))
#endif
    {
      threadconnection->Wait(10);
      waited += 10;
    }

#ifdef XTHREADCOLLECTED_ACTIVE
  return (threadconnection->GetStatus() == XTHREADSTATUS_END);
#else
  return (threadconnection->GetStatusFunc() == XTHREADSTATUS_END);
#endif
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSSTREAMTCPIPSERVER::Close()
* @brief      Close
* @ingroup    PLATFORM_WINDOWS
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSSTREAMTCPIPSERVER::Close()
{
  if(!threadconnection)  
    {
      return false;
    }

  if(!HaltThreads())
    {
      return false;
    }

  Disconnect();

  DeleteAllStream();

  SOCKET handleserver = (SOCKET)config->GetHandleMultiServer();
  if(handleserver != INVALID_SOCKET)
    {          
      closesocket(handleserver);

      if(config->GetXMutexMultiServer())
        {
          config->GetXMutexMultiServer()->Lock();
          config->SetHandleMultiServer((int)INVALID_SOCKET);
          config->GetXMutexMultiServer()->UnLock();
        }
    }
  
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         SOCKET DIOWINDOWSSTREAMTCPIPSERVER::Accept(SOCKET handlesocket, void* addr, void* addrlen, XDWORD usec)
* @brief      Accept
* @ingroup    PLATFORM_WINDOWS
* 
* @param[in]  handlesocket : Handlesocket value.
* @param[in]  addr : Addr pointer to use.
* @param[in]  addrlen : Addrlen pointer to use.
* @param[in]  usec : Usec value.
* 
* @return     SOCKET : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
SOCKET DIOWINDOWSSTREAMTCPIPSERVER::Accept(SOCKET handlesocket, void* addr, void* addrlen, XDWORD usec)
{
  fd_set         fds;
  struct timeval time_out;
  SOCKET         status;

  if(handlesocket==INVALID_SOCKET) 
    {
      return INVALID_SOCKET;
    }

  FD_ZERO(&fds);
  FD_SET((unsigned int)handlesocket, &fds);

  time_out.tv_sec  = 0;
  time_out.tv_usec = usec;

  status = (SOCKET)select((int)(handlesocket)+1, &fds, NULL, NULL, &time_out);
  if(status>0)
    {
      status = accept(handlesocket, (SOCKADDR*)addr, (int*)addrlen);
    }
   else 
    {
      status = INVALID_SOCKET;
    }

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOWINDOWSSTREAMTCPIPSERVER::IsReadyConnect(SOCKET handlesocket)
* @brief      Is ready connect
* @ingroup    PLATFORM_WINDOWS
* 
* @param[in]  handlesocket : Handlesocket value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOWINDOWSSTREAMTCPIPSERVER::IsReadyConnect(SOCKET handlesocket)
{
  if(handlesocket==INVALID_SOCKET) 
    {
      return -1;
    }

  struct timeval  tv;
  int             rc;
  fd_set          fdr;
  fd_set          fdw;
  fd_set          fds;

  FD_ZERO(&fdr);
  FD_ZERO(&fdw);
  FD_ZERO(&fds);

  FD_SET((unsigned int)handlesocket, &fdr);
  FD_SET((unsigned int)handlesocket, &fdw);
  FD_SET((unsigned int)handlesocket, &fds);

  tv.tv_sec  = 0;
  tv.tv_usec = 100;

  rc = select((int)(handlesocket)+1, &fdr, &fdw, &fds, &tv);
  if(rc == SOCKET_ERROR) 
    {
      return -1;
    }

  int status1 = FD_ISSET(handlesocket, &fdr) ? 1 : 0;
  int status2 = FD_ISSET(handlesocket, &fdw) ? 1 : 0;
  int status3 = FD_ISSET(handlesocket, &fds) ? 1 : 0;

  if(status1 || status2 )  
    {
      return  1;
    }
  
  if(status3) 
    {
      return -1;
    }

  return 0;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAM* DIOWINDOWSSTREAMTCPIPSERVER::CreateStream()
* @brief      Create stream
* @ingroup    PLATFORM_WINDOWS
* 
* @return     DIOSTREAM* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAM* DIOWINDOWSSTREAMTCPIPSERVER::CreateStream()
{
  #ifdef DIO_STREAMTLS_ACTIVE
  if(config && config->IsTLS())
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

      DIOSTREAMTLS<DIOWINDOWSSTREAMTCPIP>* diostream = GEN_NEW DIOSTREAMTLS<DIOWINDOWSSTREAMTCPIP>();
      if(!diostream)
        {
          GEN_DELETE childcfg;
          return NULL;
        }

      diostream->SetConfig(childcfg);
      diostream->SetType(DIOSTREAMTYPE_TCPIP);
      diostream->SetEvent(DIOWINDOWSTCPIPSERVERFSMEVENT_GETTINGCONNECTION);
      diostream->SetStatus(DIOSTREAMSTATUS_GETTINGCONNECTION);
      diostream->ResetXBuffers();
      diostream->ResetConnectionStatistics();

      multisocketstreams.Add(diostream);
      return diostream;
    }
  #endif

  DIOSTREAMTCPIPCONFIG* _config = NULL;

  _config = GEN_NEW DIOSTREAMTCPIPCONFIG();
  if(_config)
    {
      _config->SetMode(DIOSTREAMMODE_SERVER);
      _config->SetRemotePort(config->GetRemotePort());
    }  

  DIOWINDOWSSTREAMTCPIP* diostream =  GEN_NEW DIOWINDOWSSTREAMTCPIP();
  if(diostream)
    {      
      diostream->SetConfig(_config);

      diostream->SetEvent(DIOWINDOWSTCPIPSERVERFSMEVENT_GETTINGCONNECTION);
      diostream->SetStatus(DIOSTREAMSTATUS_GETTINGCONNECTION);

      diostream->ResetXBuffers();
      diostream->ResetConnectionStatistics(); 
     
      multisocketstreams.Add(diostream);     
    }

  return diostream;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSSTREAMTCPIPSERVER::DeleteAllStreamDisconnected()
* @brief      Delete all stream disconnected
* @ingroup    PLATFORM_WINDOWS
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSSTREAMTCPIPSERVER::DeleteAllStreamDisconnected()
{
  XDWORD index = 0;

  while(index < GetMultiSocketStreams()->GetSize())
    {
      DIOWINDOWSSTREAMTCPIP* diostream = (DIOWINDOWSSTREAMTCPIP*)GetMultiSocketStreams()->Get(index);
      if(diostream)
        {
          if(diostream->GetStatus() == DIOSTREAMSTATUS_DISCONNECTED)
            {
              // Session children (CONNECTED posted) stay owned by CoreProtocol for the
              // life of the listen socket. Freeing them from the accept thread races
              // SendMsg/ReceivedMsg (ACCESS VIOLATION on challenge/disconnect).
              // Reclaimed only in DeleteAllStream() on server Close.
              if(diostream->GetServerMultiSocketSession())
                {
                  index++;
                  continue;
                }

              DIOSTREAMCONFIG* streamcfg = diostream->GetConfig();

              GetMultiSocketStreams()->Delete(diostream);
              diostream->Close();
              diostream->SetConfig(NULL);
              GEN_DELETE streamcfg;
              GEN_DELETE diostream;

              continue;
            }
        }

      index++;
    }

  // Replenish accept slot after failed handshake / delayed session reclaim.
  if(config && (config->GetHandleMultiServer() != -1))
    {
      bool haveacceptslot = false;

      for(XDWORD c=0; c<GetMultiSocketStreams()->GetSize(); c++)
        {
          DIOWINDOWSSTREAMTCPIP* diostream = (DIOWINDOWSSTREAMTCPIP*)GetMultiSocketStreams()->Get(c);
          if(diostream && (diostream->GetStatus() == DIOSTREAMSTATUS_GETTINGCONNECTION))
            {
              haveacceptslot = true;
              break;
            }
        }

      if(!haveacceptslot)
        {
          CreateStream();
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSSTREAMTCPIPSERVER::DeleteAllStream()
* @brief      Delete all stream
* @ingroup    PLATFORM_WINDOWS
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSSTREAMTCPIPSERVER::DeleteAllStream()
{
  XDWORD index = 0;

  while(index < GetMultiSocketStreams()->GetSize())
    {
      DIOWINDOWSSTREAMTCPIP* diostream = (DIOWINDOWSSTREAMTCPIP*)GetMultiSocketStreams()->Get(index);
      if(diostream)
        {
          DIOSTREAMCONFIG* streamcfg = diostream->GetConfig();

          diostream->Close();
          diostream->SetConfig(NULL);
          GEN_DELETE streamcfg;
          GEN_DELETE diostream;
          GetMultiSocketStreams()->Delete(diostream);    

          continue;          
        }

      index++;
    }  

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWINDOWSSTREAMTCPIPSERVER::GetHandleServer(DIOSTREAMTCPIP* diostream)
* @brief      Get handle server
* @ingroup    PLATFORM_WINDOWS
* 
* @param[in]  diostream : Diostream pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWINDOWSSTREAMTCPIPSERVER::GetHandleServer(DIOSTREAMTCPIP* diostream)
{  
  SOCKET       handleserver = (SOCKET)config->GetHandleMultiServer();
  SOCKADDR_IN  loc_addr;
  SOCKADDR_IN  rem_addr;
  XSTRING      IPstring;

  // ------------------------------------------------------------------------------------------  

  memset(&loc_addr, 0, sizeof(SOCKADDR_IN));
  memset(&rem_addr, 0, sizeof(SOCKADDR_IN));

  if(!diostream)
    {
      return false;
    }

  // ------------------------------------------------------------------------------------------  

  if(closing)
    {
      return false;
    }

  if(handleserver == INVALID_SOCKET)
    {
      config->GetXMutexMultiServer()->Lock();

      handleserver = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
      if(handleserver == INVALID_SOCKET)
        {
          return false;
        }

      int opt = 1;
      if(setsockopt(handleserver, SOL_SOCKET, SO_REUSEADDR, (char*)&opt, sizeof(opt)) == SOCKET_ERROR)
        {
          SetEvent(DIOWINDOWSTCPIPSERVERFSMEVENT_DISCONNECTING);
          SetLastDIOError(DIOSTREAMERROR_UNKNOWN);

          config->GetXMutexMultiServer()->UnLock();
          return false;
        }

      config->GetLocalIP()->GetXString(IPstring);

      loc_addr.sin_family = AF_INET;
      if(!config->GetLocalIP()->IsEmpty())
        {
          XBUFFER charstr;
          
          IPstring.ConvertToASCII(charstr);
                    
          inet_pton(loc_addr.sin_family, charstr.GetPtrChar(), &loc_addr.sin_addr.s_addr);
          
        } else loc_addr.sin_addr.s_addr = htonl(INADDR_ANY);

      loc_addr.sin_port = htons(config->GetRemotePort());

      if(bind(handleserver, (LPSOCKADDR)&loc_addr, sizeof(SOCKADDR_IN)) == SOCKET_ERROR)
        {
          int errortype = WSAGetLastError();
          if(errortype == WSAEADDRINUSE)
            {
              SetLastDIOError(DIOSTREAMERROR_ADDRINUSE);
            }
           else SetLastDIOError(DIOSTREAMERROR_UNKNOWN);

          SetEvent(DIOWINDOWSTCPIPSERVERFSMEVENT_DISCONNECTING);

          config->GetXMutexMultiServer()->UnLock();
          return false;
        }

      if(listen(handleserver, DIOSTREAMTCPIP_MAXLISTEN) == SOCKET_ERROR)
        {
          SetEvent(DIOWINDOWSTCPIPSERVERFSMEVENT_DISCONNECTING);
          SetLastDIOError(DIOSTREAMERROR_UNKNOWN);

          config->GetXMutexMultiServer()->UnLock();
          return false;
        }

      DWORD nonblock = 1;
      ioctlsocket(handleserver, FIONBIO, &nonblock);

      config->SetHandleMultiServer((int)handleserver);

      config->GetXMutexMultiServer()->UnLock();
    }

  // ------------------------------------------------------------------------------------------  

  if(enumservers)
    {
      if(enumservers->GetXTimer())
        {
          if(enumservers->GetXTimer()->GetMeasureSeconds() >= DIOSTREAMTCPIP_TIMEOUTENUMSERVERSIGNAL)
            {
              enumservers->SendSignal();
              enumservers->GetXTimer()->Reset();
            }
        }
    }

  // ------------------------------------------------------------------------------------------  

  
  XDWORD sizeaddr     = sizeof(SOCKADDR_IN);
  SOCKET handlesocket = Accept(handleserver, (SOCKADDR*)&rem_addr, &sizeaddr, 50*1000);
  if(handlesocket != INVALID_SOCKET)
    {
      int opt = 1;
      if(setsockopt(handlesocket, SOL_SOCKET, SO_KEEPALIVE, (char*)&opt, sizeof(opt)) == SOCKET_ERROR)
        {
          SetEvent(DIOWINDOWSTCPIPSERVERFSMEVENT_DISCONNECTING);
          SetLastDIOError(DIOSTREAMERROR_UNKNOWN);
          return false;
        }

      DWORD nonblock = 1;
      ioctlsocket(handlesocket, FIONBIO, &nonblock);

      char IPcharstring[_MAXSTR];
      inet_ntop(AF_INET, &(rem_addr.sin_addr), IPcharstring, _MAXSTR);
      clientIP.Set(IPcharstring);
    }
   else
    {
      int errortype = WSAGetLastError();
      // consider what's better, check for individual error codes or just anything now WSAEWOULDBLOCK
      if(errortype == WSAEADDRINUSE)
        {
          SetEvent(DIOWINDOWSTCPIPSERVERFSMEVENT_DISCONNECTING);
          SetLastDIOError(DIOSTREAMERROR_ADDRINUSE);
          return false;
        }
    }
  
  DIOWINDOWSSTREAMTCPIP* diowindowsstreamtcpip = (DIOWINDOWSSTREAMTCPIP*)diostream;
  if(diowindowsstreamtcpip)
    {
      diowindowsstreamtcpip->SetHandleSocket(handlesocket);
    }

  // ------------------------------------------------------------------------------------------  

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOWINDOWSSTREAMTCPIPSERVER::ThreadConnection(void* data)
* @brief      Thread connection
* @ingroup    PLATFORM_WINDOWS
* 
* @param[in]  data : Data buffer to use.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOWINDOWSSTREAMTCPIPSERVER::ThreadConnection(void* data)
{  
  DIOWINDOWSSTREAMTCPIPSERVER* diostreamserver = (DIOWINDOWSSTREAMTCPIPSERVER*)data;
  if(!diostreamserver) 
    {
      return;
    }

  if(diostreamserver->closing)
    {
      return;
    }

  diostreamserver->DeleteAllStreamDisconnected();

  bool needacceptslot = false;

  for(XDWORD c=0; c<diostreamserver->GetMultiSocketStreams()->GetSize(); c++)
    {
      DIOWINDOWSSTREAMTCPIP* diostream = (DIOWINDOWSSTREAMTCPIP*)diostreamserver->GetMultiSocketStreams()->Get(c);
      if(diostream) 
        {
          if(diostream->GetEvent()==DIOWINDOWSTCPIPSERVERFSMEVENT_NONE) // No hay nuevos Eventos
            {
              switch(diostream->GetCurrentState())
                {
                  case DIOWINDOWSTCPIPSERVERFSMSTATE_NONE                 : break;

                  case DIOWINDOWSTCPIPSERVERFSMSTATE_GETTINGCONNECTION    : if(diostream->GetHandleSocket() == INVALID_SOCKET)
                                                                              {
                                                                                 diostreamserver->GetHandleServer(diostream);                                                                               
                                                                              }
                                                                             else
                                                                              {
                                                                                switch(diostreamserver->IsReadyConnect(diostream->GetHandleSocket()))
                                                                                  {
                                                                                    case -1:  diostream->SetEvent(DIOWINDOWSTCPIPSERVERFSMEVENT_DISCONNECTING);
                                                                                              break;

                                                                                    case  1:  {
                                                                                                bool tlsok = true;
                                                                                                #ifdef DIO_STREAMTLS_ACTIVE
                                                                                                if(diostream->GetConfig() && diostream->GetConfig()->IsTLS())
                                                                                                  {
                                                                                                    DIOSTREAMTLS<DIOWINDOWSSTREAMTCPIP>* tlsstream = (DIOSTREAMTLS<DIOWINDOWSSTREAMTCPIP>*)diostream;
                                                                                                    tlsstream->SetHandshakeSiblingPump(DIOWINDOWSSTREAMTCPIPSERVER::DIOWINDOWSSTREAMTCPIPSERVER_HandshakeSiblingPump, diostreamserver);
                                                                                                    tlsok = tlsstream->Handshake_ServerAccepted();
                                                                                                    tlsstream->SetHandshakeSiblingPump(NULL, NULL);
                                                                                                  }
                                                                                                #endif
                                                                                                if(!tlsok)
                                                                                                  {
                                                                                                    diostream->SetEvent(DIOWINDOWSTCPIPSERVERFSMEVENT_DISCONNECTING);
                                                                                                    break;
                                                                                                  }
                                                                                                diostream->SetEvent(DIOWINDOWSTCPIPSERVERFSMEVENT_CONNECTED);
                                                                                                diostream->SetStatus(DIOSTREAMSTATUS_CONNECTED);
                                                                                              }
                                                                                              break;

                                                                                    default:  diostream->SetStatus(DIOSTREAMSTATUS_GETTINGCONNECTION);
                                                                                              break;
                                                                                  }
                                                                              }
                                                                            break;

                  case DIOWINDOWSTCPIPSERVERFSMSTATE_CONNECTED          : break;

                  case DIOWINDOWSTCPIPSERVERFSMSTATE_WAITINGTOREAD      : { struct timeval  waitd;
                                                                            fd_set          read_flags;
                                                                            fd_set          write_flags;
                                                              
                                                                            if(diostream->GetHandleSocket() == INVALID_SOCKET)
                                                                              {
                                                                                diostream->SetEvent(DIOWINDOWSTCPIPSERVERFSMEVENT_DISCONNECTING);
                                                                                break;
                                                                              }

                                                                            waitd.tv_sec  = 0;
                                                                            waitd.tv_usec = 100;

                                                                            FD_ZERO(&read_flags);
                                                                            FD_ZERO(&write_flags);

                                                                            if(!diostream->IsBlockRead()) FD_SET(diostream->GetHandleSocket(), &read_flags);
                                                                            if(!diostream->IsBlockWrite())
                                                                              {
                                                                                if(diostream->outbuffer->GetSize()) FD_SET(diostream->GetHandleSocket(), &write_flags);
                                                                              }

                                                                            int error = select((int)(diostream->GetHandleSocket())+1, &read_flags, &write_flags, (fd_set*)NULL, &waitd);
                                                                            if(error == SOCKET_ERROR)   //Socket ready for reading
                                                                              {
                                                                                diostream->SetEvent(DIOWINDOWSTCPIPSERVERFSMEVENT_DISCONNECTING);
                                                                                break;
                                                                              }

                                                                            if(FD_ISSET(diostream->GetHandleSocket(), &read_flags))  //Socket ready for reading
                                                                              {
                                                                                XBYTE  buffer[DIOSTREAM_MAXBUFFER];
                                                                                XDWORD drained = 0;
                                                                                bool   broken  = false;

                                                                                FD_CLR(diostream->GetHandleSocket(), &read_flags);

                                                                                while(drained < (4 * 1024 * 1024))
                                                                                  {
                                                                                    int size = recv(diostream->GetHandleSocket(), (char*)buffer, DIOSTREAM_MAXBUFFER, 0);
                                                                                    if(size == SOCKET_ERROR)
                                                                                      {
                                                                                        if(WSAGetLastError() == WSAEWOULDBLOCK)
                                                                                          {
                                                                                            break;
                                                                                          }

                                                                                        broken = true;
                                                                                        break;
                                                                                      }

                                                                                    if(!size)
                                                                                      {
                                                                                        broken = true;
                                                                                        break;
                                                                                      }

                                                                                    diostream->inbuffer->Add(buffer, (XDWORD)size);
                                                                                    diostream->AddNBytesRead((XDWORD)size);
                                                                                    diostreamserver->nbytesread += (XDWORD)size;
                                                                                    drained += (XDWORD)size;

                                                                                    if(size < DIOSTREAM_MAXBUFFER)
                                                                                      {
                                                                                        break;
                                                                                      }
                                                                                  }

                                                                                if(broken)
                                                                                  {
                                                                                    diostream->SetEvent(DIOWINDOWSTCPIPSERVERFSMEVENT_DISCONNECTING);
                                                                                    break;
                                                                                  }
                                                                              }

                                                                            if(FD_ISSET(diostream->GetHandleSocket(), &write_flags))  //Socket ready for writing
                                                                              {
                                                                                XDWORD pending   = diostream->outbuffer->GetSize();
                                                                                XDWORD senttotal = 0;
                                                                                bool   broken    = false;

                                                                                FD_CLR(diostream->GetHandleSocket(), &write_flags);

                                                                                if(pending > (4 * 1024 * 1024))
                                                                                  {
                                                                                    pending = (4 * 1024 * 1024);
                                                                                  }

                                                                                diostream->outbuffer->SetBlocked(true);

                                                                                XBYTE* outptr = diostream->outbuffer->Get();
                                                                                while(outptr && (senttotal < pending))
                                                                                  {
                                                                                    int chunk = (int)(pending - senttotal);
                                                                                    if(chunk > DIOSTREAM_MAXBUFFER) chunk = DIOSTREAM_MAXBUFFER;

                                                                                    int size = send(diostream->GetHandleSocket(), (char*)(outptr + senttotal), chunk, 0);
                                                                                    if(size == SOCKET_ERROR)
                                                                                      {
                                                                                        if(WSAGetLastError() != WSAEWOULDBLOCK)
                                                                                          {
                                                                                            broken = true;
                                                                                          }

                                                                                        break;
                                                                                      }

                                                                                    if(!size)
                                                                                      {
                                                                                        break;
                                                                                      }

                                                                                    senttotal += (XDWORD)size;
                                                                                    if(size < chunk)
                                                                                      {
                                                                                        break;
                                                                                      }
                                                                                  }

                                                                                diostream->outbuffer->SetBlocked(false);

                                                                                if(broken)
                                                                                  {
                                                                                    diostream->SetEvent(DIOWINDOWSTCPIPSERVERFSMEVENT_DISCONNECTING);
                                                                                    break;
                                                                                  }

                                                                                if(senttotal)
                                                                                  {
                                                                                    diostream->outbuffer->Extract(NULL, 0, senttotal);
                                                                                    diostream->AddNBytesWrite(senttotal);
                                                                                    diostreamserver->nbyteswrite += senttotal;
                                                                                  }
                                                                              }
                                                                          }
                                                                          break;

                  case DIOWINDOWSTCPIPSERVERFSMSTATE_SENDINGDATA        : break;

                  case DIOWINDOWSTCPIPSERVERFSMSTATE_DISCONNECTING      : break;

                }
            }
           else
            {
              if(diostream->GetEvent()<DIOWINDOWSTCPIPSERVER_LASTEVENT)
                {
                  diostream->CheckTransition();

                  switch(diostream->GetCurrentState())
                    {
                      case DIOWINDOWSTCPIPSERVERFSMSTATE_NONE                 : break;

                      case DIOWINDOWSTCPIPSERVERFSMSTATE_GETTINGCONNECTION    : if(diostreamserver->enumservers)
                                                                                  {
                                                                                    if(diostreamserver->enumservers->GetXTimer()) 
                                                                                      {
                                                                                        diostreamserver->enumservers->GetXTimer()->AddSeconds(DIOSTREAMTCPIP_TIMEOUTENUMSERVERSIGNAL);
                                                                                      }
                                                                                  }                                                                                
                                                                                break;

                      case DIOWINDOWSTCPIPSERVERFSMSTATE_CONNECTED            : { diostream->SetServerMultiSocketSession(true);

                                                                                  DIOSTREAM_XEVENT xevent(diostream, DIOSTREAM_XEVENT_TYPE_CONNECTED);
                                                                                  xevent.SetDIOStream(diostream);
                                                                                  diostreamserver->PostEvent(&xevent);

                                                                                  diostream->SetEvent(DIOWINDOWSTCPIPSERVERFSMEVENT_WAITINGTOREAD);

                                                                                  // Defer CreateStream until after this iteration (vector mutation safety).
                                                                                  needacceptslot = true;
                                                                                }
                                                                                break;

                      case DIOWINDOWSTCPIPSERVERFSMSTATE_WAITINGTOREAD        : break;

                      case DIOWINDOWSTCPIPSERVERFSMSTATE_SENDINGDATA          : break;

                      case DIOWINDOWSTCPIPSERVERFSMSTATE_DISCONNECTING        : { DIOSTREAM_XEVENT xevent(diostream, DIOSTREAM_XEVENT_TYPE_DISCONNECTED);
                                                                                  xevent.SetDIOStream(diostream);
                                                                                  diostreamserver->PostEvent(&xevent);

                                                                                  // Start grace period before DeleteAllStreamDisconnected frees session streams.
                                                                                  if(diostream->GetXTimerConnection())
                                                                                    {
                                                                                      diostream->GetXTimerConnection()->Reset();
                                                                                    }
                                                                                  
                                                                                  diostream->SetStatus(DIOSTREAMSTATUS_DISCONNECTED);
                                                                                }
                                                                                break;

                    }
                }
            }
        }
    }

  if(needacceptslot)
    {
      diostreamserver->CreateStream();
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @brief      During one accept-slot TLS handshake, flush TX/RX on already-connected peers.
* @note       Handshake_Server blocks the accept thread; without this, challenge Write stalls
*             and concurrent CLIENT1/CLIENT2/VIEWER fail Auth (clients-before-server).
*
*---------------------------------------------------------------------------------------------------------------------*/

void DIOWINDOWSSTREAMTCPIPSERVER::DIOWINDOWSSTREAMTCPIPSERVER_HandshakeSiblingPump(void* context, void* selfstream)
{
  DIOWINDOWSSTREAMTCPIPSERVER* diostreamserver = (DIOWINDOWSSTREAMTCPIPSERVER*)context;
  DIOWINDOWSSTREAMTCPIP*       self            = (DIOWINDOWSSTREAMTCPIP*)selfstream;

  if(!diostreamserver || !diostreamserver->GetMultiSocketStreams())
    {
      return;
    }

  for(XDWORD c=0; c<diostreamserver->GetMultiSocketStreams()->GetSize(); c++)
    {
      DIOWINDOWSSTREAMTCPIP* peer = (DIOWINDOWSSTREAMTCPIP*)diostreamserver->GetMultiSocketStreams()->Get(c);
      if(!peer || (peer == self))
        {
          continue;
        }

      if(!peer->GetServerMultiSocketSession())
        {
          continue;
        }

      if(peer->GetStatus() != DIOSTREAMSTATUS_CONNECTED)
        {
          continue;
        }

      peer->SocketBuffers_Exchange();
    }
}

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOWINDOWSSTREAMTCPIPSERVER::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_WINDOWS
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOWINDOWSSTREAMTCPIPSERVER::Clean()
{
  threadconnection   = NULL;
  closing            = false;
}



