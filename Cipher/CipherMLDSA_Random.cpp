/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       CipherMLDSA_Random.cpp
* 
* @brief      Shared RNG hook for ML-DSA PQClean amalgamations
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
