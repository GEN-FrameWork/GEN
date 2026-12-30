/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOESP32Factory.h
* 
* @class      DIOESP32FACTORY
* @brief      Data Input/Output ESP32 class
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

#ifdef DIO_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOFactory.h"

/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

/*---- CLASS ---------------------------------------------------------------------------------------------------------*/


class DIOESP32FACTORY : public DIOFACTORY
{
  public:

    #ifdef ANYTYPEOFDIOSTREAMIO
    virtual DIOSTREAMENUMDEVICES*         CreateStreamEnumDevices       (DIOSTREAMENUMTYPE type);
    virtual bool                          DeleteStreamEnumDevices       (DIOSTREAMENUMDEVICES* enumdevices);
    virtual DIOSTREAM*                    CreateStreamIO                (DIOSTREAMCONFIG* config);
    virtual bool                          DeleteStreamIO                (DIOSTREAM* diostream);
    #endif

    #ifdef DIO_WIFIMANAGERMODE_ACTIVE
    virtual DIOWIFIMANAGERMODE*           CreateWifiManagerMode         ();
    virtual bool                          DeleteWifiManagerMode         (DIOWIFIMANAGERMODE* wifimanagermode);
    #endif

    #ifdef DIO_LEDNEOPIXELWS2812B_ACTIVE    
    virtual DIOLEDNEOPIXELWS2812B*        CreateLedNeopixelWS2812B      ();
    virtual bool                          DeleteLedNeopixelWS2812B      (DIOLEDNEOPIXELWS2812B* ledneopixelws2812b);
    #endif
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/

#endif

