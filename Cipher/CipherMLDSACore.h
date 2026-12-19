/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       CipherMLDSACore.h
* 
* @class      CIPHERMLDSACORE
* @brief      Parameterised FIPS 204 ML-DSA core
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

#pragma once

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include <stdint.h>
#include <stddef.h>


/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define CIPHERMLDSA_Q                         8380417
#define CIPHERMLDSA_N                         256
#define CIPHERMLDSA_SEEDSIZE                  32
#define CIPHERMLDSA_RNDSIZE                   32


struct CIPHERMLDSA_LEVEL
{
  int                                       k;
  int                                       l;
  int                                       eta;
  int                                       tau;
  int                                       beta;
  int                                       gamma1;
  int                                       gamma2;
  int                                       omega;
  int                                       ctilde;
  int                                       publicbytes;
  int                                       secretbytes;
  int                                       signaturebytes;
};


/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class CIPHERMLDSACORE
{
  public:
    static bool                             KeyPair                          (const CIPHERMLDSA_LEVEL& level, const uint8_t seed[CIPHERMLDSA_SEEDSIZE], uint8_t* publickey, uint8_t* privatekey);
    static bool                             Sign                             (const CIPHERMLDSA_LEVEL& level, const uint8_t rnd[CIPHERMLDSA_RNDSIZE], const uint8_t* privatekey, const uint8_t* message, size_t messagelen, const uint8_t* context, size_t contextlen, uint8_t* signature);
    static bool                             Verify                           (const CIPHERMLDSA_LEVEL& level, const uint8_t* publickey, const uint8_t* message, size_t messagelen, const uint8_t* context, size_t contextlen, const uint8_t* signature);

  private:
                                            CIPHERMLDSACORE                  ();
    void                                    Clean                            ();
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/
