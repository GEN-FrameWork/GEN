/**-------------------------------------------------------------------------------------------------------------------
*
* @file       DIOStreamWebSocketClient.cpp
*
* @class      DIOSTREAMWEBSOCKETCLIENT
* @brief      Data Input/Output Stream WebSocket client class
* @ingroup    DATAIO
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

#include "DIOStreamWebSocketClient.h"

#include "XFactory.h"
#include "XBuffer.h"
#include "XRand.h"
#include "XTimer.h"

#include "HashSHA1.h"

#include "DIOFactory.h"
#include "DIOStreamTCPIP.h"
#include "DIOStreamTCPIPProxy.h"
#include "DIOWebClient.h"
#include "DIOWebHeader.h"

#ifdef DIO_STREAMTLS_ACTIVE
#include "DIOStreamTLSConfig.h"
#include "DIOStreamTLSMessages.h"
#endif



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOSTREAMWEBSOCKETCLIENTCONFIG::DIOSTREAMWEBSOCKETCLIENTCONFIG()
* @brief      Constructor of class
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMWEBSOCKETCLIENTCONFIG::DIOSTREAMWEBSOCKETCLIENTCONFIG()
{
  Clean();

  type = DIOSTREAMTYPE_TCPIP;
  mode = DIOSTREAMMODE_CLIENT;

  #ifdef DIO_STREAMTLS_ACTIVE

  streamcfg = GEN_NEW DIOSTREAMTLSCONFIG();

  if(streamcfg)
    {
      DIOSTREAMTLSCONFIG* tlsconfig = (DIOSTREAMTLSCONFIG*)streamcfg;

      #ifdef DIO_STREAMTLS12_ACTIVE
      tlsconfig->SetMinVersion(DIOSTREAMTLS_MSG_VERSION_TLS_1_2);
      #endif

      tlsconfig->ApplicationProtocol_Add(DIOSTREAMTLS_ALPN_TYPE_HTTP_1_1);
    }

  #else

  streamcfg = GEN_NEW DIOSTREAMTCPIPCONFIG();

  #endif

  if(streamcfg)
    {
      streamcfg->SetMode(DIOSTREAMMODE_CLIENT);
      streamcfg->SetIsTLS(false);
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOSTREAMWEBSOCKETCLIENTCONFIG::~DIOSTREAMWEBSOCKETCLIENTCONFIG()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMWEBSOCKETCLIENTCONFIG::~DIOSTREAMWEBSOCKETCLIENTCONFIG()
{
  if(streamcfg)
    {
      GEN_DELETE streamcfg;
      streamcfg = NULL;
    }

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOSTREAMWEBSOCKETCLIENTCONFIG::URL_Set(XCHAR* url)
* @brief      Parse a WebSocket URL and store host, port, resource and TLS usage
* @ingroup    DATAIO
*
* @param[in]  url : URL to parse.
*
* @return     bool : true if the URL is valid; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMWEBSOCKETCLIENTCONFIG::URL_Set(XCHAR* url)
{
  XSTRING work;
  XSTRING hostport;
  int     slash;
  int     colon;
  int     bracketend;
  bool    secure = false;
  int     parsedport = 0;

  if(!url || !url[0]) return false;

  this->url = url;
  work      = url;
  host.Empty();
  resource.Empty();

  if(work.Find(DIOSTREAMWEBSOCKETCLIENT_URLID_SECURE, true) == 0)
    {
      secure = true;
      work.DeleteCharacters(0, 6);
    }
   else if(work.Find(DIOSTREAMWEBSOCKETCLIENT_URLID, true) == 0)
    {
      work.DeleteCharacters(0, 5);
    }
   else if(work.Find(DIOURL_WEBURLID_SECURE, true) == 0)
    {
      secure = true;
      work.DeleteCharacters(0, 8);
    }
   else if(work.Find(DIOURL_WEBURLID, true) == 0)
    {
      work.DeleteCharacters(0, 7);
    }

  slash = work.Find(NL("/"), true);
  if(slash != XSTRING_NOTFOUND)
    {
      work.Copy(0, slash, hostport);
      work.Copy(slash, resource);
    }
   else
    {
      hostport = work;
      resource = NL("/");
    }

  if(hostport.IsEmpty()) return false;

  if(hostport[0] == _C('['))
    {
      bracketend = hostport.FindCharacter(_C(']'));
      if(bracketend == XSTRING_NOTFOUND) return false;

      hostport.Copy(0, bracketend + 1, host);

      if(((XDWORD)(bracketend + 1) < hostport.GetSize()) && (hostport[bracketend + 1] == _C(':')))
        {
          XSTRING portstring;

          hostport.Copy(bracketend + 2, portstring);
          parsedport = portstring.ConvertToInt();
        }
    }
   else
    {
      colon = hostport.FindCharacter(_C(':'), 0, true);
      if(colon != XSTRING_NOTFOUND)
        {
          XSTRING portstring;

          hostport.Copy(0, colon, host);
          hostport.Copy(colon + 1, portstring);
          parsedport = portstring.ConvertToInt();
        }
       else
        {
          host = hostport;
        }
    }

  if(host.IsEmpty()) return false;

  if(parsedport > 0) port = parsedport;
   else port = secure?DIOSTREAMWEBSOCKETCLIENT_DEFAULTSECUREPORT:DIOSTREAMWEBSOCKETCLIENT_DEFAULTPORT;

  SetIsTLS(secure);

  if(streamcfg)
    {
      streamcfg->GetRemoteURL()->Set(host.Get());
      streamcfg->SetRemotePort(port);
      streamcfg->SetIsTLS(secure);
      streamcfg->SetMode(DIOSTREAMMODE_CLIENT);
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOSTREAMWEBSOCKETCLIENTCONFIG::URL_Set(XSTRING& url)
* @brief      Parse a WebSocket URL and store host, port, resource and TLS usage
* @ingroup    DATAIO
*
* @param[in]  url : URL to parse.
*
* @return     bool : true if the URL is valid; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMWEBSOCKETCLIENTCONFIG::URL_Set(XSTRING& url)
{
  return URL_Set(url.Get());
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOURL* DIOSTREAMWEBSOCKETCLIENTCONFIG::GetURL()
* @brief      Get URL
* @ingroup    DATAIO
*
* @return     DIOURL* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOURL* DIOSTREAMWEBSOCKETCLIENTCONFIG::GetURL()
{
  return &url;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* DIOSTREAMWEBSOCKETCLIENTCONFIG::GetHost()
* @brief      Get host
* @ingroup    DATAIO
*
* @return     XSTRING* : Pointer to the requested string; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOSTREAMWEBSOCKETCLIENTCONFIG::GetHost()
{
  return &host;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* DIOSTREAMWEBSOCKETCLIENTCONFIG::GetResource()
* @brief      Get resource
* @ingroup    DATAIO
*
* @return     XSTRING* : Pointer to the requested string; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOSTREAMWEBSOCKETCLIENTCONFIG::GetResource()
{
  return &resource;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int DIOSTREAMWEBSOCKETCLIENTCONFIG::GetPort()
* @brief      Get port
* @ingroup    DATAIO
*
* @return     int : Requested value.
*
* --------------------------------------------------------------------------------------------------------------------*/
int DIOSTREAMWEBSOCKETCLIENTCONFIG::GetPort()
{
  return port;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOSTREAMWEBSOCKETCLIENTCONFIG::SetPort(int port)
* @brief      Set port
* @ingroup    DATAIO
*
* @param[in]  port : Port number to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMWEBSOCKETCLIENTCONFIG::SetPort(int port)
{
  if(port <= 0) return false;

  this->port = port;

  if(streamcfg) streamcfg->SetRemotePort(port);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* DIOSTREAMWEBSOCKETCLIENTCONFIG::GetProtocol()
* @brief      Get protocol
* @ingroup    DATAIO
*
* @return     XSTRING* : Pointer to the requested string; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOSTREAMWEBSOCKETCLIENTCONFIG::GetProtocol()
{
  return &protocol;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* DIOSTREAMWEBSOCKETCLIENTCONFIG::GetOrigin()
* @brief      Get origin
* @ingroup    DATAIO
*
* @return     XSTRING* : Pointer to the requested string; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOSTREAMWEBSOCKETCLIENTCONFIG::GetOrigin()
{
  return &origin;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* DIOSTREAMWEBSOCKETCLIENTCONFIG::GetExtraHeader()
* @brief      Get extra header
* @ingroup    DATAIO
*
* @return     XSTRING* : Pointer to the requested string; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOSTREAMWEBSOCKETCLIENTCONFIG::GetExtraHeader()
{
  return &extraheader;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int DIOSTREAMWEBSOCKETCLIENTCONFIG::GetTimeout()
* @brief      Get timeout
* @ingroup    DATAIO
*
* @return     int : Requested value.
*
* --------------------------------------------------------------------------------------------------------------------*/
int DIOSTREAMWEBSOCKETCLIENTCONFIG::GetTimeout()
{
  return timeout;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOSTREAMWEBSOCKETCLIENTCONFIG::SetTimeout(int timeout)
* @brief      Set timeout
* @ingroup    DATAIO
*
* @param[in]  timeout : Timeout value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOSTREAMWEBSOCKETCLIENTCONFIG::SetTimeout(int timeout)
{
  this->timeout = timeout;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XDWORD DIOSTREAMWEBSOCKETCLIENTCONFIG::GetMaxFrameSize()
* @brief      Get max frame size
* @ingroup    DATAIO
*
* @return     XDWORD : Requested value.
*
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOSTREAMWEBSOCKETCLIENTCONFIG::GetMaxFrameSize()
{
  return maxframesize;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOSTREAMWEBSOCKETCLIENTCONFIG::SetMaxFrameSize(XDWORD maxframesize)
* @brief      Set max frame size
* @ingroup    DATAIO
*
* @param[in]  maxframesize : Maxframesize value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMWEBSOCKETCLIENTCONFIG::SetMaxFrameSize(XDWORD maxframesize)
{
  if(!maxframesize) return false;

  this->maxframesize = maxframesize;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOSTREAMTCPIPCONFIG* DIOSTREAMWEBSOCKETCLIENTCONFIG::GetStreamCFG()
* @brief      Get stream CFG
* @ingroup    DATAIO
*
* @return     DIOSTREAMTCPIPCONFIG* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMTCPIPCONFIG* DIOSTREAMWEBSOCKETCLIENTCONFIG::GetStreamCFG()
{
  return streamcfg;
}


#ifdef DIO_STREAMTLS_ACTIVE

/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOSTREAMTLSCONFIG* DIOSTREAMWEBSOCKETCLIENTCONFIG::GetStreamTLSCFG()
* @brief      Get stream TLS CFG
* @ingroup    DATAIO
*
* @return     DIOSTREAMTLSCONFIG* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMTLSCONFIG* DIOSTREAMWEBSOCKETCLIENTCONFIG::GetStreamTLSCFG()
{
  return (DIOSTREAMTLSCONFIG*)streamcfg;
}

#endif


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOSTREAMWEBSOCKETCLIENTCONFIG::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOSTREAMWEBSOCKETCLIENTCONFIG::Clean()
{
  url.Empty();
  host.Empty();
  resource = NL("/");
  port         = DIOSTREAMWEBSOCKETCLIENT_DEFAULTPORT;
  protocol.Empty();
  origin.Empty();
  extraheader.Empty();
  timeout      = DIOSTREAMWEBSOCKETCLIENT_DEFAULTTIMEOUT;
  maxframesize = DIOSTREAMWEBSOCKETCLIENT_DEFAULTMAXFRAMESIZE;
  streamcfg    = NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOSTREAMWEBSOCKETCLIENT::DIOSTREAMWEBSOCKETCLIENT()
* @brief      Constructor of class
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMWEBSOCKETCLIENT::DIOSTREAMWEBSOCKETCLIENT() : DIOSTREAM()
{
  Clean();

  config        = GEN_NEW DIOSTREAMWEBSOCKETCLIENTCONFIG();
  isownerconfig = true;
  mutexprotocol = GEN_XFACTORY.Create_Mutex();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOSTREAMWEBSOCKETCLIENT::DIOSTREAMWEBSOCKETCLIENT(DIOSTREAMWEBSOCKETCLIENTCONFIG* config)
* @brief      Constructor of class
* @ingroup    DATAIO
*
* @param[in]  config : Configuration object to use.
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMWEBSOCKETCLIENT::DIOSTREAMWEBSOCKETCLIENT(DIOSTREAMWEBSOCKETCLIENTCONFIG* config) : DIOSTREAM()
{
  Clean();

  this->config  = config;
  isownerconfig = false;
  mutexprotocol = GEN_XFACTORY.Create_Mutex();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOSTREAMWEBSOCKETCLIENT::~DIOSTREAMWEBSOCKETCLIENT()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMWEBSOCKETCLIENT::~DIOSTREAMWEBSOCKETCLIENT()
{
  Close();

  if(mutexprotocol)
    {
      GEN_XFACTORY.Delete_Mutex(mutexprotocol);
      mutexprotocol = NULL;
    }

  if(isownerconfig && config)
    {
      GEN_DELETE config;
      config = NULL;
    }

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOSTREAMCONFIG* DIOSTREAMWEBSOCKETCLIENT::GetConfig()
* @brief      Get config
* @ingroup    DATAIO
*
* @return     DIOSTREAMCONFIG* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMCONFIG* DIOSTREAMWEBSOCKETCLIENT::GetConfig()
{
  return config;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOSTREAMWEBSOCKETCLIENT::SetConfig(DIOSTREAMCONFIG* config)
* @brief      Set config
* @ingroup    DATAIO
*
* @param[in]  config : Configuration object to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMWEBSOCKETCLIENT::SetConfig(DIOSTREAMCONFIG* config)
{
  DIOSTREAMWEBSOCKETCLIENTCONFIG* websocketconfig = (DIOSTREAMWEBSOCKETCLIENTCONFIG*)config;

  if(!websocketconfig) return false;

  if(isownerconfig && this->config && (this->config != websocketconfig))
    {
      GEN_DELETE this->config;
    }

  this->config  = websocketconfig;
  isownerconfig = false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOSTREAMWEBSOCKETCLIENT::Open()
* @brief      Open
* @ingroup    DATAIO
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMWEBSOCKETCLIENT::Open()
{
  if(!config) return false;
  if(config->GetHost()->IsEmpty())
    {
      websocketerror = DIOSTREAMWEBSOCKETCLIENT_ERROR_CONFIGURATION;
      SetLastDIOError(DIOSTREAMERROR_URLNOTVALID);
      return false;
    }

  if(diostream) Close();

  websocketerror = DIOSTREAMWEBSOCKETCLIENT_ERROR_NONE;
  SetLastDIOError(DIOSTREAMERROR_NONE);
  negotiatedprotocol.Empty();
  fragmentbuffer.Delete();
  fragmentopcode = 0;
  fragmentactive = false;
  closereceived  = false;
  closesent      = false;
  ResetXBuffers();

  SetStatus(DIOSTREAMSTATUS_GETTINGCONNECTION);

  if(!Stream_Create())
    {
      websocketerror = DIOSTREAMWEBSOCKETCLIENT_ERROR_TRANSPORT;
      SetStatus(DIOSTREAMSTATUS_DISCONNECTED);
      return false;
    }

  if(!Handshake())
    {
      if(websocketerror == DIOSTREAMWEBSOCKETCLIENT_ERROR_NONE) websocketerror = DIOSTREAMWEBSOCKETCLIENT_ERROR_HANDSHAKE;
      Stream_Destroy();
      SetStatus(DIOSTREAMSTATUS_DISCONNECTED);
      return false;
    }

  SetStatus(DIOSTREAMSTATUS_CONNECTED);
  if(xtimerconnection)  xtimerconnection->Reset();
  if(xtimernotactivity) xtimernotactivity->Reset();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOSTREAMWEBSOCKETCLIENT::Disconnect()
* @brief      Disconnect
* @ingroup    DATAIO
*
* @return     bool : true if the condition is met; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMWEBSOCKETCLIENT::Disconnect()
{
  bool status = true;

  if(mutexprotocol) mutexprotocol->Lock();

  if(diostream && (GetStatus() == DIOSTREAMSTATUS_CONNECTED) && !closesent)
    {
      XBYTE closepayload[2];

      closepayload[0] = 0x03;
      closepayload[1] = 0xE8;
      status = Frame_Write(DIOSTREAMWEBSOCKETCLIENT_OPCODE_CLOSE, closepayload, 2);
      closesent = true;
    }

  if(diostream) status = diostream->Disconnect() && status;

  SetStatus(DIOSTREAMSTATUS_DISCONNECTED);

  if(mutexprotocol) mutexprotocol->UnLock();

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOSTREAMWEBSOCKETCLIENT::Close()
* @brief      Close
* @ingroup    DATAIO
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMWEBSOCKETCLIENT::Close()
{
  bool status = true;

  if(mutexprotocol) mutexprotocol->Lock();

  if(diostream && (GetStatus() == DIOSTREAMSTATUS_CONNECTED) && !closesent)
    {
      XBYTE closepayload[2];

      closepayload[0] = 0x03;
      closepayload[1] = 0xE8;
      status = Frame_Write(DIOSTREAMWEBSOCKETCLIENT_OPCODE_CLOSE, closepayload, 2);
      closesent = true;
    }

  status = Stream_Destroy() && status;

  fragmentbuffer.Delete();
  fragmentactive = false;
  SetStatus(DIOSTREAMSTATUS_DISCONNECTED);

  if(mutexprotocol) mutexprotocol->UnLock();

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XDWORD DIOSTREAMWEBSOCKETCLIENT::Read(XBYTE* buffer, XDWORD size)
* @brief      Read
* @ingroup    DATAIO
*
* @param[in]  buffer : Buffer to use.
* @param[in]  size : Size value.
*
* @return     XDWORD : Requested value.
*
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOSTREAMWEBSOCKETCLIENT::Read(XBYTE* buffer, XDWORD size)
{
  GetInXBuffer();

  return DIOSTREAM::Read(buffer, size);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XDWORD DIOSTREAMWEBSOCKETCLIENT::Read(XBUFFER& xbuffer)
* @brief      Read
* @ingroup    DATAIO
*
* @param[in]  xbuffer : Buffer to use.
*
* @return     XDWORD : Requested value.
*
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOSTREAMWEBSOCKETCLIENT::Read(XBUFFER& xbuffer)
{
  GetInXBuffer();

  if(!inbuffer || inbuffer->IsEmpty())
    {
      xbuffer.Delete();
      return 0;
    }

  return DIOSTREAM::Read(xbuffer);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XDWORD DIOSTREAMWEBSOCKETCLIENT::Write(XBYTE* buffer, XDWORD size)
* @brief      Write
* @ingroup    DATAIO
*
* @param[in]  buffer : Buffer to use.
* @param[in]  size : Size value.
*
* @return     XDWORD : Requested value.
*
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOSTREAMWEBSOCKETCLIENT::Write(XBYTE* buffer, XDWORD size)
{
  if(!buffer || !size) return 0;
  if(GetStatus() != DIOSTREAMSTATUS_CONNECTED) return 0;

  if(mutexprotocol) mutexprotocol->Lock();

  if(!Frame_Write(DIOSTREAMWEBSOCKETCLIENT_OPCODE_BINARY, buffer, size))
    {
      if(mutexprotocol) mutexprotocol->UnLock();
      return 0;
    }

  AddNBytesWrite(size);
  if(xtimernotactivity) xtimernotactivity->Reset();

  if(mutexprotocol) mutexprotocol->UnLock();

  return size;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOSTREAMWEBSOCKETCLIENT::WriteText(XCHAR* string)
* @brief      Write text
* @ingroup    DATAIO
*
* @param[in]  string : String to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMWEBSOCKETCLIENT::WriteText(XCHAR* string)
{
  XSTRING text;
  XBUFFER utf8;

  if(!string) return false;
  if(GetStatus() != DIOSTREAMSTATUS_CONNECTED) return false;

  text = string;
  if(!text.ConvertToUTF8(utf8, false)) return false;

  if(mutexprotocol) mutexprotocol->Lock();

  if(!Frame_Write(DIOSTREAMWEBSOCKETCLIENT_OPCODE_TEXT, utf8.Get(), utf8.GetSize()))
    {
      if(mutexprotocol) mutexprotocol->UnLock();
      return false;
    }

  AddNBytesWrite(utf8.GetSize());
  if(xtimernotactivity) xtimernotactivity->Reset();

  if(mutexprotocol) mutexprotocol->UnLock();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOSTREAMWEBSOCKETCLIENT::WriteText(XSTRING& string)
* @brief      Write text
* @ingroup    DATAIO
*
* @param[in]  string : String to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMWEBSOCKETCLIENT::WriteText(XSTRING& string)
{
  return WriteText(string.Get());
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOSTREAMWEBSOCKETCLIENT::WritePing(XBYTE* buffer, XDWORD size)
* @brief      Write ping
* @ingroup    DATAIO
*
* @param[in]  buffer : Buffer to use.
* @param[in]  size : Size value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMWEBSOCKETCLIENT::WritePing(XBYTE* buffer, XDWORD size)
{
  if(size > DIOSTREAMWEBSOCKETCLIENT_CONTROLMAXPAYLOAD) return false;
  if(GetStatus() != DIOSTREAMSTATUS_CONNECTED) return false;

  if(mutexprotocol) mutexprotocol->Lock();

  if(!Frame_Write(DIOSTREAMWEBSOCKETCLIENT_OPCODE_PING, buffer, size))
    {
      if(mutexprotocol) mutexprotocol->UnLock();
      return false;
    }

  if(mutexprotocol) mutexprotocol->UnLock();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XBUFFER* DIOSTREAMWEBSOCKETCLIENT::GetInXBuffer()
* @brief      Get in X buffer
* @ingroup    DATAIO
*
* @return     XBUFFER* : Pointer to the requested buffer; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
XBUFFER* DIOSTREAMWEBSOCKETCLIENT::GetInXBuffer()
{
  if(mutexprotocol) mutexprotocol->Lock();

  FrameInput_Process();

  if(mutexprotocol) mutexprotocol->UnLock();

  return inbuffer;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOSTREAM* DIOSTREAMWEBSOCKETCLIENT::GetDIOStreamBase()
* @brief      Get DIO stream base
* @ingroup    DATAIO
*
* @return     DIOSTREAM* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAM* DIOSTREAMWEBSOCKETCLIENT::GetDIOStreamBase()
{
  return diostream;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* DIOSTREAMWEBSOCKETCLIENT::GetNegotiatedProtocol()
* @brief      Get negotiated protocol
* @ingroup    DATAIO
*
* @return     XSTRING* : Pointer to the requested string; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOSTREAMWEBSOCKETCLIENT::GetNegotiatedProtocol()
{
  return &negotiatedprotocol;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOSTREAMWEBSOCKETCLIENT_ERROR DIOSTREAMWEBSOCKETCLIENT::GetLastWebSocketError()
* @brief      Get last web socket error
* @ingroup    DATAIO
*
* @return     DIOSTREAMWEBSOCKETCLIENT_ERROR : Requested value.
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMWEBSOCKETCLIENT_ERROR DIOSTREAMWEBSOCKETCLIENT::GetLastWebSocketError()
{
  return websocketerror;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOSTREAMWEBSOCKETCLIENT::Stream_Create()
* @brief      Open the TCP/IP or TLS transport through DIOWEBCLIENT
* @ingroup    DATAIO
*
* @return     bool : true if the required transport is available; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMWEBSOCKETCLIENT::Stream_Create()
{
  DIOSTREAMTCPIPCONFIG*     streamcfg;
  DIOSTREAMTCPIPCONFIG*     webstreamcfg;
  DIOSTREAMTCPIPPROXYCFG*   proxycfg;
  DIOSTREAMTCPIPPROXYCFG*   webproxycfg;

  if(!config) return false;

  streamcfg = config->GetStreamCFG();
  if(!streamcfg) return false;

  #ifndef DIO_STREAMTLS_ACTIVE
  if(config->IsTLS()) return false;
  #endif

  Stream_Destroy();

  webclient = GEN_NEW DIOWEBCLIENT();
  if(!webclient) return false;

  webstreamcfg = webclient->GetStreamCFG();
  if(!webstreamcfg)
    {
      GEN_DELETE webclient;
      webclient = NULL;
      return false;
    }

  proxycfg    = streamcfg->GetProxyCFG();
  webproxycfg = webstreamcfg->GetProxyCFG();
  if(proxycfg && webproxycfg && !proxycfg->GetURL()->IsEmpty() && (proxycfg->GetPort() > 0))
    {
      webproxycfg->SetType(proxycfg->GetType());
      webproxycfg->GetURL()->Set(proxycfg->GetURL()->Get());
      webproxycfg->SetPort(proxycfg->GetPort());
      webproxycfg->GetLogin()->Set(proxycfg->GetLogin()->Get());
      webproxycfg->GetPassword()->Set(proxycfg->GetPassword()->Get());
    }

  if(streamcfg->GetLocalIP() && !streamcfg->GetLocalIP()->IsEmpty())
    {
      XSTRING localip;

      if(streamcfg->GetLocalIP()->GetXString(localip)) webstreamcfg->GetLocalIP()->Set(localip);
    }

  webclient->Set_Port(config->GetPort());

  #ifdef DIO_STREAMTLS_ACTIVE

  if(config->IsTLS())
    {
      DIOSTREAMTLSCONFIG* sourcetls = config->GetStreamTLSCFG();
      DIOSTREAMTLSCONFIG* desttls   = webclient->GetStreamTLSCFG();

      if(!sourcetls || !desttls)
        {
          GEN_DELETE webclient;
          webclient = NULL;
          return false;
        }

      for(XDWORD index=0; index<sourcetls->GetTrustedRoots()->GetSize(); index++)
        {
          XBUFFER* root = sourcetls->GetTrustedRoots()->Get(index);

          if(root) desttls->TrustedRoot_Add(*root);
        }
    }

  #endif

  diostream = webclient->OpenConnection((*config->GetURL()), config->GetTimeout());
  if(!diostream)
    {
      if(webclient->GetLastOperationError())
        {
          DIOSTREAMERROR streamerror = webclient->GetLastOperationError()->GetStreamError();

          if(streamerror != DIOSTREAMERROR_NONE) SetLastDIOError(streamerror);
           else SetLastDIOError(config->IsTLS()?DIOSTREAMERROR_TLSPROTOCOL:DIOSTREAMERROR_TCPCONNECTION);
        }

      GEN_DELETE webclient;
      webclient = NULL;
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOSTREAMWEBSOCKETCLIENT::Stream_Destroy()
* @brief      Close and destroy the inner transport stream
* @ingroup    DATAIO
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMWEBSOCKETCLIENT::Stream_Destroy()
{
  bool status = true;

  if(diostream)
    {
      status = diostream->Close();
      GEN_DIOFACTORY.DeleteStreamIO(diostream);
      diostream = NULL;
    }

  if(webclient)
    {
      GEN_DELETE webclient;
      webclient = NULL;
    }

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOSTREAMWEBSOCKETCLIENT::Handshake()
* @brief      Perform the HTTP upgrade handshake of the WebSocket client
* @ingroup    DATAIO
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMWEBSOCKETCLIENT::Handshake()
{
  DIOWEBHEADER request;
  DIOWEBHEADER response;
  XSTRING      key;
  XSTRING      line;
  XSTRING      hostheader;
  int          timeout;
  int          defaultport;

  if(!diostream || !config) return false;

  timeout     = config->GetTimeout();
  defaultport = config->IsTLS()?DIOSTREAMWEBSOCKETCLIENT_DEFAULTSECUREPORT:DIOSTREAMWEBSOCKETCLIENT_DEFAULTPORT;

  if(!Handshake_CreateKey(key)) return false;

  line.Format(NL("GET %s HTTP/1.1"), config->GetResource()->Get());
  request.AddLine(line);

  hostheader = NL("Host: ");
  hostheader += config->GetHost()->Get();
  if(config->GetPort() != defaultport)
    {
      XSTRING portstring;

      portstring.ConvertFromInt(config->GetPort());
      hostheader += NL(":");
      hostheader += portstring;
    }
  request.AddLine(hostheader);

  request.AddLine(NL("Upgrade: websocket"));
  request.AddLine(NL("Connection: Upgrade"));

  line.Format(NL("Sec-WebSocket-Key: %s"), key.Get());
  request.AddLine(line);
  request.AddLine(NL("Sec-WebSocket-Version: 13"));

  if(!config->GetProtocol()->IsEmpty())
    {
      line.Format(NL("Sec-WebSocket-Protocol: %s"), config->GetProtocol()->Get());
      request.AddLine(line);
    }

  if(!config->GetOrigin()->IsEmpty())
    {
      line.Format(NL("Origin: %s"), config->GetOrigin()->Get());
      request.AddLine(line);
    }

  request.AddLine(NL("User-Agent: GEN Stream WebSocket Client"));

  if(!config->GetExtraHeader()->IsEmpty())
    {
      request.AddLine((*config->GetExtraHeader()));
    }

  if(!request.Write(diostream, timeout))
    {
      websocketerror = DIOSTREAMWEBSOCKETCLIENT_ERROR_HANDSHAKE;
      return false;
    }

  if(!response.Read(diostream, timeout))
    {
      websocketerror = DIOSTREAMWEBSOCKETCLIENT_ERROR_HANDSHAKE;
      return false;
    }

  return Handshake_Validate(response, key);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOSTREAMWEBSOCKETCLIENT::Handshake_CreateKey(XSTRING& key)
* @brief      Create a random Sec-WebSocket-Key value
* @ingroup    DATAIO
*
* @param[in]  key : Key value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMWEBSOCKETCLIENT::Handshake_CreateKey(XSTRING& key)
{
  XBYTE   raw[16];
  XBUFFER buffer;

  key.Empty();

  if(!GEN_XRAND.Generate(raw, sizeof(raw))) return false;
  if(!buffer.Add(raw, sizeof(raw))) return false;

  return key.ConvertBinaryToBase64(buffer);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOSTREAMWEBSOCKETCLIENT::Handshake_CreateAccept(XSTRING& key, XSTRING& accept)
* @brief      Create the expected Sec-WebSocket-Accept value
* @ingroup    DATAIO
*
* @param[in]  key : Key value.
* @param[in]  accept : Accept value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMWEBSOCKETCLIENT::Handshake_CreateAccept(XSTRING& key, XSTRING& accept)
{
  HASHSHA1 sha1;
  XSTRING  source;
  XBUFFER  ascii;
  bool     status;

  accept.Empty();
  if(key.IsEmpty()) return false;

  source  = key;
  source += DIOSTREAMWEBSOCKETCLIENT_GUID;

  source.ConvertToASCII(ascii);
  status = sha1.Do(ascii.Get(), source.GetSize());
  if(!status) return false;

  return sha1.GetResult()->ConvertToBase64(accept);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOSTREAMWEBSOCKETCLIENT::Handshake_Validate(DIOWEBHEADER& header, XSTRING& key)
* @brief      Validate the HTTP upgrade response
* @ingroup    DATAIO
*
* @param[in]  header : Header to use.
* @param[in]  key : Key value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMWEBSOCKETCLIENT::Handshake_Validate(DIOWEBHEADER& header, XSTRING& key)
{
  XSTRING  expectedaccept;
  XSTRING  line;
  XSTRING  accept;
  XSTRING  upgrade;
  bool     connectionupgrade = false;
  XSTRING  protocol;
  XCHAR*   field;
  int      version = 0;
  int      subversion = 0;
  int      code = 0;
  XSTRING  codestring(DIOWEBHEADER_MAXLINE);

  if(!header.GetLines() || header.GetLines()->IsEmpty())
    {
      websocketerror = DIOSTREAMWEBSOCKETCLIENT_ERROR_HANDSHAKE;
      return false;
    }

  line = ((XSTRING*)header.GetLines()->Get(0))->Get();
  line.UnFormat(NL("HTTP/%d.%d %d %s"), &version, &subversion, &code, codestring.Get());
  codestring.AdjustSize();
  if(code != DIOWEBHEADER_RESULT_SWITCHINGPROTOCOLS)
    {
      websocketerror = DIOSTREAMWEBSOCKETCLIENT_ERROR_HANDSHAKE;
      return false;
    }

  field = header.GetFieldValue(NL("Upgrade"));
  if(!field)
    {
      websocketerror = DIOSTREAMWEBSOCKETCLIENT_ERROR_HANDSHAKE;
      return false;
    }
  upgrade = field;
  if(upgrade.Compare(NL("websocket"), true))
    {
      websocketerror = DIOSTREAMWEBSOCKETCLIENT_ERROR_HANDSHAKE;
      return false;
    }

  connectionupgrade = false;
  if(header.GetLines())
    {
      for(XDWORD index=0; index<header.GetLines()->GetSize(); index++)
        {
          XSTRING* headerline = (XSTRING*)header.GetLines()->Get(index);

          if(!headerline) continue;
          if(headerline->Find(NL("Connection:"), true) != 0) continue;
          if(headerline->Find(NL("Upgrade"), true) != XSTRING_NOTFOUND) connectionupgrade = true;
        }
    }

  if(!connectionupgrade)
    {
      websocketerror = DIOSTREAMWEBSOCKETCLIENT_ERROR_HANDSHAKE;
      return false;
    }

  if(!Handshake_CreateAccept(key, expectedaccept))
    {
      websocketerror = DIOSTREAMWEBSOCKETCLIENT_ERROR_HANDSHAKE;
      return false;
    }

  field = header.GetFieldValue(NL("Sec-WebSocket-Accept"));
  if(!field)
    {
      websocketerror = DIOSTREAMWEBSOCKETCLIENT_ERROR_HANDSHAKE;
      return false;
    }
  accept = field;
  if(accept.Compare(expectedaccept.Get(), false))
    {
      websocketerror = DIOSTREAMWEBSOCKETCLIENT_ERROR_HANDSHAKE;
      return false;
    }

  field = header.GetFieldValue(NL("Sec-WebSocket-Protocol"));
  if(field)
    {
      negotiatedprotocol = field;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOSTREAMWEBSOCKETCLIENT::FrameInput_Process()
* @brief      Decode available WebSocket frames into the application input buffer
* @ingroup    DATAIO
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMWEBSOCKETCLIENT::FrameInput_Process()
{
  XBYTE   opcode;
  bool    final;
  XBUFFER payload;

  if(!diostream) return false;
  if(GetStatus() == DIOSTREAMSTATUS_DISCONNECTED) return !inbuffer->IsEmpty();

  while(Frame_Read(opcode, final, payload))
    {
      if(!Frame_Handle(opcode, final, payload)) return false;
      if(GetStatus() == DIOSTREAMSTATUS_DISCONNECTED) break;
    }

  if(diostream->GetStatus() == DIOSTREAMSTATUS_DISCONNECTED)
    {
      if(!closereceived) websocketerror = DIOSTREAMWEBSOCKETCLIENT_ERROR_CLOSED;
      SetStatus(DIOSTREAMSTATUS_DISCONNECTED);
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOSTREAMWEBSOCKETCLIENT::Frame_Read(XBYTE& opcode, bool& final, XBUFFER& payload)
* @brief      Read one complete WebSocket frame from the transport stream
* @ingroup    DATAIO
*
* @param[in]  opcode : Opcode value.
* @param[in]  final : Final value.
* @param[in]  payload : Payload value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMWEBSOCKETCLIENT::Frame_Read(XBYTE& opcode, bool& final, XBUFFER& payload)
{
  XBUFFER* input;
  XDWORD   availablesize;
  XBYTE    header[2];
  XBYTE    mask[4];
  XQWORD   payloadsize = 0;
  XDWORD   headersize  = 2;
  bool     masked;
  XDWORD   maxframesize;

  payload.Delete();
  opcode = 0;
  final  = false;

  if(!diostream) return false;

  input = diostream->GetInXBuffer();
  if(!input) return false;

  availablesize = input->GetSize();
  if(availablesize < 2) return false;

  if(!input->Get(header, 2, 0)) return false;

  final     = (header[0] & 0x80)?true:false;
  opcode    = (XBYTE)(header[0] & 0x0F);
  masked    = (header[1] & 0x80)?true:false;
  payloadsize = (XQWORD)(header[1] & 0x7F);

  if(header[0] & 0x70)
    {
      Protocol_Fail();
      return false;
    }

  if(payloadsize == 126)
    {
      XBYTE extended[2];

      headersize += 2;
      if(availablesize < headersize) return false;
      if(!input->Get(extended, 2, 2)) return false;
      payloadsize = ((XQWORD)extended[0] << 8) | (XQWORD)extended[1];
    }
   else if(payloadsize == 127)
    {
      XBYTE extended[8];
      int   c;

      headersize += 8;
      if(availablesize < headersize) return false;
      if(!input->Get(extended, 8, 2)) return false;
      if(extended[0] & 0x80)
        {
          Protocol_Fail();
          return false;
        }

      payloadsize = 0;
      for(c=0; c<8; c++)
        {
          payloadsize = (payloadsize << 8) | (XQWORD)extended[c];
        }
    }

  if(masked) headersize += 4;

  maxframesize = config?config->GetMaxFrameSize():DIOSTREAMWEBSOCKETCLIENT_DEFAULTMAXFRAMESIZE;
  if(payloadsize > (XQWORD)maxframesize)
    {
      Protocol_Fail();
      return false;
    }

  if((opcode >= DIOSTREAMWEBSOCKETCLIENT_OPCODE_CLOSE) && ((!final) || (payloadsize > DIOSTREAMWEBSOCKETCLIENT_CONTROLMAXPAYLOAD)))
    {
      Protocol_Fail();
      return false;
    }

  if(availablesize < (headersize + (XDWORD)payloadsize)) return false;

  if(masked)
    {
      Protocol_Fail();
      return false;
    }

  if(input->Extract(NULL, 0, headersize) != headersize) return false;

  if(payloadsize)
    {
      if(!payload.Resize((XDWORD)payloadsize)) return false;
      if(input->Extract(payload.Get(), 0, (XDWORD)payloadsize) != (XDWORD)payloadsize)
        {
          payload.Delete();
          return false;
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOSTREAMWEBSOCKETCLIENT::Frame_Write(XBYTE opcode, XBYTE* buffer, XDWORD size)
* @brief      Write one masked WebSocket frame to the transport stream
* @ingroup    DATAIO
*
* @param[in]  opcode : Opcode value.
* @param[in]  buffer : Buffer to use.
* @param[in]  size : Size value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMWEBSOCKETCLIENT::Frame_Write(XBYTE opcode, XBYTE* buffer, XDWORD size)
{
  XBUFFER frame;
  XBYTE   mask[4];
  XDWORD  c;
  XDWORD  maxframesize;

  if(size && !buffer) return false;

  maxframesize = config?config->GetMaxFrameSize():DIOSTREAMWEBSOCKETCLIENT_DEFAULTMAXFRAMESIZE;
  if(size > maxframesize) return false;

  if((opcode >= DIOSTREAMWEBSOCKETCLIENT_OPCODE_CLOSE) && (size > DIOSTREAMWEBSOCKETCLIENT_CONTROLMAXPAYLOAD)) return false;

  if(!GEN_XRAND.Generate(mask, sizeof(mask))) return false;

  if(!frame.Add((XBYTE)(0x80 | (opcode & 0x0F)))) return false;

  if(size < 126)
    {
      if(!frame.Add((XBYTE)(0x80 | (XBYTE)size))) return false;
    }
   else if(size < 65536)
    {
      if(!frame.Add((XBYTE)(0x80 | 126))) return false;
      if(!frame.Add((XBYTE)((size >> 8) & 0xFF))) return false;
      if(!frame.Add((XBYTE)(size & 0xFF))) return false;
    }
   else
    {
      if(!frame.Add((XBYTE)(0x80 | 127))) return false;
      if(!frame.Add((XBYTE)0)) return false;
      if(!frame.Add((XBYTE)0)) return false;
      if(!frame.Add((XBYTE)0)) return false;
      if(!frame.Add((XBYTE)0)) return false;
      if(!frame.Add((XBYTE)((size >> 24) & 0xFF))) return false;
      if(!frame.Add((XBYTE)((size >> 16) & 0xFF))) return false;
      if(!frame.Add((XBYTE)((size >> 8) & 0xFF))) return false;
      if(!frame.Add((XBYTE)(size & 0xFF))) return false;
    }

  if(!frame.Add(mask, sizeof(mask))) return false;

  for(c=0; c<size; c++)
    {
      if(!frame.Add((XBYTE)(buffer[c] ^ mask[c % 4]))) return false;
    }

  return Transport_Write(frame);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOSTREAMWEBSOCKETCLIENT::Frame_Handle(XBYTE opcode, bool final, XBUFFER& payload)
* @brief      Handle one decoded WebSocket frame
* @ingroup    DATAIO
*
* @param[in]  opcode : Opcode value.
* @param[in]  final : Final value.
* @param[in]  payload : Payload value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMWEBSOCKETCLIENT::Frame_Handle(XBYTE opcode, bool final, XBUFFER& payload)
{
  switch(opcode)
    {
      case DIOSTREAMWEBSOCKETCLIENT_OPCODE_CONTINUATION     : if(!fragmentactive)
                                                                {
                                                                  Protocol_Fail();
                                                                  return false;
                                                                }

                                                              if(!fragmentbuffer.Add(payload)) return false;

                                                              if(final)
                                                                {
                                                                  if(inbuffer) inbuffer->Add(fragmentbuffer);
                                                                  fragmentbuffer.Delete();
                                                                  fragmentactive = false;
                                                                  fragmentopcode = 0;
                                                                }
                                                              break;

      case DIOSTREAMWEBSOCKETCLIENT_OPCODE_TEXT             :
      case DIOSTREAMWEBSOCKETCLIENT_OPCODE_BINARY           : if(fragmentactive)
                                                                {
                                                                  Protocol_Fail();
                                                                  return false;
                                                                }

                                                              if(final)
                                                                {
                                                                  if(inbuffer) inbuffer->Add(payload);
                                                                }
                                                               else
                                                                {
                                                                  fragmentbuffer.Delete();
                                                                  fragmentbuffer.Add(payload);
                                                                  fragmentopcode = opcode;
                                                                  fragmentactive = true;
                                                                }
                                                              break;

      case DIOSTREAMWEBSOCKETCLIENT_OPCODE_CLOSE            : closereceived = true;
                                                              if(!closesent)
                                                                {
                                                                  Frame_Write(DIOSTREAMWEBSOCKETCLIENT_OPCODE_CLOSE, payload.Get(), payload.GetSize());
                                                                  closesent = true;
                                                                }
                                                              SetStatus(DIOSTREAMSTATUS_DISCONNECTED);
                                                              if(diostream) diostream->Disconnect();
                                                              break;

      case DIOSTREAMWEBSOCKETCLIENT_OPCODE_PING             : Frame_Write(DIOSTREAMWEBSOCKETCLIENT_OPCODE_PONG, payload.Get(), payload.GetSize());
                                                              break;

      case DIOSTREAMWEBSOCKETCLIENT_OPCODE_PONG             : break;

                                                      default : Protocol_Fail();
                                                              return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOSTREAMWEBSOCKETCLIENT::Transport_Write(XBUFFER& data)
* @brief      Write framed bytes to the inner transport and wait until they are flushed
* @ingroup    DATAIO
*
* @param[in]  data : Data buffer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMWEBSOCKETCLIENT::Transport_Write(XBUFFER& data)
{
  int timeout;

  if(!diostream) return false;
  if(data.IsEmpty()) return true;

  timeout = config?config->GetTimeout():DIOSTREAMWEBSOCKETCLIENT_DEFAULTTIMEOUT;

  if(diostream->Write(data) != data.GetSize()) return false;
  if(!diostream->WaitToFlushOutXBuffer(timeout)) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOSTREAMWEBSOCKETCLIENT::Protocol_Fail()
* @brief      Close the connection after a WebSocket protocol error
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOSTREAMWEBSOCKETCLIENT::Protocol_Fail()
{
  websocketerror = DIOSTREAMWEBSOCKETCLIENT_ERROR_PROTOCOL;
  SetStatus(DIOSTREAMSTATUS_DISCONNECTED);

  if(diostream) diostream->Disconnect();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOSTREAMWEBSOCKETCLIENT::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOSTREAMWEBSOCKETCLIENT::Clean()
{
  config              = NULL;
  isownerconfig       = false;
  webclient           = NULL;
  diostream           = NULL;
  mutexprotocol       = NULL;
  negotiatedprotocol.Empty();
  fragmentbuffer.Delete();
  fragmentopcode      = 0;
  fragmentactive      = false;
  closereceived       = false;
  closesent           = false;
  websocketerror      = DIOSTREAMWEBSOCKETCLIENT_ERROR_NONE;
}
