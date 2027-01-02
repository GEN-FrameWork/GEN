/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIODNSProtocol_Client.cpp
* 
* @class      DIODNSPROTOCOL_CLIENT
* @brief      Data Input/Output Domain Network System (DNS) protocol Client class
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

#include "DIODNSProtocol_Client.h"

#include "XBase.h"
#include "XFactory.h"
#include "XBuffer.h"
#include "XString.h"
#include "XRand.h"
#include "XTimer.h"

#include "DIOFactory.h"
#include "DIOStream.h"
#include "DIOStreamUDPConfig.h"
#include "DIOStreamUDP.h"

#ifdef DIO_STREAMTCPIP_ACTIVE
#include "DIOStreamTCPIPConfig.h"
#include "DIOStreamTCPIP.h"
#endif

#ifdef DIO_STREAMTLS_ACTIVE
#include "DIOStreamTLSConfig.h"
#endif


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


static XWORD DIODNSPROTOCOLCLIENT_ReadWORD(XBYTE* buffer, XDWORD offset)
{
  return (XWORD)((((XWORD)buffer[offset]) << 8) | ((XWORD)buffer[offset + 1]));
}


static XDWORD DIODNSPROTOCOLCLIENT_MaxUDPDatagram(void)
{
  #ifdef HW_ESP32
  return 1472;
  #else
  return DIOSTREAM_MAXBUFFER;
  #endif
}


