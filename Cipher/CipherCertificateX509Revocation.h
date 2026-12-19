/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       CipherCertificateX509Revocation.h
* 
* @class      CIPHERCERTIFICATEX509REVOCATION
* @brief      Signed OCSP/CRL validation primitives for X.509 consumers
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

#include "CipherCertificateX509.h"

#define CIPHERCERTIFICATEX509REVOCATION_MAX_OCSP_SIZE   (256*1024)
#define CIPHERCERTIFICATEX509REVOCATION_MAX_CRL_SIZE    (4*1024*1024)

enum CIPHERCERTIFICATEX509REVOCATION_RESULT
{
  CIPHERCERTIFICATEX509REVOCATION_RESULT_INVALID = 0,
  CIPHERCERTIFICATEX509REVOCATION_RESULT_GOOD,
  CIPHERCERTIFICATEX509REVOCATION_RESULT_REVOKED,
  CIPHERCERTIFICATEX509REVOCATION_RESULT_UNKNOWN

};

struct CIPHERREV_DER
{
  XBYTE tag;
  const XBYTE* encoded;
  XDWORD encodedsize;
  const XBYTE* data;
  XDWORD size;
};

enum CIPHERREV_HASH
{
  CIPHERREV_HASH_UNKNOWN = 0,
  CIPHERREV_HASH_SHA1,
  CIPHERREV_HASH_SHA256,
  CIPHERREV_HASH_SHA384,
  CIPHERREV_HASH_SHA512
};

class CIPHERCERTIFICATEX509REVOCATION
{
  public:
    static CIPHERCERTIFICATEX509REVOCATION_RESULT ValidateOCSP (XBUFFER& response, CIPHERCERTIFICATEX509& certificate, CIPHERCERTIFICATEX509& issuer);
    static CIPHERCERTIFICATEX509REVOCATION_RESULT ValidateCRL  (XBUFFER& CRL, CIPHERCERTIFICATEX509& certificate, CIPHERCERTIFICATEX509& issuer);

  private:

    static bool CIPHERREV_OID(const CIPHERREV_DER& item, const XBYTE* OID, XDWORD size);
    static bool CIPHERREV_AlgorithmIdentifier(const CIPHERREV_DER& algorithm, CIPHERREV_DER& OID, CIPHERREV_DER* parameters=NULL);
    static CIPHERREV_HASH CIPHERREV_HashAlgorithm(const CIPHERREV_DER& algorithm);
    static bool CIPHERREV_Hash(CIPHERREV_HASH type, const XBYTE* data, XDWORD size, XBUFFER& result);
    static CIPHERCERTIFICATEX509_ALGORITHM_TYPE CIPHERREV_SignatureAlgorithm(const CIPHERREV_DER& algorithm);
    static bool CIPHERREV_PSSParameters(const CIPHERREV_DER& algorithm, CIPHERREV_HASH& hashtype, XDWORD& saltsize);
    static bool CIPHERREV_Verify(const CIPHERREV_DER& TBS, const CIPHERREV_DER& algorithm, const CIPHERREV_DER& bits, CIPHERCERTIFICATEX509& signer);
    static bool CIPHERREV_Serial(const CIPHERREV_DER& serial);
    static bool CIPHERREV_SerialEqual(const CIPHERREV_DER& serial, XBUFFER* expected);
    static bool CIPHERREV_Time(const CIPHERREV_DER& item, XDATETIME& datetime, bool generalizedonly=false);
    static bool CIPHERREV_Now(XQWORD& now);
    static bool CIPHERREV_TimeWindow(const CIPHERREV_DER& from, const CIPHERREV_DER* until, XQWORD now, bool generalizedonly);
    static bool CIPHERREV_Extensions(const CIPHERREV_DER& wrapper);
    static bool CIPHERREV_CRLEntryExtensions(const CIPHERREV_DER& sequence);
    static bool CIPHERREV_ResponderMatches(const CIPHERREV_DER& responder, CIPHERCERTIFICATEX509& signer);
    static bool CIPHERREV_DelegatedAuthorized(CIPHERCERTIFICATEX509& responder, CIPHERCERTIFICATEX509& issuer);
    static bool CIPHERREV_CertIDMatches(const CIPHERREV_DER& certID, CIPHERCERTIFICATEX509& certificate, CIPHERCERTIFICATEX509& issuer);
    static bool CIPHERREV_CRLExtensions(const CIPHERREV_DER& wrapper, CIPHERCERTIFICATEX509& issuer);
};
