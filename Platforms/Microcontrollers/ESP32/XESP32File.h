/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       XESP32File.h
* 
* @class      XESP32FILE
* @brief      eXtended ESP32 File class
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

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "ff.h"

#include "XBase.h"
#include "XFile.h"
#include "XPath.h"


/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class CIPHER;

class XESP32FILE : public XFILE
{
  public:
                      XESP32FILE                ();
    virtual          ~XESP32FILE                ();

    bool              Exist                     (XCHAR* path);
    bool              Open                      (XCHAR* path, bool readonly = true);
    bool              Create                    (XCHAR* path);

    bool              SetSize                   (XQWORD size);
    bool              GetPosition               (XQWORD& position);
    bool              SetPosition               (XQWORD position);

    bool              Read                      (XBYTE* buffer, XDWORD size , CIPHER* cipher = NULL);
    bool              Read                      (XBYTE* buffer, XDWORD* size, CIPHER* cipher = NULL);
    bool              Write                     (XBYTE* buffer, XDWORD size , CIPHER* cipher = NULL);
    bool              Flush                     ();
    bool              Close                     ();

    bool              Erase                     (XCHAR* path, bool overwrite = false);
    bool              Rename                    (XCHAR* pathold, XCHAR* pathnew);

    FILE*             CreateStructHandle        ();
    bool              DeleteStructHandle        ();

    static bool       ConvertPath               (XCHAR* path, XBUFFER& xbuffer);

  protected:

    bool              ActualizeSize             ();

  private:

    bool              OpenMode                  (XCHAR* path, XBYTE mode, bool readonly);

    void              Clean                     ();

    FIL               file;
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/
