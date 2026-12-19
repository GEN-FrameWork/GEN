/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       CipherKeySymmetrical.cpp
* 
* @class      CIPHERKEYSYMMETRICAL
* @brief      Cipher Key Symmetrical interface class
* @ingroup    CIPHER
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

#include "CipherKeySymmetrical.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         CIPHERKEYSYMMETRICAL::CIPHERKEYSYMMETRICAL() : CIPHERKEY()
* @brief      Constructor of class
* @ingroup    CIPHER
* 
* --------------------------------------------------------------------------------------------------------------------*/
CIPHERKEYSYMMETRICAL::CIPHERKEYSYMMETRICAL() : CIPHERKEY()
{
  Clean();

  type = CIPHERKEYTYPE_SYMMETRICAL;

  xbufferkey = GEN_NEW XSECUREBUFFER();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         CIPHERKEYSYMMETRICAL::~CIPHERKEYSYMMETRICAL()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    CIPHER
* 
* --------------------------------------------------------------------------------------------------------------------*/
CIPHERKEYSYMMETRICAL::~CIPHERKEYSYMMETRICAL()
{
  if(xbufferkey)  GEN_DELETE xbufferkey;

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XBYTE* CIPHERKEYSYMMETRICAL::Get(int& size)
* @brief      Get value
* @ingroup    CIPHER
* 
* @param[in]  size : Size value.
* 
* @return     XBYTE* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XBYTE* CIPHERKEYSYMMETRICAL::Get(int& size)
{
  if(!xbufferkey) return NULL;

  size = xbufferkey->GetSize();

  return xbufferkey->Get();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XBUFFER* CIPHERKEYSYMMETRICAL::Get()
* @brief      Get value
* @ingroup    CIPHER
* 
* @return     XBUFFER* : Pointer to the requested buffer; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XBUFFER* CIPHERKEYSYMMETRICAL::Get()
{
  return xbufferkey;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool CIPHERKEYSYMMETRICAL::Set(XBYTE* key, XDWORD size)
* @brief      Set value
* @ingroup    CIPHER
* 
* @param[in]  key : Key pointer to use.
* @param[in]  size : Size value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool CIPHERKEYSYMMETRICAL::Set(XBYTE* key, XDWORD size)
{
  if(!key || !size || !xbufferkey) return false;

  this->xbufferkey->SecureDelete();

  return this->xbufferkey->Add(key, (XDWORD)size);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool CIPHERKEYSYMMETRICAL::Set(XBUFFER& key)
* @brief      Set value
* @ingroup    CIPHER
* 
* @param[in]  key : Key value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool CIPHERKEYSYMMETRICAL::Set(XBUFFER& key)
{
  return Set(key.Get(), key.GetSize());
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int CIPHERKEYSYMMETRICAL::GetSizeInBytes()
* @brief      Get size in bytes
* @ingroup    CIPHER
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int CIPHERKEYSYMMETRICAL::GetSizeInBytes()
{ 
  return xbufferkey->GetSize();                     
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool CIPHERKEYSYMMETRICAL::CopyFrom(CIPHERKEYSYMMETRICAL* key)
* @brief      Copy from
* @ingroup    CIPHER
* 
* @param[in]  key : Key pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool CIPHERKEYSYMMETRICAL::CopyFrom(CIPHERKEYSYMMETRICAL* key)
{
  if(!key) return false;

  if(!CIPHERKEY::CopyFrom((CIPHERKEY*)key)) return false;

  xbufferkey->SecureDelete();
  xbufferkey->Add(key->Get()->Get(), key->Get()->GetSize());

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void CIPHERKEYSYMMETRICAL::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    CIPHER
* 
* --------------------------------------------------------------------------------------------------------------------*/
void CIPHERKEYSYMMETRICAL::Clean()
{
  xbufferkey = NULL;
}

