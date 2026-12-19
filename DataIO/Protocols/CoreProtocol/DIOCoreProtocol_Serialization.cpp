/**-------------------------------------------------------------------------------------------------------------------
*
* @file       DIOCoreProtocol_Serialization.cpp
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

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"



/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOCoreProtocol_Serialization.h"

#include "XSerializable.h"
#include "XSerializationMethod.h"
#include "XFileJSON.h"
#include "XFileXML.h"
#include "XBER.h"

#ifdef XSERIALIZABLE_BINARY_ACTIVE
#include "XSerializationMethodBinary.h"
#endif

#ifdef XSERIALIZABLE_MSGPACK_ACTIVE
#include "XSerializationMethodMsgPack.h"
#endif

#ifdef XSERIALIZABLE_JSON_ACTIVE
#include "XSerializationMethodJSON.h"
#endif

#ifdef XSERIALIZABLE_XML_ACTIVE
#include "XSerializationMethodXML.h"
#endif



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_SERIALIZATION::IsSpace(XCHAR ch)
* @brief      Is space
* @note       INTERNAL
* @ingroup    DATAIO
*
*---------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_SERIALIZATION::IsSpace(XCHAR ch)
{
  return (ch == _C(' ')) || (ch == _C('\t')) || (ch == _C('\r')) || (ch == _C('\n'));
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_SERIALIZATION::ConsumedFromTextSpan(...)
* @brief      Consumed from text span
* @note       INTERNAL
* @ingroup    DATAIO
*
*---------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_SERIALIZATION::ConsumedFromTextSpan(XSTRING& text, int endinclusive, XBUFFER& instream, XBUFFER& headerbytes, XDWORD& consumed)
{
  XSTRING span;
  XBUFFER encoded;

  headerbytes.Empty();
  consumed = 0;

  if(endinclusive < 0)
    {
      return false;
    }

  if(!span.Set(text.Get(), (XDWORD)endinclusive + 1))
    {
      return false;
    }

  if(!span.ConvertToUTF8(encoded, false))
    {
      return false;
    }

  consumed = encoded.GetSize();

  if(!consumed || (consumed > instream.GetSize()))
    {
      consumed = 0;
      return false;
    }

  return headerbytes.Add(instream.Get(), consumed);
}




bool DIOCOREPROTOCOL_SERIALIZATION::FindJSONObjectEnd(XSTRING& text, int& endinclusive)
{
  int  depth    = 0;
  bool instring = false;
  bool escape   = false;
  int  start    = -1;
  int  size     = text.GetSize();

  endinclusive = -1;

  for(int c = 0; c < size; c++)
    {
      XCHAR ch = text.Get()[c];

      if(start < 0)
        {
          if(IsSpace(ch))
            {
              continue;
            }

          if(ch != _C('{'))
            {
              return false;
            }
        }

      if(instring)
        {
          if(escape)
            {
              escape = false;
            }
           else if(ch == _C('\\'))
            {
              escape = true;
            }
           else if(ch == _C('\"'))
            {
              instring = false;
            }

          continue;
        }

      if(ch == _C('\"'))
        {
          instring = true;
          continue;
        }

      if(ch == _C('{'))
        {
          if(start < 0)
            {
              start = c;
            }

          depth++;
          continue;
        }

      if(ch == _C('}'))
        {
          if(start < 0)
            {
              return false;
            }

          depth--;

          if(depth == 0)
            {
              endinclusive = c;
              return true;
            }
        }
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_SERIALIZATION::SkipXMLSpecial(XSTRING& text, int& index)
* @brief      Skip XML special
* @note       INTERNAL
* @ingroup    DATAIO
*
*---------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_SERIALIZATION::SkipXMLSpecial(XSTRING& text, int& index)
{
  int size = text.GetSize();

  if((index + 3) < size)
    {
      if((text.Get()[index + 1] == _C('!')) && (text.Get()[index + 2] == _C('-')) && (text.Get()[index + 3] == _C('-')))
        {
          index += 4;

          while((index + 2) < size)
            {
              if((text.Get()[index] == _C('-')) && (text.Get()[index + 1] == _C('-')) && (text.Get()[index + 2] == _C('>')))
                {
                  index += 3;
                  return true;
                }

              index++;
            }

          return false;
        }
    }

  while(index < size)
    {
      if(text.Get()[index] == _C('>'))
        {
          index++;
          return true;
        }

      index++;
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_SERIALIZATION::FindXMLRootEnd(XSTRING& text, int& endinclusive)
* @brief      Find XML root end
* @note       INTERNAL
* @ingroup    DATAIO
*
*---------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_SERIALIZATION::FindXMLRootEnd(XSTRING& text, int& endinclusive)
{
  int  size    = text.GetSize();
  int  index   = 0;
  int  depth   = 0;
  bool started = false;

  endinclusive = -1;

  while(index < size)
    {
      XCHAR ch = text.Get()[index];

      if(!started && IsSpace(ch))
        {
          index++;
          continue;
        }

      if(ch != _C('<'))
        {
          if(!started)
            {
              return false;
            }

          index++;
          continue;
        }

      if((index + 1) < size)
        {
          XCHAR next = text.Get()[index + 1];

          if(!started && ((next == _C('?')) || (next == _C('!'))))
            {
              if(!SkipXMLSpecial(text, index))
                {
                  return false;
                }

              continue;
            }

          if(started && (next == _C('!')))
            {
              if(!SkipXMLSpecial(text, index))
                {
                  return false;
                }

              continue;
            }

          if(next == _C('/'))
            {
              while(index < size)
                {
                  if(text.Get()[index] == _C('>'))
                    {
                      break;
                    }

                  index++;
                }

              if(index >= size)
                {
                  return false;
                }

              depth--;

              if(started && (depth == 0))
                {
                  endinclusive = index;
                  return true;
                }

              index++;
              continue;
            }
        }

      bool  empty   = false;
      bool  inquote = false;
      XCHAR quote   = 0;

      index++;

      while(index < size)
        {
          XCHAR current = text.Get()[index];

          if(inquote)
            {
              if(current == quote)
                {
                  inquote = false;
                }

              index++;
              continue;
            }

          if((current == _C('\'')) || (current == _C('\"')))
            {
              inquote = true;
              quote   = current;
              index++;
              continue;
            }

          if((current == _C('/')) && ((index + 1) < size) && (text.Get()[index + 1] == _C('>')))
            {
              empty = true;
              index += 2;
              break;
            }

          if(current == _C('>'))
            {
              index++;
              break;
            }

          index++;
        }

      if(index > size)
        {
          return false;
        }

      if(empty)
        {
          if(!started || (depth == 0))
            {
              endinclusive = index - 1;
              return true;
            }
        }
       else
        {
          depth++;
          started = true;
        }
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOCOREPROTOCOL_SERIALIZATION::TrimXMLValues(XFILEXMLELEMENT* element)
* @brief      Trim XML values
* @note       INTERNAL
* @ingroup    DATAIO
*
*---------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_SERIALIZATION::TrimXMLValues(XFILEXMLELEMENT* element)
{
  int index;

  if(!element)
    {
      return;
    }

  XSTRING text;

  if(element->GetText(text, true))
    {
      element->SetValue(text);
    }

  for(index = 0; index < element->GetNElements(); index++)
    {
      TrimXMLValues(element->GetElement(index));
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_SERIALIZATION::FormatToString(DIOCOREPROTOCOL_SERIALIZATIONFORMAT format, XSTRING& out)
* @brief      Format to string
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_SERIALIZATION::FormatToString(DIOCOREPROTOCOL_SERIALIZATIONFORMAT format, XSTRING& out)
{
  switch(format)
    {
      case DIOCOREPROTOCOL_SERIALIZATIONFORMAT_JSON    : out = DIOCOREPROTOCOL_SERIALIZATIONFORMAT_STRING_JSON;    return true;
      case DIOCOREPROTOCOL_SERIALIZATIONFORMAT_BINARY  : out = DIOCOREPROTOCOL_SERIALIZATIONFORMAT_STRING_BINARY;  return true;
      case DIOCOREPROTOCOL_SERIALIZATIONFORMAT_MSGPACK : out = DIOCOREPROTOCOL_SERIALIZATIONFORMAT_STRING_MSGPACK; return true;
      case DIOCOREPROTOCOL_SERIALIZATIONFORMAT_XML     : out = DIOCOREPROTOCOL_SERIALIZATIONFORMAT_STRING_XML;     return true;
                                              default  : out.Empty(); return false;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_SERIALIZATION::FormatFromString(XSTRING& in, DIOCOREPROTOCOL_SERIALIZATIONFORMAT& format)
* @brief      Format from string
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_SERIALIZATION::FormatFromString(XSTRING& in, DIOCOREPROTOCOL_SERIALIZATIONFORMAT& format)
{
  if(!in.Compare(DIOCOREPROTOCOL_SERIALIZATIONFORMAT_STRING_JSON, true))
    {
      format = DIOCOREPROTOCOL_SERIALIZATIONFORMAT_JSON;
      return true;
    }

  if(!in.Compare(DIOCOREPROTOCOL_SERIALIZATIONFORMAT_STRING_BINARY, true))
    {
      format = DIOCOREPROTOCOL_SERIALIZATIONFORMAT_BINARY;
      return true;
    }

  if(!in.Compare(DIOCOREPROTOCOL_SERIALIZATIONFORMAT_STRING_MSGPACK, true))
    {
      format = DIOCOREPROTOCOL_SERIALIZATIONFORMAT_MSGPACK;
      return true;
    }

  if(!in.Compare(DIOCOREPROTOCOL_SERIALIZATIONFORMAT_STRING_XML, true))
    {
      format = DIOCOREPROTOCOL_SERIALIZATIONFORMAT_XML;
      return true;
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSERIALIZATIONMETHOD* DIOCOREPROTOCOL_SERIALIZATION::CreateMethod(DIOCOREPROTOCOL_SERIALIZATIONFORMAT format, XBUFFER& bufferdata, XFILEJSON& filejson, XFILEXML& filexml)
* @brief      Create method
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
XSERIALIZATIONMETHOD* DIOCOREPROTOCOL_SERIALIZATION::CreateMethod(DIOCOREPROTOCOL_SERIALIZATIONFORMAT format, XBUFFER& bufferdata, XFILEJSON& filejson, XFILEXML& filexml)
{
  switch(format)
    {
      case DIOCOREPROTOCOL_SERIALIZATIONFORMAT_JSON    :
            #ifdef XSERIALIZABLE_JSON_ACTIVE
              return XSERIALIZABLE::CreateInstance(filejson);
            #else
              return NULL;
            #endif

      case DIOCOREPROTOCOL_SERIALIZATIONFORMAT_BINARY  :
            #ifdef XSERIALIZABLE_BINARY_ACTIVE
              return XSERIALIZABLE::CreateInstance(bufferdata);
            #else
              return NULL;
            #endif

      case DIOCOREPROTOCOL_SERIALIZATIONFORMAT_MSGPACK :
            #ifdef XSERIALIZABLE_MSGPACK_ACTIVE
              return XSERIALIZABLE::CreateInstanceMsgPack(bufferdata);
            #else
              return NULL;
            #endif

      case DIOCOREPROTOCOL_SERIALIZATIONFORMAT_XML     :
            #ifdef XSERIALIZABLE_XML_ACTIVE
              return XSERIALIZABLE::CreateInstance(filexml);
            #else
              return NULL;
            #endif

                                              default  : return NULL;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_SERIALIZATION::SerializeToBuffer(DIOCOREPROTOCOL_SERIALIZATIONFORMAT format, XSERIALIZABLE* serializable, XBUFFER& out)
* @brief      Serialize to buffer
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_SERIALIZATION::SerializeToBuffer(DIOCOREPROTOCOL_SERIALIZATIONFORMAT format, XSERIALIZABLE* serializable, XBUFFER& out)
{
  if(!serializable)
    {
      return false;
    }

  out.Empty();

  XBUFFER   bufferdata;
  XFILEJSON filejson;
  XFILEXML  filexml;

  XSERIALIZATIONMETHOD* method = CreateMethod(format, bufferdata, filejson, filexml);
  if(!method)
    {
      return false;
    }

  XSERIALIZATIONMETHOD* previous = serializable->GetSerializationMethod();

  bool status = serializable->DoSerialize(method);

  if(status)
    {
      switch(format)
        {
          case DIOCOREPROTOCOL_SERIALIZATIONFORMAT_JSON    :
                {
                  XSTRING alllines;

                  filejson.EncodeAllLines(true);
                  filejson.GetAllInOneLine(alllines);
                  alllines.ConvertToUTF8(out, false);
                }
                break;

          case DIOCOREPROTOCOL_SERIALIZATIONFORMAT_XML     :
                {
                  XSTRING alllines;

                  // Compact lines: tabulated encode leaves indent spaces inside values, and ConvertToInt rejects them.
                  filexml.EncodeAllLines(false);
                  filexml.GetAllInOneLine(alllines);
                  alllines.ConvertToUTF8(out, false);
                }
                break;

          case DIOCOREPROTOCOL_SERIALIZATIONFORMAT_BINARY  :
          case DIOCOREPROTOCOL_SERIALIZATIONFORMAT_MSGPACK :
                out.CopyFrom(bufferdata);
                break;

                                              default      : status = false; break;
        }
    }

  serializable->SetSerializationMethod(previous);

  GEN_DELETE method;

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_SERIALIZATION::DeserializeFromBuffer(DIOCOREPROTOCOL_SERIALIZATIONFORMAT format, XSERIALIZABLE* serializable, XBUFFER& in)
* @brief      Deserialize from buffer
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_SERIALIZATION::DeserializeFromBuffer(DIOCOREPROTOCOL_SERIALIZATIONFORMAT format, XSERIALIZABLE* serializable, XBUFFER& in)
{
  if(!serializable)
    {
      return false;
    }

  XBUFFER   bufferdata;
  XFILEJSON filejson;
  XFILEXML  filexml;

  switch(format)
    {
      case DIOCOREPROTOCOL_SERIALIZATIONFORMAT_JSON    :
            {
              filejson.DeleteAllLines();
              filejson.AddBufferLines(XFILETXTFORMATCHAR_UTF8, in);
              if(!filejson.DecodeAllLines())
                {
                  return false;
                }
            }
            break;

      case DIOCOREPROTOCOL_SERIALIZATIONFORMAT_XML     :
            {
              filexml.DeleteAllLines();
              filexml.AddBufferLines(XFILETXTFORMATCHAR_UTF8, in);
              if(!filexml.DecodeAllLines())
                {
                  return false;
                }

              TrimXMLValues(filexml.GetRoot());
            }
            break;

      case DIOCOREPROTOCOL_SERIALIZATIONFORMAT_BINARY  :
      case DIOCOREPROTOCOL_SERIALIZATIONFORMAT_MSGPACK :
            bufferdata.CopyFrom(in);
            break;

                                              default  : return false;
    }

  XSERIALIZATIONMETHOD* method = CreateMethod(format, bufferdata, filejson, filexml);
  if(!method)
    {
      return false;
    }

  XSERIALIZATIONMETHOD* previous = serializable->GetSerializationMethod();

  bool status = serializable->DoDeserialize(method);

  serializable->SetSerializationMethod(previous);

  GEN_DELETE method;

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_SERIALIZATION::TryConsumeOneHeaderRoot(DIOCOREPROTOCOL_SERIALIZATIONFORMAT format, XBUFFER& instream, XBUFFER& headerbytes, XDWORD& consumed)
* @brief      Try consume one header root from stream buffer
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_SERIALIZATION::TryConsumeOneHeaderRoot(DIOCOREPROTOCOL_SERIALIZATIONFORMAT format, XBUFFER& instream, XBUFFER& headerbytes, XDWORD& consumed)
{
  headerbytes.Empty();
  consumed = 0;

  if(instream.IsEmpty())
    {
      return false;
    }

  switch(format)
    {
      case DIOCOREPROTOCOL_SERIALIZATIONFORMAT_JSON    :
            {
              int endinclusive = -1;

              // Scan the raw bytes. The JSON header is followed by a binary body, and a
              // UTF-8 decode of that body changes the byte count, so the header end must
              // be measured on the wire buffer itself.
              if(!DIOCOREPROTOCOL_SERIALIZATION::FindJSONObjectEndBytes(instream, endinclusive))
                {
                  return false;
                }

              consumed = (XDWORD)endinclusive + 1;
              if(!consumed || (consumed > instream.GetSize()) || !headerbytes.Add(instream.Get(), consumed))
                {
                  headerbytes.Empty();
                  consumed = 0;
                  return false;
                }

              XFILEJSON filejson;

              filejson.AddBufferLines(XFILETXTFORMATCHAR_UTF8, headerbytes);

              if(!filejson.DecodeAllLines())
                {
                  headerbytes.Empty();
                  consumed = 0;
                  return false;
                }

              return true;
            }

      case DIOCOREPROTOCOL_SERIALIZATIONFORMAT_XML     :
            {
              XSTRING text;
              int     endinclusive = -1;

              if(!text.ConvertFromUTF8(instream))
                {
                  return false;
                }

              if(!FindXMLRootEnd(text, endinclusive))
                {
                  return false;
                }

              if(!ConsumedFromTextSpan(text, endinclusive, instream, headerbytes, consumed))
                {
                  return false;
                }

              XFILEXML filexml;

              filexml.AddBufferLines(XFILETXTFORMATCHAR_UTF8, headerbytes);

              if(!filexml.DecodeAllLines() || !filexml.GetRoot())
                {
                  headerbytes.Empty();
                  consumed = 0;
                  return false;
                }

              return true;
            }

      case DIOCOREPROTOCOL_SERIALIZATIONFORMAT_BINARY  :
            {
              #ifdef XSERIALIZABLE_BINARY_ACTIVE
              #ifdef XBER_ACTIVE
              XBUFFER copy;
              copy.CopyFrom(instream);

              XBER root;
              if(!root.SetFromDump(copy))
                {
                  return false;
                }

              // SetFromDump keeps the original content in data and also builds children.
              // GetDump writes both, so the re-encoded size is larger than the root on the wire.
              consumed = root.GetSizeHead() + root.GetSize();

              if(!consumed || (consumed > instream.GetSize()))
                {
                  consumed = 0;
                  return false;
                }

              if(!headerbytes.Add(instream.Get(), consumed))
                {
                  consumed = 0;
                  return false;
                }

              return true;
              #else
              return false;
              #endif
              #else
              return false;
              #endif
            }

      case DIOCOREPROTOCOL_SERIALIZATIONFORMAT_MSGPACK :
            {
              #ifdef XSERIALIZABLE_MSGPACK_ACTIVE
              XSERIALIZATIONMETHODMSGPACK probe;

              if(!probe.TryGetRootConsumedSize(instream, consumed))
                {
                  consumed = 0;
                  return false;
                }

              if(!headerbytes.Add(instream.Get(), consumed))
                {
                  consumed = 0;
                  return false;
                }

              return true;
              #else
              return false;
              #endif
            }

                                              default  : return false;
    }
}

/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOCOREPROTOCOL_SERIALIZATION::FindJSONObjectEnd(XSTRING& text, int& endinclusive)
* @brief      Find JSON object end
* @note       INTERNAL
* @ingroup    DATAIO
*
*---------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_SERIALIZATION::FindJSONObjectEndBytes(XBUFFER& instream, int& endinclusive)
{
  int     depth    = 0;
  bool    instring = false;
  bool    escape   = false;
  int     start    = -1;
  XDWORD  size     = instream.GetSize();
  XBYTE*  data     = instream.Get();

  endinclusive = -1;

  if(!data || !size)
    {
      return false;
    }

  for(XDWORD c=0; c<size; c++)
    {
      XBYTE ch = data[c];

      if(start < 0)
        {
          if((ch == ' ') || (ch == '\t') || (ch == '\r') || (ch == '\n'))
            {
              continue;
            }

          if(ch != '{')
            {
              return false;
            }
        }

      if(instring)
        {
          if(escape)
            {
              escape = false;
            }
           else if(ch == '\\')
            {
              escape = true;
            }
           else if(ch == '\"')
            {
              instring = false;
            }

          continue;
        }

      if(ch == '\"')
        {
          instring = true;
          continue;
        }

      if(ch == '{')
        {
          if(start < 0)
            {
              start = (int)c;
            }

          depth++;
          continue;
        }

      if(ch == '}')
        {
          if(start < 0)
            {
              return false;
            }

          depth--;

          if(depth == 0)
            {
              endinclusive = (int)c;
              return true;
            }
        }
    }

  return false;
}

