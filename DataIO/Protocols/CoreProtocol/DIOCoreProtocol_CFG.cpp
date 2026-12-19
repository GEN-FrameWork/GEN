/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOCoreProtocol_CFG.cpp
* 
* @class      DIOCOREPROTOCOL_CFG
* @brief      Data Input/Output Core Protocol CFG class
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

#include "DIOCoreProtocol_CFG.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_CFG::DIOCOREPROTOCOL_CFG()
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_CFG::DIOCOREPROTOCOL_CFG()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_CFG::~DIOCOREPROTOCOL_CFG()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_CFG::~DIOCOREPROTOCOL_CFG()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CFG::GetIsServer()
* @brief      Get is server
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CFG::GetIsServer()
{
  return isserver;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CFG::SetIsServer(bool isserver)
* @brief      Set is server
* @ingroup    DATAIO
* 
* @param[in]  isserver : Isserver value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CFG::SetIsServer(bool isserver)
{
  this->isserver = isserver;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CFG::GetIsCompressHeader()
* @brief      get is compress header
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CFG::GetIsCompressHeader()
{
  return iscompressheader;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CFG::SetIsCompressHeader(bool iscompressheader)
* @brief      set is compress header
* @ingroup    DATAIO
* 
* @param[in]  iscompressheader : Iscompressheader value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CFG::SetIsCompressHeader(bool iscompressheader)
{
  this->iscompressheader = iscompressheader;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CFG::GetIsCompressContent()
* @brief      get is compress content
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CFG::GetIsCompressContent()
{
  return iscompresscontent;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CFG::SetIsCompressContent(bool iscompresscontent)
* @brief      set is compress content
* @ingroup    DATAIO
* 
* @param[in]  iscompresscontent : Iscompresscontent value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CFG::SetIsCompressContent(bool iscompresscontent)
{
  this->iscompresscontent = iscompresscontent;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CFG::GetIsEncapsulatedBase64()
* @brief      get is encapsulated base64
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CFG::GetIsEncapsulatedBase64()
{
  return isencapsulatedbase64;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CFG::SetIsEncapsulatedBase64(bool isencapsulatedbase64)
* @brief      set is encapsulated base64
* @ingroup    DATAIO
* 
* @param[in]  isencapsulatedbase64 : Isencapsulatedbase64 value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CFG::SetIsEncapsulatedBase64(bool isencapsulatedbase64)
{
  this->isencapsulatedbase64 = isencapsulatedbase64;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCOREPROTOCOL_CFG::GetMinSizeCompressContent()
* @brief      Get min size compress content
* @ingroup    DATAIO
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_CFG::GetMinSizeCompressContent()
{
  return minsizecompresscontent;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CFG::SetMinSizeCompressContent(XDWORD minsizecompresscontent)
* @brief      Set min size compress content
* @ingroup    DATAIO
* 
* @param[in]  minsizecompresscontent : Minsizecompresscontent value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CFG::SetMinSizeCompressContent(XDWORD minsizecompresscontent)
{
  this->minsizecompresscontent = minsizecompresscontent;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CFG::GetIsCipher()
* @brief      Get is cipher
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CFG::GetIsCipher()
{
  return (ciphermode == DIOCOREPROTOCOL_CIPHERMODE_FASTCIPHER) || iscipher;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CFG::SetIsCipher(bool iscipher)
* @brief      Set is cipher
* @ingroup    DATAIO
* 
* @param[in]  iscipher : Legacy flag; true maps to FASTCIPHER, false to NONE when not TLS.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CFG::SetIsCipher(bool iscipher)
{
  this->iscipher = iscipher;

  if(iscipher)
    {
      if(ciphermode == DIOCOREPROTOCOL_CIPHERMODE_NONE)
        {
          ciphermode = DIOCOREPROTOCOL_CIPHERMODE_FASTCIPHER;
        }
    }
   else if(ciphermode == DIOCOREPROTOCOL_CIPHERMODE_FASTCIPHER)
    {
      ciphermode = DIOCOREPROTOCOL_CIPHERMODE_NONE;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_CIPHERMODE DIOCOREPROTOCOL_CFG::GetCipherMode()
* @brief      Get cipher mode
* @ingroup    DATAIO
* 
* @return     DIOCOREPROTOCOL_CIPHERMODE : none, tls or fastcipher.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_CIPHERMODE DIOCOREPROTOCOL_CFG::GetCipherMode()
{
  return ciphermode;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CFG::SetCipherMode(DIOCOREPROTOCOL_CIPHERMODE ciphermode)
* @brief      Set cipher mode
* @ingroup    DATAIO
* 
* @param[in]  ciphermode : none, tls or fastcipher.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CFG::SetCipherMode(DIOCOREPROTOCOL_CIPHERMODE ciphermode)
{
  this->ciphermode = ciphermode;
  this->iscipher   = (ciphermode == DIOCOREPROTOCOL_CIPHERMODE_FASTCIPHER);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CFG::CipherMode_FromString(XCHAR* string, DIOCOREPROTOCOL_CIPHERMODE& ciphermode)
* @brief      Cipher mode from string
* @ingroup    DATAIO
* 
* @param[in]  string : none, tls or fastcipher.
* @param[out] ciphermode : Parsed mode.
* 
* @return     bool : true if the string was recognized.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CFG::CipherMode_FromString(XCHAR* string, DIOCOREPROTOCOL_CIPHERMODE& ciphermode)
{
  XSTRING value;

  if(!string)
    {
      return false;
    }

  value = string;

  if(!value.Compare(NL("none"), true) || value.IsEmpty())
    {
      ciphermode = DIOCOREPROTOCOL_CIPHERMODE_NONE;
      return true;
    }

  if(!value.Compare(NL("tls"), true))
    {
      ciphermode = DIOCOREPROTOCOL_CIPHERMODE_TLS;
      return true;
    }

  if(!value.Compare(NL("fastcipher"), true))
    {
      ciphermode = DIOCOREPROTOCOL_CIPHERMODE_FASTCIPHER;
      return true;
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CFG::CipherMode_ToString(DIOCOREPROTOCOL_CIPHERMODE ciphermode, XSTRING& string)
* @brief      Cipher mode to string
* @ingroup    DATAIO
* 
* @param[in]  ciphermode : Mode value.
* @param[out] string : Output string.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CFG::CipherMode_ToString(DIOCOREPROTOCOL_CIPHERMODE ciphermode, XSTRING& string)
{
  switch(ciphermode)
    {
      case DIOCOREPROTOCOL_CIPHERMODE_NONE       : string = NL("none");       return true;
      case DIOCOREPROTOCOL_CIPHERMODE_TLS        : string = NL("tls");        return true;
      case DIOCOREPROTOCOL_CIPHERMODE_FASTCIPHER : string = NL("fastcipher"); return true;
                                       default   : string.Empty();            return false;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_AUTHENTICATIONMODE DIOCOREPROTOCOL_CFG::GetAuthenticationMode()
* @brief      Get authentication mode
* @ingroup    DATAIO
* 
* @return     DIOCOREPROTOCOL_AUTHENTICATIONMODE : Selected device authentication mode.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_AUTHENTICATIONMODE DIOCOREPROTOCOL_CFG::GetAuthenticationMode()
{
  return authenticationmode;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CFG::SetAuthenticationMode(DIOCOREPROTOCOL_AUTHENTICATIONMODE authenticationmode)
* @brief      Set authentication mode
* @ingroup    DATAIO
* 
* @param[in]  authenticationmode : Device authentication mode (NONE, MTLS or CHALLENGE).
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CFG::SetAuthenticationMode(DIOCOREPROTOCOL_AUTHENTICATIONMODE authenticationmode)
{
  this->authenticationmode = authenticationmode;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_SERIALIZATIONFORMAT DIOCOREPROTOCOL_CFG::GetSerializationFormat()
* @brief      Get serialization format
* @ingroup    DATAIO
* 
* @return     DIOCOREPROTOCOL_SERIALIZATIONFORMAT : Active wire format. JSON when unset.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_SERIALIZATIONFORMAT DIOCOREPROTOCOL_CFG::GetSerializationFormat()
{
  return serializationformat;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CFG::SetSerializationFormat(DIOCOREPROTOCOL_SERIALIZATIONFORMAT serializationformat)
* @brief      Set serialization format
* @ingroup    DATAIO
* 
* @param[in]  serializationformat : Wire format used for headers and class payloads.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CFG::SetSerializationFormat(DIOCOREPROTOCOL_SERIALIZATIONFORMAT serializationformat)
{
  this->serializationformat = serializationformat;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCOREPROTOCOL_CFG::GetTimeOutNoResponse()
* @brief      Get time out no response
* @ingroup    DATAIO
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_CFG::GetTimeOutNoResponse()
{
  return timeoutnoresponse;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CFG::SetTimeOutNoResponse(XDWORD timeoutnoresponse)
* @brief      Set time out no response
* @ingroup    DATAIO
* 
* @param[in]  timeoutnoresponse : Timeoutnoresponse value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CFG::SetTimeOutNoResponse(XDWORD timeoutnoresponse)
{
  this->timeoutnoresponse = timeoutnoresponse;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCOREPROTOCOL_CFG::GetTimeToEliminateConnectionDisconnect()
* @brief      Get time to eliminate connection disconnect
* @ingroup    DATAIO
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_CFG::GetTimeToEliminateConnectionDisconnect()
{
  return timetoeliminateconnectiondisconnect;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CFG::SetTimeToEliminateConnectionDisconnect(XDWORD timetoeliminateconnectiondisconnect)
* @brief      Set time to eliminate connection disconnect
* @ingroup    DATAIO
* 
* @param[in]  timetoeliminateconnectiondisconnect : Timetoeliminateconnectiondisconnect value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CFG::SetTimeToEliminateConnectionDisconnect(XDWORD timetoeliminateconnectiondisconnect)
{
  this->timetoeliminateconnectiondisconnect = timetoeliminateconnectiondisconnect;
}  
 
  
/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCOREPROTOCOL_CFG::GetTimeToCheckConnection()
* @brief      Get time to check connection
* @ingroup    DATAIO
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_CFG::GetTimeToCheckConnection()
{
  return timetocheckconnection;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CFG::SetTimeToCheckConnection(XDWORD timetocheckconnection)
* @brief      Set time to check connection
* @ingroup    DATAIO
* 
* @param[in]  timetocheckconnection : Timetocheckconnection value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CFG::SetTimeToCheckConnection(XDWORD timetocheckconnection)
{
  this->timetocheckconnection = timetocheckconnection;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCOREPROTOCOL_CFG::GetNTrysToCheckConnection()
* @brief      Get N trys to check connection
* @ingroup    DATAIO
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_CFG::GetNTrysToCheckConnection()
{
  return ntrystocheckconnection;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CFG::SetNTrysToCheckConnection(XDWORD ntrystocheckconnection)
* @brief      Set N trys to check connection
* @ingroup    DATAIO
* 
* @param[in]  ntrystocheckconnection : Ntrystocheckconnection value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CFG::SetNTrysToCheckConnection(XDWORD ntrystocheckconnection)
{
  this->ntrystocheckconnection = ntrystocheckconnection;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CFG::BusMode_Activate(bool activate, XDWORD timeoutbusfree, XDWORD timeoutsenddata)
* @brief      bus mode  activate
* @ingroup    DATAIO
* 
* @param[in]  activate : Activate value.
* @param[in]  timeoutbusfree : Timeoutbusfree value.
* @param[in]  timeoutsenddata : Timeoutsenddata value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CFG::BusMode_Activate(bool activate, XDWORD timeoutbusfree, XDWORD timeoutsenddata)
{
  busmodeactive           = activate;
  busmodetimeoutbusfree   = timeoutbusfree;
  busmodetimeoutsenddata  = timeoutsenddata;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CFG::BusMode_IsActive()
* @brief      bus mode  is active
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CFG::BusMode_IsActive()
{
  return busmodeactive;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCOREPROTOCOL_CFG::BusMode_GetTimeOutBusFree()
* @brief      bus mode  get time out bus free
* @ingroup    DATAIO
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_CFG::BusMode_GetTimeOutBusFree()
{
  return busmodetimeoutbusfree;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCOREPROTOCOL_CFG::BusMode_GetTimeOutSendData()
* @brief      bus mode  get time out send data
* @ingroup    DATAIO
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_CFG::BusMode_GetTimeOutSendData()
{
  return busmodetimeoutsenddata;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_CHANNELMODE DIOCOREPROTOCOL_CFG::GetChannelMode()
* @brief      Get channel mode
* @ingroup    DATAIO
* 
* @return     DIOCOREPROTOCOL_CHANNELMODE : DUPLEX (default) or HALF.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_CHANNELMODE DIOCOREPROTOCOL_CFG::GetChannelMode()
{
  return channelmode;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CFG::SetChannelMode(DIOCOREPROTOCOL_CHANNELMODE channelmode)
* @brief      Set channel mode
* @ingroup    DATAIO
* 
* @param[in]  channelmode : DUPLEX or HALF (half-duplex medium policy).
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CFG::SetChannelMode(DIOCOREPROTOCOL_CHANNELMODE channelmode)
{
  this->channelmode = channelmode;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CFG::Channel_IsHalf()
* @brief      Channel is half
* @ingroup    DATAIO
* 
* @return     bool : true when HALF channel mode is set or legacy BusMode is active.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CFG::Channel_IsHalf()
{
  return ((channelmode == DIOCOREPROTOCOL_CHANNELMODE_HALF) || busmodeactive);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCOREPROTOCOL_CFG::Channel_GetTimeOutBusFree()
* @brief      Channel get time out bus free
* @ingroup    DATAIO
* 
* @return     XDWORD : Listen-before-talk wait used by half-duplex send.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_CFG::Channel_GetTimeOutBusFree()
{
  if(channelmode == DIOCOREPROTOCOL_CHANNELMODE_HALF)
    {
      return half_timeoutbusfree;
    }

  return busmodetimeoutbusfree;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCOREPROTOCOL_CFG::Channel_GetTimeOutSendData()
* @brief      Channel get time out send data
* @ingroup    DATAIO
* 
* @return     XDWORD : Flush wait used by half-duplex send.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_CFG::Channel_GetTimeOutSendData()
{
  if(channelmode == DIOCOREPROTOCOL_CHANNELMODE_HALF)
    {
      return half_timeoutsenddata;
    }

  return busmodetimeoutsenddata;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCOREPROTOCOL_CFG::GetHalfTimeOutBusFree()
* @brief      Get half time out bus free
* @ingroup    DATAIO
* 
* @return     XDWORD : HALF listen-before-talk timeout in seconds.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_CFG::GetHalfTimeOutBusFree()
{
  return half_timeoutbusfree;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CFG::SetHalfTimeOutBusFree(XDWORD half_timeoutbusfree)
* @brief      Set half time out bus free
* @ingroup    DATAIO
* 
* @param[in]  half_timeoutbusfree : HALF listen-before-talk timeout in seconds.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CFG::SetHalfTimeOutBusFree(XDWORD half_timeoutbusfree)
{
  this->half_timeoutbusfree = half_timeoutbusfree;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCOREPROTOCOL_CFG::GetHalfTimeOutSendData()
* @brief      Get half time out send data
* @ingroup    DATAIO
* 
* @return     XDWORD : HALF flush timeout in seconds.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_CFG::GetHalfTimeOutSendData()
{
  return half_timeoutsenddata;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CFG::SetHalfTimeOutSendData(XDWORD half_timeoutsenddata)
* @brief      Set half time out send data
* @ingroup    DATAIO
* 
* @param[in]  half_timeoutsenddata : HALF flush timeout in seconds.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CFG::SetHalfTimeOutSendData(XDWORD half_timeoutsenddata)
{
  this->half_timeoutsenddata = half_timeoutsenddata;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCOREPROTOCOL_CFG::GetHalfMaxRetries()
* @brief      Get half max retries
* @ingroup    DATAIO
* 
* @return     XDWORD : Extra send attempts after the first when channel mode is HALF.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_CFG::GetHalfMaxRetries()
{
  return half_maxretries;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CFG::SetHalfMaxRetries(XDWORD half_maxretries)
* @brief      Set half max retries
* @ingroup    DATAIO
* 
* @param[in]  half_maxretries : Extra send attempts after the first when channel mode is HALF.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CFG::SetHalfMaxRetries(XDWORD half_maxretries)
{
  this->half_maxretries = half_maxretries;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCOREPROTOCOL_CFG::GetHalfMaxFrameSize()
* @brief      Get half max frame size
* @ingroup    DATAIO
* 
* @return     XDWORD : Max content bytes per frame in HALF before existing chunking applies.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_CFG::GetHalfMaxFrameSize()
{
  return half_maxframesize;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CFG::SetHalfMaxFrameSize(XDWORD half_maxframesize)
* @brief      Set half max frame size
* @ingroup    DATAIO
* 
* @param[in]  half_maxframesize : Max content bytes per frame in HALF before chunking.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CFG::SetHalfMaxFrameSize(XDWORD half_maxframesize)
{
  this->half_maxframesize = half_maxframesize;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XDWORD DIOCOREPROTOCOL_CFG::GetMaxFrameSize()
* @brief      Get max frame size
* @ingroup    DATAIO
*
* @return     XDWORD : Max content bytes per normal duplex frame before chunking.
*
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_CFG::GetMaxFrameSize()
{
  return maxframesize;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOCOREPROTOCOL_CFG::SetMaxFrameSize(XDWORD maxframesize)
* @brief      Set max frame size
* @ingroup    DATAIO
*
* @param[in]  maxframesize : Max content bytes per normal duplex frame before chunking.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CFG::SetMaxFrameSize(XDWORD maxframesize)
{
  this->maxframesize = maxframesize;
}


#ifdef DIO_COREPROTOCOL_MEDIAFRAME_ACTIVE
/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XDWORD DIOCOREPROTOCOL_CFG::GetMediaMaxFrameSize()
* @brief      Get media max frame size
* @ingroup    DATAIO
*
* @return     XDWORD : Max content bytes per FRAMESEND before chunking.
*
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_CFG::GetMediaMaxFrameSize()
{
  return media_maxframesize;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOCOREPROTOCOL_CFG::SetMediaMaxFrameSize(XDWORD media_maxframesize)
* @brief      Set media max frame size
* @ingroup    DATAIO
*
* @param[in]  media_maxframesize : Max content bytes per FRAMESEND before chunking.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CFG::SetMediaMaxFrameSize(XDWORD media_maxframesize)
{
  this->media_maxframesize = media_maxframesize;
}
#endif /* DIO_COREPROTOCOL_MEDIAFRAME_ACTIVE */


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_CFG::GetTimeSyncEnable()
* @brief      Get time sync enable
* @ingroup    DATAIO
* 
* @return     bool : true when client clock sync from Heartbeat is enabled.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_CFG::GetTimeSyncEnable()
{
  return timesyncenable;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CFG::SetTimeSyncEnable(bool timesyncenable)
* @brief      Set time sync enable
* @ingroup    DATAIO
* 
* @param[in]  timesyncenable : Enable client clock sync from Heartbeat responses.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CFG::SetTimeSyncEnable(bool timesyncenable)
{
  this->timesyncenable = timesyncenable;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCOREPROTOCOL_CFG::GetTimeSyncInterval()
* @brief      Get time sync interval
* @ingroup    DATAIO
* 
* @return     XDWORD : Maximum seconds between client clock re-syncs.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_CFG::GetTimeSyncInterval()
{
  return timesyncinterval;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CFG::SetTimeSyncInterval(XDWORD timesyncinterval)
* @brief      Set time sync interval
* @ingroup    DATAIO
* 
* @param[in]  timesyncinterval : Maximum seconds between client clock re-syncs.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CFG::SetTimeSyncInterval(XDWORD timesyncinterval)
{
  this->timesyncinterval = timesyncinterval;
}


#ifdef DIO_COREPROTOCOL_FILETRANSFER_ACTIVE
/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCOREPROTOCOL_CFG::GetMaxFileSize()
* @brief      Get max file size
* @ingroup    DATAIO
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_CFG::GetMaxFileSize()
{
  return maxfilesize;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CFG::SetMaxFileSize(XDWORD maxfilesize)
* @brief      Set max file size
* @ingroup    DATAIO
* 
* @param[in]  maxfilesize : Maxfilesize value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CFG::SetMaxFileSize(XDWORD maxfilesize)
{
  this->maxfilesize = maxfilesize;
}
#endif /* DIO_COREPROTOCOL_FILETRANSFER_ACTIVE */
    

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CFG::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CFG::Clean()
{
  isserver                              = false;

  iscompressheader                      = false;      
  iscompresscontent                     = false;
  isencapsulatedbase64                  = false;
  minsizecompresscontent                = DIOCOREPROTOCOL_CFG_DEFAULT_MINSIZECOMPRESS;

  iscipher                              = false;
  ciphermode                            = DIOCOREPROTOCOL_CFG_DEFAULT_CIPHERMODE;

  authenticationmode                    = DIOCOREPROTOCOL_AUTHENTICATIONMODE_NONE;

  serializationformat                   = DIOCOREPROTOCOL_SERIALIZATIONFORMAT_JSON;

  timeoutnoresponse                     = DIOCOREPROTOCOL_CFG_DEFAULT_TIMEOUTNORESPONSE;
  timetoeliminateconnectiondisconnect   = DIOCOREPROTOCOL_CFG_DEFAULT_TIMETOELIMINATECONNECTIONDISCONNECT;
  timetocheckconnection                 = DIOCOREPROTOCOL_CFG_DEFAULT_TIMETOCHECKCONNECTION;
  ntrystocheckconnection                = DIOCOREPROTOCOL_CFG_DEFAULT_NTRYSTOCHECKCONNECTION;

  busmodeactive                         = false;
  busmodetimeoutbusfree                 = 0;
  busmodetimeoutsenddata                = 0;

  channelmode                           = DIOCOREPROTOCOL_CFG_DEFAULT_CHANNELMODE;
  half_timeoutbusfree                   = DIOCOREPROTOCOL_CFG_DEFAULT_HALF_TIMEOUTBUSFREE;
  half_timeoutsenddata                  = DIOCOREPROTOCOL_CFG_DEFAULT_HALF_TIMEOUTSENDDATA;
  half_maxretries                       = DIOCOREPROTOCOL_CFG_DEFAULT_HALF_MAXRETRIES;
  half_maxframesize                     = DIOCOREPROTOCOL_CFG_DEFAULT_HALF_MAXFRAMESIZE;
  maxframesize                          = DIOCOREPROTOCOL_CFG_DEFAULT_MAXFRAMESIZE;

  #ifdef DIO_COREPROTOCOL_MEDIAFRAME_ACTIVE
  media_maxframesize                    = DIOCOREPROTOCOL_CFG_DEFAULT_MEDIA_MAXFRAMESIZE;
  #endif

  timesyncenable                        = DIOCOREPROTOCOL_CFG_DEFAULT_TIMESYNCENABLE;
  timesyncinterval                      = DIOCOREPROTOCOL_CFG_DEFAULT_TIMESYNCINTERVAL;

  #ifdef DIO_COREPROTOCOL_FILETRANSFER_ACTIVE
  maxfilesize                           = DIOCOREPROTOCOL_CFG_DEFAULT_MAXFILESIZE;
  #endif
}



