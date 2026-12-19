/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       CipherMLDSA65Core.cpp
* 
* @class      CIPHERMLDSA65CORE
* @brief      ML-DSA-65 (FIPS 204) core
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

#include "CipherMLDSA65Core.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

static const CIPHERMLDSA_LEVEL CIPHERMLDSA65CORE_level =
{
  6, 5, 4, 49, 196, 1 << 19, (CIPHERMLDSA_Q - 1) / 32, 55, 48,
  CIPHERMLDSA65_PUBLICKEYSIZE, CIPHERMLDSA65_PRIVATEKEYSIZE, CIPHERMLDSA65_SIGNATURESIZE
};


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         CIPHERMLDSA65CORE::CIPHERMLDSA65CORE()
* @brief      Constructor of class
* @ingroup    CIPHER
*
* --------------------------------------------------------------------------------------------------------------------*/
CIPHERMLDSA65CORE::CIPHERMLDSA65CORE()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void CIPHERMLDSA65CORE::Clean()
* @brief      Clean
* @ingroup    CIPHER
*
* --------------------------------------------------------------------------------------------------------------------*/
void CIPHERMLDSA65CORE::Clean()
{

}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool CIPHERMLDSA65CORE::KeyPair(const uint8_t seed[32], uint8_t publickey[1952], uint8_t privatekey[4032])
* @brief      Key pair
* @ingroup    CIPHER
*
* @param[in]  seed : 32-byte key-generation seed.
* @param[out] publickey : Encoded public key.
* @param[out] privatekey : Encoded private key.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool CIPHERMLDSA65CORE::KeyPair(const uint8_t seed[CIPHERMLDSA65_SEEDSIZE], uint8_t publickey[CIPHERMLDSA65_PUBLICKEYSIZE], uint8_t privatekey[CIPHERMLDSA65_PRIVATEKEYSIZE])
{
  return CIPHERMLDSACORE::KeyPair(CIPHERMLDSA65CORE_level, seed, publickey, privatekey);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool CIPHERMLDSA65CORE::Sign(const uint8_t rnd[32], const uint8_t privatekey[4032], const uint8_t* message, size_t messagelen, const uint8_t* context, size_t contextlen, uint8_t signature[3309])
* @brief      Sign
* @ingroup    CIPHER
*
* @param[in]  rnd : 32-byte hedging seed. All zeros selects deterministic signing.
* @param[in]  privatekey : Encoded private key.
* @param[in]  message : Message.
* @param[in]  messagelen : Message length.
* @param[in]  context : Context string, at most 255 bytes.
* @param[in]  contextlen : Context length.
* @param[out] signature : Encoded signature.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool CIPHERMLDSA65CORE::Sign(const uint8_t rnd[CIPHERMLDSA65_RNDSIZE], const uint8_t privatekey[CIPHERMLDSA65_PRIVATEKEYSIZE], const uint8_t* message, size_t messagelen, const uint8_t* context, size_t contextlen, uint8_t signature[CIPHERMLDSA65_SIGNATURESIZE])
{
  return CIPHERMLDSACORE::Sign(CIPHERMLDSA65CORE_level, rnd, privatekey, message, messagelen, context, contextlen, signature);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool CIPHERMLDSA65CORE::Verify(const uint8_t publickey[1952], const uint8_t* message, size_t messagelen, const uint8_t* context, size_t contextlen, const uint8_t signature[3309])
* @brief      Verify
* @ingroup    CIPHER
*
* @param[in]  publickey : Encoded public key.
* @param[in]  message : Message.
* @param[in]  messagelen : Message length.
* @param[in]  context : Context string, at most 255 bytes.
* @param[in]  contextlen : Context length.
* @param[in]  signature : Encoded signature.
*
* @return     bool : true when the signature is valid.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool CIPHERMLDSA65CORE::Verify(const uint8_t publickey[CIPHERMLDSA65_PUBLICKEYSIZE], const uint8_t* message, size_t messagelen, const uint8_t* context, size_t contextlen, const uint8_t signature[CIPHERMLDSA65_SIGNATURESIZE])
{
  return CIPHERMLDSACORE::Verify(CIPHERMLDSA65CORE_level, publickey, message, messagelen, context, contextlen, signature);
}
