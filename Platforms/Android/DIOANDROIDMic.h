/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOANDROIDMic.h
* 
* @class      DIOANDROIDMIC
* @brief      ANDROID Data Input/Output Mic class (AAudio capture)
* @ingroup    PLATFORM_ANDROID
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

#ifdef DIO_MIC_ACTIVE
#ifdef DIO_MIC_ANDROID_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOMic.h"



/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

// Opaque handle: NDK typedefs AAudioStream as `struct AAudioStreamStruct` — do not forward-declare
// `struct AAudioStream` (conflicts with the typedef when AAudio.h is included in the .cpp).



/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class DIOANDROIDMIC : public DIOMIC
{
  public:
                            DIOANDROIDMIC                 ();
    virtual                ~DIOANDROIDMIC                 ();

  protected:

    virtual bool            OpenDevice                    ();
    virtual bool            CloseDevice                   ();
    virtual bool            CaptureOneSample              (DIOMICSAMPLE& sample);

  private:

    void                    Clean                         ();

    void*                   stream;   // AAudioStream* (opaque; AAudio requires API 26+)
    XDWORD                  rate;
    XDWORD                  channels;
};



/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/




#endif
#endif
