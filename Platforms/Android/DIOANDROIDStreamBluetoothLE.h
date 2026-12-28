/**-------------------------------------------------------------------------------------------------------------------
*
* @file       DIOANDROIDStreamBluetoothLE.h
*
* @class      DIOANDROIDSTREAMBLUETOOTHLE
* @brief      ANDROID Data Input/Output Stream Bluetooth LE class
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

#if defined(DIO_ACTIVE) && defined(DIO_STREAMBLUETOOTHLE_ACTIVE)

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XThreadCollected.h"

#include "DIOStreamBluetoothLE.h"

/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define DIOANDROIDSTREAMBLUETOOTHLE_GATTWRITEDEFAULT    20

/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class XMUTEX;

class DIOANDROIDSTREAMBLUETOOTHLE : public DIOSTREAMBLUETOOTHLE
{
  public:
                              DIOANDROIDSTREAMBLUETOOTHLE           ();
    virtual                  ~DIOANDROIDSTREAMBLUETOOTHLE           ();

    bool                      Open                                  ();
    bool                      Disconnect                            ();
    bool                      Close                                 ();

    void                      OnValue                               (XBYTE* data, XDWORD size);

  private:

    bool                      ConnectGatt                           ();
    bool                      WaitConnection                        (int timeout);
    bool                      WaitOperation                         (int timeout);
    bool                      EnableNotify                          (bool indicate);
    bool                      ReadCharacteristic                    (XBUFFER& value);
    bool                      WriteCharacteristic                   (XBUFFER& value);
    bool                      FindCharacteristic                    ();
    bool                      CallClientBoolean                     (const char* name, const char* signature);
    int                       CallClientInt                         (const char* name, const char* signature);
    bool                      CopyJavaBytes                         (void* javaarray, XBUFFER& value);
    void                      PumpNotify                            ();
    void                      CloseGatt                             ();

    static void               ThreadConnection                      (void* param);

    void                      Clean                                 ();

    void*                     javaadapter;
    void*                     javaclient;
    XTHREADCOLLECTED*         threadconnection;
    XMUTEX*                   xmutexgatt;
    bool                      isnotify;
    bool                      closerrequested;
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/

#endif
