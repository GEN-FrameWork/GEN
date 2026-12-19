/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOCoreProtocol_Connection.h
* 
* @class      DIOCOREPROTOCOL_CONNECTION
* @brief      Data Input/Output Core Protocol Connection class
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

#include "XFSMachine.h"
#include "XBuffer.h"
#include "XUUID.h"
#include "XVector.h"

#include "DIOCoreProtocol_CFG.h"
#include "DIOCoreProtocol_Messages.h"
#include "DIOCoreProtocol_RegisterData.h"
#include "DIOCoreProtocol_Serialization.h"

#ifdef DIO_COREPROTOCOL_MEDIAFRAME_ACTIVE
#include "DIOCoreProtocol_MediaFrame.h"
#endif




/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

class DIOCOREPROTOCOL_CONNECTIONSMANAGER;


enum DIOCOREPROTOCOL_CONNECTION_XFSMEVENTS
{
  DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_NONE                 = 0 ,
  DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_CONNECTED                ,
  DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_AUTHENTICATION           ,
  DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_KEYEXCHANGE              ,
  DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_REGISTRATION             , 
  DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_READY                    ,
  DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_ACTIVE                   ,
  DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_INSTABILITY              ,
  DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED             ,

  DIOCOREPROTOCOL_CONNECTION_LASTEVENT

};


enum DIOCOREPROTOCOL_CONNECTION_XFSMSTATES
{
  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_NONE                 = 0 ,
  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_CONNECTED                ,
  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_AUTHENTICATION           ,
  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_KEYEXCHANGE              ,
  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_REGISTRATION             , 
  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_READY                    , 
  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_ACTIVE                   ,
  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_INSTABILITY              ,  
  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_DISCONNECTED             ,

  DIOCOREPROTOCOL_CONNECTION_LASTSTATE
};


enum DIOCOREPROTOCOL_CONNECTION_STATUS
{
  DIOCOREPROTOCOL_CONNECTION_STATUS_NONE                    = 0 , 
  DIOCOREPROTOCOL_CONNECTION_STATUS_CONNECTED                   , 
  DIOCOREPROTOCOL_CONNECTION_STATUS_AUTHENTICATED               ,
  DIOCOREPROTOCOL_CONNECTION_STATUS_REGISTERED                  ,
  DIOCOREPROTOCOL_CONNECTION_STATUS_READY                       ,
  DIOCOREPROTOCOL_CONNECTION_STATUS_ACTIVE                      ,
  DIOCOREPROTOCOL_CONNECTION_STATUS_INSTABILITY                 ,
  DIOCOREPROTOCOL_CONNECTION_STATUS_DISCONNECTED                ,
};


 // HALF flushes can block for half_timeoutsenddata; wall-clock handshake idle must cover that.
 #define TIMEOUT_CHAGE_STATE(protocol, xtimeroutresponse)                     if(protocol->GetProtocolCFG())                                                             \
                                                                                {                                                                                       \
                                                                                  XDWORD _handshaketo = protocol->GetProtocolCFG()->GetTimeOutNoResponse();              \
                                                                                                                                                                        \
                                                                                  if(protocol->GetProtocolCFG()->Channel_IsHalf())                                      \
                                                                                    {                                                                                   \
                                                                                      XDWORD _halfto = protocol->GetProtocolCFG()->Channel_GetTimeOutSendData() +        \
                                                                                                       protocol->GetProtocolCFG()->Channel_GetTimeOutBusFree();         \
                                                                                      if(_halfto > _handshaketo)                                                        \
                                                                                        {                                                                               \
                                                                                          _handshaketo = _halfto;                                                       \
                                                                                        }                                                                               \
                                                                                    }                                                                                   \
                                                                                                                                                                        \
                                                                                  if(_handshaketo && xtimeroutresponse)                                                 \
                                                                                    {                                                                                   \
                                                                                      if(xtimeroutresponse->GetMeasureSeconds() >= _handshaketo)                        \
                                                                                        {                                                                               \
                                                                                          SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED);                  \
                                                                                        }                                                                               \
                                                                                    }                                                                                   \
                                                                                }
  

