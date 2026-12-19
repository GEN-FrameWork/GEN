/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       XSerializationMethodXML.cpp
* 
* @class      XSERIALIZATIONMETHODXML
* @brief      eXtended Utils Serialization XML class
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

#include "XSerializationMethodXML.h"

#include "XBuffer.h"
#include "XVariant.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSERIALIZATIONMETHODXML::XSERIALIZATIONMETHODXML()
* @brief      Constructor of class
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
XSERIALIZATIONMETHODXML::XSERIALIZATIONMETHODXML()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSERIALIZATIONMETHODXML::~XSERIALIZATIONMETHODXML()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
XSERIALIZATIONMETHODXML::~XSERIALIZATIONMETHODXML()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::Add(bool var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::Add(bool var, XCHAR* name)
{
  XSTRING value;

  value = var ? _L("true") : _L("false");

  return AddValueElement(name, value);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::Add(char var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::Add(char var, XCHAR* name)
{
  return Add((long long)var, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::Add(int var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::Add(int var, XCHAR* name)
{
  return Add((long long)var, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::Add(float var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::Add(float var, XCHAR* name)
{
  XSTRING value;

  value.Format(_L("%g"), (double)var);

  return AddValueElement(name, value);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::Add(double var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::Add(double var, XCHAR* name)
{
  XSTRING value;

  value.Format(_L("%g"), var);

  return AddValueElement(name, value);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::Add(long var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::Add(long var, XCHAR* name)
{
  return Add((long long)var, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::Add(long long var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::Add(long long var, XCHAR* name)
{
  XSTRING value;

  value.ConvertFromLongLong(var);

  return AddValueElement(name, value);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::Add(XBYTE var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::Add(XBYTE var, XCHAR* name)
{
  return Add((long long)var, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::Add(XWORD var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::Add(XWORD var, XCHAR* name)
{
  return Add((long long)var, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::Add(XDWORD var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::Add(XDWORD var, XCHAR* name)
{
  return Add((long long)var, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::Add(XQWORD var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::Add(XQWORD var, XCHAR* name)
{
  return Add((long long)var, name);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::Add(XSTRING* var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::Add(XSTRING* var, XCHAR* name)
{
  XSTRING value;

  if(var)
    {
      value = (*var);
    }

  return AddValueElement(name, value);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::Add(XBUFFER* var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::Add(XBUFFER* var, XCHAR* name)
{
  XSTRING value;

  if(var && !var->IsEmpty())
    {
      if(!var->ConvertToBase64(value))
        {
          return false;
        }
    }

  return AddValueElement(name, value);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::Add(XVARIANT* var, XCHAR* name)
* @brief      Add
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::Add(XVARIANT* var, XCHAR* name)
{
  XSTRING value;

  if(var)
    {
      var->ToString(value);
    }

  return AddValueElement(name, value);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::AddStruct(XCHAR* name, bool open)
* @brief      Add struct
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::AddStruct(XCHAR* name, bool open)
{
  if(!CheckHandleActive())
    {
      return false;
    }

  if(open)
    {
      XFILEXMLELEMENT* childelement = actualelement->AddElement(ResolveElementName(name));
      if(!childelement)
        {
          return false;
        }

      fathers.Add(actualelement);
      actualelement = childelement;

      return true;
    }

  if(!fathers.GetSize())
    {
      return false;
    }

  actualelement = fathers.GetLast();
  fathers.DeleteLast();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::AddArray(XDWORD nelements, XCHAR* name, bool open)
* @brief      Add array
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::AddArray(XDWORD nelements, XCHAR* name, bool open)
{
  if(!CheckHandleActive())
    {
      return false;
    }

  if(open)
    {
      XFILEXMLELEMENT* arrayelement = actualelement->AddElement(ResolveElementName(name));
      if(!arrayelement)
        {
          return false;
        }

      if(nelements)
        {
          XSTRING count;

          count.Format(_L("%u"), nelements);
          arrayelement->AddAtribute(_L("count"), count.Get());
        }

      fathers.Add(actualelement);
      actualelement = arrayelement;

      return true;
    }

  if(!fathers.GetSize())
    {
      return false;
    }

  actualelement = fathers.GetLast();
  fathers.DeleteLast();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::Extract(bool& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::Extract(bool& var, XCHAR* name)
{
  XSTRING value;

  if(!ExtractValueString(name, value))
    {
      return true;
    }

  if(!value.Compare(_L("true"), true) || !value.Compare(_L("1")))
    {
      var = true;
    }
   else if(!value.Compare(_L("false"), true) || !value.Compare(_L("0")))
    {
      var = false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::Extract(char& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::Extract(char& var, XCHAR* name)
{
  long long value = var;

  if(!Extract(value, name))
    {
      return true;
    }

  var = (char)value;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::Extract(int& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::Extract(int& var, XCHAR* name)
{
  XSTRING value;

  if(!ExtractValueString(name, value))
    {
      return true;
    }

  var = value.ConvertToInt();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::Extract(float& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::Extract(float& var, XCHAR* name)
{
  XSTRING value;

  if(!ExtractValueString(name, value))
    {
      return true;
    }

  var = (float)value.ConvertToFloat();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::Extract(double& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::Extract(double& var, XCHAR* name)
{
  XSTRING value;

  if(!ExtractValueString(name, value))
    {
      return true;
    }

  var = value.ConvertToFloat();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::Extract(long& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::Extract(long& var, XCHAR* name)
{
  long long value = var;

  if(!Extract(value, name))
    {
      return true;
    }

  var = (long)value;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::Extract(long long& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::Extract(long long& var, XCHAR* name)
{
  XSTRING value;

  if(!ExtractValueString(name, value))
    {
      return true;
    }

  var = value.ConvertToLongLong();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::Extract(XBYTE& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::Extract(XBYTE& var, XCHAR* name)
{
  long long value = var;

  if(!Extract(value, name))
    {
      return true;
    }

  var = (XBYTE)value;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::Extract(XWORD& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::Extract(XWORD& var, XCHAR* name)
{
  long long value = var;

  if(!Extract(value, name))
    {
      return true;
    }

  var = (XWORD)value;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::Extract(XDWORD& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::Extract(XDWORD& var, XCHAR* name)
{
  long long value = var;

  if(!Extract(value, name))
    {
      return true;
    }

  var = (XDWORD)value;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::Extract(XQWORD& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::Extract(XQWORD& var, XCHAR* name)
{
  long long value = (long long)var;

  if(!Extract(value, name))
    {
      return true;
    }

  var = (XQWORD)value;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::Extract(XSTRING& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::Extract(XSTRING& var, XCHAR* name)
{
  XSTRING value;

  if(!ExtractValueString(name, value))
    {
      return true;
    }

  var = value;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::Extract(XBUFFER& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::Extract(XBUFFER& var, XCHAR* name)
{
  XSTRING value;

  if(!ExtractValueString(name, value))
    {
      return true;
    }

  var.Delete();

  if(value.IsEmpty())
    {
      return true;
    }

  return var.ConvertFromBase64(value);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::Extract(XVARIANT& var, XCHAR* name)
* @brief      Extract
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::Extract(XVARIANT& var, XCHAR* name)
{
  XSTRING value;

  if(!ExtractValueString(name, value))
    {
      return true;
    }

  var = value;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::ExtractStruct(XCHAR* name)
* @brief      Extract struct
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::ExtractStruct(XCHAR* name)
{
  if(!CheckHandleActive())
    {
      return false;
    }

  if(name)
    {
      XFILEXMLELEMENT* childelement = FindChild(name);
      if(!childelement)
        {
          return true;
        }

      extractfathers.Add(extractelement);
      extractelement = childelement;

      return true;
    }

  if(!extractfathers.GetSize())
    {
      return false;
    }

  extractelement = extractfathers.GetLast();
  extractfathers.DeleteLast();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::ExtractArray(XDWORD nelements, XCHAR* name)
* @brief      Extract array
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::ExtractArray(XDWORD nelements, XCHAR* name)
{
  if(!CheckHandleActive())
    {
      return false;
    }

  XFILEXMLELEMENT* arrayelement = FindChild(name);
  if(!arrayelement)
    {
      return true;
    }

  if(nelements && ((XDWORD)arrayelement->GetNElements() != nelements))
    {
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::ExtractArrayElement(XDWORD index, XCHAR* name, bool open)
* @brief      Extract array element
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::ExtractArrayElement(XDWORD index, XCHAR* name, bool open)
{
  if(!CheckHandleActive() || !extractelement)
    {
      return false;
    }

  if(open)
    {
      XFILEXMLELEMENT* arrayelement = FindChild(name);
      if(!arrayelement)
        {
          return false;
        }

      if(index >= (XDWORD)arrayelement->GetNElements())
        {
          return false;
        }

      XFILEXMLELEMENT* element = arrayelement->GetElement((int)index);
      if(!element)
        {
          return false;
        }

      extractfathers.Add(extractelement);
      extractelement = element;

      return true;
    }

  if(!extractfathers.GetSize())
    {
      return false;
    }

  extractelement = extractfathers.GetLast();
  extractfathers.DeleteLast();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XFILEXML* XSERIALIZATIONMETHODXML::GetFileXML()
* @brief      Get file XML
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
XFILEXML* XSERIALIZATIONMETHODXML::GetFileXML()
{
  return fileXML;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void XSERIALIZATIONMETHODXML::SetFileXML(XFILEXML* fileXML)
* @brief      Set file XML
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
void XSERIALIZATIONMETHODXML::SetFileXML(XFILEXML* fileXML)
{
  this->fileXML = fileXML;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XFILEXMLELEMENT* XSERIALIZATIONMETHODXML::GetActualElement()
* @brief      Get actual element
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
XFILEXMLELEMENT* XSERIALIZATIONMETHODXML::GetActualElement()
{
  return actualelement;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void XSERIALIZATIONMETHODXML::SetActualElement(XFILEXMLELEMENT* actualelement)
* @brief      Set actual element
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
void XSERIALIZATIONMETHODXML::SetActualElement(XFILEXMLELEMENT* actualelement)
{
  this->actualelement = actualelement;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XFILEXMLELEMENT* XSERIALIZATIONMETHODXML::GetExtractElement()
* @brief      Get extract element
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
XFILEXMLELEMENT* XSERIALIZATIONMETHODXML::GetExtractElement()
{
  return extractelement;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void XSERIALIZATIONMETHODXML::SetExtractElement(XFILEXMLELEMENT* extractelement)
* @brief      Set extract element
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
void XSERIALIZATIONMETHODXML::SetExtractElement(XFILEXMLELEMENT* extractelement)
{
  this->extractelement = extractelement;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::CheckHandleActive()
* @brief      Check handle active
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::CheckHandleActive()
{
  return (fileXML && actualelement) ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::AddValueElement(XCHAR* name, XSTRING& value)
* @brief      Add value element
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::AddValueElement(XCHAR* name, XSTRING& value)
{
  if(!CheckHandleActive())
    {
      return false;
    }

  XFILEXMLELEMENT* element = actualelement->AddElement(ResolveElementName(name), value.Get());
  if(!element)
    {
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XFILEXMLELEMENT* XSERIALIZATIONMETHODXML::FindChild(XCHAR* name)
* @brief      Find child
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
XFILEXMLELEMENT* XSERIALIZATIONMETHODXML::FindChild(XCHAR* name)
{
  if(!fileXML || !extractelement || !name)
    {
      return NULL;
    }

  return fileXML->SearchChild(name, extractelement);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool XSERIALIZATIONMETHODXML::ExtractValueString(XCHAR* name, XSTRING& value)
* @brief      Extract value string
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
bool XSERIALIZATIONMETHODXML::ExtractValueString(XCHAR* name, XSTRING& value)
{
  value.Empty();

  if(!CheckHandleActive())
    {
      return false;
    }

  // Extract uses the extract cursor; fall back to actual when extract is unset.
  XFILEXMLELEMENT* cursor = extractelement ? extractelement : actualelement;
  if(!cursor || !name)
    {
      return false;
    }

  XFILEXMLELEMENT* element = fileXML->SearchChild(name, cursor);
  if(!element)
    {
      return false;
    }

  value = element->GetValue();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XCHAR* XSERIALIZATIONMETHODXML::ResolveElementName(XCHAR* name)
* @brief      Resolve element name
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
XCHAR* XSERIALIZATIONMETHODXML::ResolveElementName(XCHAR* name)
{
  if(name && name[0])
    {
      return name;
    }

  return XSERIALIZATIONMETHODXML_DEFAULTELEMENTNAME;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void XSERIALIZATIONMETHODXML::Clean()
* @brief      Clean the attributes of the class
* @note       INTERNAL
* @ingroup    XUTILS
*
* --------------------------------------------------------------------------------------------------------------------*/
void XSERIALIZATIONMETHODXML::Clean()
{
  fileXML         = NULL;
  actualelement   = NULL;
  extractelement  = NULL;

  fathers.DeleteAll();
  extractfathers.DeleteAll();
}
