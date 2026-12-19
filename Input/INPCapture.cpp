/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       INPCapture.cpp
* 
* @class      INPCAPTURE
* @brief      Input Capture class
* @ingroup    INPUT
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

#include "INPCapture.h"

#include "INPCapture_XEvent.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         INPCAPTURE::INPCAPTURE()
* @brief      Constructor of class
* @ingroup    INPUT
* 
* --------------------------------------------------------------------------------------------------------------------*/
INPCAPTURE::INPCAPTURE()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         INPCAPTURE::~INPCAPTURE()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    INPUT
* 
* --------------------------------------------------------------------------------------------------------------------*/
INPCAPTURE::~INPCAPTURE()
{ 
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void INPCAPTURE::Application_SetHandle(void* applicationhandle)
* @brief      Application set handle
* @ingroup    INPUT
* 
* @param[in]  applicationhandle : Applicationhandle pointer to use.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void INPCAPTURE::Application_SetHandle(void* applicationhandle)
{
  this->applicationhandle = applicationhandle;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool INPCAPTURE::Activate()
* @brief      Activate
* @ingroup    INPUT
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool INPCAPTURE::Activate()
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool INPCAPTURE::Deactivate()
* @brief      Deactivate
* @ingroup    INPUT
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool INPCAPTURE::Deactivate()
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD INPCAPTURE::GetNKeys()
* @brief      Get N keys
* @ingroup    INPUT
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD INPCAPTURE::GetNKeys()
{
  return nkeys;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void INPCAPTURE::SetNKeys(XDWORD nkeys)
* @brief      Set N keys
* @ingroup    INPUT
* 
* @param[in]  nkeys : Nkeys value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void INPCAPTURE::SetNKeys(XDWORD nkeys)
{
  this->nkeys = nkeys;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD INPCAPTURE::GetLimit()
* @brief      Get limit
* @ingroup    INPUT
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD INPCAPTURE::GetLimit()
{
  return limit;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void INPCAPTURE::SetLimit(XDWORD limit)
* @brief      Set limit
* @ingroup    INPUT
* 
* @param[in]  limit : Limit value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void INPCAPTURE::SetLimit(XDWORD limit)
{
  this->limit = limit;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XBUFFER* INPCAPTURE::GetBuffer()
* @brief      Get buffer
* @ingroup    INPUT
* 
* @return     XBUFFER* : Pointer to the requested buffer; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XBUFFER* INPCAPTURE::GetBuffer()
{
  return &buffer;    
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSTRING* INPCAPTURE::GetString()
* @brief      Get string
* @ingroup    INPUT
* 
* @return     XSTRING* : Pointer to the requested string; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* INPCAPTURE::GetString()
{
  return &string;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void INPCAPTURE::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    INPUT
* 
* --------------------------------------------------------------------------------------------------------------------*/
void INPCAPTURE::Clean()
{
  applicationhandle   = NULL;  

  nkeys               = 0;
  limit               = 0;

  buffer.Empty();
  string.Empty();
}

