/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOStreamUDPConfig.cpp
* 
* @class      DIOSTREAMUDPCONFIG
* @brief      Data Input/Output Stream UDP Config class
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

#include "DIOStreamUDPConfig.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAMUDPCONFIG::DIOSTREAMUDPCONFIG() : DIOSTREAMCONFIG(), DIOSTREAMCONFIGSTRING()
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMUDPCONFIG::DIOSTREAMUDPCONFIG() : DIOSTREAMCONFIG(), DIOSTREAMCONFIGSTRING()
{
  Clean();

  type = DIOSTREAMTYPE_UDP;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAMUDPCONFIG::~DIOSTREAMUDPCONFIG()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMUDPCONFIG::~DIOSTREAMUDPCONFIG()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOIP* DIOSTREAMUDPCONFIG::GetLocalIP()
* @brief      Get local IP
* @ingroup    DATAIO
* 
* @return     DIOIP* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOIP* DIOSTREAMUDPCONFIG::GetLocalIP()
{
  return &localIP;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOURL* DIOSTREAMUDPCONFIG::GetRemoteURL()
* @brief      Get remote URL
* @ingroup    DATAIO
* 
* @return     DIOURL* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOURL* DIOSTREAMUDPCONFIG::GetRemoteURL()
{
  return &remoteURL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSTRING* DIOSTREAMUDPCONFIG::GetResolvedRemoteURL()
* @brief      Get resolved remote URL
* @ingroup    DATAIO
* 
* @return     XSTRING* : Pointer to the requested string; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOSTREAMUDPCONFIG::GetResolvedRemoteURL()
{
  return &resolvedremoteURL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOSTREAMUDPCONFIG::GetRemotePort()
* @brief      Get remote port
* @ingroup    DATAIO
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOSTREAMUDPCONFIG::GetRemotePort()
{
  return remoteport;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSTREAMUDPCONFIG::SetRemotePort(int port)
* @brief      Set remote port
* @ingroup    DATAIO
* 
* @param[in]  port : Port number to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMUDPCONFIG::SetRemotePort(int port)
{
  this->remoteport = port;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSTREAMUDPCONFIG::IsUsedDatagrams()
* @brief      Is used datagrams
* @ingroup    DATAIO
* 
* @return     bool : true if the condition is met; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMUDPCONFIG::IsUsedDatagrams()
{
  return isuseddatagrams;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOSTREAMUDPCONFIG::SetIsUsedDatagrams(bool active)
* @brief      Set is used datagrams
* @ingroup    DATAIO
* 
* @param[in]  active : Active value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOSTREAMUDPCONFIG::SetIsUsedDatagrams(bool active)
{
  isuseddatagrams = active;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSTREAMUDPCONFIG::IsBroadcastModeActive()
* @brief      Is broadcast mode active
* @ingroup    DATAIO
* 
* @return     bool : true if the condition is met; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMUDPCONFIG::IsBroadcastModeActive()
{
  return isbroadcastmodeactive;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOSTREAMUDPCONFIG::SetBroadcastModeActive(bool active)
* @brief      Set broadcast mode active
* @ingroup    DATAIO
* 
* @param[in]  active : Active value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOSTREAMUDPCONFIG::SetBroadcastModeActive(bool active)
{
  isbroadcastmodeactive = active;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOSTREAMUDPCONFIG::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOSTREAMUDPCONFIG::Clean()
{
  type                    = DIOSTREAMTYPE_UDP;

  remoteoffsetport        = 0;

  isuseddatagrams         = false;
  isbroadcastmodeactive   = false;
}

