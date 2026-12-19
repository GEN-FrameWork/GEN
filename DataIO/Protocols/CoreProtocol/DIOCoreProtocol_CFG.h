/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOCoreProtocol_CFG.h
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

#pragma once

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/


#include "XFileJSON.h"

#include "DIOStreamConfig.h"
#include "DIOStream.h"

#include "DIOCoreProtocol_Serialization.h"

/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define DIOCOREPROTOCOL_CFG_DEFAULT_MINSIZECOMPRESS                         150 

#define DIOCOREPROTOCOL_CFG_DEFAULT_TIMEOUTNORESPONSE                       5 
#define DIOCOREPROTOCOL_CFG_DEFAULT_TIMETOELIMINATECONNECTIONDISCONNECT     5 
#define DIOCOREPROTOCOL_CFG_DEFAULT_TIMETOCHECKCONNECTION                   60 
#define DIOCOREPROTOCOL_CFG_DEFAULT_NTRYSTOCHECKCONNECTION                  3 

#define DIOCOREPROTOCOL_CFG_DEFAULT_MODEBUS_TIMEOUTBUSFREE                  30 
#define DIOCOREPROTOCOL_CFG_DEFAULT_MODEBUS_TIMEOUTSENDDATA                 180 

#define DIOCOREPROTOCOL_CFG_DEFAULT_HALF_TIMEOUTBUSFREE                     DIOCOREPROTOCOL_CFG_DEFAULT_MODEBUS_TIMEOUTBUSFREE
#define DIOCOREPROTOCOL_CFG_DEFAULT_HALF_TIMEOUTSENDDATA                    DIOCOREPROTOCOL_CFG_DEFAULT_MODEBUS_TIMEOUTSENDDATA
#define DIOCOREPROTOCOL_CFG_DEFAULT_HALF_MAXRETRIES                         3
#define DIOCOREPROTOCOL_CFG_DEFAULT_HALF_MAXFRAMESIZE                       200
#define DIOCOREPROTOCOL_CFG_DEFAULT_MAXFRAMESIZE                            (64u * 1024u)

#ifdef DIO_COREPROTOCOL_MEDIAFRAME_ACTIVE
#define DIOCOREPROTOCOL_CFG_DEFAULT_MEDIA_MAXFRAMESIZE                      (256u * 1024u)
#endif

#define DIOCOREPROTOCOL_CFG_DEFAULT_TIMESYNCENABLE                          false
#define DIOCOREPROTOCOL_CFG_DEFAULT_TIMESYNCINTERVAL                        3600

#ifdef DIO_COREPROTOCOL_FILETRANSFER_ACTIVE
#define DIOCOREPROTOCOL_CFG_DEFAULT_MAXFILESIZE                             (16u * 1024u * 1024u)
#endif

#define DIOCOREPROTOCOL_AUTHENTICATION_CHALLENGE_SIZE                       32

enum DIOCOREPROTOCOL_AUTHENTICATIONMODE
{
  DIOCOREPROTOCOL_AUTHENTICATIONMODE_NONE               = 0 ,
  DIOCOREPROTOCOL_AUTHENTICATIONMODE_MTLS                   ,
  DIOCOREPROTOCOL_AUTHENTICATIONMODE_CHALLENGE              ,
};

enum DIOCOREPROTOCOL_CHANNELMODE
{
  DIOCOREPROTOCOL_CHANNELMODE_DUPLEX                    = 0 ,
  DIOCOREPROTOCOL_CHANNELMODE_HALF                          ,
};

enum DIOCOREPROTOCOL_CIPHERMODE
{
  DIOCOREPROTOCOL_CIPHERMODE_NONE                       = 0 ,
  DIOCOREPROTOCOL_CIPHERMODE_TLS                            ,
  DIOCOREPROTOCOL_CIPHERMODE_FASTCIPHER                     ,
};

#define DIOCOREPROTOCOL_CFG_DEFAULT_CHANNELMODE                             DIOCOREPROTOCOL_CHANNELMODE_DUPLEX
#define DIOCOREPROTOCOL_CFG_DEFAULT_CIPHERMODE                              DIOCOREPROTOCOL_CIPHERMODE_NONE

#define DIOCOREPROTOCOL_FASTCIPHER_KEY_SIZE                                 32
#define DIOCOREPROTOCOL_FASTCIPHER_NONCE_SIZE                               12
#define DIOCOREPROTOCOL_FASTCIPHER_TAG_SIZE                                 16
#define DIOCOREPROTOCOL_FASTCIPHER_OVERHEAD                                 (DIOCOREPROTOCOL_FASTCIPHER_NONCE_SIZE + DIOCOREPROTOCOL_FASTCIPHER_TAG_SIZE)

/*---- CLASS ---------------------------------------------------------c------------------------------------------------*/

class DIOCOREPROTOCOL_CFG
{
  public:

                                              DIOCOREPROTOCOL_CFG                       ();                                              
    virtual                                  ~DIOCOREPROTOCOL_CFG                       ();

    bool                                      GetIsServer                               ();
    void                                      SetIsServer                               (bool isserver);

    bool                                      GetIsCompressHeader                       ();
    void                                      SetIsCompressHeader                       (bool iscompressheader);
    bool                                      GetIsCompressContent                      ();
    void                                      SetIsCompressContent                      (bool iscompresscontent);

    bool                                      GetIsEncapsulatedBase64                   ();
    void                                      SetIsEncapsulatedBase64                   (bool isencapsulatedbase64);

    XDWORD                                    GetMinSizeCompressContent                 ();
    void                                      SetMinSizeCompressContent                 (XDWORD minsizecompresscontent);

    bool                                      GetIsCipher                               ();
    void                                      SetIsCipher                               (bool iscipher);

