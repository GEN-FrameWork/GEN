/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIODeviceI2C.cpp
* 
* @class      DIODEVICEI2C
* @brief      Data Input/Output device I2C class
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

#include "DIODeviceI2C.h"

#include "XFactory.h"

#include "DIOFactory.h"
#include "DIOStreamI2CConfig.h"
#include "DIOStreamI2C.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIODEVICEI2C::DIODEVICEI2C()
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIODEVICEI2C::DIODEVICEI2C()
{
  Clean();

  xtimerout=GEN_XFACTORY.CreateTimer();  
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIODEVICEI2C::~DIODEVICEI2C()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIODEVICEI2C::~DIODEVICEI2C()
{
  End();

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIODEVICEI2C::Ini(XCHAR* localdevicename, int remotedeviceaddress, int timeout)
* @brief      Initialize the object
* @ingroup    DATAIO
* 
* @param[in]  localdevicename : Localdevicename pointer to use.
* @param[in]  remotedeviceaddress : Remotedeviceaddress value.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIODEVICEI2C::Ini(XCHAR* localdevicename, int remotedeviceaddress, int timeout)
{
  if(!xtimerout) return false;

  this->timeout = timeout;

  diostreamcfg = CreateConfig(localdevicename, remotedeviceaddress);
  if(!diostreamcfg)  return false;

  return IniDevice();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIODEVICEI2C::Ini(int port, int remotedeviceaddress, int timeout)
* @brief      Initialize the object
* @ingroup    DATAIO
* 
* @param[in]  port : Port number to use.
* @param[in]  remotedeviceaddress : Remotedeviceaddress value.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIODEVICEI2C::Ini(int port, int remotedeviceaddress, int timeout)
{
  if(!xtimerout) return false;

  this->timeout = timeout;

  diostreamcfg = CreateConfig(port, remotedeviceaddress);
  if(!diostreamcfg)  return false;

  return IniDevice();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAMI2CCONFIG* DIODEVICEI2C::CreateConfig(XCHAR* localdevicename, int remotedeviceaddress)
* @brief      Create config
* @ingroup    DATAIO
* 
* @param[in]  localdevicename : Localdevicename pointer to use.
* @param[in]  remotedeviceaddress : Remotedeviceaddress value.
* 
* @return     DIOSTREAMI2CCONFIG* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMI2CCONFIG* DIODEVICEI2C::CreateConfig(XCHAR* localdevicename, int remotedeviceaddress)
{
  DIOSTREAMI2CCONFIG* diostreamcfg = GEN_NEW DIOSTREAMI2CCONFIG();
  if(!diostreamcfg)  return NULL;

  diostreamcfg->GetLocalDeviceName()->Set(localdevicename);

  diostreamcfg->SetRemoteAddress(remotedeviceaddress);

  return diostreamcfg;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAMI2CCONFIG* DIODEVICEI2C::CreateConfig(int port, int remotedeviceaddress)
* @brief      Create config
* @ingroup    DATAIO
* 
* @param[in]  port : Port number to use.
* @param[in]  remotedeviceaddress : Remotedeviceaddress value.
* 
* @return     DIOSTREAMI2CCONFIG* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMI2CCONFIG* DIODEVICEI2C::CreateConfig(int port, int remotedeviceaddress)
{
  DIOSTREAMI2CCONFIG* diostreamcfg = GEN_NEW DIOSTREAMI2CCONFIG();
  if(!diostreamcfg)  return NULL;

  diostreamcfg->SetPort(port);

  diostreamcfg->SetLocalDeviceNameByPort();

  diostreamcfg->SetRemoteAddress(remotedeviceaddress);

  return diostreamcfg;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIODEVICEI2C::IniDevice()
* @brief      Ini device
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIODEVICEI2C::IniDevice()
{
  diostream = (DIOSTREAMI2C*)GEN_DIOFACTORY.CreateStreamIO(diostreamcfg);
  if(!diostream)  return false;

  diostreamcfg->SetMode(DIOSTREAMMODE_MASTER);
  diostreamcfg->SetAddressSize(DIOSTREAMI2CCONFIG_ADDRESSSIZE_7BITS);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIODEVICEI2C::End()
* @brief      End the object
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIODEVICEI2C::End()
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
* @fn         void DIODEVICEI2C::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIODEVICEI2C::Clean()
{
  timeout       = 0;
  xtimerout     = NULL;
  diostreamcfg  = NULL;
  diostream     = NULL;
}

