/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       XSerializationMethodMsgPack.h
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

#pragma once

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XBase.h"
#include "XString.h"
#include "XBuffer.h"
#include "XVector.h"

#include "XSerializationMethod.h"

/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

enum XSERIALIZATIONMETHODMSGPACK_TYPE
{
  XSERIALIZATIONMETHODMSGPACK_TYPE_UNKNOWN  = 0 ,
  XSERIALIZATIONMETHODMSGPACK_TYPE_BOOLEAN      ,
  XSERIALIZATIONMETHODMSGPACK_TYPE_INTEGER      ,
  XSERIALIZATIONMETHODMSGPACK_TYPE_FLOAT        ,
  XSERIALIZATIONMETHODMSGPACK_TYPE_DOUBLE       ,
  XSERIALIZATIONMETHODMSGPACK_TYPE_STRING       ,
  XSERIALIZATIONMETHODMSGPACK_TYPE_BUFFER       ,
  XSERIALIZATIONMETHODMSGPACK_TYPE_STRUCT       ,
  XSERIALIZATIONMETHODMSGPACK_TYPE_ARRAY        ,
  XSERIALIZATIONMETHODMSGPACK_TYPE_VARIANT
};

/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class XVARIANT;

class XSERIALIZATIONMETHODMSGPACK_NODE
{
  public:
                                           XSERIALIZATIONMETHODMSGPACK_NODE      ();
                                          ~XSERIALIZATIONMETHODMSGPACK_NODE      ();

    void                                   DeleteChildren                        ();

    XSERIALIZATIONMETHODMSGPACK_TYPE       type;
    XSTRING                                key;

    bool                                   boolvalue;
    long long                              integervalue;
    float                                  floatvalue;
    double                                 doublevalue;
    XSTRING                                stringvalue;
    XBUFFER                                buffervalue;

    XVECTOR<XSERIALIZATIONMETHODMSGPACK_NODE*>  children;
};


class XSERIALIZATIONMETHODMSGPACK : public XSERIALIZATIONMETHOD
{
  public:
                             XSERIALIZATIONMETHODMSGPACK        ();
    virtual                 ~XSERIALIZATIONMETHODMSGPACK        ();

    virtual bool             Add                            (bool var, XCHAR* name = NULL);
    virtual bool             Add                            (char var, XCHAR* name = NULL);
    virtual bool             Add                            (int var, XCHAR* name = NULL);
    virtual bool             Add                            (float var, XCHAR* name = NULL);
    virtual bool             Add                            (double var, XCHAR* name = NULL);
    virtual bool             Add                            (long var, XCHAR* name = NULL);
    virtual bool             Add                            (long long var, XCHAR* name = NULL);

    virtual bool             Add                            (XBYTE var, XCHAR* name = NULL);
    virtual bool             Add                            (XWORD var, XCHAR* name = NULL);
    virtual bool             Add                            (XDWORD var, XCHAR* name = NULL);
    virtual bool             Add                            (XQWORD var, XCHAR* name = NULL);

    virtual bool             Add                            (XSTRING* var, XCHAR* name = NULL);
    virtual bool             Add                            (XBUFFER* var, XCHAR* name = NULL);
    virtual bool             Add                            (XVARIANT* var, XCHAR* name = NULL);

    virtual bool             AddStruct                      (XCHAR* name = NULL, bool open = false);
    virtual bool             AddArray                       (XDWORD nelements, XCHAR* name = NULL, bool open = false);

    virtual bool             Extract                        (bool& var, XCHAR* name = NULL);
    virtual bool             Extract                        (char& var, XCHAR* name = NULL);
    virtual bool             Extract                        (int& var, XCHAR* name = NULL);
    virtual bool             Extract                        (float& var, XCHAR* name = NULL);
    virtual bool             Extract                        (double& var, XCHAR* name = NULL);
    virtual bool             Extract                        (long& var, XCHAR* name = NULL);
    virtual bool             Extract                        (long long& var, XCHAR* name = NULL);

    virtual bool             Extract                        (XBYTE& var, XCHAR* name = NULL);
    virtual bool             Extract                        (XWORD& var, XCHAR* name = NULL);
    virtual bool             Extract                        (XDWORD& var, XCHAR* name = NULL);
    virtual bool             Extract                        (XQWORD& var, XCHAR* name = NULL);