#define COMMAND_DO_WITHOUTPARAMS(command_type, result, timeout)                {  XUUID  ID_message;                                                                    \
                                                                                  bool   status      = false;                                                           \
                                                                                  XDWORD maxattempts = Channel_ResolveMaxAttempts();                                    \
                                                                                                                                                                        \
                                                                                  /* Heartbeats are excluded from the general retry policy. */                          \
                                                                                  if((command_type) == DIOCOREPROTOCOL_COMMAND_TYPE_HEARTBEAT)                          \
                                                                                    {                                                                                   \
                                                                                      maxattempts = 1;                                                                  \
                                                                                    }                                                                                   \
                                                                                                                                                                        \
                                                                                  if(Mutex_Activate(operation_mutex, true))                                             \
                                                                                    {                                                                                   \
                                                                                      for(XDWORD attempt = 0; attempt < maxattempts; attempt++)                         \
                                                                                        {                                                                               \
                                                                                          if(attempt == 0)                                                              \
                                                                                            {                                                                           \
                                                                                              ID_message.Empty();                                                       \
                                                                                              if(!Command_Do(&ID_message, command_type))                                \
                                                                                                {                                                                       \
                                                                                                  break;                                                                \
                                                                                                }                                                                       \
                                                                                            }                                                                           \
                                                                                           else                                                                         \
                                                                                            {                                                                           \
                                                                                              HalfDuplex_CompleteRequest(&ID_message);                                  \
                                                                                              Channel_ArmRequestResend();                                               \
                                                                                              if(!Command_Do(&ID_message, command_type))                                \
                                                                                                {                                                                       \
                                                                                                  break;                                                                \
                                                                                                }                                                                       \
                                                                                            }                                                                           \
                                                                                                                                                                        \
                                                                                          status = GetResult(&ID_message, result, timeout);                             \
                                                                                          if(status)                                                                    \
                                                                                            {                                                                           \
                                                                                              break;                                                                    \
                                                                                            }                                                                           \
                                                                                                                                                                        \
                                                                                          HalfDuplex_CompleteRequest(&ID_message);                                      \
                                                                                        }                                                                               \
                                                                                                                                                                        \
                                                                                      Mutex_Activate(operation_mutex, false);                                           \
                                                                                    }                                                                                   \
                                                                                                                                                                        \
                                                                                  return status;                                                                        \
                                                                               }                                                                                         

 #define COMMAND_DO(command_type, params, result, timeout)                     {  XUUID  ID_message;                                                                    \
                                                                                  bool   status      = false;                                                           \
                                                                                  XDWORD maxattempts = Channel_ResolveMaxAttempts();                                    \
                                                                                                                                                                        \
                                                                                  /* Heartbeats are excluded from the general retry policy. */                          \
                                                                                  if((command_type) == DIOCOREPROTOCOL_COMMAND_TYPE_HEARTBEAT)                          \
                                                                                    {                                                                                   \
                                                                                      maxattempts = 1;                                                                  \
                                                                                    }                                                                                   \
                                                                                                                                                                        \
                                                                                  if(Mutex_Activate(operation_mutex, true))                                             \
                                                                                    {                                                                                   \
                                                                                      for(XDWORD attempt = 0; attempt < maxattempts; attempt++)                         \
                                                                                        {                                                                               \
                                                                                          if(attempt == 0)                                                              \
                                                                                            {                                                                           \
                                                                                              ID_message.Empty();                                                       \
                                                                                              if(!Command_Do(&ID_message, command_type, params))                         \
                                                                                                {                                                                       \
                                                                                                  break;                                                                \
                                                                                                }                                                                       \
                                                                                            }                                                                           \
                                                                                           else                                                                         \
                                                                                            {                                                                           \
                                                                                              HalfDuplex_CompleteRequest(&ID_message);                                  \
                                                                                              Channel_ArmRequestResend();                                               \
                                                                                              if(!Command_Do(&ID_message, command_type, params))                         \
                                                                                                {                                                                       \
                                                                                                  break;                                                                \
                                                                                                }                                                                       \
                                                                                            }                                                                           \
                                                                                                                                                                        \
                                                                                          status = GetResult(&ID_message, result, timeout);                             \
                                                                                          if(status)                                                                    \
                                                                                            {                                                                           \
                                                                                              break;                                                                    \
                                                                                            }                                                                           \
                                                                                                                                                                        \
                                                                                          HalfDuplex_CompleteRequest(&ID_message);                                      \
                                                                                        }                                                                               \
                                                                                                                                                                        \
                                                                                      Mutex_Activate(operation_mutex, false);                                           \
                                                                                    }                                                                                   \
                                                                                                                                                                        \
                                                                                 return status;                                                                         \
                                                                               }                                                                                         

