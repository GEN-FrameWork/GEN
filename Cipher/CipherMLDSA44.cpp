/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       CipherMLDSA44.cpp
* 
* @class      CIPHERMLDSA44
* @brief      ML-DSA-44 (FIPS 204) signature scheme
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

#include "CipherMLDSA44.h"

#include "XFactory.h"
#include "XRand.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

namespace
{
  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         void CIPHERMLDSA44_SecureErase(void* data, XDWORD size)
  * @brief      Secure erase
  * @ingroup    CIPHER
  *
  * @param[in]  data : Pointer to data.
  * @param[in]  size : Size value.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static void CIPHERMLDSA44_SecureErase(void* data, XDWORD size)
  {
    volatile XBYTE* bytes = (volatile XBYTE*)data;

    for(XDWORD c=0; c<size; c++) bytes[c] = 0;
  }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         CIPHERMLDSA44::CIPHERMLDSA44()
* @brief      Constructor of class
* @ingroup    CIPHER
*
* --------------------------------------------------------------------------------------------------------------------*/
CIPHERMLDSA44::CIPHERMLDSA44()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         CIPHERMLDSA44::~CIPHERMLDSA44()
* @brief      Destructor of class
* @ingroup    CIPHER
*
* --------------------------------------------------------------------------------------------------------------------*/
CIPHERMLDSA44::~CIPHERMLDSA44()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool CIPHERMLDSA44::Random(XBYTE* data, XDWORD size)
* @brief      Random
* @ingroup    CIPHER
*
* @param[in]  data : Pointer to data.
* @param[in]  size : Size value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool CIPHERMLDSA44::Random(XBYTE* data, XDWORD size)
{
  if(!data || !size) return false;

  XRAND* xrand = GEN_XFACTORY.CreateRand();
  if(!xrand) return false;

  bool status = false;

  if(xrand->Ini() && xrand->IsCryptographicallySecure()) status = xrand->Generate(data, size);

  GEN_XFACTORY.DeleteRand(xrand);
  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool CIPHERMLDSA44::KeyPair_Create(XBUFFER& publickey, XBUFFER& privatekey)
* @brief      Key pair create
* @ingroup    CIPHER
*
* @param[in]  publickey : Public key value.
* @param[in]  privatekey : Private key value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool CIPHERMLDSA44::KeyPair_Create(XBUFFER& publickey, XBUFFER& privatekey)
{
  XBYTE seed[CIPHERMLDSA44_SEEDSIZE];
  XBYTE pk[CIPHERMLDSA44_PUBLICKEYSIZE];
  XSECUREBUFFER sk((XDWORD)CIPHERMLDSA44_PRIVATEKEYSIZE);

  publickey.Delete();
  privatekey.SecureDelete();

  if(sk.GetSize() != CIPHERMLDSA44_PRIVATEKEYSIZE) return false;

  bool status = Random(seed, sizeof(seed)) &&
                CIPHERMLDSA44CORE::KeyPair(seed, pk, sk.Get()) &&
                publickey.Add(pk, sizeof(pk)) &&
                privatekey.Add(sk.Get(), sk.GetSize());

  if(!status)
    {
      publickey.Delete();
      privatekey.SecureDelete();
    }

  CIPHERMLDSA44_SecureErase(seed, sizeof(seed));
  CIPHERMLDSA44_SecureErase(pk, sizeof(pk));
  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool CIPHERMLDSA44::Sign(XBUFFER& privatekey, XBUFFER& message, XBUFFER& signature)
* @brief      Sign. The context string is empty. Each call draws a fresh hedging seed.
* @ingroup    CIPHER
*
* @param[in]  privatekey : Private key value.
* @param[in]  message : Message value.
* @param[in]  signature : Signature value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool CIPHERMLDSA44::Sign(XBUFFER& privatekey, XBUFFER& message, XBUFFER& signature)
{
  XBYTE rnd[CIPHERMLDSA44_RNDSIZE];
  XBYTE sig[CIPHERMLDSA44_SIGNATURESIZE];
  const XBYTE* msg = message.GetSize() ? message.Get() : NULL;

  signature.Delete();

  if(privatekey.GetSize() != CIPHERMLDSA44_PRIVATEKEYSIZE) return false;

  bool status = Random(rnd, sizeof(rnd)) &&
                CIPHERMLDSA44CORE::Sign(rnd, privatekey.Get(), msg, message.GetSize(), NULL, 0, sig) &&
                signature.Add(sig, sizeof(sig));

  if(!status) signature.Delete();

  CIPHERMLDSA44_SecureErase(rnd, sizeof(rnd));
  CIPHERMLDSA44_SecureErase(sig, sizeof(sig));
  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool CIPHERMLDSA44::Verify(XBUFFER& publickey, XBUFFER& message, XBUFFER& signature)
* @brief      Verify. The context string is empty.
* @ingroup    CIPHER
*
* @param[in]  publickey : Public key value.
* @param[in]  message : Message value.
* @param[in]  signature : Signature value.
*
* @return     bool : true when the signature is valid.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool CIPHERMLDSA44::Verify(XBUFFER& publickey, XBUFFER& message, XBUFFER& signature)
{
  const XBYTE* msg = message.GetSize() ? message.Get() : NULL;

  if(publickey.GetSize() != CIPHERMLDSA44_PUBLICKEYSIZE) return false;
  if(signature.GetSize() != CIPHERMLDSA44_SIGNATURESIZE) return false;

  return CIPHERMLDSA44CORE::Verify(publickey.Get(), msg, message.GetSize(), NULL, 0, signature.Get());
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void CIPHERMLDSA44::Clean()
* @brief      Clean
* @ingroup    CIPHER
*
* --------------------------------------------------------------------------------------------------------------------*/
void CIPHERMLDSA44::Clean()
{

}
