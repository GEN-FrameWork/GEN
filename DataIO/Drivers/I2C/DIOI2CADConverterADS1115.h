/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOI2CADConverterADS1115.h
* 
* @class      DIOI2CADCONVERTERADS1115
* @brief      Data Input/Output I2C ADS1115 (16-bit AD converter) class
* @ingroup    DATAIO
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

#include <stdio.h>

#include "XBase.h"

#include "DIODeviceI2C.h"

/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define DIOI2CADCONVERTERADS1115_ADDRESS                 0x48

#define DIOI2CADCONVERTERADS1115_CHANNEL_A0              0
#define DIOI2CADCONVERTERADS1115_CHANNEL_A1              1
#define DIOI2CADCONVERTERADS1115_CHANNEL_A2              2
#define DIOI2CADCONVERTERADS1115_CHANNEL_A3              3

/*---- CLASS ---------------------------------------------------------------------------------------------------------*/


class DIOI2CADCONVERTERADS1115 : public DIODEVICEI2C
{
  public:

                              DIOI2CADCONVERTERADS1115    ();
    virtual                  ~DIOI2CADCONVERTERADS1115    ();

    bool                      ReadChannel                 (XBYTE channel, XWORDSIG& raw, float& voltage);

    bool                      End                         ();

  private:

    bool                      IniDevice                   ();

    bool                      WriteRegister               (XBYTE reg, XWORD value);
    bool                      ReadRegister                (XBYTE reg, XWORD& value);

    void                      Clean                       ();
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/
