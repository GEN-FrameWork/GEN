/**-------------------------------------------------------------------------------------------------------------------
*
* @file       CipherMLDSA_Random.h
* @brief      Shared RNG hook for ML-DSA PQClean amalgamations
* @ingroup    CIPHER
* @copyright  EndoraSoft. All rights reserved.
* --------------------------------------------------------------------------------------------------------------------*/
#pragma once

#include <stddef.h>
#include <stdint.h>

extern "C" int CIPHERMLDSA_SetRandomHook(int (*hook)(uint8_t*, size_t));
extern "C" int randombytes(uint8_t* out, size_t outlen);