    DIOCOREPROTOCOL_CIPHERMODE                GetCipherMode                             ();
    void                                      SetCipherMode                             (DIOCOREPROTOCOL_CIPHERMODE ciphermode);
    bool                                      CipherMode_FromString                     (XCHAR* string, DIOCOREPROTOCOL_CIPHERMODE& ciphermode);
    bool                                      CipherMode_ToString                       (DIOCOREPROTOCOL_CIPHERMODE ciphermode, XSTRING& string);

    DIOCOREPROTOCOL_AUTHENTICATIONMODE        GetAuthenticationMode                     ();
    void                                      SetAuthenticationMode                     (DIOCOREPROTOCOL_AUTHENTICATIONMODE authenticationmode);

    DIOCOREPROTOCOL_SERIALIZATIONFORMAT       GetSerializationFormat                    ();
    void                                      SetSerializationFormat                    (DIOCOREPROTOCOL_SERIALIZATIONFORMAT serializationformat);

    XDWORD                                    GetTimeOutNoResponse                      ();
    void                                      SetTimeOutNoResponse                      (XDWORD timeoutnoresponse);      

    XDWORD                                    GetTimeToEliminateConnectionDisconnect    ();
    void                                      SetTimeToEliminateConnectionDisconnect    (XDWORD timetoeliminateconnectiondisconnect);      

    XDWORD                                    GetTimeToCheckConnection                  ();
    void                                      SetTimeToCheckConnection                  (XDWORD timetocheckconnection);

    XDWORD                                    GetNTrysToCheckConnection                 ();
    void                                      SetNTrysToCheckConnection                 (XDWORD ntrystocheckconnection);

    bool                                      BusMode_Activate                           (bool activate, XDWORD timeoutbusfree = DIOCOREPROTOCOL_CFG_DEFAULT_MODEBUS_TIMEOUTBUSFREE, XDWORD timeoutsenddata = DIOCOREPROTOCOL_CFG_DEFAULT_MODEBUS_TIMEOUTSENDDATA); 
    bool                                      BusMode_IsActive                           ();
    XDWORD                                    BusMode_GetTimeOutBusFree                  (); 
    XDWORD                                    BusMode_GetTimeOutSendData                 (); 

    DIOCOREPROTOCOL_CHANNELMODE               GetChannelMode                             ();
    void                                      SetChannelMode                             (DIOCOREPROTOCOL_CHANNELMODE channelmode);
    bool                                      Channel_IsHalf                             ();
    XDWORD                                    Channel_GetTimeOutBusFree                  ();
    XDWORD                                    Channel_GetTimeOutSendData                 ();

    XDWORD                                    GetHalfTimeOutBusFree                      ();
    void                                      SetHalfTimeOutBusFree                      (XDWORD half_timeoutbusfree);
    XDWORD                                    GetHalfTimeOutSendData                     ();
    void                                      SetHalfTimeOutSendData                     (XDWORD half_timeoutsenddata);
    XDWORD                                    GetHalfMaxRetries                          ();
    void                                      SetHalfMaxRetries                          (XDWORD half_maxretries);
    XDWORD                                    GetHalfMaxFrameSize                        ();
    void                                      SetHalfMaxFrameSize                        (XDWORD half_maxframesize);
    XDWORD                                    GetMaxFrameSize                            ();
    void                                      SetMaxFrameSize                            (XDWORD maxframesize);

    #ifdef DIO_COREPROTOCOL_MEDIAFRAME_ACTIVE
    XDWORD                                    GetMediaMaxFrameSize                       ();
    void                                      SetMediaMaxFrameSize                       (XDWORD media_maxframesize);
    #endif

    bool                                      GetTimeSyncEnable                          ();
    void                                      SetTimeSyncEnable                          (bool timesyncenable);
    XDWORD                                    GetTimeSyncInterval                        ();
    void                                      SetTimeSyncInterval                        (XDWORD timesyncinterval);

    #ifdef DIO_COREPROTOCOL_FILETRANSFER_ACTIVE
    XDWORD                                    GetMaxFileSize                             ();
    void                                      SetMaxFileSize                             (XDWORD maxfilesize);
    #endif
    
  private:

    void                                      Clean                                     ();

    bool                                      isserver;

    bool                                      iscompressheader;
    bool                                      iscompresscontent;
    bool                                      isencapsulatedbase64;  
    XDWORD                                    minsizecompresscontent;    
    
    bool                                      iscipher;

    DIOCOREPROTOCOL_CIPHERMODE                ciphermode;

    DIOCOREPROTOCOL_AUTHENTICATIONMODE        authenticationmode;

    DIOCOREPROTOCOL_SERIALIZATIONFORMAT       serializationformat;

    XDWORD                                    timeoutnoresponse;
    XDWORD                                    timetoeliminateconnectiondisconnect;
    XDWORD                                    timetocheckconnection;  
    XDWORD                                    ntrystocheckconnection;

    bool                                      busmodeactive;
    XDWORD                                    busmodetimeoutbusfree;
    XDWORD                                    busmodetimeoutsenddata;

    DIOCOREPROTOCOL_CHANNELMODE               channelmode;
    XDWORD                                    half_timeoutbusfree;
    XDWORD                                    half_timeoutsenddata;
    XDWORD                                    half_maxretries;
    XDWORD                                    half_maxframesize;
    XDWORD                                    maxframesize;

    #ifdef DIO_COREPROTOCOL_MEDIAFRAME_ACTIVE
    XDWORD                                    media_maxframesize;
    #endif

    bool                                      timesyncenable;
    XDWORD                                    timesyncinterval;

    #ifdef DIO_COREPROTOCOL_FILETRANSFER_ACTIVE
    XDWORD                                    maxfilesize;
    #endif
};




/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/






