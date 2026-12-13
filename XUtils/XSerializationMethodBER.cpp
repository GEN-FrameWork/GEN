/**-------------------------------------------------------------------------------------------------------------------
*
* @file       XSerializationMethodBER.cpp
*
* @class      XSERIALIZATIONMETHODBER
* @brief      eXtended Utils Serialization method BER/DER with named fields
* @ingroup    XUTILS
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

#include "XSerializationMethodBER.h"

#include <string.h>

#include "XBuffer.h"
#include "XVariant.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSERIALIZATIONMETHODBER::XSERIALIZATIONMETHODBER()
* @brief      Constructor of class
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
XSERIALIZATIONMETHODBER::XSERIALIZATIONMETHODBER()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSERIALIZATIONMETHODBER::~XSERIALIZATIONMETHODBER()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
XSERIALIZATIONMETHODBER::~XSERIALIZATIONMETHODBER()
{
  ResetWriteTree();
  ResetDecodeTree();
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::Add(bool var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::Add(bool var, XCHAR* name)
{
  XBUFFER payload;

  payload.Add((XBYTE)(var ? 0xFF : 0x00));

  return AddField(name, XSERIALIZATIONMETHODBER_TYPE_BOOLEAN, payload);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::Add(char var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::Add(char var, XCHAR* name)
{
  return Add((long long)var, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::Add(int var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::Add(int var, XCHAR* name)
{
  return Add((long long)var, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::Add(float var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::Add(float var, XCHAR* name)
{
  XBUFFER payload;

  payload.Add((XBYTE*)&var, sizeof(float));

  return AddField(name, XSERIALIZATIONMETHODBER_TYPE_FLOAT, payload);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::Add(double var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::Add(double var, XCHAR* name)
{
  XBUFFER payload;

  payload.Add((XBYTE*)&var, sizeof(double));

  return AddField(name, XSERIALIZATIONMETHODBER_TYPE_DOUBLE, payload);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::Add(long var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::Add(long var, XCHAR* name)
{
  return Add((long long)var, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::Add(long long var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::Add(long long var, XCHAR* name)
{
  XBUFFER payload;

  if(!EncodeInteger(var, payload))
    {
      return false;
    }

  return AddField(name, XSERIALIZATIONMETHODBER_TYPE_INTEGER, payload);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::Add(XBYTE var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::Add(XBYTE var, XCHAR* name)
{
  return Add((long long)var, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::Add(XWORD var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::Add(XWORD var, XCHAR* name)
{
  return Add((long long)var, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::Add(XDWORD var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::Add(XDWORD var, XCHAR* name)
{
  return Add((long long)var, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::Add(XQWORD var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::Add(XQWORD var, XCHAR* name)
{
  return Add((long long)var, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::Add(XSTRING* var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::Add(XSTRING* var, XCHAR* name)
{
  XBUFFER payload;

  if(var)
    {
      var->ConvertToUTF8(payload, false);
    }

  return AddField(name, XSERIALIZATIONMETHODBER_TYPE_STRING, payload);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::Add(XBUFFER* var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::Add(XBUFFER* var, XCHAR* name)
{
  XBUFFER payload;

  if(var)
    {
      payload.CopyFrom((*var));
    }

  return AddField(name, XSERIALIZATIONMETHODBER_TYPE_BUFFER, payload);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::Add(XVARIANT* var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::Add(XVARIANT* var, XCHAR* name)
{
  XBUFFER payload;
  XSTRING asstring;

  if(var)
    {
      var->ToString(asstring);
      asstring.ConvertToUTF8(payload, false);
    }

  return AddField(name, XSERIALIZATIONMETHODBER_TYPE_VARIANT, payload);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::AddStruct(XCHAR* name, bool open)
* @brief      Add struct
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::AddStruct(XCHAR* name, bool open)
{
  return OpenNestedContainer(name, XSERIALIZATIONMETHODBER_TYPE_STRUCT, open);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::AddArray(XDWORD nelements, XCHAR* name, bool open)
* @brief      Add array
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::AddArray(XDWORD nelements, XCHAR* name, bool open)
{
  return OpenNestedContainer(name, XSERIALIZATIONMETHODBER_TYPE_ARRAY, open, nelements);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::Extract(bool& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::Extract(bool& var, XCHAR* name)
{
  XBUFFER payload;

  if(!ExtractPayload(name, XSERIALIZATIONMETHODBER_TYPE_BOOLEAN, payload))
    {
      return true;
    }

  if(payload.IsEmpty())
    {
      return true;
    }

  var = payload.Get()[0] ? true : false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::Extract(char& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::Extract(char& var, XCHAR* name)
{
  long long value = var;

  if(!ExtractInteger(name, value))
    {
      return true;
    }

  var = (char)value;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::Extract(int& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::Extract(int& var, XCHAR* name)
{
  long long value = var;

  if(!ExtractInteger(name, value))
    {
      return true;
    }

  var = (int)value;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::Extract(float& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::Extract(float& var, XCHAR* name)
{
  XBUFFER payload;

  if(!ExtractPayload(name, XSERIALIZATIONMETHODBER_TYPE_FLOAT, payload))
    {
      return true;
    }

  if(payload.GetSize() < sizeof(float))
    {
      return true;
    }

  memcpy(&var, payload.Get(), sizeof(float));

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::Extract(double& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::Extract(double& var, XCHAR* name)
{
  XBUFFER payload;

  if(!ExtractPayload(name, XSERIALIZATIONMETHODBER_TYPE_DOUBLE, payload))
    {
      return true;
    }

  if(payload.GetSize() < sizeof(double))
    {
      return true;
    }

  memcpy(&var, payload.Get(), sizeof(double));

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::Extract(long& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::Extract(long& var, XCHAR* name)
{
  long long value = var;

  if(!ExtractInteger(name, value))
    {
      return true;
    }

  var = (long)value;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::Extract(long long& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::Extract(long long& var, XCHAR* name)
{
  long long value = var;

  if(!ExtractInteger(name, value))
    {
      return true;
    }

  var = value;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::Extract(XBYTE& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::Extract(XBYTE& var, XCHAR* name)
{
  long long value = var;

  if(!ExtractInteger(name, value))
    {
      return true;
    }

  var = (XBYTE)value;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::Extract(XWORD& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::Extract(XWORD& var, XCHAR* name)
{
  long long value = var;

  if(!ExtractInteger(name, value))
    {
      return true;
    }

  var = (XWORD)value;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::Extract(XDWORD& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::Extract(XDWORD& var, XCHAR* name)
{
  long long value = var;

  if(!ExtractInteger(name, value))
    {
      return true;
    }

  var = (XDWORD)value;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::Extract(XQWORD& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::Extract(XQWORD& var, XCHAR* name)
{
  long long value = (long long)var;

  if(!ExtractInteger(name, value))
    {
      return true;
    }

  var = (XQWORD)value;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::Extract(XSTRING& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::Extract(XSTRING& var, XCHAR* name)
{
  XBUFFER payload;

  if(!ExtractPayload(name, XSERIALIZATIONMETHODBER_TYPE_STRING, payload))
    {
      return true;
    }

  if(payload.IsEmpty())
    {
      var.Empty();
      return true;
    }

  var.ConvertFromUTF8(payload);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::Extract(XBUFFER& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::Extract(XBUFFER& var, XCHAR* name)
{
  XBUFFER payload;

  if(!ExtractPayload(name, XSERIALIZATIONMETHODBER_TYPE_BUFFER, payload))
    {
      return true;
    }

  var.CopyFrom(payload);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::Extract(XVARIANT& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::Extract(XVARIANT& var, XCHAR* name)
{
  XBUFFER payload;
  XSTRING asstring;

  if(!ExtractPayload(name, XSERIALIZATIONMETHODBER_TYPE_VARIANT, payload))
    {
      return true;
    }

  if(!payload.IsEmpty())
    {
      asstring.ConvertFromUTF8(payload);
    }

  var = asstring;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::ExtractStruct(XCHAR* name)
* @brief      Extract struct
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::ExtractStruct(XCHAR* name)
{
  if(!EnsureDecoded())
    {
      return false;
    }

  if(name)
    {
      XBUFFER payload;

      if(!ExtractPayload(name, XSERIALIZATIONMETHODBER_TYPE_STRUCT, payload))
        {
          return true;
        }

      XBER* nested = GEN_NEW XBER();
      if(!nested)
        {
          return false;
        }

      if(payload.IsEmpty() || !nested->SetFromDump(payload))
        {
          GEN_DELETE nested;
          return true;
        }

      extract_stack.Add(extract_current);
      extract_owned.Add(nested);
      extract_current = nested;

      return true;
    }

  if(!extract_stack.GetSize())
    {
      return false;
    }

  extract_current = extract_stack.GetLast();
  extract_stack.DeleteLast();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::ExtractArray(XDWORD nelements, XCHAR* name)
* @brief      Extract array
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::ExtractArray(XDWORD nelements, XCHAR* name)
{
  if(!EnsureDecoded())
    {
      return false;
    }

  XBUFFER payload;

  if(!ExtractPayload(name, XSERIALIZATIONMETHODBER_TYPE_ARRAY, payload))
    {
      return true;
    }

  XBER nested;

  if(payload.IsEmpty() || !nested.SetFromDump(payload))
    {
      return true;
    }

  if(nelements && nested.Sequence_GetSequences() && (nested.Sequence_GetSequences()->GetSize() != nelements))
    {
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::ExtractArrayElement(XDWORD index, XCHAR* name, bool open)
* @brief      Extract array element
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::ExtractArrayElement(XDWORD index, XCHAR* name, bool open)
{
  if(!EnsureDecoded() || !extract_current)
    {
      return false;
    }

  if(open)
    {
      XBUFFER payload;

      if(!ExtractPayload(name, XSERIALIZATIONMETHODBER_TYPE_ARRAY, payload))
        {
          return false;
        }

      XBER* arraybody = GEN_NEW XBER();
      if(!arraybody)
        {
          return false;
        }

      if(payload.IsEmpty() || !arraybody->SetFromDump(payload))
        {
          GEN_DELETE arraybody;
          return false;
        }

      XVECTOR<XBER*>* sequences = arraybody->Sequence_GetSequences();
      if(!sequences || (index >= sequences->GetSize()))
        {
          GEN_DELETE arraybody;
          return false;
        }

      XBER* element = sequences->Get(index);
      if(!element)
        {
          GEN_DELETE arraybody;
          return false;
        }

      extract_stack.Add(extract_current);
      extract_owned.Add(arraybody);
      extract_current = element;

      return true;
    }

  if(!extract_stack.GetSize())
    {
      return false;
    }

  extract_current = extract_stack.GetLast();
  extract_stack.DeleteLast();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XBUFFER* XSERIALIZATIONMETHODBER::GetBufferData()
* @brief      Get buffer data
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
XBUFFER* XSERIALIZATIONMETHODBER::GetBufferData()
{
  return bufferdata;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void XSERIALIZATIONMETHODBER::SetBufferData(XBUFFER* bufferdata)
* @brief      Set buffer data
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
void XSERIALIZATIONMETHODBER::SetBufferData(XBUFFER* bufferdata)
{
  this->bufferdata = bufferdata;

  ResetDecodeTree();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::CheckHandleActive()
* @brief      Check handle active
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::CheckHandleActive()
{
  return bufferdata ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::Flush()
* @brief      Flush write tree into buffer
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::Flush()
{
  if(!bufferdata || !write_root)
    {
      return false;
    }

  bufferdata->Empty();

  return write_root->GetDump((*bufferdata));
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::EnsureDecoded()
* @brief      Ensure decode tree is built from buffer
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::EnsureDecoded()
{
  if(decoded && decode_root && extract_current)
    {
      return true;
    }

  if(!bufferdata || bufferdata->IsEmpty())
    {
      return false;
    }

  ResetDecodeTree();

  decode_root = GEN_NEW XBER();
  if(!decode_root)
    {
      return false;
    }

  XBUFFER copy;

  copy.CopyFrom((*bufferdata));

  if(!decode_root->SetFromDump(copy))
    {
      GEN_DELETE decode_root;
      decode_root = NULL;
      return false;
    }

  extract_current = decode_root;
  decoded         = true;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void XSERIALIZATIONMETHODBER::ResetWriteTree()
* @brief      Reset write tree
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
void XSERIALIZATIONMETHODBER::ResetWriteTree()
{
  write_stack.DeleteAll();

  write_names.DeleteContents();
  write_names.DeleteAll();
  write_types.DeleteAll();
  write_arraycounts.DeleteAll();

  if(write_root)
    {
      GEN_DELETE write_root;
      write_root = NULL;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void XSERIALIZATIONMETHODBER::ResetDecodeTree()
* @brief      Reset decode tree
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
void XSERIALIZATIONMETHODBER::ResetDecodeTree()
{
  extract_stack.DeleteAll();

  extract_owned.DeleteContents();
  extract_owned.DeleteAll();

  if(decode_root)
    {
      GEN_DELETE decode_root;
      decode_root = NULL;
    }

  extract_current = NULL;
  decoded         = false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XBER* XSERIALIZATIONMETHODBER::GetWriteContainer()
* @brief      Get write container
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
XBER* XSERIALIZATIONMETHODBER::GetWriteContainer()
{
  if(write_stack.GetSize())
    {
      return write_stack.GetLast();
    }

  if(!write_root)
    {
      write_root = GEN_NEW XBER();
      if(!write_root)
        {
          return NULL;
        }
    }

  return write_root;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::AddField(XCHAR* name, XSERIALIZATIONMETHODBER_TYPE type, XBUFFER& payload)
* @brief      Add field
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::AddField(XCHAR* name, XSERIALIZATIONMETHODBER_TYPE type, XBUFFER& payload)
{
  if(!CheckHandleActive())
    {
      return false;
    }

  ResetDecodeTree();

  XBER* container = GetWriteContainer();
  if(!container)
    {
      return false;
    }

  XBER nameber;
  XBER typeber;
  XBER databer;
  XBER field;

  if(!CreateNameBER(nameber, name))
    {
      return false;
    }

  if(!CreateIntegerBER(typeber, (long long)type))
    {
      return false;
    }

  if(!CreateOctetBER(databer, payload))
    {
      return false;
    }

  if(!field.Sequence_AddTo(nameber) || !field.Sequence_AddTo(typeber) || !field.Sequence_AddTo(databer))
    {
      return false;
    }

  if(!container->Sequence_AddTo(field))
    {
      return false;
    }

  return Flush();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::CreateNameBER(XBER& nameber, XCHAR* name)
* @brief      Create name BER
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::CreateNameBER(XBER& nameber, XCHAR* name)
{
  XBUFFER payload;
  XSTRING namestr;

  if(name)
    {
      namestr = name;
      namestr.ConvertToUTF8(payload, false);
    }

  nameber.GetData()->Delete();
  if(payload.GetSize())
    {
      nameber.GetData()->Add(payload);
    }

  nameber.SetTagType(XBER_TAGTYPE_UTF8STRING);
  nameber.SetSize(payload.GetSize());

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::CreateOctetBER(XBER& octetber, XBUFFER& payload)
* @brief      Create octet BER
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::CreateOctetBER(XBER& octetber, XBUFFER& payload)
{
  octetber.GetData()->Delete();

  if(payload.GetSize())
    {
      octetber.GetData()->Add(payload);
    }

  octetber.SetTagType(XBER_TAGTYPE_OCTET_STRING);
  octetber.SetSize(payload.GetSize());

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::CreateIntegerBER(XBER& integerber, long long value)
* @brief      Create integer BER
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::CreateIntegerBER(XBER& integerber, long long value)
{
  XBUFFER payload;

  if(!EncodeInteger(value, payload))
    {
      return false;
    }

  return integerber.SetINTEGER(payload);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::EncodeInteger(long long value, XBUFFER& payload)
* @brief      Encode integer
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::EncodeInteger(long long value, XBUFFER& payload)
{
  XBYTE  tmp[8];
  XQWORD uv = (XQWORD)value;

  payload.Empty();

  for(int c = 7; c >= 0; c--)
    {
      tmp[c] = (XBYTE)(uv & 0xFF);
      uv >>= 8;
    }

  int start = 0;

  while(start < 7)
    {
      if((value >= 0) && (tmp[start] == 0x00) && ((tmp[start + 1] & 0x80) == 0x00))
        {
          start++;
          continue;
        }

      if((value < 0) && (tmp[start] == 0xFF) && ((tmp[start + 1] & 0x80) != 0x00))
        {
          start++;
          continue;
        }

      break;
    }

  payload.Add(&tmp[start], (XDWORD)(8 - start));

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::DecodeInteger(XBUFFER& payload, long long& value)
* @brief      Decode integer
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::DecodeInteger(XBUFFER& payload, long long& value)
{
  if(payload.IsEmpty())
    {
      value = 0;
      return true;
    }

  value = (payload.Get()[0] & 0x80) ? -1 : 0;

  for(XDWORD c = 0; c < payload.GetSize(); c++)
    {
      value = (value << 8) | payload.Get()[c];
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XBER* XSERIALIZATIONMETHODBER::FindField(XCHAR* name)
* @brief      Find field
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
XBER* XSERIALIZATIONMETHODBER::FindField(XCHAR* name)
{
  if(!extract_current || !name)
    {
      return NULL;
    }

  XVECTOR<XBER*>* sequences = extract_current->Sequence_GetSequences();
  if(!sequences)
    {
      return NULL;
    }

  for(XDWORD c = 0; c < sequences->GetSize(); c++)
    {
      XBER*   field = sequences->Get(c);
      XSTRING fieldname;

      if(field && GetFieldName(field, fieldname))
        {
          if(!fieldname.Compare(name))
            {
              return field;
            }
        }
    }

  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::GetFieldName(XBER* field, XSTRING& name)
* @brief      Get field name
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::GetFieldName(XBER* field, XSTRING& name)
{
  if(!field)
    {
      return false;
    }

  XVECTOR<XBER*>* sequences = field->Sequence_GetSequences();
  if(!sequences || !sequences->GetSize())
    {
      return false;
    }

  XBER* nameber = sequences->Get(0);
  if(!nameber)
    {
      return false;
    }

  name.Empty();

  if(nameber->GetData() && nameber->GetData()->GetSize())
    {
      name.ConvertFromUTF8((*nameber->GetData()));
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::GetFieldType(XBER* field, XSERIALIZATIONMETHODBER_TYPE& type)
* @brief      Get field type
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::GetFieldType(XBER* field, XSERIALIZATIONMETHODBER_TYPE& type)
{
  if(!field)
    {
      return false;
    }

  XVECTOR<XBER*>* sequences = field->Sequence_GetSequences();
  if(!sequences || (sequences->GetSize() < 2))
    {
      return false;
    }

  XBER* typeber = sequences->Get(1);
  if(!typeber || !typeber->GetData())
    {
      return false;
    }

  long long value = 0;

  if(!DecodeInteger((*typeber->GetData()), value))
    {
      return false;
    }

  type = (XSERIALIZATIONMETHODBER_TYPE)value;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::GetFieldPayload(XBER* field, XBUFFER& payload)
* @brief      Get field payload
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::GetFieldPayload(XBER* field, XBUFFER& payload)
{
  payload.Empty();

  if(!field)
    {
      return false;
    }

  XVECTOR<XBER*>* sequences = field->Sequence_GetSequences();
  if(!sequences || (sequences->GetSize() < 3))
    {
      return false;
    }

  XBER* databer = sequences->Get(2);
  if(!databer || !databer->GetData())
    {
      return false;
    }

  payload.CopyFrom((*databer->GetData()));

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::ExtractInteger(XCHAR* name, long long& value)
* @brief      Extract integer
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::ExtractInteger(XCHAR* name, long long& value)
{
  XBUFFER payload;

  if(!ExtractPayload(name, XSERIALIZATIONMETHODBER_TYPE_INTEGER, payload))
    {
      return false;
    }

  return DecodeInteger(payload, value);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::ExtractPayload(XCHAR* name, XSERIALIZATIONMETHODBER_TYPE expected, XBUFFER& payload)
* @brief      Extract payload
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::ExtractPayload(XCHAR* name, XSERIALIZATIONMETHODBER_TYPE expected, XBUFFER& payload)
{
  payload.Empty();

  if(!EnsureDecoded())
    {
      return false;
    }

  XBER* field = FindField(name);
  if(!field)
    {
      return false;
    }

  XSERIALIZATIONMETHODBER_TYPE type = XSERIALIZATIONMETHODBER_TYPE_UNKNOWN;

  if(!GetFieldType(field, type))
    {
      return false;
    }

  if(type != expected)
    {
      return false;
    }

  return GetFieldPayload(field, payload);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBER::OpenNestedContainer(XCHAR* name, XSERIALIZATIONMETHODBER_TYPE containertype, bool open, XDWORD nelements)
* @brief      Open nested container
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBER::OpenNestedContainer(XCHAR* name, XSERIALIZATIONMETHODBER_TYPE containertype, bool open, XDWORD nelements)
{
  if(!CheckHandleActive())
    {
      return false;
    }

  ResetDecodeTree();

  if(open)
    {
      XBER* nested = GEN_NEW XBER();
      if(!nested)
        {
          return false;
        }

      XSTRING* nestedname = GEN_NEW XSTRING();
      if(!nestedname)
        {
          GEN_DELETE nested;
          return false;
        }

      if(name)
        {
          nestedname->Set(name);
        }

      write_stack.Add(nested);
      write_names.Add(nestedname);
      write_types.Add((XDWORD)containertype);
      write_arraycounts.Add(nelements);

      return true;
    }

  if(!write_stack.GetSize() || !write_names.GetSize() || !write_types.GetSize() || !write_arraycounts.GetSize())
    {
      return false;
    }

  XBER*    nested     = write_stack.GetLast();
  XSTRING* nestedname = write_names.GetLast();
  XDWORD   nestedtype = write_types.GetLast();

  write_stack.DeleteLast();
  write_names.DeleteLast();
  write_types.DeleteLast();
  write_arraycounts.DeleteLast();

  if(!nested)
    {
      GEN_DELETE nestedname;
      return false;
    }

  bool parentisarray = false;

  if(write_types.GetSize())
    {
      if(write_types.GetLast() == (XDWORD)XSERIALIZATIONMETHODBER_TYPE_ARRAY)
        {
          parentisarray = true;
        }
    }

  bool status = false;

  if(parentisarray && (nestedtype == (XDWORD)XSERIALIZATIONMETHODBER_TYPE_STRUCT) && (!nestedname || nestedname->IsEmpty()))
    {
      XBER* parent = GetWriteContainer();
      if(parent)
        {
          status = parent->Sequence_AddTo((*nested));
          if(status)
            {
              status = Flush();
            }
        }
    }
   else
    {
      XBUFFER payload;

      if(nested->GetDump(payload))
        {
          status = AddField(nestedname ? nestedname->Get() : NULL, (XSERIALIZATIONMETHODBER_TYPE)nestedtype, payload);
        }
    }

  GEN_DELETE nested;
  GEN_DELETE nestedname;

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void XSERIALIZATIONMETHODBER::Clean()
* @brief      Clean the attributes of the class
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
void XSERIALIZATIONMETHODBER::Clean()
{
  bufferdata      = NULL;
  write_root      = NULL;
  decode_root     = NULL;
  extract_current = NULL;
  decoded         = false;
}
