/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOMic_XEvent.h
* 
* @class      DIOMIC_XEVENT
* @brief      Data Input/Output Mic extended event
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

#ifdef DIO_MIC_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XEvent.h"
#include "XString.h"



/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

enum DIOMIC_XEVENT_TYPE
{
  DIOMIC_XEVENT_TYPE_UNKNOWN                    = XEVENT_TYPE_MIC ,
  DIOMIC_XEVENT_TYPE_OPENED                                       ,
  DIOMIC_XEVENT_TYPE_CLOSED                                       ,
  DIOMIC_XEVENT_TYPE_SAMPLE                                       ,
  DIOMIC_XEVENT_TYPE_ERROR                                        ,
};



/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class DIOMIC;
class DIOMICSAMPLE;

class DIOMIC_XEVENT : public XEVENT
{
  public:
                        DIOMIC_XEVENT                 (XSUBJECT* subject, XDWORD type = DIOMIC_XEVENT_TYPE_UNKNOWN, XDWORD family = XEVENT_TYPE_MIC);
    virtual            ~DIOMIC_XEVENT                 ();

    DIOMIC*             GetMic                        ();
    void                SetMic                        (DIOMIC* mic);

    DIOMICSAMPLE*       GetSample                     ();
    void                SetSample                     (DIOMICSAMPLE* sample);

    XDWORD              GetErrorCode                  ();
    void                SetErrorCode                  (XDWORD code);

    XSTRING*            GetErrorMessage               ();

  private:

    void                Clean                         ();

    DIOMIC*             mic;
    DIOMICSAMPLE*       sample;
    XDWORD              errorcode;
    XSTRING             errormessage;
};



/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/




#endif
