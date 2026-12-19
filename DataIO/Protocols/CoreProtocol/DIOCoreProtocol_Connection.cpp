/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOCoreProtocol_Connection.cpp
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

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"



/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOCoreProtocol_Connection.h"

#include "XFactory.h"
#include "XTimer.h"
#include "XDateTime.h"
#include "XRand.h"
#include "XSleep.h"
#include "XThreadCollected.h"
#include "XTrace.h"

#include "DIOStream.h"
#include "DIOStreamEnumServers.h"

#include "DIOCoreProtocol_Header.h"
#include "DIOCoreProtocol.h"
#include "DIOCoreProtocol_CFG.h"
#ifdef DIO_COREPROTOCOL_FILETRANSFER_ACTIVE
#include "DIOCoreProtocol_FileTransfer.h"
#endif
#ifdef DIO_COREPROTOCOL_MEDIAFRAME_ACTIVE
#include "DIOCoreProtocol_MediaFrame.h"
#endif
#include "DIOCoreProtocol_ConnectionsManager.h"
#include "DIOCoreProtocol_ConnectionsManager_XEvent.h"
#include "DIOCoreProtocol_Serialization.h"

#include "HashSHA2.h"
#include "CipherECDSAX25519.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/






/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOCOREPROTOCOL_CHUNKASSEMBLY::DIOCOREPROTOCOL_CHUNKASSEMBLY()
* @brief      Constructor of class
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_CHUNKASSEMBLY::DIOCOREPROTOCOL_CHUNKASSEMBLY()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOCOREPROTOCOL_CHUNKASSEMBLY::~DIOCOREPROTOCOL_CHUNKASSEMBLY()
* @brief      Destructor of class
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_CHUNKASSEMBLY::~DIOCOREPROTOCOL_CHUNKASSEMBLY()
{
  blocks.DeleteContents();
  blocks.DeleteAll();

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_CHUNKASSEMBLY::Split(XBUFFER& content, XDWORD maxchunk, XVECTOR<XBUFFER*>& chunks)
* @brief      Split content into ordered chunks
* @ingroup    DATAIO
*
* @param[in]  content : Content to split.
* @param[in]  maxchunk : Maximum bytes per chunk.
* @param[out] chunks : Receives one buffer per chunk. Caller owns the buffers.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CHUNKASSEMBLY::Split(XBUFFER& content, XDWORD maxchunk, XVECTOR<XBUFFER*>& chunks)
{
  chunks.DeleteContents();
  chunks.DeleteAll();

  if(!maxchunk)
    {
      return false;
    }

  XDWORD offset = 0;
  XDWORD total  = content.GetSize();

  if(!total)
    {
      XBUFFER* part = GEN_NEW XBUFFER();
      if(!part)
        {
          return false;
        }

      return chunks.Add(part);
    }

  while(offset < total)
    {
      XDWORD   count = total - offset;
      XBUFFER* part  = NULL;

      if(count > maxchunk)
        {
          count = maxchunk;
        }

      part = GEN_NEW XBUFFER();
      if(!part)
        {
          chunks.DeleteContents();
          chunks.DeleteAll();
          return false;
        }

      if(!part->Add(content.Get() + offset, count))
        {
          GEN_DELETE part;
          chunks.DeleteContents();
          chunks.DeleteAll();
          return false;
        }

      if(!chunks.Add(part))
        {
          GEN_DELETE part;
          chunks.DeleteContents();
          chunks.DeleteAll();
          return false;
        }

      offset += count;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XUUID* DIOCOREPROTOCOL_CHUNKASSEMBLY::GetIDMessage()
* @brief      Get ID message
* @ingroup    DATAIO
*
* @return     XUUID* : Identifier shared by every chunk of this assembly.
*
* --------------------------------------------------------------------------------------------------------------------*/
XUUID* DIOCOREPROTOCOL_CHUNKASSEMBLY::GetIDMessage()
{
  return &idmessage;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_CHUNKASSEMBLY::Add(XUUID* id, XDWORD blockindex, XDWORD blockamount, XBUFFER& part)
* @brief      Add one chunk
* @ingroup    DATAIO
*
* @param[in]  id : Message identifier.
* @param[in]  blockindex : One-based chunk index.
* @param[in]  blockamount : Total chunks.
* @param[in]  part : Chunk bytes.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CHUNKASSEMBLY::Add(XUUID* id, XDWORD blockindex, XDWORD blockamount, XBUFFER& part)
{
  XBUFFER* copy = NULL;
  XDWORD   slot = 0;

  if(!id || !blockamount || !blockindex || (blockindex > blockamount))
    {
      return false;
    }

  if(!block_amount)
    {
      for(XDWORD c = 0; c < blockamount; c++)
        {
          if(!blocks.Add((XBUFFER*)NULL))
            {
              blocks.DeleteAll();
              return false;
            }
        }

      idmessage.CopyFrom((*id));
      block_amount = blockamount;
    }
   else
    {
      if(!idmessage.Compare((*id)) || (block_amount != blockamount))
        {
          return false;
        }
    }

  slot = blockindex - 1;

  if(blocks.Get(slot))
    {
      return true;
    }

  copy = GEN_NEW XBUFFER();
  if(!copy)
    {
      return false;
    }

  if(!copy->CopyFrom(part))
    {
      GEN_DELETE copy;
      return false;
    }

  if(!blocks.Set(slot, copy))
    {
      GEN_DELETE copy;
      return false;
    }

  received++;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_CHUNKASSEMBLY::IsComplete()
* @brief      Is complete
* @ingroup    DATAIO
*
* @return     bool : true when every chunk index has been stored.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CHUNKASSEMBLY::IsComplete()
{
  if(!block_amount || (received != block_amount))
    {
      return false;
    }

  for(XDWORD c = 0; c < blocks.GetSize(); c++)
    {
      if(!blocks.Get(c))
        {
          return false;
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_CHUNKASSEMBLY::Build(XBUFFER& out)
* @brief      Build the reassembled buffer
* @ingroup    DATAIO
*
* @param[out] out : Concatenation of chunks in index order.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CHUNKASSEMBLY::Build(XBUFFER& out)
{
  out.Empty();

  if(!IsComplete())
    {
      return false;
    }

  for(XDWORD c = 0; c < blocks.GetSize(); c++)
    {
      XBUFFER* part = blocks.Get(c);
      if(!part)
        {
          return false;
        }

      if(part->GetSize() && !out.Add(part->Get(), part->GetSize()))
        {
          return false;
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOCOREPROTOCOL_CHUNKASSEMBLY::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CHUNKASSEMBLY::Clean()
{
  block_amount = 0;
  received     = 0;
}




/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_CONNECTION::DIOCOREPROTOCOL_CONNECTION() : XFSMACHINE(0)
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_CONNECTION::DIOCOREPROTOCOL_CONNECTION() : XFSMACHINE(0)
{
  Clean(); 

  operation_mutex         = GEN_XFACTORY.Create_Mutex();
  insidecommand_mutex     = GEN_XFACTORY.Create_Mutex();

  xtimerstatus            = GEN_XFACTORY.CreateTimer();
  xtimerwithoutconnexion  = GEN_XFACTORY.CreateTimer();
  xtimeroutresponse       = GEN_XFACTORY.CreateTimer();
  pending_request_timer   = GEN_XFACTORY.CreateTimer();
  timesync_timer          = GEN_XFACTORY.CreateTimer();

  InitFSMachine();

  CreateIDConnection(ID_connection);

  RegisterEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_STATUSCHANGE);
  RegisterEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_WRITEMSG);

  SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_CONNECTED);  
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_CONNECTION::~DIOCOREPROTOCOL_CONNECTION()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_CONNECTION::~DIOCOREPROTOCOL_CONNECTION()
{
  DeRegisterEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_STATUSCHANGE);
  DeRegisterEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_WRITEMSG);

  if(registerdata)
    {
      GEN_DELETE registerdata;
    }

  if(protocol)
    {
      GEN_DELETE protocol;
    }

  GEN_DELETE(fastcipher_curve);
  fastcipher_curve = NULL;

  if(xtimerstatus)
    {
      GEN_XFACTORY.DeleteTimer(xtimerstatus);
    }

  if(xtimerwithoutconnexion)
    {
      GEN_XFACTORY.DeleteTimer(xtimerwithoutconnexion);
    }

  if(xtimeroutresponse)
    {
      GEN_XFACTORY.DeleteTimer(xtimeroutresponse);
    }

  if(pending_request_timer)
    {
      GEN_XFACTORY.DeleteTimer(pending_request_timer);
    }

  if(timesync_timer)
    {
      GEN_XFACTORY.DeleteTimer(timesync_timer);
    }

  chunkassemblies.DeleteContents();
  chunkassemblies.DeleteAll();

  if(operation_mutex)
    {
      GEN_XFACTORY.Delete_Mutex(operation_mutex);
    }

  if(insidecommand_mutex)
    {
      GEN_XFACTORY.Delete_Mutex(insidecommand_mutex);
    }

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::InitFSMachine()
* @brief      Init FS machine
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::InitFSMachine()
{
  if(!AddState( DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_NONE               ,
                DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_CONNECTED          ,  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_CONNECTED           ,
                DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED       ,  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_DISCONNECTED        ,                
                XFSMACHINESTATE_EVENTDEFEND)) return false;

  if(!AddState( DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_CONNECTED          ,
                DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_AUTHENTICATION     ,  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_AUTHENTICATION      ,
                DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_KEYEXCHANGE        ,  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_KEYEXCHANGE         ,
                DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_REGISTRATION       ,  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_REGISTRATION        ,                
                DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_READY              ,  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_READY               ,
                DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED       ,  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_DISCONNECTED        ,                
                XFSMACHINESTATE_EVENTDEFEND)) return false;

  if(!AddState( DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_AUTHENTICATION     ,
                DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_KEYEXCHANGE        ,  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_KEYEXCHANGE         ,
                DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_REGISTRATION       ,  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_REGISTRATION        ,
                DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_READY              ,  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_READY               ,
                DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED       ,  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_DISCONNECTED        ,
                XFSMACHINESTATE_EVENTDEFEND)) return false;

  if(!AddState( DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_KEYEXCHANGE        ,
                DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_REGISTRATION       ,  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_REGISTRATION        ,
                DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_READY              ,  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_READY               ,
                DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED       ,  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_DISCONNECTED        ,
                XFSMACHINESTATE_EVENTDEFEND)) return false;

  if(!AddState( DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_REGISTRATION       ,
                DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_READY              ,  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_READY               ,
                DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED       ,  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_DISCONNECTED        ,                
                XFSMACHINESTATE_EVENTDEFEND)) return false;

  if(!AddState( DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_READY              ,
                DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_ACTIVE             ,  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_ACTIVE              ,
                DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED       ,  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_DISCONNECTED        ,                
                XFSMACHINESTATE_EVENTDEFEND)) return false;

  if(!AddState( DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_ACTIVE             ,
                DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_READY              ,  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_ACTIVE              ,
                DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_INSTABILITY        ,  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_INSTABILITY         ,
                DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED       ,  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_DISCONNECTED        ,                
                XFSMACHINESTATE_EVENTDEFEND)) return false;

  if(!AddState( DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_INSTABILITY        ,
                DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_READY              ,  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_ACTIVE              ,
                DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_ACTIVE             ,  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_ACTIVE              ,
                DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED       ,  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_DISCONNECTED        ,                
                XFSMACHINESTATE_EVENTDEFEND)) return false;
  
  if(!AddState( DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_DISCONNECTED       ,
                DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_NONE               ,  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_NONE                ,                
                XFSMACHINESTATE_EVENTDEFEND)) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::IsServer()
* @brief      Is server
* @ingroup    DATAIO
* 
* @return     bool : true if the condition is met; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::IsServer()
{
  if(!protocol)
    {
      return false;
    }

  if(!protocol->GetProtocolCFG())
    {
      return false;
    }

  return protocol->GetProtocolCFG()->GetIsServer();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XUUID* DIOCOREPROTOCOL_CONNECTION::GetIDConnection()
* @brief      Get ID connection
* @ingroup    DATAIO
* 
* @return     XUUID* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XUUID* DIOCOREPROTOCOL_CONNECTION::GetIDConnection()
{
  return &ID_connection;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL* DIOCOREPROTOCOL_CONNECTION::GetCoreProtocol()
* @brief      Get core protocol
* @ingroup    DATAIO
* 
* @return     DIOCOREPROTOCOL* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL* DIOCOREPROTOCOL_CONNECTION::GetCoreProtocol()
{
  return protocol;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::SetCoreProtocol(DIOCOREPROTOCOL* protocol)
* @brief      Set core protocol
* @ingroup    DATAIO
* 
* @param[in]  protocol : Protocol pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::SetCoreProtocol(DIOCOREPROTOCOL* protocol)
{
  this->protocol = protocol;

  if(this->protocol && !protocol_id.IsEmpty())
    {
      this->protocol->SetProtocolID(protocol_id.Get());
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOCOREPROTOCOL_CONNECTIONSMANAGER* DIOCOREPROTOCOL_CONNECTION::GetConnectionsManager()
* @brief      Get owning connections manager (set when the connection is added to the manager).
* @ingroup    DATAIO
*
* @return     DIOCOREPROTOCOL_CONNECTIONSMANAGER* : Pointer to the manager; NULL if not attached.
*
*---------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_CONNECTIONSMANAGER* DIOCOREPROTOCOL_CONNECTION::GetConnectionsManager()
{
  return connectionsmanager;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOCOREPROTOCOL_CONNECTION::SetConnectionsManager(DIOCOREPROTOCOL_CONNECTIONSMANAGER* connectionsmanager)
* @brief      Set owning connections manager.
* @ingroup    DATAIO
*
* @param[in]  connectionsmanager : Manager that owns this connection.
*
*---------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CONNECTION::SetConnectionsManager(DIOCOREPROTOCOL_CONNECTIONSMANAGER* connectionsmanager)
{
  this->connectionsmanager = connectionsmanager;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XBUFFER* DIOCOREPROTOCOL_CONNECTION::GetAuthenticationChallenge()
* @brief      Get authentication challenge
* @ingroup    DATAIO
* 
* @return     XBUFFER* : Pointer to the requested buffer; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XBUFFER* DIOCOREPROTOCOL_CONNECTION::GetAuthenticationChallenge()
{
  return &authentication_challenge;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XBUFFER* DIOCOREPROTOCOL_CONNECTION::GetAuthenticationResponse()
* @brief      Get authentication response
* @ingroup    DATAIO
* 
* @return     XBUFFER* : Pointer to the requested buffer; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XBUFFER* DIOCOREPROTOCOL_CONNECTION::GetAuthenticationResponse()
{
  return &authentication_response;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_CONNECTION::GenerateAuthenticationChallenge(XBUFFER& autentication_challange)
* @brief      Generate authentication challenge (32 random bytes). Override only if a custom nonce source is required.
* @ingroup    DATAIO
*
* @param[out] autentication_challange : Challenge buffer to fill.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::GenerateAuthenticationChallenge(XBUFFER& autentication_challange)
{
  autentication_challange.Empty();

  if(!autentication_challange.Resize(DIOCOREPROTOCOL_AUTHENTICATION_CHALLENGE_SIZE))
    {
      return false;
    }

  return GEN_XRAND.Generate(autentication_challange.Get(), DIOCOREPROTOCOL_AUTHENTICATION_CHALLENGE_SIZE);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_CONNECTION::GenerateAuthenticationResponse(XBUFFER& autentication_challange, XBUFFER& autentication_response)
* @brief      Generate authentication response for challenge auth. Base has no shared F: override per protocol definition.
* @ingroup    DATAIO
*
* @param[in]  autentication_challange : 32-byte challenge.
* @param[out] autentication_response : 32-byte response.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::GenerateAuthenticationResponse(XBUFFER& autentication_challange, XBUFFER& autentication_response)
{
  autentication_response.Empty();

  if(autentication_challange.GetSize() != DIOCOREPROTOCOL_AUTHENTICATION_CHALLENGE_SIZE)
    {
      return false;
    }

  // Protocol-definition F lives on the connections manager (shared by all sessions).
  if(!connectionsmanager)
    {
      return false;
    }

  return connectionsmanager->GenerateAuthenticationResponse(autentication_challange, autentication_response);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_CONNECTION_STATUS DIOCOREPROTOCOL_CONNECTION::Status_Get()
* @brief      Status get
* @ingroup    DATAIO
* 
* @return     DIOCOREPROTOCOL_CONNECTION_STATUS : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_CONNECTION_STATUS DIOCOREPROTOCOL_CONNECTION::Status_Get()
{
  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CONNECTION::Status_Set(DIOCOREPROTOCOL_CONNECTION_STATUS status)
* @brief      Status set
* @ingroup    DATAIO
* 
* @param[in]  status : Status value to read or update.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CONNECTION::Status_Set(DIOCOREPROTOCOL_CONNECTION_STATUS status)
{
  if(this->status != status)
    {
      if(xtimerstatus)
        {
          xtimerstatus->Reset();
        }

      DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT xevent(this, DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_STATUSCHANGE);
      xevent.SetConnection(this);
      xevent.SetActualStatus(this->status);
      xevent.SetNextStatus(status);

      PostEvent(&xevent);
    }

  this->status = status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Status_IsOperational()
* @brief      Status is operational
* @ingroup    DATAIO
* 
* @return     bool : true while the connection can carry application traffic.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Status_IsOperational()
{
  return (status == DIOCOREPROTOCOL_CONNECTION_STATUS_READY)        ||
         (status == DIOCOREPROTOCOL_CONNECTION_STATUS_ACTIVE)       ||
         (status == DIOCOREPROTOCOL_CONNECTION_STATUS_INSTABILITY);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Status_IsSessionAlive()
* @brief      Status is session alive
* @ingroup    DATAIO
*
* @return     bool : true from Connected through Instability (handshake + application traffic).
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Status_IsSessionAlive()
{
  return (status != DIOCOREPROTOCOL_CONNECTION_STATUS_NONE) &&
         (status != DIOCOREPROTOCOL_CONNECTION_STATUS_DISCONNECTED);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Status_GetString(DIOCOREPROTOCOL_CONNECTION_STATUS status, XSTRING& statusstring)
* @brief      Status get string
* @ingroup    DATAIO
* 
* @param[in]  status : Status value to read or update.
* @param[in]  statusstring : Statusstring value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Status_GetString(DIOCOREPROTOCOL_CONNECTION_STATUS status, XSTRING& statusstring)
{
  statusstring.Empty();

  switch(status)
    {
      case DIOCOREPROTOCOL_CONNECTION_STATUS_NONE               : statusstring = NL("None");                 break;
      case DIOCOREPROTOCOL_CONNECTION_STATUS_CONNECTED          : statusstring = NL("Connected");            break;
      case DIOCOREPROTOCOL_CONNECTION_STATUS_AUTHENTICATED      : statusstring = NL("Authenticated");        break;
      case DIOCOREPROTOCOL_CONNECTION_STATUS_REGISTERED         : statusstring = NL("Registered");           break;  
      case DIOCOREPROTOCOL_CONNECTION_STATUS_READY              : statusstring = NL("Ready");                break;
      case DIOCOREPROTOCOL_CONNECTION_STATUS_ACTIVE             : statusstring = NL("Active");               break;
      case DIOCOREPROTOCOL_CONNECTION_STATUS_INSTABILITY        : statusstring = NL("Instability");          break;
      case DIOCOREPROTOCOL_CONNECTION_STATUS_DISCONNECTED       : statusstring = NL("Disconnected");         break;
    }

  if(statusstring.IsEmpty())
    {
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Status_GetString(XSTRING& statusstring)
* @brief      Status get string
* @ingroup    DATAIO
* 
* @param[in]  statusstring : Statusstring value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Status_GetString(XSTRING& statusstring)
{  
  return Status_GetString(status, statusstring);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XTIMER* DIOCOREPROTOCOL_CONNECTION::GetXTimerStatus()
* @brief      Get X timer status
* @ingroup    DATAIO
* 
* @return     XTIMER* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XTIMER* DIOCOREPROTOCOL_CONNECTION::GetXTimerStatus()
{
  return xtimerstatus;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XTIMER* DIOCOREPROTOCOL_CONNECTION::GetXTimerWithoutConnexion()
* @brief      Get X timer without connexion
* @ingroup    DATAIO
* 
* @return     XTIMER* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XTIMER* DIOCOREPROTOCOL_CONNECTION::GetXTimerWithoutConnexion()
{
  return xtimerwithoutconnexion;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_MESSAGES* DIOCOREPROTOCOL_CONNECTION::Messages_GetAll()
* @brief      Messages get all
* @ingroup    DATAIO
* 
* @return     DIOCOREPROTOCOL_MESSAGES* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_MESSAGES* DIOCOREPROTOCOL_CONNECTION::Messages_GetAll()
{
  return &messages;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XDWORD command_type, XBUFFER& result, XDWORD timeout)
* @brief      command  do
* @ingroup    DATAIO
* 
* @param[in]  command_type : Command type value.
* @param[in]  result : Output result.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XDWORD command_type, XBUFFER& result, XDWORD timeout)
{
  COMMAND_DO_WITHOUTPARAMS(command_type, result, timeout)
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XDWORD command_type, XSTRING& result, XDWORD timeout)
* @brief      command  do
* @ingroup    DATAIO
* 
* @param[in]  command_type : Command type value.
* @param[in]  result : Output result.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XDWORD command_type, XSTRING& result, XDWORD timeout)
{
  COMMAND_DO_WITHOUTPARAMS(command_type, result, timeout)
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XDWORD command_type, XFILEJSON& result, XDWORD timeout)
* @brief      command  do
* @ingroup    DATAIO
* 
* @param[in]  command_type : Command type value.
* @param[in]  result : Output result.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XDWORD command_type, XFILEJSON& result, XDWORD timeout)
{
  COMMAND_DO_WITHOUTPARAMS(command_type, result, timeout)
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XDWORD command_type, XBUFFER* params, XBUFFER& result, XDWORD timeout)
* @brief      command  do
* @ingroup    DATAIO
* 
* @param[in]  command_type : Command type value.
* @param[in]  params : Params pointer to use.
* @param[in]  result : Output result.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XDWORD command_type, XBUFFER* params, XBUFFER& result, XDWORD timeout)
{
  COMMAND_DO(command_type, params, result, timeout)
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XDWORD command_type, XSTRING* params, XBUFFER& result, XDWORD timeout)
* @brief      command  do
* @ingroup    DATAIO
* 
* @param[in]  command_type : Command type value.
* @param[in]  params : Params pointer to use.
* @param[in]  result : Output result.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XDWORD command_type, XSTRING* params, XBUFFER& result, XDWORD timeout)
{
  COMMAND_DO(command_type, params, result, timeout)
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XDWORD command_type, XFILEJSON* params, XBUFFER& result, XDWORD timeout)
* @brief      command  do
* @ingroup    DATAIO
* 
* @param[in]  command_type : Command type value.
* @param[in]  params : Params pointer to use.
* @param[in]  result : Output result.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XDWORD command_type, XFILEJSON* params, XBUFFER& result, XDWORD timeout)
{
  COMMAND_DO(command_type, params, result, timeout)
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XDWORD command_type, XBUFFER* params, XSTRING& result, XDWORD timeout)
* @brief      command  do
* @ingroup    DATAIO
* 
* @param[in]  command_type : Command type value.
* @param[in]  params : Params pointer to use.
* @param[in]  result : Output result.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XDWORD command_type, XBUFFER* params, XSTRING& result, XDWORD timeout)
{
  COMMAND_DO(command_type, params, result, timeout)
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XDWORD command_type, XSTRING* params, XSTRING& result, XDWORD timeout)
* @brief      command  do
* @ingroup    DATAIO
* 
* @param[in]  command_type : Command type value.
* @param[in]  params : Params pointer to use.
* @param[in]  result : Output result.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XDWORD command_type, XSTRING* params, XSTRING& result, XDWORD timeout)
{
  COMMAND_DO(command_type, params, result, timeout)
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XDWORD command_type, XFILEJSON* params, XSTRING& result, XDWORD timeout)
* @brief      command  do
* @ingroup    DATAIO
* 
* @param[in]  command_type : Command type value.
* @param[in]  params : Params pointer to use.
* @param[in]  result : Output result.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XDWORD command_type, XFILEJSON* params, XSTRING& result, XDWORD timeout)
{
  COMMAND_DO(command_type, params, result, timeout)
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XDWORD command_type, XBUFFER* params, XFILEJSON& result, XDWORD timeout)
* @brief      command  do
* @ingroup    DATAIO
* 
* @param[in]  command_type : Command type value.
* @param[in]  params : Params pointer to use.
* @param[in]  result : Output result.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XDWORD command_type, XBUFFER* params, XFILEJSON& result, XDWORD timeout)
{
  COMMAND_DO(command_type, params, result, timeout)
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XDWORD command_type, XSTRING* params, XFILEJSON& result, XDWORD timeout)
* @brief      command  do
* @ingroup    DATAIO
* 
* @param[in]  command_type : Command type value.
* @param[in]  params : Params pointer to use.
* @param[in]  result : Output result.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XDWORD command_type, XSTRING* params, XFILEJSON& result, XDWORD timeout)
{
  COMMAND_DO(command_type, params, result, timeout)
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XDWORD command_type, XFILEJSON* params, XFILEJSON& result, XDWORD timeout)
* @brief      command  do
* @ingroup    DATAIO
* 
* @param[in]  command_type : Command type value.
* @param[in]  params : Params pointer to use.
* @param[in]  result : Output result.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XDWORD command_type, XFILEJSON* params, XFILEJSON& result, XDWORD timeout)
{
  COMMAND_DO(command_type, params, result, timeout)
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XUUID* ID_message, XDWORD command_type)
* @brief      command  do
* @ingroup    DATAIO
* 
* @param[in]  ID_message : ID message pointer to use.
* @param[in]  command_type : Command type value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XUUID* ID_message, XDWORD command_type)
{
  XSTRING commandstr;
  bool    status;
  
  if(!protocol)
    {
      return false;
    }

  DIOCOREPROTOCOL_COMMAND* coreprotocol_command = protocol->Commands_GetCoreProtocol(command_type);
  if(!coreprotocol_command)
    {
      return false;  
    }

  if(ID_message->IsEmpty())
    {
      if(!IsServer())
        {
          if(coreprotocol_command->GetBidirectionalityMode() == DIOCOREPROTOCOL_BIDIRECTIONALITYMODE_TOCLIENT)
            {
              return false;
            }
        }
       else
        {
          if(coreprotocol_command->GetBidirectionalityMode() == DIOCOREPROTOCOL_BIDIRECTIONALITYMODE_TOSERVER)
            {
              return false;
            }
        }
    }

  status = SendMsg(ID_message, DIOCOREPROTOCOL_HEADER_OPERATION_COMMAND, coreprotocol_command->GetTypeString()->Get());
 
  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XUUID* ID_message, XDWORD command_type, XBUFFER* params)
* @brief      command  do
* @ingroup    DATAIO
* 
* @param[in]  ID_message : ID message pointer to use.
* @param[in]  command_type : Command type value.
* @param[in]  params : Params pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XUUID* ID_message, XDWORD command_type, XBUFFER* params)
{
  XSTRING commandstr;
  bool    status;
  
  if(!protocol)
    {
      return false;
    }
 
  DIOCOREPROTOCOL_COMMAND* coreprotocol_command = protocol->Commands_GetCoreProtocol(command_type);
  if(!coreprotocol_command)
    {
      return false;  
    }

  if(ID_message->IsEmpty())
    {
      if(!IsServer())
        {
          if(coreprotocol_command->GetBidirectionalityMode() == DIOCOREPROTOCOL_BIDIRECTIONALITYMODE_TOCLIENT)
            {
              return false;
            }
        }
       else
        {
          if(coreprotocol_command->GetBidirectionalityMode() == DIOCOREPROTOCOL_BIDIRECTIONALITYMODE_TOSERVER)
            {
              return false;
            }
        }
    }

  status = SendMsg(ID_message, DIOCOREPROTOCOL_HEADER_OPERATION_COMMAND, coreprotocol_command->GetTypeString()->Get(), params);
 
  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XUUID* ID_message, XDWORD command_type, XSTRING* params)
* @brief      command  do
* @ingroup    DATAIO
* 
* @param[in]  ID_message : ID message pointer to use.
* @param[in]  command_type : Command type value.
* @param[in]  params : Params pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XUUID* ID_message, XDWORD command_type, XSTRING* params)
{
  XSTRING commandstr;
  bool    status;
  
  if(!protocol)
    {
      return false;
    }

  DIOCOREPROTOCOL_COMMAND* coreprotocol_command = protocol->Commands_GetCoreProtocol(command_type);
  if(!coreprotocol_command)
    {
      return false;  
    }

  if(ID_message->IsEmpty())
    {
      if(!IsServer())
        {
          if(coreprotocol_command->GetBidirectionalityMode() == DIOCOREPROTOCOL_BIDIRECTIONALITYMODE_TOCLIENT)
            {
              return false;
            }
        }
       else
        {
          if(coreprotocol_command->GetBidirectionalityMode() == DIOCOREPROTOCOL_BIDIRECTIONALITYMODE_TOSERVER)
            {
              return false;
            }
        }
    }

  status = SendMsg(ID_message, DIOCOREPROTOCOL_HEADER_OPERATION_COMMAND, coreprotocol_command->GetTypeString()->Get(), params);

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XUUID* ID_message, XDWORD command_type, XFILEJSON* params)
* @brief      command  do
* @ingroup    DATAIO
* 
* @param[in]  ID_message : ID message pointer to use.
* @param[in]  command_type : Command type value.
* @param[in]  params : Params pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Command_Do(XUUID* ID_message, XDWORD command_type, XFILEJSON* params)
{
  XSTRING commandstr;
  bool    status;
  
  if(!protocol)
    {
      return false;
    }

  DIOCOREPROTOCOL_COMMAND* coreprotocol_command = protocol->Commands_GetCoreProtocol(command_type);
  if(!coreprotocol_command)
    {
      return false;  
    }

  if(ID_message->IsEmpty())
    {
      if(!IsServer())
        {
          if(coreprotocol_command->GetBidirectionalityMode() == DIOCOREPROTOCOL_BIDIRECTIONALITYMODE_TOCLIENT)
            {
              return false;
            }
        }
       else
        {
          if(coreprotocol_command->GetBidirectionalityMode() == DIOCOREPROTOCOL_BIDIRECTIONALITYMODE_TOSERVER)
            {
              return false;
            }
        }
    }

  status = SendMsg(ID_message, DIOCOREPROTOCOL_HEADER_OPERATION_COMMAND, coreprotocol_command->GetTypeString()->Get(), params);

  return status; 
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::UpdateClass_Do(XCHAR* classname, XSERIALIZABLE* classserializable, XDWORD timeout)
* @brief      update class  do
* @ingroup    DATAIO
* 
* @param[in]  classname : Classname pointer to use.
* @param[in]  classserializable : Classserializable pointer to use.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::UpdateClass_Do(XCHAR* classname, XSERIALIZABLE* classserializable, XDWORD timeout)
{
  XBUFFER classcontent;
  XDWORD  maxattempts = Channel_ResolveMaxAttempts();
  bool    status      = false;

  if(!classserializable)
    {
      return false;
    }

  if(!DIOCOREPROTOCOL_SERIALIZATION::SerializeToBuffer(GetWireFormat(), classserializable, classcontent))
    {
      return false;
    }

  timeout = Channel_ResolveRpcTimeout(timeout);

  Channel_BeginLongOperation();

  for(XDWORD attempt = 0; attempt < maxattempts; attempt++)
    {
      XUUID                              ID_message;
      XBUFFER                            resultcontent;
      DIOCOREPROTOCOL_UPDATECLASSCONFIRM confirm;

      if(attempt > 0)
        {
          Channel_ArmRequestResend();
          XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, NL("[DIO Core Protocol] UpdateClass retry %u/%u"), attempt + 1, maxattempts);
        }

      ID_message.Empty();

      if(!UpdateClass_Do(&ID_message, classname, &classcontent))
        {
          break;
        }

      status = GetResult(&ID_message, resultcontent, timeout);
      if(status)
        {
          status = DIOCOREPROTOCOL_SERIALIZATION::DeserializeFromBuffer(GetWireFormat(), &confirm, resultcontent);
          if(status)
            {
              status = confirm.GetStatus();
            }
        }

      if(status)
        {
          break;
        }

      HalfDuplex_CompleteRequest(&ID_message);
    }

  Channel_EndLongOperation();

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::UpdateClass_DoAsk(XCHAR* classname, XSERIALIZABLE* classserializable, XDWORD timeout)
* @brief      update class  do ask
* @ingroup    DATAIO
* 
* @param[in]  classname : Classname pointer to use.
* @param[in]  classserializable : Classserializable pointer to use.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::UpdateClass_DoAsk(XCHAR* classname, XSERIALIZABLE* classserializable, XDWORD timeout)
{
  XDWORD maxattempts = Channel_ResolveMaxAttempts();
  bool   status      = false;

  if(!classserializable)
    {
      return false;
    }

  timeout = Channel_ResolveRpcTimeout(timeout);

  Channel_BeginLongOperation();

  for(XDWORD attempt = 0; attempt < maxattempts; attempt++)
    {
      XUUID   ID_message;
      XBUFFER resultcontent;

      if(attempt > 0)
        {
          Channel_ArmRequestResend();
          XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, NL("[DIO Core Protocol] UpdateClass_Ask retry %u/%u"), attempt + 1, maxattempts);
        }

      ID_message.Empty();

      if(!UpdateClass_DoAsk(&ID_message, classname))
        {
          break;
        }

      status = GetResult(&ID_message, resultcontent, timeout);
      if(status)
        {
          status = DIOCOREPROTOCOL_SERIALIZATION::DeserializeFromBuffer(GetWireFormat(), classserializable, resultcontent);
        }

      if(status)
        {
          break;
        }

      HalfDuplex_CompleteRequest(&ID_message);
    }

  Channel_EndLongOperation();

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::UpdateClass_Do(XUUID* ID_message, XCHAR* classname, XFILEJSON* classcontent)
* @brief      update class  do
* @ingroup    DATAIO
* 
* @param[in]  ID_message : ID message pointer to use.
* @param[in]  classname : Classname pointer to use.
* @param[in]  classcontent : Classcontent pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::UpdateClass_Do(XUUID* ID_message, XCHAR* classname, XFILEJSON* classcontent)
{
  bool status = false;
  
  if(!protocol)
    {
      return false;
    }

  if(protocol->GetProtocolCFG())
    {
      if(protocol->GetProtocolCFG()->GetIsServer())
        {
          //return false;
        }
    }
  
  status = SendMsg(ID_message, DIOCOREPROTOCOL_HEADER_OPERATION_UPDATECLASS, classname, classcontent);

  return status; 
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_CONNECTION::UpdateClass_Do(XUUID* ID_message, XCHAR* classname, XBUFFER* classcontent)
* @brief      update class do
* @ingroup    DATAIO
*
* @param[in]  ID_message : ID message pointer to use.
* @param[in]  classname : Classname pointer to use.
* @param[in]  classcontent : Classcontent pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::UpdateClass_Do(XUUID* ID_message, XCHAR* classname, XBUFFER* classcontent)
{
  if(!protocol)
    {
      return false;
    }

  return SendMsg(ID_message, DIOCOREPROTOCOL_HEADER_OPERATION_UPDATECLASS, classname, classcontent);
}


#ifdef DIO_COREPROTOCOL_FILETRANSFER_ACTIVE
/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::File_Send(XCHAR* origin, XCHAR* destination, XDWORD timeout)
* @brief      File send
* @ingroup    DATAIO
* 
* @param[in]  origin : Origin local path.
* @param[in]  destination : Destination remote path.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::File_Send(XCHAR* origin, XCHAR* destination, XDWORD timeout)
{
  DIOCOREPROTOCOL_FILETRANSFER        transfer;
  DIOCOREPROTOCOL_FILETRANSFERCONFIRM confirm;
  XBUFFER                             envelope;
  XBUFFER                             resultcontent;
  XUUID                               ID_message;
  XDWORD                              crc32   = 0;
  XDWORD                              maxsize = DIOCOREPROTOCOL_CFG_DEFAULT_MAXFILESIZE;
  bool                                status  = false;

  if(!origin || !destination)
    {
      return false;
    }

  if(protocol && protocol->GetProtocolCFG())
    {
      maxsize = protocol->GetProtocolCFG()->GetMaxFileSize();
    }

  if(!DIOCOREPROTOCOL_FILETRANSFER::ReadFileToBuffer(origin, (*transfer.GetFileData())))
    {
      return false;
    }

  if(transfer.GetFileData()->GetSize() > maxsize)
    {
      return false;
    }

  transfer.GetOrigin()->Set(origin);
  transfer.GetDestination()->Set(destination);
  transfer.SetFileSize(transfer.GetFileData()->GetSize());

  if(!DIOCOREPROTOCOL_FILETRANSFER::CalculeCRC32((*transfer.GetFileData()), crc32))
    {
      return false;
    }

  transfer.SetCRC32(crc32);

  if(!transfer.SerializeEnvelope(envelope))
    {
      return false;
    }

  timeout = FileTransfer_ResolveTimeout(envelope.GetSize(), timeout);

  XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, NL("[DIO Core Protocol] File_Send waiting up to %u s (HALF/LoRa may take minutes)"), timeout);

  // Hold operation_mutex so TimeSync/HB/UpdateClass cannot TX on HALF during File_*.
  // Console callers run this on a worker so the UI stays responsive.
  if(!Mutex_Activate(operation_mutex, true))
    {
      XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[DIO Core Protocol] File_Send aborted: operation busy"));
      return false;
    }

  Channel_BeginLongOperation();

  {
    XDWORD maxattempts = Channel_ResolveMaxAttempts();

    for(XDWORD attempt = 0; attempt < maxattempts; attempt++)
      {
        if(!Status_IsOperational())
          {
            status = false;
            break;
          }

        if(attempt > 0)
          {
            Channel_ArmRequestResend();
            Channel_ClearChunkAssemblies();
            XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, NL("[DIO Core Protocol] File_Send retry %u/%u"), attempt + 1, maxattempts);
          }

        ID_message.Empty();
        resultcontent.Empty();

        if(!SendMsg(&ID_message, DIOCOREPROTOCOL_HEADER_OPERATION_FILESEND, destination, &envelope))
          {
            HalfDuplex_CompleteRequest(&ID_message);
            continue;
          }

        status = GetResult(&ID_message, resultcontent, timeout);
        if(status)
          {
            status = DIOCOREPROTOCOL_SERIALIZATION::DeserializeFromBuffer(GetWireFormat(), &confirm, resultcontent);
            if(status)
              {
                status = confirm.GetStatus();
              }
          }

        if(status)
          {
            break;
          }

        XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[DIO Core Protocol] File_Send attempt %u/%u failed"), attempt + 1, maxattempts);
        HalfDuplex_CompleteRequest(&ID_message);
      }
  }

  Channel_EndLongOperation();
  Mutex_Activate(operation_mutex, false);

  if(!status)
    {
      XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[DIO Core Protocol] File_Send aborted after retries"));
    }

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::File_Ask(XCHAR* origin, XCHAR* destination, XDWORD timeout)
* @brief      File ask
* @ingroup    DATAIO
* 
* @param[in]  origin : Origin remote path.
* @param[in]  destination : Destination local path.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::File_Ask(XCHAR* origin, XCHAR* destination, XDWORD timeout)
{
  DIOCOREPROTOCOL_FILETRANSFER        request;
  DIOCOREPROTOCOL_FILETRANSFER        response;
  DIOCOREPROTOCOL_FILETRANSFERCONFIRM confirm;
  XBUFFER                             envelope;
  XBUFFER                             resultcontent;
  XBUFFER                             resultcopy;
  XUUID                               ID_message;
  XDWORD                              crc32   = 0;
  XDWORD                              maxsize = DIOCOREPROTOCOL_CFG_DEFAULT_MAXFILESIZE;
  bool                                status  = false;

  if(!origin || !destination)
    {
      return false;
    }

  if(protocol && protocol->GetProtocolCFG())
    {
      maxsize = protocol->GetProtocolCFG()->GetMaxFileSize();
    }

  request.GetOrigin()->Set(origin);
  request.GetDestination()->Set(destination);
  request.SetFileSize(0);
  request.SetCRC32(0);

  if(!request.SerializeEnvelope(envelope))
    {
      return false;
    }

  // Response size is unknown; budget HALF wait for up to 32 KiB of chunked payload.
  {
    XDWORD hint = maxsize;

    if(hint > (32u * 1024u))
      {
        hint = 32u * 1024u;
      }

    timeout = FileTransfer_ResolveTimeout(hint, timeout);
  }

  XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, NL("[DIO Core Protocol] File_Ask waiting up to %u s (HALF/LoRa may take minutes)"), timeout);

  // Serialize against TimeSync/HB/UpdateClass on HALF (same lock as File_Send).
  if(!Mutex_Activate(operation_mutex, true))
    {
      XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[DIO Core Protocol] File_Ask aborted: operation busy"));
      return false;
    }

  Channel_BeginLongOperation();

  {
    XDWORD maxattempts = Channel_ResolveMaxAttempts();

    for(XDWORD attempt = 0; attempt < maxattempts; attempt++)
      {
        if(attempt > 0)
          {
            Channel_ArmRequestResend();
            Channel_ClearChunkAssemblies();
            XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, NL("[DIO Core Protocol] File_Ask retry %u/%u"), attempt + 1, maxattempts);
          }

        ID_message.Empty();
        resultcontent.Empty();
        resultcopy.Empty();
        status = false;

        if(!SendMsg(&ID_message, DIOCOREPROTOCOL_HEADER_OPERATION_FILEASK, origin, &envelope))
          {
            HalfDuplex_CompleteRequest(&ID_message);
            continue;
          }

        if(!GetResult(&ID_message, resultcontent, timeout))
          {
            XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[DIO Core Protocol] File_Ask attempt %u/%u failed (no result)"), attempt + 1, maxattempts);
            HalfDuplex_CompleteRequest(&ID_message);
            continue;
          }

        resultcopy.CopyFrom(resultcontent);

        if(response.DeserializeEnvelope(resultcontent))
          {
            if(response.GetFileData()->GetSize() > maxsize)
              {
                HalfDuplex_CompleteRequest(&ID_message);
                continue;
              }

            if(response.GetFileSize() && (response.GetFileSize() != response.GetFileData()->GetSize()))
              {
                HalfDuplex_CompleteRequest(&ID_message);
                continue;
              }

            if(!DIOCOREPROTOCOL_FILETRANSFER::CalculeCRC32((*response.GetFileData()), crc32))
              {
                HalfDuplex_CompleteRequest(&ID_message);
                continue;
              }

            if(crc32 != response.GetCRC32())
              {
                HalfDuplex_CompleteRequest(&ID_message);
                continue;
              }

            status = DIOCOREPROTOCOL_FILETRANSFER::WriteBufferToFile(destination, (*response.GetFileData()));
            if(status)
              {
                break;
              }

            HalfDuplex_CompleteRequest(&ID_message);
            continue;
          }

        // Peer sent a confirm/error envelope instead of file data — abort (no endless retry).
        if(DIOCOREPROTOCOL_SERIALIZATION::DeserializeFromBuffer(GetWireFormat(), &confirm, resultcopy))
          {
            XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[DIO Core Protocol] File_Ask aborted: peer returned error confirm"));
            status = false;
            break;
          }

        HalfDuplex_CompleteRequest(&ID_message);
      }
  }

  Channel_EndLongOperation();
  Mutex_Activate(operation_mutex, false);

  if(!status)
    {
      XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[DIO Core Protocol] File_Ask aborted after retries"));
    }

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::File_Send(XUUID* ID_message, XBUFFER* content)
* @brief      File send response
* @ingroup    DATAIO
* 
* @param[in]  ID_message : ID message pointer to use.
* @param[in]  content : Content pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::File_Send(XUUID* ID_message, XBUFFER* content)
{
  return SendMsg(ID_message, DIOCOREPROTOCOL_HEADER_OPERATION_FILESEND, NL(""), content);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::File_Ask(XUUID* ID_message, XBUFFER* content)
* @brief      File ask response
* @ingroup    DATAIO
* 
* @param[in]  ID_message : ID message pointer to use.
* @param[in]  content : Content pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::File_Ask(XUUID* ID_message, XBUFFER* content)
{
  return SendMsg(ID_message, DIOCOREPROTOCOL_HEADER_OPERATION_FILEASK, NL(""), content);
}
#endif /* DIO_COREPROTOCOL_FILETRANSFER_ACTIVE */


#ifdef DIO_COREPROTOCOL_MEDIAFRAME_ACTIVE
/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Frame_Send(DIOCOREPROTOCOL_MEDIAFRAME& frame)
* @brief      Queue or send one media frame (fire-and-forget, latest-wins when busy)
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Frame_Send(DIOCOREPROTOCOL_MEDIAFRAME& frame)
{
  XBUFFER envelope;
  XSTRING streamparam;

  if(!frame.SerializeEnvelope(envelope))
    {
      return false;
    }

  streamparam.Format(NL("%u"), frame.GetStreamID());
  return Frame_Send(&envelope, streamparam.Get());
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Frame_Send(XBUFFER* envelope, XCHAR* stream_param)
* @brief      Queue or send media envelope (fire-and-forget)
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Frame_Send(XBUFFER* envelope, XCHAR* stream_param)
{
  XUUID ID_message;

  if(!envelope || !Status_IsOperational())
    {
      return false;
    }

  // Control / file / half-duplex traffic has priority: stash latest frame only.
  if(Channel_IsBusyTraffic() || HalfDuplex_HasPendingRequest() || Channel_IsLongOperation())
    {
      mediaframe_pending_envelope.Delete();
      mediaframe_pending_envelope.Add((*envelope));
      mediaframe_pending_param.Empty();
      if(stream_param) mediaframe_pending_param = stream_param;
      mediaframe_pending = true;
      return true;
    }

  ID_message.Empty();
  if(!SendMsg(&ID_message, DIOCOREPROTOCOL_HEADER_OPERATION_FRAMESEND, stream_param ? stream_param : NL(""), envelope))
    {
      mediaframe_pending_envelope.Delete();
      mediaframe_pending_envelope.Add((*envelope));
      mediaframe_pending_param.Empty();
      if(stream_param) mediaframe_pending_param = stream_param;
      mediaframe_pending = true;
      return true;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Frame_FlushPending()
* @brief      Send stashed media frame when the channel is free
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Frame_FlushPending()
{
  XUUID ID_message;

  if(!mediaframe_pending)
    {
      return false;
    }

  if(!Status_IsOperational())
    {
      return false;
    }

  if(Channel_IsBusyTraffic() || HalfDuplex_HasPendingRequest() || Channel_IsLongOperation())
    {
      return false;
    }

  ID_message.Empty();
  if(!SendMsg(&ID_message, DIOCOREPROTOCOL_HEADER_OPERATION_FRAMESEND, mediaframe_pending_param.Get(), &mediaframe_pending_envelope))
    {
      return false;
    }

  mediaframe_pending = false;
  mediaframe_pending_envelope.Delete();
  mediaframe_pending_param.Empty();
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::GetLastMediaFrame(DIOCOREPROTOCOL_MEDIAFRAME& frame)
* @brief      Get last received media frame (any stream)
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::GetLastMediaFrame(DIOCOREPROTOCOL_MEDIAFRAME& frame)
{
  if(!mediaframe_last_valid)
    {
      return false;
    }

  return frame.CopyFrom(mediaframe_last);
}


bool DIOCOREPROTOCOL_CONNECTION::GetLastMediaFrameInfo(XDWORD& stream_id, XDWORD& width, XDWORD& height, XQWORD& sequence, XDWORD& payloadsize)
{
  if(!mediaframe_last_valid)
    {
      return false;
    }

  stream_id   = mediaframe_last.GetStreamID();
  width       = mediaframe_last.GetWidth();
  height      = mediaframe_last.GetHeight();
  sequence    = mediaframe_last.GetSequence();
  payloadsize = mediaframe_last.GetPayload() ? mediaframe_last.GetPayload()->GetSize() : 0;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::GetLastMediaFrame(XDWORD stream_id, DIOCOREPROTOCOL_MEDIAFRAME& frame)
* @brief      Get last received media frame for stream_id
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::GetLastMediaFrame(XDWORD stream_id, DIOCOREPROTOCOL_MEDIAFRAME& frame)
{
  if(!mediaframe_last_valid)
    {
      return false;
    }

  if(mediaframe_last.GetStreamID() != stream_id)
    {
      return false;
    }

  return frame.CopyFrom(mediaframe_last);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::MediaFrame_StoreLast(DIOCOREPROTOCOL_MEDIAFRAME& frame)
* @brief      Store last received media frame (drop-old per connection)
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::MediaFrame_StoreLast(DIOCOREPROTOCOL_MEDIAFRAME& frame)
{
  // Latest-wins: newer sequence for same stream replaces; different stream also replaces (v1 single slot).
  if(mediaframe_last_valid &&
     (mediaframe_last.GetStreamID() == frame.GetStreamID()) &&
     (frame.GetSequence() < mediaframe_last.GetSequence()))
    {
      return false;
    }

  mediaframe_last.MoveFrom(frame);
  mediaframe_last_valid = true;
  return true;
}
#endif /* DIO_COREPROTOCOL_MEDIAFRAME_ACTIVE */


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::UpdateClass_DoAsk(XUUID* ID_message, XCHAR* classname, XSTRING* classcontent)
* @brief      update class  do ask
* @ingroup    DATAIO
* 
* @param[in]  ID_message : ID message pointer to use.
* @param[in]  classname : Classname pointer to use.
* @param[in]  classcontent : Classcontent pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::UpdateClass_DoAsk(XUUID* ID_message, XCHAR* classname, XSTRING* classcontent)
{
  bool status = false;
  
  if(!protocol)
    {
      return false;
    }

  if(protocol->GetProtocolCFG())
    {
      if(!protocol->GetProtocolCFG()->GetIsServer())
        {
          //return false;
        }
    }
  
  status = SendMsg(ID_message, DIOCOREPROTOCOL_HEADER_OPERATION_ASKUPDATECLASS, classname, classcontent);

  return status; 
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::GetResult(XUUID* ID_message, XBUFFER& result, XDWORD timeout)
* @brief      get result
* @ingroup    DATAIO
* 
* @param[in]  ID_message : ID message pointer to use.
* @param[in]  result : Output result.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::GetResult(XUUID* ID_message, XBUFFER& result, XDWORD timeout)
{
  XTIMER* xtimer = GEN_XFACTORY.CreateTimer();
  if(!xtimer)
    {
      return false;
    }

  bool status  = false;

  Channel_ConsumeResultAbort();

  while(1)
    {
      // Handshake (Authenticated/Registered) must wait for responses too — not only READY+.
      if(!Status_IsSessionAlive())
        {
          break;
        }

      if(Messages_GetAll()->ConsumeResponse(ID_message, result))
        {
          status = true;
          break;
        }

      if(Channel_ConsumeResultAbort())
        {
          XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[DIO Core Protocol] GetResult aborted (RX desync / framing loss)"));
          break;
        }
      
      if(xtimer->GetMeasureSeconds() >= timeout)
        {
          break;
        }

      // Yield so UART read / HALF flush threads are not starved by this wait.
      GEN_XSLEEP.MilliSeconds(20);
    }
  
  GEN_XFACTORY.DeleteTimer(xtimer);

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::GetResult(XUUID* ID_message, XSTRING& result, XDWORD timeout)
* @brief      get result
* @ingroup    DATAIO
* 
* @param[in]  ID_message : ID message pointer to use.
* @param[in]  result : Output result.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::GetResult(XUUID* ID_message, XSTRING& result, XDWORD timeout)
{ 
  XTIMER* xtimer = GEN_XFACTORY.CreateTimer();
  if(!xtimer)
    {
      return false;
    }

  bool    status = false;
  XBUFFER raw;

  Channel_ConsumeResultAbort();

  while(1)
    {
      if(Messages_GetAll()->ConsumeResponse(ID_message, raw))
        {
          result.ConvertFromUTF8(raw);
          status = true;
          break;
        }

      if(Channel_ConsumeResultAbort())
        {
          break;
        }
      
      if(xtimer->GetMeasureSeconds() >= timeout)
        {
          break;
        }

      GEN_XSLEEP.MilliSeconds(20);
    }
  
  GEN_XFACTORY.DeleteTimer(xtimer);

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::GetResult(XUUID* ID_message, XFILEJSON& result, XDWORD timeout)
* @brief      get result
* @ingroup    DATAIO
* 
* @param[in]  ID_message : ID message pointer to use.
* @param[in]  result : Output result.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::GetResult(XUUID* ID_message, XFILEJSON& result, XDWORD timeout)
{
  XTIMER* xtimer = GEN_XFACTORY.CreateTimer();
  if(!xtimer)
    {
      return false;
    }

  bool    status = false;
  XBUFFER raw;

  Channel_ConsumeResultAbort();

  while(1)
    {
      if(Messages_GetAll()->ConsumeResponse(ID_message, raw))
        {
          result.AddBufferLines(XFILETXTFORMATCHAR_UTF8, raw);
          result.DecodeAllLines();
          status = true;
          break;
        }

      if(Channel_ConsumeResultAbort())
        {
          break;
        }
      
      if(xtimer->GetMeasureSeconds() >= timeout)
        {
          break;
        }

      GEN_XSLEEP.MilliSeconds(20);
    }
  
  GEN_XFACTORY.DeleteTimer(xtimer);

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Update()
* @brief      Update
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Update()
{
  #ifdef DIO_COREPROTOCOL_MEDIAFRAME_ACTIVE
  if(Status_IsOperational())
    {
      Frame_FlushPending();
    }
  #endif

  if(GetEvent() == DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_NONE)
    {
      switch(GetCurrentState())
        {
          case DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_NONE                  : break;

          case DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_CONNECTED             : break;

          case DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_AUTHENTICATION        : { DIOCOREPROTOCOL_HEADER header;
                                                                              XBUFFER              content;
                                                                              bool                 halfauth = false;

                                                                              if(!protocol)
                                                                                {
                                                                                  break;
                                                                                }

                                                                              if(protocol->GetProtocolCFG())
                                                                                {
                                                                                  halfauth = protocol->GetProtocolCFG()->Channel_IsHalf();
                                                                                }

                                                                              TIMEOUT_CHAGE_STATE(protocol, xtimeroutresponse)

                                                                              if(IsServer())
                                                                                {
                                                                                  // HALF/SERIAL: wait for client hello before first challenge (avoid TX into void).
                                                                                  if(halfauth && !handshake_auth_challenge_sended)
                                                                                    {
                                                                                      if(GetMsg(true, DIOCOREPROTOCOL_HEADER_OPERATION_AUTHENTICATE, DIOCOREPROTOCOL_AUTHENTICATION_HELLO_OPERATION_PARAM, header, content))
                                                                                        {
                                                                                          XUUID ID_message;

                                                                                          // Drain stacked hellos from retries so only one challenge follows.
                                                                                          while(GetMsg(true, DIOCOREPROTOCOL_HEADER_OPERATION_AUTHENTICATE, DIOCOREPROTOCOL_AUTHENTICATION_HELLO_OPERATION_PARAM, header, content))
                                                                                            {
                                                                                            }

                                                                                          if(authentication_challenge.GetSize() != DIOCOREPROTOCOL_AUTHENTICATION_CHALLENGE_SIZE)
                                                                                            {
                                                                                              XBUFFER challenge;

                                                                                              if(!GenerateAuthenticationChallenge(challenge) ||
                                                                                                 (challenge.GetSize() != DIOCOREPROTOCOL_AUTHENTICATION_CHALLENGE_SIZE))
                                                                                                {
                                                                                                  SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED);
                                                                                                  break;
                                                                                                }

                                                                                              authentication_challenge.Empty();
                                                                                              authentication_challenge.Add(challenge);
                                                                                            }

                                                                                          handshake_auth_challenge_sended = SendMsg(&ID_message, DIOCOREPROTOCOL_HEADER_OPERATION_AUTHENTICATE, DIOCOREPROTOCOL_AUTHENTICATION_CHALLENGE_OPERATION_PARAM, &authentication_challenge);
                                                                                          if(!handshake_auth_challenge_sended)
                                                                                            {
                                                                                              SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED);
                                                                                              break;
                                                                                            }

                                                                                          if(xtimeroutresponse)
                                                                                            {
                                                                                              xtimeroutresponse->Reset();
                                                                                            }
                                                                                        }

                                                                                      break;
                                                                                    }

                                                                                  if(!handshake_auth_challenge_sended)
                                                                                    {
                                                                                      break;
                                                                                    }

                                                                                  // Late/retried hello: client likely missed the challenge — resend the same one.
                                                                                  if(halfauth &&
                                                                                     GetMsg(true, DIOCOREPROTOCOL_HEADER_OPERATION_AUTHENTICATE, DIOCOREPROTOCOL_AUTHENTICATION_HELLO_OPERATION_PARAM, header, content))
                                                                                    {
                                                                                      XUUID ID_message;

                                                                                      while(GetMsg(true, DIOCOREPROTOCOL_HEADER_OPERATION_AUTHENTICATE, DIOCOREPROTOCOL_AUTHENTICATION_HELLO_OPERATION_PARAM, header, content))
                                                                                        {
                                                                                        }

                                                                                      if(!SendMsg(&ID_message, DIOCOREPROTOCOL_HEADER_OPERATION_AUTHENTICATE, DIOCOREPROTOCOL_AUTHENTICATION_CHALLENGE_OPERATION_PARAM, &authentication_challenge))
                                                                                        {
                                                                                          SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED);
                                                                                          break;
                                                                                        }

                                                                                      if(xtimeroutresponse)
                                                                                        {
                                                                                          xtimeroutresponse->Reset();
                                                                                        }
                                                                                    }

                                                                                  if(GetMsg(false, DIOCOREPROTOCOL_HEADER_OPERATION_AUTHENTICATE, DIOCOREPROTOCOL_AUTHENTICATION_RESPONSE_OPERATION_PARAM, header, content))
                                                                                    {
                                                                                      XBUFFER expected;

                                                                                      if((content.GetSize() != DIOCOREPROTOCOL_AUTHENTICATION_CHALLENGE_SIZE) ||
                                                                                         !GenerateAuthenticationResponse(authentication_challenge, expected) ||
                                                                                         (expected.GetSize() != DIOCOREPROTOCOL_AUTHENTICATION_CHALLENGE_SIZE))
                                                                                        {
                                                                                          SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED);
                                                                                          break;
                                                                                        }

                                                                                      XBYTE diff = 0;
                                                                                      for(XDWORD c=0; c<DIOCOREPROTOCOL_AUTHENTICATION_CHALLENGE_SIZE; c++)
                                                                                        {
                                                                                          diff |= (XBYTE)(content.Get()[c] ^ expected.Get()[c]);
                                                                                        }

                                                                                      if(diff)
                                                                                        {
                                                                                          SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED);
                                                                                          break;
                                                                                        }

                                                                                      authentication_response.Empty();
                                                                                      authentication_response.Add(content);
                                                                                      Status_Set(DIOCOREPROTOCOL_CONNECTION_STATUS_AUTHENTICATED);
                                                                                      ContinueAfterAuthentication();
                                                                                    }
                                                                                }
                                                                               else
                                                                                {
                                                                                  // Listen for challenge before any hello retry (HALF cannot RX while flooding TX).
                                                                                  if(!handshake_auth_response_sended &&
                                                                                     GetMsg(true, DIOCOREPROTOCOL_HEADER_OPERATION_AUTHENTICATE, DIOCOREPROTOCOL_AUTHENTICATION_CHALLENGE_OPERATION_PARAM, header, content))
                                                                                    {
                                                                                      if(content.GetSize() != DIOCOREPROTOCOL_AUTHENTICATION_CHALLENGE_SIZE)
                                                                                        {
                                                                                          SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED);
                                                                                          break;
                                                                                        }

                                                                                      authentication_challenge.Empty();
                                                                                      authentication_challenge.Add(content);

                                                                                      if(!GenerateAuthenticationResponse(authentication_challenge, authentication_response) ||
                                                                                         (authentication_response.GetSize() != DIOCOREPROTOCOL_AUTHENTICATION_CHALLENGE_SIZE))
                                                                                        {
                                                                                          SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED);
                                                                                          break;
                                                                                        }

                                                                                      XUUID ID_message;
                                                                                      ID_message.CopyFrom((*header.GetIDMessage()));

                                                                                      handshake_auth_response_sended = SendMsg(&ID_message, DIOCOREPROTOCOL_HEADER_OPERATION_AUTHENTICATE, DIOCOREPROTOCOL_AUTHENTICATION_RESPONSE_OPERATION_PARAM, &authentication_response);
                                                                                      if(handshake_auth_response_sended)
                                                                                        {
                                                                                          Status_Set(DIOCOREPROTOCOL_CONNECTION_STATUS_AUTHENTICATED);
                                                                                          ContinueAfterAuthentication();
                                                                                        }
                                                                                       else
                                                                                        {
                                                                                          SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED);
                                                                                        }
                                                                                    }
                                                                                   else if(halfauth && !handshake_auth_response_sended && pending_request_timer)
                                                                                    {
                                                                                      // Retry hello if challenge never arrives. Cap tightly so UART init
                                                                                      // is not stuck for busfree (30s) / 15s floors meant for slow LoRa RTT.
                                                                                      XDWORD helloretry = protocol->GetProtocolCFG()->Channel_GetTimeOutBusFree();

                                                                                      if(helloretry < 5)
                                                                                        {
                                                                                          helloretry = 5;
                                                                                        }
                                                                                      if(helloretry > 8)
                                                                                        {
                                                                                          helloretry = 8;
                                                                                        }

                                                                                      // If RX already has bytes, peer may be sending the challenge —
                                                                                      // do not TX another hello on top of it (HALF collision).
                                                                                      DIOSTREAM* diostream = protocol->GetDIOStream();
                                                                                      bool       rxpending = (diostream && diostream->GetInXBuffer() && diostream->GetInXBuffer()->GetSize());

                                                                                      if(!rxpending && (pending_request_timer->GetMeasureSeconds() >= helloretry))
                                                                                        {
                                                                                          XUUID ID_hello;

                                                                                          if(SendMsg(&ID_hello, DIOCOREPROTOCOL_HEADER_OPERATION_AUTHENTICATE, DIOCOREPROTOCOL_AUTHENTICATION_HELLO_OPERATION_PARAM))
                                                                                            {
                                                                                              handshake_auth_hello_sended = true;
                                                                                              pending_request_timer->Reset();
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                }
                                                                            }
                                                                            break;

          case DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_KEYEXCHANGE           : { DIOCOREPROTOCOL_HEADER header;
                                                                              XBUFFER              content;

                                                                              if(!protocol)
                                                                                {
                                                                                  break;
                                                                                }

                                                                              TIMEOUT_CHAGE_STATE(protocol, xtimeroutresponse)

                                                                              if(handshake_keyexchange_confirmed)
                                                                                {
                                                                                  break;
                                                                                }

                                                                              if(IsServer())
                                                                                {
                                                                                  if(!handshake_keyexchange_sended)
                                                                                    {
                                                                                      break;
                                                                                    }

                                                                                  if(!handshake_keyexchange_done &&
                                                                                     GetMsg(true, DIOCOREPROTOCOL_HEADER_OPERATION_KEYEXCHANGE, DIOCOREPROTOCOL_KEYEXCHANGE_CLIENT_OPERATION_PARAM, header, content))
                                                                                    {
                                                                                      if(!FastCipher_CompleteFromPeerKey(content))
                                                                                        {
                                                                                          SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED);
                                                                                          break;
                                                                                        }

                                                                                      // Plaintext confirm (KEYEXCHANGE is never AEAD-wrapped) so the client
                                                                                      // only starts ciphered traffic after the server has activated keys.
                                                                                      {
                                                                                        XUUID ID_confirm;

                                                                                        if(!SendMsg(&ID_confirm, DIOCOREPROTOCOL_HEADER_OPERATION_KEYEXCHANGE, DIOCOREPROTOCOL_KEYEXCHANGE_CONFIRM_OPERATION_PARAM))
                                                                                          {
                                                                                            SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED);
                                                                                            break;
                                                                                          }
                                                                                      }

                                                                                      handshake_keyexchange_confirmed = true;
                                                                                      ContinueAfterKeyExchange();
                                                                                    }
                                                                                }
                                                                               else
                                                                                {
                                                                                  if(!handshake_keyexchange_done &&
                                                                                     GetMsg(true, DIOCOREPROTOCOL_HEADER_OPERATION_KEYEXCHANGE, DIOCOREPROTOCOL_KEYEXCHANGE_SERVER_OPERATION_PARAM, header, content))
                                                                                    {
                                                                                      if(!handshake_keyexchange_sended)
                                                                                        {
                                                                                          if(!FastCipher_BeginKeyExchange())
                                                                                            {
                                                                                              SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED);
                                                                                              break;
                                                                                            }

                                                                                          handshake_keyexchange_sended = true;
                                                                                        }

                                                                                      if(!FastCipher_CompleteFromPeerKey(content))
                                                                                        {
                                                                                          SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED);
                                                                                          break;
                                                                                        }
                                                                                    }

                                                                                  if(handshake_keyexchange_done &&
                                                                                     GetMsg(true, DIOCOREPROTOCOL_HEADER_OPERATION_KEYEXCHANGE, DIOCOREPROTOCOL_KEYEXCHANGE_CONFIRM_OPERATION_PARAM, header, content))
                                                                                    {
                                                                                      handshake_keyexchange_confirmed = true;
                                                                                      ContinueAfterKeyExchange();
                                                                                    }
                                                                                }
                                                                            }
                                                                            break;

          case DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_REGISTRATION          : { DIOCOREPROTOCOL_HEADER                header;
                                                                              XBUFFER                               content;
                                                                              DIOCOREPROTOCOL_SERIALIZATIONFORMAT   format = GetWireFormat();

                                                                              if(!protocol)
                                                                                {
                                                                                  break;
                                                                                }

                                                                              TIMEOUT_CHAGE_STATE(protocol, xtimeroutresponse)

                                                                              if(!GetRegisterData())
                                                                                {
                                                                                  SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_READY);
                                                                                  break;
                                                                                }

                                                                              if(IsServer())
                                                                                {
                                                                                  if(!handshake_register_sended && GetMsg(true, DIOCOREPROTOCOL_HEADER_OPERATION_REGISTERDATA, DIOCOREPROTOCOL_REGISTRATIONDATA_SEND_OPERATION_PARAM, header, content))
                                                                                    {
                                                                                      if(header.GetProtocolID() && !header.GetProtocolID()->IsEmpty())
                                                                                        {
                                                                                          SetProtocolID(header.GetProtocolID()->Get());
                                                                                        }

                                                                                      // Server keeps the client RegisterData payload; InitializeData(true) is a no-op that returns false.
                                                                                      if(DIOCOREPROTOCOL_SERIALIZATION::DeserializeFromBuffer(format, GetRegisterData(), content))
                                                                                        {
                                                                                          XBUFFER response;

                                                                                          GetRegisterData()->GetIDConnection()->CopyFrom((*GetIDConnection()));

                                                                                          if(DIOCOREPROTOCOL_SERIALIZATION::SerializeToBuffer(format, GetRegisterData(), response))
                                                                                            {
                                                                                              handshake_register_sended = SendMsg(header.GetIDMessage(), DIOCOREPROTOCOL_HEADER_OPERATION_REGISTERDATA, DIOCOREPROTOCOL_REGISTRATIONDATA_RESPONSE_OPERATION_PARAM, &response);
                                                                                              if(handshake_register_sended)
                                                                                                {
                                                                                                  Status_Set(DIOCOREPROTOCOL_CONNECTION_STATUS_REGISTERED);
                                                                                                  SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_READY);
                                                                                                }
                                                                                            }
                                                                                        }
                                                                                       else
                                                                                        {
                                                                                          SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED);
                                                                                        }
                                                                                    }
                                                                                }
                                                                               else
                                                                                {
                                                                                  if(GetMsg(false, DIOCOREPROTOCOL_HEADER_OPERATION_REGISTERDATA, DIOCOREPROTOCOL_REGISTRATIONDATA_RESPONSE_OPERATION_PARAM, header, content))
                                                                                    {
                                                                                      DIOCOREPROTOCOL_SERIALIZATION::DeserializeFromBuffer(format, GetRegisterData(), content);
                                                                                      GetIDConnection()->CopyFrom((*GetRegisterData()->GetIDConnection()));
                                                                                      Status_Set(DIOCOREPROTOCOL_CONNECTION_STATUS_REGISTERED);
                                                                                      SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_READY);
                                                                                    }
                                                                                }
                                                                            }
                                                                            break;

          case DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_READY                 : break;

          case DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_ACTIVE                : break;

          case DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_INSTABILITY           : break;

          case DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_DISCONNECTED          : break;
        }
    }
   else
    {
      if(GetEvent() < DIOCOREPROTOCOL_CONNECTION_LASTEVENT)
        {
          CheckTransition();

          if(xtimeroutresponse)
            {
              xtimeroutresponse->Reset();
            }

          switch(GetCurrentState())
            {
              case DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_NONE                  : break;

              case DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_CONNECTED             : Status_Set(DIOCOREPROTOCOL_CONNECTION_STATUS_CONNECTED);
                                                                                {
                                                                                  DIOCOREPROTOCOL_AUTHENTICATIONMODE authmode = DIOCOREPROTOCOL_AUTHENTICATIONMODE_NONE;

                                                                                  if(protocol && protocol->GetProtocolCFG())
                                                                                    {
                                                                                      authmode = protocol->GetProtocolCFG()->GetAuthenticationMode();
                                                                                    }

                                                                                  if(authmode == DIOCOREPROTOCOL_AUTHENTICATIONMODE_MTLS)
                                                                                    {
                                                                                      if(IsServer())
                                                                                        {
                                                                                          DIOSTREAM* diostream = protocol?protocol->GetDIOStream():NULL;
                                                                                          if(!diostream || !diostream->GetConfig() || !diostream->GetConfig()->IsTLS() ||
                                                                                             !diostream->IsTLSClientAuthenticated())
                                                                                            {
                                                                                              SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED);
                                                                                              break;
                                                                                            }
                                                                                        }

                                                                                      Status_Set(DIOCOREPROTOCOL_CONNECTION_STATUS_AUTHENTICATED);
                                                                                      ContinueAfterAuthentication();
                                                                                      break;
                                                                                    }

                                                                                  if(authmode == DIOCOREPROTOCOL_AUTHENTICATIONMODE_CHALLENGE)
                                                                                    {
                                                                                      SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_AUTHENTICATION);
                                                                                      break;
                                                                                    }

                                                                                  ContinueAfterAuthentication();
                                                                                }
                                                                                break;

              case DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_AUTHENTICATION        : handshake_auth_hello_sended      = false;
                                                                                handshake_auth_challenge_sended = false;
                                                                                handshake_auth_response_sended  = false;
                                                                                authentication_challenge.Empty();
                                                                                authentication_response.Empty();

                                                                                {
                                                                                  bool halfauth = false;

                                                                                  if(protocol && protocol->GetProtocolCFG())
                                                                                    {
                                                                                      halfauth = protocol->GetProtocolCFG()->Channel_IsHalf();
                                                                                    }

                                                                                  if(IsServer())
                                                                                    {
                                                                                      XBUFFER challenge;

                                                                                      if(!GenerateAuthenticationChallenge(challenge) ||
                                                                                         (challenge.GetSize() != DIOCOREPROTOCOL_AUTHENTICATION_CHALLENGE_SIZE))
                                                                                        {
                                                                                          SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED);
                                                                                          break;
                                                                                        }

                                                                                      authentication_challenge.Empty();
                                                                                      authentication_challenge.Add(challenge);

                                                                                      // DUPLEX/TCP: server probes immediately. HALF/SERIAL: wait for client hello.
                                                                                      if(!halfauth)
                                                                                        {
                                                                                          XUUID ID_message;

                                                                                          handshake_auth_challenge_sended = SendMsg(&ID_message, DIOCOREPROTOCOL_HEADER_OPERATION_AUTHENTICATE, DIOCOREPROTOCOL_AUTHENTICATION_CHALLENGE_OPERATION_PARAM, &authentication_challenge);
                                                                                          if(!handshake_auth_challenge_sended)
                                                                                            {
                                                                                              SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED);
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                   else if(halfauth)
                                                                                    {
                                                                                      XUUID ID_hello;

                                                                                      // Client starts the SERIAL conversation so the server challenge is not lost.
                                                                                      handshake_auth_hello_sended = SendMsg(&ID_hello, DIOCOREPROTOCOL_HEADER_OPERATION_AUTHENTICATE, DIOCOREPROTOCOL_AUTHENTICATION_HELLO_OPERATION_PARAM);
                                                                                      if(!handshake_auth_hello_sended)
                                                                                        {
                                                                                          SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED);
                                                                                          break;
                                                                                        }

                                                                                      if(pending_request_timer)
                                                                                        {
                                                                                          pending_request_timer->Reset();
                                                                                        }
                                                                                    }
                                                                                }
                                                                                break;

              case DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_KEYEXCHANGE           : handshake_keyexchange_sended    = false;
                                                                                handshake_keyexchange_done      = false;
                                                                                handshake_keyexchange_confirmed = false;
                                                                                GEN_DELETE(fastcipher_curve);
                                                                                fastcipher_curve = NULL;

                                                                                if(protocol)
                                                                                  {
                                                                                    protocol->FastCipher_Clear();
                                                                                  }

                                                                                if(IsServer())
                                                                                  {
                                                                                    if(!FastCipher_BeginKeyExchange())
                                                                                      {
                                                                                        SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED);
                                                                                        break;
                                                                                      }

                                                                                    handshake_keyexchange_sended = true;
                                                                                  }
                                                                                break;

              case DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_REGISTRATION          : handshake_register_sended = false;

                                                                                if(!IsServer())
                                                                                  {
                                                                                    XUUID   ID_message;
                                                                                    XBUFFER content;

                                                                                    if(!GetRegisterData())
                                                                                      {
                                                                                        SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_READY);
                                                                                        break;
                                                                                      }

                                                                                    GetRegisterData()->InitializeData(IsServer());

                                                                                    if(DIOCOREPROTOCOL_SERIALIZATION::SerializeToBuffer(GetWireFormat(), GetRegisterData(), content))
                                                                                      {
                                                                                        if(!SendMsg(&ID_message, DIOCOREPROTOCOL_HEADER_OPERATION_REGISTERDATA, DIOCOREPROTOCOL_REGISTRATIONDATA_SEND_OPERATION_PARAM, &content))
                                                                                          {
                                                                                            SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED);
                                                                                            break;
                                                                                          }
                                                                                      }
                                                                                     else
                                                                                      {
                                                                                        SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED);
                                                                                        break;
                                                                                      }

                                                                                    // WaitToFlush above can burn most of the default 5s idle budget on HALF/LoRa.
                                                                                    if(xtimeroutresponse)
                                                                                      {
                                                                                        xtimeroutresponse->Reset();
                                                                                      }
                                                                                  }
                                                                                break;

              case DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_READY                 : Status_Set(DIOCOREPROTOCOL_CONNECTION_STATUS_READY);
                                                                                SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_ACTIVE);
                                                                                break;

              case DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_ACTIVE                : if(status == DIOCOREPROTOCOL_CONNECTION_STATUS_READY)
                                                                                  {
                                                                                    messages.DeleteAll();
                                                                                  }

                                                                                Status_Set(DIOCOREPROTOCOL_CONNECTION_STATUS_ACTIVE);
                                                                                break;

              case DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_INSTABILITY           : Status_Set(DIOCOREPROTOCOL_CONNECTION_STATUS_INSTABILITY);
                                                                                break;

              case DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_DISCONNECTED          : Status_Set(DIOCOREPROTOCOL_CONNECTION_STATUS_DISCONNECTED);

                                                                                messages.DeleteAll();
                                                                                pending_request_active = false;

                                                                                // Drop AEAD state before any farewell traffic so disconnect stays plaintext
                                                                                // and concurrent RX cannot Unprotect through freed cipher objects.
                                                                                GEN_DELETE(fastcipher_curve);
                                                                                fastcipher_curve = NULL;
                                                                                handshake_keyexchange_sended    = false;
                                                                                handshake_keyexchange_done      = false;
                                                                                handshake_keyexchange_confirmed = false;

                                                                                if(protocol)
                                                                                  {
                                                                                    protocol->FastCipher_Clear();
                                                                                  }

                                                                                if(GetCoreProtocol() && GetCoreProtocol()->GetDIOStream() &&
                                                                                   (GetCoreProtocol()->GetDIOStream()->GetStatus() != DIOSTREAMSTATUS_DISCONNECTED))
                                                                                  {
                                                                                    RemoteDisconnect();

                                                                                    DIOSTREAM* diostream = GetCoreProtocol()->GetDIOStream();
                                                                                    if(diostream && (diostream->GetStatus() != DIOSTREAMSTATUS_DISCONNECTED))
                                                                                      {
                                                                                        diostream->Disconnect();
                                                                                      }
                                                                                  }
                                                                                break;
            }
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCOREPROTOCOL_CONNECTION::GetHeartBetsCounter()
* @brief      Get heart bets counter
* @ingroup    DATAIO
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_CONNECTION::GetHeartBetsCounter()
{
  return heartbetscounter;
}

    
/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CONNECTION::SetHeartBetsCounter(XDWORD heartbetscounter)
* @brief      Set heart bets counter
* @ingroup    DATAIO
* 
* @param[in]  heartbetscounter : Heartbetscounter value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CONNECTION::SetHeartBetsCounter(XDWORD heartbetscounter)
{
  this->heartbetscounter = heartbetscounter;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::TimeSync_IsDue()
* @brief      Time sync is due
* @ingroup    DATAIO
* 
* @return     bool : true when client/viewer should run TimeSync_Do (initial at connect or interval).
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::TimeSync_IsDue()
{
  DIOCOREPROTOCOL_CFG* cfg = NULL;

  if(!protocol || IsServer())
    {
      return false;
    }

  cfg = protocol->GetProtocolCFG();
  if(!cfg || !cfg->GetTimeSyncEnable())
    {
      return false;
    }

  if(!timesync_done_initial)
    {
      return true;
    }

  if(!timesync_timer || !cfg->GetTimeSyncInterval())
    {
      return false;
    }

  return (timesync_timer->GetMeasureSeconds() >= cfg->GetTimeSyncInterval());
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::TimeSync_ApplyFromHeartbeat(XDATETIME* server_utc, XDWORD rtt_ms)
* @brief      Apply OS UTC clock from Heartbeat response datetime plus RTT/2
* @ingroup    DATAIO
* 
* @param[in]  server_utc : Server UTC datetime from response header.
* @param[in]  rtt_ms : Round-trip time in milliseconds.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::TimeSync_ApplyFromHeartbeat(XDATETIME* server_utc, XDWORD rtt_ms)
{
  XDATETIME* apply    = NULL;
  XSTRING    serverstr;
  XSTRING    applystr;
  XDWORD     half_ms  = 0;
  XDWORD     add_sec  = 0;
  int        ms       = 0;
  bool       status   = false;

  if(!server_utc)
    {
      XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[CoreProtocol] TimeSync aborted: missing server datetime_send"));
      return false;
    }

  // Must be a platform instance (e.g. XWINDOWSDATETIME): base XDATETIME::Write() always returns false.
  apply = GEN_XFACTORY.CreateDateTime();
  if(!apply)
    {
      XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[CoreProtocol] TimeSync aborted: CreateDateTime failed"));
      TimeSync_MarkDone();
      return false;
    }

  apply->CopyFrom(server_utc);
  apply->SetIsLocal(false);

  half_ms = rtt_ms / 2;
  add_sec = half_ms / 1000;
  ms      = apply->GetMilliSeconds() + (int)(half_ms % 1000);

  if(add_sec)
    {
      apply->AddSeconds(add_sec);
    }

  if(ms >= 1000)
    {
      apply->AddSeconds(1);
      ms -= 1000;
    }

  apply->SetMilliSeconds(ms);

  server_utc->SetIsLocal(false);
  server_utc->GetDateTimeToStringISO8601(XDATETIME_FORMAT_ISO8601_STANDARD | XDATETIME_FORMAT_TIMEWITHMILLISECONDS | XDATETIME_FORMAT_ISO8601_UTC, serverstr);
  apply->GetDateTimeToStringISO8601(XDATETIME_FORMAT_ISO8601_STANDARD | XDATETIME_FORMAT_TIMEWITHMILLISECONDS | XDATETIME_FORMAT_ISO8601_UTC, applystr);

  XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, NL("[CoreProtocol] TimeSync apply: server_utc=%s RTT=%u ms (RTT/2=%u ms) -> utc=%s"), serverstr.Get(), rtt_ms, half_ms, applystr.Get());

  status = apply->Write(false);
  GEN_XFACTORY.DeleteDateTime(apply);
  apply = NULL;

  if(!status)
    {
      // Platform Write (GEN XFactory datetime) needs elevated clock rights (Windows SE_SYSTEMTIME / Linux root).
      XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[CoreProtocol] TimeSync Write(UTC) failed (need clock privilege / elevation?)"));
      // Consume the due slot so ManagerHeartBet does not spam Heartbeats every tick.
      TimeSync_MarkDone();
      return false;
    }

  XTRACE_PRINTCOLOR(XTRACE_COLOR_GREEN, NL("[CoreProtocol] TimeSync Write(UTC) OK"));

  TimeSync_MarkDone();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CONNECTION::TimeSync_MarkDone()
* @brief      Mark time sync done
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CONNECTION::TimeSync_MarkDone()
{
  timesync_done_initial = true;

  if(timesync_timer)
    {
      timesync_timer->Reset();
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::TimeSync_Do(XDWORD timeout)
* @brief      Client/viewer UTC clock sync (own path; not tied to idle Heartbeat probes).
* @ingroup    DATAIO
*
* @param[in]  timeout : Timeout value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::TimeSync_Do(XDWORD timeout)
{
  XUUID   ID_message;
  XBUFFER result;
  XTIMER* rtttimer = NULL;
  bool    status   = false;

  if(!TimeSync_IsDue())
    {
      return false;
    }

  // HALF: wait for a free bus. DUPLEX proceeds (shares operation_mutex with UpdateClass).
  if(Channel_IsBusyTraffic())
    {
      bool half = protocol && protocol->GetProtocolCFG() && protocol->GetProtocolCFG()->Channel_IsHalf();
      if(half)
        {
          return false;
        }
    }

  {
    DIOCOREPROTOCOL_CFG* cfg = protocol ? protocol->GetProtocolCFG() : NULL;

    if(!timesync_done_initial)
      {
        XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, NL("[CoreProtocol] TimeSync due: initial at connection start (interval=%u s)"), cfg ? cfg->GetTimeSyncInterval() : 0);
      }
     else
      {
        XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, NL("[CoreProtocol] TimeSync due: elapsed=%u s interval=%u s"), timesync_timer ? (XDWORD)timesync_timer->GetMeasureSeconds() : 0, cfg ? cfg->GetTimeSyncInterval() : 0);
      }
  }

  rtttimer = GEN_XFACTORY.CreateTimer();

  // Wire vehicle remains HEARTBEAT (header datetime_send); ManagerTimeSync owns scheduling.
  if(Mutex_Activate(operation_mutex, true))
    {
      ID_message.Empty();

      if(Command_Do(&ID_message, DIOCOREPROTOCOL_COMMAND_TYPE_HEARTBEAT))
        {
          XDATETIME timesync_utc_copy;
          bool      timesync_utc_ok = false;
          XTIMER*   waittimer       = GEN_XFACTORY.CreateTimer();

          while(waittimer && (waittimer->GetMeasureSeconds() < (int)timeout))
            {
              int index = Messages_GetAll()->FindResponse(&ID_message);
              if(index != NOTFOUND)
                {
                  DIOCOREPROTOCOL_MESSAGE* message = Messages_GetAll()->GetAll()->GetElement(index);
                  if(message && message->GetHeader() && message->GetHeader()->GetDateTimeSend())
                    {
                      timesync_utc_copy.CopyFrom(message->GetHeader()->GetDateTimeSend());
                      timesync_utc_ok = true;
                    }
                  break;
                }

              if(Channel_ConsumeResultAbort())
                {
                  break;
                }

              GEN_XSLEEP.MilliSeconds(20);
            }

          if(waittimer)
            {
              GEN_XFACTORY.DeleteTimer(waittimer);
            }

          status = GetResult(&ID_message, result, timeout);
          if(status)
            {
              XDWORD rtt_ms = rtttimer ? (XDWORD)rtttimer->GetMeasureMilliSeconds() : 0;

              if(timesync_utc_ok)
                {
                  TimeSync_ApplyFromHeartbeat(&timesync_utc_copy, rtt_ms);
                }
               else
                {
                  XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[CoreProtocol] TimeSync aborted: response has no datetime_send (RTT=%u ms)"), rtt_ms);
                  TimeSync_MarkDone();
                }
            }
           else
            {
              // Do not MarkDone: bus/UpdateClass may still be settling — retry next tick.
              XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[CoreProtocol] TimeSync aborted: GetResult failed"));
            }
        }
       else
        {
          XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[CoreProtocol] TimeSync aborted: Command_Do failed"));
        }

      Mutex_Activate(operation_mutex, false);
    }

  if(rtttimer)
    {
      GEN_XFACTORY.DeleteTimer(rtttimer);
    }

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Heartbeat_Do(XBUFFER& result, XDWORD timeout)
* @brief      Heartbeat do (idle link probe only; clock sync is TimeSync_Do / ManagerTimeSync)
* @ingroup    DATAIO
* 
* @param[in]  result : Output result.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Heartbeat_Do(XBUFFER& result, XDWORD timeout)
{
  XUUID ID_message;
  bool  status = false;

  if(Channel_IsBusyTraffic())
    {
      return false;
    }

  // Heartbeats are excluded from the general message retry loop (half_maxretries).
  if(Mutex_Activate(operation_mutex, true))
    {
      ID_message.Empty();

      if(Command_Do(&ID_message, DIOCOREPROTOCOL_COMMAND_TYPE_HEARTBEAT))
        {
          status = GetResult(&ID_message, result, timeout);
        }

      Mutex_Activate(operation_mutex, false);
    }

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_REGISTERDATA* DIOCOREPROTOCOL_CONNECTION::GetRegisterData()
* @brief      Get register data
* @ingroup    DATAIO
* 
* @return     DIOCOREPROTOCOL_REGISTERDATA* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_REGISTERDATA* DIOCOREPROTOCOL_CONNECTION::GetRegisterData()
{
  return registerdata;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CONNECTION::SetRegisterData(DIOCOREPROTOCOL_REGISTERDATA* registerdata)
* @brief      Set register data
* @ingroup    DATAIO
* 
* @param[in]  registerdata : Registerdata pointer to use.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CONNECTION::SetRegisterData(DIOCOREPROTOCOL_REGISTERDATA* registerdata)
{
  this->registerdata = registerdata;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSTRING* DIOCOREPROTOCOL_CONNECTION::GetProtocolID()
* @brief      Get negotiated / local protocol id for this connection
* @ingroup    DATAIO
* 
* @return     XSTRING* : Pointer to the requested string; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOCOREPROTOCOL_CONNECTION::GetProtocolID()
{
  return &protocol_id;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::SetProtocolID(XCHAR* protocol_id)
* @brief      Set protocol id on the connection and on the attached core protocol when present
* @ingroup    DATAIO
* 
* @param[in]  protocol_id : Protocol id string. NULL clears the id.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::SetProtocolID(XCHAR* protocol_id)
{
  if(!protocol_id)
    {
      this->protocol_id.Empty();
    }
   else
    {
      this->protocol_id = protocol_id;
    }

  if(protocol)
    {
      protocol->SetProtocolID(protocol_id);
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::CompletedInitialUpdateClasses()
* @brief      completed initial update classes
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::CompletedInitialUpdateClasses()
{
  return completedinitialupdateclasses;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CONNECTION::SetCompletedInitialUpdateClasses(bool completedinitialupdateclasses)
* @brief      set completed initial update classes
* @ingroup    DATAIO
* 
* @param[in]  completedinitialupdateclasses : Completedinitialupdateclasses value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CONNECTION::SetCompletedInitialUpdateClasses(bool completedinitialupdateclasses)
{
  this->completedinitialupdateclasses = completedinitialupdateclasses; 
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Disconnect()
* @brief      disconnect
* @ingroup    DATAIO
* 
* @return     bool : true if the condition is met; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Disconnect()
{  
  if(!GetCoreProtocol())
    {
      return false;
    }

  if(!GetCoreProtocol()->GetDIOStream())
    {
      return false;
    }

  return GetCoreProtocol()->GetDIOStream()->Disconnect();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::RemoteDisconnect()
* @brief      remote disconnect
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::RemoteDisconnect()
{
  XUUID  ID_message;                                        
  bool   status      = false;
  
  status = Command_Do(&ID_message, DIOCOREPROTOCOL_COMMAND_TYPE_DISCONNECT);   
                     
  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XMUTEX* DIOCOREPROTOCOL_CONNECTION::GetOperationMutex()
* @brief      get operation mutex
* @ingroup    DATAIO
* 
* @return     XMUTEX* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XMUTEX* DIOCOREPROTOCOL_CONNECTION::GetOperationMutex()
{
  return operation_mutex;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XMUTEX* DIOCOREPROTOCOL_CONNECTION::GetInsideCommandMutex()
* @brief      get inside command mutex
* @ingroup    DATAIO
* 
* @return     XMUTEX* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XMUTEX* DIOCOREPROTOCOL_CONNECTION::GetInsideCommandMutex()
{
  return insidecommand_mutex;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Mutex_Activate(XMUTEX* mutex, bool activate)
* @brief      mutex  activate
* @ingroup    DATAIO
* 
* @param[in]  mutex : Mutex pointer to use.
* @param[in]  activate : Activate value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Mutex_Activate(XMUTEX* mutex, bool activate)
{
  if(!mutex)
    {
      return false;
    }

  if(!protocol)
    {
      return false;
    }

  if(!protocol->GetProtocolCFG())
    {
      return false;
    }

  /*
  if(!protocol->GetProtocolCFG()->BusMode_IsActive())
    {
      return true;
    }
  */

  bool status = false;

  if(activate)
    {
      status = mutex->Lock();
    }
   else
    {
      status = mutex->UnLock();
    }
    
  return true;  
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Mutex_IsActive(XMUTEX* mutex)
* @brief      mutex  is active
* @ingroup    DATAIO
* 
* @param[in]  mutex : Mutex pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Mutex_IsActive(XMUTEX* mutex)
{
   if(!mutex)
    {
      return false;
    }

  if(!protocol)
    {
      return false;
    }

  if(!protocol->GetProtocolCFG())
    {
      return false;
    }

  /*
  if(!protocol->GetProtocolCFG()->BusMode_IsActive())
    {
      return true;
    }
  */

  return mutex->IsLock();  
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::CreateIDConnection(XUUID& ID)
* @brief      Create ID connection
* @ingroup    DATAIO
* 
* @param[in]  ID : Identifier to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::CreateIDConnection(XUUID& ID)
{ 
  XSTRING     timestr; 
  XSTRING     origin; 
  XBUFFER     originbuffer; 
  HASHSHA2*   sha2        = NULL;
  XBUFFER*    result      = NULL;
  XDATETIME*  datetime    = NULL;

  datetime = GEN_XFACTORY.CreateDateTime();
  if(datetime)
    {
      datetime->Read();
      datetime->GetDateTimeToString(XDATETIME_FORMAT_STANDARD | XDATETIME_FORMAT_TIMEWITHMILLISECONDS, timestr);        

      GEN_XFACTORY.DeleteDateTime(datetime);
    }
  
  ID.Empty();
  
  origin.AddFormat(NL(" %s"), this);
  origin.AddFormat(NL(" %s"), timestr.Get());

  origin.ConvertToUTF8(originbuffer);
    
  sha2 = GEN_NEW HASHSHA2(HASHSHA2TYPE_256);
  if(!sha2)
    {
      return false;
    }

  sha2->Do(originbuffer);
  result = sha2->GetResult();

  if(!result)
    {
      return false;
    }

  if(!result->GetSize())
    {
      return false;
    }

  XDWORD data1 = 0; 
  XWORD  data2 = 0;
  XWORD  data3 = 0;
  XBYTE  data4 = 0;
  XBYTE  data5 = 0; 
  XBYTE* data6 = &result->Get()[12];

  result->Get((XDWORD&)data1);  
  result->Get((XWORD&)data2);  
  result->Get((XWORD&)data3);  
  result->Get((XBYTE&)data4);  
  result->Get((XBYTE&)data5);  

  ID.Set(data1, data2, data3, data4, data5, data6);

  ID.GetToString(origin);

  GEN_DELETE sha2;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::SendMsg(XUUID* ID_message, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param)
* @brief      Send msg
* @ingroup    DATAIO
* 
* @param[in]  ID_message : ID message pointer to use.
* @param[in]  operation : Operation value.
* @param[in]  operation_param : Operation param pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::SendMsg(XUUID* ID_message, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param)
{
  DIOCOREPROTOCOL_HEADER* header          = NULL;
  XBUFFER                 contentresult;
  bool                    IDmsgempty      = false;
  bool                    as_request      = false;
  bool                    status          = false;

  if(!protocol)
    {
      return false;  
    }  
   
  if(ID_message)
    {    
      if(ID_message->IsEmpty())
        {
          IDmsgempty = true;
        }
    }
   else
    {
      return false;
    }

  if(!BeginSendApplicationRequest(ID_message, operation, IDmsgempty, as_request))
    {
      return false;
    }

  header = protocol->CreateHeader(ID_message, operation, operation_param);
  if(!header)
    {      
      return false;
    }

  if(as_request)
    {
      header->SetMessageType(DIOCOREPROTOCOL_HEADER_MESSAGETYPE_REQUEST);
    }

  XDWORD sendsize = protocol->SendMsg(header, contentresult);
  if(sendsize)
    {
      DIOCOREPROTOCOL_MESSAGE* message = GEN_NEW DIOCOREPROTOCOL_MESSAGE();
      if(message)
        {
          message->SetAcquisitionType(DIOCOREPROTOCOL_MESSAGE_TYPE_ACQUISITION_WRITE);
          message->GetHeader()->CopyFrom(header);
          message->GetContent()->CopyFrom(contentresult);  
          message->SetSizeAllMessage(sendsize);

          DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT xevent(this, DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_WRITEMSG);
          xevent.SetConnection(this);
          xevent.SetActualStatus(Status_Get());                      
          xevent.SetNextStatus(DIOCOREPROTOCOL_CONNECTION_STATUS_NONE);
          xevent.SetMsg(message);

          PostEvent(&xevent);

          if(as_request)
            {  
              message->SetIsConsumed(true);             
              status = Messages_GetAll()->AddRequest(message);
            }
           else
            {
              status = Messages_GetAll()->AddResponse(message);
            }       

          if(!status)
            {
              GEN_DELETE message;
            }  
        }                                                                                                                                                       
    }

  GEN_DELETE header;
           
  return (sendsize != 0);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::SendMsg(XUUID* ID_message, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param, XBUFFER* content)
* @brief      Send msg
* @ingroup    DATAIO
* 
* @param[in]  ID_message : ID message pointer to use.
* @param[in]  operation : Operation value.
* @param[in]  operation_param : Operation param pointer to use.
* @param[in]  content : Content pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::SendMsg(XUUID* ID_message, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param, XBUFFER* content)
{
  DIOCOREPROTOCOL_HEADER* header          = NULL;
  XBUFFER                 contentresult;
  bool                    IDmsgempty      = false;
  bool                    as_request      = false;
  bool                    status          = false;

  if(!protocol)
    {
      return false;  
    }  
   
  if(ID_message)
    {    
      if(ID_message->IsEmpty())
        {
          IDmsgempty = true;
        }
    }
   else
    {
      return false;
    }

  if(!BeginSendApplicationRequest(ID_message, operation, IDmsgempty, as_request))
    {
      return false;
    }

  if(content && (content->GetSize() > GetContentMaxChunkSize(operation)))
    {
      return SendContentChunked(ID_message, operation, operation_param, content, as_request);
    }

  header = protocol->CreateHeader(ID_message, operation, operation_param, content, &contentresult);
  if(!header)
    {      
      return false;
    }

  if(as_request)
    {
      header->SetMessageType(DIOCOREPROTOCOL_HEADER_MESSAGETYPE_REQUEST);
    }

  XBUFFER* wirecontent = DIOCOREPROTOCOL_CONNECTION::DIOCOREPROTOCOL_WireContent(content, contentresult);
  if(!wirecontent)
    {
      GEN_DELETE header;
      return false;
    }

  XDWORD sendsize = protocol->SendMsg(header, (*wirecontent));
  if(sendsize)
    {
      DIOCOREPROTOCOL_MESSAGE* message = GEN_NEW DIOCOREPROTOCOL_MESSAGE();
      if(message)
        {
          message->SetAcquisitionType(DIOCOREPROTOCOL_MESSAGE_TYPE_ACQUISITION_WRITE);
          message->GetHeader()->CopyFrom(header);
          // FRAMESEND is fire-and-forget. Keeping a second copy of the frame
          // in the write log only adds a full payload copy after the socket queue.
          #ifdef DIO_COREPROTOCOL_MEDIAFRAME_ACTIVE
          if(operation != DIOCOREPROTOCOL_HEADER_OPERATION_FRAMESEND)
          #endif
            {
              message->GetContent()->CopyFrom((*wirecontent));
            }
          message->SetSizeAllMessage(sendsize);

          DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT xevent(this, DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_WRITEMSG);
          xevent.SetConnection(this);
          xevent.SetActualStatus(Status_Get());                      
          xevent.SetNextStatus(DIOCOREPROTOCOL_CONNECTION_STATUS_NONE);
          xevent.SetMsg(message);

          PostEvent(&xevent);

          if(as_request)
            {
              message->SetIsConsumed(true);
              status = Messages_GetAll()->AddRequest(message);
            }
           else
            {
              status = Messages_GetAll()->AddResponse(message);
            }       

          if(!status)           
            {
              GEN_DELETE message;
            }  
        }                                                                                                                                                       
    }

  GEN_DELETE header;
           
  return (sendsize != 0);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::SendMsg(XUUID* ID_message, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param, XSTRING* content)
* @brief      Send msg
* @ingroup    DATAIO
* 
* @param[in]  ID_message : ID message pointer to use.
* @param[in]  operation : Operation value.
* @param[in]  operation_param : Operation param pointer to use.
* @param[in]  content : Content pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::SendMsg(XUUID* ID_message, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param, XSTRING* content)
{
  DIOCOREPROTOCOL_HEADER* header          = NULL;
  XBUFFER                 contentresult;
  bool                    IDmsgempty      = false;
  bool                    as_request      = false;
  bool                    status          = false;

  if(!protocol)
    {
      return false;  
    } 
 
  if(ID_message)
    {    
      if(ID_message->IsEmpty())
        {
          IDmsgempty = true;
        }
    }
   else
    {
      return false;
    }
  
  if(!BeginSendApplicationRequest(ID_message, operation, IDmsgempty, as_request))
    {
      return false;
    }

  header = protocol->CreateHeader(ID_message, operation, operation_param, content, &contentresult);
  if(!header)
    {      
      return false;
    }

  if(as_request)
    {
      header->SetMessageType(DIOCOREPROTOCOL_HEADER_MESSAGETYPE_REQUEST);
    }
  
  XDWORD sendsize = protocol->SendMsg(header, contentresult);
  if(sendsize)
    {
      DIOCOREPROTOCOL_MESSAGE* message = GEN_NEW DIOCOREPROTOCOL_MESSAGE();
      if(message)
        {
          message->SetAcquisitionType(DIOCOREPROTOCOL_MESSAGE_TYPE_ACQUISITION_WRITE);
          message->GetHeader()->CopyFrom(header);
          message->GetContent()->CopyFrom(contentresult);  
          message->SetSizeAllMessage(sendsize); 

          DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT xevent(this, DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_WRITEMSG);
          xevent.SetConnection(this);
          xevent.SetActualStatus(Status_Get());                      
          xevent.SetNextStatus(DIOCOREPROTOCOL_CONNECTION_STATUS_NONE);
          xevent.SetMsg(message);

          PostEvent(&xevent);

          if(as_request)
            { 
              message->SetIsConsumed(true);             
              status = Messages_GetAll()->AddRequest(message);
            }
           else
            {
              status = Messages_GetAll()->AddResponse(message);
            }       

          if(!status)                       
            {
              GEN_DELETE message;
            }  
        }                                                                                                                                                 
    }

  GEN_DELETE header;
   
  return (sendsize != 0);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::SendMsg(XUUID* ID_message, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param, XFILEJSON* content)
* @brief      send msg
* @ingroup    DATAIO
* 
* @param[in]  ID_message : ID message pointer to use.
* @param[in]  operation : Operation value.
* @param[in]  operation_param : Operation param pointer to use.
* @param[in]  content : Content pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::SendMsg(XUUID* ID_message, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param, XFILEJSON* content)
{
  DIOCOREPROTOCOL_HEADER* header          = NULL;  
  XBUFFER                 contentresult;  
  bool                    IDmsgempty      = false;
  bool                    as_request      = false;
  bool                    status          = false;

  if(!protocol)
    {
      return false;  
    } 

  if(ID_message)
    {    
      if(ID_message->IsEmpty())
        {
          IDmsgempty = true;
        }
    }
   else
    {
      return false;
    }  

  if(!BeginSendApplicationRequest(ID_message, operation, IDmsgempty, as_request))
    {
      return false;
    }

  header = protocol->CreateHeader(ID_message, operation, operation_param, content, &contentresult);
  if(!header)
    {      
      return false;
    }

  if(as_request)
    {
      header->SetMessageType(DIOCOREPROTOCOL_HEADER_MESSAGETYPE_REQUEST);
    }

  XDWORD sendsize = protocol->SendMsg(header, contentresult);
  if(sendsize)
    {     
      DIOCOREPROTOCOL_MESSAGE* message = GEN_NEW DIOCOREPROTOCOL_MESSAGE();
      if(message)
        {
          message->SetAcquisitionType(DIOCOREPROTOCOL_MESSAGE_TYPE_ACQUISITION_WRITE);
          message->GetHeader()->CopyFrom(header);
          message->GetContent()->CopyFrom(contentresult);  
          message->SetSizeAllMessage(sendsize);
           
          DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT xevent(this, DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_WRITEMSG);
          xevent.SetConnection(this);
          xevent.SetActualStatus(Status_Get());                      
          xevent.SetNextStatus(DIOCOREPROTOCOL_CONNECTION_STATUS_NONE);
          xevent.SetMsg(message);

          PostEvent(&xevent);

          if(as_request)
            {
              message->SetIsConsumed(true);
              status = Messages_GetAll()->AddRequest(message);
            }
           else
            {
              status = Messages_GetAll()->AddResponse(message);
            }       

          if(!status)          
            {
              GEN_DELETE message;
            }  
        }                                                                                                                                                 
    }

  GEN_DELETE header;
               
  return (sendsize != 0);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::GetMsg(bool isrequest, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param, DIOCOREPROTOCOL_HEADER& header, XBUFFER& content)
* @brief      get msg
* @ingroup    DATAIO
* 
* @param[in]  isrequest : Isrequest value.
* @param[in]  operation : Operation value.
* @param[in]  operation_param : Operation param pointer to use.
* @param[in]  header : Header value.
* @param[in]  content : Content value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::GetMsg(bool isrequest, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param, DIOCOREPROTOCOL_HEADER& header, XBUFFER& content)
{
  if(!protocol)
    {
      return false;  
    }

  return Messages_GetAll()->ConsumeMessage(isrequest, operation, operation_param, header, content);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::GetMsg(bool isrequest, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param, DIOCOREPROTOCOL_HEADER& header, XSTRING& content)
* @brief      get msg
* @ingroup    DATAIO
* 
* @param[in]  isrequest : Isrequest value.
* @param[in]  operation : Operation value.
* @param[in]  operation_param : Operation param pointer to use.
* @param[in]  header : Header value.
* @param[in]  content : Content value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::GetMsg(bool isrequest, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param, DIOCOREPROTOCOL_HEADER& header, XSTRING& content)
{
  XBUFFER raw;

  if(!protocol)
    {
      return false;  
    }

  if(!Messages_GetAll()->ConsumeMessage(isrequest, operation, operation_param, header, raw))
    {
      return false;
    }

  content.ConvertFromUTF8(raw);
  return true;
}

 
/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::GetMsg(bool isrequest, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param, DIOCOREPROTOCOL_HEADER& header, XFILEJSON& content)
* @brief      get msg
* @ingroup    DATAIO
* 
* @param[in]  isrequest : Isrequest value.
* @param[in]  operation : Operation value.
* @param[in]  operation_param : Operation param pointer to use.
* @param[in]  header : Header value.
* @param[in]  content : Content value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::GetMsg(bool isrequest, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param, DIOCOREPROTOCOL_HEADER& header, XFILEJSON& content)
{
  XBUFFER raw;

  if(!protocol)
    {
      return false;  
    }

  if(!Messages_GetAll()->ConsumeMessage(isrequest, operation, operation_param, header, raw))
    {
      return false;
    }

  content.AddBufferLines(XFILETXTFORMATCHAR_UTF8, raw);
  content.DecodeAllLines();
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTION::IsApplicationRequest(bool idwasempty, DIOCOREPROTOCOL_HEADER_OPERATION operation)
* @brief      Is application request
* @ingroup    DATAIO
*
* @param[in]  idwasempty : True when the caller did not supply a message id.
* @param[in]  operation : Operation value.
*
* @return     bool : true when half-duplex applies to this send.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::IsApplicationRequest(bool idwasempty, DIOCOREPROTOCOL_HEADER_OPERATION operation)
{
  if(!idwasempty)
    {
      return false;
    }

  if((operation == DIOCOREPROTOCOL_HEADER_OPERATION_COMMAND)      ||
     (operation == DIOCOREPROTOCOL_HEADER_OPERATION_UPDATECLASS)  ||
     (operation == DIOCOREPROTOCOL_HEADER_OPERATION_ASKUPDATECLASS)
     #ifdef DIO_COREPROTOCOL_FILETRANSFER_ACTIVE
     || (operation == DIOCOREPROTOCOL_HEADER_OPERATION_FILESEND)
     || (operation == DIOCOREPROTOCOL_HEADER_OPERATION_FILEASK)
     #endif
    )
    {
      return true;
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_CONNECTION::PrepareApplicationRequest(XUUID* ID_message, DIOCOREPROTOCOL_HEADER_OPERATION operation, bool wasempty)
* @brief      Prepare application request
* @ingroup    DATAIO
*
* @param[in]  ID_message : ID message pointer to use.
* @param[in]  operation : Operation value.
* @param[in]  wasempty : True when the caller did not supply a message id.
*
* @return     bool : true if the send may continue; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::PrepareApplicationRequest(XUUID* ID_message, DIOCOREPROTOCOL_HEADER_OPERATION operation, bool wasempty)
{
  if(!IsApplicationRequest(wasempty, operation))
    {
      return true;
    }

  if(!ID_message)
    {
      return false;
    }

  if(ID_message->IsEmpty())
    {
      if(!ID_message->GenerateRandom())
        {
          return false;
        }
    }

  // HALF (SERIAL/LoRa): one outstanding application request. Duplex/TCP may overlap
  // File_Ask/File_Send with heartbeats and updateclass (matched by message id).
  if(protocol && protocol->GetProtocolCFG() && protocol->GetProtocolCFG()->Channel_IsHalf())
    {
      return HalfDuplex_TryBeginRequest(ID_message);
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_CONNECTION::BeginSendApplicationRequest(XUUID* ID_message, DIOCOREPROTOCOL_HEADER_OPERATION operation, bool IDmsgempty, bool& as_request)
* @brief      Begin send application request
* @ingroup    DATAIO
*
* @param[in]  ID_message : ID message pointer to use.
* @param[in]  operation : Operation value.
* @param[in]  IDmsgempty : True when the caller started with an empty id.
* @param[out] as_request : Set true when the wire message must be a request.
*
* @return     bool : true if the send may continue; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::BeginSendApplicationRequest(XUUID* ID_message, DIOCOREPROTOCOL_HEADER_OPERATION operation, bool IDmsgempty, bool& as_request)
{
  as_request = IDmsgempty;

  if(half_request_resend)
    {
      half_request_resend = false;
      as_request          = true;

      if(!ID_message)
        {
          return false;
        }

      return HalfDuplex_TryBeginRequest(ID_message);
    }

  return PrepareApplicationRequest(ID_message, operation, IDmsgempty);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XDWORD DIOCOREPROTOCOL_CONNECTION::GetContentMaxChunkSize()
* @brief      Get content max chunk size
* @ingroup    DATAIO
*
* @return     XDWORD : Max content bytes per frame (HALF may clamp below the global default).
*
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_CONNECTION::GetContentMaxChunkSize()
{
  return GetContentMaxChunkSize(DIOCOREPROTOCOL_HEADER_OPERATION_UNKNOWN);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XDWORD DIOCOREPROTOCOL_CONNECTION::GetContentMaxChunkSize(DIOCOREPROTOCOL_HEADER_OPERATION operation)
* @brief      Get content max chunk size
* @ingroup    DATAIO
*
* @param[in]  operation : Operation whose frame size limit is requested.
*
* @return     XDWORD : Max content bytes per frame for normal send, media or HALF.
*
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_CONNECTION::GetContentMaxChunkSize(DIOCOREPROTOCOL_HEADER_OPERATION operation)
{
  XDWORD maxchunk = DIOCOREPROTOCOL_CFG_DEFAULT_MAXFRAMESIZE;

  if(protocol && protocol->GetProtocolCFG() && protocol->GetProtocolCFG()->GetMaxFrameSize())
    {
      maxchunk = protocol->GetProtocolCFG()->GetMaxFrameSize();
    }

  #ifdef DIO_COREPROTOCOL_MEDIAFRAME_ACTIVE
  if((operation == DIOCOREPROTOCOL_HEADER_OPERATION_FRAMESEND) &&
     protocol && protocol->GetProtocolCFG() && protocol->GetProtocolCFG()->GetMediaMaxFrameSize())
    {
      maxchunk = protocol->GetProtocolCFG()->GetMediaMaxFrameSize();
    }
  #endif

  if(protocol && protocol->GetProtocolCFG() &&
     (protocol->GetProtocolCFG()->GetChannelMode() == DIOCOREPROTOCOL_CHANNELMODE_HALF))
    {
      XDWORD halfmax = protocol->GetProtocolCFG()->GetHalfMaxFrameSize();

      if(halfmax)
        {
          maxchunk = halfmax;
        }
    }

  if(protocol && protocol->FastCipher_IsActive() && (maxchunk > DIOCOREPROTOCOL_FASTCIPHER_OVERHEAD))
    {
      maxchunk -= DIOCOREPROTOCOL_FASTCIPHER_OVERHEAD;
    }

  return maxchunk;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOCOREPROTOCOL_CONNECTION::Channel_ArmRequestResend()
* @brief      Channel arm request resend
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CONNECTION::Channel_ArmRequestResend()
{
  half_request_resend = true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Channel_WasRequestProcessed(XUUID* id)
* @brief      Channel was request processed
* @ingroup    DATAIO
*
* @param[in]  id : Request message identifier.
*
* @return     bool : true when this id was already accepted in HALF mode.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Channel_WasRequestProcessed(XUUID* id)
{
  if(!id || id->IsEmpty())
    {
      return false;
    }

  for(XDWORD c = 0; c < half_processed_request_count; c++)
    {
      if(half_processed_request_ids[c].Compare((*id)))
        {
          return true;
        }
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOCOREPROTOCOL_CONNECTION::Channel_MarkRequestProcessed(XUUID* id)
* @brief      Channel mark request processed
* @ingroup    DATAIO
*
* @param[in]  id : Request message identifier.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CONNECTION::Channel_MarkRequestProcessed(XUUID* id)
{
  if(!id || id->IsEmpty())
    {
      return;
    }

  if(Channel_WasRequestProcessed(id))
    {
      return;
    }

  half_processed_request_ids[half_processed_request_next].CopyFrom((*id));
  half_processed_request_next = (half_processed_request_next + 1) % 8;

  if(half_processed_request_count < 8)
    {
      half_processed_request_count++;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_CONNECTION::HalfDuplex_ExpireIfNeeded()
* @brief      Half duplex expire if needed
* @ingroup    DATAIO
*
* @return     bool : true when a pending request was cleared because it timed out.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::HalfDuplex_ExpireIfNeeded()
{
  XDWORD timeout = DIOCOREPROTOCOL_CFG_DEFAULT_TIMEOUTNORESPONSE;

  if(!pending_request_active)
    {
      return false;
    }

  if(protocol && protocol->GetProtocolCFG())
    {
      timeout = Channel_ResolveRpcTimeout(protocol->GetProtocolCFG()->GetTimeOutNoResponse());
    }

  if(!timeout || !pending_request_timer)
    {
      return false;
    }

  if(pending_request_timer->GetMeasureSeconds() < timeout)
    {
      return false;
    }

  pending_request_active = false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_CONNECTION::HalfDuplex_TryBeginRequest(XUUID* id)
* @brief      Half duplex try begin request
* @ingroup    DATAIO
*
* @param[in]  id : Message identifier reserved until the matching response.
*
* @return     bool : true if the request may be sent; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::HalfDuplex_TryBeginRequest(XUUID* id)
{
  if(!id)
    {
      return false;
    }

  if(pending_request_active)
    {
      if(!HalfDuplex_ExpireIfNeeded())
        {
          return false;
        }
    }

  if(id->IsEmpty())
    {
      if(!id->GenerateRandom())
        {
          return false;
        }
    }

  pending_request_uuid.CopyFrom((*id));
  pending_request_active = true;

  if(pending_request_timer)
    {
      pending_request_timer->Reset();
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOCOREPROTOCOL_CONNECTION::HalfDuplex_CompleteRequest(XUUID* id)
* @brief      Half duplex complete request
* @ingroup    DATAIO
*
* @param[in]  id : Response message identifier.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CONNECTION::HalfDuplex_CompleteRequest(XUUID* id)
{
  if(!pending_request_active || !id)
    {
      return;
    }

  if(!pending_request_uuid.Compare((*id)))
    {
      return;
    }

  pending_request_active = false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_CONNECTION::HalfDuplex_HasPendingRequest()
* @brief      Half duplex has pending request
* @ingroup    DATAIO
*
* @return     bool : true while an application request is waiting for its response.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::HalfDuplex_HasPendingRequest()
{
  if(HalfDuplex_ExpireIfNeeded())
    {
      return false;
    }

  return pending_request_active;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_CONNECTION::AssembleContentChunk(DIOCOREPROTOCOL_HEADER* header, XBUFFER& part, XBUFFER& assembled, bool& complete)
* @brief      Assemble content chunk
* @ingroup    DATAIO
*
* @param[in]  header : Header of the chunk just received.
* @param[in]  part : Chunk bytes after framing and decompression.
* @param[out] assembled : Full content when complete is true.
* @param[out] complete : True when this chunk finished the message.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::AssembleContentChunk(DIOCOREPROTOCOL_HEADER* header, XBUFFER& part, XBUFFER& assembled, bool& complete)
{
  DIOCOREPROTOCOL_CHUNKASSEMBLY* assembly = NULL;
  bool                           created  = false;

  complete = false;
  assembled.Empty();

  if(!header || !header->GetIDMessage())
    {
      return false;
    }

  if(header->GetBlockAmount() <= 1)
    {
      assembled.CopyFrom(part);
      complete = true;
      return true;
    }

  for(XDWORD index = 0; index < chunkassemblies.GetSize(); index++)
    {
      DIOCOREPROTOCOL_CHUNKASSEMBLY* item = chunkassemblies.Get(index);
      if(item && item->GetIDMessage()->Compare((*header->GetIDMessage())))
        {
          assembly = item;
          break;
        }
    }

  if(!assembly)
    {
      assembly = GEN_NEW DIOCOREPROTOCOL_CHUNKASSEMBLY();
      if(!assembly)
        {
          return false;
        }

      created = true;
    }

  if(!assembly->Add(header->GetIDMessage(), header->GetBlockIndex(), header->GetBlockAmount(), part))
    {
      if(created)
        {
          GEN_DELETE assembly;
        }

      return false;
    }

  if(created)
    {
      if(!chunkassemblies.Add(assembly))
        {
          GEN_DELETE assembly;
          return false;
        }
    }

  {
    XDWORD amount  = header->GetBlockAmount();
    XDWORD percent = amount ? ((header->GetBlockIndex() * 100) / amount) : 100;

    XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, NL("[DIO Core Protocol] Chunk RX %u/%u (%u%%) size=%u"), header->GetBlockIndex(), amount, percent, part.GetSize());
  }

  if(!assembly->IsComplete())
    {
      return true;
    }

  if(!assembly->Build(assembled))
    {
      return false;
    }

  chunkassemblies.Delete(assembly);
  GEN_DELETE assembly;

  complete = true;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_CONNECTION::SendContentChunked(XUUID* ID_message, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param, XBUFFER* content, bool isrequest)
* @brief      Send content chunked
* @ingroup    DATAIO
*
* @param[in]  ID_message : ID message pointer to use.
* @param[in]  operation : Operation value.
* @param[in]  operation_param : Operation param pointer to use.
* @param[in]  content : Content pointer to use.
* @param[in]  isrequest : True when the original identifier was empty.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::SendContentChunked(XUUID* ID_message, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param, XBUFFER* content, bool isrequest)
{
  XVECTOR<XBUFFER*> chunks;
  bool              status = true;
  bool              stored = false;

  if(!protocol || !ID_message || !content)
    {
      return false;
    }

  if(!DIOCOREPROTOCOL_CHUNKASSEMBLY::Split((*content), GetContentMaxChunkSize(operation), chunks))
    {
      return false;
    }

  // Whole chunked transfer counts as busy traffic (suppresses idle heartbeats),
  // except FRAMESEND: media must not hold the long-op lock over control traffic.
  bool is_mediaframe = false;
  #ifdef DIO_COREPROTOCOL_MEDIAFRAME_ACTIVE
  is_mediaframe = (operation == DIOCOREPROTOCOL_HEADER_OPERATION_FRAMESEND);
  #endif

  if(!is_mediaframe)
    {
      Channel_BeginLongOperation();
    }

  // HALF pacing: protocol init (RegisterData / UpdateClass / AskUpdateClass) stays snappy.
  // Long settle+gap only for File_* (CRC storm avoidance on LoRa/UART).
  XDWORD nchunks_total = chunks.GetSize();
  bool   half_file     = (operation == DIOCOREPROTOCOL_HEADER_OPERATION_FILESEND) ||
                         (operation == DIOCOREPROTOCOL_HEADER_OPERATION_FILEASK);
  XDWORD half_settle_ms = half_file ? 2000 : (is_mediaframe ? 0 : 200);
  XDWORD half_gap_ms    = half_file ? 3000 : (is_mediaframe ? 0 : 250);

  if(protocol->GetProtocolCFG() && protocol->GetProtocolCFG()->Channel_IsHalf() && nchunks_total > 1)
    {
      GEN_XSLEEP.MilliSeconds(half_settle_ms);
    }

  for(XDWORD index = 0; index < chunks.GetSize(); index++)
    {
      XBUFFER*                part          = chunks.Get(index);
      XBUFFER                 contentresult;
      DIOCOREPROTOCOL_HEADER* header        = NULL;
      XDWORD                  sendsize      = 0;

      // Allow chunked RegisterData / KEX payloads while Authenticated/Registered.
      if(!Status_IsSessionAlive())
        {
          status = false;
          break;
        }

      if(!part)
        {
          status = false;
          break;
        }

      header = protocol->CreateHeader(ID_message, operation, operation_param, part, &contentresult);
      if(!header)
        {
          status = false;
          break;
        }

      XBUFFER* wirecontent = DIOCOREPROTOCOL_CONNECTION::DIOCOREPROTOCOL_WireContent(part, contentresult);
      if(!wirecontent)
        {
          GEN_DELETE header;
          status = false;
          break;
        }

      if(isrequest)
        {
          header->SetMessageType(DIOCOREPROTOCOL_HEADER_MESSAGETYPE_REQUEST);
        }

      header->SetBlockIndex(index + 1);
      header->SetBlockAmount(chunks.GetSize());

      {
        XDWORD percent = ((index + 1) * 100) / chunks.GetSize();

        XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, NL("[DIO Core Protocol] Chunk TX %u/%u (%u%%) op=%d size=%u"), index + 1, chunks.GetSize(), percent, (int)operation, part->GetSize());
      }

      {
        XDWORD maxattempts = Channel_ResolveMaxAttempts();

        sendsize = 0;
        for(XDWORD attempt = 0; attempt < maxattempts; attempt++)
          {
            if(attempt > 0)
              {
                XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, NL("[DIO Core Protocol] Chunk TX %u/%u retry %u/%u"), index + 1, chunks.GetSize(), attempt + 1, maxattempts);
                if(protocol->GetProtocolCFG() && protocol->GetProtocolCFG()->Channel_IsHalf())
                  {
                    GEN_XSLEEP.MilliSeconds(200);
                  }
              }

            sendsize = protocol->SendMsg(header, (*wirecontent));
            if(sendsize)
              {
                break;
              }
          }
      }

      if(!sendsize)
        {
          XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[DIO Core Protocol] Chunk TX %u/%u aborted after retries"), index + 1, chunks.GetSize());
          GEN_DELETE header;
          status = false;
          break;
        }

      if(!stored)
        {
          DIOCOREPROTOCOL_MESSAGE* message = GEN_NEW DIOCOREPROTOCOL_MESSAGE();
          if(!message)
            {
              GEN_DELETE header;
              status = false;
              break;
            }

          message->SetAcquisitionType(DIOCOREPROTOCOL_MESSAGE_TYPE_ACQUISITION_WRITE);
          message->GetHeader()->CopyFrom(header);
          #ifdef DIO_COREPROTOCOL_MEDIAFRAME_ACTIVE
          if(operation != DIOCOREPROTOCOL_HEADER_OPERATION_FRAMESEND)
          #endif
            {
              message->GetContent()->CopyFrom((*wirecontent));
            }
          message->SetSizeAllMessage(sendsize);

          DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT xevent(this, DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_WRITEMSG);
          xevent.SetConnection(this);
          xevent.SetActualStatus(Status_Get());
          xevent.SetNextStatus(DIOCOREPROTOCOL_CONNECTION_STATUS_NONE);
          xevent.SetMsg(message);

          PostEvent(&xevent);

          if(isrequest)
            {
              message->SetIsConsumed(true);
              stored = Messages_GetAll()->AddRequest(message);
            }
           else
            {
              stored = Messages_GetAll()->AddResponse(message);
            }

          if(!stored)
            {
              GEN_DELETE message;
              GEN_DELETE header;
              status = false;
              break;
            }
        }

      GEN_DELETE header;

      if((index + 1) < chunks.GetSize())
        {
          if(protocol->GetProtocolCFG() && protocol->GetProtocolCFG()->Channel_IsHalf())
            {
              // HALF: one frame in flight. SendData already settled after flush;
              // bulk File_* keeps a long gap; handshake uses a short one.
              XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, NL("[DIO Core Protocol] Chunk TX gap %u ms before %u/%u"), half_gap_ms, index + 2, chunks.GetSize());
              GEN_XSLEEP.MilliSeconds(half_gap_ms);
            }
           else
            {
              GEN_XSLEEP.MilliSeconds(1);
            }
        }
    }

  {
    XDWORD nchunks = chunks.GetSize();

    chunks.DeleteContents();
    chunks.DeleteAll();

    if(!is_mediaframe)
      {
        Channel_EndLongOperation();
      }

    if(!status)
      {
        XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[DIO Core Protocol] Chunked send aborted (%u chunks planned)"), nchunks);
      }
  }

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XDWORD DIOCOREPROTOCOL_CONNECTION::FileTransfer_ResolveTimeout(XDWORD payloadhint, XDWORD usertimeout)
* @brief      File transfer resolve timeout
* @ingroup    DATAIO
*
* @param[in]  payloadhint : Expected content bytes (request envelope or estimated response).
* @param[in]  usertimeout : Caller-provided timeout in seconds.
*
* @return     XDWORD : Seconds to wait (HALF scales with chunk count).
*
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_CONNECTION::FileTransfer_ResolveTimeout(XDWORD payloadhint, XDWORD usertimeout)
{
  XDWORD timeout = usertimeout;

  if(!timeout)
    {
      timeout = DIOCOREPROTOCOL_CFG_DEFAULT_TIMEOUTNORESPONSE;
    }

  if(!protocol || !protocol->GetProtocolCFG() || !protocol->GetProtocolCFG()->Channel_IsHalf())
    {
      return timeout;
    }

  DIOCOREPROTOCOL_CFG* cfg   = protocol->GetProtocolCFG();
  XDWORD               chunk = GetContentMaxChunkSize();
  XDWORD               per   = cfg->GetTimeOutNoResponse();
  XDWORD               nchunks;
  XDWORD               estimated;

  if(!chunk)
    {
      chunk = 1;
    }

  if(!per)
    {
      per = DIOCOREPROTOCOL_CFG_DEFAULT_TIMEOUTNORESPONSE;
    }

  nchunks = (payloadhint + chunk - 1) / chunk;
  if(!nchunks)
    {
      nchunks = 1;
    }

  // One-way chunk cadence ≈ idle timeout; plus LBT budget once for the whole transfer.
  estimated = nchunks * per + cfg->Channel_GetTimeOutBusFree();

  if(estimated < cfg->Channel_GetTimeOutSendData())
    {
      estimated = cfg->Channel_GetTimeOutSendData();
    }

  if(estimated > timeout)
    {
      timeout = estimated;
    }

  // Cap interactive waits (UI calls File_* on the console thread). HALF chunked
  // transfers need headroom above nchunks×gap (1s) plus airtime.
  if(timeout > 1200)
    {
      timeout = 1200;
    }

  return timeout;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOCOREPROTOCOL_CONNECTION::Channel_BeginLongOperation()
* @brief      Channel begin long operation
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CONNECTION::Channel_BeginLongOperation()
{
  half_long_operation_count++;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOCOREPROTOCOL_CONNECTION::Channel_EndLongOperation()
* @brief      Channel end long operation
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CONNECTION::Channel_EndLongOperation()
{
  if(half_long_operation_count)
    {
      half_long_operation_count--;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Channel_IsLongOperation()
* @brief      Channel is long operation
* @ingroup    DATAIO
*
* @return     bool : true while chunked/file traffic owns the HALF bus.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Channel_IsLongOperation()
{
  return (half_long_operation_count != 0);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Channel_IsReceiving()
* @brief      Channel is receiving
* @ingroup    DATAIO
*
* @return     bool : true while a multi-chunk message is being assembled.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Channel_IsReceiving()
{
  return (chunkassemblies.GetSize() != 0);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Channel_IsBusyTraffic()
* @brief      Channel is busy traffic
* @ingroup    DATAIO
*
* @return     bool : true while sending, receiving, or (HALF) waiting a response.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Channel_IsBusyTraffic()
{
  if(Channel_IsLongOperation() || Channel_IsReceiving())
    {
      return true;
    }

  if(protocol && protocol->GetProtocolCFG() && protocol->GetProtocolCFG()->Channel_IsHalf())
    {
      if(HalfDuplex_HasPendingRequest())
        {
          return true;
        }

      // Pending UART RX means the peer still owns the HALF bus — do not TX UpdateClass/HB.
      DIOSTREAM* diostream = protocol->GetDIOStream();
      if(diostream && diostream->GetInXBuffer() && diostream->GetInXBuffer()->GetSize())
        {
          return true;
        }
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XDWORD DIOCOREPROTOCOL_CONNECTION::Channel_ResolveMaxAttempts()
* @brief      Channel resolve max attempts
* @ingroup    DATAIO
*
* @return     XDWORD : 1 + half_maxretries (SERIAL and TCP/IP).
*
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_CONNECTION::Channel_ResolveMaxAttempts()
{
  XDWORD maxattempts = 1;

  if(protocol && protocol->GetProtocolCFG())
    {
      maxattempts = 1 + protocol->GetProtocolCFG()->GetHalfMaxRetries();
    }

  if(!maxattempts)
    {
      maxattempts = 1;
    }

  return maxattempts;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOCOREPROTOCOL_CONNECTION::Channel_ClearChunkAssemblies()
* @brief      Channel clear chunk assemblies
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CONNECTION::Channel_ClearChunkAssemblies()
{
  chunkassemblies.DeleteContents();
  chunkassemblies.DeleteAll();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOCOREPROTOCOL_CONNECTION::Channel_AbortPendingResult()
* @brief      Abort waiting GetResult (e.g. HALF RX desync during chunked file transfer)
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CONNECTION::Channel_AbortPendingResult()
{
  channel_result_aborted = true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_CONNECTION::Channel_ConsumeResultAbort()
* @brief      Consume result abort
* @ingroup    DATAIO
*
* @return     bool : true if a pending GetResult must fail now.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTION::Channel_ConsumeResultAbort()
{
  if(!channel_result_aborted)
    {
      return false;
    }

  channel_result_aborted = false;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XDWORD DIOCOREPROTOCOL_CONNECTION::Channel_ResolveRpcTimeout(XDWORD usertimeout)
* @brief      Channel resolve RPC timeout
* @ingroup    DATAIO
*
* @param[in]  usertimeout : Caller timeout in seconds (0 = default).
*
* @return     XDWORD : Seconds to wait for one request/response on this channel.
*
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_CONNECTION::Channel_ResolveRpcTimeout(XDWORD usertimeout)
{
  XDWORD timeout = usertimeout;

  if(!timeout)
    {
      timeout = DIOCOREPROTOCOL_CFG_DEFAULT_TIMEOUTNORESPONSE;
    }

  if(!protocol || !protocol->GetProtocolCFG() || !protocol->GetProtocolCFG()->Channel_IsHalf())
    {
      return timeout;
    }

  DIOCOREPROTOCOL_CFG* cfg     = protocol->GetProtocolCFG();
  XDWORD               halfmin = cfg->Channel_GetTimeOutBusFree();
  XDWORD               rttbud  = cfg->GetTimeOutNoResponse() * 4;

  if(halfmin < 15)
    {
      halfmin = 15;
    }

  if(rttbud > halfmin)
    {
      halfmin = rttbud;
    }

  if(halfmin > timeout)
    {
      timeout = halfmin;
    }

  if(timeout > 120)
    {
      timeout = 120;
    }

  return timeout;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOCOREPROTOCOL_SERIALIZATIONFORMAT DIOCOREPROTOCOL_CONNECTION::GetWireFormat()
* @brief      Get wire format
* @ingroup    DATAIO
*
* @return     DIOCOREPROTOCOL_SERIALIZATIONFORMAT : Format selected by the protocol configuration.
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_SERIALIZATIONFORMAT DIOCOREPROTOCOL_CONNECTION::GetWireFormat()
{
  if(protocol && protocol->GetProtocolCFG())
    {
      return protocol->GetProtocolCFG()->GetSerializationFormat();
    }

  return DIOCOREPROTOCOL_SERIALIZATIONFORMAT_JSON;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOCOREPROTOCOL_CONNECTION::ContinueAfterAuthentication()
* @brief      Continue after authentication
* @note       INTERNAL
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CONNECTION::ContinueAfterAuthentication()
{
  if(protocol && protocol->GetProtocolCFG() &&
     (protocol->GetProtocolCFG()->GetCipherMode() == DIOCOREPROTOCOL_CIPHERMODE_FASTCIPHER))
    {
      SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_KEYEXCHANGE);
      return;
    }

  ContinueAfterKeyExchange();
}


void DIOCOREPROTOCOL_CONNECTION::ContinueAfterKeyExchange()
{
  if(GetRegisterData())
    {
      SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_REGISTRATION);
    }
   else
    {
      SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_READY);
    }
}


bool DIOCOREPROTOCOL_CONNECTION::FastCipher_BeginKeyExchange()
{
  XUUID   ID_message;
  XBUFFER pubkey;

  if(!protocol)
    {
      return false;
    }

  GEN_DELETE(fastcipher_curve);
  fastcipher_curve = NULL;

  fastcipher_curve = GEN_NEW CIPHERECDSAX25519();
  if(!fastcipher_curve)
    {
      return false;
    }

  if(!fastcipher_curve->GenerateRandomPrivateKey() || !fastcipher_curve->CreatePublicKey())
    {
      GEN_DELETE(fastcipher_curve);
      fastcipher_curve = NULL;
      return false;
    }

  if(!pubkey.Add(fastcipher_curve->GetKey(CIPHERECDSAX25519_TYPEKEY_PUBLIC), CIPHERECDSAX25519_MAXKEY))
    {
      return false;
    }

  return SendMsg(&ID_message,
                 DIOCOREPROTOCOL_HEADER_OPERATION_KEYEXCHANGE,
                 IsServer() ? DIOCOREPROTOCOL_KEYEXCHANGE_SERVER_OPERATION_PARAM
                            : DIOCOREPROTOCOL_KEYEXCHANGE_CLIENT_OPERATION_PARAM,
                 &pubkey);
}


bool DIOCOREPROTOCOL_CONNECTION::FastCipher_CompleteFromPeerKey(XBUFFER& peerpublic)
{
  if(!protocol || !fastcipher_curve)
    {
      return false;
    }

  if(peerpublic.GetSize() != CIPHERECDSAX25519_MAXKEY)
    {
      return false;
    }

  if(!fastcipher_curve->CreateSharedKey(peerpublic.Get()))
    {
      return false;
    }

  if(!protocol->FastCipher_Activate(fastcipher_curve->GetKey(CIPHERECDSAX25519_TYPEKEY_SHARED),
                                    CIPHERECDSAX25519_MAXKEY,
                                    IsServer()))
    {
      return false;
    }

  handshake_keyexchange_done = true;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         static XBUFFER* DIOCOREPROTOCOL_CONNECTION::DIOCOREPROTOCOL_WireContent(XBUFFER* content, XBUFFER& contentresult)
* @brief      Select the buffer that CreateHeader left ready to send
* @note       INTERNAL
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/

XBUFFER* DIOCOREPROTOCOL_CONNECTION::DIOCOREPROTOCOL_WireContent(XBUFFER* content, XBUFFER& contentresult)
{
  if(contentresult.GetSize())
    {
      return &contentresult;
    }

  return content;
}

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CONNECTION::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CONNECTION::Clean()
{
  protocol                        = NULL;
  connectionsmanager              = NULL;

  status                          = DIOCOREPROTOCOL_CONNECTION_STATUS_NONE;

  pending_request_active          = false;
  pending_request_timer           = NULL;

  half_request_resend             = false;
  half_processed_request_count    = 0;
  half_processed_request_next     = 0;
  half_long_operation_count       = 0;
  channel_result_aborted          = false;

  handshake_auth_hello_sended     = false;
  handshake_auth_challenge_sended = false;
  handshake_auth_response_sended  = false;
  handshake_register_sended       = false;

  fastcipher_curve                = NULL;
  handshake_keyexchange_sended    = false;
  handshake_keyexchange_done      = false;
  handshake_keyexchange_confirmed = false;
  
  operation_mutex                 = NULL;
  insidecommand_mutex             = NULL;  

  xtimerstatus                    = NULL;
  xtimerwithoutconnexion          = NULL;
  xtimeroutresponse               = NULL;

  heartbetscounter                = 0;

  timesync_done_initial           = false;
  timesync_timer                  = NULL;

  registerdata                    = NULL;
  protocol_id.Empty();

  completedinitialupdateclasses   = false;

  isreceivedcommand               = false;

  #ifdef DIO_COREPROTOCOL_MEDIAFRAME_ACTIVE
  mediaframe_pending              = false;
  mediaframe_pending_envelope.Delete();
  mediaframe_pending_param.Empty();
  mediaframe_last_valid           = false;
  #endif
}



