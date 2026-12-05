/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOFactory.cpp
* 
* @class      DIOFACTORY
* @brief      Data Input/Output factory class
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

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"



#ifdef DIO_ACTIVE


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOFactory.h"

#include "DIOGPIO.h"
#include "DIOLedNeoPixelWS2812B.h"
#ifdef DIO_CAMERA_ACTIVE
#include "DIOCamera.h"
#include "DIOCameraEnumDevices.h"
#endif
#ifdef DIO_MIC_ACTIVE
#include "DIOMic.h"
#include "DIOMicEnumDevices.h"
#endif



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

DIOFACTORY* DIOFACTORY::instance = NULL;



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOFACTORY::DIOFACTORY()
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOFACTORY::DIOFACTORY()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOFACTORY::~DIOFACTORY()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOFACTORY::~DIOFACTORY()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOFACTORY::GetIsInstanced()
* @brief      Get is instanced
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOFACTORY::GetIsInstanced()
{
  return instance!=NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOFACTORY& DIOFACTORY::GetInstance()
* @brief      Get instance
* @ingroup    DATAIO
* 
* @return     DIOFACTORY& : Reference to the requested object.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOFACTORY& DIOFACTORY::GetInstance()
{
  if(!instance) instance = GEN_NEW DIOFACTORY();

  return (*instance);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOFACTORY::SetInstance(DIOFACTORY* _instance)
* @brief      Set instance
* @ingroup    DATAIO
* 
* @param[in]  _instance : Instance pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOFACTORY::SetInstance(DIOFACTORY* _instance)
{
  if(!_instance) return false;

  instance = _instance;

  return (instance)?true:false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOFACTORY::DelInstance()
* @brief      Del instance
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOFACTORY::DelInstance()
{
  if(!instance) return false;

  GEN_DELETE instance;
  instance = NULL;

  return true;
}


#ifdef ANYTYPEOFDIOSTREAMIO

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAMENUMDEVICES* DIOFACTORY::CreateStreamEnumDevices(DIOSTREAMENUMTYPE type)
* @brief      Create stream enum devices
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* @param[in]  type : type of enum devices (DIOSTREAMENUMTYPE)
* 
* @return     DIOSTREAMENUMDEVICES* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMENUMDEVICES* DIOFACTORY::CreateStreamEnumDevices(DIOSTREAMENUMTYPE type)
{
  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOFACTORY::DeleteStreamEnumDevices(DIOSTREAMENUMDEVICES* enumdevices)
* @brief      Delete stream enum devices
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* @param[in]  enumdevices : enum to delete
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOFACTORY::DeleteStreamEnumDevices(DIOSTREAMENUMDEVICES* enumdevices)
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAM* DIOFACTORY::CreateStreamIO(DIOSTREAMCONFIG* config)
* @brief      Create stream IO
* @ingroup    DATAIO
* 
* @param[in]  config : Configuration object to use.
* 
* @return     DIOSTREAM* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAM* DIOFACTORY::CreateStreamIO(DIOSTREAMCONFIG* config)
{
  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOFACTORY::DeleteStreamIO(DIOSTREAM* streamio)
* @brief      Delete stream IO
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* @param[in]  streamio : stream IO to delete
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOFACTORY::DeleteStreamIO(DIOSTREAM* streamio)
{
  return false;
}


#endif


#ifdef DIO_WIFIMANAGERMODE_ACTIVE

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOWIFIMANAGERMODE* DIOFACTORY::CreateWifiManagerMode()
* @brief      Create wifi manager mode
* @ingroup    DATAIO
* 
* @return     DIOWIFIMANAGERMODE* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOWIFIMANAGERMODE* DIOFACTORY::CreateWifiManagerMode()
{
  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOFACTORY::DeleteWifiManagerMode(DIOWIFIMANAGERMODE* wifimanagermode)
* @brief      Delete wifi manager mode
* @ingroup    DATAIO
* 
* @param[in]  wifimanagermode : Wifimanagermode pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOFACTORY::DeleteWifiManagerMode(DIOWIFIMANAGERMODE* wifimanagermode)
{
  return false;
}


#endif


#ifdef DIO_PCAP_ACTIVE

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOPCAP* DIOFACTORY::CreatePCap()
* @brief      Create P cap
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* @return     DIOPCAP* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOPCAP* DIOFACTORY::CreatePCap()
{
  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOFACTORY::DeletePCap(DIOPCAP* pcap)
* @brief      Delete P cap
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* @param[in]  pcap : pcap to delete
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOFACTORY::DeletePCap(DIOPCAP* pcap)
{
  return false;
}

#endif


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIONOTIFICATIONSMANAGER* DIOFACTORY::CreateNotificationsManager()
* @brief      Create notifications manager
* @ingroup    DATAIO
* 
* @return     DIONOTIFICATIONSMANAGER* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIONOTIFICATIONSMANAGER* DIOFACTORY::CreateNotificationsManager()
{
  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOFACTORY::DeleteNotificationsManager(DIONOTIFICATIONSMANAGER* notificationsmanager)
* @brief      Delete notifications manager
* @ingroup    DATAIO
* 
* @param[in]  notificationsmanager : Notificationsmanager pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOFACTORY::DeleteNotificationsManager(DIONOTIFICATIONSMANAGER* notificationsmanager)
{
  return false;
}


#ifdef DIO_CAMERA_ACTIVE

/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOCAMERAENUMDEVICES* DIOFACTORY::CreateCameraEnumDevices()
* @brief      Create camera enum devices
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOCAMERAENUMDEVICES* DIOFACTORY::CreateCameraEnumDevices()
{
  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOFACTORY::DeleteCameraEnumDevices(DIOCAMERAENUMDEVICES* enumdevices)
* @brief      Delete camera enum devices
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOFACTORY::DeleteCameraEnumDevices(DIOCAMERAENUMDEVICES* enumdevices)
{
  if(!enumdevices) return false;
  GEN_DELETE enumdevices;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOCAMERA* DIOFACTORY::CreateCamera(DIOCAMERACONFIG* config)
* @brief      Create camera
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOCAMERA* DIOFACTORY::CreateCamera(DIOCAMERACONFIG* config)
{
  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOFACTORY::DeleteCamera(DIOCAMERA* camera)
* @brief      Delete camera
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOFACTORY::DeleteCamera(DIOCAMERA* camera)
{
  if(!camera) return false;
  camera->End();
  GEN_DELETE camera;
  return true;
}

#endif


#ifdef DIO_MIC_ACTIVE

/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOMICENUMDEVICES* DIOFACTORY::CreateMicEnumDevices()
* @brief      Create mic enum devices
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOMICENUMDEVICES* DIOFACTORY::CreateMicEnumDevices()
{
  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOFACTORY::DeleteMicEnumDevices(DIOMICENUMDEVICES* enumdevices)
* @brief      Delete mic enum devices
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOFACTORY::DeleteMicEnumDevices(DIOMICENUMDEVICES* enumdevices)
{
  if(!enumdevices) return false;
  GEN_DELETE enumdevices;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOMIC* DIOFACTORY::CreateMic(DIOMICCONFIG* config)
* @brief      Create mic
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOMIC* DIOFACTORY::CreateMic(DIOMICCONFIG* config)
{
  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOFACTORY::DeleteMic(DIOMIC* mic)
* @brief      Delete mic
* @ingroup    DATAIO
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOFACTORY::DeleteMic(DIOMIC* mic)
{
  if(!mic) return false;
  mic->End();
  GEN_DELETE mic;
  return true;
}

#endif


#ifdef DIO_LEDNEOPIXELWS2812B_ACTIVE 

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOLEDNEOPIXELWS2812B* DIOFACTORY::CreateLedNeopixelWS2812B()
* @brief      Create led neopixel WS2812B
* @ingroup    DATAIO
* 
* @return     DIOLEDNEOPIXELWS2812B* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOLEDNEOPIXELWS2812B* DIOFACTORY::CreateLedNeopixelWS2812B()
{
  DIOLEDNEOPIXELWS2812B* ledneopixelws2812b = GEN_NEW DIOLEDNEOPIXELWS2812B();

  return ledneopixelws2812b;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOFACTORY::DeleteLedNeopixelWS2812B(DIOLEDNEOPIXELWS2812B* ledneopixelws2812b)
* @brief      Delete led neopixel WS2812B
* @ingroup    DATAIO
* 
* @param[in]  ledneopixelws2812b : Ledneopixelws2812b pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOFACTORY::DeleteLedNeopixelWS2812B(DIOLEDNEOPIXELWS2812B* ledneopixelws2812b)
{
  if(!ledneopixelws2812b) return false;
  
  GEN_DELETE ledneopixelws2812b;
  ledneopixelws2812b = NULL;
  
  return true;
}


#endif


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOFACTORY::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOFACTORY::Clean()
{
}




#endif


