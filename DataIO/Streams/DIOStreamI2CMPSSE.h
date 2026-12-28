/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOStreamI2CMPSSE.h
* 
* @class      DIOSTREAMI2CMPSSE
* @brief      Data Input/Output Stream I2C MPSSE class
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

#include "DIOStreamI2C.h"

/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class DIOMPSSE;

class DIOSTREAMI2CMPSSE : public DIOSTREAMI2C
{
  public:
                                  DIOSTREAMI2CMPSSE                       ();
    virtual                      ~DIOSTREAMI2CMPSSE                       ();

    bool                          Open                                    ();

    bool                          WaitToFilledReadingBuffer               (int filledto = DIOSTREAM_SOMETHINGTOREAD, int timeout = XTIMER_INFINITE);

    XDWORD                        ReadDirect                              (XBYTE* buffer, XDWORD size);
    XDWORD                        WriteDirect                             (XBYTE* buffer, XDWORD size);

    bool                          Close                                   ();

  private:

    void                          Clean                                   ();

    static void                   ThreadConnection                        (void* data);

    DIOMPSSE*                     diompsse;
    XWORD                         sizeread;
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/
