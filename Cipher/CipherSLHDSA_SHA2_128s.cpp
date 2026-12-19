/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       CipherSLHDSA_SHA2_128s.cpp
* 
* @class      CIPHERSLHDSASHA2128S
* @brief      SLH-DSA-SHA2-128s (FIPS 205) — file signing (and X.509 when wired)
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

#include "GEN_Defines.h"

#include "CipherSLHDSA_SHA2_128s.h"
#include "CipherSLHDSA_SHA2_128sCore.h"
#include "CipherMLDSA_Random.h"

#include "XFactory.h"
#include "XRand.h"

#include "GEN_Control.h"

namespace
{
  static void CIPHERSLHDSA_SecureErase(void* data, XDWORD size)
  {
    volatile XBYTE* bytes = (volatile XBYTE*)data;
    for(XDWORD c=0; c<size; c++) bytes[c] = 0;
  }

  static int CIPHERSLHDSA_RandomHook(uint8_t* out, size_t outlen)
  {
    if(!out || !outlen) return -1;

    XRAND* xrand = GEN_XFACTORY.CreateRand();
    if(!xrand) return -1;

    bool status = false;
    if(xrand->Ini() && xrand->IsCryptographicallySecure()) status = xrand->Generate(out, (XDWORD)outlen);
    GEN_XFACTORY.DeleteRand(xrand);
    return status?0:-1;
  }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         CIPHERSLHDSASHA2128S::CIPHERSLHDSASHA2128S()
* @brief      Constructor of class
* @ingroup    CIPHER
*
* --------------------------------------------------------------------------------------------------------------------*/
CIPHERSLHDSASHA2128S::CIPHERSLHDSASHA2128S()
{
  Clean();
  CIPHERMLDSA_SetRandomHook(CIPHERSLHDSA_RandomHook);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         CIPHERSLHDSASHA2128S::~CIPHERSLHDSASHA2128S()
* @brief      Destructor of class
* @ingroup    CIPHER
*
* --------------------------------------------------------------------------------------------------------------------*/
CIPHERSLHDSASHA2128S::~CIPHERSLHDSASHA2128S()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool CIPHERSLHDSASHA2128S::Random(XBYTE* data, XDWORD size)
* @brief      Random
* @ingroup    CIPHER
*
* --------------------------------------------------------------------------------------------------------------------*/
bool CIPHERSLHDSASHA2128S::Random(XBYTE* data, XDWORD size)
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
* @fn         bool CIPHERSLHDSASHA2128S::KeyPair_Create(XBUFFER& publickey, XBUFFER& privatekey)
* @brief      Key pair create
* @ingroup    CIPHER
*
* --------------------------------------------------------------------------------------------------------------------*/
bool CIPHERSLHDSASHA2128S::KeyPair_Create(XBUFFER& publickey, XBUFFER& privatekey)
{
  XBYTE pk[CIPHERSLHDSA_SHA2_128S_PUBLICKEYSIZE];
  XBYTE sk[CIPHERSLHDSA_SHA2_128S_PRIVATEKEYSIZE];

  publickey.Delete();
  privatekey.SecureDelete();
  CIPHERMLDSA_SetRandomHook(CIPHERSLHDSA_RandomHook);

  bool status = CIPHERSLHDSA_SHA2_128SCORE::KeyPair(pk, sk) &&
                publickey.Add(pk, sizeof(pk)) && privatekey.Add(sk, sizeof(sk));

  if(!status)
    {
      publickey.Delete();
      privatekey.SecureDelete();
    }

  CIPHERSLHDSA_SecureErase(pk, sizeof(pk));
  CIPHERSLHDSA_SecureErase(sk, sizeof(sk));
  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool CIPHERSLHDSASHA2128S::Sign(XBUFFER& message, XBUFFER& privatekey, XBUFFER& signature)
* @brief      Sign (detached) — used for file signing outside the TLS handshake
* @ingroup    CIPHER
*
* --------------------------------------------------------------------------------------------------------------------*/
bool CIPHERSLHDSASHA2128S::Sign(XBUFFER& message, XBUFFER& privatekey, XBUFFER& signature)
{
  XBYTE sig[CIPHERSLHDSA_SHA2_128S_SIGNATURESIZE];

  signature.Delete();
  if(privatekey.GetSize() != CIPHERSLHDSA_SHA2_128S_PRIVATEKEYSIZE) return false;
  CIPHERMLDSA_SetRandomHook(CIPHERSLHDSA_RandomHook);

  bool status = CIPHERSLHDSA_SHA2_128SCORE::Sign(message.Get(), message.GetSize(), privatekey.Get(), sig) &&
                signature.Add(sig, sizeof(sig));

  if(!status) signature.Delete();
  CIPHERSLHDSA_SecureErase(sig, sizeof(sig));
  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool CIPHERSLHDSASHA2128S::Verify(XBUFFER& message, XBUFFER& publickey, XBUFFER& signature)
* @brief      Verify
* @ingroup    CIPHER
*
* --------------------------------------------------------------------------------------------------------------------*/
bool CIPHERSLHDSASHA2128S::Verify(XBUFFER& message, XBUFFER& publickey, XBUFFER& signature)
{
  if(publickey.GetSize() != CIPHERSLHDSA_SHA2_128S_PUBLICKEYSIZE) return false;
  if(signature.GetSize() != CIPHERSLHDSA_SHA2_128S_SIGNATURESIZE) return false;

  return CIPHERSLHDSA_SHA2_128SCORE::Verify(message.Get(), message.GetSize(), publickey.Get(), signature.Get(), signature.GetSize());
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void CIPHERSLHDSASHA2128S::Clean()
* @brief      Clean
* @ingroup    CIPHER
*
* --------------------------------------------------------------------------------------------------------------------*/
void CIPHERSLHDSASHA2128S::Clean()
{
}
