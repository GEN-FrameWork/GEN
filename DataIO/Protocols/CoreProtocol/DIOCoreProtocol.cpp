/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOCoreProtocol.cpp
* 
* @class      DIOCOREPROTOCOL
* @brief      Data Input/Output Core Protocol class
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

#include "DIOCoreProtocol.h"

#include "XFactory.h"
#include "XBuffer.h"
#include "XString.h"
#include "XFileJSON.h"
#include "XDateTime.h"
#include "XTimer.h"
#include "XSleep.h"
#include "XTrace.h"
#include "HashCRC32.h"

#include "CompressManager.h"

#include "DIOStream.h"

#include "DIOCoreProtocol_Header.h"
#include "DIOCoreProtocol_CFG.h"
#include "DIOCoreProtocol_Serialization.h"

#include "HashSHA2.h"
#include "CipherHKDF.h"
#include "CipherAESGCM.h"
#include "CipherKeySymmetrical.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_COMMAND::DIOCOREPROTOCOL_COMMAND()
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_COMMAND::DIOCOREPROTOCOL_COMMAND()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_COMMAND::~DIOCOREPROTOCOL_COMMAND()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_COMMAND::~DIOCOREPROTOCOL_COMMAND()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOCOREPROTOCOL_COMMAND::GetType()
* @brief      Get type
* @ingroup    DATAIO
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOCOREPROTOCOL_COMMAND::GetType()
{
  return type;
}

    
/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_COMMAND::SetType(int type)
* @brief      Set type
* @ingroup    DATAIO
* 
* @param[in]  type : Type value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_COMMAND::SetType(int type)
{
  this->type = type;
}

    
/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSTRING* DIOCOREPROTOCOL_COMMAND::GetTypeString()
* @brief      Get type string
* @ingroup    DATAIO
* 
* @return     XSTRING* : Pointer to the requested string; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOCOREPROTOCOL_COMMAND::GetTypeString()
{
  return &typestr;
}
    
    
/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_BIDIRECTIONALITYMODE DIOCOREPROTOCOL_COMMAND::GetBidirectionalityMode()
* @brief      Get bidirectionality mode
* @ingroup    DATAIO
* 
* @return     DIOCOREPROTOCOL_BIDIRECTIONALITYMODE : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_BIDIRECTIONALITYMODE DIOCOREPROTOCOL_COMMAND::GetBidirectionalityMode()
{
  return bidirectionalitymode;
}

    
/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_COMMAND::SetBidirectionalityMode(DIOCOREPROTOCOL_BIDIRECTIONALITYMODE bidirectionalitymode)
* @brief      Set bidirectionality mode
* @ingroup    DATAIO
* 
* @param[in]  bidirectionalitymode : Bidirectionalitymode value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_COMMAND::SetBidirectionalityMode(DIOCOREPROTOCOL_BIDIRECTIONALITYMODE bidirectionalitymode)
{
  this->bidirectionalitymode = bidirectionalitymode;
}

   
/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_COMMAND::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_COMMAND::Clean()
{
  type                  = DIOCOREPROTOCOL_COMMAND_TYPE_UNKNOWN;
  typestr.Empty();   
  bidirectionalitymode  = DIOCOREPROTOCOL_BIDIRECTIONALITYMODE_NONE;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_UPDATECLASS::DIOCOREPROTOCOL_UPDATECLASS()
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_UPDATECLASS::DIOCOREPROTOCOL_UPDATECLASS()
{
  Clean();
  
  timerlastupdate = GEN_XFACTORY.CreateTimer();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_UPDATECLASS::~DIOCOREPROTOCOL_UPDATECLASS()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_UPDATECLASS::~DIOCOREPROTOCOL_UPDATECLASS()
{
  if(timerlastupdate)
    {
      GEN_XFACTORY.DeleteTimer(timerlastupdate);
    }

  Clean();
}

    
/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSTRING* DIOCOREPROTOCOL_UPDATECLASS::GetClassName()
* @brief      Get class name
* @ingroup    DATAIO
* 
* @return     XSTRING* : Pointer to the requested string; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOCOREPROTOCOL_UPDATECLASS::GetClassName()
{
  return &classname;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_UPDATECLASS::InitCache()
* @brief      Init cache
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_UPDATECLASS::InitCache()
{
  if(!classptr)
    {
      return false;
    }

  classptr->HasBeenChanged();
  classptr->SetHasBeenChanged(false);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSERIALIZABLE* DIOCOREPROTOCOL_UPDATECLASS::GetClassPtr()
* @brief      Get class ptr
* @ingroup    DATAIO
* 
* @return     XSERIALIZABLE* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSERIALIZABLE* DIOCOREPROTOCOL_UPDATECLASS::GetClassPtr()
{
  return classptr;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_UPDATECLASS::SetClassPtr(XSERIALIZABLE* classptr)
* @brief      Set class ptr
* @ingroup    DATAIO
* 
* @param[in]  classptr : Classptr pointer to use.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_UPDATECLASS::SetClassPtr(XSERIALIZABLE* classptr)
{
  this->classptr = classptr;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_UPDATECLASS::RequieredInitialUpdate()
* @brief      requiered initial update
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_UPDATECLASS::RequieredInitialUpdate()
{
  return requieredinitialupdate;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_UPDATECLASS::SetRequieredInitialUpdate(bool requieredinitialupdate)
* @brief      set requiered initial update
* @ingroup    DATAIO
* 
* @param[in]  requieredinitialupdate : Requieredinitialupdate value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_UPDATECLASS::SetRequieredInitialUpdate(bool requieredinitialupdate)
{
  this->requieredinitialupdate = requieredinitialupdate;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XQWORD DIOCOREPROTOCOL_UPDATECLASS::GetNUpdates()
* @brief      get Nupdates
* @ingroup    DATAIO
* 
* @return     XQWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XQWORD DIOCOREPROTOCOL_UPDATECLASS::GetNUpdates()
{
  return nupdates;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_UPDATECLASS::SetNUpdates(XQWORD nupdates)
* @brief      set Nupdates
* @ingroup    DATAIO
* 
* @param[in]  nupdates : Nupdates value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_UPDATECLASS::SetNUpdates(XQWORD nupdates)
{
  this->nupdates = nupdates;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_UPDATECLASS::AddOneToNUpdates()
* @brief      add one to Nupdates
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_UPDATECLASS::AddOneToNUpdates()
{
  nupdates++;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCOREPROTOCOL_UPDATECLASS::GetTimeToUpdate()
* @brief      Get time to update
* @ingroup    DATAIO
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_UPDATECLASS::GetTimeToUpdate()
{
  return timetoupdate;
}

 
/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_UPDATECLASS::SetTimeToUpdate(XDWORD timetoupdate)
* @brief      Set time to update
* @ingroup    DATAIO
* 
* @param[in]  timetoupdate : Timetoupdate value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_UPDATECLASS::SetTimeToUpdate(XDWORD timetoupdate)
{
  this->timetoupdate = timetoupdate;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XTIMER* DIOCOREPROTOCOL_UPDATECLASS::GetTimerLastUpdate()
* @brief      Get timer last update
* @ingroup    DATAIO
* 
* @return     XTIMER* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XTIMER* DIOCOREPROTOCOL_UPDATECLASS::GetTimerLastUpdate()
{
  return timerlastupdate;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCOREPROTOCOL_UPDATECLASS::GetFlags()
* @brief      get flags
* @ingroup    DATAIO
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_UPDATECLASS::GetFlags()
{
  return flags;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_UPDATECLASS::SetFlags(XDWORD flags)
* @brief      set flags
* @ingroup    DATAIO
* 
* @param[in]  flags : Flags value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_UPDATECLASS::SetFlags(XDWORD flags)
{
  this->flags = flags;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_UPDATECLASS::IsFlag(XDWORD flag)
* @brief      is flag
* @ingroup    DATAIO
* 
* @param[in]  flag : Flag value.
* 
* @return     bool : true if the condition is met; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_UPDATECLASS::IsFlag(XDWORD flag)
{
  if((flags & flag) == flag) 
    {
      return true;
    }

  return false;
}
  

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_UPDATECLASS::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_UPDATECLASS::Clean()
{  
  classname.Empty();   
  classptr                = NULL;
  
  requieredinitialupdate  = false;

  nupdates                = 0;
  timetoupdate            = 0;
  timerlastupdate         = NULL;

  flags                   = 0;
 }


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_UPDATECLASSCONFIRM::DIOCOREPROTOCOL_UPDATECLASSCONFIRM()
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_UPDATECLASSCONFIRM::DIOCOREPROTOCOL_UPDATECLASSCONFIRM()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_UPDATECLASSCONFIRM::~DIOCOREPROTOCOL_UPDATECLASSCONFIRM()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_UPDATECLASSCONFIRM::~DIOCOREPROTOCOL_UPDATECLASSCONFIRM()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_UPDATECLASSCONFIRM::GetStatus()
* @brief      Get status
* @ingroup    DATAIO
* 
* @return     bool : Confirmation flag carried in an update-class response.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_UPDATECLASSCONFIRM::GetStatus()
{
  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_UPDATECLASSCONFIRM::SetStatus(bool status)
* @brief      Set status
* @ingroup    DATAIO
* 
* @param[in]  status : Confirmation flag.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_UPDATECLASSCONFIRM::SetStatus(bool status)
{
  this->status = status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_UPDATECLASSCONFIRM::Serialize()
* @brief      Serialize
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_UPDATECLASSCONFIRM::Serialize()
{
  return Primitive_Add<bool>(status, DIOCOREPROTOCOL_UPDATECLASS_CONFIRM_PARAM);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_UPDATECLASSCONFIRM::Deserialize()
* @brief      Deserialize
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_UPDATECLASSCONFIRM::Deserialize()
{
  return Primitive_Extract<bool>(status, DIOCOREPROTOCOL_UPDATECLASS_CONFIRM_PARAM);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_UPDATECLASSCONFIRM::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_UPDATECLASSCONFIRM::Clean()
{
  status = false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL::DIOCOREPROTOCOL(DIOCOREPROTOCOL_CFG* protocolCFG, DIOSTREAM* diostream)
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* @param[in]  protocolCFG : Protocol configuration pointer to use.
* @param[in]  diostream : Diostream pointer to use.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL::DIOCOREPROTOCOL(DIOCOREPROTOCOL_CFG* protocolCFG, DIOSTREAM* diostream)
{
  Clean();

  compressmanager = GEN_NEW COMPRESSMANAGER();
  if(compressmanager)
    {
	    compressor = compressmanager->Create(COMPRESSBASE_TYPE_GZ);
      if(!compressor)
        {
          GEN_DELETE compressmanager;          
        }
    }  

  this->protocolCFG = protocolCFG;
  this->diostream   = diostream;

  send_xmutex = GEN_XFACTORY.Create_Mutex();

  Commands_Add(DIOCOREPROTOCOL_COMMAND_TYPE_HEARTBEAT             , DIOCOREPROTOCOL_COMMAND_TYPE_STRING_HEARTBEAT             , DIOCOREPROTOCOL_BIDIRECTIONALITYMODE_BOTH);
  Commands_Add(DIOCOREPROTOCOL_COMMAND_TYPE_DISCONNECT            , DIOCOREPROTOCOL_COMMAND_TYPE_STRING_DISCONNECT            , DIOCOREPROTOCOL_BIDIRECTIONALITYMODE_BOTH);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL::~DIOCOREPROTOCOL()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL::~DIOCOREPROTOCOL()
{
  Commands_DeleteAll();

  UpdateClass_DeleteAll();

  FastCipher_Clear();

  if(compressmanager)
    {
      GEN_DELETE compressmanager;
    }

  if(compressor)
    {
      GEN_DELETE compressor;
    }

  if(send_xmutex)
    {
      GEN_XFACTORY.Delete_Mutex(send_xmutex);
      send_xmutex = NULL;
    }

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL::Ini()
* @brief      Initialize the object
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL::Ini()
{  
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL::End()
* @brief      End the object
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL::End()
{  
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_CFG* DIOCOREPROTOCOL::GetProtocolCFG()
* @brief      Get protocol CFG
* @ingroup    DATAIO
* 
* @return     DIOCOREPROTOCOL_CFG* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_CFG* DIOCOREPROTOCOL::GetProtocolCFG()
{
  return protocolCFG;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAM* DIOCOREPROTOCOL::GetDIOStream()
* @brief      Get DIO stream
* @ingroup    DATAIO
* 
* @return     DIOSTREAM* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAM* DIOCOREPROTOCOL::GetDIOStream()
{
  return diostream;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL::SetDIOStream(DIOSTREAM* diostream)
* @brief      Set DIO stream
* @ingroup    DATAIO
* 
* @param[in]  diostream : Diostream pointer to use.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL::SetDIOStream(DIOSTREAM* diostream)
{
  this->diostream = diostream;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSTRING* DIOCOREPROTOCOL::GetProtocolID()
* @brief      Get default protocol id copied into every CreateHeader
* @ingroup    DATAIO
* 
* @return     XSTRING* : Pointer to the requested string; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOCOREPROTOCOL::GetProtocolID()
{
  return &protocol_id;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL::SetProtocolID(XCHAR* protocol_id)
* @brief      Set default protocol id used by CreateHeader
* @ingroup    DATAIO
* 
* @param[in]  protocol_id : Protocol id string (may be empty). NULL clears the id.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL::SetProtocolID(XCHAR* protocol_id)
{
  if(!protocol_id)
    {
      this->protocol_id.Empty();
      return true;
    }

  this->protocol_id = protocol_id;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCOREPROTOCOL::SendMsg(DIOCOREPROTOCOL_HEADER* header, XBUFFER& contentresult)
* @brief      send msg
* @ingroup    DATAIO
* 
* @param[in]  header : Header pointer to use.
* @param[in]  contentresult : Output contentresult.
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL::SendMsg(DIOCOREPROTOCOL_HEADER* header, XBUFFER& contentresult)
{
  XBUFFER senddata; 
  XWORD   headersize;
  bool    status   = false;

  if(!header)
    {
      return 0;
    }
    
  if(!GenerateHeaderToSend(header, senddata, &headersize))
    {
      return 0;
    }

  // Duplex binary frames keep the body in the caller buffer and queue header
  // and body as two writes. HALF and Base64 still send one prepared buffer.
  if(protocolCFG &&
     !protocolCFG->GetIsEncapsulatedBase64() &&
     !protocolCFG->Channel_IsHalf())
    {
      bool   locked = false;
      bool   status = false;
      XDWORD size   = headersize + contentresult.GetSize();

      if(send_xmutex)
        {
          send_xmutex->Lock();
          locked = true;
        }

      if(diostream && size)
        {
          XDWORD wroteheader = diostream->Write(senddata);
          XDWORD wrotebody   = contentresult.GetSize() ? diostream->Write(contentresult) : 0;

          status = (wroteheader == senddata.GetSize()) &&
                   (!contentresult.GetSize() || (wrotebody == contentresult.GetSize()));
        }

      if(locked)
        {
          send_xmutex->UnLock();
        }

      return status ? size : 0;
    }
           
  senddata.Add(contentresult);

  XDWORD size = senddata.GetSize();
  if(size)
    {
      if(!SendData(senddata))
        {
          return 0;
        }
    }

  return size;
}




XDWORD DIOCOREPROTOCOL::ReceivedMsg(DIOCOREPROTOCOL_HEADER& header, XBUFFER& content)
{
  if(!protocolCFG)
    {
      return 0;
    }

  if(!diostream)
    {
      return 0;
    }

  XBUFFER* readbuffer = diostream->GetInXBuffer();
  if(!readbuffer)
    {
      return 0;
    }

  if(readbuffer->IsEmpty())
    {
      return 0;
    }

  XBUFFER dataread;
  XDWORD  encapsulatedsize = 0;

  if(protocolCFG->GetIsEncapsulatedBase64())
    {
      dataread.CopyFrom((*readbuffer));
    }
   else
    {
      // Copy only the next complete frame. Copying the whole RX backlog on
      // every poll makes a slow consumer fall further behind the socket.
      XBUFFER                             probe;
      XBUFFER                             probeheaderbytes;
      DIOCOREPROTOCOL_HEADER              probeheader;
      DIOCOREPROTOCOL_SERIALIZATIONFORMAT probeformat = protocolCFG->GetSerializationFormat();
      XDWORD                              available   = readbuffer->GetSize();
      XDWORD                              window      = (available < 8192) ? available : 8192;
      XDWORD                              probeconsumed = 0;
      XDWORD                              probebody   = 0;
      XDWORD                              framesize   = 0;

      if(!DIOCOREPROTOCOL::DIOCOREPROTOCOL_CopyReadBufferBytes(readbuffer, probe, window))
        {
          return 0;
        }

      if(!DIOCOREPROTOCOL_SERIALIZATION::TryConsumeOneHeaderRoot(probeformat, probe, probeheaderbytes, probeconsumed))
        {
          if(window >= available)
            {
              return 0;
            }

          available = readbuffer->GetSize();
          if(!DIOCOREPROTOCOL::DIOCOREPROTOCOL_CopyReadBufferBytes(readbuffer, probe, available))
            {
              return 0;
            }

          if(!DIOCOREPROTOCOL_SERIALIZATION::TryConsumeOneHeaderRoot(probeformat, probe, probeheaderbytes, probeconsumed))
            {
              return 0;
            }
        }

      if(!probeheader.SetSerializationFormat(probeformat) ||
         !DIOCOREPROTOCOL_SERIALIZATION::DeserializeFromBuffer(probeformat, &probeheader, probeheaderbytes))
        {
          return 0;
        }

      probebody = probeheader.GetContentCompressSize() ? probeheader.GetContentCompressSize() : probeheader.GetContentSize();
      framesize = probeconsumed + probebody;

      available = readbuffer->GetSize();
      if(!framesize || (framesize > available))
        {
          return 0;
        }

      if(!DIOCOREPROTOCOL::DIOCOREPROTOCOL_CopyReadBufferBytes(readbuffer, dataread, framesize))
        {
          return 0;
        }
    }

  if(protocolCFG->GetIsEncapsulatedBase64())
    {
      int       sizeprelude = 18;
      XSTRING   base64senddata;
      XSTRING   base64header;
      XSTRING   extract;
      HASHCRC32 hashCRC32;
      XDWORD    base64size  = 0;
      XDWORD    CRC32value  = 0;

      base64senddata.ConvertFromUTF8(dataread);

      if(base64senddata.GetSize() < sizeprelude)
        {
          return 0;
        }

      base64senddata.Copy(0, sizeprelude, base64header);

      base64header.Copy(0, 10, extract);
      if(!extract.UnFormat(NL("%10d"), &base64size))
        {
          return 0;
        }

      base64header.Copy(10, 18, extract);
      // Prelude is written with %08X (uppercase); accept either case on RX.
      if(!extract.UnFormat(NL("%08X"), &CRC32value) && !extract.UnFormat(NL("%08x"), &CRC32value))
        {
          if(protocolCFG->GetChannelMode() == DIOCOREPROTOCOL_CHANNELMODE_HALF && readbuffer->GetSize())
            {
              readbuffer->Extract(NULL, 0, 1);
            }
          return 0;
        }

      if(base64senddata.GetSize() < (int)(sizeprelude + base64size))
        {
          return 0;
        }

      base64senddata.DeleteCharacters(0, sizeprelude);
      base64senddata.DeleteCharacters(base64size, base64senddata.GetSize() - base64size);

      if(base64senddata.GetSize() != (int)base64size)
        {
          return 0;
        }

      dataread.Empty();
      if(!base64senddata.ConvertBase64ToBinary(dataread))
        {
          if(protocolCFG->GetChannelMode() == DIOCOREPROTOCOL_CHANNELMODE_HALF && readbuffer->GetSize())
            {
              // Invalid base64 at this offset — slide and resync.
              readbuffer->Extract(NULL, 0, 1);
            }
          return 0;
        }

      hashCRC32.Do(dataread);
      {
        XDWORD gotcrc = hashCRC32.GetResultCRC32();
        if(CRC32value != gotcrc)
          {
            if(protocolCFG->GetChannelMode() == DIOCOREPROTOCOL_CHANNELMODE_HALF)
              {
                // Hard resync: one log + drop the whole RX buffer so the read thread
                // is not stuck sliding/logging while the peer keeps bursting chunks.
                if(!half_rx_desync)
                  {
                    XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[DIO Core Protocol] HALF: encapsulated CRC32 mismatch (hdr=%08X got=%08X b64=%u bin=%u in=%u), flush RX (await retry)"),
                                      CRC32value, gotcrc, base64size, dataread.GetSize(), readbuffer->GetSize());
                    half_rx_desync = true;
                  }

                readbuffer->Empty();
              }
             else
              {
                XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[DIO Core Protocol] content/encapsulated CRC32 mismatch, discard frame (await retry)"));
                readbuffer->Extract(NULL, 0, sizeprelude);
              }

            return 0;
          }
      }

      encapsulatedsize = (XDWORD)(sizeprelude + base64size);
    }

  DIOCOREPROTOCOL_SERIALIZATIONFORMAT format = protocolCFG->GetSerializationFormat();

  if(!header.SetSerializationFormat(format))
    {
      return 0;
    }

  XBUFFER headerbytes;
  XDWORD  consumed = 0;

  if(!DIOCOREPROTOCOL_SERIALIZATION::TryConsumeOneHeaderRoot(format, dataread, headerbytes, consumed))
    {
      return 0;
    }

  if(!DIOCOREPROTOCOL_SERIALIZATION::DeserializeFromBuffer(format, &header, headerbytes))
    {
      return 0;
    }

  XDWORD bodysize = header.GetContentCompressSize() ? header.GetContentCompressSize() : header.GetContentSize();

  if((consumed + bodysize) > dataread.GetSize())
    {
      return 0;
    }

  content.Empty();

  bool status = true;

  if(bodysize)
    {
      XBYTE*    ptrcontent = &dataread.Get()[consumed];
      HASHCRC32 hashCRC32;

      hashCRC32.Do(ptrcontent, bodysize);

      if(header.GetContentCRC32() != hashCRC32.GetResultCRC32())
        {
          if(protocolCFG->GetChannelMode() == DIOCOREPROTOCOL_CHANNELMODE_HALF)
            {
              if(!half_rx_desync)
                {
                  XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[DIO Core Protocol] HALF: content CRC32 mismatch, flush RX (await retry)"));
                  half_rx_desync = true;
                }

              readbuffer->Empty();
            }
           else
            {
              XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[DIO Core Protocol] content CRC32 mismatch, discard frame (await retry)"));

              if(protocolCFG->GetIsEncapsulatedBase64())
                {
                  readbuffer->Extract(NULL, 0, encapsulatedsize);
                }
               else
                {
                  readbuffer->Extract(NULL, 0, consumed + bodysize);
                }
            }

          return 0;
        }

      if(header.GetContentCompressSize())
        {
          if(!compressor)
            {
              return 0;
            }

          content.Resize(header.GetContentSize());
          status = compressor->Decompress(ptrcontent, header.GetContentCompressSize(), &content);

          if(!status)
            {
              XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[DIO Core Protocol Header] Error to read msg: to decompress content"));
              return 0;
            }
        }
       else if(dataread.GetSize() == (consumed + bodysize))
        {
          // The read buffer already holds this frame. Drop the header and keep
          // the body instead of copying the payload into a second buffer.
          status = content.SwapWith(dataread);
          if(status && consumed)
            {
              status = (content.Extract(NULL, 0, consumed) == consumed);
            }

          if(status)
            {
              status = (content.GetSize() == header.GetContentSize());
            }

          if(!status)
            {
              XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[DIO Core Protocol Header] Error to read msg: to get content"));
              return 0;
            }
        }
       else
        {
          status = content.Add(ptrcontent, header.GetContentSize());

          if(!status)
            {
              XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[DIO Core Protocol Header] Error to read msg: to get content"));
              return 0;
            }
        }
    }
   else
    {
      if(header.GetContentCRC32())
        {
          status = false;
        }
    }

  if(!status)
    {
      return 0;
    }

  if(FastCipher_ShouldProtect(header.GetOperation()) && content.GetSize())
    {
      if(!FastCipher_UnprotectContent(content))
        {
          XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[DIO Core Protocol] FASTCIPHER: AEAD decrypt failed"));
          if(protocolCFG->GetIsEncapsulatedBase64())
            {
              readbuffer->Extract(NULL, 0, encapsulatedsize);
            }
           else
            {
              readbuffer->Extract(NULL, 0, consumed + bodysize);
            }
          return 0;
        }
    }

  XDWORD framesize = consumed + bodysize;

  if(protocolCFG->GetIsEncapsulatedBase64())
    {
      status = readbuffer->Extract(NULL, 0, encapsulatedsize);
    }
   else
    {
      status = readbuffer->Extract(NULL, 0, framesize);
    }

  if(!status)
    {
      XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[DIO Core Protocol Header] Error to read msg: eliminate buffer used"));
      return 0;
    }

  return framesize;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_HEADER* DIOCOREPROTOCOL::CreateHeader(XUUID* ID_message, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param)
* @brief      Create header
* @ingroup    DATAIO
* 
* @param[in]  ID_message : ID message pointer to use.
* @param[in]  operation : Operation value.
* @param[in]  operation_param : Operation param pointer to use.
* 
* @return     DIOCOREPROTOCOL_HEADER* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_HEADER* DIOCOREPROTOCOL::CreateHeader(XUUID* ID_message, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param)
{
  DIOCOREPROTOCOL_HEADER* header = GEN_NEW DIOCOREPROTOCOL_HEADER();
  if(!header)
    {
      return NULL;
    }

  bool IDmsgempty = false;

  if(ID_message)
    {    
      if(ID_message->IsEmpty())
        {
          IDmsgempty = true;
        }
    }
   else
    {
      return NULL;
    }

  if(IDmsgempty)
    {
      header->SetMessageType(DIOCOREPROTOCOL_HEADER_MESSAGETYPE_REQUEST);
      header->GetIDMessage()->GenerateRandom();

      ID_message->CopyFrom((*header->GetIDMessage()));      
    }
   else
    {      
      header->SetMessageType(DIOCOREPROTOCOL_HEADER_MESSAGETYPE_RESPONSE);
      header->GetIDMessage()->CopyFrom((*ID_message));
    }

  if(protocolCFG)
    {
      header->SetSerializationFormat(protocolCFG->GetSerializationFormat());
    }

  header->SetOperation(operation);
  header->GetOperationParam()->Set(operation_param);
  header->GetProtocolID()->Set(protocol_id.Get());
  header->GetDateTimeSend()->Read(false);
  header->GetDateTimeSend()->SetIsLocal(false);

  header->SetContentType(DIOCOREPROTOCOL_HEADER_CONTENTTYPE_NONE);
  header->SetContentSize(0); 
  header->SetContentCRC32(0);

  return header;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_HEADER* DIOCOREPROTOCOL::CreateHeader(XUUID* ID_message, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param, XBUFFER* content, XBUFFER* contentresult)
* @brief      Create header
* @ingroup    DATAIO
* 
* @param[in]  ID_message : ID message pointer to use.
* @param[in]  operation : Operation value.
* @param[in]  operation_param : Operation param pointer to use.
* @param[in]  content : Content pointer to use.
* @param[in]  contentresult : Output contentresult.
* 
* @return     DIOCOREPROTOCOL_HEADER* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_HEADER* DIOCOREPROTOCOL::CreateHeader(XUUID* ID_message, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param, XBUFFER* content, XBUFFER* contentresult)
{
  DIOCOREPROTOCOL_HEADER* header = CreateHeader(ID_message, operation, operation_param);
  if(!header)
    {
      return NULL;
    }

  bool havecontent = false;

  if(content)
    {
      if(!content->IsEmpty())
        {  
          header->SetContentType(DIOCOREPROTOCOL_HEADER_CONTENTTYPE_BINARY);
          header->SetContentSize(content->GetSize()); 

          // Unchanged content stays in the caller buffer. A copy is only required
          // when compression or the fast cipher produces a different wire payload.
          if(FastCipher_ShouldProtect(operation))
            {
              contentresult->CopyFrom((*content));
              header->SetContentCompressSize(0);

              if(!FastCipher_ProtectContent((*contentresult)))
                {
                  GEN_DELETE header;
                  return NULL;
                }

              header->SetContentSize(contentresult->GetSize());
            }
           else if(!CompressContent(header, (*content), (*contentresult)))
            {
              // Compression can leave a rejected result in contentresult.
              // Drop it so the sender uses the original content buffer.
              contentresult->Delete();
              header->SetContentCompressSize(0);
            }
  
          HASHCRC32 hashCRC32;

          if(contentresult->GetSize())
            {
              hashCRC32.Do((*contentresult));
            }
           else
            {
              hashCRC32.Do((*content));
            }

          header->SetContentCRC32(hashCRC32.GetResultCRC32());

          havecontent = true;
        }
    }

  if(!havecontent)
    {
      header->SetContentType(DIOCOREPROTOCOL_HEADER_CONTENTTYPE_BINARY);
      header->SetContentSize(0); 
      header->SetContentCRC32(0);
    }

  return header;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_HEADER* DIOCOREPROTOCOL::CreateHeader(XUUID* ID_message, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param, XSTRING* content, XBUFFER* contentresult)
* @brief      Create header
* @ingroup    DATAIO
* 
* @param[in]  ID_message : ID message pointer to use.
* @param[in]  operation : Operation value.
* @param[in]  operation_param : Operation param pointer to use.
* @param[in]  content : Content pointer to use.
* @param[in]  contentresult : Output contentresult.
* 
* @return     DIOCOREPROTOCOL_HEADER* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_HEADER* DIOCOREPROTOCOL::CreateHeader(XUUID* ID_message, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param, XSTRING* content, XBUFFER* contentresult)
{
  DIOCOREPROTOCOL_HEADER* header = CreateHeader(ID_message, operation, operation_param);
  if(!header)
    {
      return NULL;
    }  

  bool havecontent = false;

  if(content)
    {
      if(!content->IsEmpty())
        {     
          XBUFFER contentbinary;
          content->ConvertToUTF8(contentbinary, false);

          header->SetContentType(DIOCOREPROTOCOL_HEADER_CONTENTTYPE_TEXT);
          header->SetContentSize(contentbinary.GetSize());   

          if(FastCipher_ShouldProtect(operation) || !CompressContent(header, contentbinary, (*contentresult)))
            {                  
              contentresult->CopyFrom(contentbinary);
              header->SetContentCompressSize(0);
            }

          if(FastCipher_ShouldProtect(operation))
            {
              if(!FastCipher_ProtectContent((*contentresult)))
                {
                  GEN_DELETE header;
                  return NULL;
                }

              header->SetContentCompressSize(0);
              header->SetContentSize(contentresult->GetSize());
            }

          HASHCRC32 hashCRC32;

          hashCRC32.Do((*contentresult));  
          header->SetContentCRC32(hashCRC32.GetResultCRC32());

          havecontent = true;
        }
    }
   
  if(!havecontent)
    {
      header->SetContentType(DIOCOREPROTOCOL_HEADER_CONTENTTYPE_TEXT);
      header->SetContentSize(0);   
      header->SetContentCRC32(0);
    }

  return header;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_HEADER* DIOCOREPROTOCOL::CreateHeader(XUUID* ID_message, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param, XFILEJSON* content, XBUFFER* contentresult)
* @brief      Create header
* @ingroup    DATAIO
* 
* @param[in]  ID_message : ID message pointer to use.
* @param[in]  operation : Operation value.
* @param[in]  operation_param : Operation param pointer to use.
* @param[in]  content : Content pointer to use.
* @param[in]  contentresult : Output contentresult.
* 
* @return     DIOCOREPROTOCOL_HEADER* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_HEADER* DIOCOREPROTOCOL::CreateHeader(XUUID* ID_message, DIOCOREPROTOCOL_HEADER_OPERATION operation, XCHAR* operation_param, XFILEJSON* content, XBUFFER* contentresult)
{
  DIOCOREPROTOCOL_HEADER* header = CreateHeader(ID_message, operation, operation_param);
  if(!header)
    {
      return NULL;
    }  

  bool havecontent = false;

  if(content)
    {
      content->EncodeAllLines(false);  

      if(!content->GetLines()->IsEmpty())
        {  
          XSTRING contentstring;
          XBUFFER contentbinary;   

          content->GetAllInOneLine(contentstring);
          contentstring.ConvertToUTF8(contentbinary, false);

          header->SetContentType(DIOCOREPROTOCOL_HEADER_CONTENTTYPE_JSON);
          header->SetContentSize(contentbinary.GetSize());   

          if(FastCipher_ShouldProtect(operation) || !CompressContent(header, contentbinary, (*contentresult)))
            {                  
              contentresult->CopyFrom(contentbinary);
              header->SetContentCompressSize(0);
            }

          if(FastCipher_ShouldProtect(operation))
            {
              if(!FastCipher_ProtectContent((*contentresult)))
                {
                  GEN_DELETE header;
                  return NULL;
                }

              header->SetContentCompressSize(0);
              header->SetContentSize(contentresult->GetSize());
            }

          HASHCRC32 hashCRC32;

          hashCRC32.Do((*contentresult));  
          header->SetContentCRC32(hashCRC32.GetResultCRC32());

          havecontent = true;
        }
    }

  if(!havecontent)
    {
      header->SetContentType(DIOCOREPROTOCOL_HEADER_CONTENTTYPE_JSON);
      header->SetContentSize(0);   
      header->SetContentCRC32(0);
    }

  return header;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL::MaskKey(XBYTE* key, int size, XBYTE mask)
* @brief      Mask key
* @ingroup    DATAIO
* 
* @param[in]  key : Key pointer to use.
* @param[in]  size : Size value.
* @param[in]  mask : Mask value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL::MaskKey(XBYTE* key, int size, XBYTE mask)
{
  if(!key)
    {
      return false;
    }

  for(XDWORD c=0; c<size; c+=2)
    {    
      key[c]   ^= (0xAA + mask);
      key[c+1] ^= (0x55 + mask);
    }
      
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XVECTOR<DIOCOREPROTOCOL_COMMAND*>* DIOCOREPROTOCOL::Commands_GetAll()
* @brief      Commands get all
* @ingroup    DATAIO
* 
* @return     XVECTOR<DIOCOREPROTOCOL_COMMAND*>* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XVECTOR<DIOCOREPROTOCOL_COMMAND*>* DIOCOREPROTOCOL::Commands_GetAll()
{
  return &commands;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL::Commands_Add(XDWORD type, XCHAR* command, DIOCOREPROTOCOL_BIDIRECTIONALITYMODE bidirectionalitymode)
* @brief      Commands add
* @ingroup    DATAIO
* 
* @param[in]  type : Type value.
* @param[in]  command : Command pointer to use.
* @param[in]  bidirectionalitymode : Bidirectionalitymode value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL::Commands_Add(XDWORD type, XCHAR* command, DIOCOREPROTOCOL_BIDIRECTIONALITYMODE bidirectionalitymode)
{
  if(!command)
    {
      return false;
    }

  if(Commands_Get(command))
    {
      return false;
    }
  
  if(Commands_Get(type))
    {
      return false;
    }


  DIOCOREPROTOCOL_COMMAND* coreprotocolcommand = GEN_NEW DIOCOREPROTOCOL_COMMAND();
  if(!coreprotocolcommand)
    {
      return false;
    }
  
  coreprotocolcommand->SetType(type);
  coreprotocolcommand->GetTypeString()->Set(command);
  coreprotocolcommand->SetBidirectionalityMode(bidirectionalitymode);

  return commands.Add(coreprotocolcommand);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCOREPROTOCOL::Commands_Get(XCHAR* command)
* @brief      Commands get
* @ingroup    DATAIO
* 
* @param[in]  command : Command pointer to use.
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL::Commands_Get(XCHAR* command)
{
  if(!command)
    {
      return false;
    }

  for(XDWORD c=0; c<commands.GetSize(); c++)
    {
      DIOCOREPROTOCOL_COMMAND* coreprotocolcommand = commands.Get(c);
      if(coreprotocolcommand)
        {
          if(!coreprotocolcommand->GetTypeString()->Compare(command, true))
            {
               return c; 
            }
        }
    }

  return 0;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XCHAR* DIOCOREPROTOCOL::Commands_Get(XDWORD type)
* @brief      Commands get
* @ingroup    DATAIO
* 
* @param[in]  type : Type value.
* 
* @return     XCHAR* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XCHAR* DIOCOREPROTOCOL::Commands_Get(XDWORD type)
{
  if(!type)
    {
      return NULL;
    }

  for(XDWORD c=0; c<commands.GetSize(); c++)
    {
      DIOCOREPROTOCOL_COMMAND* coreprotocolcommand = commands.Get(c);
      if(coreprotocolcommand)
        {
          if(coreprotocolcommand->GetType() == type)
            {
               return coreprotocolcommand->GetTypeString()->Get(); 
            }
        }
    }

  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_COMMAND* DIOCOREPROTOCOL::Commands_GetCoreProtocol(XDWORD type)
* @brief      Commands get core protocol
* @ingroup    DATAIO
* 
* @param[in]  type : Type value.
* 
* @return     DIOCOREPROTOCOL_COMMAND* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_COMMAND* DIOCOREPROTOCOL::Commands_GetCoreProtocol(XDWORD type)
{
  if(!type)
    {
      return NULL;
    }

  for(XDWORD c=0; c<commands.GetSize(); c++)
    {
      DIOCOREPROTOCOL_COMMAND* coreprotocolcommand = commands.Get(c);
      if(coreprotocolcommand)
        {
          if(coreprotocolcommand->GetType() == type)
            {
               return coreprotocolcommand; 
            }
        }
    }

  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL::Commands_DeleteAll()
* @brief      Commands GEN_DELETE all
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL::Commands_DeleteAll()
{
  if(commands.IsEmpty())
    {
      return false;
    }
    
  commands.DeleteContents();
  commands.DeleteAll();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XVECTOR<DIOCOREPROTOCOL_UPDATECLASS*>* DIOCOREPROTOCOL::UpdateClass_GetAll()
* @brief      Update class get all
* @ingroup    DATAIO
* 
* @return     XVECTOR<DIOCOREPROTOCOL_UPDATECLASS*>* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XVECTOR<DIOCOREPROTOCOL_UPDATECLASS*>*  DIOCOREPROTOCOL::UpdateClass_GetAll()
{
  return &updateclasses;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL::UpdateClass_Add(XCHAR* classname, XSERIALIZABLE* classptr, bool requieredinitialupdate, XDWORD timetoupdate, XDWORD flags)
* @brief      update class  add
* @ingroup    DATAIO
* 
* @param[in]  classname : Classname pointer to use.
* @param[in]  classptr : Classptr pointer to use.
* @param[in]  requieredinitialupdate : Requieredinitialupdate value.
* @param[in]  timetoupdate : Timetoupdate value.
* @param[in]  flags : Flags value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL::UpdateClass_Add(XCHAR* classname, XSERIALIZABLE* classptr, bool requieredinitialupdate, XDWORD timetoupdate, XDWORD flags)
{
  if(!classname)
    {
      return false;
    }

  if(!classptr)
    {
      return false;
    }

  if(UpdateClass_Get(classname))
    {
      return false;
    }

  DIOCOREPROTOCOL_UPDATECLASS* updateclass =  GEN_NEW DIOCOREPROTOCOL_UPDATECLASS();
  if(!updateclass)
    {
      return false;
    }

  updateclass->GetClassName()->Set(classname);
  if(updateclass->GetClassName()->IsEmpty())
    {
      GEN_DELETE updateclass;
      return false;
    }

  updateclass->SetClassPtr(classptr);  
  updateclass->SetRequieredInitialUpdate(requieredinitialupdate);
  updateclass->SetTimeToUpdate(timetoupdate);
  updateclass->SetFlags(flags);
 
  updateclass->InitCache();

  return updateclasses.Add(updateclass);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_UPDATECLASS* DIOCOREPROTOCOL::UpdateClass_Get(XCHAR* classname)
* @brief      Update class get
* @ingroup    DATAIO
* 
* @param[in]  classname : Classname pointer to use.
* 
* @return     DIOCOREPROTOCOL_UPDATECLASS* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_UPDATECLASS* DIOCOREPROTOCOL::UpdateClass_Get(XCHAR* classname)
{
  if(!classname)
    {
      return NULL;
    }

  for(XDWORD c=0; c<updateclasses.GetSize(); c++)
    {
      DIOCOREPROTOCOL_UPDATECLASS* coreprotocolupdateclass = updateclasses.Get(c);
      if(coreprotocolupdateclass)
        {
          if(!coreprotocolupdateclass->GetClassName()->Compare(classname, true))
            {
              return coreprotocolupdateclass; 
            }
        }
    }

  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL::UpdateClass_DeleteAll()
* @brief      Update class GEN_DELETE all
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL::UpdateClass_DeleteAll()
{
  if(updateclasses.IsEmpty())
    {
      return false;
    }

  updateclasses.DeleteContents();
  updateclasses.DeleteAll();  

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL::ShowDebug(bool send, DIOCOREPROTOCOL_HEADER* header, XBUFFER& content, XDWORD sizeallmessage, bool showlongformat)
* @brief      Show debug
* @ingroup    DATAIO
* 
* @param[in]  send : Send value.
* @param[in]  header : Header pointer to use.
* @param[in]  content : Content value.
* @param[in]  sizeallmessage : Sizeallmessage value.
* @param[in]  showlongformat : Showlongformat value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL::ShowDebug(bool send, DIOCOREPROTOCOL_HEADER* header, XBUFFER& content, XDWORD sizeallmessage, bool showlongformat)
{
  XBUFFER   contentresult;  
  int       colormsg = XTRACE_COLOR_PURPLE;
  XSTRING   title; 
 
  if(!header)
    {
      return false;
    }
 
  if(!send)
    {
      colormsg = XTRACE_COLOR_GREEN;
  
      title.Format(NL("[CoreProtocol] Read message  [%5d bytes] : "), sizeallmessage); 
    }  
   else 
    {
      title.Format(NL("[CoreProtocol] Write message [%5d bytes] : "), sizeallmessage);  
    }

  if(!showlongformat)
    {
      XSTRING ID_message;
      XSTRING operationstring;

      header->GetIDMessage()->GetToString(ID_message);

      #ifdef DIOCOREPROTOCOL_HUMANFORMAT_ACTIVE
      header->GetOperationToString(operationstring);
      title.AddFormat(NL("%-20s %-15s [%s] "), ID_message.Get(), operationstring.Get(), header->GetOperationParam()->Get()); 
      #else
      title.AddFormat(NL("%-20s %03d [%s] "), ID_message.Get(), header->GetOperation(), header->GetOperationParam()->Get()); 
      #endif

      XTRACE_PRINTCOLOR(colormsg, title.Get()); 
    }
   else
    {
      XTRACE_PRINTCOLOR(colormsg, title.Get()); 

      if((header->GetSerializationFormat() == DIOCOREPROTOCOL_SERIALIZATIONFORMAT_JSON) && header->GetSerializationXFileJSON() && header->GetSerializationXFileJSON()->GetRoot())
        {  
          if(!header->GetSerializationXFileJSON()->GetRoot()->GetValues()->GetSize())
            {
              header->Serialize();
            }

          header->GetSerializationXFileJSON()->ShowTraceJSON(colormsg);
        }
       else
        {
          XBUFFER headerdump;

          if(DIOCOREPROTOCOL_SERIALIZATION::SerializeToBuffer(header->GetSerializationFormat(), header, headerdump))
            {
              XTRACE_PRINTDATABLOCKCOLOR(colormsg, headerdump);
            }
        }

      if(header->GetContentCompressSize())
        {
          contentresult.Resize(header->GetContentSize());
          compressor->Decompress(content.Get(), header->GetContentCompressSize(), &contentresult);
        }
       else  
        {
          contentresult.CopyFrom(content);
        }  
  
      switch(header->GetContentType())
        {
          case DIOCOREPROTOCOL_HEADER_CONTENTTYPE_NONE      : break;
  
          case DIOCOREPROTOCOL_HEADER_CONTENTTYPE_BINARY    : XTRACE_PRINTDATABLOCKCOLOR(colormsg, contentresult);
                                                              break; 
  
          case DIOCOREPROTOCOL_HEADER_CONTENTTYPE_TEXT      : { XSTRING string;
  
                                                                string.ConvertFromUTF8(contentresult);
                                                                XTRACE_PRINTCOLOR(colormsg, string.Get());
                                                              }
                                                              break;
  
          case DIOCOREPROTOCOL_HEADER_CONTENTTYPE_JSON      : { XFILEJSON xfileJSON;   
                                                            
                                                                xfileJSON.AddBufferLines(XFILETXTFORMATCHAR_UTF8, contentresult);
                                                                xfileJSON.DecodeAllLines();
                                                                xfileJSON.ShowTraceJSON(colormsg);                                                                  
                                                              }
                                                              break;

          case DIOCOREPROTOCOL_HEADER_CONTENTTYPE_MSGPACK   :
          case DIOCOREPROTOCOL_HEADER_CONTENTTYPE_XML       : XTRACE_PRINTDATABLOCKCOLOR(colormsg, contentresult);
                                                              break;
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL::GenerateHeaderToSend(DIOCOREPROTOCOL_HEADER* header, XBUFFER& headersenddata, XWORD* headersize)
* @brief      Generate header to send
* @ingroup    DATAIO
* 
* @param[in]  header : Header pointer to use.
* @param[in]  headersenddata : Headersenddata value.
* @param[in]  headersize : Headersize pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL::GenerateHeaderToSend(DIOCOREPROTOCOL_HEADER* header, XBUFFER& headersenddata, XWORD* headersize)
{
  XBUFFER                                 headerbuffer;
  DIOCOREPROTOCOL_SERIALIZATIONFORMAT     format = DIOCOREPROTOCOL_SERIALIZATIONFORMAT_JSON;

  if(!header)
    {
      return false;
    }

  headersenddata.Empty();

  if(protocolCFG)
    {
      format = protocolCFG->GetSerializationFormat();
    }

  if(!header->SetSerializationFormat(format))
    {
      return false;
    }

  // The serialized root is self-delimiting (JSON, XML, BER or MessagePack).
  // IsCompressHeader is ignored for framing so the reader does not need a GEN1
  // magic, size or CRC prefix. Content compression stays in CompressContent.
  if(!DIOCOREPROTOCOL_SERIALIZATION::SerializeToBuffer(format, header, headerbuffer))
    {
      return false;
    }

  if(headersize)
    {
      (*headersize) = (XWORD)headerbuffer.GetSize();
    }

  headersenddata.Add(headerbuffer);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL::SendData(XBUFFER& senddata)
* @brief      Send data
* @ingroup    DATAIO
* 
* @param[in]  senddata : Senddata value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL::SendData(XBUFFER& senddata)
{
  bool occupated = false;
  bool status    = false;
  bool locked    = false;

  if(!protocolCFG)
    {
      return false;
    }

  if(!diostream)
    {
      return false;
    }

  // Serialize TX across threads (heartbeat vs chunked File_Ask/File_Send on HALF).
  if(send_xmutex)
    {
      send_xmutex->Lock();
      locked = true;
    }

  if(protocolCFG->Channel_IsHalf())
    {
      // HALF LBT: wait for a short quiet window before TX. Cap the wait so File_*
      // is not stalled forever. NEVER Empty() the RX buffer here — that discarded
      // peer frames (challenge/hello/chunks) and caused hello storms with no reply.
      XTIMER* xtimer = GEN_XFACTORY.CreateTimer();
      XTIMER* quiet  = GEN_XFACTORY.CreateTimer();
      if(xtimer && quiet)
        {
          const XDWORD quiet_ms     = 80;
          const XDWORD lbt_giveup_ms = 500;
          XBUFFER*     inbuf        = diostream->GetInXBuffer();

          xtimer->Reset();
          quiet->Reset();

          while(1)
            {
              if(inbuf && inbuf->GetSize())
                {
                  // Bus busy / peer TX in flight — wait for Read path to consume.
                  quiet->Reset();
                }
               else if(quiet->GetMeasureMilliSeconds() >= quiet_ms)
                {
                  break;
                }

              if(xtimer->GetMeasureMilliSeconds() >= lbt_giveup_ms)
                {
                  // Give up waiting; leave RX intact for ReceivedMsg.
                  break;
                }

              GEN_XSLEEP.MilliSeconds(5);
            }
        }
       else
        {
          occupated = true;
        }

      if(xtimer)
        {
          GEN_XFACTORY.DeleteTimer(xtimer);
        }
      if(quiet)
        {
          GEN_XFACTORY.DeleteTimer(quiet);
        }

      if(occupated)
        {
          if(locked)
            {
              send_xmutex->UnLock();
            }
          return false;
        }
    }

  if(protocolCFG->GetIsEncapsulatedBase64())
    { 
      HASHCRC32 hashCRC32;
      XDWORD    CRC32value = 0;
      XSTRING   base64senddata;
      XSTRING   base64header;

      hashCRC32.Do(senddata);  
      CRC32value = hashCRC32.GetResultCRC32();

      base64senddata.ConvertBinaryToBase64(senddata);   

      base64header.Format(NL("%010d%08X"), base64senddata.GetSize(), CRC32value); 
      base64senddata.Insert(base64header, 0);          
      base64senddata.ConvertToUTF8(senddata, false);
    }

  // ------------------------------------------------------------------------------------------------------------------------  
  
  /*
  XBYTE color = XTRACE_COLOR_PURPLE;

  XTRACE_PRINTCOLOR(color, NL("WRITE > > > > > > > > > > >"));     
  XTRACE_PRINTDATABLOCKCOLOR(color, senddata);   
  */
  
  // ------------------------------------------------------------------------------------------------------------------------
     
  status = diostream->Write(senddata);

  if(protocolCFG->Channel_IsHalf())
    {
      if(status)
        {
          status = diostream->WaitToFlushOutXBuffer(protocolCFG->Channel_GetTimeOutSendData());
          if(status)
            {
              // Brief settle after flush. File_* still adds its own multi-second
              // inter-chunk gaps; keep this short so handshake stays snappy.
              GEN_XSLEEP.MilliSeconds(200);

              // Drop local line-echo / residual only AFTER our TX. Doing this in
              // LBT-before-TX discarded peer frames (challenge/hello) and caused
              // hello storms; doing nothing left echo that desynced File_* CRC.
              if(diostream->GetInXBuffer() && diostream->GetInXBuffer()->GetSize())
                {
                  diostream->GetInXBuffer()->Empty();
                }
            }
        }
    }

  if(locked)
    {
      send_xmutex->UnLock();
    }

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL::CompressContent(DIOCOREPROTOCOL_HEADER* header, XBUFFER& content, XBUFFER& contentresult)
* @brief      Compress content
* @ingroup    DATAIO
* 
* @param[in]  header : Header pointer to use.
* @param[in]  content : Content value.
* @param[in]  contentresult : Output contentresult.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL::CompressContent(DIOCOREPROTOCOL_HEADER* header, XBUFFER& content, XBUFFER& contentresult)
{
  bool status = false;

  if(protocolCFG)
    {    
      if(protocolCFG->GetIsCompressContent())
        {
          if(content.GetSize() >= protocolCFG->GetMinSizeCompressContent())
            {
              if(compressor->Compress(content.Get(), content.GetSize(), &contentresult))
                {
                  if(content.GetSize() > contentresult.GetSize()) 
                    {
                      header->SetContentCompressSize(contentresult.GetSize());   
                      status = true; 
                    }
                }    
            }
        }
    }

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCOREPROTOCOL::ReceivedMsg(DIOCOREPROTOCOL_HEADER& header, XBUFFER& content)
* @brief      Received msg
* @ingroup    DATAIO
* 
* @param[in]  header : Header value.
* @param[in]  content : Content value.
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/

bool DIOCOREPROTOCOL::DIOCOREPROTOCOL_CopyReadBufferBytes(XBUFFER* readbuffer, XBUFFER& dest, XDWORD nbytes)
{
  dest.Empty();

  if(!readbuffer || !nbytes)
    {
      return false;
    }

  // GetSize() takes the buffer mutex, and that mutex is not recursive.
  // Lock first, then copy. The socket thread only appends, so a length
  // sampled before this call stays inside the locked buffer.
  bool locked = readbuffer->SetBlocked(true);
  XBYTE* data = readbuffer->Get();
  bool   status = false;

  if(data)
    {
      status = dest.Add(data, nbytes);
    }

  if(locked)
    {
      readbuffer->SetBlocked(false);
    }

  return status;
}

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL::FastCipher_IsActive()
{
  return fastcipher_active;
}


bool DIOCOREPROTOCOL::FastCipher_ShouldProtect(DIOCOREPROTOCOL_HEADER_OPERATION operation)
{
  if(!fastcipher_active)
    {
      return false;
    }

  if((operation == DIOCOREPROTOCOL_HEADER_OPERATION_KEYEXCHANGE) ||
     (operation == DIOCOREPROTOCOL_HEADER_OPERATION_AUTHENTICATE))
    {
      return false;
    }

  return true;
}


bool DIOCOREPROTOCOL::FastCipher_BuildNonce(XQWORD counter, XBUFFER& nonce)
{
  XBYTE raw[DIOCOREPROTOCOL_FASTCIPHER_NONCE_SIZE];

  memset(raw, 0, sizeof(raw));
  raw[4]  = (XBYTE)((counter >> 56) & 0xFF);
  raw[5]  = (XBYTE)((counter >> 48) & 0xFF);
  raw[6]  = (XBYTE)((counter >> 40) & 0xFF);
  raw[7]  = (XBYTE)((counter >> 32) & 0xFF);
  raw[8]  = (XBYTE)((counter >> 24) & 0xFF);
  raw[9]  = (XBYTE)((counter >> 16) & 0xFF);
  raw[10] = (XBYTE)((counter >>  8) & 0xFF);
  raw[11] = (XBYTE)((counter      ) & 0xFF);

  nonce.Empty();
  return nonce.Add(raw, DIOCOREPROTOCOL_FASTCIPHER_NONCE_SIZE);
}


bool DIOCOREPROTOCOL::FastCipher_Activate(XBYTE* sharedsecret, XDWORD sharedsize, bool isserver)
{
  HASHSHA2              hash(HASHSHA2TYPE_256);
  CIPHERHKDF            hkdf(&hash);
  XBUFFER               salt;
  XBUFFER               ikm;
  XBUFFER               prk;
  XBUFFER               okm;
  XBUFFER               context;
  XBUFFER               key_s2c;
  XBUFFER               key_c2s;

  FastCipher_Clear();

  if(!sharedsecret || (sharedsize != DIOCOREPROTOCOL_FASTCIPHER_KEY_SIZE))
    {
      return false;
    }

  if(!ikm.Add(sharedsecret, sharedsize))
    {
      return false;
    }

  hkdf.SetLabelPrefix(NL(""));

  if(!hkdf.Extract(salt, ikm, prk))
    {
      return false;
    }

  if(!hkdf.ExpandLabel(prk, NL("CoreProtocol fastcipher s2c"), context, DIOCOREPROTOCOL_FASTCIPHER_KEY_SIZE, key_s2c) ||
     !hkdf.ExpandLabel(prk, NL("CoreProtocol fastcipher c2s"), context, DIOCOREPROTOCOL_FASTCIPHER_KEY_SIZE, key_c2s))
    {
      return false;
    }

  fastcipher_sendkey = GEN_NEW CIPHERKEYSYMMETRICAL();
  fastcipher_recvkey = GEN_NEW CIPHERKEYSYMMETRICAL();
  fastcipher_send    = GEN_NEW CIPHERAESGCM();
  fastcipher_recv    = GEN_NEW CIPHERAESGCM();

  if(!fastcipher_sendkey || !fastcipher_recvkey || !fastcipher_send || !fastcipher_recv)
    {
      FastCipher_Clear();
      return false;
    }

  if(isserver)
    {
      if(!fastcipher_sendkey->Set(key_s2c) || !fastcipher_recvkey->Set(key_c2s))
        {
          FastCipher_Clear();
          return false;
        }
    }
   else
    {
      if(!fastcipher_sendkey->Set(key_c2s) || !fastcipher_recvkey->Set(key_s2c))
        {
          FastCipher_Clear();
          return false;
        }
    }

  if(!fastcipher_send->SetKey(fastcipher_sendkey) || !fastcipher_recv->SetKey(fastcipher_recvkey))
    {
      FastCipher_Clear();
      return false;
    }

  fastcipher_send_counter = 0;
  fastcipher_recv_counter = 0;
  fastcipher_active       = true;

  return true;
}


void DIOCOREPROTOCOL::FastCipher_Clear()
{
  fastcipher_active       = false;
  fastcipher_send_counter = 0;
  fastcipher_recv_counter = 0;

  GEN_DELETE(fastcipher_send);
  GEN_DELETE(fastcipher_recv);
  GEN_DELETE(fastcipher_sendkey);
  GEN_DELETE(fastcipher_recvkey);

  fastcipher_send    = NULL;
  fastcipher_recv    = NULL;
  fastcipher_sendkey = NULL;
  fastcipher_recvkey = NULL;
}


bool DIOCOREPROTOCOL::FastCipher_ProtectContent(XBUFFER& content)
{
  XBUFFER nonce;
  XBUFFER aad;
  XBUFFER tag;
  XBUFFER plain;

  if(!fastcipher_active || !fastcipher_send)
    {
      return false;
    }

  plain.CopyFrom(content);

  if(!FastCipher_BuildNonce(fastcipher_send_counter, nonce))
    {
      return false;
    }

  if(!fastcipher_send->CipherAEAD(plain, nonce, aad, tag) || !fastcipher_send->GetResult())
    {
      return false;
    }

  if(tag.GetSize() != DIOCOREPROTOCOL_FASTCIPHER_TAG_SIZE)
    {
      return false;
    }

  content.Empty();
  if(!content.Add(nonce) ||
     !content.Add((*fastcipher_send->GetResult())) ||
     !content.Add(tag))
    {
      return false;
    }

  fastcipher_send_counter++;
  return true;
}


bool DIOCOREPROTOCOL::FastCipher_UnprotectContent(XBUFFER& content)
{
  XBUFFER nonce;
  XBUFFER aad;
  XBUFFER tag;
  XBUFFER ciphertext;
  XDWORD  minsize = DIOCOREPROTOCOL_FASTCIPHER_OVERHEAD;

  if(!fastcipher_active || !fastcipher_recv)
    {
      return false;
    }

  if(content.GetSize() < minsize)
    {
      return false;
    }

  if(!nonce.Add(&content.Get()[0], DIOCOREPROTOCOL_FASTCIPHER_NONCE_SIZE))
    {
      return false;
    }

  XDWORD ctsize = content.GetSize() - DIOCOREPROTOCOL_FASTCIPHER_OVERHEAD;
  if(ctsize && !ciphertext.Add(&content.Get()[DIOCOREPROTOCOL_FASTCIPHER_NONCE_SIZE], ctsize))
    {
      return false;
    }

  if(!tag.Add(&content.Get()[DIOCOREPROTOCOL_FASTCIPHER_NONCE_SIZE + ctsize], DIOCOREPROTOCOL_FASTCIPHER_TAG_SIZE))
    {
      return false;
    }

  if(!fastcipher_recv->UncipherAEAD(ciphertext, nonce, aad, tag) || !fastcipher_recv->GetResult())
    {
      return false;
    }

  content.CopyFrom((*fastcipher_recv->GetResult()));
  fastcipher_recv_counter++;
  return true;
}


void DIOCOREPROTOCOL::Clean()
{
  protocolCFG                           = NULL;
  diostream                             = NULL;
  
  compressmanager                       = NULL;
  compressor                            = NULL;
  send_xmutex                           = NULL;
  
  initialization                        = false;
  protocol_id.Empty();

  fastcipher_active                     = false;
  fastcipher_send                       = NULL;
  fastcipher_recv                       = NULL;
  fastcipher_sendkey                    = NULL;
  fastcipher_recvkey                    = NULL;
  fastcipher_send_counter               = 0;
  fastcipher_recv_counter               = 0;

  half_rx_desync                        = false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL::Half_ConsumeRxDesync()
* @brief      Half consume RX desync
* @ingroup    DATAIO
*
* @return     bool : true once per HALF RX framing flush (caller should drop partial chunk assemblies).
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL::Half_ConsumeRxDesync()
{
  if(!half_rx_desync)
    {
      return false;
    }

  half_rx_desync = false;
  return true;
}




