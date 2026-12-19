/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOCoreProtocol_ConnectionsManager.cpp
* 
* @class      DIOCOREPROTOCOL_CONNECTIONSMANAGER
* @brief      Data Input/Output Core Protocol Connections Manager class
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

#include "DIOCoreProtocol_ConnectionsManager.h"

#include "XFactory.h"
#include "XSystem.h"
#include "XRand.h"
#include "XSerializable.h"

#include "DIOStream.h"
#include "DIOStreamConfig.h"
#include "DIOStreamEnumServers.h"

#include "DIOCoreProtocol.h"
#include "DIOCoreProtocol_CFG.h"
#include "DIOCoreProtocol_Connection.h"
#ifdef DIO_COREPROTOCOL_FILETRANSFER_ACTIVE
#include "DIOCoreProtocol_FileTransfer.h"
#endif
#ifdef DIO_COREPROTOCOL_MEDIAFRAME_ACTIVE
#include "DIOCoreProtocol_MediaFrame.h"
#endif
#include "DIOCoreProtocol_Serialization.h"
#include "DIOCoreProtocol_ConnectionsManager_XEvent.h"
#include "DIOCoreProtocol_Messages.h"

#include "HashSHA2.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/




/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_CONNECTIONSMANAGER::DIOCOREPROTOCOL_CONNECTIONSMANAGER()
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_CONNECTIONSMANAGER::DIOCOREPROTOCOL_CONNECTIONSMANAGER()
{
  Clean(); 

  diostreams.SetIsMulti(false);
  
  RegisterEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_CREATECONNECTION);
  RegisterEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_READMSG);
  RegisterEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_COMMANDRESPONSE);
  RegisterEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_UPDATECLASS); 
  RegisterEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_ASKUPDATECLASS); 
  #ifdef DIO_COREPROTOCOL_MEDIAFRAME_ACTIVE
  RegisterEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_MEDIAFRAME);
  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_CONNECTIONSMANAGER::~DIOCOREPROTOCOL_CONNECTIONSMANAGER()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_CONNECTIONSMANAGER::~DIOCOREPROTOCOL_CONNECTIONSMANAGER()
{
  DeRegisterEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_CREATECONNECTION);
  DeRegisterEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_READMSG);
  DeRegisterEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_COMMANDRESPONSE);
  DeRegisterEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_UPDATECLASS);
  DeRegisterEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_ASKUPDATECLASS);
  #ifdef DIO_COREPROTOCOL_MEDIAFRAME_ACTIVE
  DeRegisterEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_MEDIAFRAME);
  #endif

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::Ini()
* @brief      Initialize the object
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::Ini()
{ 
  bool status = false;

  if(!diostreams.GetSize())
    {
      return false;
    } 

  for(XDWORD c=0; c<diostreams.GetSize(); c++)
    {      
      DIOSTREAM* diostream = diostreams.GetElement(c);
      if(diostream)
        {      
          SubscribeEvent(DIOSTREAM_XEVENT_TYPE_CONNECTED    , diostream);
          SubscribeEvent(DIOSTREAM_XEVENT_TYPE_DISCONNECTED , diostream);
  
          // Non-blocking startup: do not fail Ini if the port/peer is down.
          // Application (NetConn) retries via DIOSTREAM Close/Open.
          if(diostream->Open())
            {
              if(diostream->GetConfig() && diostream->GetConfig()->IsServer())
                {
                  diostream->WaitToConnected(1);
                }
            }
        }
    }

  updateclass_xmutex=GEN_XFACTORY.Create_Mutex();
  if(!updateclass_xmutex) 
    {
      return false;
    }

  connections_delete_xmutex=GEN_XFACTORY.Create_Mutex();
  if(connections_delete_xmutex) 
    {
      #ifdef DIO_COREPROTOCOL_FILETRANSFER_ACTIVE
      fileask_response_xmutex = GEN_XFACTORY.Create_Mutex();
      if(!fileask_response_xmutex)
        {
          End();
          return false;
        }

      fileask_response_xthread = CREATEXTHREAD(XTHREADGROUPID_DIOPROTOCOL_CONNECTIONMANAGER, NL("DIOPROTOCOL_CONNECTIONSMANAGER::FileAskResponse"), ThreadFileAskResponse, (void*)this);
      if(!fileask_response_xthread || !fileask_response_xthread->Ini())
        {
          End();
          return false;
        }
      #endif

      connections_xthread = CREATEXTHREAD(XTHREADGROUPID_DIOPROTOCOL_CONNECTIONMANAGER, NL("DIOPROTOCOL_CONNECTIONSMANAGER::Ini"), ThreadConnections, (void*)this);
      if(connections_xthread)
        {
          if(connections_xthread->Ini()) 
            {   
              connection_update_xthread = CREATEXTHREAD(XTHREADGROUPID_DIOPROTOCOL_CONNECTIONMANAGER, NL("DIOPROTOCOL_CONNECTIONSMANAGER::Ini"), ThreadUpdateConnection, (void*)this);
              if(connection_update_xthread)
                {
                  if(connection_update_xthread->Ini())
                    {
                      automaticoperations_xthread = CREATEXTHREAD(XTHREADGROUPID_DIOPROTOCOL_CONNECTIONMANAGER, NL("DIOPROTOCOL_CONNECTIONSMANAGER::Ini"), ThreadAutomaticOperations, (void*)this);
                      if(automaticoperations_xthread)
                        { 
                          automaticoperations_xthread->Ini();
                          return true;
                        }
                    }
                }
            }
        }      
    }
    

  End();

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::End()
* @brief      End the object
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::End()
{ 
  leavingactive = true;

  // Abort in-flight RPCs/File_* so waiters can leave before threads are joined.
  for(XDWORD c=0; c<connections.GetSize(); c++)
    {
      DIOCOREPROTOCOL_CONNECTION* connection = connections.Get(c);
      if(connection)
        {
          connection->Channel_AbortPendingResult();
          connection->Channel_ClearChunkAssemblies();
        }
    }

  #ifdef DIO_COREPROTOCOL_FILETRANSFER_ACTIVE
  if(fileask_response_xthread)
    {
      fileask_response_xthread->End();
      DELETEXTHREAD(XTHREADGROUPID_DIOPROTOCOL_CONNECTIONMANAGER, fileask_response_xthread);
      fileask_response_xthread = NULL;
    }

  if(fileask_response_xmutex)
    {
      GEN_XFACTORY.Delete_Mutex(fileask_response_xmutex);
      fileask_response_xmutex = NULL;
    }

  fileask_response_pending    = false;
  fileask_response_connection = NULL;
  fileask_response_envelope.Empty();
  #endif

  if(automaticoperations_xthread)
    {
      automaticoperations_xthread->End();
      DELETEXTHREAD(XTHREADGROUPID_DIOPROTOCOL_CONNECTIONMANAGER, automaticoperations_xthread);
      automaticoperations_xthread = NULL;
    }  

  if(connection_update_xthread)
    {
      connection_update_xthread->End();
      DELETEXTHREAD(XTHREADGROUPID_DIOPROTOCOL_CONNECTIONMANAGER, connection_update_xthread);
      connection_update_xthread = NULL;
    }  

  if(connections_xthread)
    {
      connections_xthread->End();
      DELETEXTHREAD(XTHREADGROUPID_DIOPROTOCOL_CONNECTIONMANAGER, connections_xthread);
      connections_xthread = NULL;
    }

  // Stop listen/accept threads before connections or child streams are destroyed.
  // The accept thread walks multisocketstreams; freeing that vector while it runs
  // is an access violation (debug heap 0xDDDDDDDD) when a peer is connected.
  for(XDWORD c=0; c<diostreams.GetSize(); c++)
    {
      DIOSTREAM* diostream = diostreams.GetElement(c);
      if(diostream)
        {
          diostream->HaltThreads();
        }
    }

  for(XDWORD c=0; c<connections.GetSize(); c++)
    {
      DIOCOREPROTOCOL_CONNECTION* connection = connections.Get(c);
      if(connection && (connection->Status_Get() != DIOCOREPROTOCOL_CONNECTION_STATUS_DISCONNECTED))
        {
          connection->SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED);
        }
    }
  
  Connections_DeleteAll();

  if(connections_delete_xmutex)
    {
      GEN_XFACTORY.Delete_Mutex(connections_delete_xmutex);
      connections_delete_xmutex = NULL;
    }

  if(updateclass_xmutex)
    {
      GEN_XFACTORY.Delete_Mutex(updateclass_xmutex);
      updateclass_xmutex = NULL;
    }

  for(XDWORD c=0; c<diostreams.GetSize(); c++)
    {      
      DIOSTREAM* diostream = diostreams.GetElement(c);
      if(diostream)
        {        
          UnSubscribeEvent(DIOSTREAM_XEVENT_TYPE_CONNECTED    , diostream);
          UnSubscribeEvent(DIOSTREAM_XEVENT_TYPE_DISCONNECTED , diostream);
  
          diostream->Close();          
        }
    }
  
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_CFG* DIOCOREPROTOCOL_CONNECTIONSMANAGER::GetProtocolCFG()
* @brief      Get protocol CFG
* @ingroup    DATAIO
* 
* @return     DIOCOREPROTOCOL_CFG* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_CFG* DIOCOREPROTOCOL_CONNECTIONSMANAGER::GetProtocolCFG()
{
  return &protocolCFG;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XMAP<DIOSTREAMCONFIG*, DIOSTREAM*>* DIOCOREPROTOCOL_CONNECTIONSMANAGER::DIOStream_GetAll()
* @brief      DIO stream get all
* @ingroup    DATAIO
* 
* @return     XMAP<DIOSTREAMCONFIG*, DIOSTREAM*>* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XMAP<DIOSTREAMCONFIG*, DIOSTREAM*>* DIOCOREPROTOCOL_CONNECTIONSMANAGER::DIOStream_GetAll()
{
  return &diostreams;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::DIOStream_Add(DIOSTREAMCONFIG* diostreamCFG, DIOSTREAM* diostream)
* @brief      DIO stream add
* @ingroup    DATAIO
* 
* @param[in]  diostreamCFG : Diostream configuration pointer to use.
* @param[in]  diostream : Diostream pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::DIOStream_Add(DIOSTREAMCONFIG* diostreamCFG, DIOSTREAM* diostream)
{
  if(!diostreamCFG || !diostream)
    {
      return false;
    }

  return diostreams.Add(diostreamCFG, diostream);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::DIOStream_Delete(DIOSTREAMCONFIG* diostreamCFG)
* @brief      DIO stream delete
* @ingroup    DATAIO
* 
* @param[in]  diostreamCFG : Diostream configuration pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::DIOStream_Delete(DIOSTREAMCONFIG* diostreamCFG)
{
  if(!diostreamCFG)
    {
      return false;
    }

  DIOSTREAM* diostream = diostreams.Get(diostreamCFG);
  if(!diostream)
    {
      return false;
    }

  diostreams.Delete(diostreamCFG);

  GEN_DELETE diostreamCFG;
  GEN_DELETE diostream;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::DIOStream_DeleteAll()
* @brief      DIO stream GEN_DELETE all
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::DIOStream_DeleteAll()
{
  if(!diostreams.GetSize())
    {
      return false;
    }

  diostreams.DeleteKeyContents();
  diostreams.DeleteElementContents();
  
  diostreams.DeleteAll();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_CONNECTION* DIOCOREPROTOCOL_CONNECTIONSMANAGER::CreateConnection()
* @brief      Create connection
* @ingroup    DATAIO
* 
* @return     DIOCOREPROTOCOL_CONNECTION* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_CONNECTION* DIOCOREPROTOCOL_CONNECTIONSMANAGER::CreateConnection()
{  
  DIOCOREPROTOCOL_CONNECTION* protocol = GEN_NEW DIOCOREPROTOCOL_CONNECTION();

  return protocol;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL* DIOCOREPROTOCOL_CONNECTIONSMANAGER::CreateProtocol(DIOCOREPROTOCOL_CONNECTION* connection, DIOSTREAM* diostream)
* @brief      Create protocol
* @ingroup    DATAIO
* 
* @param[in]  connection : Connection pointer to use.
* @param[in]  diostream : Diostream pointer to use.
* 
* @return     DIOCOREPROTOCOL* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL* DIOCOREPROTOCOL_CONNECTIONSMANAGER::CreateProtocol(DIOCOREPROTOCOL_CONNECTION* connection, DIOSTREAM* diostream)
{  
  DIOCOREPROTOCOL* protocol = GEN_NEW DIOCOREPROTOCOL(&protocolCFG, diostream);

  return protocol;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::GenerateAuthenticationResponse(XBUFFER& autentication_challange, XBUFFER& autentication_response)
* @brief      Generate authentication response (shared F for this protocol definition). Override in the example manager.
* @ingroup    DATAIO
*
* @param[in]  autentication_challange : 32-byte challenge.
* @param[out] autentication_response : 32-byte response.
*
* @return     bool : true if the operation is successful; otherwise false.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::GenerateAuthenticationResponse(XBUFFER& autentication_challange, XBUFFER& autentication_response)
{
  if(autentication_challange.GetSize() != DIOCOREPROTOCOL_AUTHENTICATION_CHALLENGE_SIZE)
    {
      return false;
    }

  autentication_response.Empty();
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XMUTEX* DIOCOREPROTOCOL_CONNECTIONSMANAGER::UpdateClass_GetXMutex()
* @brief      update class  get Xmutex
* @ingroup    DATAIO
* 
* @return     XMUTEX* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XMUTEX* DIOCOREPROTOCOL_CONNECTIONSMANAGER::UpdateClass_GetXMutex()
{
  return updateclass_xmutex;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::UpdateClass_Serialize(DIOCOREPROTOCOL_MESSAGE* message, XSERIALIZABLE* classcontent)
* @brief      Update class serialize
* @ingroup    DATAIO
* 
* @param[in]  message : Message text.
* @param[in]  classcontent : Classcontent pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::UpdateClass_Serialize(DIOCOREPROTOCOL_MESSAGE* message, XSERIALIZABLE* classcontent)
{
  XBUFFER contentbinary;

  if(!message || !classcontent || !message->GetHeader() || !message->GetContent())
    {
      return false;
    }

  if(!DIOCOREPROTOCOL_SERIALIZATION::SerializeToBuffer(message->GetHeader()->GetSerializationFormat(), classcontent, contentbinary))
    {
      return false;
    }

  message->GetContent()->Empty();
  message->GetContent()->Add(contentbinary);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::UpdateClass_Deserialize(DIOCOREPROTOCOL_MESSAGE* message, XSERIALIZABLE* classcontent)
* @brief      Update class deserialize
* @ingroup    DATAIO
* 
* @param[in]  message : Message text.
* @param[in]  classcontent : Classcontent pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::UpdateClass_Deserialize(DIOCOREPROTOCOL_MESSAGE* message, XSERIALIZABLE* classcontent)
{
  if(!message || !classcontent || !message->GetHeader() || !message->GetContent())
    {
      return false;
    }

  return DIOCOREPROTOCOL_SERIALIZATION::DeserializeFromBuffer(message->GetHeader()->GetSerializationFormat(), classcontent, (*message->GetContent()));
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XVECTOR<DIOCOREPROTOCOL_CONNECTION*>* DIOCOREPROTOCOL_CONNECTIONSMANAGER::Connections_GetAll()
* @brief      Connections get all
* @ingroup    DATAIO
* 
* @return     XVECTOR<DIOCOREPROTOCOL_CONNECTION*>* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XVECTOR<DIOCOREPROTOCOL_CONNECTION*>* DIOCOREPROTOCOL_CONNECTIONSMANAGER::Connections_GetAll()
{
  return &connections;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XMUTEX* DIOCOREPROTOCOL_CONNECTIONSMANAGER::Connections_GetXMutex()
* @brief      Connections get X mutex
* @ingroup    DATAIO
* 
* @return     XMUTEX* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XMUTEX* DIOCOREPROTOCOL_CONNECTIONSMANAGER::Connections_GetXMutex()
{
  return connections_delete_xmutex;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_CONNECTION* DIOCOREPROTOCOL_CONNECTIONSMANAGER::Connections_Add(DIOSTREAM* diostream)
* @brief      Connections add
* @ingroup    DATAIO
* 
* @param[in]  diostream : Diostream pointer to use.
* 
* @return     DIOCOREPROTOCOL_CONNECTION* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_CONNECTION* DIOCOREPROTOCOL_CONNECTIONSMANAGER::Connections_Add(DIOSTREAM* diostream)
{
  if(!diostream)
    {
      return NULL;
    }

  DIOCOREPROTOCOL_CONNECTION* connection = Connections_Get(diostream);
  if(connection)
    {
      // Same DIOSTREAM already has a connection entry — never Add() again (duplicate
      // vector slots caused double Update/hello and identical UUID rows in the UI).
      if(connection->Status_Get() == DIOCOREPROTOCOL_CONNECTION_STATUS_DISCONNECTED)
        {
          Connections_Delete(connection);
          connection = NULL;
        }
       else
        {
          return connection;
        }
    }

  connection = CreateConnection();
  if(!connection)
    {
      return NULL;
    }

  connection->SetConnectionsManager(this);

  if(connections_delete_xmutex)
    {
      connections_delete_xmutex->Lock();
    }

  connections.Add(connection);

  if(connections_delete_xmutex)
    {
      connections_delete_xmutex->UnLock();
    }

  return connection;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_CONNECTION* DIOCOREPROTOCOL_CONNECTIONSMANAGER::Connections_Get(DIOSTREAM* diostream)
* @brief      Connections get
* @ingroup    DATAIO
* 
* @param[in]  diostream : Diostream pointer to use.
* 
* @return     DIOCOREPROTOCOL_CONNECTION* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_CONNECTION* DIOCOREPROTOCOL_CONNECTIONSMANAGER::Connections_Get(DIOSTREAM* diostream)
{ 
  if(!connections.GetSize())
    {
      return NULL;
    }

  if(connections_delete_xmutex)
    {
      connections_delete_xmutex->Lock();
    }

  for(XDWORD c=0; c<connections.GetSize(); c++)
    {
      DIOCOREPROTOCOL_CONNECTION* connection = connections.Get(c);
      if(connection && connection->GetCoreProtocol() &&
         (connection->GetCoreProtocol()->GetDIOStream() == diostream))
        {
          if(connections_delete_xmutex)
            {
              connections_delete_xmutex->UnLock();
            }

          return connection;
        }
    }

  if(connections_delete_xmutex)
    {
      connections_delete_xmutex->UnLock();
    }

  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_CONNECTION* DIOCOREPROTOCOL_CONNECTIONSMANAGER::Connections_Get(XDWORD index)
* @brief      Connections get
* @ingroup    DATAIO
* 
* @param[in]  index : Index value.
* 
* @return     DIOCOREPROTOCOL_CONNECTION* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_CONNECTION* DIOCOREPROTOCOL_CONNECTIONSMANAGER::Connections_Get(XDWORD index)
{ 
  DIOCOREPROTOCOL_CONNECTION* connection = NULL;

  if(!connections.GetSize())
    {
      return NULL;
    }

  if(connections_delete_xmutex)
    {
      connections_delete_xmutex->Lock();
    }

  connection = connections.Get(index);
  
  if(connections_delete_xmutex)
    {
      connections_delete_xmutex->UnLock();
    }

  return connection;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::Connections_Delete(DIOCOREPROTOCOL_CONNECTION* connection)
* @brief      Connections delete
* @ingroup    DATAIO
* 
* @param[in]  connection : Connection pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::Connections_Delete(DIOCOREPROTOCOL_CONNECTION* connection)
{
  if(!connection)
    {
      return false;
    }

  if(connections_delete_xmutex)
    {
      connections_delete_xmutex->Lock();
    }

  connections.Delete(connection);
  GEN_DELETE connection;

  if(connections_delete_xmutex)
    {
      connections_delete_xmutex->UnLock();
    }
  
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::Connections_DeleteAllDisconnected()
* @brief      Connections GEN_DELETE all disconnected
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::Connections_DeleteAllDisconnected()
{
  if(!connections.GetSize())
    {
      return false;
    }

  int index = 0;

  if(connections_delete_xmutex)
    {
      connections_delete_xmutex->Lock();
    }

  do{ DIOCOREPROTOCOL_CONNECTION* connection = connections.Get(index);
      if(connection)  
        {
          if(connection->Status_Get() == DIOCOREPROTOCOL_CONNECTION_STATUS_DISCONNECTED)
            {
              DIOCOREPROTOCOL*      coreprotocol = connection->GetCoreProtocol();
              DIOCOREPROTOCOL_CFG*  protocolcfg  = coreprotocol ? coreprotocol->GetProtocolCFG() : NULL;
              XTIMER*               statustimer  = connection->GetXTimerStatus();

              if(!protocolcfg || !statustimer)
                {
                  connections.Delete(connection);
                  GEN_DELETE connection;
                  continue;
                }

              if(statustimer->GetMeasureSeconds() >= protocolcfg->GetTimeToEliminateConnectionDisconnect())
                {
                  connections.Delete(connection);
                  GEN_DELETE connection;

                  continue;
                }
            }

          index++;
        }

    } while(index < connections.GetSize());


  if(connections_delete_xmutex)
    {
      connections_delete_xmutex->UnLock();
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::Connections_DeleteAll()
* @brief      Connections GEN_DELETE all
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::Connections_DeleteAll()
{
  if(!connections.GetSize())
    {
      return false;
    }

  if(connections_delete_xmutex)
    {
      connections_delete_xmutex->Lock();
    }
  
 
  int index = 0;

  do{ DIOCOREPROTOCOL_CONNECTION* connection = connections.Get(index);
      if(connection)  
        {
          connection->RemoteDisconnect();

          index++;
        }

    } while(index < connections.GetSize());

  connections.DeleteContents();
  connections.DeleteAll();

  if(connections_delete_xmutex)
    {
      connections_delete_xmutex->UnLock();
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::CreateIDMachine(XUUID& ID)
* @brief      Create ID machine
* @ingroup    DATAIO
* 
* @param[in]  ID : Identifier to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::CreateIDMachine(XUUID& ID)
{ 
  XSTRING   origin; 
  XBUFFER   originbuffer; 
  HASHSHA2* sha2        = NULL;
  XBUFFER*  result      = NULL;

  ID.Empty();

  GEN_XSYSTEM.GetOperativeSystemID(origin);
  
  origin.AddFormat(NL(" %s"), GEN_XSYSTEM.GetBIOSSerialNumber()->Get());
  origin.AddFormat(NL(" %s"), GEN_XSYSTEM.GetCPUSerialNumber()->Get());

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
* @fn         bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::Connections_ReadMessages()
* @brief      Connections read messages
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::Connections_ReadMessages()
{
  if(!connections.GetSize())
    {
      return false;
    }

  int index = 0;

  do{ DIOCOREPROTOCOL_CONNECTION* connection = connections.Get(index);
      if(connection)  
        {  
          if(connection->Status_IsOperational())
            {              
              if(connection->GetCoreProtocol())
                {          
                  DIOCOREPROTOCOL_MESSAGES* messages = connection->Messages_GetAll();
                  if(messages)
                    {
                      int indexmsg = 0;
   
                      while(indexmsg < messages->GetAll()->GetSize())
                        {
                          DIOCOREPROTOCOL_MESSAGE* message[2] = { NULL, NULL };

                          message[0] = messages->GetAll()->GetKey(indexmsg);
                          message[1] = messages->GetAll()->GetElement(indexmsg);
                          
                          if(message[0])
                            {
                              if(!message[0]->IsConsumed())
                                {
                                  if(message[0]->GetHeader()->GetMessageType() == DIOCOREPROTOCOL_HEADER_MESSAGETYPE_REQUEST) 
                                    {                                                                             
                                      switch(message[0]->GetHeader()->GetOperation())
                                        {
                                          case DIOCOREPROTOCOL_HEADER_OPERATION_UNKNOWN         : break;

                                          case DIOCOREPROTOCOL_HEADER_OPERATION_COMMAND         : if(Received_AllCommandMessages(connection, message[0]))
                                                                                                    {                                                                                                       
                                                                                                      message[1] = messages->GetAll()->GetElement(indexmsg);                                                                                     
                                                                                                      if(message[1]) 
                                                                                                        {
                                                                                                          message[1]->SetIsConsumed(true);                                                                                                  
                                                                                                        }
                                                                                                    }

                                                                                                  // Test show message status
                                                                                                  // messages->ShowDebug(connection->IsServer());                                                                                              
                                                                                                  break;

                                          
                                          case DIOCOREPROTOCOL_HEADER_OPERATION_UPDATECLASS     : if(Received_AllUpdateClassMessages(connection, message[0]))
                                                                                                    {                                                                                                       
                                                                                                      message[1] = messages->GetAll()->GetElement(indexmsg);                                                                                     
                                                                                                      if(message[1]) 
                                                                                                        {
                                                                                                          message[1]->SetIsConsumed(true);                                                                                                  
                                                                                                        }
                                                                                                    }

                                                                                                  // Test show message status
                                                                                                  // messages->ShowDebug(connection->IsServer());                                                                                              
                                                                                                  break;

                                          case DIOCOREPROTOCOL_HEADER_OPERATION_ASKUPDATECLASS  : if(Received_AllAskUpdateClassMessages(connection, message[0]))
                                                                                                    {                                                                                                       
                                                                                                      message[1] = messages->GetAll()->GetElement(indexmsg);                                                                                     
                                                                                                      if(message[1]) 
                                                                                                        {
                                                                                                          message[1]->SetIsConsumed(true);                                                                                                  
                                                                                                        }
                                                                                                    }

                                                                                                  // Test show message status
                                                                                                  // messages->ShowDebug(connection->IsServer());                                                                                              
                                                                                                  break;

#ifdef DIO_COREPROTOCOL_FILETRANSFER_ACTIVE
                                          case DIOCOREPROTOCOL_HEADER_OPERATION_FILESEND         : if(Received_AllFileSendMessages(connection, message[0]))
                                                                                                    {
                                                                                                      message[1] = messages->GetAll()->GetElement(indexmsg);
                                                                                                      if(message[1])
                                                                                                        {
                                                                                                          message[1]->SetIsConsumed(true);
                                                                                                        }
                                                                                                    }
                                                                                                  break;

                                          case DIOCOREPROTOCOL_HEADER_OPERATION_FILEASK          : if(Received_AllFileAskMessages(connection, message[0]))
                                                                                                    {
                                                                                                      message[1] = messages->GetAll()->GetElement(indexmsg);
                                                                                                      if(message[1])
                                                                                                        {
                                                                                                          message[1]->SetIsConsumed(true);
                                                                                                        }
                                                                                                    }
                                                                                                  break;
#endif

#ifdef DIO_COREPROTOCOL_MEDIAFRAME_ACTIVE
                                          case DIOCOREPROTOCOL_HEADER_OPERATION_FRAMESEND        : if(Received_AllFrameSendMessages(connection, message[0]))
                                                                                                    {
                                                                                                      message[1] = messages->GetAll()->GetElement(indexmsg);
                                                                                                      if(message[1])
                                                                                                        {
                                                                                                          message[1]->SetIsConsumed(true);
                                                                                                        }
                                                                                                    }
                                                                                                  break;
#endif

                                                                                   default      : break; 
                                        }                                       
                                    }
                                }
                            }
                             
                          indexmsg++;
                        }                                      
                    }
                }
            }
            
          index++;
        }

    } while(index < connections.GetSize());

   
  // -----------------------------------------------------------------------------------------------
  // Delete consumed messages
                      
  index = 0;

  do{ DIOCOREPROTOCOL_CONNECTION* connection = connections.Get(index);
      if(connection)  
        {  
          if(connection->Status_IsOperational())
            {        
              DIOCOREPROTOCOL_MESSAGES* messages = connection->Messages_GetAll();
              if(messages)
                {
                  messages->DeleteConsumedPairs();
                }
            }

          index++;
        }

    } while(index < connections.GetSize());

  // -----------------------------------------------------------------------------------------------
  
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::Received_AllCommandMessages(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL_MESSAGE* message)
* @brief      Received all command messages
* @ingroup    DATAIO
* 
* @param[in]  connection : Connection pointer to use.
* @param[in]  message : Message text.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::Received_AllCommandMessages(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL_MESSAGE* message)
{
  if(!connection)
    {
      return false;
    }  

  if(!message)
    {
      return false;
    }

  if(message->GetHeader()->GetOperation() != DIOCOREPROTOCOL_HEADER_OPERATION_COMMAND)
    {
      return false;
    }

  DIOCOREPROTOCOL* protocol = connection->GetCoreProtocol();
  if(!protocol)
    {
      return false;
    }

  connection->Mutex_Activate(connection->GetInsideCommandMutex(), true);
  
  bool managermessage = false;
  bool status         = false;
    
  if(!managermessage)
    {   
      if(!message->GetHeader()->GetOperationParam()->Compare(protocol->Commands_Get(DIOCOREPROTOCOL_COMMAND_TYPE_HEARTBEAT), true))
        {         
          message->SetIsConsumed(true); 

          connection->SetHeartBetsCounter(0);    
          connection->SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_READY);
      
          status = connection->Command_Do(message->GetHeader()->GetIDMessage(), DIOCOREPROTOCOL_COMMAND_TYPE_HEARTBEAT);
          if(status)
            {
              managermessage = true;      
            }
        }
    }
  
  if(!managermessage)
    {     
      if(!message->GetHeader()->GetOperationParam()->Compare(protocol->Commands_Get(DIOCOREPROTOCOL_COMMAND_TYPE_DISCONNECT), true))
        {         
          message->SetIsConsumed(true);           
          status = connection->SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED);
          if(status)
            {
              managermessage = true;      
            }                      
        }
    }
  
  if(!managermessage)
    {
      status = Received_AdditionalCommandMessages(connection, message);
    }
   else
    {
      status = true;
    }

  connection->Mutex_Activate(connection->GetInsideCommandMutex(), false);

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::Received_AdditionalCommandMessages(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL_MESSAGE* message)
* @brief      Received additional command messages
* @ingroup    DATAIO
* 
* @param[in]  connection : Connection pointer to use.
* @param[in]  message : Message text.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::Received_AdditionalCommandMessages(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL_MESSAGE* message)
{
  bool status = false;

  if(!connection)
    {
      return false;
    }

  if(!message)
    {
      return false;
    }

  DIOCOREPROTOCOL* protocol = connection->GetCoreProtocol();
  if(!protocol)
    {
      return false;
    }

  for(XDWORD c=DIOCOREPROTOCOL_COMMAND_TYPE_LASTINTERNAL;  c<protocol->Commands_GetAll()->GetSize()+1; c++)
    {
      if(!message->GetHeader()->GetOperationParam()->Compare(protocol->Commands_Get(c), true))
        { 
          DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT xevent(this, DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_COMMANDRESPONSE);
          xevent.SetConnection(connection);
          xevent.SetMsg(message);
                      
          status = PostEvent(&xevent);  

          message->SetIsConsumed(true);     

          connection->SetHeartBetsCounter(0);    
          connection->SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_READY);   

          if(status)
            {     
              if(!xevent.GetContentResponseBuffer()->IsEmpty())
                {
                  status = connection->Command_Do(message->GetHeader()->GetIDMessage(), c, xevent.GetContentResponseBuffer());       
                }
               else
                {
                  if(!xevent.GetContentResponseString()->IsEmpty())
                    {
                      status = connection->Command_Do(message->GetHeader()->GetIDMessage(), c, xevent.GetContentResponseString()); 
                    }
                   else
                    {
                      status = connection->Command_Do(message->GetHeader()->GetIDMessage(), c, xevent.GetContentResponseXFileJSON());                     
                    } 
                }   
            }
        }
    }

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::Received_AllUpdateClassMessages(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL_MESSAGE* message)
* @brief      Received all update class messages
* @ingroup    DATAIO
* 
* @param[in]  connection : Connection pointer to use.
* @param[in]  message : Message text.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::Received_AllUpdateClassMessages(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL_MESSAGE* message)
{
 if(!connection)
    {
      return false;
    }  

  if(!message)
    {
      return false;
    }

  if(message->GetHeader()->GetOperation() != DIOCOREPROTOCOL_HEADER_OPERATION_UPDATECLASS)
    {
      return false;
    }

  DIOCOREPROTOCOL* protocol = connection->GetCoreProtocol();
  if(!protocol)
    {
      return false;
    }
  
  bool managermessage = false;
  bool status         = false;


  for(XDWORD c=0; c<protocol->UpdateClass_GetAll()->GetSize(); c++)
    {
      DIOCOREPROTOCOL_UPDATECLASS* updateclass = protocol->UpdateClass_GetAll()->Get(c);
      if(updateclass)
        {    
          if(!message->GetHeader()->GetOperationParam()->Compare(updateclass->GetClassName()->Get(), true))
            { 
              DIOCOREPROTOCOL_UPDATECLASSCONFIRM confirm;
              XBUFFER                            response;

              message->SetIsConsumed(true);

              connection->SetHeartBetsCounter(0);    
              connection->SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_READY); 

              if(updateclass->GetClassPtr() && message->GetContent())
                {
                  DIOCOREPROTOCOL_SERIALIZATION::DeserializeFromBuffer(message->GetHeader()->GetSerializationFormat(), updateclass->GetClassPtr(), (*message->GetContent()));

                  confirm.SetStatus(true);

                  if(DIOCOREPROTOCOL_SERIALIZATION::SerializeToBuffer(message->GetHeader()->GetSerializationFormat(), &confirm, response))
                    {
                      status = connection->UpdateClass_Do(message->GetHeader()->GetIDMessage(), message->GetHeader()->GetOperationParam()->Get(), &response);
                      if(status)
                        {
                          managermessage = true;
                        }
                    }
                }
            }
        }
    }

  if(!managermessage)
    {
      status = Received_AdditionalUpdateClassMessages(connection, message);
    }
   else
    {
      status = true;
    }
 
  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::Received_AdditionalUpdateClassMessages(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL_MESSAGE* message)
* @brief      Received additional update class messages
* @ingroup    DATAIO
* 
* @param[in]  connection : Connection pointer to use.
* @param[in]  message : Message text.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::Received_AdditionalUpdateClassMessages(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL_MESSAGE* message)
{ 
  bool status = false;

  if(!connection)
    {
      return false;
    }  

  if(!message)
    {
      return false;
    }
 
  if(message->GetHeader()->GetOperation() == DIOCOREPROTOCOL_HEADER_OPERATION_UPDATECLASS)
    {
      DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT xevent(this, DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_UPDATECLASS);
      xevent.SetConnection(connection);
      xevent.SetMsg(message);
                      
      status = PostEvent(&xevent);       

      message->SetIsConsumed(true);

      connection->SetHeartBetsCounter(0);    
      connection->SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_READY);  

      if(status)
        {     
          DIOCOREPROTOCOL_UPDATECLASSCONFIRM confirm;
          XBUFFER                            response;

          confirm.SetStatus(true);

          if(DIOCOREPROTOCOL_SERIALIZATION::SerializeToBuffer(message->GetHeader()->GetSerializationFormat(), &confirm, response))
            {
              status = connection->UpdateClass_Do(message->GetHeader()->GetIDMessage(), message->GetHeader()->GetOperationParam()->Get(), &response);
            }          
        }           
    }

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::Received_AllAskUpdateClassMessages(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL_MESSAGE* message)
* @brief      Received all ask update class messages
* @ingroup    DATAIO
* 
* @param[in]  connection : Connection pointer to use.
* @param[in]  message : Message text.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::Received_AllAskUpdateClassMessages(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL_MESSAGE* message)
{
  if(!connection)
    {
      return false;
    }  

  if(!message)
    {
      return false;
    }

  if(message->GetHeader()->GetOperation() != DIOCOREPROTOCOL_HEADER_OPERATION_ASKUPDATECLASS)
    {
      return false;
    }

  DIOCOREPROTOCOL* protocol = connection->GetCoreProtocol();
  if(!protocol)
    {
      return false;
    }
  
  bool managermessage = false;
  bool status         = false;

  for(XDWORD c=0; c<protocol->UpdateClass_GetAll()->GetSize(); c++)
    {
      DIOCOREPROTOCOL_UPDATECLASS* updateclass = protocol->UpdateClass_GetAll()->Get(c);
      if(updateclass)
        {      
          if(!message->GetHeader()->GetOperationParam()->Compare(updateclass->GetClassName()->Get(), true))
            {
              message->SetIsConsumed(true);

              connection->SetHeartBetsCounter(0);    
              connection->SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_READY); 

              XBUFFER response;

              if(updateclass->GetClassPtr() && DIOCOREPROTOCOL_SERIALIZATION::SerializeToBuffer(message->GetHeader()->GetSerializationFormat(), updateclass->GetClassPtr(), response))
                {
                  status = connection->UpdateClass_Do(message->GetHeader()->GetIDMessage(), message->GetHeader()->GetOperationParam()->Get(), &response);
                }
              if(status)
                {                                    
                  managermessage = true;      
                }         
            }    
        }
    }

  if(!managermessage)
    {
      status = Received_AdditionalAskUpdateClassMessages(connection, message);
    }
   else
    {
      status = true;
    }
 
  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::Received_AdditionalAskUpdateClassMessages(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL_MESSAGE* message)
* @brief      Received additional ask update class messages
* @ingroup    DATAIO
* 
* @param[in]  connection : Connection pointer to use.
* @param[in]  message : Message text.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::Received_AdditionalAskUpdateClassMessages(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL_MESSAGE* message)
{ 
  bool status = false;

  if(!connection)
    {
      return false;
    }  

  if(!message)
    {
      return false;
    }
 
  if(message->GetHeader()->GetOperation() == DIOCOREPROTOCOL_HEADER_OPERATION_ASKUPDATECLASS)
    {
      DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT xevent(this, DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_ASKUPDATECLASS);
      xevent.SetConnection(connection);
      xevent.SetMsg(message);
                      
      status = PostEvent(&xevent);       

      message->SetIsConsumed(true);

      connection->SetHeartBetsCounter(0);    
      connection->SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_READY);  

      if(status)
        {     
          status = connection->UpdateClass_Do(message->GetHeader()->GetIDMessage(), message->GetHeader()->GetOperationParam()->Get(), message->GetContent());          
        }           
    }

  return status;
}


#ifdef DIO_COREPROTOCOL_FILETRANSFER_ACTIVE
/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::FileTransfer_Allow(DIOCOREPROTOCOL_CONNECTION* connection, bool isask, XSTRING& origin, XSTRING& destination)
* @brief      File transfer allow
* @ingroup    DATAIO
* 
* @param[in]  connection : Connection pointer to use.
* @param[in]  isask : True when handling FILEASK.
* @param[in]  origin : Origin path.
* @param[in]  destination : Destination path.
* 
* @return     bool : true if the transfer is allowed; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::FileTransfer_Allow(DIOCOREPROTOCOL_CONNECTION* connection, bool isask, XSTRING& origin, XSTRING& destination)
{
  (void)connection;
  (void)isask;

  if(destination.IsEmpty())
    {
      return false;
    }

  if(origin.Find(NL(".."), false) != XSTRING_NOTFOUND)
    {
      return false;
    }

  if(destination.Find(NL(".."), false) != XSTRING_NOTFOUND)
    {
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::FileTransfer_SendConfirm(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL_MESSAGE* message, bool isask, bool status, XCHAR* error)
* @brief      File transfer send confirm
* @ingroup    DATAIO
* 
* @param[in]  connection : Connection pointer to use.
* @param[in]  message : Message pointer to use.
* @param[in]  isask : True when confirming FILEASK.
* @param[in]  status : Confirm status.
* @param[in]  error : Optional error text.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::FileTransfer_SendConfirm(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL_MESSAGE* message, bool isask, bool status, XCHAR* error)
{
  DIOCOREPROTOCOL_FILETRANSFERCONFIRM confirm;
  XBUFFER                             response;

  if(!connection || !message || !message->GetHeader())
    {
      return false;
    }

  confirm.SetStatus(status);
  if(error)
    {
      confirm.GetError()->Set(error);
      XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[DIO Core Protocol] FileTransfer confirm error: %s"), error);
    }
   else
    {
      XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, NL("[DIO Core Protocol] FileTransfer confirm ok (isask=%d)"), isask?1:0);
    }

  if(!DIOCOREPROTOCOL_SERIALIZATION::SerializeToBuffer(message->GetHeader()->GetSerializationFormat(), &confirm, response))
    {
      return false;
    }

  if(isask)
    {
      return connection->File_Ask(message->GetHeader()->GetIDMessage(), &response);
    }

  return connection->File_Send(message->GetHeader()->GetIDMessage(), &response);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::Received_AllFileSendMessages(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL_MESSAGE* message)
* @brief      Received all file send messages
* @ingroup    DATAIO
* 
* @param[in]  connection : Connection pointer to use.
* @param[in]  message : Message pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::Received_AllFileSendMessages(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL_MESSAGE* message)
{
  DIOCOREPROTOCOL_FILETRANSFER transfer;
  XBUFFER                      content;
  XDWORD                       crc32   = 0;
  XDWORD                       maxsize = protocolCFG.GetMaxFileSize();
  bool                         status  = false;

  if(!connection || !message || !message->GetHeader() || !message->GetContent())
    {
      return false;
    }

  if(message->GetHeader()->GetOperation() != DIOCOREPROTOCOL_HEADER_OPERATION_FILESEND)
    {
      return false;
    }

  message->SetIsConsumed(true);
  connection->SetHeartBetsCounter(0);
  connection->SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_READY);

  content.CopyFrom((*message->GetContent()));

  if(!transfer.DeserializeEnvelope(content))
    {
      return FileTransfer_SendConfirm(connection, message, false, false, NL("invalid envelope"));
    }

  if(!FileTransfer_Allow(connection, false, (*transfer.GetOrigin()), (*transfer.GetDestination())))
    {
      return FileTransfer_SendConfirm(connection, message, false, false, NL("not allowed"));
    }

  if(transfer.GetFileData()->GetSize() > maxsize)
    {
      return FileTransfer_SendConfirm(connection, message, false, false, NL("maxfilesize"));
    }

  if(transfer.GetFileSize() && (transfer.GetFileSize() != transfer.GetFileData()->GetSize()))
    {
      return FileTransfer_SendConfirm(connection, message, false, false, NL("size mismatch"));
    }

  if(!DIOCOREPROTOCOL_FILETRANSFER::CalculeCRC32((*transfer.GetFileData()), crc32) || (crc32 != transfer.GetCRC32()))
    {
      return FileTransfer_SendConfirm(connection, message, false, false, NL("crc mismatch"));
    }

  if(!DIOCOREPROTOCOL_FILETRANSFER::WriteBufferToFile(transfer.GetDestination()->Get(), (*transfer.GetFileData())))
    {
      return FileTransfer_SendConfirm(connection, message, false, false, NL("write failed"));
    }

  {
    DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT xevent(this, DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_FILETRANSFER);
    xevent.SetConnection(connection);
    xevent.SetMsg(message);
    PostEvent(&xevent);
  }

  return FileTransfer_SendConfirm(connection, message, false, true, NULL);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::Received_AllFileAskMessages(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL_MESSAGE* message)
* @brief      Received all file ask messages
* @ingroup    DATAIO
* 
* @param[in]  connection : Connection pointer to use.
* @param[in]  message : Message pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::Received_AllFileAskMessages(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL_MESSAGE* message)
{
  DIOCOREPROTOCOL_FILETRANSFER request;
  DIOCOREPROTOCOL_FILETRANSFER response;
  XBUFFER                      content;
  XBUFFER                      envelope;
  XDWORD                       crc32   = 0;
  XDWORD                       maxsize = protocolCFG.GetMaxFileSize();
  bool                         status  = false;

  if(!connection || !message || !message->GetHeader() || !message->GetContent())
    {
      return false;
    }

  if(message->GetHeader()->GetOperation() != DIOCOREPROTOCOL_HEADER_OPERATION_FILEASK)
    {
      return false;
    }

  message->SetIsConsumed(true);
  connection->SetHeartBetsCounter(0);
  connection->SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_READY);

  content.CopyFrom((*message->GetContent()));

  if(!request.DeserializeEnvelope(content))
    {
      return FileTransfer_SendConfirm(connection, message, true, false, NL("invalid envelope"));
    }

  if(!FileTransfer_Allow(connection, true, (*request.GetOrigin()), (*request.GetDestination())))
    {
      return FileTransfer_SendConfirm(connection, message, true, false, NL("not allowed"));
    }

  if(!DIOCOREPROTOCOL_FILETRANSFER::ReadFileToBuffer(request.GetOrigin()->Get(), (*response.GetFileData())))
    {
      return FileTransfer_SendConfirm(connection, message, true, false, NL("read failed"));
    }

  if(response.GetFileData()->GetSize() > maxsize)
    {
      return FileTransfer_SendConfirm(connection, message, true, false, NL("maxfilesize"));
    }

  response.GetOrigin()->Set(request.GetOrigin()->Get());
  response.GetDestination()->Set(request.GetDestination()->Get());
  response.SetFileSize(response.GetFileData()->GetSize());

  if(!DIOCOREPROTOCOL_FILETRANSFER::CalculeCRC32((*response.GetFileData()), crc32))
    {
      return FileTransfer_SendConfirm(connection, message, true, false, NL("crc failed"));
    }

  response.SetCRC32(crc32);

  if(!response.SerializeEnvelope(envelope))
    {
      return FileTransfer_SendConfirm(connection, message, true, false, NL("serialize failed"));
    }

  XTRACE_PRINTCOLOR(XTRACE_COLOR_BLUE, NL("[DIO Core Protocol] File_Ask response envelope %u bytes (file %u)"), envelope.GetSize(), response.GetFileData()->GetSize());

  {
    DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT xevent(this, DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_FILETRANSFER);
    xevent.SetConnection(connection);
    xevent.SetMsg(message);
    PostEvent(&xevent);
  }

  // Async chunked TX: ThreadConnections stays free; gaps between chunks allow heartbeats.
  return FileAskResponse_Queue(connection, message->GetHeader()->GetIDMessage(), envelope);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::FileAskResponse_Queue(DIOCOREPROTOCOL_CONNECTION* connection, XUUID* id_message, XBUFFER& envelope)
* @brief      Queue File_Ask response for async chunked send
* @ingroup    DATAIO
*
* @param[in]  connection : Connection pointer to use.
* @param[in]  id_message : Response message id.
* @param[in]  envelope : Serialized response envelope.
*
* @return     bool : true if queued.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::FileAskResponse_Queue(DIOCOREPROTOCOL_CONNECTION* connection, XUUID* id_message, XBUFFER& envelope)
{
  if(!connection || !id_message || !fileask_response_xmutex || !fileask_response_xthread)
    {
      return false;
    }

  bool status = false;

  fileask_response_xmutex->Lock();

  if(!fileask_response_pending)
    {
      fileask_response_connection = connection;
      fileask_response_id.CopyFrom((*id_message));
      fileask_response_envelope.CopyFrom(envelope);
      fileask_response_pending = true;
      status = true;
    }

  fileask_response_xmutex->UnLock();

  if(!status)
    {
      XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[DIO Core Protocol] File_Ask response queue busy"));
    }

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOCOREPROTOCOL_CONNECTIONSMANAGER::ThreadFileAskResponse(void* param)
* @brief      Thread file ask response
* @ingroup    DATAIO
*
* @param[in]  param : Manager pointer.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CONNECTIONSMANAGER::ThreadFileAskResponse(void* param)
{
  DIOCOREPROTOCOL_CONNECTIONSMANAGER* connectionsmanager = (DIOCOREPROTOCOL_CONNECTIONSMANAGER*)param;
  if(!connectionsmanager)
    {
      return;
    }

  if(connectionsmanager->leavingactive)
    {
      return;
    }

  DIOCOREPROTOCOL_CONNECTION* connection = NULL;
  XUUID                       id_message;
  XBUFFER                     envelope;
  bool                        havejob    = false;

  if(connectionsmanager->fileask_response_xmutex)
    {
      connectionsmanager->fileask_response_xmutex->Lock();

      if(connectionsmanager->fileask_response_pending)
        {
          connection = connectionsmanager->fileask_response_connection;
          id_message.CopyFrom(connectionsmanager->fileask_response_id);
          envelope.CopyFrom(connectionsmanager->fileask_response_envelope);

          connectionsmanager->fileask_response_pending    = false;
          connectionsmanager->fileask_response_connection = NULL;
          connectionsmanager->fileask_response_envelope.Empty();
          havejob = true;
        }

      connectionsmanager->fileask_response_xmutex->UnLock();
    }

  if(havejob && connection)
    {
      connection->File_Ask(&id_message, &envelope);
    }
  else if(connectionsmanager->fileask_response_xthread)
    {
      connectionsmanager->fileask_response_xthread->Wait(50);
    }
}
#endif /* DIO_COREPROTOCOL_FILETRANSFER_ACTIVE */


#ifdef DIO_COREPROTOCOL_MEDIAFRAME_ACTIVE
/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::Received_AllFrameSendMessages(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL_MESSAGE* message)
* @brief      Received media frame (no confirm; latest-wins store + event)
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::Received_AllFrameSendMessages(DIOCOREPROTOCOL_CONNECTION* connection, DIOCOREPROTOCOL_MESSAGE* message)
{
  DIOCOREPROTOCOL_MEDIAFRAME frame;

  if(!connection || !message || !message->GetHeader() || !message->GetContent())
    {
      return false;
    }

  if(message->GetHeader()->GetOperation() != DIOCOREPROTOCOL_HEADER_OPERATION_FRAMESEND)
    {
      return false;
    }

  message->SetIsConsumed(true);
  connection->SetHeartBetsCounter(0);

  // Deserialize consumes the envelope. The message is marked consumed below,
  // so the extra full-frame copy is unnecessary on the receive path.
  if(!frame.DeserializeEnvelope((*message->GetContent())))
    {
      return false;
    }

  connection->MediaFrame_StoreLast(frame);

  {
    DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT xevent(this, DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_MEDIAFRAME);
    xevent.SetConnection(connection);
    xevent.SetMsg(message);
    PostEvent(&xevent);
  }

  return true;
}
#endif /* DIO_COREPROTOCOL_MEDIAFRAME_ACTIVE */


/**-------------------------------------------------------------------------------------------------------------------
* 
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::GenerateResponseUpdateClass(XFILEJSON& xfileJSON, bool statusresponse)
* @brief      Generate response update class
* @ingroup    DATAIO
* 
* @param[in]  xfileJSON : Xfile JSON value.
* @param[in]  statusresponse : Statusresponse value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::GenerateResponseUpdateClass(XFILEJSON& xfileJSON, bool statusresponse)
{
  XFILEJSONOBJECT*  root;

  xfileJSON.DeleteAllLines();
  xfileJSON.DeleteAllObjects();
         
  root = xfileJSON.GetRoot();
  if(!root)
    {
      root = GEN_NEW XFILEJSONOBJECT();
      if(!root) 
        {
          return false;
        }

      xfileJSON.SetRoot(root);
    }

  XFILEJSON_ADDVALUE(root, DIOCOREPROTOCOL_UPDATECLASS_CONFIRM_PARAM, (bool*)statusresponse);   

  return true;         
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::ManagerUpdateClasses()
* @brief      manager update class
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::ManagerUpdateClasses()
{
  if(!GetProtocolCFG())
    {
      return false;
    }  

  if(GetProtocolCFG()->GetIsServer())
    {
      return false;
    }

  if(updateclass_xmutex)
    {
      updateclass_xmutex->Lock();
    }
 
  for(int c=0; c<connections.GetSize(); c++)
    {  
      DIOCOREPROTOCOL_CONNECTION* connection = connections.Get(c);
      if(connection)  
        {                                                    
          if(!connection->Status_IsOperational())
            {       
              continue;
            }
            
          DIOCOREPROTOCOL* protocol = connection->GetCoreProtocol();
          if(!protocol)
            {    
              continue;
            }

          if(connection->Mutex_IsActive(connection->GetInsideCommandMutex()))
            {
              continue;
            }

          // Do not push UpdateClass while File_*/chunked TX or RX is in progress.
          if(connection->Channel_IsBusyTraffic())
            {
              continue;
            }

          bool initials_failed = false;
                                    
          for(XDWORD d=0; d<protocol->UpdateClass_GetAll()->GetSize(); d++)
            {
              bool needtoupdate = false;

              DIOCOREPROTOCOL_UPDATECLASS* updateclass = protocol->UpdateClass_GetAll()->Get(d);
              if(!updateclass)     
                {                  
                  continue;        
                }
          
              if(!connection->CompletedInitialUpdateClasses() && updateclass->RequieredInitialUpdate())
                {
                  updateclass->GetClassPtr()->HasBeenChanged();
                  needtoupdate = true;               
                }              

              if(!needtoupdate)
                {
                  if(updateclass->GetTimeToUpdate())
                    {
                      if(updateclass->GetTimerLastUpdate()->GetMeasureSeconds() >= updateclass->GetTimeToUpdate())
                        {
                          needtoupdate = true;                                     
                        }   
                    }
                }

              if(!needtoupdate)
                {                                                                          
                  if(updateclass->IsFlag(DIOCOREPROTOCOL_UPDATECLASS_FLAG_FORCHANGE))
                    {  
                      if(updateclass->GetClassPtr())
                        {
                          if(!updateclass->GetClassPtr()->HasBeenChanged())
                            {
                              needtoupdate = false;    
                            }
                           else
                            {                      
                              needtoupdate = true;  
                            }           
                        }
                    } 
                }
                                         
              if(needtoupdate)
                {                                                             
                  bool   status;
                  XDWORD rpctimeout = GetProtocolCFG()->GetTimeOutNoResponse();

                  // Initial burst: fail-fast so a stuck class (e.g. Agent) does not block the
                  // rest of the required list for the full no-response timeout (UI stayed at 0,"").
                  if(!connection->CompletedInitialUpdateClasses() && (rpctimeout > 5))
                    {
                      rpctimeout = 5;
                    }
                       
                  status = connection->UpdateClass_Do(updateclass->GetClassName()->Get(), updateclass->GetClassPtr(), connection->Channel_ResolveRpcTimeout(rpctimeout));                                   
                                                 
                  if(status)
                    {                      
                      updateclass->GetTimerLastUpdate()->Reset();
                      updateclass->GetClassPtr()->SetHasBeenChanged(false);
                      updateclass->AddOneToNUpdates();                        
                    }
                   else if(!connection->CompletedInitialUpdateClasses() && updateclass->RequieredInitialUpdate())
                    {
                      initials_failed = true;
                    }
                }                                                                        
            }

          // Keep retrying required initial UpdateClass pushes on HALF until they succeed.
          if(!connection->CompletedInitialUpdateClasses() && !initials_failed)
            {
              connection->SetCompletedInitialUpdateClasses(true);
            }
        }
    }

  if(updateclass_xmutex)
    {
      updateclass_xmutex->UnLock();
    }
  
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::ManagerTimeSync()
* @brief      Client/viewer clock sync at connection start and on interval (independent of idle Heartbeat).
* @ingroup    DATAIO
*
* @return     bool : true if at least one sync attempt ran.
*
*---------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::ManagerTimeSync()
{
  if(!GetProtocolCFG() || GetProtocolCFG()->GetIsServer() || !GetProtocolCFG()->GetTimeSyncEnable())
    {
      return false;
    }

  bool any = false;

  for(XDWORD c=0; c<connections.GetSize(); c++)
    {
      DIOCOREPROTOCOL_CONNECTION* connection = connections.Get(c);
      if(!connection || !connection->Status_IsOperational())
        {
          continue;
        }

      if(connection->Mutex_IsActive(connection->GetInsideCommandMutex()))
        {
          continue;
        }

      if(!connection->TimeSync_IsDue())
        {
          continue;
        }

      // One sync attempt per tick so multi-client Auth/UpdateClass keep airtime (clients-first).
      any = connection->TimeSync_Do(connection->Channel_ResolveRpcTimeout(GetProtocolCFG()->GetTimeOutNoResponse()));
      if(any && connection->GetXTimerWithoutConnexion())
        {
          connection->GetXTimerWithoutConnexion()->Reset();
        }
      break;
    }

  return any;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::ManagerHeartBet()
* @brief      manager heart bet (idle link probes only)
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CONNECTIONSMANAGER::ManagerHeartBet()
{
  if(!GetProtocolCFG())
    {
      return false;
    }

  int index = 0;
  
  do{ DIOCOREPROTOCOL_CONNECTION* connection = connections.Get(index);
      if(connection)  
        {                           
          if(connection->Status_IsOperational())
            {       

             if(!connection->Mutex_IsActive(connection->GetInsideCommandMutex()))
               {
              DIOCOREPROTOCOL* protocol = connection->GetCoreProtocol();
              if(protocol)
                {                          
                  if(protocol->GetProtocolCFG()->GetNTrysToCheckConnection())
                    {
                      bool need_idle = (connection->GetXTimerWithoutConnexion()->GetMeasureSeconds() >= protocol->GetProtocolCFG()->GetTimeToCheckConnection());

                      if(connection->Channel_IsBusyTraffic())
                        {
                          index++;
                          continue;
                        }

                      if(need_idle)
                        {
                          XBUFFER result;
                          bool    status;
                                                   
                          status = connection->Heartbeat_Do(result, connection->Channel_ResolveRpcTimeout(GetProtocolCFG()->GetTimeOutNoResponse())); 

                          if(connection->GetHeartBetsCounter() >= protocol->GetProtocolCFG()->GetNTrysToCheckConnection())
                            {
                              connection->SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED);   
                            }

                          if(connection->GetHeartBetsCounter() == 1)
                            {
                              connection->SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_INSTABILITY);   
                            }
                      
                          if(GetProtocolCFG()->GetIsServer())
                            { 
                              if(!status)                            
                                {
                                  connection->SetHeartBetsCounter(connection->GetHeartBetsCounter()+1);                                  
                                }
                            }

                          connection->GetXTimerWithoutConnexion()->Reset();
                        }                                     
                    }
                }
               }
            }
                      
          index++;
        }

    } while(index < connections.GetSize());  

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CONNECTIONSMANAGER::HandleEvent_CoreProtocolConnectionsManager(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event)
* @brief      Handle event core protocol connections manager
* @note       INTERNAL
* @ingroup    DATAIO
* 
* @param[in]  event : Event to process.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CONNECTIONSMANAGER::HandleEvent_CoreProtocolConnectionsManager(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event)
{
  if(!event) 
    {
      return;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CONNECTIONSMANAGER::HandleEvent_DIOStream(DIOSTREAM_XEVENT* event)
* @brief      Handle event DIO stream
* @note       INTERNAL
* @ingroup    DATAIO
* 
* @param[in]  event : Event to process.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CONNECTIONSMANAGER::HandleEvent_DIOStream(DIOSTREAM_XEVENT* event)
{
  if(!event) 
    {
      return;
    }

  switch(event->GetEventType())
    {
      case DIOSTREAM_XEVENT_TYPE_CONNECTED      : { DIOSTREAM* diostream = event->GetDIOStream();
                                                    DIOCOREPROTOCOL_CONNECTION* existing = Connections_Get(diostream);

                                                    // Spurious CONNECTED while session already live — ignore (avoids duplicate slots / hello storms).
                                                    if(existing && existing->Status_IsOperational())
                                                      {
                                                        break;
                                                      }

                                                    DIOCOREPROTOCOL_CONNECTION* connection = Connections_Add(diostream);
                                                    if(connection)
                                                      {
                                                        SubscribeEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_CREATECONNECTION, this);
                                                        SubscribeEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_STATUSCHANGE    , connection);
                                                        SubscribeEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_READMSG         , this);
                                                        SubscribeEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_WRITEMSG        , connection);

                                                        DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT xevent(this, DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_CREATECONNECTION);
                                                        xevent.SetConnection(connection);

                                                        PostEvent(&xevent);

                                                        if(!connection->GetRegisterData())
                                                          {
                                                            DIOCOREPROTOCOL_REGISTERDATA* registerdata = GEN_NEW DIOCOREPROTOCOL_REGISTERDATA();
                                                            if(registerdata)
                                                              {
                                                                connection->SetRegisterData(registerdata);
                                                              }
                                                          }

                                                        if(!connection->GetCoreProtocol() && connection->GetRegisterData())
                                                          {
                                                            DIOCOREPROTOCOL* protocol = CreateProtocol(connection, diostream);
                                                            if(protocol)
                                                              {
                                                                connection->SetCoreProtocol(protocol);
                                                              }
                                                          }
                                                      }
                                                  }
                                                  break;

      case DIOSTREAM_XEVENT_TYPE_DISCONNECTED   : { DIOCOREPROTOCOL_CONNECTION* connection = Connections_Get(event->GetDIOStream());
                                                    if(connection)
                                                      {                                                        
                                                        connection->SetEvent(DIOCOREPROTOCOL_CONNECTION_XFSMEVENT_DISCONNECTED);                                                                                                             
                                                      
                                                        UnSubscribeEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_CREATECONNECTION, this);
                                                        UnSubscribeEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_STATUSCHANGE    , connection);
                                                        UnSubscribeEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_READMSG         , this);
                                                        UnSubscribeEvent(DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_WRITEMSG        , connection);   
                                                      }                                                 
                                                  }
                                                  break;

                                   default      : break; 
    }

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CONNECTIONSMANAGER::HandleEvent(XEVENT* xevent)
* @brief      Handle event
* @note       INTERNAL
* @ingroup    DATAIO
* 
* @param[in]  xevent : Xevent pointer to use.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CONNECTIONSMANAGER::HandleEvent(XEVENT* xevent)
{
  if(!xevent) 
    {
      return;
    }

  switch(xevent->GetEventFamily())
    {
      case XEVENT_TYPE_DIOSTREAM                      : { DIOSTREAM_XEVENT* event = (DIOSTREAM_XEVENT*)xevent;
                                                          if(!event) return;

                                                          HandleEvent_DIOStream(event);
                                                        }
                                                        break;

      case XEVENT_TYPE_COREPROTOCOLCONNECTIONSMANAGER : { DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT* event = (DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT*)xevent;
                                                          if(!event) return;

                                                          HandleEvent_CoreProtocolConnectionsManager(event);
                                                        }
                                                        break; 

                                         default      : break; 
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CONNECTIONSMANAGER::ThreadConnections(void* param)
* @brief      Thread connections
* @ingroup    DATAIO
* 
* @param[in]  param : Param pointer to use.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CONNECTIONSMANAGER::ThreadConnections(void* param)
{
  DIOCOREPROTOCOL_CONNECTIONSMANAGER* connectionsmanager = (DIOCOREPROTOCOL_CONNECTIONSMANAGER*)param;
  if(!connectionsmanager) 
    {
      return;
    }

  if(connectionsmanager->leavingactive)
    {
      return;
    }

  if(!connectionsmanager->GetProtocolCFG())
    {
      return;
    }

  if(connectionsmanager->Connections_GetAll()->IsEmpty())
    {
      for(XDWORD c=0; c<connectionsmanager->DIOStream_GetAll()->GetSize(); c++)
        {
          DIOSTREAM* diostream = connectionsmanager->DIOStream_GetAll()->GetElement(c);
          if(diostream)  
            {              
              DIOSTREAMCONFIG* diostreamcfg = diostream->GetConfig();
              if(diostreamcfg)
                {
                  // Listen parent stays DISCONNECTED until a peer is accepted. Close/Open here
                  // tears down the accept thread and child stream configs (heap corruption).
                  if(diostreamcfg->GetMode() == DIOSTREAMMODE_SERVERMULTISOCKET)
                    {
                      continue;
                    }

                  // TLS Open is synchronous (connect+handshake) and not re-entrant. NetConn (or the
                  // app) owns recover via DIOStream_TryRecover; doing Close+Open here races that
                  // path (ACCESS VIOLATION on clients-before-server). UART/non-TLS keep auto-reopen.
                  if(diostreamcfg->IsTLS())
                    {
                      continue;
                    }

                  if(diostream->GetStatus() == DIOSTREAMSTATUS_DISCONNECTED) 
                    {
                      diostream->Close();
                      diostream->Open();                     
                    }                  
                }                            
            }  
        }
    } 
   
  for(XDWORD c=0; c<connectionsmanager->Connections_GetAll()->GetSize(); c++)
    {
      DIOCOREPROTOCOL_CONNECTION* connection = connectionsmanager->Connections_GetAll()->Get(c);
      if(connection)
        {
          if(connection->Status_Get() != DIOCOREPROTOCOL_CONNECTION_STATUS_DISCONNECTED)             
            {   
              if(connection->GetCoreProtocol())
                {
                  // A camera frame is several protocol chunks. Reading one message per
                  // 10 ms tick leaves the socket buffer growing behind the capture rate.
                  for(XDWORD rxn=0; rxn<32; rxn++)
                    {
                  DIOCOREPROTOCOL_HEADER  header;
                  XBUFFER                 content;
                  XDWORD                  sizeread;

                  sizeread = connection->GetCoreProtocol()->ReceivedMsg(header, content);
                  if(!sizeread)
                    {
                      // HALF framing loss: drop partial multi-chunk assemblies; peer must retry.
                      if(connection->GetCoreProtocol()->Half_ConsumeRxDesync())
                        {
                          connection->Channel_ClearChunkAssemblies();
                          connection->Channel_AbortPendingResult();
                          XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[DIO Core Protocol] HALF RX desync: assembly dropped, pending result aborted (retry or cut)"));
                        }

                      break;
                    }
                   else
                    {
                      DIOCOREPROTOCOL_MESSAGE*  message = NULL;
                      bool                      status  = false;
                      bool                      deliver = true;

                      if(header.GetBlockAmount() > 1)
                        {
                          XBUFFER assembled;
                          bool    complete = false;

                          if(!connection->AssembleContentChunk(&header, content, assembled, complete) || !complete)
                            {
                              deliver = false;

                              if(connection->GetXTimerWithoutConnexion())
                                {
                                  connection->GetXTimerWithoutConnexion()->Reset();
                                }
                            }
                           else
                            {
                              content.SwapWith(assembled);
                              header.SetBlockIndex(1);
                              header.SetBlockAmount(1);
                              header.SetContentSize(content.GetSize());
                              header.SetContentCompressSize(0);
                            }
                        }

                      if(deliver &&
                         (header.GetMessageType() == DIOCOREPROTOCOL_HEADER_MESSAGETYPE_REQUEST) &&
                         connection->GetCoreProtocol() &&
                         connection->GetCoreProtocol()->GetProtocolCFG() &&
                         (connection->GetCoreProtocol()->GetProtocolCFG()->GetChannelMode() == DIOCOREPROTOCOL_CHANNELMODE_HALF) &&
                         connection->Channel_WasRequestProcessed(header.GetIDMessage()))
                        {
                          deliver = false;

                          if(connection->GetXTimerWithoutConnexion())
                            {
                              connection->GetXTimerWithoutConnexion()->Reset();
                            }
                        }

                      if(deliver)
                        {
                      switch(header.GetMessageType())
                        {
                          case DIOCOREPROTOCOL_HEADER_MESSAGETYPE_REQUEST   : { message = GEN_NEW DIOCOREPROTOCOL_MESSAGE();
                                                                                if(message)
                                                                                  {
                                                                                    message->SetAcquisitionType(DIOCOREPROTOCOL_MESSAGE_TYPE_ACQUISITION_READ);
                                                                                    message->GetHeader()->CopyFrom(&header);
                                                                                    message->GetContent()->SwapWith(content);  
                                                                                    message->SetSizeAllMessage(sizeread);

                                                                                    status = connection->Messages_GetAll()->AddRequest(message);
                                                                                    if(status &&
                                                                                       connection->GetCoreProtocol()->GetProtocolCFG() &&
                                                                                       (connection->GetCoreProtocol()->GetProtocolCFG()->GetChannelMode() == DIOCOREPROTOCOL_CHANNELMODE_HALF))
                                                                                      {
                                                                                        connection->Channel_MarkRequestProcessed(header.GetIDMessage());
                                                                                      }
                                                                                  }                                                                            
                                                                              } 
                                                                              break;

                          case DIOCOREPROTOCOL_HEADER_MESSAGETYPE_RESPONSE  : { message = GEN_NEW DIOCOREPROTOCOL_MESSAGE();
                                                                                if(message)
                                                                                  {                                                                               
                                                                                    message->SetAcquisitionType(DIOCOREPROTOCOL_MESSAGE_TYPE_ACQUISITION_READ);
                                                                                    message->GetHeader()->CopyFrom(&header);
                                                                                    message->GetContent()->SwapWith(content);  
                                                                                    message->SetSizeAllMessage(sizeread);

                                                                                    status = connection->Messages_GetAll()->AddResponse(message);                                                                                
                                                                                  }                                                                            
                                                                              } 
                                                                              break;  

                                                               default      : break;                                           
                        }
                                    
                        }

                      if(status)
                        {
                          if(header.GetMessageType() == DIOCOREPROTOCOL_HEADER_MESSAGETYPE_RESPONSE)
                            {
                              connection->HalfDuplex_CompleteRequest(header.GetIDMessage());
                            }

                          DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT xevent(connectionsmanager, DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_READMSG);

                          xevent.SetConnection(connection);
                          xevent.SetActualStatus(connection->Status_Get());                      
                          xevent.SetNextStatus(DIOCOREPROTOCOL_CONNECTION_STATUS_NONE);
                          xevent.SetMsg(message);
 
                          connectionsmanager->PostEvent(&xevent);    

                          connection->GetXTimerWithoutConnexion()->Reset();                                                     
                        }
                       else 
                        {                   
                          GEN_DELETE message;
                        }                       
                    }
                    }
                } 
            }            
        }      
    }
 
  connectionsmanager->Connections_ReadMessages();  
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CONNECTIONSMANAGER::ThreadUpdateConnection(void* param)
* @brief      thread update connection
* @ingroup    DATAIO
* 
* @param[in]  param : Param pointer to use.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CONNECTIONSMANAGER::ThreadUpdateConnection(void* param)
{
  DIOCOREPROTOCOL_CONNECTIONSMANAGER* connectionsmanager = (DIOCOREPROTOCOL_CONNECTIONSMANAGER*)param;
  if(!connectionsmanager) 
    {
      return;
    }

  if(connectionsmanager->leavingactive)
    {
      return;
    }
   
  for(XDWORD c=0; c<connectionsmanager->Connections_GetAll()->GetSize(); c++)
    {
      DIOCOREPROTOCOL_CONNECTION* connection = connectionsmanager->Connections_GetAll()->Get(c);
      if(connection)
        {
          if(connection->Status_Get() != DIOCOREPROTOCOL_CONNECTION_STATUS_DISCONNECTED)             
            {   
              connection->Update();   
            }
        }
    } 
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CONNECTIONSMANAGER::ThreadAutomaticOperations(void* param)
* @brief      Thread automatic operations
* @ingroup    DATAIO
* 
* @param[in]  param : Param pointer to use.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CONNECTIONSMANAGER::ThreadAutomaticOperations(void* param)
{
  DIOCOREPROTOCOL_CONNECTIONSMANAGER* connectionsmanager = (DIOCOREPROTOCOL_CONNECTIONSMANAGER*)param;
  if(!connectionsmanager) 
    {
      return;
    }

  if(connectionsmanager->leavingactive)
    {
      return;
    }

  // TimeSync first so clients/viewer attempt clock sync at connection start before UpdateClass burst.
  connectionsmanager->ManagerTimeSync();

  connectionsmanager->ManagerUpdateClasses();
   
  connectionsmanager->ManagerHeartBet();  

  connectionsmanager->Connections_DeleteAllDisconnected();  
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CONNECTIONSMANAGER::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CONNECTIONSMANAGER::Clean()
{  
  leavingactive               = false;  

  updateclass_xmutex          = NULL;

  connections_delete_xmutex   = NULL;

  connections_xthread         = NULL;
  connection_update_xthread   = NULL;
 
  automaticoperations_xthread = NULL;

  #ifdef DIO_COREPROTOCOL_FILETRANSFER_ACTIVE
  fileask_response_xthread    = NULL;
  fileask_response_xmutex     = NULL;
  fileask_response_connection = NULL;
  fileask_response_pending    = false;
  #endif
}




