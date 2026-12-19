/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOCoreProtocol_Serialization.h
* 
* @class      DIOCOREPROTOCOL_SERIALIZATION
* @brief      Data Input/Output Core Protocol serialization factory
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

#include "XBase.h"
#include "XBuffer.h"
#include "XString.h"

/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

enum DIOCOREPROTOCOL_SERIALIZATIONFORMAT
{
  DIOCOREPROTOCOL_SERIALIZATIONFORMAT_JSON      = 0 ,
  DIOCOREPROTOCOL_SERIALIZATIONFORMAT_BINARY        ,
  DIOCOREPROTOCOL_SERIALIZATIONFORMAT_MSGPACK       ,
  DIOCOREPROTOCOL_SERIALIZATIONFORMAT_XML

};

#define DIOCOREPROTOCOL_SERIALIZATIONFORMAT_STRING_JSON       NL("json")
#define DIOCOREPROTOCOL_SERIALIZATIONFORMAT_STRING_BINARY     NL("binary")
#define DIOCOREPROTOCOL_SERIALIZATIONFORMAT_STRING_MSGPACK    NL("msgpack")
#define DIOCOREPROTOCOL_SERIALIZATIONFORMAT_STRING_XML        NL("xml")

/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class XSERIALIZABLE;
class XSERIALIZATIONMETHOD;
class XFILEJSON;
class XFILEXML;
class XFILEXMLELEMENT;

class DIOCOREPROTOCOL_SERIALIZATION
{
  public:

    static bool                       FormatToString              (DIOCOREPROTOCOL_SERIALIZATIONFORMAT format, XSTRING& out);
    static bool                       FormatFromString            (XSTRING& in, DIOCOREPROTOCOL_SERIALIZATIONFORMAT& format);

    static XSERIALIZATIONMETHOD*      CreateMethod                (DIOCOREPROTOCOL_SERIALIZATIONFORMAT format, XBUFFER& bufferdata, XFILEJSON& filejson, XFILEXML& filexml);

    static bool                       SerializeToBuffer           (DIOCOREPROTOCOL_SERIALIZATIONFORMAT format, XSERIALIZABLE* serializable, XBUFFER& out);
    static bool                       DeserializeFromBuffer       (DIOCOREPROTOCOL_SERIALIZATIONFORMAT format, XSERIALIZABLE* serializable, XBUFFER& in);

    static bool                       TryConsumeOneHeaderRoot     (DIOCOREPROTOCOL_SERIALIZATIONFORMAT format, XBUFFER& instream, XBUFFER& headerbytes, XDWORD& consumed);

  private:

                                      DIOCOREPROTOCOL_SERIALIZATION ();
                                     ~DIOCOREPROTOCOL_SERIALIZATION ();

    static bool                       IsSpace                     (XCHAR ch);
    static bool                       ConsumedFromTextSpan        (XSTRING& text, int endinclusive, XBUFFER& instream, XBUFFER& headerbytes, XDWORD& consumed);
    static bool                       FindJSONObjectEnd           (XSTRING& text, int& endinclusive);
    static bool                       SkipXMLSpecial              (XSTRING& text, int& index);
    static bool                       FindXMLRootEnd              (XSTRING& text, int& endinclusive);
    static void                       TrimXMLValues               (XFILEXMLELEMENT* element);

    static bool FindJSONObjectEndBytes(XBUFFER& instream, int& endinclusive);
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/