/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class DIOCOREPROTOCOL;
class XDATETIME;
class XTIMER;

class DIOCOREPROTOCOL_CHUNKASSEMBLY
{
  public:
                                          DIOCOREPROTOCOL_CHUNKASSEMBLY     ();
                                         ~DIOCOREPROTOCOL_CHUNKASSEMBLY     ();

    static bool                           Split                             (XBUFFER& content, XDWORD maxchunk, XVECTOR<XBUFFER*>& chunks);

    XUUID*                                GetIDMessage                      ();

    bool                                  Add                               (XUUID* id, XDWORD blockindex, XDWORD blockamount, XBUFFER& part);
    bool                                  IsComplete                        ();
    bool                                  Build                             (XBUFFER& out);

  private:

    void                                  Clean                             ();

    XUUID                                 idmessage;
    XDWORD                                block_amount;
    XDWORD                                received;
    XVECTOR<XBUFFER*>                     blocks;
};

class DIOCOREPROTOCOL_CONNECTION : public XFSMACHINE, public XSUBJECT
{
  public:
                                          DIOCOREPROTOCOL_CONNECTION            ();
    virtual                              ~DIOCOREPROTOCOL_CONNECTION            ();

    bool                                  InitFSMachine                         (); 
    
    bool                                  IsServer                              ();

    XUUID*                                GetIDConnection                       ();
    
    DIOCOREPROTOCOL*                      GetCoreProtocol                       ();
    bool                                  SetCoreProtocol                       (DIOCOREPROTOCOL* protocol);

    DIOCOREPROTOCOL_CONNECTIONSMANAGER*   GetConnectionsManager                 ();
    void                                  SetConnectionsManager                 (DIOCOREPROTOCOL_CONNECTIONSMANAGER* connectionsmanager);

    XBUFFER*                              GetAuthenticationChallenge            ();
    XBUFFER*                              GetAuthenticationResponse             ();

    virtual bool                          GenerateAuthenticationChallenge       (XBUFFER& autentication_challange);
    virtual bool                          GenerateAuthenticationResponse        (XBUFFER& autentication_challange, XBUFFER& autentication_response);

    DIOCOREPROTOCOL_CONNECTION_STATUS     Status_Get                            ();
    bool                                  Status_IsOperational                  ();
    bool                                  Status_IsSessionAlive                 ();
    void                                  Status_Set                            (DIOCOREPROTOCOL_CONNECTION_STATUS status);
    bool                                  Status_GetString                      (DIOCOREPROTOCOL_CONNECTION_STATUS status, XSTRING& statusstring);
    bool                                  Status_GetString                      (XSTRING& statusstring); 

    XTIMER*                               GetXTimerStatus                       ();
    XTIMER*                               GetXTimerWithoutConnexion             ();
       
    DIOCOREPROTOCOL_MESSAGES*             Messages_GetAll                       ();

