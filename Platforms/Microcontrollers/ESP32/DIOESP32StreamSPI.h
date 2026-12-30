/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOESP32StreamSPI.h
* 
* @class      DIOESP32STREAMSPI
* @brief      Data Input/Output ESP32 Stream SPI class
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

#if defined(DIO_ACTIVE) && defined(DIO_STREAMSPI_ACTIVE)

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "driver/spi_master.h"

#include "DIOStreamSPI.h"


/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/


/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class DIOESP32STREAMSPI : public DIOSTREAMSPI
{
  public:
                                DIOESP32STREAMSPI             ();
    virtual                    ~DIOESP32STREAMSPI             ();

    bool                        Open                          ();
    bool                        Close                         ();

    using DIOSTREAMSPI::Write;
    XDWORD                      Write                         (XBYTE* buffer, XDWORD size);

    bool                        TransferBuffer                (XBYTE* bufferread, XBYTE* bufferwrite, XDWORD size);

  private:

    bool                        Transfer                      (XBYTE* bufferread, XBYTE* bufferwrite, XDWORD size);
    void                        ReleaseDriver                 ();

    void                        Clean                         ();

    int                         spihost;
    spi_device_handle_t         device;
    XDWORD                      maxtransfer;
    XBYTE                       spimode;
    XBYTE                       nbitsword;
    bool                        isopen;
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/


#endif
