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
#include "XRand.h"
#include "XThreadCollected.h"

#include "DIOStream.h"
#include "DIOStreamEnumServers.h"

#include "DIOCoreProtocol_Header.h"
#include "DIOCoreProtocol.h"
#include "DIOCoreProtocol_CFG.h"
#ifdef DIO_COREPROTOCOL_FILETRANSFER_ACTIVE
#include "DIOCoreProtocol_FileTransfer.h"
#endif
#include "DIOCoreProtocol_ConnectionsManager.h"
#include "DIOCoreProtocol_ConnectionsManager_XEvent.h"
#include "DIOCoreProtocol_Serialization.h"

#include "HashSHA2.h"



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
  RegisterEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_WRITEMSG);

  if(registerdata)
    {
      GEN_DELETE registerdata;
    }

  if(protocol)
    {
      GEN_DELETE protocol;
    }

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
                DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_REGISTRATION       ,  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_REGISTRATION        ,                
                DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_READY              ,  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_READY               ,
                DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED       ,  DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_DISCONNECTED        ,                
                XFSMACHINESTATE_EVENTDEFEND)) return false;

  if(!AddState( DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_AUTHENTICATION     ,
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
  XUUID   ID_message;
  XBUFFER classcontent;
  bool    status = false;

  if(!classserializable)
    {
      return false;
    }

  if(!DIOCOREPROTOCOL_SERIALIZATION::SerializeToBuffer(GetWireFormat(), classserializable, classcontent))
    {
      return false;
    }

  if(UpdateClass_Do(&ID_message, classname, &classcontent))
    {
      XBUFFER                            resultcontent;
      DIOCOREPROTOCOL_UPDATECLASSCONFIRM confirm;

      status = GetResult(&ID_message, resultcontent, timeout);
      if(status)
        {
          status = DIOCOREPROTOCOL_SERIALIZATION::DeserializeFromBuffer(GetWireFormat(), &confirm, resultcontent);
          if(status)
            {
              status = confirm.GetStatus();
            }
        }
    }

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
  XUUID                 ID_message;      
  bool                  status  = false;

  if(!classserializable)
    {
      return false;
    } 
                
  if(UpdateClass_DoAsk(&ID_message, classname))
    {
      XBUFFER resultcontent;

      status = GetResult(&ID_message, resultcontent, timeout);
      if(status)
        {
          status = DIOCOREPROTOCOL_SERIALIZATION::DeserializeFromBuffer(GetWireFormat(), classserializable, resultcontent);
        }
    }
                                             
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

  if(!SendMsg(&ID_message, DIOCOREPROTOCOL_HEADER_OPERATION_FILESEND, destination, &envelope))
    {
      return false;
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

  if(!SendMsg(&ID_message, DIOCOREPROTOCOL_HEADER_OPERATION_FILEASK, origin, &envelope))
    {
      return false;
    }

  status = GetResult(&ID_message, resultcontent, timeout);
  if(!status)
    {
      return false;
    }

  resultcopy.CopyFrom(resultcontent);

  if(response.DeserializeEnvelope(resultcontent))
    {
      if(response.GetFileData()->GetSize() > maxsize)
        {
          return false;
        }

      if(response.GetFileSize() && (response.GetFileSize() != response.GetFileData()->GetSize()))
        {
          return false;
        }

      if(!DIOCOREPROTOCOL_FILETRANSFER::CalculeCRC32((*response.GetFileData()), crc32))
        {
          return false;
        }

      if(crc32 != response.GetCRC32())
        {
          return false;
        }

      return DIOCOREPROTOCOL_FILETRANSFER::WriteBufferToFile(destination, (*response.GetFileData()));
    }

  if(DIOCOREPROTOCOL_SERIALIZATION::DeserializeFromBuffer(GetWireFormat(), &confirm, resultcopy))
    {
      return false;
    }

  return false;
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

  while(1)
    {
      int index = Messages_GetAll()->FindResponse(ID_message);
      if(index != NOTFOUND)
        {
          DIOCOREPROTOCOL_MESSAGE* message = Messages_GetAll()->GetAll()->GetElement(index);
          if(message)
            {
              message->SetIsConsumed(true);
              result.CopyFrom((*message->GetContent()));

              status = true;
              break;   
            }
        }
      
      if(xtimer->GetMeasureSeconds() >= timeout)
        {
          break;
        }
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

  bool status  = false;

  while(1)
    {
      int index = Messages_GetAll()->FindResponse(ID_message);
      if(index != NOTFOUND)
        {
          DIOCOREPROTOCOL_MESSAGE* message = Messages_GetAll()->GetAll()->GetElement(index);
          if(message)
            {
              message->SetIsConsumed(true);

              result.ConvertFromUTF8((*message->GetContent()));

              status = true;
              break;   
            }
        }
      
      if(xtimer->GetMeasureSeconds() >= timeout)
        {
          break;
        }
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

  bool status  = false;

  while(1)
    {
      int index = Messages_GetAll()->FindResponse(ID_message);
      if(index != NOTFOUND)
        {
          DIOCOREPROTOCOL_MESSAGE* message = Messages_GetAll()->GetAll()->GetElement(index);
          if(message)
            {              
              message->SetIsConsumed(true);
              
              result.AddBufferLines(XFILETXTFORMATCHAR_UTF8, (*message->GetContent()));
              result.DecodeAllLines();

              status = true;
              break;   
            }
        }
      
      if(xtimer->GetMeasureSeconds() >= timeout)
        {
          break;
        }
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
  if(GetEvent() == DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_NONE)
    {
      switch(GetCurrentState())
        {
          case DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_NONE                  : break;

          case DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_CONNECTED             : break;

          case DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_AUTHENTICATION        : { DIOCOREPROTOCOL_HEADER header;
                                                                              XBUFFER              content;

                                                                              if(!protocol)
                                                                                {
                                                                                  break;
                                                                                }

                                                                              TIMEOUT_CHAGE_STATE(protocol, xtimeroutresponse)

                                                                              if(IsServer())
                                                                                {
                                                                                  if(!handshake_auth_challenge_sended)
                                                                                    {
                                                                                      break;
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

              case DIOCOREPROTOCOL_CONNECTION_XFSMSTATE_AUTHENTICATION        : handshake_auth_challenge_sended = false;
                                                                                handshake_auth_response_sended = false;
                                                                                authentication_challenge.Empty();
                                                                                authentication_response.Empty();

                                                                                if(IsServer())
                                                                                  {
                                                                                    XUUID   ID_message;
                                                                                    XBUFFER challenge;

                                                                                    if(!GenerateAuthenticationChallenge(challenge) ||
                                                                                       (challenge.GetSize() != DIOCOREPROTOCOL_AUTHENTICATION_CHALLENGE_SIZE))
                                                                                      {
                                                                                        SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED);
                                                                                        break;
                                                                                      }

                                                                                    authentication_challenge.Empty();
                                                                                    authentication_challenge.Add(challenge);

                                                                                    handshake_auth_challenge_sended = SendMsg(&ID_message, DIOCOREPROTOCOL_HEADER_OPERATION_AUTHENTICATE, DIOCOREPROTOCOL_AUTHENTICATION_CHALLENGE_OPERATION_PARAM, &authentication_challenge);
                                                                                    if(!handshake_auth_challenge_sended)
                                                                                      {
                                                                                        SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED);
                                                                                      }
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
                                                                                        SendMsg(&ID_message, DIOCOREPROTOCOL_HEADER_OPERATION_REGISTERDATA, DIOCOREPROTOCOL_REGISTRATIONDATA_SEND_OPERATION_PARAM, &content);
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

                                                                                RemoteDisconnect();

                                                                                if(GetCoreProtocol())
                                                                                  {
                                                                                    DIOSTREAM* diostream = GetCoreProtocol()->GetDIOStream();
                                                                                    if(diostream)
                                                                                      {
                                                                                        if(diostream->GetStatus() != DIOSTREAMSTATUS_DISCONNECTED)
                                                                                          {
                                                                                            diostream->Disconnect();
                                                                                          }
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

  if(!PrepareApplicationRequest(ID_message, operation, IDmsgempty))
    {
      return false;
    }

  header = protocol->CreateHeader(ID_message, operation, operation_param);
  if(!header)
    {      
      return false;
    }

  if(IDmsgempty)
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

          if(IDmsgempty)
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
           
  return true;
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

  if(!PrepareApplicationRequest(ID_message, operation, IDmsgempty))
    {
      return false;
    }

  if(content && (content->GetSize() > DIOCOREPROTOCOL_CONTENT_MAXCHUNK))
    {
      return SendContentChunked(ID_message, operation, operation_param, content, IDmsgempty);
    }

  header = protocol->CreateHeader(ID_message, operation, operation_param, content, &contentresult);
  if(!header)
    {      
      return false;
    }

  if(IDmsgempty)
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

          if(IDmsgempty)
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
           
  return true;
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
  
  if(!PrepareApplicationRequest(ID_message, operation, IDmsgempty))
    {
      return false;
    }

  header = protocol->CreateHeader(ID_message, operation, operation_param, content, &contentresult);
  if(!header)
    {      
      return false;
    }

  if(IDmsgempty)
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

          if(IDmsgempty)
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
   
  return status;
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

  if(!PrepareApplicationRequest(ID_message, operation, IDmsgempty))
    {
      return false;
    }

  header = protocol->CreateHeader(ID_message, operation, operation_param, content, &contentresult);
  if(!header)
    {      
      return false;
    }

  if(IDmsgempty)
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

          if(ID_message)
            {    
              if(ID_message->IsEmpty())
                {
                  IDmsgempty = true;
                }
            }
          
          if(IDmsgempty)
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
               
  return true;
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
  int index = NOTFOUND;

  if(!protocol)
    {
      return false;  
    }   
 
  if(isrequest)
    {
      index = Messages_GetAll()->FindRequest(operation, operation_param);                                                                        
    }
   else
    {
      index = Messages_GetAll()->FindResponse(operation, operation_param);                                                                        
    }
 
  if(index != NOTFOUND)
    { 
      DIOCOREPROTOCOL_MESSAGE* message = NULL;

      if(isrequest)
        {
          message = Messages_GetAll()->GetAll()->GetKey(index); 
        }
       else 
        {
          message = Messages_GetAll()->GetAll()->GetElement(index); 
        }

      if(message)
        {
          header.CopyFrom(message->GetHeader());
          content.Add(message->GetContent());
            
          return true;
        }
    }

  return false;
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
  int index = NOTFOUND;

  if(!protocol)
    {
      return false;  
    }   
  
  if(isrequest)
    {
      index = Messages_GetAll()->FindRequest(operation, operation_param);                                                                        
    }
   else
    {
      index = Messages_GetAll()->FindResponse(operation, operation_param);                                                                        
    }
 
  if(index != NOTFOUND)
    { 
      DIOCOREPROTOCOL_MESSAGE* message = NULL;

      if(isrequest)
        {
          message = Messages_GetAll()->GetAll()->GetKey(index); 
        }
       else 
        {
          message = Messages_GetAll()->GetAll()->GetElement(index); 
        }

      if(message)
        {
          header.CopyFrom(message->GetHeader());

          content.ConvertFromUTF8((*message->GetContent()));
            
          return true;
        }
    }

  return false;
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
  int index = NOTFOUND;

  if(!protocol)
    {
      return false;  
    }   
 
  if(isrequest)
    {
      index = Messages_GetAll()->FindRequest(operation, operation_param);                                                                        
    }
   else
    {
      index = Messages_GetAll()->FindResponse(operation, operation_param);                                                                        
    }
 
  if(index != NOTFOUND)
    { 
      DIOCOREPROTOCOL_MESSAGE* message = NULL;

      if(isrequest)
        {
          message = Messages_GetAll()->GetAll()->GetKey(index); 
        }
       else 
        {
          message = Messages_GetAll()->GetAll()->GetElement(index); 
        }

      if(message)
        {
          header.CopyFrom(message->GetHeader());

          content.AddBufferLines(XFILETXTFORMATCHAR_UTF8, (*message->GetContent()));
          content.DecodeAllLines();
            
          return true;
        }
    }
 
  return false;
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

  return HalfDuplex_TryBeginRequest(ID_message);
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
      timeout = protocol->GetProtocolCFG()->GetTimeOutNoResponse();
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

  if(!DIOCOREPROTOCOL_CHUNKASSEMBLY::Split((*content), DIOCOREPROTOCOL_CONTENT_MAXCHUNK, chunks))
    {
      return false;
    }

  for(XDWORD index = 0; index < chunks.GetSize(); index++)
    {
      XBUFFER*                part          = chunks.Get(index);
      XBUFFER                 contentresult;
      DIOCOREPROTOCOL_HEADER* header        = NULL;
      XDWORD                  sendsize      = 0;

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

      if(isrequest)
        {
          header->SetMessageType(DIOCOREPROTOCOL_HEADER_MESSAGETYPE_REQUEST);
        }

      header->SetBlockIndex(index + 1);
      header->SetBlockAmount(chunks.GetSize());

      sendsize = protocol->SendMsg(header, contentresult);
      if(!sendsize)
        {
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
          message->GetContent()->CopyFrom(contentresult);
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
    }

  chunks.DeleteContents();
  chunks.DeleteAll();

  return status;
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
  if(GetRegisterData())
    {
      SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_REGISTRATION);
    }
   else
    {
      SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_READY);
    }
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
  handshake_auth_challenge_sended = false;
  handshake_auth_response_sended  = false;
  handshake_register_sended       = false;
  
  operation_mutex                 = NULL;
  insidecommand_mutex             = NULL;  

  xtimerstatus                    = NULL;
  xtimerwithoutconnexion          = NULL;
  xtimeroutresponse               = NULL;

  heartbetscounter                = 0;

  registerdata                    = NULL;
  protocol_id.Empty();

  completedinitialupdateclasses   = false;

  isreceivedcommand               = false;
}