    bool                                  Command_Do                            (XDWORD command_type, XBUFFER& result, XDWORD timeout);
    bool                                  Command_Do                            (XDWORD command_type, XSTRING& result, XDWORD timeout);
    bool                                  Command_Do                            (XDWORD command_type, XFILEJSON& result, XDWORD timeout);

    bool                                  Command_Do                            (XDWORD command_type, XBUFFER* params, XBUFFER& result, XDWORD timeout);
    bool                                  Command_Do                            (XDWORD command_type, XSTRING* params, XBUFFER& result, XDWORD timeout);
    bool                                  Command_Do                            (XDWORD command_type, XFILEJSON* params, XBUFFER& result, XDWORD timeout);
    
    bool                                  Command_Do                            (XDWORD command_type, XBUFFER* params, XSTRING& result, XDWORD timeout);
    bool                                  Command_Do                            (XDWORD command_type, XSTRING* params, XSTRING& result, XDWORD timeout);
    bool                                  Command_Do                            (XDWORD command_type, XFILEJSON* params, XSTRING& result, XDWORD timeout);
    
    bool                                  Command_Do                            (XDWORD command_type, XBUFFER* params, XFILEJSON& result, XDWORD timeout);
    bool                                  Command_Do                            (XDWORD command_type, XSTRING* params, XFILEJSON& result, XDWORD timeout);
    bool                                  Command_Do                            (XDWORD command_type, XFILEJSON* params, XFILEJSON& result, XDWORD timeout);    

    bool                                  Command_Do                            (XUUID* ID_message, XDWORD command_type);
    bool                                  Command_Do                            (XUUID* ID_message, XDWORD command_type, XBUFFER* params);
    bool                                  Command_Do                            (XUUID* ID_message, XDWORD command_type, XSTRING* params);
    bool                                  Command_Do                            (XUUID* ID_message, XDWORD command_type, XFILEJSON* params);
    
    bool                                  UpdateClass_Do                        (XCHAR* classname, XSERIALIZABLE* classcontent, XDWORD timeout);
    bool                                  UpdateClass_DoAsk                     (XCHAR* classname, XSERIALIZABLE* classserializable, XDWORD timeout);    

    bool                                  UpdateClass_Do                        (XUUID* ID_message, XCHAR* classname, XFILEJSON* classcontent = NULL); 
    bool                                  UpdateClass_Do                        (XUUID* ID_message, XCHAR* classname, XBUFFER* classcontent);
    bool                                  UpdateClass_DoAsk                     (XUUID* ID_message, XCHAR* classname, XSTRING* classcontent = NULL);

    #ifdef DIO_COREPROTOCOL_FILETRANSFER_ACTIVE
    bool                                  File_Send                             (XCHAR* origin, XCHAR* destination, XDWORD timeout);
    bool                                  File_Ask                              (XCHAR* origin, XCHAR* destination, XDWORD timeout);
    bool                                  File_Send                             (XUUID* ID_message, XBUFFER* content);
    bool                                  File_Ask                              (XUUID* ID_message, XBUFFER* content);
    #endif

    #ifdef DIO_COREPROTOCOL_MEDIAFRAME_ACTIVE
    bool                                  Frame_Send                            (DIOCOREPROTOCOL_MEDIAFRAME& frame);
    bool                                  Frame_Send                            (XBUFFER* envelope, XCHAR* stream_param);
    bool                                  Frame_FlushPending                    ();
    bool                                  GetLastMediaFrame                     (DIOCOREPROTOCOL_MEDIAFRAME& frame);
    bool                                  GetLastMediaFrame                     (XDWORD stream_id, DIOCOREPROTOCOL_MEDIAFRAME& frame);
    bool                                  GetLastMediaFrameInfo                 (XDWORD& stream_id, XDWORD& width, XDWORD& height, XQWORD& sequence, XDWORD& payloadsize);
    bool                                  MediaFrame_StoreLast                  (DIOCOREPROTOCOL_MEDIAFRAME& frame);
    #endif
 
