/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       CipherMLDSA87Core.h
* 
* @class      CIPHERMLDSA87CORE
* @brief      ML-DSA-87 (FIPS 204) core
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

#include "CipherMLDSACore.h"


/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define CIPHERMLDSA87_PUBLICKEYSIZE           2592
#define CIPHERMLDSA87_PRIVATEKEYSIZE          4896
#define CIPHERMLDSA87_SIGNATURESIZE           4627
#define CIPHERMLDSA87_SEEDSIZE                32
#define CIPHERMLDSA87_RNDSIZE                 32


/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class CIPHERMLDSA87CORE
{
  public:
    static bool                             KeyPair                          (const uint8_t seed[CIPHERMLDSA87_SEEDSIZE], uint8_t publickey[CIPHERMLDSA87_PUBLICKEYSIZE], uint8_t privatekey[CIPHERMLDSA87_PRIVATEKEYSIZE]);
    static bool                             Sign                             (const uint8_t rnd[CIPHERMLDSA87_RNDSIZE], const uint8_t privatekey[CIPHERMLDSA87_PRIVATEKEYSIZE], const uint8_t* message, size_t messagelen, const uint8_t* context, size_t contextlen, uint8_t signature[CIPHERMLDSA87_SIGNATURESIZE]);
    static bool                             Verify                           (const uint8_t publickey[CIPHERMLDSA87_PUBLICKEYSIZE], const uint8_t* message, size_t messagelen, const uint8_t* context, size_t contextlen, const uint8_t signature[CIPHERMLDSA87_SIGNATURESIZE]);

  private:
                                            CIPHERMLDSA87CORE                ();
    void                                    Clean                            ();
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/
