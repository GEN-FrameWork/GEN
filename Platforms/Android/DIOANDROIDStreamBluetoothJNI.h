/**-------------------------------------------------------------------------------------------------------------------
*
* @file       DIOANDROIDStreamBluetoothJNI.h
*
* @class      DIOANDROIDSTREAMBLUETOOTHJNI
* @brief      ANDROID Data Input/Output Stream Bluetooth JNI helpers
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

#if defined(DIO_ACTIVE) && (defined(DIO_STREAMBLUETOOTH_ACTIVE) || defined(DIO_STREAMBLUETOOTHLE_ACTIVE))

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include <jni.h>

#include "XString.h"

/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define DIOANDROIDSTREAMBLUETOOTHJNI_SPPUUID          "00001101-0000-1000-8000-00805F9B34FB"
#define DIOANDROIDSTREAMBLUETOOTHJNI_BONDNONE         10
#define DIOANDROIDSTREAMBLUETOOTHJNI_BONDBONDING      11
#define DIOANDROIDSTREAMBLUETOOTHJNI_BONDBONDED       12

/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class DIOANDROIDSTREAMBLUETOOTHJNI
{
  public:

    static bool             IsReady                         ();
    static jobject          GetContext                      ();
    static jobject          GetAdapter                      ();
    static void             Release                         (jobject object);

    static bool             ExceptionPending                ();

    static bool             JStringToXString                (jstring value, XSTRING& result);
    static jstring          NewJString                      (XSTRING& value);
    static jobject          CreateSPPUUID                   ();

    static jclass           FindClass                       (const char* name);
    static jclass           FindApplicationClass            (const char* name);
};

/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/

#endif
