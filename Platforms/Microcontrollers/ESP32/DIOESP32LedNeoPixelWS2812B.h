/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOESP32LedNeoPixelWS2812B.h
* 
* @class      DIOESP32LEDNEOPIXELWS2812B
* @brief      PLATFORM_ESP32 Data Input/Output Led NeoPixel WS2812B class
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

#ifdef DIO_LEDNEOPIXELWS2812B_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOLedNeoPixelWS2812B.h"


/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define DIOESP32LEDNEOPIXELWS2812B_RESOLUTION       10000000  // 0.1 us per tick
#define DIOESP32LEDNEOPIXELWS2812B_T0H              3
#define DIOESP32LEDNEOPIXELWS2812B_T0L              9
#define DIOESP32LEDNEOPIXELWS2812B_T1H              9
#define DIOESP32LEDNEOPIXELWS2812B_T1L              3
#define DIOESP32LEDNEOPIXELWS2812B_RESET            300       // microseconds
#define DIOESP32LEDNEOPIXELWS2812B_TIMEOUT          1000      // milliseconds
#define DIOESP32LEDNEOPIXELWS2812B_MAXLED           1024


/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class DIOESP32LEDNEOPIXELWS2812B : public DIOLEDNEOPIXELWS2812B
{
  public:
                              DIOESP32LEDNEOPIXELWS2812B    ();
    virtual                  ~DIOESP32LEDNEOPIXELWS2812B    ();

    bool                      Ini                           (XDWORD nled);
    bool                      Send                          ();
    bool                      End                           ();

  private:

    void                      Release                       ();

    void                      Clean                         ();

    void*                     channel;
    void*                     encoder;
    bool                      isenabled;
    XBUFFER                   sendbuffer;
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/


#endif
