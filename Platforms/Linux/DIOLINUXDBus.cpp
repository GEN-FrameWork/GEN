/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOLINUXDBus.cpp
* 
* @class      DIOLINUXDBUS
* @brief      LINUX Data Input/Output DBus class
* @ingroup    PLATFORM_LINUX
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

#include "DIOLINUXDBus.h"

#include <string.h>

#include "XFactory.h"
#include "XTrace.h"
#include "XThreadCollected.h"
#include "XSleep.h"
#include "XBuffer.h"

#include "DIOLINUXDBus_XEvent.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         static bool DIOLINUXDBUS_ConvertASCII(XCHAR* value, XBUFFER& charstr)
* @brief      Convert ASCII
* @ingroup    PLATFORM_LINUX
*
* @param[in]  value : value pointer to use.
* @param[in]  charstr : charstr reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
static bool DIOLINUXDBUS_ConvertASCII(XCHAR* value, XBUFFER& charstr)
{
  XSTRING text;

  if(!value) return false;

  text = value;
  text.ConvertToASCII(charstr);

  return charstr.GetPtrChar()?true:false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         static bool DIOLINUXDBUS_ReadVariantFromIter(DBusMessageIter* iter, XVARIANT& result)
* @brief      Read variant from iter
* @ingroup    PLATFORM_LINUX
*
* @param[in]  iter : iter pointer to use.
* @param[out]  result : result reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
static bool DIOLINUXDBUS_ReadVariantFromIter(DBusMessageIter* iter, XVARIANT& result)
{
  int type;

  if(!iter) return false;

  type = dbus_message_iter_get_arg_type(iter);

  switch(type)
    {
      case DBUS_TYPE_BOOLEAN        : { dbus_bool_t value = FALSE;
                                        dbus_message_iter_get_basic(iter, &value);
                                        result = (value?true:false);
                                        return true;
                                      }

      case DBUS_TYPE_BYTE           : { XBYTE value = 0;
                                        dbus_message_iter_get_basic(iter, &value);
                                        result = value;
                                        return true;
                                      }

      case DBUS_TYPE_INT16          : { dbus_int16_t value = 0;
                                        dbus_message_iter_get_basic(iter, &value);
                                        result = (int)value;
                                        return true;
                                      }

      case DBUS_TYPE_UINT16         : { dbus_uint16_t value = 0;
                                        dbus_message_iter_get_basic(iter, &value);
                                        result = (XDWORD)value;
                                        return true;
                                      }

      case DBUS_TYPE_INT32          : { dbus_int32_t value = 0;
                                        dbus_message_iter_get_basic(iter, &value);
                                        result = (int)value;
                                        return true;
                                      }

      case DBUS_TYPE_UINT32         : { dbus_uint32_t value = 0;
                                        dbus_message_iter_get_basic(iter, &value);
                                        result = (XDWORD)value;
                                        return true;
                                      }

      case DBUS_TYPE_STRING         :
      case DBUS_TYPE_OBJECT_PATH    : { char* value = NULL;
                                        dbus_message_iter_get_basic(iter, &value);
                                        if(!value) return false;
                                        result = value;
                                        return true;
                                      }

      case DBUS_TYPE_ARRAY          : { DBusMessageIter subiter;
                                        int               subtype;
                                        XBUFFER           buffer;

                                        dbus_message_iter_recurse(iter, &subiter);
                                        subtype = dbus_message_iter_get_arg_type(&subiter);

                                        if((subtype == DBUS_TYPE_BYTE) || ((subtype == DBUS_TYPE_INVALID) && (dbus_message_iter_get_element_type(iter) == DBUS_TYPE_BYTE)))
                                          {
                                            const XBYTE* data   = NULL;
                                            int          length = 0;

                                            dbus_message_iter_get_fixed_array(&subiter, &data, &length);
                                            if((data) && (length > 0)) buffer.Add((XBYTE*)data, (XDWORD)length);
                                            result = buffer;
                                            return true;
                                          }

                                        if((subtype == DBUS_TYPE_STRING) || (subtype == DBUS_TYPE_OBJECT_PATH) || (dbus_message_iter_get_element_type(iter) == DBUS_TYPE_STRING) || (dbus_message_iter_get_element_type(iter) == DBUS_TYPE_OBJECT_PATH))
                                          {
                                            result.SetAsMultiple();
                                            while(dbus_message_iter_get_arg_type(&subiter) != DBUS_TYPE_INVALID)
                                              {
                                                char*    value = NULL;
                                                XVARIANT item;

                                                dbus_message_iter_get_basic(&subiter, &value);
                                                if(value)
                                                  {
                                                    item = value;
                                                    result.Multiple_Add(item);
                                                  }

                                                dbus_message_iter_next(&subiter);
                                              }

                                            return true;
                                          }

                                        if((subtype == DBUS_TYPE_DICT_ENTRY) || ((subtype == DBUS_TYPE_INVALID) && (dbus_message_iter_get_element_type(iter) == DBUS_TYPE_DICT_ENTRY)))
                                          {
                                            result.SetAsMultiple();

                                            while(dbus_message_iter_get_arg_type(&subiter) == DBUS_TYPE_DICT_ENTRY)
                                              {
                                                DBusMessageIter entryiter;
                                                XVARIANT        key;
                                                XVARIANT        value;
                                                int             keytype;

                                                dbus_message_iter_recurse(&subiter, &entryiter);
                                                keytype = dbus_message_iter_get_arg_type(&entryiter);

                                                if((keytype == DBUS_TYPE_STRING) || (keytype == DBUS_TYPE_OBJECT_PATH))
                                                  {
                                                    char* keytext = NULL;
                                                    dbus_message_iter_get_basic(&entryiter, &keytext);
                                                    if(keytext) key = keytext;
                                                  }
                                                 else if(keytype == DBUS_TYPE_UINT16)
                                                  {
                                                    dbus_uint16_t keyvalue = 0;
                                                    dbus_message_iter_get_basic(&entryiter, &keyvalue);
                                                    key = (XDWORD)keyvalue;
                                                  }
                                                 else if(keytype == DBUS_TYPE_BYTE)
                                                  {
                                                    XBYTE keyvalue = 0;
                                                    dbus_message_iter_get_basic(&entryiter, &keyvalue);
                                                    key = keyvalue;
                                                  }
                                                 else if(keytype == DBUS_TYPE_UINT32)
                                                  {
                                                    dbus_uint32_t keyvalue = 0;
                                                    dbus_message_iter_get_basic(&entryiter, &keyvalue);
                                                    key = (XDWORD)keyvalue;
                                                  }

                                                dbus_message_iter_next(&entryiter);

                                                if(dbus_message_iter_get_arg_type(&entryiter) == DBUS_TYPE_VARIANT)
                                                  {
                                                    DBusMessageIter variantiter;
                                                    dbus_message_iter_recurse(&entryiter, &variantiter);
                                                    DIOLINUXDBUS_ReadVariantFromIter(&variantiter, value);
                                                  }
                                                 else
                                                  {
                                                    DIOLINUXDBUS_ReadVariantFromIter(&entryiter, value);
                                                  }

                                                result.Multiple_Add(key);
                                                result.Multiple_Add(value);

                                                dbus_message_iter_next(&subiter);
                                              }

                                            return true;
                                          }

                                        return false;
                                      }

      case DBUS_TYPE_VARIANT        : { DBusMessageIter subiter;
                                        dbus_message_iter_recurse(iter, &subiter);
                                        return DIOLINUXDBUS_ReadVariantFromIter(&subiter, result);
                                      }
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         static bool DIOLINUXDBUS_ReadPropertiesFromIter(DBusMessageIter* iter, DIOLINUXDBUS_PROPERTIES& properties)
* @brief      Read properties from iter
* @ingroup    PLATFORM_LINUX
*
* @param[in]  iter : iter pointer to use.
* @param[in]  properties : properties reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
static bool DIOLINUXDBUS_ReadPropertiesFromIter(DBusMessageIter* iter, DIOLINUXDBUS_PROPERTIES& properties)
{
  DBusMessageIter dictiter;

  if(!iter) return false;
  if(dbus_message_iter_get_arg_type(iter) != DBUS_TYPE_ARRAY) return false;

  dbus_message_iter_recurse(iter, &dictiter);

  while(dbus_message_iter_get_arg_type(&dictiter) == DBUS_TYPE_DICT_ENTRY)
    {
      DBusMessageIter entryiter;
      char*           key = NULL;
      XVARIANT        value;

      dbus_message_iter_recurse(&dictiter, &entryiter);

      if(dbus_message_iter_get_arg_type(&entryiter) != DBUS_TYPE_STRING)
        {
          dbus_message_iter_next(&dictiter);
          continue;
        }

      dbus_message_iter_get_basic(&entryiter, &key);
      dbus_message_iter_next(&entryiter);

      if(DIOLINUXDBUS_ReadVariantFromIter(&entryiter, value) && key)
        {
          XSTRING namestr;
          namestr = key;
          properties.Add(namestr, value);
        }

      dbus_message_iter_next(&dictiter);
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXDBUS_PROPERTIES::DIOLINUXDBUS_PROPERTIES()
* @brief      Constructor of class
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUS_PROPERTIES::DIOLINUXDBUS_PROPERTIES()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXDBUS_PROPERTIES::~DIOLINUXDBUS_PROPERTIES()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUS_PROPERTIES::~DIOLINUXDBUS_PROPERTIES()
{
  DeleteAll();
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_PROPERTIES::Add(XCHAR* name, XVARIANT& value)
* @brief      Add
* @ingroup    PLATFORM_LINUX
*
* @param[in]  name : name pointer to use.
* @param[in]  value : value reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_PROPERTIES::Add(XCHAR* name, XVARIANT& value)
{
  XSTRING namestr;

  if(!name) return false;

  namestr = name;

  return Add(namestr, value);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_PROPERTIES::Add(XSTRING& name, XVARIANT& value)
* @brief      Add
* @ingroup    PLATFORM_LINUX
*
* @param[in]  name : name reference.
* @param[in]  value : value reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_PROPERTIES::Add(XSTRING& name, XVARIANT& value)
{
  XSTRING*  namestr = NULL;
  XVARIANT* variant = NULL;
  int       index   = NOTFOUND;

  for(XDWORD c=0; c<names.GetSize(); c++)
    {
      if(names.Get(c) && (!names.Get(c)->Compare(name)))
        {
          index = (int)c;
          break;
        }
    }

  if(index != NOTFOUND)
    {
      variant = values.Get((XDWORD)index);
      if(variant) (*variant) = value;
      return variant?true:false;
    }

  namestr = GEN_NEW XSTRING();
  variant = GEN_NEW XVARIANT();
  if((!namestr) || (!variant))
    {
      GEN_DELETE namestr;
      GEN_DELETE variant;
      return false;
    }

  namestr->Set(name);
  (*variant) = value;

  names.Add(namestr);
  values.Add(variant);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_PROPERTIES::Get(XCHAR* name, XVARIANT& value)
* @brief      Get
* @ingroup    PLATFORM_LINUX
*
* @param[in]  name : name pointer to use.
* @param[out]  value : value reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_PROPERTIES::Get(XCHAR* name, XVARIANT& value)
{
  if(!name) return false;

  for(XDWORD c=0; c<names.GetSize(); c++)
    {
      if(names.Get(c) && (!names.Get(c)->Compare(name)))
        {
          if(!values.Get(c)) return false;
          value = (*values.Get(c));
          return true;
        }
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_PROPERTIES::Get(XSTRING& name, XVARIANT& value)
* @brief      Get
* @ingroup    PLATFORM_LINUX
*
* @param[out]  name : name reference.
* @param[out]  value : value reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_PROPERTIES::Get(XSTRING& name, XVARIANT& value)
{
  return Get(name.Get(), value);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_PROPERTIES::Get(XCHAR* name, XSTRING& value)
* @brief      Get
* @ingroup    PLATFORM_LINUX
*
* @param[in]  name : name pointer to use.
* @param[out]  value : value reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_PROPERTIES::Get(XCHAR* name, XSTRING& value)
{
  XVARIANT variant;

  if(!Get(name, variant)) return false;

  return variant.ToString(value);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_PROPERTIES::Get(XCHAR* name, bool& value)
* @brief      Get
* @ingroup    PLATFORM_LINUX
*
* @param[in]  name : name pointer to use.
* @param[out]  value : value reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_PROPERTIES::Get(XCHAR* name, bool& value)
{
  XVARIANT variant;

  if(!Get(name, variant)) return false;

  value = (bool)variant;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_PROPERTIES::Get(XCHAR* name, XDWORD& value)
* @brief      Get
* @ingroup    PLATFORM_LINUX
*
* @param[in]  name : name pointer to use.
* @param[out]  value : value reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_PROPERTIES::Get(XCHAR* name, XDWORD& value)
{
  XVARIANT variant;

  if(!Get(name, variant)) return false;

  value = (XDWORD)variant;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_PROPERTIES::Get(XCHAR* name, int& value)
* @brief      Get
* @ingroup    PLATFORM_LINUX
*
* @param[in]  name : name pointer to use.
* @param[out]  value : value reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_PROPERTIES::Get(XCHAR* name, int& value)
{
  XVARIANT variant;

  if(!Get(name, variant)) return false;

  value = (int)variant;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_PROPERTIES::Get(XCHAR* name, XBUFFER& value)
* @brief      Get
* @ingroup    PLATFORM_LINUX
*
* @param[in]  name : name pointer to use.
* @param[out]  value : value reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_PROPERTIES::Get(XCHAR* name, XBUFFER& value)
{
  XVARIANT variant;

  if(!Get(name, variant)) return false;
  if(variant.GetType() != XVARIANT_TYPE_BUFFER) return false;

  value = variant.operator XBUFFER();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_PROPERTIES::IsExist(XCHAR* name)
* @brief      Is exist
* @ingroup    PLATFORM_LINUX
*
* @param[in]  name : name pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_PROPERTIES::IsExist(XCHAR* name)
{
  XVARIANT variant;

  return Get(name, variant);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XDWORD DIOLINUXDBUS_PROPERTIES::GetSize()
* @brief      Get size
* @ingroup    PLATFORM_LINUX
*
* @return     XDWORD : Requested value.
*
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOLINUXDBUS_PROPERTIES::GetSize()
{
  return names.GetSize();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* DIOLINUXDBUS_PROPERTIES::GetName(XDWORD index)
* @brief      Get name
* @ingroup    PLATFORM_LINUX
*
* @param[in]  index : index value.
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOLINUXDBUS_PROPERTIES::GetName(XDWORD index)
{
  return names.Get(index);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XVARIANT* DIOLINUXDBUS_PROPERTIES::GetValue(XDWORD index)
* @brief      Get value
* @ingroup    PLATFORM_LINUX
*
* @param[in]  index : index value.
*
* @return     XVARIANT* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
XVARIANT* DIOLINUXDBUS_PROPERTIES::GetValue(XDWORD index)
{
  return values.Get(index);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_PROPERTIES::DeleteAll()
* @brief      Delete all
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_PROPERTIES::DeleteAll()
{
  names.DeleteContents();
  names.DeleteAll();
  values.DeleteContents();
  values.DeleteAll();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOLINUXDBUS_PROPERTIES::Clean()
* @brief      Clean
* @ingroup    PLATFORM_LINUX
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXDBUS_PROPERTIES::Clean()
{

}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXDBUS_INTERFACE::DIOLINUXDBUS_INTERFACE()
* @brief      Constructor of class
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUS_INTERFACE::DIOLINUXDBUS_INTERFACE()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXDBUS_INTERFACE::~DIOLINUXDBUS_INTERFACE()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUS_INTERFACE::~DIOLINUXDBUS_INTERFACE()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* DIOLINUXDBUS_INTERFACE::GetName()
* @brief      Get name
* @ingroup    PLATFORM_LINUX
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOLINUXDBUS_INTERFACE::GetName()
{
  return &name;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXDBUS_PROPERTIES* DIOLINUXDBUS_INTERFACE::GetProperties()
* @brief      Get properties
* @ingroup    PLATFORM_LINUX
*
* @return     DIOLINUXDBUS_PROPERTIES* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUS_PROPERTIES* DIOLINUXDBUS_INTERFACE::GetProperties()
{
  return &properties;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOLINUXDBUS_INTERFACE::Clean()
* @brief      Clean
* @ingroup    PLATFORM_LINUX
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXDBUS_INTERFACE::Clean()
{
  name.Empty();
  properties.DeleteAll();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXDBUS_MANAGEDOBJECT::DIOLINUXDBUS_MANAGEDOBJECT()
* @brief      Constructor of class
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUS_MANAGEDOBJECT::DIOLINUXDBUS_MANAGEDOBJECT()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXDBUS_MANAGEDOBJECT::~DIOLINUXDBUS_MANAGEDOBJECT()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUS_MANAGEDOBJECT::~DIOLINUXDBUS_MANAGEDOBJECT()
{
  DeleteAllInterfaces();
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* DIOLINUXDBUS_MANAGEDOBJECT::GetPath()
* @brief      Get path
* @ingroup    PLATFORM_LINUX
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOLINUXDBUS_MANAGEDOBJECT::GetPath()
{
  return &path;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XVECTOR<DIOLINUXDBUS_INTERFACE*>* DIOLINUXDBUS_MANAGEDOBJECT::GetInterfaces()
* @brief      Get interfaces
* @ingroup    PLATFORM_LINUX
*
* @return     XVECTOR<DIOLINUXDBUS_INTERFACE*>* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
XVECTOR<DIOLINUXDBUS_INTERFACE*>* DIOLINUXDBUS_MANAGEDOBJECT::GetInterfaces()
{
  return &interfaces;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXDBUS_INTERFACE* DIOLINUXDBUS_MANAGEDOBJECT::GetInterface(XCHAR* name)
* @brief      Get interface
* @ingroup    PLATFORM_LINUX
*
* @param[in]  name : name pointer to use.
*
* @return     DIOLINUXDBUS_INTERFACE* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUS_INTERFACE* DIOLINUXDBUS_MANAGEDOBJECT::GetInterface(XCHAR* name)
{
  if(!name) return NULL;

  for(XDWORD c=0; c<interfaces.GetSize(); c++)
    {
      DIOLINUXDBUS_INTERFACE* iface = interfaces.Get(c);
      if(iface && iface->GetName() && (!iface->GetName()->Compare(name))) return iface;
    }

  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXDBUS_PROPERTIES* DIOLINUXDBUS_MANAGEDOBJECT::GetProperties(XCHAR* iface)
* @brief      Get properties
* @ingroup    PLATFORM_LINUX
*
* @param[in]  iface : iface pointer to use.
*
* @return     DIOLINUXDBUS_PROPERTIES* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUS_PROPERTIES* DIOLINUXDBUS_MANAGEDOBJECT::GetProperties(XCHAR* iface)
{
  DIOLINUXDBUS_INTERFACE* interfaceobj = GetInterface(iface);
  if(!interfaceobj) return NULL;

  return interfaceobj->GetProperties();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_MANAGEDOBJECT::DeleteAllInterfaces()
* @brief      Delete all interfaces
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_MANAGEDOBJECT::DeleteAllInterfaces()
{
  interfaces.DeleteContents();
  interfaces.DeleteAll();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOLINUXDBUS_MANAGEDOBJECT::Clean()
* @brief      Clean
* @ingroup    PLATFORM_LINUX
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXDBUS_MANAGEDOBJECT::Clean()
{
  path.Empty();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXDBUS_MESSAGE::DIOLINUXDBUS_MESSAGE()
* @brief      Constructor of class
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUS_MESSAGE::DIOLINUXDBUS_MESSAGE()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXDBUS_MESSAGE::~DIOLINUXDBUS_MESSAGE()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUS_MESSAGE::~DIOLINUXDBUS_MESSAGE()
{
  Delete();
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* DIOLINUXDBUS_MESSAGE::GetDestination()
* @brief      Get destination
* @ingroup    PLATFORM_LINUX
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOLINUXDBUS_MESSAGE::GetDestination()
{
  return &destination;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* DIOLINUXDBUS_MESSAGE::GetPath()
* @brief      Get path
* @ingroup    PLATFORM_LINUX
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOLINUXDBUS_MESSAGE::GetPath()
{
  return &path;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* DIOLINUXDBUS_MESSAGE::GetIFace()
* @brief      Get interface
* @ingroup    PLATFORM_LINUX
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOLINUXDBUS_MESSAGE::GetIFace()
{
  return &iface;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* DIOLINUXDBUS_MESSAGE::GetMethod()
* @brief      Get method
* @ingroup    PLATFORM_LINUX
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOLINUXDBUS_MESSAGE::GetMethod()
{
  return &method;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* DIOLINUXDBUS_MESSAGE::GetSender()
* @brief      Get sender
* @ingroup    PLATFORM_LINUX
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOLINUXDBUS_MESSAGE::GetSender()
{
  return &sender;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_MESSAGE::Create()
* @brief      Create
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_MESSAGE::Create()
{
  XBUFFER _destination;
  XBUFFER _path;
  XBUFFER _iface;
  XBUFFER _method;

  Delete();

  if(destination.IsEmpty() || path.IsEmpty() || iface.IsEmpty() || method.IsEmpty()) return false;

  destination.ConvertToASCII(_destination);
  path.ConvertToASCII(_path);
  iface.ConvertToASCII(_iface);
  method.ConvertToASCII(_method);

  handler = dbus_message_new_method_call(_destination.GetPtrChar(), _path.GetPtrChar(), _iface.GetPtrChar(), _method.GetPtrChar());
  if(!handler)
    {
      XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[DBUS] ERROR: Unable to allocate memory for the message!"));
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_MESSAGE::CreateReturn(DBusMessage* call)
* @brief      Create return
* @ingroup    PLATFORM_LINUX
*
* @param[in]  call : call pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_MESSAGE::CreateReturn(DBusMessage* call)
{
  Delete();
  if(!call) return false;

  handler = dbus_message_new_method_return(call);

  return handler?true:false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_MESSAGE::CreateError(DBusMessage* call, XCHAR* errorname, XCHAR* errormessage)
* @brief      Create error
* @ingroup    PLATFORM_LINUX
*
* @param[in]  call : call pointer to use.
* @param[in]  errorname : errorname pointer to use.
* @param[in]  errormessage : errormessage pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_MESSAGE::CreateError(DBusMessage* call, XCHAR* errorname, XCHAR* errormessage)
{
  XBUFFER errornamechar;
  XBUFFER errormessagechar;

  Delete();
  if(!call) return false;

  DIOLINUXDBUS_ConvertASCII(errorname, errornamechar);
  DIOLINUXDBUS_ConvertASCII(errormessage, errormessagechar);

  handler = dbus_message_new_error(call, errornamechar.GetPtrChar(), errormessagechar.GetPtrChar());

  return handler?true:false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_MESSAGE::UpdateFromHandler()
* @brief      Update from handler
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_MESSAGE::UpdateFromHandler()
{
  const char* text;

  if(!handler) return false;

  text = dbus_message_get_path(handler);
  if(text) path = text;

  text = dbus_message_get_interface(handler);
  if(text) iface = text;

  text = dbus_message_get_member(handler);
  if(text) method = text;

  text = dbus_message_get_sender(handler);
  if(text) sender = text;

  text = dbus_message_get_destination(handler);
  if(text) destination = text;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DBusMessage* DIOLINUXDBUS_MESSAGE::GetHandler()
* @brief      Get handler
* @ingroup    PLATFORM_LINUX
*
* @return     DBusMessage* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
DBusMessage* DIOLINUXDBUS_MESSAGE::GetHandler()
{
  return handler;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_MESSAGE::SetHandler(DBusMessage* handler)
* @brief      Set handler
* @ingroup    PLATFORM_LINUX
*
* @param[in]  handler : handler pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_MESSAGE::SetHandler(DBusMessage* handler)
{
  if(this->handler && (this->handler != handler))
    {
      dbus_message_unref(this->handler);
    }

  this->handler = handler;

  if(this->handler) UpdateFromHandler();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_MESSAGE::Delete()
* @brief      Delete
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_MESSAGE::Delete()
{
  if(!handler) return false;

  dbus_message_unref(handler);
  handler = NULL;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_MESSAGE::GetResult(XDWORD& result)
* @brief      Get result
* @ingroup    PLATFORM_LINUX
*
* @param[out]  result : result reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_MESSAGE::GetResult(XDWORD& result)
{
  DBusError error;
  bool      status = false;

  result = 0;
  if(!handler) return false;

  dbus_error_init(&error);

  if(dbus_message_get_args(handler, &error, DBUS_TYPE_UINT32, &result, DBUS_TYPE_INVALID))
    {
      status = true;
    }
   else
    {
      DIOLINUXDBUS::TraceError(error);
    }

  dbus_error_free(&error);

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_MESSAGE::GetResult(XSTRING& result)
* @brief      Get result
* @ingroup    PLATFORM_LINUX
*
* @param[out]  result : result reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_MESSAGE::GetResult(XSTRING& result)
{
  const char* result_char = NULL;
  DBusError   error;
  bool        status = false;

  result.Empty();
  if(!handler) return false;

  dbus_error_init(&error);

  if(dbus_message_get_args(handler, &error, DBUS_TYPE_STRING, &result_char, DBUS_TYPE_INVALID))
    {
      status = true;
    }
   else
    {
      dbus_error_free(&error);
      dbus_error_init(&error);
      if(dbus_message_get_args(handler, &error, DBUS_TYPE_OBJECT_PATH, &result_char, DBUS_TYPE_INVALID)) status = true;
    }

  if(status && result_char)
    {
      result.Set(result_char);
    }
   else
    {
      DIOLINUXDBUS::TraceError(error);
    }

  dbus_error_free(&error);

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_MESSAGE::GetResult(XVECTOR<XSTRING*>& result)
* @brief      Get result
* @ingroup    PLATFORM_LINUX
*
* @param[out]  result : result pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_MESSAGE::GetResult(XVECTOR<XSTRING*>& result)
{
  const char** result_char = NULL;
  int          lenght      = 0;
  DBusError    error;
  bool         status      = false;

  if(!handler) return false;

  dbus_error_init(&error);

  if(dbus_message_get_args(handler, &error, DBUS_TYPE_ARRAY, DBUS_TYPE_OBJECT_PATH, &result_char, &lenght, DBUS_TYPE_INVALID))
    {
      status = true;
    }
   else
    {
      dbus_error_free(&error);
      dbus_error_init(&error);
      if(dbus_message_get_args(handler, &error, DBUS_TYPE_ARRAY, DBUS_TYPE_STRING, &result_char, &lenght, DBUS_TYPE_INVALID)) status = true;
    }

  if(status)
    {
      for(int c=0; c<lenght; c++)
        {
          XSTRING* string = GEN_NEW XSTRING();
          if(string)
            {
              string->Set(result_char[c]);
              result.Add(string);
            }
        }

      dbus_free_string_array((char**)result_char);
      status = true;
    }
   else
    {
      DIOLINUXDBUS::TraceError(error);
    }

  dbus_error_free(&error);

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_MESSAGE::GetResult(bool& result)
* @brief      Get result
* @ingroup    PLATFORM_LINUX
*
* @param[out]  result : result reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_MESSAGE::GetResult(bool& result)
{
  dbus_bool_t value = FALSE;
  DBusError   error;
  bool        status = false;

  result = false;
  if(!handler) return false;

  dbus_error_init(&error);

  if(dbus_message_get_args(handler, &error, DBUS_TYPE_BOOLEAN, &value, DBUS_TYPE_INVALID))
    {
      result = value?true:false;
      status = true;
    }
   else
    {
      DIOLINUXDBUS::TraceError(error);
    }

  dbus_error_free(&error);

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_MESSAGE::GetResult(int& result)
* @brief      Get result
* @ingroup    PLATFORM_LINUX
*
* @param[out]  result : result reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_MESSAGE::GetResult(int& result)
{
  DBusError error;
  bool      status = false;

  result = 0;
  if(!handler) return false;

  dbus_error_init(&error);

  if(dbus_message_get_args(handler, &error, DBUS_TYPE_INT16, &result, DBUS_TYPE_INVALID) ||
     dbus_message_get_args(handler, &error, DBUS_TYPE_INT32, &result, DBUS_TYPE_INVALID))
    {
      status = true;
    }
   else
    {
      DIOLINUXDBUS::TraceError(error);
    }

  dbus_error_free(&error);

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_MESSAGE::GetResult(XBUFFER& result)
* @brief      Get result
* @ingroup    PLATFORM_LINUX
*
* @param[out]  result : result reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_MESSAGE::GetResult(XBUFFER& result)
{
  DIOLINUXDBUS_ARGUMENTS arguments(false, this);

  result.Delete();

  return arguments.ReadBuffer(result);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOLINUXDBUS_MESSAGE::Clean()
* @brief      Clean
* @ingroup    PLATFORM_LINUX
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXDBUS_MESSAGE::Clean()
{
  handler = NULL;

  destination.Empty();
  path.Empty();
  iface.Empty();
  method.Empty();
  sender.Empty();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXDBUS_ARGUMENTS::DIOLINUXDBUS_ARGUMENTS(bool in, DIOLINUXDBUS_MESSAGE* message)
* @brief      Constructor of class
* @ingroup    PLATFORM_LINUX
*
* @param[in]  in : in value.
* @param[in]  message : message pointer to use.
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUS_ARGUMENTS::DIOLINUXDBUS_ARGUMENTS(bool in, DIOLINUXDBUS_MESSAGE* message)
{
  Clean();

  this->in      = in;
  this->message = message;

  if(message && message->GetHandler())
    {
      if(in)
        {
          dbus_message_iter_init_append(message->GetHandler(), &iter);
        }
       else
        {
          dbus_message_iter_init(message->GetHandler(), &iter);
        }
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXDBUS_ARGUMENTS::~DIOLINUXDBUS_ARGUMENTS()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUS_ARGUMENTS::~DIOLINUXDBUS_ARGUMENTS()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DBusMessageIter* DIOLINUXDBUS_ARGUMENTS::GetHandler()
* @brief      Get handler
* @ingroup    PLATFORM_LINUX
*
* @return     DBusMessageIter* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
DBusMessageIter* DIOLINUXDBUS_ARGUMENTS::GetHandler()
{
  return &iter;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int DIOLINUXDBUS_ARGUMENTS::GetArgType()
* @brief      Get arg type
* @ingroup    PLATFORM_LINUX
*
* @return     int : Requested value.
*
* --------------------------------------------------------------------------------------------------------------------*/
int DIOLINUXDBUS_ARGUMENTS::GetArgType()
{
  return dbus_message_iter_get_arg_type(&iter);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::Next()
* @brief      Next
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::Next()
{
  return dbus_message_iter_next(&iter)?true:false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::Recurse(DIOLINUXDBUS_ARGUMENTS& subarguments)
* @brief      Recurse
* @ingroup    PLATFORM_LINUX
*
* @param[in]  subarguments : subarguments reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::Recurse(DIOLINUXDBUS_ARGUMENTS& subarguments)
{
  dbus_message_iter_recurse(&iter, &subarguments.iter);
  subarguments.issubiterator = true;
  subarguments.in            = in;
  subarguments.message       = message;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::ConvertASCII(XCHAR* value, XBUFFER& charstr)
* @brief      Convert ASCII
* @ingroup    PLATFORM_LINUX
*
* @param[in]  value : value pointer to use.
* @param[in]  charstr : charstr reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::ConvertASCII(XCHAR* value, XBUFFER& charstr)
{
  return DIOLINUXDBUS_ConvertASCII(value, charstr);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::Append(bool value)
* @brief      Append
* @ingroup    PLATFORM_LINUX
*
* @param[in]  value : value value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::Append(bool value)
{
  dbus_bool_t _value = value?TRUE:FALSE;

  if(!in) return false;
  if(!message || !message->GetHandler()) return false;

  return dbus_message_append_args(message->GetHandler(), DBUS_TYPE_BOOLEAN, &_value, DBUS_TYPE_INVALID)?true:false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::Append(XCHAR* value)
* @brief      Append
* @ingroup    PLATFORM_LINUX
*
* @param[in]  value : value pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::Append(XCHAR* value)
{
  XBUFFER charstr;
  char*   charstr2;

  if(!in) return false;
  if(!message || !message->GetHandler()) return false;
  if(!ConvertASCII(value, charstr)) return false;

  charstr2 = charstr.GetPtrChar();

  return dbus_message_append_args(message->GetHandler(), DBUS_TYPE_STRING, &charstr2, DBUS_TYPE_INVALID)?true:false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::Append(XBYTE value)
* @brief      Append
* @ingroup    PLATFORM_LINUX
*
* @param[in]  value : value value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::Append(XBYTE value)
{
  if(!in) return false;
  if(!message || !message->GetHandler()) return false;

  return dbus_message_append_args(message->GetHandler(), DBUS_TYPE_BYTE, &value, DBUS_TYPE_INVALID)?true:false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::Append(XWORD value)
* @brief      Append
* @ingroup    PLATFORM_LINUX
*
* @param[in]  value : value value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::Append(XWORD value)
{
  dbus_uint16_t _value = value;

  if(!in) return false;
  if(!message || !message->GetHandler()) return false;

  return dbus_message_append_args(message->GetHandler(), DBUS_TYPE_UINT16, &_value, DBUS_TYPE_INVALID)?true:false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::Append(XDWORD value)
* @brief      Append
* @ingroup    PLATFORM_LINUX
*
* @param[in]  value : value value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::Append(XDWORD value)
{
  dbus_uint32_t _value = value;

  if(!in) return false;
  if(!message || !message->GetHandler()) return false;

  return dbus_message_append_args(message->GetHandler(), DBUS_TYPE_UINT32, &_value, DBUS_TYPE_INVALID)?true:false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::Append(int value)
* @brief      Append
* @ingroup    PLATFORM_LINUX
*
* @param[in]  value : value value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::Append(int value)
{
  dbus_int32_t _value = value;

  if(!in) return false;
  if(!message || !message->GetHandler()) return false;

  return dbus_message_append_args(message->GetHandler(), DBUS_TYPE_INT32, &_value, DBUS_TYPE_INVALID)?true:false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::AppendObjectPath(XCHAR* value)
* @brief      Append object path
* @ingroup    PLATFORM_LINUX
*
* @param[in]  value : value pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::AppendObjectPath(XCHAR* value)
{
  XBUFFER charstr;
  char*   charstr2;

  if(!in) return false;
  if(!message || !message->GetHandler()) return false;
  if(!ConvertASCII(value, charstr)) return false;

  charstr2 = charstr.GetPtrChar();

  return dbus_message_append_args(message->GetHandler(), DBUS_TYPE_OBJECT_PATH, &charstr2, DBUS_TYPE_INVALID)?true:false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::AppendBuffer(XBUFFER& value)
* @brief      Append buffer
* @ingroup    PLATFORM_LINUX
*
* @param[in]  value : value reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::AppendBuffer(XBUFFER& value)
{
  DBusMessageIter arrayiter;
  XBYTE*          data;
  int             size;

  if(!in) return false;
  if(!message || !message->GetHandler()) return false;

  if(!dbus_message_iter_open_container(&iter, DBUS_TYPE_ARRAY, DBUS_TYPE_BYTE_AS_STRING, &arrayiter)) return false;

  data = value.Get();
  size = (int)value.GetSize();
  if((data) && (size > 0))
    {
      if(!dbus_message_iter_append_fixed_array(&arrayiter, DBUS_TYPE_BYTE, &data, size))
        {
          dbus_message_iter_close_container(&iter, &arrayiter);
          return false;
        }
    }

  return dbus_message_iter_close_container(&iter, &arrayiter)?true:false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::AppendIterator(bool value)
* @brief      Append iterator
* @ingroup    PLATFORM_LINUX
*
* @param[in]  value : value value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::AppendIterator(bool value)
{
  dbus_bool_t _value = value?TRUE:FALSE;

  if(!in) return false;
  if(!message || !message->GetHandler()) return false;

  return dbus_message_iter_append_basic(&iter, DBUS_TYPE_BOOLEAN, &_value)?true:false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::AppendIterator(XCHAR* value)
* @brief      Append iterator
* @ingroup    PLATFORM_LINUX
*
* @param[in]  value : value pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::AppendIterator(XCHAR* value)
{
  XBUFFER charstr;
  char*   charstr2;

  if(!in) return false;
  if(!message || !message->GetHandler()) return false;
  if(!ConvertASCII(value, charstr)) return false;

  charstr2 = charstr.GetPtrChar();

  return dbus_message_iter_append_basic(&iter, DBUS_TYPE_STRING, &charstr2)?true:false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::AppendIterator(XBYTE value)
* @brief      Append iterator
* @ingroup    PLATFORM_LINUX
*
* @param[in]  value : value value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::AppendIterator(XBYTE value)
{
  if(!in) return false;
  return dbus_message_iter_append_basic(&iter, DBUS_TYPE_BYTE, &value)?true:false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::AppendIterator(XWORD value)
* @brief      Append iterator
* @ingroup    PLATFORM_LINUX
*
* @param[in]  value : value value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::AppendIterator(XWORD value)
{
  dbus_uint16_t _value = value;

  if(!in) return false;
  return dbus_message_iter_append_basic(&iter, DBUS_TYPE_UINT16, &_value)?true:false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::AppendIterator(XDWORD value)
* @brief      Append iterator
* @ingroup    PLATFORM_LINUX
*
* @param[in]  value : value value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::AppendIterator(XDWORD value)
{
  dbus_uint32_t _value = value;

  if(!in) return false;
  return dbus_message_iter_append_basic(&iter, DBUS_TYPE_UINT32, &_value)?true:false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::AppendIterator(int value)
* @brief      Append iterator
* @ingroup    PLATFORM_LINUX
*
* @param[in]  value : value value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::AppendIterator(int value)
{
  dbus_int32_t _value = value;

  if(!in) return false;
  return dbus_message_iter_append_basic(&iter, DBUS_TYPE_INT32, &_value)?true:false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::AppendIteratorObjectPath(XCHAR* value)
* @brief      Append iterator object path
* @ingroup    PLATFORM_LINUX
*
* @param[in]  value : value pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::AppendIteratorObjectPath(XCHAR* value)
{
  XBUFFER charstr;
  char*   charstr2;

  if(!in) return false;
  if(!ConvertASCII(value, charstr)) return false;

  charstr2 = charstr.GetPtrChar();

  return dbus_message_iter_append_basic(&iter, DBUS_TYPE_OBJECT_PATH, &charstr2)?true:false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::AppendIteratorBuffer(XBUFFER& value)
* @brief      Append iterator buffer
* @ingroup    PLATFORM_LINUX
*
* @param[in]  value : value reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::AppendIteratorBuffer(XBUFFER& value)
{
  return AppendBuffer(value);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::OpenContainer(int type, XCHAR* signature, DBusMessageIter& subiter)
* @brief      Open container
* @ingroup    PLATFORM_LINUX
*
* @param[in]  type : type value.
* @param[in]  signature : signature pointer to use.
* @param[in]  subiter : subiter reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::OpenContainer(int type, XCHAR* signature, DBusMessageIter& subiter)
{
  XBUFFER charstr;
  char*   signaturechar = NULL;

  if(!in) return false;

  if(signature)
    {
      ConvertASCII(signature, charstr);
      signaturechar = charstr.GetPtrChar();
    }

  return dbus_message_iter_open_container(&iter, type, signaturechar, &subiter)?true:false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::CloseContainer(DBusMessageIter& subiter)
* @brief      Close container
* @ingroup    PLATFORM_LINUX
*
* @param[in]  subiter : subiter reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::CloseContainer(DBusMessageIter& subiter)
{
  if(!in) return false;

  return dbus_message_iter_close_container(&iter, &subiter)?true:false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::AppendDictStringVariant(XCHAR* key, XVARIANT& value)
* @brief      Append dict string variant
* @ingroup    PLATFORM_LINUX
*
* @param[in]  key : key pointer to use.
* @param[in]  value : value reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::AppendDictStringVariant(XCHAR* key, XVARIANT& value)
{
  DBusMessageIter dictiter;
  DBusMessageIter variantiter;
  XBUFFER         keychar;
  XBUFFER         valuechar;
  char*           keyptr;
  char*           valueptr;
  const char*     signature = "s";

  if(!in) return false;
  if(!ConvertASCII(key, keychar)) return false;

  if(!dbus_message_iter_open_container(&iter, DBUS_TYPE_DICT_ENTRY, NULL, &dictiter)) return false;

  keyptr = keychar.GetPtrChar();
  if(!dbus_message_iter_append_basic(&dictiter, DBUS_TYPE_STRING, &keyptr))
    {
      dbus_message_iter_close_container(&iter, &dictiter);
      return false;
    }

  switch(value.GetType())
    {
      case XVARIANT_TYPE_BOOLEAN  : signature = "b";  break;
      case XVARIANT_TYPE_INTEGER  :
      case XVARIANT_TYPE_DWORD    : signature = "u";  break;
      case XVARIANT_TYPE_STRING   : signature = "s";  break;
      case XVARIANT_TYPE_BUFFER   : signature = "ay"; break;
      default                     : signature = "s";  break;
    }

  if(!dbus_message_iter_open_container(&dictiter, DBUS_TYPE_VARIANT, signature, &variantiter))
    {
      dbus_message_iter_close_container(&iter, &dictiter);
      return false;
    }

  switch(value.GetType())
    {
      case XVARIANT_TYPE_BOOLEAN  : { dbus_bool_t v = ((bool)value)?TRUE:FALSE;
                                      dbus_message_iter_append_basic(&variantiter, DBUS_TYPE_BOOLEAN, &v);
                                    }
                                    break;

      case XVARIANT_TYPE_INTEGER  :
      case XVARIANT_TYPE_DWORD    : { dbus_uint32_t v = (XDWORD)value;
                                      dbus_message_iter_append_basic(&variantiter, DBUS_TYPE_UINT32, &v);
                                    }
                                    break;

      case XVARIANT_TYPE_BUFFER   : { XBUFFER buffer = value.operator XBUFFER();
                                      XBYTE*  data   = buffer.Get();
                                      int     size   = (int)buffer.GetSize();
                                      DBusMessageIter arrayiter;
                                      dbus_message_iter_open_container(&variantiter, DBUS_TYPE_ARRAY, DBUS_TYPE_BYTE_AS_STRING, &arrayiter);
                                      if(data && size) dbus_message_iter_append_fixed_array(&arrayiter, DBUS_TYPE_BYTE, &data, size);
                                      dbus_message_iter_close_container(&variantiter, &arrayiter);
                                    }
                                    break;

      default                     : { XSTRING text;
                                      value.ToString(text);
                                      text.ConvertToASCII(valuechar);
                                      valueptr = valuechar.GetPtrChar();
                                      dbus_message_iter_append_basic(&variantiter, DBUS_TYPE_STRING, &valueptr);
                                    }
                                    break;
    }

  dbus_message_iter_close_container(&dictiter, &variantiter);
  dbus_message_iter_close_container(&iter, &dictiter);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::AppendDictStringString(XCHAR* key, XCHAR* value)
* @brief      Append dict string string
* @ingroup    PLATFORM_LINUX
*
* @param[in]  key : key pointer to use.
* @param[in]  value : value pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::AppendDictStringString(XCHAR* key, XCHAR* value)
{
  XVARIANT variant;

  variant = value;

  return AppendDictStringVariant(key, variant);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::ReadBoolean(bool& value)
* @brief      Read boolean
* @ingroup    PLATFORM_LINUX
*
* @param[out]  value : value reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::ReadBoolean(bool& value)
{
  dbus_bool_t _value = FALSE;

  value = false;
  if(dbus_message_iter_get_arg_type(&iter) != DBUS_TYPE_BOOLEAN) return false;

  dbus_message_iter_get_basic(&iter, &_value);
  value = _value?true:false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::ReadByte(XBYTE& value)
* @brief      Read byte
* @ingroup    PLATFORM_LINUX
*
* @param[out]  value : value reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::ReadByte(XBYTE& value)
{
  value = 0;
  if(dbus_message_iter_get_arg_type(&iter) != DBUS_TYPE_BYTE) return false;

  dbus_message_iter_get_basic(&iter, &value);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::ReadInt16(int& value)
* @brief      Read int16
* @ingroup    PLATFORM_LINUX
*
* @param[out]  value : value reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::ReadInt16(int& value)
{
  dbus_int16_t _value = 0;

  value = 0;
  if(dbus_message_iter_get_arg_type(&iter) != DBUS_TYPE_INT16) return false;

  dbus_message_iter_get_basic(&iter, &_value);
  value = (int)_value;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::ReadUInt16(XWORD& value)
* @brief      Read uint16
* @ingroup    PLATFORM_LINUX
*
* @param[out]  value : value reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::ReadUInt16(XWORD& value)
{
  dbus_uint16_t _value = 0;

  value = 0;
  if(dbus_message_iter_get_arg_type(&iter) != DBUS_TYPE_UINT16) return false;

  dbus_message_iter_get_basic(&iter, &_value);
  value = (XWORD)_value;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::ReadInt32(int& value)
* @brief      Read int32
* @ingroup    PLATFORM_LINUX
*
* @param[out]  value : value reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::ReadInt32(int& value)
{
  dbus_int32_t _value = 0;

  value = 0;
  if(dbus_message_iter_get_arg_type(&iter) != DBUS_TYPE_INT32) return false;

  dbus_message_iter_get_basic(&iter, &_value);
  value = (int)_value;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::ReadUInt32(XDWORD& value)
* @brief      Read uint32
* @ingroup    PLATFORM_LINUX
*
* @param[out]  value : value reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::ReadUInt32(XDWORD& value)
{
  dbus_uint32_t _value = 0;

  value = 0;
  if(dbus_message_iter_get_arg_type(&iter) != DBUS_TYPE_UINT32) return false;

  dbus_message_iter_get_basic(&iter, &_value);
  value = (XDWORD)_value;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::ReadString(XSTRING& value)
* @brief      Read string
* @ingroup    PLATFORM_LINUX
*
* @param[out]  value : value reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::ReadString(XSTRING& value)
{
  char* text = NULL;
  int   type = dbus_message_iter_get_arg_type(&iter);

  value.Empty();
  if((type != DBUS_TYPE_STRING) && (type != DBUS_TYPE_OBJECT_PATH)) return false;

  dbus_message_iter_get_basic(&iter, &text);
  if(!text) return false;

  value = text;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::ReadObjectPath(XSTRING& value)
* @brief      Read object path
* @ingroup    PLATFORM_LINUX
*
* @param[out]  value : value reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::ReadObjectPath(XSTRING& value)
{
  return ReadString(value);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::ReadBuffer(XBUFFER& value)
* @brief      Read buffer
* @ingroup    PLATFORM_LINUX
*
* @param[out]  value : value reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::ReadBuffer(XBUFFER& value)
{
  DBusMessageIter subiter;
  const XBYTE*    data   = NULL;
  int             length = 0;

  value.Delete();

  if(dbus_message_iter_get_arg_type(&iter) == DBUS_TYPE_VARIANT)
    {
      dbus_message_iter_recurse(&iter, &subiter);
      if(dbus_message_iter_get_arg_type(&subiter) != DBUS_TYPE_ARRAY) return false;
      dbus_message_iter_recurse(&subiter, &subiter);
    }
   else
    {
      if(dbus_message_iter_get_arg_type(&iter) != DBUS_TYPE_ARRAY) return false;
      dbus_message_iter_recurse(&iter, &subiter);
    }

  if(dbus_message_iter_get_element_type(&iter) != DBUS_TYPE_BYTE && dbus_message_iter_get_arg_type(&subiter) != DBUS_TYPE_BYTE && dbus_message_iter_get_arg_type(&subiter) != DBUS_TYPE_INVALID)
    {
      return false;
    }

  dbus_message_iter_get_fixed_array(&subiter, &data, &length);
  if(data && length) value.Add((XBYTE*)data, (XDWORD)length);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::ReadStringArray(XVECTOR<XSTRING*>& result)
* @brief      Read string array
* @ingroup    PLATFORM_LINUX
*
* @param[out]  result : result pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::ReadStringArray(XVECTOR<XSTRING*>& result)
{
  DBusMessageIter subiter;

  if(dbus_message_iter_get_arg_type(&iter) != DBUS_TYPE_ARRAY) return false;

  dbus_message_iter_recurse(&iter, &subiter);

  while(dbus_message_iter_get_arg_type(&subiter) != DBUS_TYPE_INVALID)
    {
      char*    text   = NULL;
      XSTRING* string = GEN_NEW XSTRING();

      dbus_message_iter_get_basic(&subiter, &text);
      if(string)
        {
          if(text) string->Set(text);
          result.Add(string);
        }

      dbus_message_iter_next(&subiter);
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::ReadVariant(XVARIANT& result)
* @brief      Read variant
* @ingroup    PLATFORM_LINUX
*
* @param[out]  result : result reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::ReadVariant(XVARIANT& result)
{
  return DIOLINUXDBUS_ReadVariantFromIter(&iter, result);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::ReadProperties(DIOLINUXDBUS_PROPERTIES& properties)
* @brief      Read properties
* @ingroup    PLATFORM_LINUX
*
* @param[out]  properties : properties reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::ReadProperties(DIOLINUXDBUS_PROPERTIES& properties)
{
  return DIOLINUXDBUS_ReadPropertiesFromIter(&iter, properties);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS_ARGUMENTS::GetResultInteractor(XVARIANT& result)
* @brief      Get result interactor
* @ingroup    PLATFORM_LINUX
*
* @param[out]  result : result reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS_ARGUMENTS::GetResultInteractor(XVARIANT& result)
{
  DBusMessageIter iter_variant;
  bool            status = false;

  if(in) return false;
  if(!message || !message->GetHandler()) return false;
  if(dbus_message_iter_get_arg_type(&iter) != DBUS_TYPE_VARIANT) return false;

  dbus_message_iter_recurse(&iter, &iter_variant);

  switch(dbus_message_iter_get_arg_type(&iter_variant))
    {
      case DBUS_TYPE_UINT32         : { XDWORD value = 0;
                                        dbus_message_iter_get_basic(&iter_variant, &value);
                                        result = value;
                                        status = true;
                                      }
                                      break;

      case DBUS_TYPE_STRING         :
      case DBUS_TYPE_OBJECT_PATH    : { char* value_str_ptr = NULL;
                                        dbus_message_iter_get_basic(&iter_variant, &value_str_ptr);
                                        if(value_str_ptr)
                                          {
                                            result = value_str_ptr;
                                            status = true;
                                          }
                                      }
                                      break;

      default                       : status = DIOLINUXDBUS_ReadVariantFromIter(&iter_variant, result);
                                      break;
    }

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOLINUXDBUS_ARGUMENTS::Clean()
* @brief      Clean
* @ingroup    PLATFORM_LINUX
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXDBUS_ARGUMENTS::Clean()
{
  in             = false;
  message        = NULL;
  issubiterator  = false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXDBUS_SIGNAL::DIOLINUXDBUS_SIGNAL()
* @brief      Constructor of class
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUS_SIGNAL::DIOLINUXDBUS_SIGNAL()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXDBUS_SIGNAL::~DIOLINUXDBUS_SIGNAL()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUS_SIGNAL::~DIOLINUXDBUS_SIGNAL()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* DIOLINUXDBUS_SIGNAL::GetType()
* @brief      Get type
* @ingroup    PLATFORM_LINUX
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOLINUXDBUS_SIGNAL::GetType()
{
  return &type;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* DIOLINUXDBUS_SIGNAL::GetName()
* @brief      Get name
* @ingroup    PLATFORM_LINUX
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOLINUXDBUS_SIGNAL::GetName()
{
  return &name;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* DIOLINUXDBUS_SIGNAL::GetMatch()
* @brief      Get match
* @ingroup    PLATFORM_LINUX
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOLINUXDBUS_SIGNAL::GetMatch()
{
  return &match;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOLINUXDBUS_SIGNAL::Clean()
* @brief      Clean
* @ingroup    PLATFORM_LINUX
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXDBUS_SIGNAL::Clean()
{
  type.Empty();
  name.Empty();
  match.Empty();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXDBUS_OBJECT::DIOLINUXDBUS_OBJECT()
* @brief      Constructor of class
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUS_OBJECT::DIOLINUXDBUS_OBJECT()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXDBUS_OBJECT::~DIOLINUXDBUS_OBJECT()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUS_OBJECT::~DIOLINUXDBUS_OBJECT()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* DIOLINUXDBUS_OBJECT::GetPath()
* @brief      Get path
* @ingroup    PLATFORM_LINUX
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOLINUXDBUS_OBJECT::GetPath()
{
  return &path;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXDBUS_METHODHANDLER* DIOLINUXDBUS_OBJECT::GetHandler()
* @brief      Get handler
* @ingroup    PLATFORM_LINUX
*
* @return     DIOLINUXDBUS_METHODHANDLER* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUS_METHODHANDLER* DIOLINUXDBUS_OBJECT::GetHandler()
{
  return handler;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOLINUXDBUS_OBJECT::SetHandler(DIOLINUXDBUS_METHODHANDLER* handler)
* @brief      Set handler
* @ingroup    PLATFORM_LINUX
*
* @param[in]  handler : handler pointer to use.
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXDBUS_OBJECT::SetHandler(DIOLINUXDBUS_METHODHANDLER* handler)
{
  this->handler = handler;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOLINUXDBUS_OBJECT::Clean()
* @brief      Clean
* @ingroup    PLATFORM_LINUX
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXDBUS_OBJECT::Clean()
{
  path.Empty();
  handler = NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXDBUS::DIOLINUXDBUS()
* @brief      Constructor of class
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUS::DIOLINUXDBUS()
{
  Clean();

  RegisterEvent(DIOLINUXDBUS_XEVENT_TYPE_SIGNAL);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXDBUS::~DIOLINUXDBUS()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUS::~DIOLINUXDBUS()
{
  End();

  DeRegisterEvent(DIOLINUXDBUS_XEVENT_TYPE_SIGNAL);

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS::Lock()
* @brief      Lock
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS::Lock()
{
  if(!xmutex) return false;

  return xmutex->Lock();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS::UnLock()
* @brief      Unlock
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS::UnLock()
{
  if(!xmutex) return false;

  return xmutex->UnLock();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS::Ini(DBusBusType type)
* @brief      Ini
* @ingroup    PLATFORM_LINUX
*
* @param[in]  type : type value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS::Ini(DBusBusType type)
{
  DBusError error;

  End();

  if(!dbus_threads_init_default()) return false;

  xmutex = GEN_XFACTORY.Create_Mutex();
  if(!xmutex) return false;

  this->type = type;

  dbus_error_init(&error);

  connection = dbus_bus_get_private(type, &error);
  if(!connection)
    {
      DIOLINUXDBUS::TraceError(error);
      End();
      return false;
    }

  dbus_error_free(&error);

  dbus_connection_set_exit_on_disconnect(connection, FALSE);

  if(dbus_bus_get_unique_name(connection)) connection_name = dbus_bus_get_unique_name(connection);

  XTRACE_PRINTCOLOR(XTRACE_COLOR_GREEN, NL("[DBUS] Ini connection [%08X] %s ... "), connection, connection_name.Get());

  thread_signals = CREATEXTHREAD(XTHREADGROUPID_DIOLINUXDBUS, NL("DIOLINUXDBUS::Ini"), Thread_Signals, (void*)this);
  if(!thread_signals)
    {
      End();
      return false;
    }

  if(!thread_signals->Ini())
    {
      End();
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS::IsConnected()
* @brief      Is connected
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS::IsConnected()
{
  bool status = false;

  Lock();

  if(connection && dbus_connection_get_is_connected(connection)) status = true;

  UnLock();

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS::NameHasOwner(XCHAR* name, bool& result)
* @brief      Name has owner
* @ingroup    PLATFORM_LINUX
*
* @param[in]  name : name pointer to use.
* @param[out]  result : result reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS::NameHasOwner(XCHAR* name, bool& result)
{
  DIOLINUXDBUS_MESSAGE message;
  DIOLINUXDBUS_MESSAGE reply;
  bool                 status = false;

  result = false;

  if(!name) return false;

  message.GetDestination()->Set(NL("org.freedesktop.DBus"));
  message.GetPath()->Set(NL("/org/freedesktop/DBus"));
  message.GetIFace()->Set(NL("org.freedesktop.DBus"));
  message.GetMethod()->Set(NL("NameHasOwner"));

  if(!message.Create()) return false;

  DIOLINUXDBUS_ARGUMENTS arguments(true, &message);
  arguments.AppendIterator(name);

  status = CallMethod(message, reply);
  if(status) status = reply.GetResult(result);

  reply.Delete();
  message.Delete();

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DBusConnection* DIOLINUXDBUS::GetConnection()
* @brief      Get connection
* @ingroup    PLATFORM_LINUX
*
* @return     DBusConnection* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
DBusConnection* DIOLINUXDBUS::GetConnection()
{
  return connection;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* DIOLINUXDBUS::GetConnectionName()
* @brief      Get connection name
* @ingroup    PLATFORM_LINUX
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOLINUXDBUS::GetConnectionName()
{
  return &connection_name;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS::CallMethod(DIOLINUXDBUS_MESSAGE& message, DIOLINUXDBUS_MESSAGE& reply)
* @brief      Call method
* @ingroup    PLATFORM_LINUX
*
* @param[in]  message : message reference.
* @param[in]  reply : reply reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS::CallMethod(DIOLINUXDBUS_MESSAGE& message, DIOLINUXDBUS_MESSAGE& reply)
{
  DBusMessage* _reply = NULL;
  DBusError    error;
  bool         status = false;

  dbus_error_init(&error);

  if(!message.GetHandler()) return false;

  Lock();

  if(!connection)
    {
      UnLock();
      XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[DBUS] Connection invalid! "));
      dbus_error_free(&error);
      return false;
    }

  _reply = dbus_connection_send_with_reply_and_block(connection, message.GetHandler(), DBUS_TIMEOUT_USE_DEFAULT, &error);

  UnLock();

  if(_reply)
    {
      reply.SetHandler(_reply);
      status = true;
    }
   else
    {
      DIOLINUXDBUS::TraceError(error);
    }

  dbus_error_free(&error);

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS::Send(DIOLINUXDBUS_MESSAGE& message)
* @brief      Send
* @ingroup    PLATFORM_LINUX
*
* @param[in]  message : message reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS::Send(DIOLINUXDBUS_MESSAGE& message)
{
  dbus_uint32_t serial = 0;
  bool          status = false;

  if(!message.GetHandler()) return false;

  Lock();

  if(connection) status = dbus_connection_send(connection, message.GetHandler(), &serial)?true:false;
  if(status) dbus_connection_flush(connection);

  UnLock();

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS::Properties_Get(XCHAR* destination, XCHAR* path, XCHAR* iface, XCHAR* name, XVARIANT& result)
* @brief      Properties get
* @ingroup    PLATFORM_LINUX
*
* @param[in]  destination : destination pointer to use.
* @param[in]  path : path pointer to use.
* @param[in]  iface : iface pointer to use.
* @param[in]  name : name pointer to use.
* @param[out]  result : result reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS::Properties_Get(XCHAR* destination, XCHAR* path, XCHAR* iface, XCHAR* name, XVARIANT& result)
{
  DIOLINUXDBUS_MESSAGE   message;
  DIOLINUXDBUS_MESSAGE   reply;
  bool                   status = false;

  if((!destination) || (!path) || (!iface) || (!name)) return false;

  message.GetDestination()->Set(destination);
  message.GetPath()->Set(path);
  message.GetIFace()->Set(DIOLINUXDBUS_IFACE_PROPERTIES);
  message.GetMethod()->Set(NL("Get"));

  if(!message.Create()) return false;

  DIOLINUXDBUS_ARGUMENTS arguments(true, &message);
  arguments.AppendIterator(iface);
  arguments.AppendIterator(name);

  status = CallMethod(message, reply);
  if(status)
    {
      DIOLINUXDBUS_ARGUMENTS argumentsout(false, &reply);
      status = argumentsout.GetResultInteractor(result);
    }

  reply.Delete();
  message.Delete();

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS::Properties_GetAll(XCHAR* destination, XCHAR* path, XCHAR* iface, DIOLINUXDBUS_PROPERTIES& properties)
* @brief      Properties get all
* @ingroup    PLATFORM_LINUX
*
* @param[in]  destination : destination pointer to use.
* @param[in]  path : path pointer to use.
* @param[in]  iface : iface pointer to use.
* @param[in]  properties : properties reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS::Properties_GetAll(XCHAR* destination, XCHAR* path, XCHAR* iface, DIOLINUXDBUS_PROPERTIES& properties)
{
  DIOLINUXDBUS_MESSAGE message;
  DIOLINUXDBUS_MESSAGE reply;
  bool                 status = false;

  properties.DeleteAll();

  if((!destination) || (!path) || (!iface)) return false;

  message.GetDestination()->Set(destination);
  message.GetPath()->Set(path);
  message.GetIFace()->Set(DIOLINUXDBUS_IFACE_PROPERTIES);
  message.GetMethod()->Set(NL("GetAll"));

  if(!message.Create()) return false;

  DIOLINUXDBUS_ARGUMENTS arguments(true, &message);
  arguments.AppendIterator(iface);

  status = CallMethod(message, reply);
  if(status)
    {
      DIOLINUXDBUS_ARGUMENTS argumentsout(false, &reply);
      status = argumentsout.ReadProperties(properties);
    }

  reply.Delete();
  message.Delete();

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS::Properties_Set(XCHAR* destination, XCHAR* path, XCHAR* iface, XCHAR* name, XVARIANT& value)
* @brief      Properties set
* @ingroup    PLATFORM_LINUX
*
* @param[in]  destination : destination pointer to use.
* @param[in]  path : path pointer to use.
* @param[in]  iface : iface pointer to use.
* @param[in]  name : name pointer to use.
* @param[in]  value : value reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS::Properties_Set(XCHAR* destination, XCHAR* path, XCHAR* iface, XCHAR* name, XVARIANT& value)
{
  DIOLINUXDBUS_MESSAGE message;
  DIOLINUXDBUS_MESSAGE reply;
  bool                 status = false;
  DBusMessageIter      variantiter;
  const char*          signature = "s";
  XBUFFER              valuechar;
  char*                valueptr;

  if((!destination) || (!path) || (!iface) || (!name)) return false;

  message.GetDestination()->Set(destination);
  message.GetPath()->Set(path);
  message.GetIFace()->Set(DIOLINUXDBUS_IFACE_PROPERTIES);
  message.GetMethod()->Set(NL("Set"));

  if(!message.Create()) return false;

  DIOLINUXDBUS_ARGUMENTS arguments(true, &message);
  arguments.AppendIterator(iface);
  arguments.AppendIterator(name);

  switch(value.GetType())
    {
      case XVARIANT_TYPE_BOOLEAN  : signature = "b";  break;
      case XVARIANT_TYPE_INTEGER  :
      case XVARIANT_TYPE_DWORD    : signature = "u";  break;
      default                     : signature = "s";  break;
    }

  dbus_message_iter_open_container(arguments.GetHandler(), DBUS_TYPE_VARIANT, signature, &variantiter);

  switch(value.GetType())
    {
      case XVARIANT_TYPE_BOOLEAN  : { dbus_bool_t v = ((bool)value)?TRUE:FALSE;
                                      dbus_message_iter_append_basic(&variantiter, DBUS_TYPE_BOOLEAN, &v);
                                    }
                                    break;

      case XVARIANT_TYPE_INTEGER  :
      case XVARIANT_TYPE_DWORD    : { dbus_uint32_t v = (XDWORD)value;
                                      dbus_message_iter_append_basic(&variantiter, DBUS_TYPE_UINT32, &v);
                                    }
                                    break;

      default                     : { XSTRING text;
                                      value.ToString(text);
                                      text.ConvertToASCII(valuechar);
                                      valueptr = valuechar.GetPtrChar();
                                      dbus_message_iter_append_basic(&variantiter, DBUS_TYPE_STRING, &valueptr);
                                    }
                                    break;
    }

  dbus_message_iter_close_container(arguments.GetHandler(), &variantiter);

  status = CallMethod(message, reply);

  reply.Delete();
  message.Delete();

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS::ObjectManager_GetManagedObjects(XCHAR* destination, XCHAR* path, XVECTOR<DIOLINUXDBUS_MANAGEDOBJECT*>* objects)
* @brief      Object manager get managed objects
* @ingroup    PLATFORM_LINUX
*
* @param[in]  destination : destination pointer to use.
* @param[in]  path : path pointer to use.
* @param[in]  objects : objects pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS::ObjectManager_GetManagedObjects(XCHAR* destination, XCHAR* path, XVECTOR<DIOLINUXDBUS_MANAGEDOBJECT*>* objects)
{
  DIOLINUXDBUS_MESSAGE message;
  DIOLINUXDBUS_MESSAGE reply;
  bool                 status = false;

  if((!destination) || (!path) || (!objects)) return false;

  message.GetDestination()->Set(destination);
  message.GetPath()->Set(path);
  message.GetIFace()->Set(DIOLINUXDBUS_IFACE_OBJECTMANAGER);
  message.GetMethod()->Set(NL("GetManagedObjects"));

  if(!message.Create()) return false;

  status = CallMethod(message, reply);
  if(status) status = ParseManagedObjects(reply, objects);

  reply.Delete();
  message.Delete();

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS::ParseManagedObjects(DIOLINUXDBUS_MESSAGE& reply, XVECTOR<DIOLINUXDBUS_MANAGEDOBJECT*>* objects)
* @brief      Parse managed objects
* @ingroup    PLATFORM_LINUX
*
* @param[in]  reply : reply reference.
* @param[in]  objects : objects pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS::ParseManagedObjects(DIOLINUXDBUS_MESSAGE& reply, XVECTOR<DIOLINUXDBUS_MANAGEDOBJECT*>* objects)
{
  DIOLINUXDBUS_ARGUMENTS arguments(false, &reply);
  DBusMessageIter*       iter;
  DBusMessageIter        objectiter;

  if(!objects) return false;
  if(!reply.GetHandler()) return false;

  iter = arguments.GetHandler();
  if(dbus_message_iter_get_arg_type(iter) != DBUS_TYPE_ARRAY) return false;

  dbus_message_iter_recurse(iter, &objectiter);

  while(dbus_message_iter_get_arg_type(&objectiter) == DBUS_TYPE_DICT_ENTRY)
    {
      DBusMessageIter             entryiter;
      DBusMessageIter             ifaceiter;
      char*                       path = NULL;
      DIOLINUXDBUS_MANAGEDOBJECT* object = GEN_NEW DIOLINUXDBUS_MANAGEDOBJECT();

      dbus_message_iter_recurse(&objectiter, &entryiter);
      if(dbus_message_iter_get_arg_type(&entryiter) == DBUS_TYPE_OBJECT_PATH)
        {
          dbus_message_iter_get_basic(&entryiter, &path);
          if(object && path) object->GetPath()->Set(path);
        }

      dbus_message_iter_next(&entryiter);
      if(object && (dbus_message_iter_get_arg_type(&entryiter) == DBUS_TYPE_ARRAY))
        {
          dbus_message_iter_recurse(&entryiter, &ifaceiter);

          while(dbus_message_iter_get_arg_type(&ifaceiter) == DBUS_TYPE_DICT_ENTRY)
            {
              DBusMessageIter         ifaceentry;
              char*                   ifacename = NULL;
              DIOLINUXDBUS_INTERFACE* ifaceobj  = GEN_NEW DIOLINUXDBUS_INTERFACE();

              dbus_message_iter_recurse(&ifaceiter, &ifaceentry);
              if(dbus_message_iter_get_arg_type(&ifaceentry) == DBUS_TYPE_STRING)
                {
                  dbus_message_iter_get_basic(&ifaceentry, &ifacename);
                  if(ifaceobj && ifacename) ifaceobj->GetName()->Set(ifacename);
                }

              dbus_message_iter_next(&ifaceentry);
              if(ifaceobj) DIOLINUXDBUS_ReadPropertiesFromIter(&ifaceentry, (*ifaceobj->GetProperties()));
              if(ifaceobj) object->GetInterfaces()->Add(ifaceobj);

              dbus_message_iter_next(&ifaceiter);
            }
        }

      if(object) objects->Add(object);

      dbus_message_iter_next(&objectiter);
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS::ParseInterfacesAdded(DIOLINUXDBUS_MESSAGE& message, DIOLINUXDBUS_MANAGEDOBJECT& object)
* @brief      Parse interfaces added
* @ingroup    PLATFORM_LINUX
*
* @param[in]  message : message reference.
* @param[out]  object : object reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS::ParseInterfacesAdded(DIOLINUXDBUS_MESSAGE& message, DIOLINUXDBUS_MANAGEDOBJECT& object)
{
  DIOLINUXDBUS_ARGUMENTS arguments(false, &message);
  XSTRING                path;
  DBusMessageIter        ifaceiter;

  object.DeleteAllInterfaces();
  object.GetPath()->Empty();

  if(!arguments.ReadObjectPath(path)) return false;

  object.GetPath()->Set(path);
  arguments.Next();

  if(arguments.GetArgType() != DBUS_TYPE_ARRAY) return false;

  dbus_message_iter_recurse(arguments.GetHandler(), &ifaceiter);

  while(dbus_message_iter_get_arg_type(&ifaceiter) == DBUS_TYPE_DICT_ENTRY)
    {
      DBusMessageIter         ifaceentry;
      char*                   ifacename = NULL;
      DIOLINUXDBUS_INTERFACE* ifaceobj  = GEN_NEW DIOLINUXDBUS_INTERFACE();

      dbus_message_iter_recurse(&ifaceiter, &ifaceentry);
      if(dbus_message_iter_get_arg_type(&ifaceentry) == DBUS_TYPE_STRING)
        {
          dbus_message_iter_get_basic(&ifaceentry, &ifacename);
          if(ifaceobj && ifacename) ifaceobj->GetName()->Set(ifacename);
        }

      dbus_message_iter_next(&ifaceentry);
      if(ifaceobj) DIOLINUXDBUS_ReadPropertiesFromIter(&ifaceentry, (*ifaceobj->GetProperties()));
      if(ifaceobj) object.GetInterfaces()->Add(ifaceobj);

      dbus_message_iter_next(&ifaceiter);
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS::ParsePropertiesChanged(DIOLINUXDBUS_MESSAGE& message, XSTRING& iface, DIOLINUXDBUS_PROPERTIES& properties)
* @brief      Parse properties changed
* @ingroup    PLATFORM_LINUX
*
* @param[in]  message : message reference.
* @param[in]  iface : iface reference.
* @param[out]  properties : properties reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS::ParsePropertiesChanged(DIOLINUXDBUS_MESSAGE& message, XSTRING& iface, DIOLINUXDBUS_PROPERTIES& properties)
{
  DIOLINUXDBUS_ARGUMENTS arguments(false, &message);

  iface.Empty();
  properties.DeleteAll();

  if(!arguments.ReadString(iface)) return false;
  if(!arguments.Next()) return false;

  return arguments.ReadProperties(properties);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS::FlattenDictBuffers(XVARIANT& dict, XBUFFER& data)
* @brief      Flatten dict buffers
* @ingroup    PLATFORM_LINUX
*
* @param[in]  dict : dict reference.
* @param[out]  data : data reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS::FlattenDictBuffers(XVARIANT& dict, XBUFFER& data)
{
  if(dict.GetType() == XVARIANT_TYPE_BUFFER)
    {
      XBUFFER* buffer = (XBUFFER*)dict.GetData();
      if(buffer) data.Add(buffer);
      return true;
    }

  if(dict.GetType() != XVARIANT_TYPE_MULTIPLE) return false;

  for(XDWORD c=0; (c + 1)<dict.Multiple_GetSize(); c += 2)
    {
      XVARIANT* value = dict.Multiple_Get(c + 1);
      if(!value) continue;

      if(value->GetType() == XVARIANT_TYPE_BUFFER)
        {
          XBUFFER* buffer = (XBUFFER*)value->GetData();
          if(buffer) data.Add(buffer);
        }
       else if(value->GetType() == XVARIANT_TYPE_MULTIPLE)
        {
          FlattenDictBuffers((*value), data);
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS::Signal_Add(XCHAR* type, XCHAR* name)
* @brief      Signal add
* @ingroup    PLATFORM_LINUX
*
* @param[in]  type : type pointer to use.
* @param[in]  name : name pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS::Signal_Add(XCHAR* type, XCHAR* name)
{
  XSTRING match;
  bool    status = true;

  if((!type) || (!name)) return false;

  Lock();

  if(!connection)
    {
      UnLock();
      return false;
    }

  if(!Signal_IsTypeAddLock(type))
    {
      match.Format(NL("type='signal',interface='%s'"), type);
      UnLock();
      status = Signal_AddMatch(match.Get());
      Lock();
    }

  if(status)
    {
      DIOLINUXDBUS_SIGNAL* signal = GEN_NEW DIOLINUXDBUS_SIGNAL();
      if(signal)
        {
          signal->GetType()->Set(type);
          signal->GetName()->Set(name);
          signals.Add(signal);
        }
       else status = false;
    }

  UnLock();

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS::Signal_Add(XSTRING& type, XSTRING& name)
* @brief      Signal add
* @ingroup    PLATFORM_LINUX
*
* @param[in]  type : type reference.
* @param[in]  name : name reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS::Signal_Add(XSTRING& type, XSTRING& name)
{
  return Signal_Add(type.Get(), name.Get());
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS::Signal_AddMatch(XCHAR* match)
* @brief      Signal add match
* @ingroup    PLATFORM_LINUX
*
* @param[in]  match : match pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS::Signal_AddMatch(XCHAR* match)
{
  DBusError error;
  XBUFFER   charstr;
  XSTRING*  matchstr;
  bool      status = true;

  if(!match) return false;

  dbus_error_init(&error);

  Lock();

  if(!connection)
    {
      UnLock();
      dbus_error_free(&error);
      return false;
    }

  for(XDWORD c=0; c<matchrules.GetSize(); c++)
    {
      if(matchrules.Get(c) && (!matchrules.Get(c)->Compare(match)))
        {
          UnLock();
          dbus_error_free(&error);
          return true;
        }
    }

  DIOLINUXDBUS_ConvertASCII(match, charstr);
  dbus_bus_add_match(connection, charstr.GetPtrChar(), &error);
  dbus_connection_flush(connection);

  if(dbus_error_is_set(&error))
    {
      DIOLINUXDBUS::TraceError(error);
      status = false;
    }

  UnLock();

  dbus_error_free(&error);

  if(status)
    {
      matchstr = GEN_NEW XSTRING();
      if(matchstr)
        {
          matchstr->Set(match);
          Lock();
          matchrules.Add(matchstr);
          UnLock();
        }
    }

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS::Signal_IsTypeAdd(XCHAR* type)
* @brief      Signal is type add
* @ingroup    PLATFORM_LINUX
*
* @param[in]  type : type pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS::Signal_IsTypeAdd(XCHAR* type)
{
  bool status;

  Lock();
  status = Signal_IsTypeAddLock(type);
  UnLock();

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS::Signal_IsTypeAddLock(XCHAR* type)
* @brief      Signal is type add lock
* @ingroup    PLATFORM_LINUX
*
* @param[in]  type : type pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS::Signal_IsTypeAddLock(XCHAR* type)
{
  if((!type) || signals.IsEmpty()) return false;

  for(XDWORD c=0; c<signals.GetSize(); c++)
    {
      DIOLINUXDBUS_SIGNAL* signal = signals.Get(c);
      if(signal && signal->GetType() && (!signal->GetType()->Compare(type, true))) return true;
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS::Signal_RemoveMatches()
* @brief      Signal remove matches
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS::Signal_RemoveMatches()
{
  if(!connection) 
    {
      matchrules.DeleteContents();
      matchrules.DeleteAll();
      return false;
    }

  for(XDWORD c=0; c<matchrules.GetSize(); c++)
    {
      XSTRING* match = matchrules.Get(c);
      if(match)
        {
          XBUFFER charstr;
          match->ConvertToASCII(charstr);
          dbus_bus_remove_match(connection, charstr.GetPtrChar(), NULL);
        }
    }

  matchrules.DeleteContents();
  matchrules.DeleteAll();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS::Signal_DeleteAll()
* @brief      Signal delete all
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS::Signal_DeleteAll()
{
  Lock();

  Signal_RemoveMatches();

  signals.DeleteContents();
  signals.DeleteAll();

  UnLock();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS::Object_Register(XCHAR* path, DIOLINUXDBUS_METHODHANDLER* handler)
* @brief      Object register
* @ingroup    PLATFORM_LINUX
*
* @param[in]  path : path pointer to use.
* @param[in]  handler : handler pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS::Object_Register(XCHAR* path, DIOLINUXDBUS_METHODHANDLER* handler)
{
  DIOLINUXDBUS_OBJECT* object;

  if((!path) || (!handler)) return false;

  object = GEN_NEW DIOLINUXDBUS_OBJECT();
  if(!object) return false;

  object->GetPath()->Set(path);
  object->SetHandler(handler);

  Lock();
  objects.Add(object);
  UnLock();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS::Object_UnRegisterAll()
* @brief      Object unregister all
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS::Object_UnRegisterAll()
{
  Lock();
  objects.DeleteContents();
  objects.DeleteAll();
  UnLock();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS::End()
* @brief      End
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS::End()
{
  if(thread_signals)
    {
      thread_signals->End();
      DELETEXTHREAD(XTHREADGROUPID_DIOLINUXDBUS, thread_signals);
      thread_signals = NULL;
    }

  Signal_DeleteAll();
  Object_UnRegisterAll();

  Lock();

  if(connection)
    {
      dbus_connection_close(connection);
      dbus_connection_unref(connection);
      connection = NULL;
    }

  UnLock();

  if(xmutex)
    {
      GEN_XFACTORY.Delete_Mutex(xmutex);
      xmutex = NULL;
    }

  connection_name.Empty();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS::TraceError(DBusError& error)
* @brief      Trace error
* @ingroup    PLATFORM_LINUX
*
* @param[in]  error : error reference.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS::TraceError(DBusError& error)
{
  XSTRING error_name;
  XSTRING error_message;

  if(error.name)    error_name    = error.name;
  if(error.message) error_message = error.message;

  XTRACE_PRINTCOLOR(XTRACE_COLOR_RED, NL("[DBUS] Error %s : [%s] "), error_name.Get(), error_message.Get());

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOLINUXDBUS::HandleIncomingMessage(DBusMessage* handler_message)
* @brief      Handle incoming message
* @ingroup    PLATFORM_LINUX
*
* @param[in]  handler_message : handler_message pointer to use.
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXDBUS::HandleIncomingMessage(DBusMessage* handler_message)
{
  DIOLINUXDBUS_SIGNAL* signal       = NULL;
  bool                 found_signal = false;
  XSTRING              typecopy;
  XSTRING              namecopy;

  if(!handler_message) return;

  if(dbus_message_get_type(handler_message) == DBUS_MESSAGE_TYPE_METHOD_CALL)
    {
      HandleMethodCall(handler_message);
      dbus_message_unref(handler_message);
      return;
    }

  Lock();

  for(XDWORD c=0; c<signals.GetSize(); c++)
    {
      signal = signals.Get(c);
      if(signal)
        {
          XBUFFER typechar;
          XBUFFER namechar;

          signal->GetType()->ConvertToASCII(typechar);
          signal->GetName()->ConvertToASCII(namechar);

          if(dbus_message_is_signal(handler_message, typechar.GetPtrChar(), namechar.GetPtrChar()))
            {
              found_signal = true;
              typecopy = (*signal->GetType());
              namecopy = (*signal->GetName());
              break;
            }
        }
    }

  UnLock();

  if(found_signal)
    {
      DIOLINUXDBUS_MESSAGE message;
      DIOLINUXDBUS_SIGNAL  signalcopy;
      DIOLINUXDBUS_XEVENT  xevent(this, DIOLINUXDBUS_XEVENT_TYPE_SIGNAL);

      message.SetHandler(handler_message);

      signalcopy.GetType()->Set(typecopy);
      signalcopy.GetName()->Set(namecopy);

      xevent.SetMessage(&message);
      xevent.SetSignal(&signalcopy);
      xevent.GetPath()->Set((*message.GetPath()));
      xevent.GetIFace()->Set((*message.GetIFace()));

      PostEvent(&xevent);
    }
   else
    {
      dbus_message_unref(handler_message);
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXDBUS::HandleMethodCall(DBusMessage* handler_message)
* @brief      Handle method call
* @ingroup    PLATFORM_LINUX
*
* @param[in]  handler_message : handler_message pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXDBUS::HandleMethodCall(DBusMessage* handler_message)
{
  const char*                   path = NULL;
  DIOLINUXDBUS_METHODHANDLER*   handler = NULL;
  DIOLINUXDBUS_MESSAGE          call;
  DIOLINUXDBUS_MESSAGE          reply;
  bool                          status = false;

  if(!handler_message) return false;

  path = dbus_message_get_path(handler_message);

  Lock();

  for(XDWORD c=0; c<objects.GetSize(); c++)
    {
      DIOLINUXDBUS_OBJECT* object = objects.Get(c);
      if(object && object->GetPath() && path)
        {
          XBUFFER pathchar;
          object->GetPath()->ConvertToASCII(pathchar);
          if(pathchar.GetPtrChar() && (!strcmp(pathchar.GetPtrChar(), path)))
            {
              handler = object->GetHandler();
              break;
            }
        }
    }

  UnLock();

  if(!handler) return false;

  call.SetHandler(handler_message);
  dbus_message_ref(handler_message);

  status = handler->HandleMethod(this, call, reply);
  if(!reply.GetHandler())
    {
      if(status) reply.CreateReturn(handler_message);
        else     reply.CreateError(handler_message, NL("org.freedesktop.DBus.Error.Failed"), NL("Method failed"));
    }

  if(reply.GetHandler()) Send(reply);

  call.SetHandler(NULL);

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOLINUXDBUS::Thread_Signals(void* param)
* @brief      Thread signals
* @ingroup    PLATFORM_LINUX
*
* @param[in]  param : param pointer to use.
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXDBUS::Thread_Signals(void* param)
{
  DIOLINUXDBUS* dbus = (DIOLINUXDBUS*)param;
  DBusMessage*  handler_message = NULL;
  bool          haveread = false;

  if(!dbus) return;

  dbus->Lock();

  if(!dbus->connection)
    {
      dbus->UnLock();
      return;
    }

  haveread = dbus_connection_read_write(dbus->connection, DIOLINUXDBUS_READWRITETIMEOUT)?true:false;

  dbus->UnLock();

  if(!haveread) return;

  do
    {
      dbus->Lock();
      if(dbus->connection) handler_message = dbus_connection_pop_message(dbus->connection);
        else               handler_message = NULL;
      dbus->UnLock();

      if(handler_message) dbus->HandleIncomingMessage(handler_message);

    } while(handler_message);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOLINUXDBUS::Clean()
* @brief      Clean
* @ingroup    PLATFORM_LINUX
*
* @return     Does not return a value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXDBUS::Clean()
{
  type            = DBUS_BUS_SYSTEM;
  connection      = NULL;
  thread_signals  = NULL;
  xmutex          = NULL;

  connection_name.Empty();
}