    bool                                  GetResult                             (XUUID* ID_message, XBUFFER& result, XDWORD timeout);
    bool                                  GetResult                             (XUUID* ID_message, XSTRING& result, XDWORD timeout);
    bool                                  GetResult                             (XUUID* ID_message, XFILEJSON& result, XDWORD timeout); 

    bool                                  Update                                ();  

    XDWORD                                GetHeartBetsCounter                   ();
    void                                  SetHeartBetsCounter                   (XDWORD heartbetscounter = 0);

    DIOCOREPROTOCOL_REGISTERDATA*         GetRegisterData                       ();
    void                                  SetRegisterData                       (DIOCOREPROTOCOL_REGISTERDATA* registerdata);

    XSTRING*                              GetProtocolID                         ();
    bool                                  SetProtocolID                         (XCHAR* protocol_id);

    bool                                  CompletedInitialUpdateClasses         ();
    void                                  SetCompletedInitialUpdateClasses      (bool completedinitialupdateclasses);

    bool                                  Disconnect                            ();

    bool                                  RemoteDisconnect                      ();

    bool                                  HalfDuplex_TryBeginRequest            (XUUID* id);
    void                                  HalfDuplex_CompleteRequest            (XUUID* id);
    bool                                  HalfDuplex_HasPendingRequest          ();

    void                                  Channel_BeginLongOperation            ();
    void                                  Channel_EndLongOperation              ();
    bool                                  Channel_IsLongOperation               ();
    bool                                  Channel_IsReceiving                   ();
    bool                                  Channel_IsBusyTraffic                 ();
    XDWORD                                Channel_ResolveMaxAttempts            ();
    XDWORD                                Channel_ResolveRpcTimeout             (XDWORD usertimeout);
    void                                  Channel_ClearChunkAssemblies          ();
    void                                  Channel_AbortPendingResult            ();
    bool                                  Channel_ConsumeResultAbort            ();

    void                                  Channel_ArmRequestResend              ();
    bool                                  Channel_WasRequestProcessed           (XUUID* id);
    void                                  Channel_MarkRequestProcessed          (XUUID* id);

    bool                                  Heartbeat_Do                          (XBUFFER& result, XDWORD timeout);

    bool                                  TimeSync_IsDue                        ();
    bool                                  TimeSync_Do                           (XDWORD timeout);
    bool                                  TimeSync_ApplyFromHeartbeat           (XDATETIME* server_utc, XDWORD rtt_ms);
    void                                  TimeSync_MarkDone                     ();

    bool                                  AssembleContentChunk                  (DIOCOREPROTOCOL_HEADER* header, XBUFFER& part, XBUFFER& assembled, bool& complete);

    XMUTEX*                               GetOperationMutex                     ();  
    XMUTEX*                               GetInsideCommandMutex                 ();  

    bool                                  Mutex_Activate                        (XMUTEX* mutex, bool activate);
    bool                                  Mutex_IsActive                        (XMUTEX* mutex);
    
  private:
   
    bool                                  CreateIDConnection                    (XUUID& ID);

    bool                                  SendMsg                               (XUUID* ID_message, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param);
    bool                                  SendMsg                               (XUUID* ID_message, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param, XBUFFER* content);
    bool                                  SendMsg                               (XUUID* ID_message, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param, XSTRING* content);
    bool                                  SendMsg                               (XUUID* ID_message, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param, XFILEJSON* content);   

    bool                                  GetMsg                                (bool isrequest, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param, DIOCOREPROTOCOL_HEADER& header, XBUFFER& content);
    bool                                  GetMsg                                (bool isrequest, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param, DIOCOREPROTOCOL_HEADER& header, XSTRING& content);
    bool                                  GetMsg                                (bool isrequest, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param, DIOCOREPROTOCOL_HEADER& header, XFILEJSON& content);