    virtual bool             Extract                        (XSTRING& var, XCHAR* name = NULL);
    virtual bool             Extract                        (XBUFFER& var, XCHAR* name = NULL);
    virtual bool             Extract                        (XVARIANT& var, XCHAR* name = NULL);

    virtual bool             ExtractStruct                  (XCHAR* name = NULL);
    virtual bool             ExtractArray                   (XDWORD nelements, XCHAR* name = NULL);
    virtual bool             ExtractArrayElement            (XDWORD index, XCHAR* name = NULL, bool open = true);

    XBUFFER*                 GetBufferData                  ();
    void                     SetBufferData                  (XBUFFER* bufferdata);

    bool                     TryGetRootConsumedSize         (XBUFFER& in, XDWORD& consumed);

  private:

    bool                     CheckHandleActive              ();
    bool                     Flush                          ();
    bool                     EnsureDecoded                  ();
    void                     ResetWriteTree                 ();
    void                     ResetDecodeTree                ();

    XSERIALIZATIONMETHODMSGPACK_NODE*  GetWriteContainer    ();
    XSERIALIZATIONMETHODMSGPACK_NODE*  CreateNode           (XSERIALIZATIONMETHODMSGPACK_TYPE type);
    bool                     AddChildNode                   (XSERIALIZATIONMETHODMSGPACK_NODE* child, XCHAR* name);
    bool                     AddFieldNode                   (XSERIALIZATIONMETHODMSGPACK_NODE* field);
    bool                     OpenNestedContainer            (XCHAR* name, XSERIALIZATIONMETHODMSGPACK_TYPE containertype, bool open, XDWORD nelements = 0);

    XSERIALIZATIONMETHODMSGPACK_NODE*  FindField            (XCHAR* name);
    bool                     ExtractInteger                 (XCHAR* name, long long& value);

    bool                     EncodeNode                     (XSERIALIZATIONMETHODMSGPACK_NODE* node, XBUFFER& out);
    bool                     EncodeNil                      (XBUFFER& out);
    bool                     EncodeBool                     (bool value, XBUFFER& out);
    bool                     EncodeInteger                  (long long value, XBUFFER& out);
    bool                     EncodeFloat                    (float value, XBUFFER& out);
    bool                     EncodeDouble                   (double value, XBUFFER& out);
    bool                     EncodeString                   (XSTRING& value, XBUFFER& out);
    bool                     EncodeBinary                   (XBUFFER& value, XBUFFER& out);
    bool                     EncodeMapHeader                (XDWORD nelements, XBUFFER& out);
    bool                     EncodeArrayHeader              (XDWORD nelements, XBUFFER& out);
    bool                     EncodeRaw                      (XBYTE* data, XDWORD size, XBUFFER& out);

    bool                     DecodeNode                     (XBUFFER& in, XDWORD& position, XSERIALIZATIONMETHODMSGPACK_NODE*& node);
    bool                     ReadByte                       (XBUFFER& in, XDWORD& position, XBYTE& value);
    bool                     ReadBytes                      (XBUFFER& in, XDWORD& position, XBYTE* data, XDWORD size);
    bool                     ReadU16BE                      (XBUFFER& in, XDWORD& position, XWORD& value);
    bool                     ReadU32BE                      (XBUFFER& in, XDWORD& position, XDWORD& value);
    bool                     ReadU64BE                      (XBUFFER& in, XDWORD& position, XQWORD& value);

    void                     AddU16BE                       (XBUFFER& out, XWORD value);
    void                     AddU32BE                       (XBUFFER& out, XDWORD value);
    void                     AddU64BE                       (XBUFFER& out, XQWORD value);

    void                     Clean                          ();

    XBUFFER*                 bufferdata;

    XSERIALIZATIONMETHODMSGPACK_NODE*  write_root;
    XVECTOR<XSERIALIZATIONMETHODMSGPACK_NODE*>  write_stack;
    XVECTOR<XSTRING*>        write_names;
    XVECTOR<XDWORD>          write_types;
    XVECTOR<XDWORD>          write_arraycounts;

    XSERIALIZATIONMETHODMSGPACK_NODE*  decode_root;
    XSERIALIZATIONMETHODMSGPACK_NODE*  extract_current;
    XVECTOR<XSERIALIZATIONMETHODMSGPACK_NODE*>  extract_stack;
    bool                     decoded;
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/
