/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       XESP32Rand.h
* 
* @class      XESP32RAND
* @brief      eXtended utils ESP32 rand class
* @ingroup    PLATFORM_ESP32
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

#include "XRand.h"

/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define XESP32RAND_RADIO_WIFI               0x01
#define XESP32RAND_RADIO_BLUETOOTH          0x02


/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class XESP32RAND : public XRAND
{
  public:
													XESP32RAND        ();
    virtual 				     ~XESP32RAND        ();

    virtual bool          Ini               ();
    virtual bool          IsCryptographicallySecure ();
    virtual bool          Generate          (XBYTE* buffer, XDWORD size);
    int                   MaxElements       (int max);
    int                   Max               (int max);
    int                   Between           (int min, int max);

    static void           SetRadioActive    (int radio, bool active);
    static void           PrepareRadioStart ();

  private:

    void                  Clean             ();

    static void           EnableInternalEntropy  ();
    static void           DisableInternalEntropy ();

    static int            radios;
    static bool           internalentropy;
    static bool           radiostarting;
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/

