/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOLINUXMicEnumDevices.cpp
* 
* @class      DIOLINUXMICENUMDEVICES
* @brief      LINUX Data Input/Output Mic Enum Devices class
* @ingroup    PLATFORM_LINUX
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

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"



#ifdef DIO_MIC_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include <alsa/asoundlib.h>

#include "DIOLINUXMicEnumDevices.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOLINUXMICENUMDEVICES::DIOLINUXMICENUMDEVICES()
* @brief      Constructor of class
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXMICENUMDEVICES::DIOLINUXMICENUMDEVICES()
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOLINUXMICENUMDEVICES::~DIOLINUXMICENUMDEVICES()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXMICENUMDEVICES::~DIOLINUXMICENUMDEVICES()
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXMICENUMDEVICES::Search()
* @brief      Search
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXMICENUMDEVICES::Search()
{
  DeleteAllDevices();

  void** hints = NULL;
  if(snd_device_name_hint(-1, "pcm", &hints) < 0 || !hints) return false;

  for(void** h = hints; *h; h++)
    {
      char* name  = snd_device_name_get_hint(*h, "NAME");
      char* desc  = snd_device_name_get_hint(*h, "DESC");
      char* ioid  = snd_device_name_get_hint(*h, "IOID");

      bool isinput = (!ioid) || (!strcmp(ioid, "Input"));
      if(isinput && name && name[0])
        {
          DIOMICDEVICE* device = GEN_NEW DIOMICDEVICE();
          if(device)
            {
              device->SetType(DIOMIC_TYPE_LINUX);
              device->GetID()->Set(name);
              if(desc && desc[0]) device->GetName()->Set(desc);
               else               device->GetName()->Set(name);
              devices.Add(device);
            }
        }

      if(name) free(name);
      if(desc) free(desc);
      if(ioid) free(ioid);
    }

  snd_device_name_free_hint(hints);
  return !devices.IsEmpty();
}


#endif
