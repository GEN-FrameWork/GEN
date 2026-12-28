/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOStreamUSB.h
* 
* @class      DIOSTREAMUSB
* @brief      Data Input/Output Stream USB class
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

#include "DIOStreamUSBConfig.h"
#include "DIOStream.h"

/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

/*---- CLASS ---------------------------------------------------------------------------------------------------------*/


class DIOSTREAMUSB : public DIOSTREAM
{
  public:
                                  DIOSTREAMUSB                      ();
    virtual                      ~DIOSTREAMUSB                      ();

    DIOSTREAMCONFIG*              GetConfig                         ();
    virtual bool                  SetConfig                         (DIOSTREAMCONFIG* config);

    virtual DIOSTREAMSTATUS       GetStatus                  ();
    virtual bool                  Open                              ();

    virtual bool                  Close                             ();

    virtual bool                  CleanBuffers                      ();

    bool                          IsRawMode                         ();
    void                          SetRawMode                        (bool israwmode);

    virtual bool                  ClaimInterface                    (int interfaceindex);
    virtual bool                  ReleaseInterface                  (int interfaceindex);

    virtual int                   ControlTransfer                   (XBYTE requesttype, XBYTE request, XWORD value, XWORD index, XBYTE* buffer, XWORD size, int timeout);
    virtual int                   BulkWrite                         (XBYTE endpoint, XBYTE* buffer, XDWORD size, int timeout);
    virtual int                   BulkRead                          (XBYTE endpoint, XBYTE* buffer, XDWORD size, int timeout);

    XBYTE                         GetBulkInEndpoint                 ();
    XBYTE                         GetBulkOutEndpoint                ();
    XWORD                         GetBulkMaxPacketSize              ();

  protected:

    DIOSTREAMUSBCONFIG*           config;
    bool                          israwmode;
    bool                          isinterfaceclaimed;
    XBYTE                         bulkinendpoint;
    XBYTE                         bulkoutendpoint;
    XWORD                         bulkmaxpacketsize;

  private:

    void                          Clean                             ();
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/

