/**-------------------------------------------------------------------------------------------------------------------
*
* @file       XSerializationMethodMsgPack.cpp
*
* @class      XSERIALIZATIONMETHODMSGPACK
* @brief      eXtended Utils Serialization MessagePack class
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

#include "XSerializationMethodMsgPack.h"

#include <string.h>

#include "XBuffer.h"
#include "XVariant.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSERIALIZATIONMETHODMSGPACK_NODE::XSERIALIZATIONMETHODMSGPACK_NODE()
* @brief      Constructor of class
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
XSERIALIZATIONMETHODMSGPACK_NODE::XSERIALIZATIONMETHODMSGPACK_NODE()
{
  type          = XSERIALIZATIONMETHODMSGPACK_TYPE_UNKNOWN;
  boolvalue     = false;
  integervalue  = 0;
  floatvalue    = 0.0f;
  doublevalue   = 0.0;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSERIALIZATIONMETHODMSGPACK_NODE::~XSERIALIZATIONMETHODMSGPACK_NODE()
* @brief      Destructor of class
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
XSERIALIZATIONMETHODMSGPACK_NODE::~XSERIALIZATIONMETHODMSGPACK_NODE()
{
  DeleteChildren();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void XSERIALIZATIONMETHODMSGPACK_NODE::DeleteChildren()
* @brief      Delete children
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
void XSERIALIZATIONMETHODMSGPACK_NODE::DeleteChildren()
{
  children.DeleteContents();
  children.DeleteAll();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSERIALIZATIONMETHODMSGPACK::XSERIALIZATIONMETHODMSGPACK()
* @brief      Constructor of class
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
XSERIALIZATIONMETHODMSGPACK::XSERIALIZATIONMETHODMSGPACK()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSERIALIZATIONMETHODMSGPACK::~XSERIALIZATIONMETHODMSGPACK()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
XSERIALIZATIONMETHODMSGPACK::~XSERIALIZATIONMETHODMSGPACK()
{
  ResetWriteTree();
  ResetDecodeTree();
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::Add(bool var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::Add(bool var, XCHAR* name)
{
  XSERIALIZATIONMETHODMSGPACK_NODE* node = CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE_BOOLEAN);
  if(!node)
    {
      return false;
    }

  node->boolvalue = var;

  return AddChildNode(node, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::Add(char var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::Add(char var, XCHAR* name)
{
  return Add((long long)var, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::Add(int var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::Add(int var, XCHAR* name)
{
  return Add((long long)var, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::Add(float var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::Add(float var, XCHAR* name)
{
  XSERIALIZATIONMETHODMSGPACK_NODE* node = CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE_FLOAT);
  if(!node)
    {
      return false;
    }

  node->floatvalue = var;

  return AddChildNode(node, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::Add(double var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::Add(double var, XCHAR* name)
{
  XSERIALIZATIONMETHODMSGPACK_NODE* node = CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE_DOUBLE);
  if(!node)
    {
      return false;
    }

  node->doublevalue = var;

  return AddChildNode(node, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::Add(long var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::Add(long var, XCHAR* name)
{
  return Add((long long)var, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::Add(long long var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::Add(long long var, XCHAR* name)
{
  XSERIALIZATIONMETHODMSGPACK_NODE* node = CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE_INTEGER);
  if(!node)
    {
      return false;
    }

  node->integervalue = var;

  return AddChildNode(node, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::Add(XBYTE var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::Add(XBYTE var, XCHAR* name)
{
  return Add((long long)var, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::Add(XWORD var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::Add(XWORD var, XCHAR* name)
{
  return Add((long long)var, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::Add(XDWORD var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::Add(XDWORD var, XCHAR* name)
{
  return Add((long long)var, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::Add(XQWORD var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::Add(XQWORD var, XCHAR* name)
{
  return Add((long long)var, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::Add(XSTRING* var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::Add(XSTRING* var, XCHAR* name)
{
  XSERIALIZATIONMETHODMSGPACK_NODE* node = CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE_STRING);
  if(!node)
    {
      return false;
    }

  if(var)
    {
      node->stringvalue = (*var);
    }

  return AddChildNode(node, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::Add(XBUFFER* var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::Add(XBUFFER* var, XCHAR* name)
{
  XSERIALIZATIONMETHODMSGPACK_NODE* node = CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE_BUFFER);
  if(!node)
    {
      return false;
    }

  if(var)
    {
      node->buffervalue.CopyFrom((*var));
    }

  return AddChildNode(node, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::Add(XVARIANT* var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::Add(XVARIANT* var, XCHAR* name)
{
  XSERIALIZATIONMETHODMSGPACK_NODE* node = CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE_VARIANT);
  if(!node)
    {
      return false;
    }

  if(var)
    {
      var->ToString(node->stringvalue);
    }

  return AddChildNode(node, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::AddStruct(XCHAR* name, bool open)
* @brief      Add struct
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::AddStruct(XCHAR* name, bool open)
{
  return OpenNestedContainer(name, XSERIALIZATIONMETHODMSGPACK_TYPE_STRUCT, open);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::AddArray(XDWORD nelements, XCHAR* name, bool open)
* @brief      Add array
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::AddArray(XDWORD nelements, XCHAR* name, bool open)
{
  return OpenNestedContainer(name, XSERIALIZATIONMETHODMSGPACK_TYPE_ARRAY, open, nelements);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::Extract(bool& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::Extract(bool& var, XCHAR* name)
{
  XSERIALIZATIONMETHODMSGPACK_NODE* field = FindField(name);
  if(!field || (field->type != XSERIALIZATIONMETHODMSGPACK_TYPE_BOOLEAN))
    {
      return true;
    }

  var = field->boolvalue;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::Extract(char& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::Extract(char& var, XCHAR* name)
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
* @fn         bool XSERIALIZATIONMETHODMSGPACK::Extract(int& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::Extract(int& var, XCHAR* name)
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
* @fn         bool XSERIALIZATIONMETHODMSGPACK::Extract(float& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::Extract(float& var, XCHAR* name)
{
  XSERIALIZATIONMETHODMSGPACK_NODE* field = FindField(name);
  if(!field)
    {
      return true;
    }

  if(field->type == XSERIALIZATIONMETHODMSGPACK_TYPE_FLOAT)
    {
      var = field->floatvalue;
      return true;
    }

  if(field->type == XSERIALIZATIONMETHODMSGPACK_TYPE_DOUBLE)
    {
      var = (float)field->doublevalue;
      return true;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::Extract(double& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::Extract(double& var, XCHAR* name)
{
  XSERIALIZATIONMETHODMSGPACK_NODE* field = FindField(name);
  if(!field)
    {
      return true;
    }

  if(field->type == XSERIALIZATIONMETHODMSGPACK_TYPE_DOUBLE)
    {
      var = field->doublevalue;
      return true;
    }

  if(field->type == XSERIALIZATIONMETHODMSGPACK_TYPE_FLOAT)
    {
      var = (double)field->floatvalue;
      return true;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::Extract(long& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::Extract(long& var, XCHAR* name)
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
* @fn         bool XSERIALIZATIONMETHODMSGPACK::Extract(long long& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::Extract(long long& var, XCHAR* name)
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
* @fn         bool XSERIALIZATIONMETHODMSGPACK::Extract(XBYTE& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::Extract(XBYTE& var, XCHAR* name)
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
* @fn         bool XSERIALIZATIONMETHODMSGPACK::Extract(XWORD& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::Extract(XWORD& var, XCHAR* name)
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
* @fn         bool XSERIALIZATIONMETHODMSGPACK::Extract(XDWORD& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::Extract(XDWORD& var, XCHAR* name)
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
* @fn         bool XSERIALIZATIONMETHODMSGPACK::Extract(XQWORD& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::Extract(XQWORD& var, XCHAR* name)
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
* @fn         bool XSERIALIZATIONMETHODMSGPACK::Extract(XSTRING& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::Extract(XSTRING& var, XCHAR* name)
{
  XSERIALIZATIONMETHODMSGPACK_NODE* field = FindField(name);
  if(!field || (field->type != XSERIALIZATIONMETHODMSGPACK_TYPE_STRING))
    {
      return true;
    }

  var = field->stringvalue;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::Extract(XBUFFER& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::Extract(XBUFFER& var, XCHAR* name)
{
  XSERIALIZATIONMETHODMSGPACK_NODE* field = FindField(name);
  if(!field || (field->type != XSERIALIZATIONMETHODMSGPACK_TYPE_BUFFER))
    {
      return true;
    }

  var.CopyFrom(field->buffervalue);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::Extract(XVARIANT& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::Extract(XVARIANT& var, XCHAR* name)
{
  XSERIALIZATIONMETHODMSGPACK_NODE* field = FindField(name);
  if(!field)
    {
      return true;
    }

  // Variant is encoded as MessagePack string on the wire.
  if((field->type != XSERIALIZATIONMETHODMSGPACK_TYPE_VARIANT) && (field->type != XSERIALIZATIONMETHODMSGPACK_TYPE_STRING))
    {
      return true;
    }

  var = field->stringvalue;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::ExtractStruct(XCHAR* name)
* @brief      Extract struct
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::ExtractStruct(XCHAR* name)
{
  if(!EnsureDecoded())
    {
      return false;
    }

  if(name)
    {
      XSERIALIZATIONMETHODMSGPACK_NODE* field = FindField(name);
      if(!field || (field->type != XSERIALIZATIONMETHODMSGPACK_TYPE_STRUCT))
        {
          return true;
        }

      extract_stack.Add(extract_current);
      extract_current = field;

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
* @fn         bool XSERIALIZATIONMETHODMSGPACK::ExtractArray(XDWORD nelements, XCHAR* name)
* @brief      Extract array
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::ExtractArray(XDWORD nelements, XCHAR* name)
{
  if(!EnsureDecoded())
    {
      return false;
    }

  XSERIALIZATIONMETHODMSGPACK_NODE* field = FindField(name);
  if(!field || (field->type != XSERIALIZATIONMETHODMSGPACK_TYPE_ARRAY))
    {
      return true;
    }

  if(nelements && (field->children.GetSize() != nelements))
    {
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::ExtractArrayElement(XDWORD index, XCHAR* name, bool open)
* @brief      Extract array element
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::ExtractArrayElement(XDWORD index, XCHAR* name, bool open)
{
  if(!EnsureDecoded() || !extract_current)
    {
      return false;
    }

  if(open)
    {
      XSERIALIZATIONMETHODMSGPACK_NODE* arraynode = FindField(name);
      if(!arraynode || (arraynode->type != XSERIALIZATIONMETHODMSGPACK_TYPE_ARRAY))
        {
          return false;
        }

      if(index >= arraynode->children.GetSize())
        {
          return false;
        }

      XSERIALIZATIONMETHODMSGPACK_NODE* element = arraynode->children.Get(index);
      if(!element)
        {
          return false;
        }

      extract_stack.Add(extract_current);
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
* @fn         XBUFFER* XSERIALIZATIONMETHODMSGPACK::GetBufferData()
* @brief      Get buffer data
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
XBUFFER* XSERIALIZATIONMETHODMSGPACK::GetBufferData()
{
  return bufferdata;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void XSERIALIZATIONMETHODMSGPACK::SetBufferData(XBUFFER* bufferdata)
* @brief      Set buffer data
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
void XSERIALIZATIONMETHODMSGPACK::SetBufferData(XBUFFER* bufferdata)
{
  this->bufferdata = bufferdata;

  ResetDecodeTree();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::TryGetRootConsumedSize(XBUFFER& in, XDWORD& consumed)
* @brief      Decode one root value and return how many bytes it occupied
* @ingroup    XUTILS
*
* @param[in]  in : Buffer that starts with one MessagePack value.
* @param[out] consumed : Bytes occupied by that value.
*
* @return     bool : true when one complete root was decoded.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::TryGetRootConsumedSize(XBUFFER& in, XDWORD& consumed)
{
  consumed = 0;

  if(in.IsEmpty())
    {
      return false;
    }

  XDWORD                                position = 0;
  XSERIALIZATIONMETHODMSGPACK_NODE*     node     = NULL;

  if(!DecodeNode(in, position, node) || !node)
    {
      if(node)
        {
          GEN_DELETE node;
        }

      return false;
    }

  GEN_DELETE node;

  if(!position || (position > in.GetSize()))
    {
      return false;
    }

  consumed = position;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::CheckHandleActive()
* @brief      Check handle active
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::CheckHandleActive()
{
  return bufferdata ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::Flush()
* @brief      Flush write tree into buffer
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::Flush()
{
  if(!bufferdata || !write_root)
    {
      return false;
    }

  bufferdata->Empty();

  return EncodeNode(write_root, (*bufferdata));
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::EnsureDecoded()
* @brief      Ensure decode tree is built from buffer
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::EnsureDecoded()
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

  XDWORD position = 0;

  if(!DecodeNode((*bufferdata), position, decode_root) || !decode_root)
    {
      ResetDecodeTree();
      return false;
    }

  extract_current = decode_root;
  decoded         = true;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void XSERIALIZATIONMETHODMSGPACK::ResetWriteTree()
* @brief      Reset write tree
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
void XSERIALIZATIONMETHODMSGPACK::ResetWriteTree()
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
* @fn         void XSERIALIZATIONMETHODMSGPACK::ResetDecodeTree()
* @brief      Reset decode tree
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
void XSERIALIZATIONMETHODMSGPACK::ResetDecodeTree()
{
  extract_stack.DeleteAll();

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
* @fn         XSERIALIZATIONMETHODMSGPACK_NODE* XSERIALIZATIONMETHODMSGPACK::GetWriteContainer()
* @brief      Get write container
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
XSERIALIZATIONMETHODMSGPACK_NODE* XSERIALIZATIONMETHODMSGPACK::GetWriteContainer()
{
  if(write_stack.GetSize())
    {
      return write_stack.GetLast();
    }

  if(!write_root)
    {
      write_root = CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE_STRUCT);
      if(!write_root)
        {
          return NULL;
        }
    }

  return write_root;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSERIALIZATIONMETHODMSGPACK_NODE* XSERIALIZATIONMETHODMSGPACK::CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE type)
* @brief      Create node
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
XSERIALIZATIONMETHODMSGPACK_NODE* XSERIALIZATIONMETHODMSGPACK::CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE type)
{
  XSERIALIZATIONMETHODMSGPACK_NODE* node = GEN_NEW XSERIALIZATIONMETHODMSGPACK_NODE();
  if(!node)
    {
      return NULL;
    }

  node->type = type;

  return node;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::AddChildNode(XSERIALIZATIONMETHODMSGPACK_NODE* child, XCHAR* name)
* @brief      Add child node
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::AddChildNode(XSERIALIZATIONMETHODMSGPACK_NODE* child, XCHAR* name)
{
  if(!child)
    {
      return false;
    }

  if(name)
    {
      child->key = name;
    }

  return AddFieldNode(child);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::AddFieldNode(XSERIALIZATIONMETHODMSGPACK_NODE* field)
* @brief      Add field node
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::AddFieldNode(XSERIALIZATIONMETHODMSGPACK_NODE* field)
{
  if(!CheckHandleActive() || !field)
    {
      GEN_DELETE field;
      return false;
    }

  ResetDecodeTree();

  XSERIALIZATIONMETHODMSGPACK_NODE* container = GetWriteContainer();
  if(!container)
    {
      GEN_DELETE field;
      return false;
    }

  if(!container->children.Add(field))
    {
      GEN_DELETE field;
      return false;
    }

  return Flush();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::OpenNestedContainer(XCHAR* name, XSERIALIZATIONMETHODMSGPACK_TYPE containertype, bool open, XDWORD nelements)
* @brief      Open nested container
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::OpenNestedContainer(XCHAR* name, XSERIALIZATIONMETHODMSGPACK_TYPE containertype, bool open, XDWORD nelements)
{
  if(!CheckHandleActive())
    {
      return false;
    }

  ResetDecodeTree();

  if(open)
    {
      XSERIALIZATIONMETHODMSGPACK_NODE* nested = CreateNode(containertype);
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

  XSERIALIZATIONMETHODMSGPACK_NODE* nested     = write_stack.GetLast();
  XSTRING*                          nestedname = write_names.GetLast();
  XDWORD                            nestedtype = write_types.GetLast();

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
      if(write_types.GetLast() == (XDWORD)XSERIALIZATIONMETHODMSGPACK_TYPE_ARRAY)
        {
          parentisarray = true;
        }
    }

  bool status = false;

  if(parentisarray && (nestedtype == (XDWORD)XSERIALIZATIONMETHODMSGPACK_TYPE_STRUCT) && (!nestedname || nestedname->IsEmpty()))
    {
      XSERIALIZATIONMETHODMSGPACK_NODE* parent = GetWriteContainer();
      if(parent && parent->children.Add(nested))
        {
          nested = NULL;
          status = Flush();
        }
    }
   else
    {
      if(nestedname && !nestedname->IsEmpty())
        {
          nested->key = (*nestedname);
        }

      status = AddFieldNode(nested);
      nested = NULL;
    }

  GEN_DELETE nested;
  GEN_DELETE nestedname;

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSERIALIZATIONMETHODMSGPACK_NODE* XSERIALIZATIONMETHODMSGPACK::FindField(XCHAR* name)
* @brief      Find field
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
XSERIALIZATIONMETHODMSGPACK_NODE* XSERIALIZATIONMETHODMSGPACK::FindField(XCHAR* name)
{
  if(!EnsureDecoded() || !extract_current || !name)
    {
      return NULL;
    }

  for(XDWORD c = 0; c < extract_current->children.GetSize(); c++)
    {
      XSERIALIZATIONMETHODMSGPACK_NODE* field = extract_current->children.Get(c);
      if(field && !field->key.Compare(name))
        {
          return field;
        }
    }

  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::ExtractInteger(XCHAR* name, long long& value)
* @brief      Extract integer
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::ExtractInteger(XCHAR* name, long long& value)
{
  XSERIALIZATIONMETHODMSGPACK_NODE* field = FindField(name);
  if(!field || (field->type != XSERIALIZATIONMETHODMSGPACK_TYPE_INTEGER))
    {
      return false;
    }

  value = field->integervalue;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::EncodeNode(XSERIALIZATIONMETHODMSGPACK_NODE* node, XBUFFER& out)
* @brief      Encode node
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::EncodeNode(XSERIALIZATIONMETHODMSGPACK_NODE* node, XBUFFER& out)
{
  if(!node)
    {
      return EncodeNil(out);
    }

  switch(node->type)
    {
      case XSERIALIZATIONMETHODMSGPACK_TYPE_BOOLEAN  : return EncodeBool(node->boolvalue, out);
      case XSERIALIZATIONMETHODMSGPACK_TYPE_INTEGER  : return EncodeInteger(node->integervalue, out);
      case XSERIALIZATIONMETHODMSGPACK_TYPE_FLOAT    : return EncodeFloat(node->floatvalue, out);
      case XSERIALIZATIONMETHODMSGPACK_TYPE_DOUBLE   : return EncodeDouble(node->doublevalue, out);
      case XSERIALIZATIONMETHODMSGPACK_TYPE_STRING   : return EncodeString(node->stringvalue, out);
      case XSERIALIZATIONMETHODMSGPACK_TYPE_BUFFER   : return EncodeBinary(node->buffervalue, out);
      case XSERIALIZATIONMETHODMSGPACK_TYPE_VARIANT  : return EncodeString(node->stringvalue, out);

      case XSERIALIZATIONMETHODMSGPACK_TYPE_STRUCT   :
            {
              if(!EncodeMapHeader(node->children.GetSize(), out))
                {
                  return false;
                }

              for(XDWORD c = 0; c < node->children.GetSize(); c++)
                {
                  XSERIALIZATIONMETHODMSGPACK_NODE* child = node->children.Get(c);
                  if(!child)
                    {
                      return false;
                    }

                  if(!EncodeString(child->key, out))
                    {
                      return false;
                    }

                  if(!EncodeNode(child, out))
                    {
                      return false;
                    }
                }

              return true;
            }

      case XSERIALIZATIONMETHODMSGPACK_TYPE_ARRAY    :
            {
              if(!EncodeArrayHeader(node->children.GetSize(), out))
                {
                  return false;
                }

              for(XDWORD c = 0; c < node->children.GetSize(); c++)
                {
                  if(!EncodeNode(node->children.Get(c), out))
                    {
                      return false;
                    }
                }

              return true;
            }

      default                                         : return EncodeNil(out);
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::EncodeNil(XBUFFER& out)
* @brief      Encode nil
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::EncodeNil(XBUFFER& out)
{
  return out.Add((XBYTE)0xC0);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::EncodeBool(bool value, XBUFFER& out)
* @brief      Encode bool
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::EncodeBool(bool value, XBUFFER& out)
{
  return out.Add((XBYTE)(value ? 0xC3 : 0xC2));
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::EncodeInteger(long long value, XBUFFER& out)
* @brief      Encode integer
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::EncodeInteger(long long value, XBUFFER& out)
{
  if((value >= 0) && (value <= 0x7F))
    {
      return out.Add((XBYTE)value);
    }

  if((value >= -32) && (value <= -1))
    {
      return out.Add((XBYTE)value);
    }

  if((value >= 0) && (value <= 0xFF))
    {
      if(!out.Add((XBYTE)0xCC)) return false;
      return out.Add((XBYTE)value);
    }

  if((value >= 0) && (value <= 0xFFFF))
    {
      if(!out.Add((XBYTE)0xCD)) return false;
      AddU16BE(out, (XWORD)value);
      return true;
    }

  if((value >= 0) && (value <= 0xFFFFFFFFLL))
    {
      if(!out.Add((XBYTE)0xCE)) return false;
      AddU32BE(out, (XDWORD)value);
      return true;
    }

  if(value >= 0)
    {
      if(!out.Add((XBYTE)0xCF)) return false;
      AddU64BE(out, (XQWORD)value);
      return true;
    }

  if((value >= -128) && (value <= 127))
    {
      if(!out.Add((XBYTE)0xD0)) return false;
      return out.Add((XBYTE)value);
    }

  if((value >= -32768) && (value <= 32767))
    {
      if(!out.Add((XBYTE)0xD1)) return false;
      AddU16BE(out, (XWORD)value);
      return true;
    }

  if((value >= -2147483647LL - 1) && (value <= 2147483647LL))
    {
      if(!out.Add((XBYTE)0xD2)) return false;
      AddU32BE(out, (XDWORD)value);
      return true;
    }

  if(!out.Add((XBYTE)0xD3)) return false;
  AddU64BE(out, (XQWORD)value);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::EncodeFloat(float value, XBUFFER& out)
* @brief      Encode float
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::EncodeFloat(float value, XBUFFER& out)
{
  XDWORD bits = 0;

  memcpy(&bits, &value, sizeof(bits));

  if(!out.Add((XBYTE)0xCA)) return false;
  AddU32BE(out, bits);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::EncodeDouble(double value, XBUFFER& out)
* @brief      Encode double
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::EncodeDouble(double value, XBUFFER& out)
{
  XQWORD bits = 0;

  memcpy(&bits, &value, sizeof(bits));

  if(!out.Add((XBYTE)0xCB)) return false;
  AddU64BE(out, bits);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::EncodeString(XSTRING& value, XBUFFER& out)
* @brief      Encode string
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::EncodeString(XSTRING& value, XBUFFER& out)
{
  XBUFFER utf8;

  value.ConvertToUTF8(utf8, false);

  XDWORD size = utf8.GetSize();

  if(size <= 31)
    {
      if(!out.Add((XBYTE)(0xA0 | (XBYTE)size))) return false;
    }
   else if(size <= 0xFF)
    {
      if(!out.Add((XBYTE)0xD9)) return false;
      if(!out.Add((XBYTE)size)) return false;
    }
   else if(size <= 0xFFFF)
    {
      if(!out.Add((XBYTE)0xDA)) return false;
      AddU16BE(out, (XWORD)size);
    }
   else
    {
      if(!out.Add((XBYTE)0xDB)) return false;
      AddU32BE(out, size);
    }

  if(size)
    {
      return EncodeRaw(utf8.Get(), size, out);
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::EncodeBinary(XBUFFER& value, XBUFFER& out)
* @brief      Encode binary
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::EncodeBinary(XBUFFER& value, XBUFFER& out)
{
  XDWORD size = value.GetSize();

  if(size <= 0xFF)
    {
      if(!out.Add((XBYTE)0xC4)) return false;
      if(!out.Add((XBYTE)size)) return false;
    }
   else if(size <= 0xFFFF)
    {
      if(!out.Add((XBYTE)0xC5)) return false;
      AddU16BE(out, (XWORD)size);
    }
   else
    {
      if(!out.Add((XBYTE)0xC6)) return false;
      AddU32BE(out, size);
    }

  if(size)
    {
      return EncodeRaw(value.Get(), size, out);
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::EncodeMapHeader(XDWORD nelements, XBUFFER& out)
* @brief      Encode map header
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::EncodeMapHeader(XDWORD nelements, XBUFFER& out)
{
  if(nelements <= 15)
    {
      return out.Add((XBYTE)(0x80 | (XBYTE)nelements));
    }

  if(nelements <= 0xFFFF)
    {
      if(!out.Add((XBYTE)0xDE)) return false;
      AddU16BE(out, (XWORD)nelements);
      return true;
    }

  if(!out.Add((XBYTE)0xDF)) return false;
  AddU32BE(out, nelements);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::EncodeArrayHeader(XDWORD nelements, XBUFFER& out)
* @brief      Encode array header
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::EncodeArrayHeader(XDWORD nelements, XBUFFER& out)
{
  if(nelements <= 15)
    {
      return out.Add((XBYTE)(0x90 | (XBYTE)nelements));
    }

  if(nelements <= 0xFFFF)
    {
      if(!out.Add((XBYTE)0xDC)) return false;
      AddU16BE(out, (XWORD)nelements);
      return true;
    }

  if(!out.Add((XBYTE)0xDD)) return false;
  AddU32BE(out, nelements);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::EncodeRaw(XBYTE* data, XDWORD size, XBUFFER& out)
* @brief      Encode raw
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::EncodeRaw(XBYTE* data, XDWORD size, XBUFFER& out)
{
  if(!size)
    {
      return true;
    }

  if(!data)
    {
      return false;
    }

  return out.Add(data, size);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::DecodeNode(XBUFFER& in, XDWORD& position, XSERIALIZATIONMETHODMSGPACK_NODE*& node)
* @brief      Decode node
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::DecodeNode(XBUFFER& in, XDWORD& position, XSERIALIZATIONMETHODMSGPACK_NODE*& node)
{
  node = NULL;

  XBYTE marker = 0;
  if(!ReadByte(in, position, marker))
    {
      return false;
    }

  if(marker <= 0x7F)
    {
      node = CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE_INTEGER);
      if(!node) return false;
      node->integervalue = (long long)marker;
      return true;
    }

  if((marker >= 0xE0) && (marker <= 0xFF))
    {
      node = CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE_INTEGER);
      if(!node) return false;
      node->integervalue = (long long)((char)marker);
      return true;
    }

  if((marker >= 0xA0) && (marker <= 0xBF))
    {
      XDWORD size = (XDWORD)(marker & 0x1F);

      node = CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE_STRING);
      if(!node) return false;

      if(size)
        {
          if((position + size) > in.GetSize())
            {
              GEN_DELETE node;
              node = NULL;
              return false;
            }

          node->stringvalue.ConvertFromUTF8(in.Get() + position, size);
          position += size;
        }

      return true;
    }

  if((marker >= 0x90) && (marker <= 0x9F))
    {
      XDWORD nelements = (XDWORD)(marker & 0x0F);

      node = CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE_ARRAY);
      if(!node) return false;

      for(XDWORD c = 0; c < nelements; c++)
        {
          XSERIALIZATIONMETHODMSGPACK_NODE* child = NULL;
          if(!DecodeNode(in, position, child) || !child)
            {
              GEN_DELETE node;
              node = NULL;
              return false;
            }

          if(!node->children.Add(child))
            {
              GEN_DELETE child;
              GEN_DELETE node;
              node = NULL;
              return false;
            }
        }

      return true;
    }

  if((marker >= 0x80) && (marker <= 0x8F))
    {
      XDWORD nelements = (XDWORD)(marker & 0x0F);

      node = CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE_STRUCT);
      if(!node) return false;

      for(XDWORD c = 0; c < nelements; c++)
        {
          XSERIALIZATIONMETHODMSGPACK_NODE* keynode = NULL;
          XSERIALIZATIONMETHODMSGPACK_NODE* valnode = NULL;

          if(!DecodeNode(in, position, keynode) || !keynode)
            {
              GEN_DELETE node;
              node = NULL;
              return false;
            }

          if(!DecodeNode(in, position, valnode) || !valnode)
            {
              GEN_DELETE keynode;
              GEN_DELETE node;
              node = NULL;
              return false;
            }

          if(keynode->type == XSERIALIZATIONMETHODMSGPACK_TYPE_STRING)
            {
              valnode->key = keynode->stringvalue;
            }

          GEN_DELETE keynode;

          if(!node->children.Add(valnode))
            {
              GEN_DELETE valnode;
              GEN_DELETE node;
              node = NULL;
              return false;
            }
        }

      return true;
    }

  switch(marker)
    {
      case 0xC0 :
            {
              node = CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE_UNKNOWN);
              return node ? true : false;
            }

      case 0xC2 :
      case 0xC3 :
            {
              node = CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE_BOOLEAN);
              if(!node) return false;
              node->boolvalue = (marker == 0xC3);
              return true;
            }

      case 0xCC :
            {
              XBYTE value = 0;
              if(!ReadByte(in, position, value)) return false;
              node = CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE_INTEGER);
              if(!node) return false;
              node->integervalue = (long long)value;
              return true;
            }

      case 0xCD :
            {
              XWORD value = 0;
              if(!ReadU16BE(in, position, value)) return false;
              node = CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE_INTEGER);
              if(!node) return false;
              node->integervalue = (long long)value;
              return true;
            }

      case 0xCE :
            {
              XDWORD value = 0;
              if(!ReadU32BE(in, position, value)) return false;
              node = CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE_INTEGER);
              if(!node) return false;
              node->integervalue = (long long)value;
              return true;
            }

      case 0xCF :
            {
              XQWORD value = 0;
              if(!ReadU64BE(in, position, value)) return false;
              node = CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE_INTEGER);
              if(!node) return false;
              node->integervalue = (long long)value;
              return true;
            }

      case 0xD0 :
            {
              XBYTE value = 0;
              if(!ReadByte(in, position, value)) return false;
              node = CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE_INTEGER);
              if(!node) return false;
              node->integervalue = (long long)((char)value);
              return true;
            }

      case 0xD1 :
            {
              XWORD value = 0;
              if(!ReadU16BE(in, position, value)) return false;
              node = CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE_INTEGER);
              if(!node) return false;
              node->integervalue = (long long)((short)value);
              return true;
            }

      case 0xD2 :
            {
              XDWORD value = 0;
              if(!ReadU32BE(in, position, value)) return false;
              node = CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE_INTEGER);
              if(!node) return false;
              node->integervalue = (long long)((int)value);
              return true;
            }

      case 0xD3 :
            {
              XQWORD value = 0;
              if(!ReadU64BE(in, position, value)) return false;
              node = CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE_INTEGER);
              if(!node) return false;
              node->integervalue = (long long)value;
              return true;
            }

      case 0xCA :
            {
              XDWORD bits = 0;
              float  value = 0.0f;
              if(!ReadU32BE(in, position, bits)) return false;
              memcpy(&value, &bits, sizeof(value));
              node = CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE_FLOAT);
              if(!node) return false;
              node->floatvalue = value;
              return true;
            }

      case 0xCB :
            {
              XQWORD bits = 0;
              double value = 0.0;
              if(!ReadU64BE(in, position, bits)) return false;
              memcpy(&value, &bits, sizeof(value));
              node = CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE_DOUBLE);
              if(!node) return false;
              node->doublevalue = value;
              return true;
            }

      case 0xD9 :
      case 0xDA :
      case 0xDB :
            {
              XDWORD size = 0;

              if(marker == 0xD9)
                {
                  XBYTE size8 = 0;
                  if(!ReadByte(in, position, size8)) return false;
                  size = size8;
                }
               else if(marker == 0xDA)
                {
                  XWORD size16 = 0;
                  if(!ReadU16BE(in, position, size16)) return false;
                  size = size16;
                }
               else
                {
                  if(!ReadU32BE(in, position, size)) return false;
                }

              node = CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE_STRING);
              if(!node) return false;

              if(size)
                {
                  if((position + size) > in.GetSize())
                    {
                      GEN_DELETE node;
                      node = NULL;
                      return false;
                    }

                  node->stringvalue.ConvertFromUTF8(in.Get() + position, size);
                  position += size;
                }

              return true;
            }

      case 0xC4 :
      case 0xC5 :
      case 0xC6 :
            {
              XDWORD size = 0;

              if(marker == 0xC4)
                {
                  XBYTE size8 = 0;
                  if(!ReadByte(in, position, size8)) return false;
                  size = size8;
                }
               else if(marker == 0xC5)
                {
                  XWORD size16 = 0;
                  if(!ReadU16BE(in, position, size16)) return false;
                  size = size16;
                }
               else
                {
                  if(!ReadU32BE(in, position, size)) return false;
                }

              node = CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE_BUFFER);
              if(!node) return false;

              if(size)
                {
                  if((position + size) > in.GetSize())
                    {
                      GEN_DELETE node;
                      node = NULL;
                      return false;
                    }

                  if(!node->buffervalue.Add(in.Get() + position, size))
                    {
                      GEN_DELETE node;
                      node = NULL;
                      return false;
                    }

                  position += size;
                }

              return true;
            }

      case 0xDC :
      case 0xDD :
            {
              XDWORD nelements = 0;

              if(marker == 0xDC)
                {
                  XWORD size16 = 0;
                  if(!ReadU16BE(in, position, size16)) return false;
                  nelements = size16;
                }
               else
                {
                  if(!ReadU32BE(in, position, nelements)) return false;
                }

              node = CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE_ARRAY);
              if(!node) return false;

              for(XDWORD c = 0; c < nelements; c++)
                {
                  XSERIALIZATIONMETHODMSGPACK_NODE* child = NULL;
                  if(!DecodeNode(in, position, child) || !child)
                    {
                      GEN_DELETE node;
                      node = NULL;
                      return false;
                    }

                  if(!node->children.Add(child))
                    {
                      GEN_DELETE child;
                      GEN_DELETE node;
                      node = NULL;
                      return false;
                    }
                }

              return true;
            }

      case 0xDE :
      case 0xDF :
            {
              XDWORD nelements = 0;

              if(marker == 0xDE)
                {
                  XWORD size16 = 0;
                  if(!ReadU16BE(in, position, size16)) return false;
                  nelements = size16;
                }
               else
                {
                  if(!ReadU32BE(in, position, nelements)) return false;
                }

              node = CreateNode(XSERIALIZATIONMETHODMSGPACK_TYPE_STRUCT);
              if(!node) return false;

              for(XDWORD c = 0; c < nelements; c++)
                {
                  XSERIALIZATIONMETHODMSGPACK_NODE* keynode = NULL;
                  XSERIALIZATIONMETHODMSGPACK_NODE* valnode = NULL;

                  if(!DecodeNode(in, position, keynode) || !keynode)
                    {
                      GEN_DELETE node;
                      node = NULL;
                      return false;
                    }

                  if(!DecodeNode(in, position, valnode) || !valnode)
                    {
                      GEN_DELETE keynode;
                      GEN_DELETE node;
                      node = NULL;
                      return false;
                    }

                  if(keynode->type == XSERIALIZATIONMETHODMSGPACK_TYPE_STRING)
                    {
                      valnode->key = keynode->stringvalue;
                    }

                  GEN_DELETE keynode;

                  if(!node->children.Add(valnode))
                    {
                      GEN_DELETE valnode;
                      GEN_DELETE node;
                      node = NULL;
                      return false;
                    }
                }

              return true;
            }

      default :
            return false;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::ReadByte(XBUFFER& in, XDWORD& position, XBYTE& value)
* @brief      Read byte
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::ReadByte(XBUFFER& in, XDWORD& position, XBYTE& value)
{
  if(position >= in.GetSize())
    {
      return false;
    }

  value = in.Get()[position++];
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::ReadBytes(XBUFFER& in, XDWORD& position, XBYTE* data, XDWORD size)
* @brief      Read bytes
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::ReadBytes(XBUFFER& in, XDWORD& position, XBYTE* data, XDWORD size)
{
  if(!data || ((position + size) > in.GetSize()))
    {
      return false;
    }

  memcpy(data, in.Get() + position, size);
  position += size;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::ReadU16BE(XBUFFER& in, XDWORD& position, XWORD& value)
* @brief      Read U16 big endian
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::ReadU16BE(XBUFFER& in, XDWORD& position, XWORD& value)
{
  XBYTE b0 = 0;
  XBYTE b1 = 0;

  if(!ReadByte(in, position, b0) || !ReadByte(in, position, b1))
    {
      return false;
    }

  value = (XWORD)((((XWORD)b0) << 8) | b1);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::ReadU32BE(XBUFFER& in, XDWORD& position, XDWORD& value)
* @brief      Read U32 big endian
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::ReadU32BE(XBUFFER& in, XDWORD& position, XDWORD& value)
{
  XBYTE b0 = 0;
  XBYTE b1 = 0;
  XBYTE b2 = 0;
  XBYTE b3 = 0;

  if(!ReadByte(in, position, b0) || !ReadByte(in, position, b1) || !ReadByte(in, position, b2) || !ReadByte(in, position, b3))
    {
      return false;
    }

  value = (((XDWORD)b0) << 24) | (((XDWORD)b1) << 16) | (((XDWORD)b2) << 8) | ((XDWORD)b3);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODMSGPACK::ReadU64BE(XBUFFER& in, XDWORD& position, XQWORD& value)
* @brief      Read U64 big endian
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODMSGPACK::ReadU64BE(XBUFFER& in, XDWORD& position, XQWORD& value)
{
  XBYTE bytes[8];

  if(!ReadBytes(in, position, bytes, 8))
    {
      return false;
    }

  value = 0;
  for(int c = 0; c < 8; c++)
    {
      value = (value << 8) | bytes[c];
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void XSERIALIZATIONMETHODMSGPACK::AddU16BE(XBUFFER& out, XWORD value)
* @brief      Add U16 big endian
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
void XSERIALIZATIONMETHODMSGPACK::AddU16BE(XBUFFER& out, XWORD value)
{
  out.Add((XBYTE)((value >> 8) & 0xFF));
  out.Add((XBYTE)(value & 0xFF));
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void XSERIALIZATIONMETHODMSGPACK::AddU32BE(XBUFFER& out, XDWORD value)
* @brief      Add U32 big endian
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
void XSERIALIZATIONMETHODMSGPACK::AddU32BE(XBUFFER& out, XDWORD value)
{
  out.Add((XBYTE)((value >> 24) & 0xFF));
  out.Add((XBYTE)((value >> 16) & 0xFF));
  out.Add((XBYTE)((value >> 8) & 0xFF));
  out.Add((XBYTE)(value & 0xFF));
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void XSERIALIZATIONMETHODMSGPACK::AddU64BE(XBUFFER& out, XQWORD value)
* @brief      Add U64 big endian
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
void XSERIALIZATIONMETHODMSGPACK::AddU64BE(XBUFFER& out, XQWORD value)
{
  for(int c = 7; c >= 0; c--)
    {
      out.Add((XBYTE)((value >> (c * 8)) & 0xFF));
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void XSERIALIZATIONMETHODMSGPACK::Clean()
* @brief      Clean the attributes of the class
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
void XSERIALIZATIONMETHODMSGPACK::Clean()
{
  bufferdata      = NULL;
  write_root      = NULL;
  decode_root     = NULL;
  extract_current = NULL;
  decoded         = false;
}
