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
  return iscipher;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_CFG::SetIsCipher(bool iscipher)
* @brief      Set is cipher
* @ingroup    DATAIO
* 
* @param[in]  iscipher : Iscipher value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_CFG::SetIsCipher(bool iscipher)
{
  this->iscipher = iscipher;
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

  authenticationmode                    = DIOCOREPROTOCOL_AUTHENTICATIONMODE_NONE;

  serializationformat                   = DIOCOREPROTOCOL_SERIALIZATIONFORMAT_JSON;

  timeoutnoresponse                     = DIOCOREPROTOCOL_CFG_DEFAULT_TIMEOUTNORESPONSE;
  timetoeliminateconnectiondisconnect   = DIOCOREPROTOCOL_CFG_DEFAULT_TIMETOELIMINATECONNECTIONDISCONNECT;
  timetocheckconnection                 = DIOCOREPROTOCOL_CFG_DEFAULT_TIMETOCHECKCONNECTION;
  ntrystocheckconnection                = DIOCOREPROTOCOL_CFG_DEFAULT_NTRYSTOCHECKCONNECTION;

  busmodeactive                         = false;
  busmodetimeoutbusfree                 = 0;
  busmodetimeoutsenddata                = 0;

  #ifdef DIO_COREPROTOCOL_FILETRANSFER_ACTIVE
  maxfilesize                           = DIOCOREPROTOCOL_CFG_DEFAULT_MAXFILESIZE;
  #endif
}



