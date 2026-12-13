/**-------------------------------------------------------------------------------------------------------------------
*
* @file       CipherSLHDSA_SHA2_128sCore.h
* @class      CIPHERSLHDSA_SHA2_128SCORE
* @brief      SLH-DSA-SHA2-128s core (PQClean sphincs-sha2-128s-simple)
* @ingroup    CIPHER
* @copyright  EndoraSoft. All rights reserved.
* --------------------------------------------------------------------------------------------------------------------*/
#pragma once

#include <stdint.h>
#include <stddef.h>

#define CIPHERSLHDSA_SHA2_128S_PUBLICKEYSIZE    32
#define CIPHERSLHDSA_SHA2_128S_PRIVATEKEYSIZE   64
#define CIPHERSLHDSA_SHA2_128S_SIGNATURESIZE  7856

class CIPHERSLHDSA_SHA2_128SCORE
{
  public:
    static bool KeyPair(uint8_t publickey[CIPHERSLHDSA_SHA2_128S_PUBLICKEYSIZE], uint8_t privatekey[CIPHERSLHDSA_SHA2_128S_PRIVATEKEYSIZE]);
    static bool Sign(const uint8_t* message, size_t messagelen,
                     const uint8_t privatekey[CIPHERSLHDSA_SHA2_128S_PRIVATEKEYSIZE],
                     uint8_t signature[CIPHERSLHDSA_SHA2_128S_SIGNATURESIZE]);
    static bool Verify(const uint8_t* message, size_t messagelen,
                       const uint8_t publickey[CIPHERSLHDSA_SHA2_128S_PUBLICKEYSIZE],
                       const uint8_t signature[CIPHERSLHDSA_SHA2_128S_SIGNATURESIZE], size_t signaturelen);
};
