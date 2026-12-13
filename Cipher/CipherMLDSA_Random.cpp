/**-------------------------------------------------------------------------------------------------------------------
*
* @file       CipherMLDSA_Random.cpp
* @brief      Shared RNG hook for ML-DSA PQClean amalgamations
* @ingroup    CIPHER
* @copyright  EndoraSoft. All rights reserved.
* --------------------------------------------------------------------------------------------------------------------*/
#include "CipherMLDSA_Random.h"

static int (*CIPHERMLDSA_random_hook)(uint8_t*, size_t) = 0;

extern "C" int CIPHERMLDSA_SetRandomHook(int (*hook)(uint8_t*, size_t))
{
  CIPHERMLDSA_random_hook = hook;
  return 0;
}

extern "C" int randombytes(uint8_t* out, size_t outlen)
{
  if(!out || !outlen) return -1;
  // Production builds must never invent deterministic bytes: refuse when no cryptographically
  // secure hook is installed (wrappers such as CIPHERSLHDSASHA2128S install one before use).
  if(!CIPHERMLDSA_random_hook) return -1;
  return CIPHERMLDSA_random_hook(out, outlen);
}
