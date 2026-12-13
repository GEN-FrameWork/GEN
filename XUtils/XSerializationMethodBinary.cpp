/**-------------------------------------------------------------------------------------------------------------------
*
* @file       XSerializationMethodBinary.cpp
*
* @class      XSERIALIZATIONMETHODBINARY
* @brief      eXtended Utils Serialization binary class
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

#include "XSerializationMethodBinary.h"

#include <string.h>

#include "XBuffer.h"
#include "XVariant.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSERIALIZATIONMETHODBINARY::XSERIALIZATIONMETHODBINARY()
* @brief      Constructor of class
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
XSERIALIZATIONMETHODBINARY::XSERIALIZATIONMETHODBINARY()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSERIALIZATIONMETHODBINARY::~XSERIALIZATIONMETHODBINARY()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
XSERIALIZATIONMETHODBINARY::~XSERIALIZATIONMETHODBINARY()
{
  ResetWriteTree();
  ResetDecodeTree();
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBINARY::Add(bool var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::Add(bool var, XCHAR* name)
{
  XBUFFER payload;

  payload.Add((XBYTE)(var ? 0xFF : 0x00));

  return AddField(name, XSERIALIZATIONMETHODBINARY_TYPE_BOOLEAN, payload);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBINARY::Add(char var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::Add(char var, XCHAR* name)
{
  return Add((long long)var, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBINARY::Add(int var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::Add(int var, XCHAR* name)
{
  return Add((long long)var, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBINARY::Add(float var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::Add(float var, XCHAR* name)
{
  XBUFFER payload;

  payload.Add((XBYTE*)&var, sizeof(float));

  return AddField(name, XSERIALIZATIONMETHODBINARY_TYPE_FLOAT, payload);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBINARY::Add(double var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::Add(double var, XCHAR* name)
{
  XBUFFER payload;

  payload.Add((XBYTE*)&var, sizeof(double));

  return AddField(name, XSERIALIZATIONMETHODBINARY_TYPE_DOUBLE, payload);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBINARY::Add(long var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::Add(long var, XCHAR* name)
{
  return Add((long long)var, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBINARY::Add(long long var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::Add(long long var, XCHAR* name)
{
  XBUFFER payload;

  if(!EncodeInteger(var, payload))
    {
      return false;
    }

  return AddField(name, XSERIALIZATIONMETHODBINARY_TYPE_INTEGER, payload);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBINARY::Add(XBYTE var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::Add(XBYTE var, XCHAR* name)
{
  return Add((long long)var, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBINARY::Add(XWORD var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::Add(XWORD var, XCHAR* name)
{
  return Add((long long)var, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBINARY::Add(XDWORD var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::Add(XDWORD var, XCHAR* name)
{
  return Add((long long)var, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBINARY::Add(XQWORD var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::Add(XQWORD var, XCHAR* name)
{
  return Add((long long)var, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBINARY::Add(XSTRING* var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::Add(XSTRING* var, XCHAR* name)
{
  XBUFFER payload;

  if(var)
    {
      var->ConvertToUTF8(payload, false);
    }

  return AddField(name, XSERIALIZATIONMETHODBINARY_TYPE_STRING, payload);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBINARY::Add(XBUFFER* var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::Add(XBUFFER* var, XCHAR* name)
{
  XBUFFER payload;

  if(var)
    {
      payload.CopyFrom((*var));
    }

  return AddField(name, XSERIALIZATIONMETHODBINARY_TYPE_BUFFER, payload);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBINARY::Add(XVARIANT* var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::Add(XVARIANT* var, XCHAR* name)
{
  XBUFFER payload;
  XSTRING asstring;

  if(var)
    {
      var->ToString(asstring);
      asstring.ConvertToUTF8(payload, false);
    }

  return AddField(name, XSERIALIZATIONMETHODBINARY_TYPE_VARIANT, payload);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBINARY::AddStruct(XCHAR* name, bool open)
* @brief      Add struct
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::AddStruct(XCHAR* name, bool open)
{
  return OpenNestedContainer(name, XSERIALIZATIONMETHODBINARY_TYPE_STRUCT, open);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBINARY::AddArray(XDWORD nelements, XCHAR* name, bool open)
* @brief      Add array
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::AddArray(XDWORD nelements, XCHAR* name, bool open)
{
  return OpenNestedContainer(name, XSERIALIZATIONMETHODBINARY_TYPE_ARRAY, open, nelements);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBINARY::Extract(bool& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::Extract(bool& var, XCHAR* name)
{
  XBUFFER payload;

  if(!ExtractPayload(name, XSERIALIZATIONMETHODBINARY_TYPE_BOOLEAN, payload))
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
* @fn         bool XSERIALIZATIONMETHODBINARY::Extract(char& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::Extract(char& var, XCHAR* name)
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
* @fn         bool XSERIALIZATIONMETHODBINARY::Extract(int& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::Extract(int& var, XCHAR* name)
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
* @fn         bool XSERIALIZATIONMETHODBINARY::Extract(float& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::Extract(float& var, XCHAR* name)
{
  XBUFFER payload;

  if(!ExtractPayload(name, XSERIALIZATIONMETHODBINARY_TYPE_FLOAT, payload))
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
* @fn         bool XSERIALIZATIONMETHODBINARY::Extract(double& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::Extract(double& var, XCHAR* name)
{
  XBUFFER payload;

  if(!ExtractPayload(name, XSERIALIZATIONMETHODBINARY_TYPE_DOUBLE, payload))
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
* @fn         bool XSERIALIZATIONMETHODBINARY::Extract(long& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::Extract(long& var, XCHAR* name)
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
* @fn         bool XSERIALIZATIONMETHODBINARY::Extract(long long& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::Extract(long long& var, XCHAR* name)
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
* @fn         bool XSERIALIZATIONMETHODBINARY::Extract(XBYTE& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::Extract(XBYTE& var, XCHAR* name)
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
* @fn         bool XSERIALIZATIONMETHODBINARY::Extract(XWORD& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::Extract(XWORD& var, XCHAR* name)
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
* @fn         bool XSERIALIZATIONMETHODBINARY::Extract(XDWORD& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::Extract(XDWORD& var, XCHAR* name)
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
* @fn         bool XSERIALIZATIONMETHODBINARY::Extract(XQWORD& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::Extract(XQWORD& var, XCHAR* name)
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
* @fn         bool XSERIALIZATIONMETHODBINARY::Extract(XSTRING& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::Extract(XSTRING& var, XCHAR* name)
{
  XBUFFER payload;

  if(!ExtractPayload(name, XSERIALIZATIONMETHODBINARY_TYPE_STRING, payload))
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
* @fn         bool XSERIALIZATIONMETHODBINARY::Extract(XBUFFER& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::Extract(XBUFFER& var, XCHAR* name)
{
  XBUFFER payload;

  if(!ExtractPayload(name, XSERIALIZATIONMETHODBINARY_TYPE_BUFFER, payload))
    {
      return true;
    }

  var.CopyFrom(payload);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBINARY::Extract(XVARIANT& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::Extract(XVARIANT& var, XCHAR* name)
{
  XBUFFER payload;
  XSTRING asstring;

  if(!ExtractPayload(name, XSERIALIZATIONMETHODBINARY_TYPE_VARIANT, payload))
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
* @fn         bool XSERIALIZATIONMETHODBINARY::ExtractStruct(XCHAR* name)
* @brief      Extract struct
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::ExtractStruct(XCHAR* name)
{
  if(!EnsureDecoded())
    {
      return false;
    }

  if(name)
    {
      XBUFFER payload;

      if(!ExtractPayload(name, XSERIALIZATIONMETHODBINARY_TYPE_STRUCT, payload))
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
* @fn         bool XSERIALIZATIONMETHODBINARY::ExtractArray(XDWORD nelements, XCHAR* name)
* @brief      Extract array
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::ExtractArray(XDWORD nelements, XCHAR* name)
{
  if(!EnsureDecoded())
    {
      return false;
    }

  XBUFFER payload;

  if(!ExtractPayload(name, XSERIALIZATIONMETHODBINARY_TYPE_ARRAY, payload))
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
* @fn         bool XSERIALIZATIONMETHODBINARY::ExtractArrayElement(XDWORD index, XCHAR* name, bool open)
* @brief      Extract array element
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::ExtractArrayElement(XDWORD index, XCHAR* name, bool open)
{
  if(!EnsureDecoded() || !extract_current)
    {
      return false;
    }

  if(open)
    {
      XBUFFER payload;

      if(!ExtractPayload(name, XSERIALIZATIONMETHODBINARY_TYPE_ARRAY, payload))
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
* @fn         XBUFFER* XSERIALIZATIONMETHODBINARY::GetBufferData()
* @brief      Get buffer data
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
XBUFFER* XSERIALIZATIONMETHODBINARY::GetBufferData()
{
  return bufferdata;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void XSERIALIZATIONMETHODBINARY::SetBufferData(XBUFFER* bufferdata)
* @brief      Set buffer data
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
void XSERIALIZATIONMETHODBINARY::SetBufferData(XBUFFER* bufferdata)
{
  this->bufferdata = bufferdata;

  ResetDecodeTree();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBINARY::CheckHandleActive()
* @brief      Check handle active
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::CheckHandleActive()
{
  return bufferdata ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBINARY::Flush()
* @brief      Flush write tree into buffer
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::Flush()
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
* @fn         bool XSERIALIZATIONMETHODBINARY::EnsureDecoded()
* @brief      Ensure decode tree is built from buffer
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::EnsureDecoded()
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
* @fn         void XSERIALIZATIONMETHODBINARY::ResetWriteTree()
* @brief      Reset write tree
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
void XSERIALIZATIONMETHODBINARY::ResetWriteTree()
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
* @fn         void XSERIALIZATIONMETHODBINARY::ResetDecodeTree()
* @brief      Reset decode tree
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
void XSERIALIZATIONMETHODBINARY::ResetDecodeTree()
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
* @fn         XBER* XSERIALIZATIONMETHODBINARY::GetWriteContainer()
* @brief      Get write container
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
XBER* XSERIALIZATIONMETHODBINARY::GetWriteContainer()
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
* @fn         bool XSERIALIZATIONMETHODBINARY::AddField(XCHAR* name, XSERIALIZATIONMETHODBINARY_TYPE type, XBUFFER& payload)
* @brief      Add field
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::AddField(XCHAR* name, XSERIALIZATIONMETHODBINARY_TYPE type, XBUFFER& payload)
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

  XBER nameelement;
  XBER typeelement;
  XBER dataelement;
  XBER field;

  if(!CreateNameElement(nameelement, name))
    {
      return false;
    }

  if(!CreateIntegerElement(typeelement, (long long)type))
    {
      return false;
    }

  if(!CreateOctetElement(dataelement, payload))
    {
      return false;
    }

  if(!field.Sequence_AddTo(nameelement) || !field.Sequence_AddTo(typeelement) || !field.Sequence_AddTo(dataelement))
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
* @fn         bool XSERIALIZATIONMETHODBINARY::CreateNameElement(XBER& nameelement, XCHAR* name)
* @brief      Create name element
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::CreateNameElement(XBER& nameelement, XCHAR* name)
{
  XBUFFER payload;
  XSTRING namestr;

  if(name)
    {
      namestr = name;
      namestr.ConvertToUTF8(payload, false);
    }

  nameelement.GetData()->Delete();
  if(payload.GetSize())
    {
      nameelement.GetData()->Add(payload);
    }

  nameelement.SetTagType(XBER_TAGTYPE_UTF8STRING);
  nameelement.SetSize(payload.GetSize());

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBINARY::CreateOctetElement(XBER& octetelement, XBUFFER& payload)
* @brief      Create octet element
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::CreateOctetElement(XBER& octetelement, XBUFFER& payload)
{
  octetelement.GetData()->Delete();

  if(payload.GetSize())
    {
      octetelement.GetData()->Add(payload);
    }

  octetelement.SetTagType(XBER_TAGTYPE_OCTET_STRING);
  octetelement.SetSize(payload.GetSize());

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBINARY::CreateIntegerElement(XBER& integerelement, long long value)
* @brief      Create integer element
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::CreateIntegerElement(XBER& integerelement, long long value)
{
  XBUFFER payload;

  if(!EncodeInteger(value, payload))
    {
      return false;
    }

  return integerelement.SetINTEGER(payload);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBINARY::EncodeInteger(long long value, XBUFFER& payload)
* @brief      Encode integer
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::EncodeInteger(long long value, XBUFFER& payload)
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
* @fn         bool XSERIALIZATIONMETHODBINARY::DecodeInteger(XBUFFER& payload, long long& value)
* @brief      Decode integer
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::DecodeInteger(XBUFFER& payload, long long& value)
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
* @fn         XBER* XSERIALIZATIONMETHODBINARY::FindField(XCHAR* name)
* @brief      Find field
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
XBER* XSERIALIZATIONMETHODBINARY::FindField(XCHAR* name)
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
* @fn         bool XSERIALIZATIONMETHODBINARY::GetFieldName(XBER* field, XSTRING& name)
* @brief      Get field name
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::GetFieldName(XBER* field, XSTRING& name)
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

  XBER* nameelement = sequences->Get(0);
  if(!nameelement)
    {
      return false;
    }

  name.Empty();

  if(nameelement->GetData() && nameelement->GetData()->GetSize())
    {
      name.ConvertFromUTF8((*nameelement->GetData()));
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBINARY::GetFieldType(XBER* field, XSERIALIZATIONMETHODBINARY_TYPE& type)
* @brief      Get field type
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::GetFieldType(XBER* field, XSERIALIZATIONMETHODBINARY_TYPE& type)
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

  XBER* typeelement = sequences->Get(1);
  if(!typeelement || !typeelement->GetData())
    {
      return false;
    }

  long long value = 0;

  if(!DecodeInteger((*typeelement->GetData()), value))
    {
      return false;
    }

  type = (XSERIALIZATIONMETHODBINARY_TYPE)value;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBINARY::GetFieldPayload(XBER* field, XBUFFER& payload)
* @brief      Get field payload
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::GetFieldPayload(XBER* field, XBUFFER& payload)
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

  XBER* dataelement = sequences->Get(2);
  if(!dataelement || !dataelement->GetData())
    {
      return false;
    }

  payload.CopyFrom((*dataelement->GetData()));

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBINARY::ExtractInteger(XCHAR* name, long long& value)
* @brief      Extract integer
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::ExtractInteger(XCHAR* name, long long& value)
{
  XBUFFER payload;

  if(!ExtractPayload(name, XSERIALIZATIONMETHODBINARY_TYPE_INTEGER, payload))
    {
      return false;
    }

  return DecodeInteger(payload, value);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODBINARY::ExtractPayload(XCHAR* name, XSERIALIZATIONMETHODBINARY_TYPE expected, XBUFFER& payload)
* @brief      Extract payload
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::ExtractPayload(XCHAR* name, XSERIALIZATIONMETHODBINARY_TYPE expected, XBUFFER& payload)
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

  XSERIALIZATIONMETHODBINARY_TYPE type = XSERIALIZATIONMETHODBINARY_TYPE_UNKNOWN;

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
* @fn         bool XSERIALIZATIONMETHODBINARY::OpenNestedContainer(XCHAR* name, XSERIALIZATIONMETHODBINARY_TYPE containertype, bool open, XDWORD nelements)
* @brief      Open nested container
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODBINARY::OpenNestedContainer(XCHAR* name, XSERIALIZATIONMETHODBINARY_TYPE containertype, bool open, XDWORD nelements)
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
      if(write_types.GetLast() == (XDWORD)XSERIALIZATIONMETHODBINARY_TYPE_ARRAY)
        {
          parentisarray = true;
        }
    }

  bool status = false;

  if(parentisarray && (nestedtype == (XDWORD)XSERIALIZATIONMETHODBINARY_TYPE_STRUCT) && (!nestedname || nestedname->IsEmpty()))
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
          status = AddField(nestedname ? nestedname->Get() : NULL, (XSERIALIZATIONMETHODBINARY_TYPE)nestedtype, payload);
        }
    }

  GEN_DELETE nested;
  GEN_DELETE nestedname;

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void XSERIALIZATIONMETHODBINARY::Clean()
* @brief      Clean the attributes of the class
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
void XSERIALIZATIONMETHODBINARY::Clean()
{
  bufferdata      = NULL;
  write_root      = NULL;
  decode_root     = NULL;
  extract_current = NULL;
  decoded         = false;
}
