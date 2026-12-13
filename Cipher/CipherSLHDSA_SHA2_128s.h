/**-------------------------------------------------------------------------------------------------------------------
*
* @file       CipherSLHDSA_SHA2_128s.h
*
* @class      CIPHERSLHDSASHA2128S
* @brief      SLH-DSA-SHA2-128s (FIPS 205) digital signature — file signing and X.509
* @ingroup    CIPHER
*
* @copyright  EndoraSoft. All rights reserved.
*
* --------------------------------------------------------------------------------------------------------------------*/
#pragma once

#include "XBuffer.h"

// FIPS 205 SLH-DSA-SHA2-128s sizes
#define CIPHERSLHDSA_SHA2_128S_PUBLICKEYSIZE    32
#define CIPHERSLHDSA_SHA2_128S_PRIVATEKEYSIZE   64
#define CIPHERSLHDSA_SHA2_128S_SIGNATURESIZE  7856

class CIPHERSLHDSASHA2128S
{
  public:
                          CIPHERSLHDSASHA2128S ();
    virtual              ~CIPHERSLHDSASHA2128S ();

    bool                  KeyPair_Create       (XBUFFER& publickey, XBUFFER& privatekey);
    bool                  Sign                 (XBUFFER& message, XBUFFER& privatekey, XBUFFER& signature);
    bool                  Verify               (XBUFFER& message, XBUFFER& publickey, XBUFFER& signature);

  private:

    bool                  Random               (XBYTE* data, XDWORD size);
    void                  Clean                ();
};
