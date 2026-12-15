/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOCoreProtocol_FileTransfer.h
* 
* @class      DIOCOREPROTOCOL_FILETRANSFER
* @brief      Data Input/Output Core Protocol File Transfer envelope and confirm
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

#ifdef DIO_COREPROTOCOL_FILETRANSFER_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XBuffer.h"
#include "XPath.h"
#include "XString.h"
#include "XSerializable.h"

/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define DIOCOREPROTOCOL_FILETRANSFER_MAGIC                        0x43504654u   /* 'CPFT' */
#define DIOCOREPROTOCOL_FILETRANSFER_VERSION                      1

#define DIOCOREPROTOCOL_FILETRANSFER_VAR_ORIGIN                   NL("origin")
#define DIOCOREPROTOCOL_FILETRANSFER_VAR_DESTINATION              NL("destination")
#define DIOCOREPROTOCOL_FILETRANSFER_VAR_FILESIZE                 NL("filesize")
#define DIOCOREPROTOCOL_FILETRANSFER_VAR_CRC32                    NL("crc32")

#define DIOCOREPROTOCOL_FILETRANSFERCONFIRM_VAR_STATUS            NL("status")
#define DIOCOREPROTOCOL_FILETRANSFERCONFIRM_VAR_ERROR             NL("error")

/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class DIOCOREPROTOCOL_FILETRANSFER : public XSERIALIZABLE
{
  public:
                            DIOCOREPROTOCOL_FILETRANSFER    ();
    virtual                ~DIOCOREPROTOCOL_FILETRANSFER    ();

    XSTRING*                GetOrigin                       ();
    XSTRING*                GetDestination                  ();

    XDWORD                  GetFileSize                     ();
    void                    SetFileSize                     (XDWORD filesize);

    XDWORD                  GetCRC32                        ();
    void                    SetCRC32                        (XDWORD crc32);

    XBUFFER*                GetFileData                     ();

    virtual bool            Serialize                       ();
    virtual bool            Deserialize                     ();

    bool                    SerializeEnvelope               (XBUFFER& out);
    bool                    DeserializeEnvelope             (XBUFFER& in);

    static bool             ResolvePath                     (XCHAR* path, XPATH& resolved);
    static bool             ReadFileToBuffer                (XCHAR* path, XBUFFER& data);
    static bool             WriteBufferToFile               (XCHAR* path, XBUFFER& data);
    static bool             CalculeCRC32                    (XBUFFER& data, XDWORD& crc32);

  private:

    void                    Clean                           ();

    XSTRING                 origin;
    XSTRING                 destination;
    XDWORD                  filesize;
    XDWORD                  crc32;
    XBUFFER                 filedata;
};


class DIOCOREPROTOCOL_FILETRANSFERCONFIRM : public XSERIALIZABLE
{
  public:
                            DIOCOREPROTOCOL_FILETRANSFERCONFIRM ();
    virtual                ~DIOCOREPROTOCOL_FILETRANSFERCONFIRM ();

    bool                    GetStatus                       ();
    void                    SetStatus                       (bool status);

    XSTRING*                GetError                        ();

    virtual bool            Serialize                       ();
    virtual bool            Deserialize                     ();

  private:

    void                    Clean                           ();

    bool                    status;
    XSTRING                 error;
};



/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/




#endif  /* DIO_COREPROTOCOL_FILETRANSFER_ACTIVE */