static int DIODNSPROTOCOLCLIENT_RemainingTimeout(XTIMER* timer, XDWORD timeout)
{
  XQWORD elapsed = 0;

  if(!timer) return (int)timeout;

  elapsed = timer->GetMeasureSeconds();
  if(elapsed >= timeout) return 0;

  return (int)(timeout - elapsed);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIODNSPROTOCOLCLIENT::DIODNSPROTOCOLCLIENT()
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIODNSPROTOCOLCLIENT::DIODNSPROTOCOLCLIENT()
{
  Clean();

  diostreamudpcfg = GEN_NEW DIOSTREAMUDPCONFIG();
  diostreamudp    = (DIOSTREAMUDP*)GEN_DIOFACTORY.CreateStreamIO(diostreamudpcfg);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIODNSPROTOCOLCLIENT::~DIODNSPROTOCOLCLIENT()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIODNSPROTOCOLCLIENT::~DIODNSPROTOCOLCLIENT()
{
  if(diostreamudpcfg)
    {
      GEN_DELETE diostreamudpcfg;
      diostreamudpcfg = NULL;
    }

  if(diostreamudp)
    {
      GEN_DIOFACTORY.DeleteStreamIO(diostreamudp);
      diostreamudp    = NULL;
    }

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIODNSPROTOCOLCLIENT::SetServer(DIOIP& serverIP, XWORD serverport)
* @brief      Set server
* @ingroup    DATAIO
* 
* @param[in]  serverIP : Server IP value.
* @param[in]  serverport : Serverport value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIODNSPROTOCOLCLIENT::SetServer(DIOIP& serverIP, XWORD serverport)
{
  if(!serverIP.Get()) return false;

  this->serverIP.Set(serverIP.Get());

  this->serverport = serverport;

  servertlsname.Empty();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIODNSPROTOCOLCLIENT::SetServer(XCHAR* serverIP, XWORD serverport)
* @brief      Set server
* @ingroup    DATAIO
* 
* @param[in]  serverIP : Server IP pointer to use.
* @param[in]  serverport : Serverport value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIODNSPROTOCOLCLIENT::SetServer(XCHAR* serverIP, XWORD serverport)
{
  if(!serverIP) return false;

  if(!this->serverIP.Set(serverIP)) return false;

  this->serverport = serverport;

  servertlsname.Empty();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIODNSPROTOCOLCLIENT::SetServer(XSTRING& serverIP, XWORD serverport)
* @brief      Set server
* @ingroup    DATAIO
* 
* @param[in]  serverIP : Server IP value.
* @param[in]  serverport : Serverport value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIODNSPROTOCOLCLIENT::SetServer(XSTRING& serverIP, XWORD serverport)
{
  return SetServer(serverIP.Get(), serverport);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIODNSPROTOCOLCLIENT::SetTLSName(XCHAR* tlsname)
* @brief      Set TLS name
* @ingroup    DATAIO
* 
* @param[in]  tlsname : TLS certificate name of the resolver.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIODNSPROTOCOLCLIENT::SetTLSName(XCHAR* tlsname)
{
  servertlsname.Empty();

  if(!tlsname) return true;

  return servertlsname.Set(tlsname);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIODNSPROTOCOLCLIENT::SetTLSName(XSTRING& tlsname)
* @brief      Set TLS name
* @ingroup    DATAIO
* 
* @param[in]  tlsname : TLS certificate name of the resolver.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIODNSPROTOCOLCLIENT::SetTLSName(XSTRING& tlsname)
{
  return SetTLSName(tlsname.Get());
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIODNSPROTOCOLCLIENT::ResolveURL(XCHAR* URL, DIOIP& IPresolved, int querytype, XDWORD timeout)
* @brief      Resolve URL
* @ingroup    DATAIO
* 
* @param[in]  URL : URL to use.
* @param[in]  IPresolved : I Presolved value.
* @param[in]  querytype : Querytype value.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIODNSPROTOCOLCLIENT::ResolveURL(XCHAR* URL, DIOIP& IPresolved, int querytype, XDWORD timeout)
{
  return ResolveURLHop(URL, IPresolved, querytype, timeout, 0);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIODNSPROTOCOLCLIENT::ResolveURL(DIOURL& URL, DIOIP& IPresolved, int querytype, XDWORD timeout)
* @brief      Resolve URL
* @ingroup    DATAIO
* 
* @param[in]  URL : URL to use.
* @param[in]  IPresolved : I Presolved value.
* @param[in]  querytype : Querytype value.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIODNSPROTOCOLCLIENT::ResolveURL(DIOURL& URL, DIOIP& IPresolved, int querytype, XDWORD timeout)
{
  return ResolveURL(URL.Get(), IPresolved, querytype, timeout);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIODNSPROTOCOLCLIENT::ResolveURL(XSTRING& URL, DIOIP& IPresolved, int querytype, XDWORD timeout)
* @brief      Resolve URL
* @ingroup    DATAIO
* 
* @param[in]  URL : URL to use.
* @param[in]  IPresolved : I Presolved value.
* @param[in]  querytype : Querytype value.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIODNSPROTOCOLCLIENT::ResolveURL(XSTRING& URL, DIOIP& IPresolved, int querytype, XDWORD timeout)
{
  return ResolveURL(URL.Get(), IPresolved, querytype, timeout);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIODNSPROTOCOLCLIENT::EncodeDNSFormat(XSTRING& URL, XBUFFER& EncodedURL)
* @brief      Encode DNS format
* @ingroup    DATAIO
* 
* @param[in]  URL : URL to use.
* @param[in]  EncodedURL : Encoded URL value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIODNSPROTOCOLCLIENT::EncodeDNSFormat(XSTRING& URL, XBUFFER& EncodedURL) 
{
  XDWORD namesize = 0;
  XDWORD labelstart = 0;

  EncodedURL.Delete();

  if(URL.IsEmpty()) return false;

  while((labelstart < URL.GetSize()) && (URL.Get()[labelstart] == _C('.')))
    {
      labelstart++;
    }

  if(labelstart >= URL.GetSize()) return false;

  for(XDWORD c=labelstart; c<=URL.GetSize(); c++)
    {
      bool endlabel = ((c == URL.GetSize()) || (URL.Get()[c] == _C('.')));

      if(!endlabel) continue;

      XDWORD labelsize = (c - labelstart);
      if((c == URL.GetSize()) && labelsize && (URL.Get()[c - 1] == _C('.')))
        {
          labelsize--;
        }

      if(!labelsize)
        {
          if(c == URL.GetSize()) break;
          return false;
        }

      if(labelsize > DIODNSPROTOCOL_MAXLABELSIZE) return false;

      namesize += (labelsize + 1);
      if(namesize > DIODNSPROTOCOL_MAXNAMESIZE) return false;

      EncodedURL.Add((XBYTE)labelsize);

      for(XDWORD d=0; d<labelsize; d++)
        {
          EncodedURL.Add((XBYTE)URL.Get()[labelstart + d]);
        }

      labelstart = c + 1;
    }

  EncodedURL.Add((XBYTE)0x00);

  return EncodedURL.GetSize() > 1;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIODNSPROTOCOLCLIENT::DecodeDNSFormat(XBUFFER& EncodedURL, XSTRING& URL)
* @brief      Decode DNS format
* @ingroup    DATAIO
* 
* @param[in]  EncodedURL : Encoded URL value.
* @param[in]  URL : URL to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIODNSPROTOCOLCLIENT::DecodeDNSFormat(XBUFFER& EncodedURL, XSTRING& URL) 
{ 
  XDWORD offset = 0;

  URL.Empty();

  if(!EncodedURL.GetSize() || !EncodedURL.Get()) return false;

  return ReadDNSName(EncodedURL.Get(), EncodedURL.GetSize(), offset, URL);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIODNSPROTOCOLCLIENT::DecodeDNSFormat(XBYTE* EncodedURL, XSTRING& URL)
* @brief      Decode DNS format
* @ingroup    DATAIO
* 
* @param[in]  EncodedURL : Encoded URL pointer to use.
* @param[in]  URL : URL to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIODNSPROTOCOLCLIENT::DecodeDNSFormat(XBYTE* EncodedURL, XSTRING& URL)
{
  XBUFFER encoded;
  XDWORD  size = 0;

  if(!EncodedURL) return false;

  while((size < DIODNSPROTOCOL_MAXNAMESIZE) && EncodedURL[size])
    {
      size++;
    }

  if(size >= DIODNSPROTOCOL_MAXNAMESIZE) return false;

  encoded.Add(EncodedURL, size + 1);

  return DecodeDNSFormat(encoded, URL); 
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XBYTE* DIODNSPROTOCOLCLIENT::GetBufferName(XBYTE* reader, XBYTE* buffer, int* count, XDWORD buffersize)
* @brief      Get buffer name
* @ingroup    DATAIO
* 
* @param[in]  reader : Reader pointer to use.
* @param[in]  buffer : Buffer to use.
* @param[in]  count : Count pointer to use.
* @param[in]  buffersize : Size of the DNS message.
* 
* @return     XBYTE* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XBYTE* DIODNSPROTOCOLCLIENT::GetBufferName(XBYTE* reader, XBYTE* buffer, int* count, XDWORD buffersize)
{
  XSTRING name;
  XDWORD  offset = 0;
  XDWORD  start  = 0;
  XBYTE*  decoded = NULL;

  if(!reader || !buffer || !count || !buffersize) return NULL;
  if((reader < buffer) || (reader >= (buffer + buffersize))) return NULL;

  start  = (XDWORD)(reader - buffer);
  offset = start;

  if(!ReadDNSName(buffer, buffersize, offset, name)) return NULL;

  *count = (int)(offset - start);

  decoded = GEN_NEW XBYTE[name.GetSize() + 1];
  if(!decoded) return NULL;

  for(XDWORD c=0; c<name.GetSize(); c++)
    {
      decoded[c] = (XBYTE)name.Get()[c];
    }

  decoded[name.GetSize()] = 0;

  return decoded;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIODNSPROTOCOLCLIENT::ResolveURLHop(XCHAR* URL, DIOIP& IPresolved, int querytype, XDWORD timeout, int hops)
* @brief      Resolve URL hop
* @note       INTERNAL
* @ingroup    DATAIO
* 
* @param[in]  URL : URL to use.
* @param[in]  IPresolved : I Presolved value.
* @param[in]  querytype : Querytype value.
* @param[in]  timeout : Timeout value.
* @param[in]  hops : CNAME hops already followed.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIODNSPROTOCOLCLIENT::ResolveURLHop(XCHAR* URL, DIOIP& IPresolved, int querytype, XDWORD timeout, int hops)
{
  DIOURL  url;
  XWORD   queryid = 0;
  XBUFFER askbuffer;
  XBUFFER answerbuffer;
  XSTRING cname;
  bool    truncated = false;
  bool    status    = false;

  if(!URL) return false;
  if(hops > DIODNSPROTOCOL_MAXCNAMEHOPS) return false;
  if(!timeout) timeout = DIODNSPROTOCOL_DEFAULTTIMEOUT;

  url = URL;

  if(!url.IsAURL())
    {
      return IPresolved.Set(URL);
    }

  if(!GenerateQueryID(queryid)) return false;
  if(!BuildQuery(URL, querytype, queryid, askbuffer)) return false;

  if(!servertlsname.IsEmpty())
    {
      status = QueryDoT(askbuffer, answerbuffer, timeout);
    }
   else
    {
      status = QueryUDP(askbuffer, answerbuffer, queryid, timeout, truncated);
      if(status && truncated)
        {
          answerbuffer.Delete();
          status = QueryTCP(askbuffer, answerbuffer, timeout);
          truncated = false;
        }
    }

  if(!status) return false;

  status = ParseResponse(askbuffer, answerbuffer, URL, querytype, queryid, IPresolved, cname, truncated);
  if(truncated && servertlsname.IsEmpty())
    {
      answerbuffer.Delete();
      cname.Empty();
      if(!QueryTCP(askbuffer, answerbuffer, timeout)) return false;
      truncated = false;
      status = ParseResponse(askbuffer, answerbuffer, URL, querytype, queryid, IPresolved, cname, truncated);
      if(truncated) return false;
    }

  if(!status) return false;

  if(!cname.IsEmpty())
    {
      return ResolveURLHop(cname.Get(), IPresolved, querytype, timeout, hops + 1);
    }

  return IPresolved.IsEmpty() ? false : true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIODNSPROTOCOLCLIENT::GenerateQueryID(XWORD& queryid)
* @brief      Generate query ID
* @note       INTERNAL
* @ingroup    DATAIO
* 
* @param[in]  queryid : Query identifier.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIODNSPROTOCOLCLIENT::GenerateQueryID(XWORD& queryid)
{
  XRAND* xrand = GEN_XFACTORY.CreateRand();
  XBYTE  bytes[2];
  bool   status = false;

  queryid = 0;
  bytes[0] = 0;
  bytes[1] = 0;

  if(!xrand) return false;

  if(xrand->Ini())
    {
      status = xrand->Generate(bytes, 2);
    }

  GEN_XFACTORY.DeleteRand(xrand);

  if(!status) return false;

  queryid = DIODNSPROTOCOLCLIENT_ReadWORD(bytes, 0);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIODNSPROTOCOLCLIENT::BuildQuery(XCHAR* URL, int querytype, XWORD queryid, XBUFFER& askbuffer)
* @brief      Build query
* @note       INTERNAL
* @ingroup    DATAIO
* 
* @param[in]  URL : URL to use.
* @param[in]  querytype : Querytype value.
* @param[in]  queryid : Query identifier.
* @param[in]  askbuffer : Query buffer.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIODNSPROTOCOLCLIENT::BuildQuery(XCHAR* URL, int querytype, XWORD queryid, XBUFFER& askbuffer)
{
  XSTRING askURL;
  XBUFFER encodedURL;

  askbuffer.Delete();

  if(!URL) return false;

  askbuffer.Add((XBYTE)(queryid >> 8));
  askbuffer.Add((XBYTE)(queryid & 0xFF));
  askbuffer.Add((XBYTE)0x01);
  askbuffer.Add((XBYTE)0x00);
  askbuffer.Add((XBYTE)0x00);
  askbuffer.Add((XBYTE)0x01);
  askbuffer.Add((XBYTE)0x00);
  askbuffer.Add((XBYTE)0x00);
  askbuffer.Add((XBYTE)0x00);
  askbuffer.Add((XBYTE)0x00);
  askbuffer.Add((XBYTE)0x00);
  askbuffer.Add((XBYTE)0x00);

  askURL.Set(URL);
  if(!EncodeDNSFormat(askURL, encodedURL)) return false;

  askbuffer.Add(encodedURL);
  askbuffer.Add((XBYTE)(querytype >> 8));
  askbuffer.Add((XBYTE)(querytype & 0xFF));
  askbuffer.Add((XBYTE)0x00);
  askbuffer.Add((XBYTE)DIODNSPROTOCOL_CLASS_IN);

  return askbuffer.GetSize() >= (DIODNSPROTOCOL_HEADERSIZE + 5);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIODNSPROTOCOLCLIENT::QueryUDP(XBUFFER& askbuffer, XBUFFER& answerbuffer, XWORD queryid, XDWORD timeout, bool& truncated)
* @brief      Query UDP
* @note       INTERNAL
* @ingroup    DATAIO
* 
* @param[in]  askbuffer : Query buffer.
* @param[in]  answerbuffer : Answer buffer.
* @param[in]  queryid : Query identifier.
* @param[in]  timeout : Timeout value.
* @param[in]  truncated : Truncated flag.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIODNSPROTOCOLCLIENT::QueryUDP(XBUFFER& askbuffer, XBUFFER& answerbuffer, XWORD queryid, XDWORD timeout, bool& truncated)
{
  XSTRING serverstring;
  XTIMER* timer = NULL;
  XWORD   port  = serverport ? serverport : DIODNSPROTOCOL_DEFAULTPORT;
  bool    status = false;

  truncated = false;
  answerbuffer.Delete();

  if(!diostreamudpcfg || !diostreamudp) return false;
  if(!serverIP.GetXString(serverstring)) return false;

  diostreamudpcfg->SetMode(DIOSTREAMMODE_CLIENT);
  diostreamudpcfg->SetIsUsedDatagrams(true);
  diostreamudpcfg->GetRemoteURL()->Set(serverstring);
  diostreamudpcfg->SetRemotePort(port);

  if(diostreamudp->IsConnected()) diostreamudp->Close();

  if(!diostreamudp->Open()) return false;
  if(!diostreamudp->WaitToConnected((int)timeout))
    {
      diostreamudp->Close();
      return false;
    }

  if(!diostreamudp->WriteDatagram(serverstring, port, askbuffer))
    {
      diostreamudp->Close();
      return false;
    }

  if(!diostreamudp->WaitToWriteDatagramsEmpty((int)timeout))
    {
      if(!diostreamudp->WaitToFlushOutXBuffer((int)timeout))
        {
          diostreamudp->Close();
          return false;
        }
    }

  timer = GEN_XFACTORY.CreateTimer();
  if(!timer)
    {
      diostreamudp->Close();
      return false;
    }

  while(timer->GetMeasureSeconds() < timeout)
    {
      int remain = DIODNSPROTOCOLCLIENT_RemainingTimeout(timer, timeout);
      if(remain < 1) remain = 1;

      diostreamudp->WaitToGetFirstDatagram(false, remain);

      while(true)
        {
          XSTRING address;
          XWORD   originport = 0;
          XBUFFER datagram;

          if(!diostreamudp->ReadDatagram(address, originport, datagram)) break;

          if(address.Compare(serverstring)) continue;
          if(originport != port) continue;
          if(datagram.GetSize() < DIODNSPROTOCOL_HEADERSIZE) continue;
          if(DIODNSPROTOCOLCLIENT_ReadWORD(datagram.Get(), 0) != queryid) continue;

          if(datagram.GetSize() >= DIODNSPROTOCOLCLIENT_MaxUDPDatagram())
            {
              truncated = true;
              status = true;
              break;
            }

          answerbuffer.Add(datagram);
          if((datagram.Get()[2] & 0x02) != 0) truncated = true;
          status = true;
          break;
        }

      if(status) break;
    }

  GEN_XFACTORY.DeleteTimer(timer);
  diostreamudp->Close();

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIODNSPROTOCOLCLIENT::QueryTCP(XBUFFER& askbuffer, XBUFFER& answerbuffer, XDWORD timeout)
* @brief      Query TCP
* @note       INTERNAL
* @ingroup    DATAIO
* 
* @param[in]  askbuffer : Query buffer.
* @param[in]  answerbuffer : Answer buffer.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIODNSPROTOCOLCLIENT::QueryTCP(XBUFFER& askbuffer, XBUFFER& answerbuffer, XDWORD timeout)
{
  #ifndef DIO_STREAMTCPIP_ACTIVE
  return false;
  #else
  DIOSTREAMTCPIPCONFIG* config = NULL;
  DIOSTREAM*            stream = NULL;
  XSTRING               serverstring;
  XWORD                 port = serverport ? serverport : DIODNSPROTOCOL_DEFAULTPORT;
  bool                  status = false;

  answerbuffer.Delete();

  if(!serverIP.GetXString(serverstring)) return false;

  config = GEN_NEW DIOSTREAMTCPIPCONFIG();
  if(!config) return false;

  config->SetMode(DIOSTREAMMODE_CLIENT);
  config->GetRemoteURL()->Set(serverstring);
  config->SetRemotePort(port);

  stream = GEN_DIOFACTORY.CreateStreamIO(config);
  if(stream)
    {
      if(stream->Open() && stream->WaitToConnected((int)timeout))
        {
          status = ExchangeStream(stream, askbuffer, answerbuffer, timeout);
        }

      stream->Close();
      GEN_DIOFACTORY.DeleteStreamIO(stream);
    }

  GEN_DELETE config;

  return status;
  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIODNSPROTOCOLCLIENT::QueryDoT(XBUFFER& askbuffer, XBUFFER& answerbuffer, XDWORD timeout)
* @brief      Query DoT
* @note       INTERNAL
* @ingroup    DATAIO
* 
* @param[in]  askbuffer : Query buffer.
* @param[in]  answerbuffer : Answer buffer.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIODNSPROTOCOLCLIENT::QueryDoT(XBUFFER& askbuffer, XBUFFER& answerbuffer, XDWORD timeout)
{
  #ifndef DIO_STREAMTLS_ACTIVE
  return false;
  #else
  DIOSTREAMTLSCONFIG* config = NULL;
  DIOSTREAM*          stream = NULL;
  DIOURL              tlsurl;
  XSTRING             serverstring;
  XWORD               port = serverport;
  bool                status = false;

  answerbuffer.Delete();

  if(servertlsname.IsEmpty()) return false;

  tlsurl = servertlsname.Get();
  if(!tlsurl.IsAURL()) return false;

  if(!serverIP.GetXString(serverstring)) return false;

  if((!port) || (port == DIODNSPROTOCOL_DEFAULTPORT)) port = DIODNSPROTOCOL_DEFAULTTLSPORT;

  config = GEN_NEW DIOSTREAMTLSCONFIG();
  if(!config) return false;

  config->SetMode(DIOSTREAMMODE_CLIENT);
  config->GetRemoteURL()->Set(serverstring);
  config->SetRemotePort(port);
  config->GetServerName()->Set(servertlsname);
  config->SetConnectionTimeout((int)timeout);
  config->SetHandshakeTimeout((int)((timeout < 10) ? 10 : timeout));

  if(!config->TrustedRoots_AddDefaults())
    {
      GEN_DELETE config;
      return false;
    }

  stream = GEN_DIOFACTORY.CreateStreamIO(config);
  if(stream)
    {
      if(stream->Open())
        {
          status = ExchangeStream(stream, askbuffer, answerbuffer, timeout);
        }

      stream->Close();
      GEN_DIOFACTORY.DeleteStreamIO(stream);
    }

  GEN_DELETE config;

  return status;
  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIODNSPROTOCOLCLIENT::ExchangeStream(DIOSTREAM* diostream, XBUFFER& askbuffer, XBUFFER& answerbuffer, XDWORD timeout)
* @brief      Exchange stream
* @note       INTERNAL
* @ingroup    DATAIO
* 
* @param[in]  diostream : Stream to use.
* @param[in]  askbuffer : Query buffer.
* @param[in]  answerbuffer : Answer buffer.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIODNSPROTOCOLCLIENT::ExchangeStream(DIOSTREAM* diostream, XBUFFER& askbuffer, XBUFFER& answerbuffer, XDWORD timeout)
{
  XBYTE  lengthbytes[2];
  XDWORD length = 0;

  answerbuffer.Delete();

  if(!diostream) return false;
  if((!askbuffer.GetSize()) || (askbuffer.GetSize() > DIODNSPROTOCOL_MAXMESSAGESIZE)) return false;

  lengthbytes[0] = (XBYTE)(askbuffer.GetSize() >> 8);
  lengthbytes[1] = (XBYTE)(askbuffer.GetSize() & 0xFF);

  if(diostream->Write(lengthbytes, 2) != 2) return false;
  if(diostream->Write(askbuffer.Get(), askbuffer.GetSize()) != askbuffer.GetSize()) return false;
  if(!diostream->WaitToFlushOutXBuffer((int)timeout)) return false;

  if(!ReadExact(diostream, lengthbytes, 2, timeout)) return false;

  length = DIODNSPROTOCOLCLIENT_ReadWORD(lengthbytes, 0);
  if((length < DIODNSPROTOCOL_HEADERSIZE) || (length > DIODNSPROTOCOL_MAXMESSAGESIZE)) return false;

  if(!answerbuffer.Resize(length, false)) return false;
  if(!ReadExact(diostream, answerbuffer.Get(), length, timeout)) return false;

  answerbuffer.SetSize(length);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIODNSPROTOCOLCLIENT::ReadExact(DIOSTREAM* diostream, XBYTE* buffer, XDWORD size, XDWORD timeout)
* @brief      Read exact
* @note       INTERNAL
* @ingroup    DATAIO
* 
* @param[in]  diostream : Stream to use.
* @param[in]  buffer : Buffer to use.
* @param[in]  size : Size value.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIODNSPROTOCOLCLIENT::ReadExact(DIOSTREAM* diostream, XBYTE* buffer, XDWORD size, XDWORD timeout)
{
  XTIMER* timer = NULL;
  XDWORD  read  = 0;

  if(!diostream || !buffer || !size) return false;

  timer = GEN_XFACTORY.CreateTimer();
  if(!timer) return false;

  while(read < size)
    {
      int    remain = DIODNSPROTOCOLCLIENT_RemainingTimeout(timer, timeout);
      XDWORD n      = 0;

      if(remain <= 0)
        {
          GEN_XFACTORY.DeleteTimer(timer);
          return false;
        }

      if(!diostream->WaitToFilledReadingBuffer(1, remain))
        {
          GEN_XFACTORY.DeleteTimer(timer);
          return false;
        }

      n = diostream->Read(&buffer[read], (size - read));
      if(!n)
        {
          if(!diostream->IsConnected())
            {
              GEN_XFACTORY.DeleteTimer(timer);
              return false;
            }

          continue;
        }

      read += n;
    }

  GEN_XFACTORY.DeleteTimer(timer);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIODNSPROTOCOLCLIENT::ParseResponse(...)
* @brief      Parse response
* @note       INTERNAL
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIODNSPROTOCOLCLIENT::ParseResponse(XBUFFER& askbuffer, XBUFFER& answerbuffer, XCHAR* URL, int querytype, XWORD queryid, DIOIP& IPresolved, XSTRING& cname, bool& truncated)
{
  XBYTE*  buffer = answerbuffer.Get();
  XDWORD  size   = answerbuffer.GetSize();
  XDWORD  offset = 0;
  XWORD   flags  = 0;
  XWORD   qdcount = 0;
  XWORD   ancount = 0;
  XWORD   nscount = 0;
  XWORD   arcount = 0;
  XSTRING question;
  XSTRING current;
  int     packethops = 0;
  bool    foundA = false;

  truncated = false;
  cname.Empty();

  if(!buffer || (size < DIODNSPROTOCOL_HEADERSIZE) || !URL) return false;

  if(DIODNSPROTOCOLCLIENT_ReadWORD(buffer, 0) != queryid) return false;

  flags = DIODNSPROTOCOLCLIENT_ReadWORD(buffer, 2);
  if((flags & 0x8000) == 0) return false;
  if(((flags >> 11) & 0x0F) != 0) return false;
  if((flags & 0x0200) != 0)
    {
      truncated = true;
      return false;
    }
  if((flags & 0x000F) != DIODNSPROTOCOL_RCODE_OK) return false;

  qdcount = DIODNSPROTOCOLCLIENT_ReadWORD(buffer, 4);
  ancount = DIODNSPROTOCOLCLIENT_ReadWORD(buffer, 6);
  nscount = DIODNSPROTOCOLCLIENT_ReadWORD(buffer, 8);
  arcount = DIODNSPROTOCOLCLIENT_ReadWORD(buffer, 10);

  if(qdcount != 1) return false;

  offset = DIODNSPROTOCOL_HEADERSIZE;
  if(!ReadDNSName(buffer, size, offset, question))
    {
      truncated = true;
      return false;
    }

  if((offset + 4) > size)
    {
      truncated = true;
      return false;
    }

  if(DIODNSPROTOCOLCLIENT_ReadWORD(buffer, offset) != (XWORD)querytype) return false;
  if(DIODNSPROTOCOLCLIENT_ReadWORD(buffer, offset + 2) != DIODNSPROTOCOL_CLASS_IN) return false;
  offset += 4;

  current = URL;
  if(!NamesEqual(question, current)) return false;

  for(XDWORD c=0; c<(XDWORD)(ancount + nscount + arcount); c++)
    {
      XSTRING owner;
      XWORD   type = 0;
      XWORD   rdclass = 0;
      XWORD   rdlength = 0;
      XDWORD  rdata = 0;

      if(!ReadDNSName(buffer, size, offset, owner))
        {
          truncated = true;
          return false;
        }

      if((offset + 10) > size)
        {
          truncated = true;
          return false;
        }

      type     = DIODNSPROTOCOLCLIENT_ReadWORD(buffer, offset);
      rdclass  = DIODNSPROTOCOLCLIENT_ReadWORD(buffer, offset + 2);
      rdlength = DIODNSPROTOCOLCLIENT_ReadWORD(buffer, offset + 8);
      offset  += 10;
      rdata    = offset;

      if((offset + rdlength) > size)
        {
          truncated = true;
          return false;
        }

      if((c < ancount) && (rdclass == DIODNSPROTOCOL_CLASS_IN))
        {
          if((type == DIODNSPROTOCOL_TYPEQUERY_CNAME) && NamesEqual(owner, current))
            {
              XDWORD cnameoffset = rdata;
              XSTRING target;

              if(!ReadDNSName(buffer, size, cnameoffset, target)) return false;
              if(target.IsEmpty()) return false;
              if(NamesEqual(target, current)) return false;

              current = target;
              packethops++;
              if(packethops > DIODNSPROTOCOL_MAXCNAMEHOPS) return false;
            }
           else if((type == DIODNSPROTOCOL_TYPEQUERY_A) && (querytype == DIODNSPROTOCOL_TYPEQUERY_A) && NamesEqual(owner, current))
            {
              if(rdlength != 4) return false;
              if(!IPresolved.Set(&buffer[rdata])) return false;
              foundA = true;
              break;
            }
        }

      offset += rdlength;
    }

  if(foundA) return true;

  if(!NamesEqual(current, question) && !current.IsEmpty())
    {
      cname = current;
      return true;
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIODNSPROTOCOLCLIENT::ReadDNSName(XBYTE* buffer, XDWORD buffersize, XDWORD& offset, XSTRING& name)
* @brief      Read DNS name
* @note       INTERNAL
* @ingroup    DATAIO
* 
* @param[in]  buffer : Buffer to use.
* @param[in]  buffersize : Size of the DNS message.
* @param[in]  offset : Offset inside the message.
* @param[in]  name : Decoded name.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIODNSPROTOCOLCLIENT::ReadDNSName(XBYTE* buffer, XDWORD buffersize, XDWORD& offset, XSTRING& name)
{
  XDWORD position = offset;
  XDWORD jumps    = 0;
  bool   jumped   = false;
  XDWORD namesize = 0;

  name.Empty();

  if(!buffer || !buffersize) return false;
  if(offset >= buffersize) return false;

  while(true)
    {
      XBYTE length = 0;

      if(position >= buffersize) return false;

      length = buffer[position];

      if((length & 0xC0) == 0xC0)
        {
          XWORD pointer = 0;

          if((position + 1) >= buffersize) return false;

          pointer = (XWORD)((((XWORD)(length & 0x3F)) << 8) | ((XWORD)buffer[position + 1]));
          if(pointer >= buffersize) return false;
          if(pointer >= position) return false;

          if(!jumped)
            {
              offset = position + 2;
              jumped = true;
            }

          position = pointer;
          jumps++;
          if(jumps > 16) return false;
          continue;
        }

      if(length & 0xC0) return false;

      if(!length)
        {
          position++;
          if(!jumped) offset = position;
          break;
        }

      if(length > DIODNSPROTOCOL_MAXLABELSIZE) return false;
      if((position + 1 + length) > buffersize) return false;

      if(!name.IsEmpty())
        {
          name.Add(_C('.'));
          namesize++;
        }

      for(XDWORD c=0; c<length; c++)
        {
          name.Add((XCHAR)buffer[position + 1 + c]);
        }

      namesize += length;
      if(namesize > DIODNSPROTOCOL_MAXNAMESIZE) return false;

      position += (1 + length);
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIODNSPROTOCOLCLIENT::NamesEqual(XSTRING& left, XSTRING& right)
* @brief      Names equal
* @note       INTERNAL
* @ingroup    DATAIO
* 
* @param[in]  left : Left name.
* @param[in]  right : Right name.
* 
* @return     bool : true if the condition is met; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIODNSPROTOCOLCLIENT::NamesEqual(XSTRING& left, XSTRING& right)
{
  XSTRING a(left);
  XSTRING b(right);

  while(a.GetSize() && (a.Get()[a.GetSize() - 1] == _C('.')))
    {
      a.DeleteLastCharacter();
    }

  while(b.GetSize() && (b.Get()[b.GetSize() - 1] == _C('.')))
    {
      b.DeleteLastCharacter();
    }

  return a.Compare(b, true) == 0;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIODNSPROTOCOLCLIENT::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIODNSPROTOCOLCLIENT::Clean()
{
  diostreamudpcfg = NULL;
  diostreamudp    = NULL;

  serverport      = 0;

  servertlsname.Empty();
}
