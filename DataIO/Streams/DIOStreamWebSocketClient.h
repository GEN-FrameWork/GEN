/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOStreamWebSocketClient.h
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

#pragma once

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XBuffer.h"
#include "XString.h"

#include "DIOURL.h"
#include "DIOStream.h"
#include "DIOStreamConfig.h"
#include "DIOStreamTCPIPConfig.h"

#ifdef DIO_STREAMTLS_ACTIVE
#include "DIOStreamTLSConfig.h"
#endif


/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/


#define DIOSTREAMWEBSOCKETCLIENT_DEFAULTPORT              80
#define DIOSTREAMWEBSOCKETCLIENT_DEFAULTSECUREPORT        443
#define DIOSTREAMWEBSOCKETCLIENT_DEFAULTTIMEOUT           8
#define DIOSTREAMWEBSOCKETCLIENT_DEFAULTMAXFRAMESIZE      (1024*1024)
#define DIOSTREAMWEBSOCKETCLIENT_CONTROLMAXPAYLOAD        125
#define DIOSTREAMWEBSOCKETCLIENT_VERSION                  13

#define DIOSTREAMWEBSOCKETCLIENT_URLID                    NL("ws://")
#define DIOSTREAMWEBSOCKETCLIENT_URLID_SECURE             NL("wss://")
#define DIOSTREAMWEBSOCKETCLIENT_GUID                     NL("258EAFA5-E914-47DA-95CA-C5AB0DC85B11")


enum DIOSTREAMWEBSOCKETCLIENT_OPCODE
{
  DIOSTREAMWEBSOCKETCLIENT_OPCODE_CONTINUATION        = 0x00 ,
  DIOSTREAMWEBSOCKETCLIENT_OPCODE_TEXT                = 0x01 ,
  DIOSTREAMWEBSOCKETCLIENT_OPCODE_BINARY              = 0x02 ,
  DIOSTREAMWEBSOCKETCLIENT_OPCODE_CLOSE               = 0x08 ,
  DIOSTREAMWEBSOCKETCLIENT_OPCODE_PING                = 0x09 ,
  DIOSTREAMWEBSOCKETCLIENT_OPCODE_PONG                = 0x0A
};


enum DIOSTREAMWEBSOCKETCLIENT_ERROR
{
  DIOSTREAMWEBSOCKETCLIENT_ERROR_NONE                 = 0 ,
  DIOSTREAMWEBSOCKETCLIENT_ERROR_CONFIGURATION            ,
  DIOSTREAMWEBSOCKETCLIENT_ERROR_TRANSPORT                ,
  DIOSTREAMWEBSOCKETCLIENT_ERROR_HANDSHAKE                ,
  DIOSTREAMWEBSOCKETCLIENT_ERROR_PROTOCOL                 ,
  DIOSTREAMWEBSOCKETCLIENT_ERROR_CLOSED
};


/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class XMUTEX;
class DIOSTREAMTCPIP;
class DIOWEBCLIENT;
class DIOWEBHEADER;

class DIOSTREAMWEBSOCKETCLIENTCONFIG : public DIOSTREAMCONFIG
{
  public:
                                              DIOSTREAMWEBSOCKETCLIENTCONFIG      ();
    virtual                                  ~DIOSTREAMWEBSOCKETCLIENTCONFIG      ();

    bool                                      URL_Set                             (XCHAR* url);
    bool                                      URL_Set                             (XSTRING& url);

    DIOURL*                                   GetURL                              ();
    XSTRING*                                  GetHost                             ();
    XSTRING*                                  GetResource                         ();
    int                                       GetPort                             ();
    bool                                      SetPort                             (int port);

    XSTRING*                                  GetProtocol                         ();
    XSTRING*                                  GetOrigin                           ();
    XSTRING*                                  GetExtraHeader                      ();

    int                                       GetTimeout                          ();
    void                                      SetTimeout                          (int timeout);

    XDWORD                                    GetMaxFrameSize                     ();
    bool                                      SetMaxFrameSize                     (XDWORD maxframesize);

    DIOSTREAMTCPIPCONFIG*                     GetStreamCFG                        ();

    #ifdef DIO_STREAMTLS_ACTIVE
    DIOSTREAMTLSCONFIG*                       GetStreamTLSCFG                     ();
    #endif

  private:

    void                                      Clean                               ();

    DIOURL                                    url;
    XSTRING                                   host;
    XSTRING                                   resource;
    int                                       port;
    XSTRING                                   protocol;
    XSTRING                                   origin;
    XSTRING                                   extraheader;
    int                                       timeout;
    XDWORD                                    maxframesize;
    DIOSTREAMTCPIPCONFIG*                     streamcfg;
};


class DIOSTREAMWEBSOCKETCLIENT : public DIOSTREAM
{
  public:
                                              DIOSTREAMWEBSOCKETCLIENT            ();
                                              DIOSTREAMWEBSOCKETCLIENT            (DIOSTREAMWEBSOCKETCLIENTCONFIG* config);
    virtual                                  ~DIOSTREAMWEBSOCKETCLIENT            ();

    DIOSTREAMCONFIG*                          GetConfig                           ();
    bool                                      SetConfig                           (DIOSTREAMCONFIG* config);

    bool                                      Open                                ();
    bool                                      Disconnect                          ();
    bool                                      Close                               ();

    XDWORD                                    Read                                (XBYTE* buffer, XDWORD size);
    XDWORD                                    Read                                (XBUFFER& xbuffer);
    XDWORD                                    Write                               (XBYTE* buffer, XDWORD size);

    bool                                      WriteText                           (XCHAR* string);
    bool                                      WriteText                           (XSTRING& string);
    bool                                      WritePing                           (XBYTE* buffer = NULL, XDWORD size = 0);

    XBUFFER*                                  GetInXBuffer                        ();

    DIOSTREAM*                                GetDIOStreamBase                    ();
    XSTRING*                                  GetNegotiatedProtocol               ();

    DIOSTREAMWEBSOCKETCLIENT_ERROR            GetLastWebSocketError               ();

  private:

    bool                                      Stream_Create                       ();
    bool                                      Stream_Destroy                      ();
    bool                                      Handshake                           ();
    bool                                      Handshake_CreateKey                 (XSTRING& key);
    bool                                      Handshake_CreateAccept              (XSTRING& key, XSTRING& accept);
    bool                                      Handshake_Validate                  (DIOWEBHEADER& header, XSTRING& key);

    bool                                      FrameInput_Process                  ();
    bool                                      Frame_Read                          (XBYTE& opcode, bool& final, XBUFFER& payload);
    bool                                      Frame_Write                         (XBYTE opcode, XBYTE* buffer, XDWORD size);
    bool                                      Frame_Handle                        (XBYTE opcode, bool final, XBUFFER& payload);

    bool                                      Transport_Write                     (XBUFFER& data);
    void                                      Protocol_Fail                       ();

    void                                      Clean                               ();

    DIOSTREAMWEBSOCKETCLIENTCONFIG*           config;
    bool                                      isownerconfig;
    DIOWEBCLIENT*                             webclient;
    DIOSTREAMTCPIP*                           diostream;
    XMUTEX*                                   mutexprotocol;
    XSTRING                                   negotiatedprotocol;
    XBUFFER                                   fragmentbuffer;
    XBYTE                                     fragmentopcode;
    bool                                      fragmentactive;
    bool                                      closereceived;
    bool                                      closesent;
    DIOSTREAMWEBSOCKETCLIENT_ERROR            websocketerror;
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/
