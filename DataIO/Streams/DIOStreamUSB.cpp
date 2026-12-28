/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOStreamUSB.cpp
* 
* @class      DIOSTREAMUSB
* @brief      Data Input/Output Stream USB class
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

#include "DIOStreamUSB.h"

#include "DIOStreamUSBConfig.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAMUSB::DIOSTREAMUSB() : DIOSTREAM()
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMUSB::DIOSTREAMUSB() : DIOSTREAM()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAMUSB::~DIOSTREAMUSB()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMUSB::~DIOSTREAMUSB()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAMCONFIG* DIOSTREAMUSB::GetConfig()
* @brief      Get config
* @ingroup    DATAIO
* 
* @return     DIOSTREAMCONFIG* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMCONFIG* DIOSTREAMUSB::GetConfig()
{
  return (DIOSTREAMCONFIG*)config;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSTREAMUSB::SetConfig(DIOSTREAMCONFIG* config)
* @brief      Set config
* @ingroup    DATAIO
* 
* @param[in]  config : Configuration object to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMUSB::SetConfig(DIOSTREAMCONFIG* config)
{
  if(!config) return false;

  this->config = (DIOSTREAMUSBCONFIG*)config;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAMSTATUS DIOSTREAMUSB::GetStatus()
* @brief      Get status
* @ingroup    DATAIO
* 
* @return     DIOSTREAMSTATUS : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMSTATUS DIOSTREAMUSB::GetStatus()
{
  return DIOSTREAMSTATUS_DISCONNECTED;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSTREAMUSB::Open()
* @brief      Open
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMUSB::Open()
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSTREAMUSB::Close()
* @brief      Close
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMUSB::Close()
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSTREAMUSB::CleanBuffers()
* @brief      Clean buffers
* @note       INTERNAL
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMUSB::CleanBuffers()
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSTREAMUSB::IsRawMode()
* @brief      Is raw mode
* @ingroup    DATAIO
* 
* @return     bool : true if the condition is met; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMUSB::IsRawMode()
{
  if(config && config->IsRawMode()) return true;

  return israwmode;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOSTREAMUSB::SetRawMode(bool israwmode)
* @brief      Set raw mode
* @ingroup    DATAIO
* 
* @param[in]  israwmode : Israwmode value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOSTREAMUSB::SetRawMode(bool israwmode)
{
  this->israwmode = israwmode;

  if(config) config->SetRawMode(israwmode);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSTREAMUSB::ClaimInterface(int interfaceindex)
* @brief      Claim interface
* @ingroup    DATAIO
* 
* @param[in]  interfaceindex : Interfaceindex value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMUSB::ClaimInterface(int interfaceindex)
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSTREAMUSB::ReleaseInterface(int interfaceindex)
* @brief      Release interface
* @ingroup    DATAIO
* 
* @param[in]  interfaceindex : Interfaceindex value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMUSB::ReleaseInterface(int interfaceindex)
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOSTREAMUSB::ControlTransfer(XBYTE requesttype, XBYTE request, XWORD value, XWORD index, XBYTE* buffer, XWORD size, int timeout)
* @brief      Control transfer
* @ingroup    DATAIO
* 
* @param[in]  requesttype : Requesttype value.
* @param[in]  request : Request value.
* @param[in]  value : Value value.
* @param[in]  index : Index value.
* @param[in]  buffer : Buffer to use.
* @param[in]  size : Size value.
* @param[in]  timeout : Timeout value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOSTREAMUSB::ControlTransfer(XBYTE requesttype, XBYTE request, XWORD value, XWORD index, XBYTE* buffer, XWORD size, int timeout)
{
  return -1;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOSTREAMUSB::BulkWrite(XBYTE endpoint, XBYTE* buffer, XDWORD size, int timeout)
* @brief      Bulk write
* @ingroup    DATAIO
* 
* @param[in]  endpoint : Endpoint value.
* @param[in]  buffer : Buffer to use.
* @param[in]  size : Size value.
* @param[in]  timeout : Timeout value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOSTREAMUSB::BulkWrite(XBYTE endpoint, XBYTE* buffer, XDWORD size, int timeout)
{
  return -1;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOSTREAMUSB::BulkRead(XBYTE endpoint, XBYTE* buffer, XDWORD size, int timeout)
* @brief      Bulk read
* @ingroup    DATAIO
* 
* @param[in]  endpoint : Endpoint value.
* @param[in]  buffer : Buffer to use.
* @param[in]  size : Size value.
* @param[in]  timeout : Timeout value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOSTREAMUSB::BulkRead(XBYTE endpoint, XBYTE* buffer, XDWORD size, int timeout)
{
  return -1;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XBYTE DIOSTREAMUSB::GetBulkInEndpoint()
* @brief      Get bulk in endpoint
* @ingroup    DATAIO
* 
* @return     XBYTE : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XBYTE DIOSTREAMUSB::GetBulkInEndpoint()
{
  return bulkinendpoint;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XBYTE DIOSTREAMUSB::GetBulkOutEndpoint()
* @brief      Get bulk out endpoint
* @ingroup    DATAIO
* 
* @return     XBYTE : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XBYTE DIOSTREAMUSB::GetBulkOutEndpoint()
{
  return bulkoutendpoint;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XWORD DIOSTREAMUSB::GetBulkMaxPacketSize()
* @brief      Get bulk max packet size
* @ingroup    DATAIO
* 
* @return     XWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XWORD DIOSTREAMUSB::GetBulkMaxPacketSize()
{
  return bulkmaxpacketsize;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOSTREAMUSB::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOSTREAMUSB::Clean()
{
  config               = NULL;
  israwmode            = false;
  isinterfaceclaimed   = false;
  bulkinendpoint       = 0x81;
  bulkoutendpoint      = 0x02;
  bulkmaxpacketsize    = 512;
}

