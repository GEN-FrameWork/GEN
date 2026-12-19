/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       XSerializationMethodBinary.h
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

#pragma once

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XBase.h"
#include "XString.h"
#include "XBuffer.h"
#include "XVector.h"

#include "XSerializationMethod.h"
#include "XBER.h"

/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

enum XSERIALIZATIONMETHODBINARY_TYPE
{
  XSERIALIZATIONMETHODBINARY_TYPE_UNKNOWN  = 0 ,
  XSERIALIZATIONMETHODBINARY_TYPE_BOOLEAN      ,
  XSERIALIZATIONMETHODBINARY_TYPE_INTEGER      ,
  XSERIALIZATIONMETHODBINARY_TYPE_FLOAT        ,
  XSERIALIZATIONMETHODBINARY_TYPE_DOUBLE       ,
  XSERIALIZATIONMETHODBINARY_TYPE_STRING       ,
  XSERIALIZATIONMETHODBINARY_TYPE_BUFFER       ,
  XSERIALIZATIONMETHODBINARY_TYPE_STRUCT       ,
  XSERIALIZATIONMETHODBINARY_TYPE_ARRAY        ,
  XSERIALIZATIONMETHODBINARY_TYPE_VARIANT
};

/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class XVARIANT;

class XSERIALIZATIONMETHODBINARY : public XSERIALIZATIONMETHOD
{
  public:
                             XSERIALIZATIONMETHODBINARY        ();
    virtual                 ~XSERIALIZATIONMETHODBINARY        ();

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

  private:

    bool                     CheckHandleActive              ();
    bool                     Flush                          ();
    bool                     EnsureDecoded                  ();
    void                     ResetWriteTree                 ();
    void                     ResetDecodeTree                ();

    XBER*                    GetWriteContainer              ();
    bool                     AddField                       (XCHAR* name, XSERIALIZATIONMETHODBINARY_TYPE type, XBUFFER& payload);
    bool                     CreateNameElement              (XBER& nameelement, XCHAR* name);
    bool                     CreateOctetElement             (XBER& octetelement, XBUFFER& payload);
    bool                     CreateIntegerElement           (XBER& integerelement, long long value);
    bool                     EncodeInteger                  (long long value, XBUFFER& payload);
    bool                     DecodeInteger                  (XBUFFER& payload, long long& value);

    XBER*                    FindField                      (XCHAR* name);
    bool                     GetFieldName                   (XBER* field, XSTRING& name);
    bool                     GetFieldType                   (XBER* field, XSERIALIZATIONMETHODBINARY_TYPE& type);
    bool                     GetFieldPayload                (XBER* field, XBUFFER& payload);
    bool                     ExtractInteger                 (XCHAR* name, long long& value);
    bool                     ExtractPayload                 (XCHAR* name, XSERIALIZATIONMETHODBINARY_TYPE expected, XBUFFER& payload);

    bool                     OpenNestedContainer            (XCHAR* name, XSERIALIZATIONMETHODBINARY_TYPE containertype, bool open, XDWORD nelements = 0);

    void                     Clean                          ();

    XBUFFER*                 bufferdata;

    XBER*                    write_root;
    XVECTOR<XBER*>           write_stack;
    XVECTOR<XSTRING*>        write_names;
    XVECTOR<XDWORD>          write_types;
    XVECTOR<XDWORD>          write_arraycounts;

    XBER*                    decode_root;
    XBER*                    extract_current;
    XVECTOR<XBER*>           extract_stack;
    XVECTOR<XBER*>           extract_owned;
    bool                     decoded;
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/
