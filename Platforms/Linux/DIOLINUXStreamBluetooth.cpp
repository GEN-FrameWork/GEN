/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOLINUXStreamBluetooth.cpp
* 
* @class      DIOLINUXSTREAMBLUETOOTH
* @brief      LINUX Data Input/Output Stream Bluetooth class
* @ingroup    PLATFORM_LINUX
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


#if defined(DIO_ACTIVE) && (defined(DIO_STREAMBLUETOOTH_ACTIVE) || defined(DIO_STREAMBLUETOOTHLE_ACTIVE))


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOLINUXStreamBluetooth.h"

#include "XFactory.h"
#include "XSleep.h"
#include "XTrace.h"

#include "DIOStreamBluetoothConfig.h"
#include "DIOStreamDeviceBluetooth.h"

#ifdef LINUX_DIO_DBUS_ACTIVE
#include "DIOLINUXDBusBlueZ.h"
#endif


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOLINUXSTREAMBLUETOOTH::DIOLINUXSTREAMBLUETOOTH() : DIOSTREAMBLUETOOTH() , XFSMACHINE(0)
* @brief      Constructor of class
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXSTREAMBLUETOOTH::DIOLINUXSTREAMBLUETOOTH() : DIOSTREAMBLUETOOTH() , XFSMACHINE(0)
{
  Clean();

  AddState( DIOLINUXBTFSMSTATE_NONE                 ,
            DIOLINUXBTFSMEVENT_GETTINGCONNECTION     , DIOLINUXBTFSMSTATE_GETTINGCONNECTION ,
            DIOLINUXBTFSMEVENT_CONNECTED            , DIOLINUXBTFSMSTATE_CONNECTED         ,
            DIOLINUXBTFSMEVENT_DISCONNECTING        , DIOLINUXBTFSMSTATE_DISCONNECTING     ,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOLINUXBTFSMSTATE_GETTINGCONNECTION     ,
            DIOLINUXBTFSMEVENT_CONNECTED            , DIOLINUXBTFSMSTATE_CONNECTED         ,
            DIOLINUXBTFSMEVENT_WAITINGTOREAD        , DIOLINUXBTFSMSTATE_WAITINGTOREAD     ,
            DIOLINUXBTFSMEVENT_SENDINGDATA          , DIOLINUXBTFSMSTATE_SENDINGDATA       ,
            DIOLINUXBTFSMEVENT_DISCONNECTING        , DIOLINUXBTFSMSTATE_DISCONNECTING     ,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOLINUXBTFSMSTATE_CONNECTED            ,
            DIOLINUXBTFSMEVENT_WAITINGTOREAD        , DIOLINUXBTFSMSTATE_WAITINGTOREAD     ,
            DIOLINUXBTFSMEVENT_SENDINGDATA          , DIOLINUXBTFSMSTATE_SENDINGDATA       ,
            DIOLINUXBTFSMEVENT_DISCONNECTING        , DIOLINUXBTFSMSTATE_DISCONNECTING     ,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOLINUXBTFSMSTATE_WAITINGTOREAD        ,
            DIOLINUXBTFSMEVENT_CONNECTED            , DIOLINUXBTFSMSTATE_CONNECTED         ,
            DIOLINUXBTFSMEVENT_SENDINGDATA          , DIOLINUXBTFSMSTATE_SENDINGDATA       ,
            DIOLINUXBTFSMEVENT_DISCONNECTING        , DIOLINUXBTFSMSTATE_DISCONNECTING     ,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOLINUXBTFSMSTATE_DISCONNECTING        ,
            DIOLINUXBTFSMEVENT_GETTINGCONNECTION     , DIOLINUXBTFSMSTATE_GETTINGCONNECTION ,
            DIOLINUXBTFSMEVENT_CONNECTED            , DIOLINUXBTFSMSTATE_CONNECTED         ,
            DIOLINUXBTFSMEVENT_WAITINGTOREAD        , DIOLINUXBTFSMSTATE_WAITINGTOREAD     ,
            DIOLINUXBTFSMEVENT_SENDINGDATA          , DIOLINUXBTFSMSTATE_SENDINGDATA       ,
            XFSMACHINESTATE_EVENTDEFEND);

  threadconnection = CREATEXTHREAD(XTHREADGROUPID_DIOSTREAMBLUETOOTH, NL("DIOLINUXSTREAMBLUETOOTH::DIOLINUXSTREAMBLUETOOTH"), ThreadRunFunction, (void*)this);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOLINUXSTREAMBLUETOOTH::~DIOLINUXSTREAMBLUETOOTH()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXSTREAMBLUETOOTH::~DIOLINUXSTREAMBLUETOOTH()
{
  if(threadconnection)
    {
      threadconnection->End();
      DELETEXTHREAD(XTHREADGROUPID_DIOSTREAMBLUETOOTH, threadconnection);
    }

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXSTREAMBLUETOOTH::Open()
* @brief      Open
* @ingroup    PLATFORM_LINUX
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXSTREAMBLUETOOTH::Open()
{
  if(!threadconnection) return false;

  SetEvent(DIOLINUXBTFSMEVENT_GETTINGCONNECTION);
  status = DIOSTREAMSTATUS_GETTINGCONNECTION;

  ResetXBuffers();

  return threadconnection->Ini();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXSTREAMBLUETOOTH::Disconnect()
* @brief      Disconnect
* @ingroup    PLATFORM_LINUX
* 
* @return     bool : true if the condition is met; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXSTREAMBLUETOOTH::Disconnect()
{
  if((GetStatus()==DIOSTREAMSTATUS_GETTINGCONNECTION)||
     (GetStatus()==DIOSTREAMSTATUS_CONNECTED))
     {
       SetEvent(DIOLINUXBTFSMEVENT_DISCONNECTING);

       while(GetStatus()!=DIOSTREAMSTATUS_DISCONNECTED)
        {
          usleep(10000);
        }
     }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXSTREAMBLUETOOTH::Close()
* @brief      Close
* @ingroup    PLATFORM_LINUX
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXSTREAMBLUETOOTH::Close()
{
  if(!threadconnection) return false;

  threadconnection->End();

  if(config->IsServer())
    {
      if(sdpserversession) sdp_close((sdp_session_t*)sdpserversession);

      if(handleserver>=0)
        {
          shutdown(handleserver, SHUT_RDWR);
          close(handleserver);
          handleserver  = -1;
        }
    }

  if(handlesocket>=0)
    {
      fcntl(handlesocket, F_SETFL, fcntl(handlesocket, F_GETFL, 0) & ~O_NONBLOCK);
      shutdown(handlesocket, SHUT_RDWR);
      close(handlesocket);
      handlesocket  = -1;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOLINUXSTREAMBLUETOOTH::IsReadyConnect(int socket)
* @brief      Is ready connect
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  socket : Socket value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOLINUXSTREAMBLUETOOTH::IsReadyConnect(int socket)
{
  struct timeval  tv;
  int             rc;
  fd_set          fdr;
  fd_set          fdw;
  fd_set          fds;

  if(socket==-1) return -1;

  FD_ZERO(&fdr);
  FD_ZERO(&fdw);
  FD_ZERO(&fds);

  FD_SET((unsigned int)socket, &fdr);
  FD_SET((unsigned int)socket, &fdw);
  FD_SET((unsigned int)socket, &fds);

  tv.tv_sec  = 0;
  tv.tv_usec = 100;

  rc = select(socket+1, &fdr, &fdw, &fds, &tv);
  if(rc==-1) return -1;
  if(rc== 2) return -1;

  int status1 = FD_ISSET(socket, &fdr) ? 1 : 0;
  int status2 = FD_ISSET(socket, &fdw) ? 1 : 0;
  int status3 = FD_ISSET(socket, &fds) ? 1 : 0;

  if(status3) return -1;
  if(((status1) || (status2)) && (rc==1))  return  1;

  return 0;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         sdp_session_t* DIOLINUXSTREAMBLUETOOTH::SDP_RegisterService(char* service_name, char* service_dsc, char* service_prov, int rfcomm_channel)
* @brief      SDP register service
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  service_name : Service name pointer to use.
* @param[in]  service_dsc : Service dsc pointer to use.
* @param[in]  service_prov : Service prov pointer to use.
* @param[in]  rfcomm_channel : Rfcomm channel value.
* 
* @return     sdp_session_t* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
sdp_session_t* DIOLINUXSTREAMBLUETOOTH::SDP_RegisterService(char* service_name, char* service_dsc, char* service_prov, int rfcomm_channel)
{
  uint32_t service_uuid_int[] = { 0x0111, 10, 1, 1 };
  //uint8_t  rfcomm_channel     = 1;

  uuid_t root_uuid;
  uuid_t l2cap_uuid;
  uuid_t rfcomm_uuid;
  uuid_t svc_uuid;

  sdp_list_t* l2cap_list        = 0;
  sdp_list_t* rfcomm_list       = 0;
  sdp_list_t* root_list         = 0;
  sdp_list_t* proto_list        = 0;
  sdp_list_t* access_proto_list = 0;
  sdp_data_t* channel           = 0;
//sdp_data_t* psm               = 0;

  sdp_record_t record;

  bdaddr_t bdaddr_any   = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
  bdaddr_t bdaddr_local = {0x00, 0x00, 0x00, 0xff, 0xff, 0xff };


  sdp_session_t* session = sdp_connect(&bdaddr_any, &bdaddr_local, SDP_RETRY_IF_BUSY);

  memset((void *)&record, 0, sizeof(sdp_record_t));
  record.handle = 0xffffffff;

  sdp_uuid16_create(&root_uuid, PUBLIC_BROWSE_GROUP);
  root_list = sdp_list_append(0, &root_uuid);
  sdp_set_browse_groups(&record, root_list );

  // set the general service ID
  sdp_uuid128_create( &svc_uuid, &service_uuid_int );
  sdp_set_service_id(&record, svc_uuid );

  // set l2cap information
  sdp_uuid16_create(&l2cap_uuid, L2CAP_UUID);
  l2cap_list = sdp_list_append( 0, &l2cap_uuid );
  proto_list = sdp_list_append( 0, l2cap_list );

  // set rfcomm information
  sdp_uuid16_create(&rfcomm_uuid, RFCOMM_UUID);
  channel     = sdp_data_alloc(SDP_UINT8, &rfcomm_channel);
  rfcomm_list = sdp_list_append( 0, &rfcomm_uuid );
  sdp_list_append( rfcomm_list, channel );
  sdp_list_append( proto_list, rfcomm_list );

  // attach protocol information to service record
  access_proto_list = sdp_list_append( 0, proto_list );
  sdp_set_access_protos( &record, access_proto_list );

  // set the name, provider, and description
  sdp_set_info_attr(&record, service_name, service_prov, service_dsc);

  // connect to the local SDP server, register the service record, and
  // disconnect
  sdp_record_register(session, &record, 0);

  // cleanup
  sdp_data_free(channel);
  sdp_list_free(l2cap_list        , 0);
  sdp_list_free(rfcomm_list       , 0);
  sdp_list_free(root_list         , 0);
  sdp_list_free(access_proto_list , 0);

  return session;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXSTREAMBLUETOOTH::ManagementOfPIN(bool active, XSTRING &localMACstring, XSTRING &remoteMACstring, XSTRING& PIN)
* @brief      Management of PIN
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  active : Active value.
* @param[in]  localMACstring : Local MA Cstring value.
* @param[in]  remoteMACstring : Remote MA Cstring value.
* @param[in]  PIN : PIN value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXSTREAMBLUETOOTH::ManagementOfPIN(bool active, XSTRING &localMACstring, XSTRING &remoteMACstring, XSTRING& PIN)
{
  #ifdef LINUX_DIO_DBUS_ACTIVE
  DIOLINUXDBUSBLUEZ dbusbluez;
  XSTRING           devicepath;
  bool              status = false;

  localMACstring.ToUpperCase();
  remoteMACstring.ToUpperCase();

  if(!active)
    {
      DIOLINUXDBUSBLUEZ_AGENT::GetInstance().ClearPIN();
      return true;
    }

  if(!DIOLINUXDBUSBLUEZ_AGENT::GetInstance().SetPIN(PIN)) return false;
  if(!dbusbluez.Ini()) return false;

  if(!dbusbluez.FindDeviceByAddress(remoteMACstring.Get(), devicepath))
    {
      if(dbusbluez.Adapter_StartDiscoveryBR())
        {
          GEN_XSLEEP.MilliSeconds(2000);
          dbusbluez.Adapter_StopDiscovery();
          dbusbluez.FindDeviceByAddress(remoteMACstring.Get(), devicepath);
        }
    }

  if(!devicepath.IsEmpty()) status = dbusbluez.Device_Pair(devicepath.Get());

  dbusbluez.End();

  return status;
  #else
  return false;
  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int DIOLINUXSTREAMBLUETOOTH::ResolveRemoteChannel()
* @brief      Resolve remote channel
* @ingroup    PLATFORM_LINUX
*
* @return     int : Requested value.
*
* --------------------------------------------------------------------------------------------------------------------*/
int DIOLINUXSTREAMBLUETOOTH::ResolveRemoteChannel()
{
  int            channel = 0;
  XSTRING        localMACstring;
  XSTRING        remoteMACstring;
  XBUFFER        localascii;
  XBUFFER        remoteascii;
  bdaddr_t       src;
  bdaddr_t       dst;
  uuid_t         serviceuuid;
  sdp_list_t*    searchlist = NULL;
  sdp_list_t*    attridlist = NULL;
  sdp_list_t*    records    = NULL;
  uint32_t       range      = 0x0000ffff;
  sdp_session_t* session    = NULL;

  if(!config) return 0;

  channel = config->GetRemoteChannel();
  if(channel > 0) return channel;

  config->GetLocalMAC()->GetXString(localMACstring);
  config->GetRemoteMAC()->GetXString(remoteMACstring);

  localMACstring.ConvertToASCII(localascii);
  remoteMACstring.ConvertToASCII(remoteascii);

  if(!localascii.GetPtrChar() || !remoteascii.GetPtrChar()) return 0;

  str2ba(localascii.GetPtrChar(), &src);
  str2ba(remoteascii.GetPtrChar(), &dst);

  session = sdp_connect(&src, &dst, SDP_RETRY_IF_BUSY);
  if(!session) return 0;

  sdp_uuid16_create(&serviceuuid, SERIAL_PORT_SVCLASS_ID);
  searchlist = sdp_list_append(NULL, &serviceuuid);
  attridlist = sdp_list_append(NULL, &range);

  if(sdp_service_search_attr_req(session, searchlist, SDP_ATTR_REQ_RANGE, attridlist, &records) == 0)
    {
      sdp_list_t* record = records;

      while(record)
        {
          sdp_record_t* sdprecord = (sdp_record_t*)record->data;
          sdp_list_t*   protocols = NULL;

          if(sdprecord && (sdp_get_access_protos(sdprecord, &protocols) == 0))
            {
              int foundchannel = sdp_get_proto_port(protocols, RFCOMM_UUID);

              sdp_list_foreach(protocols, (sdp_list_func_t)sdp_list_free, NULL);
              sdp_list_free(protocols, NULL);

              if(foundchannel > 0)
                {
                  channel = foundchannel;
                  break;
                }
            }

          record = record->next;
        }
    }

  if(records)
    {
      sdp_list_t* record = records;
      while(record)
        {
          sdp_record_t* sdprecord = (sdp_record_t*)record->data;
          if(sdprecord) sdp_record_free(sdprecord);
          record = record->next;
        }
      sdp_list_free(records, NULL);
    }

  if(searchlist) sdp_list_free(searchlist, NULL);
  if(attridlist) sdp_list_free(attridlist, NULL);

  sdp_close(session);

  return channel;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOLINUXSTREAMBLUETOOTH::ThreadRunFunction(void* param)
* @brief      Thread run function
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  param : Param pointer to use.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXSTREAMBLUETOOTH::ThreadRunFunction(void* param)
{
  DIOLINUXSTREAMBLUETOOTH* diostream = (DIOLINUXSTREAMBLUETOOTH*)param;
  if(!diostream) return;

  if(diostream->GetEvent()==DIOLINUXBTFSMEVENT_NONE) // No hay nuevos Eventos
    {
      switch(diostream->GetCurrentState())
        {
          case DIOLINUXBTFSMSTATE_NONE              : break;

          case DIOLINUXBTFSMSTATE_GETTINGCONNECTION  : switch(diostream->IsReadyConnect(diostream->handlesocket))
                                                        {
                                                          case -1:  { int       sockerr    = 0;
                                                                      socklen_t sockerrlen = sizeof(sockerr);

                                                                      if(!getsockopt(diostream->handlesocket, SOL_SOCKET, SO_ERROR, (void *)&sockerr, &sockerrlen))
                                                                        {
                                                                          if(sockerr==ECONNREFUSED) diostream->SetIsRefusedConnection(true);
                                                                        }

                                                                      diostream->SetEvent(DIOLINUXBTFSMEVENT_DISCONNECTING);
                                                                    }
                                                                    break;

                                                          case  1:  diostream->SetEvent(DIOLINUXBTFSMEVENT_CONNECTED);
                                                                    diostream->status = DIOSTREAMSTATUS_CONNECTED;
                                                                    break;

                                                          default:  diostream->status = DIOSTREAMSTATUS_GETTINGCONNECTION;
                                                                    break;
                                                        }
                                                      break;

          case DIOLINUXBTFSMSTATE_CONNECTED         : break;

          case DIOLINUXBTFSMSTATE_WAITINGTOREAD     : { struct timeval  waitd;
                                                        fd_set          read_flags;
                                                        fd_set          write_flags;

                                                        waitd.tv_sec  = 0;
                                                        waitd.tv_usec = 100;

                                                        FD_ZERO(&read_flags);
                                                        FD_ZERO(&write_flags);

                                                        if(diostream->handlesocket<0)
                                                          {
                                                            diostream->SetEvent(DIOLINUXBTFSMEVENT_DISCONNECTING);
                                                            break;
                                                          }

                                                        if(!diostream->IsBlockRead()) FD_SET(diostream->handlesocket, &read_flags);
                                                        if(!diostream->IsBlockWrite())
                                                          {
                                                            if(diostream->outbuffer->GetSize()) FD_SET(diostream->handlesocket, &write_flags);
                                                          }

                                                        int error = select(diostream->handlesocket+1, &read_flags, &write_flags, (fd_set*)0, &waitd);
                                                        if(error == -1)
                                                          {
                                                            diostream->SetEvent(DIOLINUXBTFSMEVENT_DISCONNECTING);
                                                            break;
                                                          }

                                                        if(FD_ISSET(diostream->handlesocket, &read_flags))  //Socket ready for reading
                                                          {
                                                            XBYTE buffer[DIOSTREAM_MAXBUFFER];

                                                            int size = recv(diostream->handlesocket, (char*)buffer, DIOSTREAM_MAXBUFFER, 0);
                                                            if(size < 0)
                                                              {
                                                                if((errno != EAGAIN) && (errno != EWOULDBLOCK))
                                                                  {
                                                                    diostream->SetEvent(DIOLINUXBTFSMEVENT_DISCONNECTING);
                                                                    break;
                                                                  }
                                                              }
                                                             else if(size == 0)
                                                              {
                                                                diostream->SetEvent(DIOLINUXBTFSMEVENT_DISCONNECTING);
                                                                break;
                                                              }
                                                             else diostream->inbuffer->Add(buffer, (XDWORD)size);

                                                            FD_CLR(diostream->handlesocket, &read_flags);
                                                          }

                                                        if(FD_ISSET(diostream->handlesocket, &write_flags))  //Socket ready for writing
                                                          {
                                                            int esize = diostream->outbuffer->GetSize();
                                                            if(esize>DIOSTREAM_MAXBUFFER) esize = DIOSTREAM_MAXBUFFER;

                                                            if(esize)
                                                              {
                                                                diostream->outbuffer->SetBlocked(true);
                                                                int size = send(diostream->handlesocket, (char*)diostream->outbuffer->Get(), esize, 0);
                                                                diostream->outbuffer->SetBlocked(false);

                                                                if(size < 0)
                                                                  {
                                                                    if((errno != EAGAIN) && (errno != EWOULDBLOCK))
                                                                      {
                                                                        diostream->SetEvent(DIOLINUXBTFSMEVENT_DISCONNECTING);
                                                                        break;
                                                                      }
                                                                  }
                                                                 else if(size == 0)
                                                                  {
                                                                    diostream->SetEvent(DIOLINUXBTFSMEVENT_DISCONNECTING);
                                                                    break;
                                                                  }
                                                                 else diostream->outbuffer->Extract(NULL, 0, (XDWORD)size);
                                                              }

                                                            FD_CLR(diostream->handlesocket, &write_flags);
                                                          }
                                                      }
                                                      break;

          case DIOLINUXBTFSMSTATE_SENDINGDATA       : break;

          case DIOLINUXBTFSMSTATE_DISCONNECTING     : break;
        }
    }
   else
    {
      if(diostream->GetEvent()<DIOLINUXBT_LASTEVENT)
        {
          diostream->CheckTransition();

          switch(diostream->GetCurrentState())
            {
              case DIOLINUXBTFSMSTATE_NONE              : break;

              case DIOLINUXBTFSMSTATE_GETTINGCONNECTION  : { struct sockaddr_rc  loc_addr = { 0 };
                                                            struct sockaddr_rc  rem_addr = { 0 };

                                                            if(diostream->config->IsServer())
                                                              {
                                                                socklen_t  opt =  sizeof(rem_addr);

                                                                diostream->handleserver = socket(AF_BLUETOOTH, SOCK_STREAM, BTPROTO_RFCOMM);
                                                                if(diostream->handleserver < 0)
                                                                  {
                                                                    diostream->SetEvent(DIOLINUXBTFSMEVENT_DISCONNECTING);
                                                                    break;
                                                                  }

                                                                loc_addr.rc_family = AF_BLUETOOTH;
                                                                //str2ba(device->GetMAC()->GetOEM(), &loc_addr.rc_bdaddr);
                                                                loc_addr.rc_channel = (uint8_t) 1;

                                                                int  err   = -1;
                                                                int  port  = 1;
                                                                bool bound = false;

                                                                for(port = 1; port <= 30; port++)
                                                                  {
                                                                    loc_addr.rc_channel = (uint8_t)port;
                                                                    err = bind(diostream->handleserver, (struct sockaddr *)&loc_addr, sizeof(loc_addr));
                                                                    if(!err)
                                                                      {
                                                                        bound = true;
                                                                        break;
                                                                      }
                                                                  }

                                                                if(!bound)
                                                                  {
                                                                    diostream->SetEvent(DIOLINUXBTFSMEVENT_DISCONNECTING);
                                                                    break;
                                                                  }

                                                                listen(diostream->handleserver, 1);

                                                                diostream->sdpserversession =(void*)diostream->SDP_RegisterService((char*)diostream->config->GetServerPropertys(0), (char*)diostream->config->GetServerPropertys(1), (char*)diostream->config->GetServerPropertys(2), port);
                                                                if(!diostream->sdpserversession)
                                                                  {
                                                                    diostream->SetEvent(DIOLINUXBTFSMEVENT_DISCONNECTING);
                                                                    break;
                                                                  }


                                                                diostream->handlesocket = accept(diostream->handleserver, (struct sockaddr *)&rem_addr, &opt);

                                                                fcntl(diostream->handlesocket, F_SETFL, fcntl(diostream->handlesocket, F_GETFL, 0) | O_NONBLOCK);
                                                              }
                                                             else
                                                              {
                                                                XSTRING localMACstring;
                                                                XSTRING remoteMACstring;

                                                                diostream->config->GetLocalMAC()->GetXString(localMACstring);
                                                                diostream->config->GetRemoteMAC()->GetXString(remoteMACstring);

                                                                diostream->handlesocket = socket(AF_BLUETOOTH, SOCK_STREAM, BTPROTO_RFCOMM); //socket(PF_BLUETOOTH, SOCK_STREAM, BTPROTO_RFCOMM);
                                                                if(diostream->handlesocket < 0)
                                                                  {
                                                                    diostream->SetEvent(DIOLINUXBTFSMEVENT_DISCONNECTING);
                                                                    break;
                                                                  }

                                                                if(diostream->config->GetPIN()->GetSize())
                                                                  {
                                                                    int       socket_opt = 0;
                                                                    socklen_t size_opt   = sizeof(socket_opt);

                                                                    if(getsockopt(diostream->handlesocket, SOL_RFCOMM, RFCOMM_LM, &socket_opt, &size_opt) < 0)
                                                                      {
                                                                        diostream->SetEvent(DIOLINUXBTFSMEVENT_DISCONNECTING);
                                                                        break;
                                                                      }

                                                                    socket_opt |= (RFCOMM_LM_AUTH | RFCOMM_LM_ENCRYPT);

                                                                    if(socket_opt != 0)
                                                                      {
                                                                        if(setsockopt(diostream->handlesocket, SOL_RFCOMM, RFCOMM_LM, &socket_opt, sizeof(socket_opt)) < 0)
                                                                          {
                                                                            diostream->SetEvent(DIOLINUXBTFSMEVENT_DISCONNECTING);
                                                                            break;
                                                                          }
                                                                      }

                                                                    diostream->ManagementOfPIN(true, localMACstring, remoteMACstring, (*diostream->config->GetPIN()));

                                                                  } else diostream->ManagementOfPIN(false, localMACstring, remoteMACstring, (*diostream->config->GetPIN()));


                                                                loc_addr.rc_family  = AF_BLUETOOTH;
                                                                loc_addr.rc_channel = (uint8_t)0;

                                                                { XBUFFER charstr;

                                                                  localMACstring.ConvertToASCII(charstr);
                                                                  str2ba(charstr.GetPtrChar(), &loc_addr.rc_bdaddr);                                                                  
                                                                }

                                                                int error = bind(diostream->handlesocket, (struct sockaddr *)&loc_addr, sizeof(loc_addr));
                                                                if(error < 0)
                                                                  {
                                                                    diostream->SetEvent(DIOLINUXBTFSMEVENT_DISCONNECTING);
                                                                    break;
                                                                  }


                                                                rem_addr.rc_family = AF_BLUETOOTH;
                                                                rem_addr.rc_channel = (uint8_t) diostream->ResolveRemoteChannel();
                                                                if(!rem_addr.rc_channel)
                                                                  {
                                                                    diostream->SetEvent(DIOLINUXBTFSMEVENT_DISCONNECTING);
                                                                    break;
                                                                  }

                                                                { XBUFFER charstr;

                                                                  remoteMACstring.ConvertToASCII(charstr);                                                                  
                                                                  str2ba(charstr.GetPtrChar(), &rem_addr.rc_bdaddr);                                                                  
                                                                }

                                                                diostream->SetIsRefusedConnection(false);

                                                                fcntl(diostream->handlesocket, F_SETFL, fcntl(diostream->handlesocket, F_GETFL, 0) | O_NONBLOCK);

                                                                connect(diostream->handlesocket, (struct sockaddr *)&rem_addr, sizeof(rem_addr));

                                                              }
                                                          }
                                                          break;

              case DIOLINUXBTFSMSTATE_CONNECTED         : diostream->SetEvent(DIOLINUXBTFSMEVENT_WAITINGTOREAD);
                                                          break;

              case DIOLINUXBTFSMSTATE_WAITINGTOREAD     : break;

              case DIOLINUXBTFSMSTATE_SENDINGDATA       : break;

              case DIOLINUXBTFSMSTATE_DISCONNECTING     : if(diostream->config->GetPIN()->GetSize())
                                                            {
                                                              XSTRING localMACstring;
                                                              XSTRING remoteMACstring;

                                                              diostream->config->GetLocalMAC()->GetXString(localMACstring);
                                                              diostream->config->GetRemoteMAC()->GetXString(remoteMACstring);

                                                              diostream->ManagementOfPIN(false, localMACstring, remoteMACstring, (*diostream->config->GetPIN()));
                                                            }

                                                          diostream->threadconnection->Run(false);
                                                          diostream->status = DIOSTREAMSTATUS_DISCONNECTED;
                                                          break;
            }
        }
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOLINUXSTREAMBLUETOOTH::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXSTREAMBLUETOOTH::Clean()
{
  threadconnection   = NULL;
  status            = DIOSTREAMSTATUS_DISCONNECTED;

  handlesocket      = -1;
  sdpserversession  = NULL;
  handleserver      = -1;
}


#endif

