/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOStreamBluetoothLEConfig.h
* 
* @class      DIOSTREAMBLUETOOTHLECONFIG
* @brief      Data Input/Output Stream Bluetooth LE Config class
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

#include "DIOMAC.h"
#include "DIOStreamConfig.h"

/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class DIOSTREAMBLUETOOTHLECONFIG : public DIOSTREAMCONFIG
{
  public:
                               DIOSTREAMBLUETOOTHLECONFIG    ();
    virtual                   ~DIOSTREAMBLUETOOTHLECONFIG    ();

    DIOMAC*                    GetRemoteMAC                  ();

    XSTRING*                   GetServiceUUID                ();
    XSTRING*                   GetCharacteristicUUID         ();

    int                        GetConnectTimeout             ();
    void                       SetConnectTimeout             (int connecttimeout);

  protected:

    DIOMAC                     remoteMAC;
    XSTRING                    serviceUUID;
    XSTRING                    characteristicUUID;
    int                        connecttimeout;

  private:

    void                       Clean                         ();
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/