    bool                                  IsApplicationRequest                  (bool idwasempty, DIOCOREPROTOCOL_HEADER_OPERATION operation);
    bool                                  PrepareApplicationRequest             (XUUID* ID_message, DIOCOREPROTOCOL_HEADER_OPERATION operation, bool wasempty);
    bool                                  HalfDuplex_ExpireIfNeeded             ();
    bool                                  BeginSendApplicationRequest           (XUUID* ID_message, DIOCOREPROTOCOL_HEADER_OPERATION operation, bool IDmsgempty, bool& as_request);
    XDWORD                                GetContentMaxChunkSize                ();
    XDWORD                                GetContentMaxChunkSize                (DIOCOREPROTOCOL_HEADER_OPERATION operation);
    XDWORD                                FileTransfer_ResolveTimeout           (XDWORD payloadhint, XDWORD usertimeout);
    bool                                  SendContentChunked                    (XUUID* ID_message, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param, XBUFFER* content, bool isrequest);
    DIOCOREPROTOCOL_SERIALIZATIONFORMAT   GetWireFormat                         ();
    void                                  ContinueAfterAuthentication           ();
    void                                  ContinueAfterKeyExchange              ();
    bool                                  FastCipher_BeginKeyExchange           ();
    bool                                  FastCipher_CompleteFromPeerKey        (XBUFFER& peerpublic);

    static XBUFFER* DIOCOREPROTOCOL_WireContent(XBUFFER* content, XBUFFER& contentresult);

    void                                  Clean                                 ();    
    
    DIOCOREPROTOCOL*                      protocol;
    DIOCOREPROTOCOL_CONNECTIONSMANAGER*   connectionsmanager;

    XUUID                                 ID_connection;

    XBUFFER                               authentication_challenge;  
    XBUFFER                               authentication_response;

    class CIPHERECDSAX25519*              fastcipher_curve;
    bool                                  handshake_keyexchange_sended;
    bool                                  handshake_keyexchange_done;
    bool                                  handshake_keyexchange_confirmed;

    DIOCOREPROTOCOL_CONNECTION_STATUS     status;

    bool                                  pending_request_active;
    XUUID                                 pending_request_uuid;
    XTIMER*                               pending_request_timer;

    bool                                  half_request_resend;
    XUUID                                 half_processed_request_ids[8];
    XDWORD                                half_processed_request_count;
    XDWORD                                half_processed_request_next;
    XDWORD                                half_long_operation_count;
    bool                                  channel_result_aborted;

    bool                                  handshake_auth_hello_sended;
    bool                                  handshake_auth_challenge_sended;
    bool                                  handshake_auth_response_sended;
    bool                                  handshake_register_sended;

    XVECTOR<DIOCOREPROTOCOL_CHUNKASSEMBLY*> chunkassemblies;

    
    XMUTEX*                               operation_mutex;  
    XMUTEX*                               insidecommand_mutex;  
    
    XTIMER*                               xtimerstatus;  
    XTIMER*                               xtimerwithoutconnexion;  
    XTIMER*                               xtimeroutresponse; 

    XDWORD                                heartbetscounter;

    bool                                  timesync_done_initial;
    XTIMER*                               timesync_timer;

    DIOCOREPROTOCOL_MESSAGES              messages; 
    DIOCOREPROTOCOL_REGISTERDATA*         registerdata;
    XSTRING                               protocol_id;

    bool                                  completedinitialupdateclasses;

    bool                                  isreceivedcommand;

    #ifdef DIO_COREPROTOCOL_MEDIAFRAME_ACTIVE
    bool                                  mediaframe_pending;
    XBUFFER                               mediaframe_pending_envelope;
    XSTRING                               mediaframe_pending_param;
    DIOCOREPROTOCOL_MEDIAFRAME            mediaframe_last;
    bool                                  mediaframe_last_valid;
    #endif
};




/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/







