/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOMic.h
* 
* @class      DIOMIC
* @brief      Data Input/Output Mic class (capture)
* @ingroup    DATAIO
*
* Hierarchy: DIOMIC -> DIOWINDOWSMIC (Windows) / DIOLINUXMIC (Linux) / DIOANDROIDMIC (Android).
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

#include "XSubject.h"
#include "XString.h"
#include "XBuffer.h"

#include "DIOMicConfig.h"
#include "DIOMicSample.h"



/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/



/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class XMUTEX;
class XTHREADCOLLECTED;
class DIOMICCONFIG;

class DIOMIC : public XSUBJECT
{
  public:
                            DIOMIC                        ();
    virtual                ~DIOMIC                        ();

    virtual bool            Ini                           ();
    virtual bool            End                           ();

    DIOMICCONFIG*           GetConfig                     ();
    void                    SetConfig                     (DIOMICCONFIG* config);

    virtual bool            Open                          ();
    virtual bool            Close                         ();
    virtual bool            IsOpen                        ();

    virtual bool            Start                         ();
    virtual bool            Stop                          ();
    virtual bool            IsCapturing                   ();

    virtual bool            GetLastSample                 (DIOMICSAMPLE& sample);

    // Steal accumulated PCM since the last Take (capture thread appends every buffer).
    // Avoids dropping audio when the UI polls slower than the WASAPI/ALSA period.
    bool                    TakePendingPCM                (XBUFFER& out, XDWORD& samplerate, XDWORD& channels, XDWORD& nsamples);
    bool                    ClearPendingPCM               ();

    XSTRING*                GetLastError                  ();
    XDWORD                  GetLastErrorCode              ();

  protected:

    virtual bool            OpenDevice                    () = 0;
    virtual bool            CloseDevice                   () = 0;
    virtual bool            StartDevice                   ();
    virtual bool            StopDevice                    ();
    virtual bool            CaptureOneSample              (DIOMICSAMPLE& sample) = 0;

    bool                    SetLastSample                 (DIOMICSAMPLE& sample);
    void                    SetLastError                  (XDWORD code, XCHAR* message);
    void                    PostMicEvent                  (XDWORD type);

    static void             ThreadCapture                 (void* param);

    DIOMICCONFIG*           config;
    bool                    isopen;
    bool                    iscapturing;

    DIOMICSAMPLE            lastsample;
    XMUTEX*                 samplemutex;
    XQWORD                  samplesequence;

    XBUFFER                 pendingpcm;          // interleaved S16LE queued by capture thread
    XDWORD                  pendingsamplerate;
    XDWORD                  pendingchannels;
    XDWORD                  pendingnsamples;

    XTHREADCOLLECTED*       xthreadcapture;

    XSTRING                 lasterror;
    XDWORD                  lasterrorcode;

  private:

    void                    Clean                         ();
};



/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/




#endif
