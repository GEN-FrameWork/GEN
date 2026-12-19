/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIODeviceSPI.cpp
* 
* @class      DIODEVICESPI
* @brief      Data Input/Output device SPI class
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


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIODeviceSPI.h"

#include "XFactory.h"

#include "DIOFactory.h"
#include "DIODevice.h"
#include "DIOStreamSPIConfig.h"
#include "DIOStreamSPI.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIODEVICESPI::DIODEVICESPI()
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIODEVICESPI::DIODEVICESPI()
{
  Clean();

  xtimerout=GEN_XFACTORY.CreateTimer();  
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIODEVICESPI::~DIODEVICESPI()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIODEVICESPI::~DIODEVICESPI()
{
  if(xtimerout) GEN_XFACTORY.DeleteTimer(xtimerout);

  if(diostreamcfg) GEN_DELETE diostreamcfg;

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIODEVICESPI::Ini(XCHAR* localdevicename, int timeout)
* @brief      Initialize the object
* @ingroup    DATAIO
* 
* @param[in]  localdevicename : Localdevicename pointer to use.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIODEVICESPI::Ini(XCHAR* localdevicename, int timeout)
{
  if(!xtimerout) return false;

  this->timeout = timeout;

  diostreamcfg = CreateConfig(localdevicename);
  if(!diostreamcfg)  return false;

  return IniDevice();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIODEVICESPI::Ini(int port, int chipselect, int timeout)
* @brief      Initialize the object
* @ingroup    DATAIO
* 
* @param[in]  port : Port number to use.
* @param[in]  chipselect : Chipselect value.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIODEVICESPI::Ini(int port, int chipselect, int timeout)
{
  if(!xtimerout) return false;

  this->timeout = timeout;

  diostreamcfg = CreateConfig(port, chipselect);
  if(!diostreamcfg)  return false;

  return IniDevice();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAMSPICONFIG* DIODEVICESPI::CreateConfig(XCHAR* localdevicename)
* @brief      Create config
* @ingroup    DATAIO
* 
* @param[in]  localdevicename : Localdevicename pointer to use.
* 
* @return     DIOSTREAMSPICONFIG* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMSPICONFIG* DIODEVICESPI::CreateConfig(XCHAR* localdevicename)
{
  DIOSTREAMSPICONFIG* diostreamcfg = GEN_NEW DIOSTREAMSPICONFIG();
  if(!diostreamcfg)  return NULL;

  diostreamcfg->SetSPIMode(DIOSTREAMSPI_MODE_0);
  diostreamcfg->SetNBitsWord(8);
  diostreamcfg->SetSpeed(80*1000*1000);
  diostreamcfg->SetDelay(0);
  diostreamcfg->SetIsOnlyWrite(true);

  diostreamcfg->GetLocalDeviceName()->Set(localdevicename);

  return diostreamcfg;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAMSPICONFIG* DIODEVICESPI::CreateConfig(int port, int chipselect)
* @brief      Create config
* @ingroup    DATAIO
* 
* @param[in]  port : Port number to use.
* @param[in]  chipselect : Chipselect value.
* 
* @return     DIOSTREAMSPICONFIG* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMSPICONFIG* DIODEVICESPI::CreateConfig(int port, int chipselect)
{
  DIOSTREAMSPICONFIG* diostreamcfg = GEN_NEW DIOSTREAMSPICONFIG();
  if(!diostreamcfg)  return NULL;

  diostreamcfg->SetPort(port);
  diostreamcfg->SetSPIMode(DIOSTREAMSPI_MODE_0);
  diostreamcfg->SetChipSelect(chipselect);
  diostreamcfg->SetNBitsWord(8);
  diostreamcfg->SetSpeed(80*1000*1000);
  diostreamcfg->SetDelay(0);
  diostreamcfg->SetIsOnlyWrite(true);

  diostreamcfg->SetLocalDeviceNameByPort();

  return diostreamcfg;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIODEVICESPI::IniDevice()
* @brief      Ini device
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIODEVICESPI::IniDevice()
{
  diostream = (DIOSTREAMSPI*)GEN_DIOFACTORY.CreateStreamIO(diostreamcfg);
  if(!diostream)  return false;

  diostreamcfg->SetMode(DIOSTREAMMODE_MASTER);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIODEVICESPI::End()
* @brief      End the object
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIODEVICESPI::End()
{
  if(xtimerout) 
    {
      GEN_XFACTORY.DeleteTimer(xtimerout);
      xtimerout = NULL;
    }

  if(diostream)
    {
      diostream->Close();
      GEN_DIOFACTORY.DeleteStreamIO(diostream);
      diostream = NULL;
    }

  if(diostreamcfg) 
    {
      GEN_DELETE diostreamcfg;
      diostreamcfg = NULL;
    }


  if(!DIODEVICE::End()) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIODEVICESPI::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIODEVICESPI::Clean()
{
  timeout       = 0;
  xtimerout     = NULL;
  diostreamcfg  = NULL;
  diostream     = NULL;
}

