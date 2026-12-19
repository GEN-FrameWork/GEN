/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       CipherMLDSACore.cpp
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

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "CipherMLDSACore.h"
#include "CipherPQCleanFIPS202.h"

#include <stdlib.h>
#include <string.h>


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/

namespace
{
  const int32_t MLDSA_Q    = 8380417;
  const int     MLDSA_N    = 256;
  const int     MLDSA_D    = 13;
  const int32_t MLDSA_NINV = 8347681;
  const int     MLDSA_MAXROUNDS = 8192;

  struct POLY
  {
    int32_t c[256];
  };

  struct SHAKESTATE
  {
    size_t          rate;
    shake128incctx  s128;
    shake256incctx  s256;
  };

  struct POLYS
  {
    POLY* p;
    int   n;

    POLYS()
    {
      p = NULL;
      n = 0;
    }

    ~POLYS()
    {
      Wipe();
    }

    bool Alloc(int count)
    {
      if(count <= 0) return false;

      p = (POLY*)malloc((size_t)count * sizeof(POLY));
      if(!p) return false;

      n = count;
      memset(p, 0, (size_t)n * sizeof(POLY));
      return true;
    }

    void Wipe()
    {
      if(p)
        {
          volatile uint8_t* bytes = (volatile uint8_t*)p;
          size_t size = (size_t)n * sizeof(POLY);

          for(size_t i=0; i<size; i++) bytes[i] = 0;

          free(p);
          p = NULL;
          n = 0;
        }
    }
  };


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         void MLDSA_SecureErase(void* data, size_t size)
  * @brief      Secure erase
  * @ingroup    CIPHER
  *
  * @param[in]  data : Pointer to data.
  * @param[in]  size : Size value.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static void MLDSA_SecureErase(void* data, size_t size)
  {
    volatile uint8_t* bytes = (volatile uint8_t*)data;

    for(size_t i=0; i<size; i++) bytes[i] = 0;
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         uint64_t MLDSA_Load64LE(const uint8_t* p)
  * @brief      Load64 le
  * @ingroup    CIPHER
  *
  * @param[in]  p : Pointer to p.
  *
  * @return     uint64_t : Requested value.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static uint64_t MLDSA_Load64LE(const uint8_t* p)
  {
    uint64_t value = 0;

    for(int i=0; i<8; i++) value |= ((uint64_t)p[i]) << (8 * i);

    return value;
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         void MLDSA_ShakeInit(SHAKESTATE* st, size_t rate)
  * @brief      Initialise a SHAKE state via CipherPQCleanFIPS202
  * @ingroup    CIPHER
  *
  * @param[in]  st : SHAKE state.
  * @param[in]  rate : Sponge rate in bytes (168=SHAKE128, 136=SHAKE256).
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static void MLDSA_ShakeInit(SHAKESTATE* st, size_t rate)
  {
    memset(st, 0, sizeof(*st));
    st->rate = rate;

    if(rate == 168)
      shake128_inc_init(&st->s128);
    else
      shake256_inc_init(&st->s256);
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         void MLDSA_ShakeAbsorb(SHAKESTATE* st, const uint8_t* in, size_t len)
  * @brief      Absorb
  * @ingroup    CIPHER
  *
  * @param[in]  st : SHAKE state.
  * @param[in]  in : Input bytes.
  * @param[in]  len : Input length.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static void MLDSA_ShakeAbsorb(SHAKESTATE* st, const uint8_t* in, size_t len)
  {
    if(!len) return;

    if(st->rate == 168)
      shake128_inc_absorb(&st->s128, in, len);
    else
      shake256_inc_absorb(&st->s256, in, len);
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         void MLDSA_ShakePad(SHAKESTATE* st)
  * @brief      Finalize and switch to squeezing
  * @ingroup    CIPHER
  *
  * @param[in]  st : SHAKE state.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static void MLDSA_ShakePad(SHAKESTATE* st)
  {
    if(st->rate == 168)
      shake128_inc_finalize(&st->s128);
    else
      shake256_inc_finalize(&st->s256);
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         void MLDSA_ShakeSqueeze(SHAKESTATE* st, uint8_t* out, size_t len)
  * @brief      Squeeze
  * @ingroup    CIPHER
  *
  * @param[in]  st : SHAKE state.
  * @param[out] out : Output bytes.
  * @param[in]  len : Output length.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static void MLDSA_ShakeSqueeze(SHAKESTATE* st, uint8_t* out, size_t len)
  {
    if(st->rate == 168)
      shake128_inc_squeeze(out, len, &st->s128);
    else
      shake256_inc_squeeze(out, len, &st->s256);
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         void MLDSA_ShakeRelease(SHAKESTATE* st)
  * @brief      Release FIPS202 incremental context
  * @ingroup    CIPHER
  *
  * @param[in]  st : SHAKE state.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static void MLDSA_ShakeRelease(SHAKESTATE* st)
  {
    if(st->rate == 168)
      shake128_inc_ctx_release(&st->s128);
    else if(st->rate == 136)
      shake256_inc_ctx_release(&st->s256);

    MLDSA_SecureErase(st, sizeof(*st));
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         void MLDSA_Shake(const uint8_t* in, size_t inlen, uint8_t* out, size_t outlen, size_t rate)
  * @brief      One-shot SHAKE via CipherPQCleanFIPS202
  * @ingroup    CIPHER
  *
  * @param[in]  in : Input bytes.
  * @param[in]  inlen : Input length.
  * @param[out] out : Output bytes.
  * @param[in]  outlen : Output length.
  * @param[in]  rate : Sponge rate.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static void MLDSA_Shake(const uint8_t* in, size_t inlen, uint8_t* out, size_t outlen, size_t rate)
  {
    if(rate == 168)
      shake128(out, outlen, in, inlen);
    else
      shake256(out, outlen, in, inlen);
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         int32_t MLDSA_ModQ(int64_t a)
  * @brief      Reduce modulo q
  * @ingroup    CIPHER
  *
  * @param[in]  a : Integer.
  *
  * @return     int32_t : Residue in [0, q).
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static int32_t MLDSA_ModQ(int64_t a)
  {
    int64_t r = a % MLDSA_Q;

    if(r < 0) r += MLDSA_Q;

    return (int32_t)r;
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         int32_t MLDSA_Center(int32_t a)
  * @brief      Center a residue in [0, q)
  * @ingroup    CIPHER
  *
  * @param[in]  a : Residue.
  *
  * @return     int32_t : Centered representative.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static int32_t MLDSA_Center(int32_t a)
  {
    if(a > (MLDSA_Q - 1) / 2) return a - MLDSA_Q;

    return a;
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         int MLDSA_BitRev8(int x)
  * @brief      Reverse 8 bits
  * @ingroup    CIPHER
  *
  * @param[in]  x : Value.
  *
  * @return     int : Bit-reversed value.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static int MLDSA_BitRev8(int x)
  {
    int r = 0;

    for(int i=0; i<8; i++)
      {
        r = (r << 1) | (x & 1);
        x >>= 1;
      }

    return r;
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         int32_t MLDSA_PowMod(int32_t base, int exp)
  * @brief      Modular exponent
  * @ingroup    CIPHER
  *
  * @param[in]  base : Base.
  * @param[in]  exp : Exponent.
  *
  * @return     int32_t : base^exp mod q.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static int32_t MLDSA_PowMod(int32_t base, int exp)
  {
    int64_t result = 1;
    int64_t b = base % MLDSA_Q;

    while(exp)
      {
        if(exp & 1) result = (result * b) % MLDSA_Q;

        b = (b * b) % MLDSA_Q;
        exp >>= 1;
      }

    return (int32_t)result;
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         const int32_t* MLDSA_Zetas()
  * @brief      NTT twiddle factors zeta^{brv(i)}
  * @ingroup    CIPHER
  *
  * @return     const int32_t* : 256 twiddles.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static const int32_t* MLDSA_Zetas()
  {
    struct TABLE
    {
      int32_t v[256];

      TABLE()
      {
        for(int i=0; i<256; i++) v[i] = MLDSA_PowMod(1753, MLDSA_BitRev8(i));
      }
    };

    static TABLE table;

    return table.v;
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         void MLDSA_Ntt(POLY* p)
  * @brief      Forward NTT. Eight layers, so products are coefficient-wise.
  * @ingroup    CIPHER
  *
  * @param[in]  p : Polynomial.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static void MLDSA_Ntt(POLY* p)
  {
    const int32_t* zetas = MLDSA_Zetas();
    int m = 0;

    for(int len=128; len>=1; len>>=1)
      {
        for(int start=0; start<MLDSA_N; start+=2*len)
          {
            int32_t z;

            m++;
            z = zetas[m];

            for(int j=start; j<start+len; j++)
              {
                int32_t t = MLDSA_ModQ((int64_t)z * p->c[j + len]);

                p->c[j + len] = MLDSA_ModQ((int64_t)p->c[j] - t);
                p->c[j] = MLDSA_ModQ((int64_t)p->c[j] + t);
              }
          }
      }
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         void MLDSA_InvNtt(POLY* p)
  * @brief      Inverse NTT
  * @ingroup    CIPHER
  *
  * @param[in]  p : Polynomial.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static void MLDSA_InvNtt(POLY* p)
  {
    const int32_t* zetas = MLDSA_Zetas();
    int m = 256;

    for(int len=1; len<MLDSA_N; len<<=1)
      {
        for(int start=0; start<MLDSA_N; start+=2*len)
          {
            int32_t z;

            m--;
            z = MLDSA_ModQ(-(int64_t)zetas[m]);

            for(int j=start; j<start+len; j++)
              {
                int32_t t = p->c[j];

                p->c[j] = MLDSA_ModQ((int64_t)t + p->c[j + len]);
                p->c[j + len] = MLDSA_ModQ((int64_t)z * MLDSA_ModQ((int64_t)t - p->c[j + len]));
              }
          }
      }

    for(int j=0; j<MLDSA_N; j++) p->c[j] = MLDSA_ModQ((int64_t)MLDSA_NINV * p->c[j]);
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         void MLDSA_Pointwise(POLY* c, const POLY* a, const POLY* b)
  * @brief      Coefficient-wise product in the NTT domain
  * @ingroup    CIPHER
  *
  * @param[out] c : Product.
  * @param[in]  a : Left polynomial.
  * @param[in]  b : Right polynomial.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static void MLDSA_Pointwise(POLY* c, const POLY* a, const POLY* b)
  {
    for(int i=0; i<MLDSA_N; i++) c->c[i] = MLDSA_ModQ((int64_t)a->c[i] * b->c[i]);
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         void MLDSA_ReducePoly(POLY* p)
  * @brief      Reduce every coefficient modulo q
  * @ingroup    CIPHER
  *
  * @param[in]  p : Polynomial.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static void MLDSA_ReducePoly(POLY* p)
  {
    for(int i=0; i<MLDSA_N; i++) p->c[i] = MLDSA_ModQ(p->c[i]);
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         void MLDSA_BitPack(uint8_t* out, int nbytes, const int32_t* coeffs, int bits)
  * @brief      Little-endian bit pack
  * @ingroup    CIPHER
  *
  * @param[out] out : Packed bytes.
  * @param[in]  nbytes : Output size.
  * @param[in]  coeffs : Coefficients.
  * @param[in]  bits : Bits per coefficient.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static void MLDSA_BitPack(uint8_t* out, int nbytes, const int32_t* coeffs, int bits)
  {
    int bitpos = 0;

    memset(out, 0, (size_t)nbytes);

    for(int i=0; i<MLDSA_N; i++)
      {
        uint32_t value = (uint32_t)coeffs[i];

        for(int b=0; b<bits; b++)
          {
            if(value & (1u << b)) out[bitpos >> 3] |= (uint8_t)(1u << (bitpos & 7));

            bitpos++;
          }
      }
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         void MLDSA_BitUnpack(const uint8_t* in, int32_t* coeffs, int bits)
  * @brief      Little-endian bit unpack
  * @ingroup    CIPHER
  *
  * @param[in]  in : Packed bytes.
  * @param[out] coeffs : Coefficients.
  * @param[in]  bits : Bits per coefficient.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static void MLDSA_BitUnpack(const uint8_t* in, int32_t* coeffs, int bits)
  {
    int bitpos = 0;

    for(int i=0; i<MLDSA_N; i++)
      {
        uint32_t value = 0;

        for(int b=0; b<bits; b++)
          {
            if(in[bitpos >> 3] & (uint8_t)(1u << (bitpos & 7))) value |= (1u << b);

            bitpos++;
          }

        coeffs[i] = (int32_t)value;
      }
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         int MLDSA_CoeffFromHalf(int nib, int eta)
  * @brief      Map a half-byte to an eta coefficient, or 128 when rejected
  * @ingroup    CIPHER
  *
  * @param[in]  nib : Half-byte.
  * @param[in]  eta : Eta.
  *
  * @return     int : Coefficient or 128.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static int MLDSA_CoeffFromHalf(int nib, int eta)
  {
    if(eta == 2)
      {
        if(nib < 15) return 2 - (nib % 5);

        return 128;
      }

    if(nib < 9) return 4 - nib;

    return 128;
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         void MLDSA_RejNtt(const uint8_t* seed, size_t seedlen, POLY* p)
  * @brief      Sample a uniform NTT-domain polynomial with SHAKE128
  * @ingroup    CIPHER
  *
  * @param[in]  seed : Seed.
  * @param[in]  seedlen : Seed length.
  * @param[out] p : Polynomial.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static void MLDSA_RejNtt(const uint8_t* seed, size_t seedlen, POLY* p)
  {
    SHAKESTATE st;
    int filled = 0;

    MLDSA_ShakeInit(&st, 168);
    MLDSA_ShakeAbsorb(&st, seed, seedlen);
    MLDSA_ShakePad(&st);

    while(filled < MLDSA_N)
      {
        uint8_t b[3];
        int32_t z;

        MLDSA_ShakeSqueeze(&st, b, 3);
        z = (int32_t)b[0] | ((int32_t)b[1] << 8) | ((int32_t)(b[2] & 0x7F) << 16);

        if(z < MLDSA_Q) p->c[filled++] = z;
      }

    MLDSA_ShakeRelease(&st);
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         void MLDSA_RejEta(const uint8_t seed[64], uint16_t nonce, int eta, POLY* p)
  * @brief      Sample a polynomial with coefficients in [-eta, eta]
  * @ingroup    CIPHER
  *
  * @param[in]  seed : 64-byte seed.
  * @param[in]  nonce : 16-bit nonce.
  * @param[in]  eta : Eta.
  * @param[out] p : Polynomial.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static void MLDSA_RejEta(const uint8_t seed[64], uint16_t nonce, int eta, POLY* p)
  {
    uint8_t ext[66];
    SHAKESTATE st;
    int filled = 0;

    memcpy(ext, seed, 64);
    ext[64] = (uint8_t)nonce;
    ext[65] = (uint8_t)(nonce >> 8);

    MLDSA_ShakeInit(&st, 136);
    MLDSA_ShakeAbsorb(&st, ext, sizeof(ext));
    MLDSA_ShakePad(&st);

    while(filled < MLDSA_N)
      {
        uint8_t b;
        int z0;
        int z1;

        MLDSA_ShakeSqueeze(&st, &b, 1);
        z0 = MLDSA_CoeffFromHalf(b & 15, eta);
        z1 = MLDSA_CoeffFromHalf(b >> 4, eta);

        if(z0 != 128 && filled < MLDSA_N) p->c[filled++] = z0;
        if(z1 != 128 && filled < MLDSA_N) p->c[filled++] = z1;
      }

    MLDSA_ShakeRelease(&st);
    MLDSA_SecureErase(ext, sizeof(ext));
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         void MLDSA_Power2Round(int32_t a, int32_t* a1, int32_t* a0)
  * @brief      Power2Round with d = 13
  * @ingroup    CIPHER
  *
  * @param[in]  a : Residue in [0, q).
  * @param[out] a1 : High part.
  * @param[out] a0 : Low part.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static void MLDSA_Power2Round(int32_t a, int32_t* a1, int32_t* a0)
  {
    int32_t high = (a + (1 << (MLDSA_D - 1)) - 1) >> MLDSA_D;

    *a1 = high;
    *a0 = a - (high << MLDSA_D);
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         void MLDSA_Decompose(int32_t a, int gamma2, int32_t* a1, int32_t* a0)
  * @brief      Decompose into high and low bits
  * @ingroup    CIPHER
  *
  * @param[in]  a : Residue in [0, q).
  * @param[in]  gamma2 : Gamma2.
  * @param[out] a1 : High bits.
  * @param[out] a0 : Low bits.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static void MLDSA_Decompose(int32_t a, int gamma2, int32_t* a1, int32_t* a0)
  {
    int32_t high = (a + 127) >> 7;
    int32_t low;

    if(gamma2 == (8380416 / 32))
      {
        high = (high * 1025 + (1 << 21)) >> 22;
        high &= 15;
      }
    else
      {
        high = (high * 11275 + (1 << 23)) >> 24;

        if(high > 43) high = 0;
      }

    low = a - high * 2 * gamma2;

    if(low > (8380416 / 2)) low -= MLDSA_Q;

    *a1 = high;
    *a0 = low;
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         int MLDSA_MakeHint(int32_t a0, int32_t a1, int gamma2)
  * @brief      Hint bit
  * @ingroup    CIPHER
  *
  * @param[in]  a0 : Low part.
  * @param[in]  a1 : High part.
  * @param[in]  gamma2 : Gamma2.
  *
  * @return     int : 1 when a hint is required.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static int MLDSA_MakeHint(int32_t a0, int32_t a1, int gamma2)
  {
    if(a0 > gamma2 || a0 < -gamma2 || (a0 == -gamma2 && a1 != 0)) return 1;

    return 0;
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         int32_t MLDSA_UseHint(int32_t a, int hint, int gamma2)
  * @brief      Recover high bits with a hint
  * @ingroup    CIPHER
  *
  * @param[in]  a : Residue in [0, q).
  * @param[in]  hint : Hint bit.
  * @param[in]  gamma2 : Gamma2.
  *
  * @return     int32_t : High bits.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static int32_t MLDSA_UseHint(int32_t a, int hint, int gamma2)
  {
    int32_t a1;
    int32_t a0;

    MLDSA_Decompose(a, gamma2, &a1, &a0);

    if(!hint) return a1;

    if(gamma2 == (8380416 / 32))
      {
        if(a0 > 0) return (a1 + 1) & 15;

        return (a1 - 1) & 15;
      }

    if(a0 > 0) return (a1 == 43) ? 0 : a1 + 1;

    return (a1 == 0) ? 43 : a1 - 1;
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         bool MLDSA_InfNormAtLeast(const POLY* p, int32_t bound)
  * @brief      Infinity-norm check
  * @ingroup    CIPHER
  *
  * @param[in]  p : Polynomial.
  * @param[in]  bound : Bound.
  *
  * @return     bool : true when some |coefficient| is at least the bound.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static bool MLDSA_InfNormAtLeast(const POLY* p, int32_t bound)
  {
    for(int i=0; i<MLDSA_N; i++)
      {
        int32_t c = p->c[i];

        if(c < 0) c = -c;
        if(c >= bound) return true;
      }

    return false;
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         bool MLDSA_LevelOk(const CIPHERMLDSA_LEVEL& level)
  * @brief      Accept only the three FIPS 204 parameter sets
  * @ingroup    CIPHER
  *
  * @param[in]  level : Parameter set.
  *
  * @return     bool : true when the set is ML-DSA-44, 65 or 87.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static bool MLDSA_LevelOk(const CIPHERMLDSA_LEVEL& level)
  {
    if(level.k == 4 && level.l == 4 && level.eta == 2 && level.tau == 39 && level.beta == 78 &&
       level.gamma1 == (1 << 17) && level.gamma2 == (8380416 / 88) && level.omega == 80 &&
       level.ctilde == 32 && level.publicbytes == 1312 && level.secretbytes == 2560 && level.signaturebytes == 2420)
      {
        return true;
      }

    if(level.k == 6 && level.l == 5 && level.eta == 4 && level.tau == 49 && level.beta == 196 &&
       level.gamma1 == (1 << 19) && level.gamma2 == (8380416 / 32) && level.omega == 55 &&
       level.ctilde == 48 && level.publicbytes == 1952 && level.secretbytes == 4032 && level.signaturebytes == 3309)
      {
        return true;
      }

    if(level.k == 8 && level.l == 7 && level.eta == 2 && level.tau == 60 && level.beta == 120 &&
       level.gamma1 == (1 << 19) && level.gamma2 == (8380416 / 32) && level.omega == 75 &&
       level.ctilde == 64 && level.publicbytes == 2592 && level.secretbytes == 4896 && level.signaturebytes == 4627)
      {
        return true;
      }

    return false;
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         int MLDSA_EtaBits(int eta)
  * @brief      Bits used to encode one eta coefficient
  * @ingroup    CIPHER
  *
  * @param[in]  eta : Eta.
  *
  * @return     int : 3 or 4.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static int MLDSA_EtaBits(int eta)
  {
    return (eta == 2) ? 3 : 4;
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         int MLDSA_ZBits(int gamma1)
  * @brief      Bits used to encode one z or mask coefficient
  * @ingroup    CIPHER
  *
  * @param[in]  gamma1 : Gamma1.
  *
  * @return     int : 18 or 20.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static int MLDSA_ZBits(int gamma1)
  {
    return (gamma1 == (1 << 17)) ? 18 : 20;
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         int MLDSA_W1Bits(int gamma2)
  * @brief      Bits used to encode one w1 coefficient
  * @ingroup    CIPHER
  *
  * @param[in]  gamma2 : Gamma2.
  *
  * @return     int : 6 or 4.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static int MLDSA_W1Bits(int gamma2)
  {
    return (gamma2 == (8380416 / 88)) ? 6 : 4;
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         void MLDSA_ExpandA(POLY* A, int k, int l, const uint8_t rho[32])
  * @brief      ExpandA
  * @ingroup    CIPHER
  *
  * @param[out] A : Matrix in NTT domain, row-major.
  * @param[in]  k : Rows.
  * @param[in]  l : Columns.
  * @param[in]  rho : Public seed.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static void MLDSA_ExpandA(POLY* A, int k, int l, const uint8_t rho[32])
  {
    for(int r=0; r<k; r++)
      {
        for(int s=0; s<l; s++)
          {
            uint8_t seed[34];

            memcpy(seed, rho, 32);
            seed[32] = (uint8_t)s;
            seed[33] = (uint8_t)r;
            MLDSA_RejNtt(seed, sizeof(seed), &A[r * l + s]);
          }
      }
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         void MLDSA_ExpandS(POLY* s1, POLY* s2, int k, int l, int eta, const uint8_t rhoprime[64])
  * @brief      ExpandS
  * @ingroup    CIPHER
  *
  * @param[out] s1 : Secret vector s1.
  * @param[out] s2 : Secret vector s2.
  * @param[in]  k : Rows.
  * @param[in]  l : Columns.
  * @param[in]  eta : Eta.
  * @param[in]  rhoprime : Secret seed.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static void MLDSA_ExpandS(POLY* s1, POLY* s2, int k, int l, int eta, const uint8_t rhoprime[64])
  {
    for(int r=0; r<l; r++) MLDSA_RejEta(rhoprime, (uint16_t)r, eta, &s1[r]);
    for(int r=0; r<k; r++) MLDSA_RejEta(rhoprime, (uint16_t)(l + r), eta, &s2[r]);
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         void MLDSA_MatVec(POLY* out, const POLY* A, const POLY* vhat, int k, int l)
  * @brief      Inverse-NTT of A times a vector already in the NTT domain
  * @ingroup    CIPHER
  *
  * @param[out] out : k polynomials.
  * @param[in]  A : Matrix.
  * @param[in]  vhat : Vector.
  * @param[in]  k : Rows.
  * @param[in]  l : Columns.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static void MLDSA_MatVec(POLY* out, const POLY* A, const POLY* vhat, int k, int l)
  {
    for(int r=0; r<k; r++)
      {
        POLY acc;

        memset(&acc, 0, sizeof(acc));

        for(int s=0; s<l; s++)
          {
            POLY prod;

            MLDSA_Pointwise(&prod, &A[r * l + s], &vhat[s]);

            for(int i=0; i<MLDSA_N; i++) acc.c[i] = MLDSA_ModQ((int64_t)acc.c[i] + prod.c[i]);
          }

        MLDSA_InvNtt(&acc);
        out[r] = acc;
      }
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         void MLDSA_ExpandMask(POLY* y, int l, const uint8_t rhoprime[64], int round, int gamma1)
  * @brief      ExpandMask
  * @ingroup    CIPHER
  *
  * @param[out] y : Mask polynomials.
  * @param[in]  l : Vector length.
  * @param[in]  rhoprime : Seed.
  * @param[in]  round : Rejection-round index.
  * @param[in]  gamma1 : Gamma1.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static void MLDSA_ExpandMask(POLY* y, int l, const uint8_t rhoprime[64], int round, int gamma1)
  {
    int bits = MLDSA_ZBits(gamma1);
    int nbytes = MLDSA_N * bits / 8;
    uint8_t raw[640];
    int32_t tmp[256];

    for(int r=0; r<l; r++)
      {
        uint8_t ext[66];
        uint16_t nonce = (uint16_t)(l * round + r);

        memcpy(ext, rhoprime, 64);
        ext[64] = (uint8_t)nonce;
        ext[65] = (uint8_t)(nonce >> 8);
        MLDSA_Shake(ext, sizeof(ext), raw, (size_t)nbytes, 136);
        MLDSA_BitUnpack(raw, tmp, bits);

        for(int i=0; i<MLDSA_N; i++) y[r].c[i] = gamma1 - tmp[i];

        MLDSA_SecureErase(ext, sizeof(ext));
      }

    MLDSA_SecureErase(raw, sizeof(raw));
    MLDSA_SecureErase(tmp, sizeof(tmp));
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         void MLDSA_SampleInBall(POLY* c, const uint8_t* seed, int seedlen, int tau)
  * @brief      SampleInBall
  * @ingroup    CIPHER
  *
  * @param[out] c : Challenge polynomial.
  * @param[in]  seed : Challenge seed.
  * @param[in]  seedlen : Seed length.
  * @param[in]  tau : Number of +-1 coefficients.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static void MLDSA_SampleInBall(POLY* c, const uint8_t* seed, int seedlen, int tau)
  {
    SHAKESTATE st;
    uint8_t sb[8];
    uint64_t signs;

    MLDSA_ShakeInit(&st, 136);
    MLDSA_ShakeAbsorb(&st, seed, (size_t)seedlen);
    MLDSA_ShakePad(&st);
    MLDSA_ShakeSqueeze(&st, sb, 8);
    signs = MLDSA_Load64LE(sb);
    memset(c, 0, sizeof(*c));

    for(int i=MLDSA_N - tau; i<MLDSA_N; i++)
      {
        uint8_t b;

        do
          {
            MLDSA_ShakeSqueeze(&st, &b, 1);
          }
        while(b > (uint8_t)i);

        c->c[i] = c->c[b];
        c->c[b] = (int32_t)(1 - 2 * (int)(signs & 1));
        signs >>= 1;
      }

    MLDSA_ShakeRelease(&st);
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         void MLDSA_PackW1(uint8_t* out, const POLY* w1, int k, int bits)
  * @brief      Pack w1
  * @ingroup    CIPHER
  *
  * @param[out] out : Packed bytes.
  * @param[in]  w1 : High bits.
  * @param[in]  k : Vector length.
  * @param[in]  bits : Bits per coefficient.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static void MLDSA_PackW1(uint8_t* out, const POLY* w1, int k, int bits)
  {
    int nbytes = MLDSA_N * bits / 8;

    for(int r=0; r<k; r++) MLDSA_BitPack(out + r * nbytes, nbytes, w1[r].c, bits);
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         bool MLDSA_Equal(const uint8_t* a, const uint8_t* b, size_t n)
  * @brief      Compare bytes
  * @ingroup    CIPHER
  *
  * @param[in]  a : Left.
  * @param[in]  b : Right.
  * @param[in]  n : Length.
  *
  * @return     bool : true when the buffers are equal.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static bool MLDSA_Equal(const uint8_t* a, const uint8_t* b, size_t n)
  {
    uint8_t diff = 0;

    for(size_t i=0; i<n; i++) diff |= (uint8_t)(a[i] ^ b[i]);

    return diff == 0;
  }


  /**-------------------------------------------------------------------------------------------------------------------
  *
  * @fn         void MLDSA_Mu(uint8_t mu[64], const uint8_t tr[64], const uint8_t* context, size_t contextlen, const uint8_t* message, size_t messagelen)
  * @brief      Pure ML-DSA message representative
  * @ingroup    CIPHER
  *
  * @param[out] mu : 64-byte representative.
  * @param[in]  tr : Public-key hash.
  * @param[in]  context : Context string.
  * @param[in]  contextlen : Context length.
  * @param[in]  message : Message.
  * @param[in]  messagelen : Message length.
  *
  * --------------------------------------------------------------------------------------------------------------------*/
  static void MLDSA_Mu(uint8_t mu[64], const uint8_t tr[64], const uint8_t* context, size_t contextlen, const uint8_t* message, size_t messagelen)
  {
    SHAKESTATE st;
    uint8_t prefix[2];

    prefix[0] = 0;
    prefix[1] = (uint8_t)contextlen;

    MLDSA_ShakeInit(&st, 136);
    MLDSA_ShakeAbsorb(&st, tr, 64);
    MLDSA_ShakeAbsorb(&st, prefix, 2);

    if(contextlen) MLDSA_ShakeAbsorb(&st, context, contextlen);
    if(messagelen) MLDSA_ShakeAbsorb(&st, message, messagelen);

    MLDSA_ShakePad(&st);
    MLDSA_ShakeSqueeze(&st, mu, 64);
    MLDSA_ShakeRelease(&st);
  }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         CIPHERMLDSACORE::CIPHERMLDSACORE()
* @brief      Constructor of class
* @ingroup    CIPHER
*
* --------------------------------------------------------------------------------------------------------------------*/
CIPHERMLDSACORE::CIPHERMLDSACORE()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void CIPHERMLDSACORE::Clean()
* @brief      Clean
* @ingroup    CIPHER
*
* --------------------------------------------------------------------------------------------------------------------*/
void CIPHERMLDSACORE::Clean()
{

}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool CIPHERMLDSACORE::KeyPair(const CIPHERMLDSA_LEVEL& level, const uint8_t seed[32], uint8_t* publickey, uint8_t* privatekey)
* @brief      ML-DSA.KeyGen from a 32-byte seed
* @ingroup    CIPHER
*
* @param[in]  level : Parameter set.
* @param[in]  seed : Key-generation seed.
* @param[out] publickey : Encoded public key.
* @param[out] privatekey : Encoded private key.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool CIPHERMLDSACORE::KeyPair(const CIPHERMLDSA_LEVEL& level, const uint8_t seed[CIPHERMLDSA_SEEDSIZE], uint8_t* publickey, uint8_t* privatekey)
{
  uint8_t input[34];
  uint8_t expanded[128];
  uint8_t tr[64];
  int etabits;
  int etabytes;
  int off;
  POLYS A;
  POLYS s1;
  POLYS s2;
  POLYS t0;

  if(!MLDSA_LevelOk(level) || !seed || !publickey || !privatekey) return false;
  if(!A.Alloc(level.k * level.l) || !s1.Alloc(level.l) || !s2.Alloc(level.k) || !t0.Alloc(level.k)) return false;

  memcpy(input, seed, 32);
  input[32] = (uint8_t)level.k;
  input[33] = (uint8_t)level.l;
  MLDSA_Shake(input, sizeof(input), expanded, sizeof(expanded), 136);

  MLDSA_ExpandA(A.p, level.k, level.l, expanded);
  MLDSA_ExpandS(s1.p, s2.p, level.k, level.l, level.eta, expanded + 32);

  memcpy(publickey, expanded, 32);
  off = 32;

  for(int r=0; r<level.k; r++)
    {
      POLY acc;
      POLY shat;

      memset(&acc, 0, sizeof(acc));

      for(int s=0; s<level.l; s++)
        {
          POLY prod;
          POLY secret = s1.p[s];

          MLDSA_ReducePoly(&secret);
          MLDSA_Ntt(&secret);
          MLDSA_Pointwise(&prod, &A.p[r * level.l + s], &secret);

          for(int i=0; i<MLDSA_N; i++) acc.c[i] = MLDSA_ModQ((int64_t)acc.c[i] + prod.c[i]);

          MLDSA_SecureErase(&secret, sizeof(secret));
        }

      MLDSA_InvNtt(&acc);

      for(int i=0; i<MLDSA_N; i++)
        {
          int32_t coeff = MLDSA_ModQ((int64_t)acc.c[i] + s2.p[r].c[i]);
          int32_t high;
          int32_t low;

          MLDSA_Power2Round(coeff, &high, &low);
          shat.c[i] = high;
          t0.p[r].c[i] = low;
        }

      MLDSA_BitPack(publickey + off, 320, shat.c, 10);
      off += 320;
      MLDSA_SecureErase(&shat, sizeof(shat));
      MLDSA_SecureErase(&acc, sizeof(acc));
    }

  MLDSA_Shake(publickey, (size_t)level.publicbytes, tr, sizeof(tr), 136);

  memcpy(privatekey, expanded, 32);
  memcpy(privatekey + 32, expanded + 96, 32);
  memcpy(privatekey + 64, tr, 64);
  off = 128;
  etabits = MLDSA_EtaBits(level.eta);
  etabytes = MLDSA_N * etabits / 8;

  for(int r=0; r<level.l; r++)
    {
      int32_t enc[256];

      for(int i=0; i<MLDSA_N; i++) enc[i] = level.eta - s1.p[r].c[i];

      MLDSA_BitPack(privatekey + off, etabytes, enc, etabits);
      off += etabytes;
      MLDSA_SecureErase(enc, sizeof(enc));
    }

  for(int r=0; r<level.k; r++)
    {
      int32_t enc[256];

      for(int i=0; i<MLDSA_N; i++) enc[i] = level.eta - s2.p[r].c[i];

      MLDSA_BitPack(privatekey + off, etabytes, enc, etabits);
      off += etabytes;
      MLDSA_SecureErase(enc, sizeof(enc));
    }

  for(int r=0; r<level.k; r++)
    {
      int32_t enc[256];

      for(int i=0; i<MLDSA_N; i++) enc[i] = (1 << (MLDSA_D - 1)) - t0.p[r].c[i];

      MLDSA_BitPack(privatekey + off, 416, enc, 13);
      off += 416;
      MLDSA_SecureErase(enc, sizeof(enc));
    }

  MLDSA_SecureErase(input, sizeof(input));
  MLDSA_SecureErase(expanded, sizeof(expanded));
  MLDSA_SecureErase(tr, sizeof(tr));

  return off == level.secretbytes;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool CIPHERMLDSACORE::Sign(const CIPHERMLDSA_LEVEL& level, const uint8_t rnd[32], const uint8_t* privatekey, const uint8_t* message, size_t messagelen, const uint8_t* context, size_t contextlen, uint8_t* signature)
* @brief      ML-DSA.Sign, hedged when rnd is random and deterministic when rnd is zero
* @ingroup    CIPHER
*
* @param[in]  level : Parameter set.
* @param[in]  rnd : 32-byte hedging seed.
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
bool CIPHERMLDSACORE::Sign(const CIPHERMLDSA_LEVEL& level, const uint8_t rnd[CIPHERMLDSA_RNDSIZE], const uint8_t* privatekey, const uint8_t* message, size_t messagelen, const uint8_t* context, size_t contextlen, uint8_t* signature)
{
  const uint8_t* rho;
  const uint8_t* key;
  const uint8_t* tr;
  const uint8_t* cursor;
  int etabits;
  int etabytes;
  int zbits;
  int zbytes;
  int w1bits;
  int w1bytes;
  int maxvec;
  uint8_t mu[64];
  uint8_t rhoprime[64];
  uint8_t kin[128];
  uint8_t* sig = NULL;
  uint8_t* hints = NULL;
  bool status = false;
  POLYS A;
  POLYS s1;
  POLYS s2;
  POLYS t0;
  POLYS y;
  POLYS w;
  POLYS w0;
  POLYS w1;
  POLYS cs;

  if(!MLDSA_LevelOk(level) || !rnd || !privatekey || !signature) return false;
  if(contextlen > 255) return false;
  if(messagelen && !message) return false;
  if(contextlen && !context) return false;

  maxvec = (level.k > level.l) ? level.k : level.l;
  if(!A.Alloc(level.k * level.l) || !s1.Alloc(level.l) || !s2.Alloc(level.k) || !t0.Alloc(level.k) ||
     !y.Alloc(level.l) || !w.Alloc(level.k) || !w0.Alloc(level.k) || !w1.Alloc(level.k) || !cs.Alloc(maxvec))
    {
      return false;
    }

  hints = (uint8_t*)malloc((size_t)level.k * MLDSA_N);
  sig = (uint8_t*)malloc((size_t)level.signaturebytes);
  if(!hints || !sig)
    {
      free(hints);
      free(sig);
      return false;
    }

  rho = privatekey;
  key = privatekey + 32;
  tr = privatekey + 64;
  cursor = privatekey + 128;
  etabits = MLDSA_EtaBits(level.eta);
  etabytes = MLDSA_N * etabits / 8;

  for(int r=0; r<level.l; r++)
    {
      int32_t tmp[256];

      MLDSA_BitUnpack(cursor, tmp, etabits);
      cursor += etabytes;

      for(int i=0; i<MLDSA_N; i++) s1.p[r].c[i] = level.eta - tmp[i];
    }

  for(int r=0; r<level.k; r++)
    {
      int32_t tmp[256];

      MLDSA_BitUnpack(cursor, tmp, etabits);
      cursor += etabytes;

      for(int i=0; i<MLDSA_N; i++) s2.p[r].c[i] = level.eta - tmp[i];
    }

  for(int r=0; r<level.k; r++)
    {
      int32_t tmp[256];

      MLDSA_BitUnpack(cursor, tmp, 13);
      cursor += 416;

      for(int i=0; i<MLDSA_N; i++) t0.p[r].c[i] = (1 << (MLDSA_D - 1)) - tmp[i];
    }

  for(int r=0; r<level.l; r++)
    {
      MLDSA_ReducePoly(&s1.p[r]);
      MLDSA_Ntt(&s1.p[r]);
    }

  for(int r=0; r<level.k; r++)
    {
      MLDSA_ReducePoly(&s2.p[r]);
      MLDSA_Ntt(&s2.p[r]);
      MLDSA_ReducePoly(&t0.p[r]);
      MLDSA_Ntt(&t0.p[r]);
    }

  MLDSA_ExpandA(A.p, level.k, level.l, rho);
  MLDSA_Mu(mu, tr, context, contextlen, message, messagelen);
  memcpy(kin, key, 32);
  memcpy(kin + 32, rnd, 32);
  memcpy(kin + 64, mu, 64);
  MLDSA_Shake(kin, sizeof(kin), rhoprime, sizeof(rhoprime), 136);

  zbits = MLDSA_ZBits(level.gamma1);
  zbytes = MLDSA_N * zbits / 8;
  w1bits = MLDSA_W1Bits(level.gamma2);
  w1bytes = MLDSA_N * w1bits / 8;

  for(int round=0; round<MLDSA_MAXROUNDS; round++)
    {
      POLY chat;
      uint8_t ctilde[64];
      uint8_t w1pack[1536];
      int ones = 0;
      int off;
      bool reject = false;

      MLDSA_ExpandMask(y.p, level.l, rhoprime, round, level.gamma1);

      for(int r=0; r<level.l; r++)
        {
          cs.p[r] = y.p[r];
          MLDSA_ReducePoly(&cs.p[r]);
          MLDSA_Ntt(&cs.p[r]);
        }

      MLDSA_MatVec(w.p, A.p, cs.p, level.k, level.l);

      for(int r=0; r<level.k; r++)
        {
          for(int i=0; i<MLDSA_N; i++)
            {
              int32_t high;
              int32_t low;

              MLDSA_Decompose(w.p[r].c[i], level.gamma2, &high, &low);
              w1.p[r].c[i] = high;
              w0.p[r].c[i] = low;
            }
        }

      MLDSA_PackW1(w1pack, w1.p, level.k, w1bits);

      {
        SHAKESTATE st;

        MLDSA_ShakeInit(&st, 136);
        MLDSA_ShakeAbsorb(&st, mu, 64);
        MLDSA_ShakeAbsorb(&st, w1pack, (size_t)(level.k * w1bytes));
        MLDSA_ShakePad(&st);
        MLDSA_ShakeSqueeze(&st, ctilde, (size_t)level.ctilde);
        MLDSA_ShakeRelease(&st);
      }

      MLDSA_SampleInBall(&chat, ctilde, level.ctilde, level.tau);
      MLDSA_ReducePoly(&chat);
      MLDSA_Ntt(&chat);

      for(int r=0; r<level.l; r++)
        {
          POLY prod;

          MLDSA_Pointwise(&prod, &chat, &s1.p[r]);
          MLDSA_InvNtt(&prod);

          for(int i=0; i<MLDSA_N; i++) y.p[r].c[i] += MLDSA_Center(prod.c[i]);

          if(MLDSA_InfNormAtLeast(&y.p[r], level.gamma1 - level.beta)) reject = true;
        }

      if(!reject)
        {
          for(int r=0; r<level.k; r++)
            {
              POLY prod;

              MLDSA_Pointwise(&prod, &chat, &s2.p[r]);
              MLDSA_InvNtt(&prod);

              for(int i=0; i<MLDSA_N; i++) w0.p[r].c[i] -= MLDSA_Center(prod.c[i]);

              if(MLDSA_InfNormAtLeast(&w0.p[r], level.gamma2 - level.beta)) reject = true;
            }
        }

      if(!reject)
        {
          for(int r=0; r<level.k; r++)
            {
              POLY prod;

              MLDSA_Pointwise(&prod, &chat, &t0.p[r]);
              MLDSA_InvNtt(&prod);

              if(reject) continue;

              for(int i=0; i<MLDSA_N; i++) cs.p[r].c[i] = MLDSA_Center(prod.c[i]);

              if(MLDSA_InfNormAtLeast(&cs.p[r], level.gamma2)) reject = true;
            }
        }

      if(!reject)
        {
          for(int r=0; r<level.k; r++)
            {
              for(int i=0; i<MLDSA_N; i++)
                {
                  int bit = MLDSA_MakeHint(w0.p[r].c[i] + cs.p[r].c[i], w1.p[r].c[i], level.gamma2);

                  hints[r * MLDSA_N + i] = (uint8_t)bit;
                  ones += bit;
                }
            }

          if(ones > level.omega) reject = true;
        }

      if(reject) continue;

      memcpy(sig, ctilde, (size_t)level.ctilde);
      off = level.ctilde;

      for(int r=0; r<level.l; r++)
        {
          int32_t enc[256];

          for(int i=0; i<MLDSA_N; i++) enc[i] = level.gamma1 - y.p[r].c[i];

          MLDSA_BitPack(sig + off, zbytes, enc, zbits);
          off += zbytes;
        }

      memset(sig + off, 0, (size_t)(level.omega + level.k));

      {
        int index = 0;

        for(int r=0; r<level.k; r++)
          {
            for(int i=0; i<MLDSA_N; i++)
              {
                if(hints[r * MLDSA_N + i]) sig[off + index++] = (uint8_t)i;
              }

            sig[off + level.omega + r] = (uint8_t)index;
          }
      }

      if(off + level.omega + level.k == level.signaturebytes)
        {
          memcpy(signature, sig, (size_t)level.signaturebytes);
          status = true;
        }

      break;
    }

  MLDSA_SecureErase(mu, sizeof(mu));
  MLDSA_SecureErase(rhoprime, sizeof(rhoprime));
  MLDSA_SecureErase(kin, sizeof(kin));

  if(hints)
    {
      MLDSA_SecureErase(hints, (size_t)level.k * MLDSA_N);
      free(hints);
    }

  if(sig)
    {
      MLDSA_SecureErase(sig, (size_t)level.signaturebytes);
      free(sig);
    }

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool CIPHERMLDSACORE::Verify(const CIPHERMLDSA_LEVEL& level, const uint8_t* publickey, const uint8_t* message, size_t messagelen, const uint8_t* context, size_t contextlen, const uint8_t* signature)
* @brief      ML-DSA.Verify
* @ingroup    CIPHER
*
* @param[in]  level : Parameter set.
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
bool CIPHERMLDSACORE::Verify(const CIPHERMLDSA_LEVEL& level, const uint8_t* publickey, const uint8_t* message, size_t messagelen, const uint8_t* context, size_t contextlen, const uint8_t* signature)
{
  const uint8_t* ctilde;
  const uint8_t* cursor;
  int zbits;
  int zbytes;
  int w1bits;
  int w1bytes;
  int index = 0;
  uint8_t tr[64];
  uint8_t mu[64];
  uint8_t ctilde2[64];
  uint8_t w1pack[1536];
  uint8_t* hints = NULL;
  bool status = false;
  POLYS A;
  POLYS z;
  POLYS t1;
  POLYS w;
  POLY chat;

  if(!MLDSA_LevelOk(level) || !publickey || !signature) return false;
  if(contextlen > 255) return false;
  if(messagelen && !message) return false;
  if(contextlen && !context) return false;
  if(!A.Alloc(level.k * level.l) || !z.Alloc(level.l) || !t1.Alloc(level.k) || !w.Alloc(level.k)) return false;

  hints = (uint8_t*)malloc((size_t)level.k * MLDSA_N);
  if(!hints) return false;

  memset(hints, 0, (size_t)level.k * MLDSA_N);

  zbits = MLDSA_ZBits(level.gamma1);
  zbytes = MLDSA_N * zbits / 8;
  w1bits = MLDSA_W1Bits(level.gamma2);
  w1bytes = MLDSA_N * w1bits / 8;
  ctilde = signature;
  cursor = signature + level.ctilde;

  for(int r=0; r<level.l; r++)
    {
      int32_t tmp[256];

      MLDSA_BitUnpack(cursor, tmp, zbits);
      cursor += zbytes;

      for(int i=0; i<MLDSA_N; i++) z.p[r].c[i] = level.gamma1 - tmp[i];

      if(MLDSA_InfNormAtLeast(&z.p[r], level.gamma1 - level.beta))
        {
          free(hints);
          return false;
        }
    }

  for(int r=0; r<level.k; r++)
    {
      int nxt = cursor[level.omega + r];

      if(nxt < index || nxt > level.omega)
        {
          free(hints);
          return false;
        }

      for(int j=index; j<nxt; j++)
        {
          if(j > index && cursor[j] <= cursor[j - 1])
            {
              free(hints);
              return false;
            }

          hints[r * MLDSA_N + cursor[j]] = 1;
        }

      index = nxt;
    }

  for(int j=index; j<level.omega; j++)
    {
      if(cursor[j])
        {
          free(hints);
          return false;
        }
    }

  cursor = publickey + 32;

  for(int r=0; r<level.k; r++)
    {
      MLDSA_BitUnpack(cursor, t1.p[r].c, 10);
      cursor += 320;

      for(int i=0; i<MLDSA_N; i++) t1.p[r].c[i] = (t1.p[r].c[i] << MLDSA_D) % MLDSA_Q;
    }

  MLDSA_Shake(publickey, (size_t)level.publicbytes, tr, sizeof(tr), 136);
  MLDSA_Mu(mu, tr, context, contextlen, message, messagelen);
  MLDSA_ExpandA(A.p, level.k, level.l, publickey);

  for(int r=0; r<level.l; r++)
    {
      MLDSA_ReducePoly(&z.p[r]);
      MLDSA_Ntt(&z.p[r]);
    }

  MLDSA_MatVec(w.p, A.p, z.p, level.k, level.l);
  MLDSA_SampleInBall(&chat, ctilde, level.ctilde, level.tau);
  MLDSA_ReducePoly(&chat);
  MLDSA_Ntt(&chat);

  for(int r=0; r<level.k; r++)
    {
      POLY shifted = t1.p[r];
      POLY prod;

      MLDSA_Ntt(&shifted);
      MLDSA_Pointwise(&prod, &chat, &shifted);
      MLDSA_InvNtt(&prod);

      for(int i=0; i<MLDSA_N; i++)
        {
          int32_t coeff = MLDSA_ModQ((int64_t)w.p[r].c[i] - prod.c[i]);

          w.p[r].c[i] = MLDSA_UseHint(coeff, hints[r * MLDSA_N + i], level.gamma2);
        }
    }

  MLDSA_PackW1(w1pack, w.p, level.k, w1bits);

  {
    SHAKESTATE st;

    MLDSA_ShakeInit(&st, 136);
    MLDSA_ShakeAbsorb(&st, mu, 64);
    MLDSA_ShakeAbsorb(&st, w1pack, (size_t)(level.k * w1bytes));
    MLDSA_ShakePad(&st);
    MLDSA_ShakeSqueeze(&st, ctilde2, (size_t)level.ctilde);
    MLDSA_ShakeRelease(&st);
  }

  status = MLDSA_Equal(ctilde, ctilde2, (size_t)level.ctilde);

  MLDSA_SecureErase(tr, sizeof(tr));
  MLDSA_SecureErase(mu, sizeof(mu));
  MLDSA_SecureErase(ctilde2, sizeof(ctilde2));
  free(hints);

  return status;
}
