/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       CipherMLDSA65.h
* 
* @class      CIPHERMLDSA65
* @brief      ML-DSA-65 (FIPS 204) signature scheme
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

#include "XBuffer.h"
#include "CipherMLDSA65Core.h"


/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/


/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class CIPHERMLDSA65
{
  public:
                                            CIPHERMLDSA65                    ();
    virtual                                ~CIPHERMLDSA65                    ();

    bool                                    KeyPair_Create                   (XBUFFER& publickey, XBUFFER& privatekey);
    bool                                    Sign                             (XBUFFER& privatekey, XBUFFER& message, XBUFFER& signature);
    bool                                    Verify                           (XBUFFER& publickey, XBUFFER& message, XBUFFER& signature);

  private:
    bool                                    Random                           (XBYTE* data, XDWORD size);
    void                                    Clean                            ();
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/
