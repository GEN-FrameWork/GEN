/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOCoreProtocol_MediaFrame.h
* 
* @class      DIOCOREPROTOCOL_MEDIAFRAME
* @brief      Data Input/Output Core Protocol media frame envelope (fire-and-forget)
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
* Integration (Fase 4 — apps TBD):
*   Emisor:  camera MJPEG config → connection->Frame_Send(stream_id, frame) when Active.
*   Receptor: listen DIOCOREPROTOCOL_CONNECTIONSMANAGER_XEVENT_TYPE_MEDIAFRAME → GetLastMediaFrame.
*   Start/Stop: app Commands (no new protocol channel). Decode JPEG outside CoreProtocol.
* 
* --------------------------------------------------------------------------------------------------------------------*/

#pragma once

#ifdef DIO_COREPROTOCOL_MEDIAFRAME_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XBuffer.h"
#include "XString.h"
#include "XSerializable.h"



/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define DIOCOREPROTOCOL_MEDIAFRAME_MAGIC                          0x43504D46u   /* 'CPMF' */
#define DIOCOREPROTOCOL_MEDIAFRAME_VERSION                        1

#define DIOCOREPROTOCOL_MEDIAFRAME_VAR_STREAM_ID                  NL("stream_id")
#define DIOCOREPROTOCOL_MEDIAFRAME_VAR_PIXELFORMAT                NL("pixelformat")
#define DIOCOREPROTOCOL_MEDIAFRAME_VAR_WIDTH                      NL("width")
#define DIOCOREPROTOCOL_MEDIAFRAME_VAR_HEIGHT                     NL("height")
#define DIOCOREPROTOCOL_MEDIAFRAME_VAR_SEQUENCE                   NL("sequence")
#define DIOCOREPROTOCOL_MEDIAFRAME_VAR_TIMESTAMP                  NL("timestamp")
#define DIOCOREPROTOCOL_MEDIAFRAME_VAR_PAYLOAD_SIZE               NL("payload_size")



/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class DIOCOREPROTOCOL_MEDIAFRAME : public XSERIALIZABLE
{
  public:
                            DIOCOREPROTOCOL_MEDIAFRAME      ();
    virtual                ~DIOCOREPROTOCOL_MEDIAFRAME      ();

    DIOCOREPROTOCOL_MEDIAFRAME& operator =                  (DIOCOREPROTOCOL_MEDIAFRAME& other);

    bool                    CopyFrom                        (DIOCOREPROTOCOL_MEDIAFRAME& other);
    bool                    MoveFrom                        (DIOCOREPROTOCOL_MEDIAFRAME& other);

    XDWORD                  GetStreamID                     ();
    void                    SetStreamID                     (XDWORD stream_id);

    XDWORD                  GetPixelFormat                  ();
    void                    SetPixelFormat                  (XDWORD pixelformat);

    XDWORD                  GetWidth                        ();
    void                    SetWidth                        (XDWORD width);

    XDWORD                  GetHeight                       ();
    void                    SetHeight                       (XDWORD height);

    XQWORD                  GetSequence                     ();
    void                    SetSequence                     (XQWORD sequence);

    XQWORD                  GetTimestamp                    ();
    void                    SetTimestamp                    (XQWORD timestamp);

    XBUFFER*                GetPayload                      ();

    virtual bool            Serialize                       ();
    virtual bool            Deserialize                     ();

    bool                    SerializeEnvelope               (XBUFFER& out);
    bool                    DeserializeEnvelope             (XBUFFER& in);

  private:

    void                    Clean                           ();

    XDWORD                  stream_id;
    XDWORD                  pixelformat;
    XDWORD                  width;
    XDWORD                  height;
    XQWORD                  sequence;
    XQWORD                  timestamp;
    XBUFFER                 payload;
};



/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/





#endif  /* DIO_COREPROTOCOL_MEDIAFRAME_ACTIVE */

