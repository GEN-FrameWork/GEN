/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOStreamICMPConfig.cpp
* 
* @class      DIOSTREAMICMPCONFIG
* @brief      Data Input/Output Stream ICMP Config class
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

#include "DIOStreamICMPConfig.h"

#include "DIOFactory.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAMICMPCONFIG::DIOSTREAMICMPCONFIG() : DIOSTREAMCONFIG()
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMICMPCONFIG::DIOSTREAMICMPCONFIG()  : DIOSTREAMCONFIG()
{
  Clean();

  type = DIOSTREAMTYPE_ICMP;

  remoteURL = GEN_NEW DIOURL();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAMICMPCONFIG::~DIOSTREAMICMPCONFIG()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMICMPCONFIG::~DIOSTREAMICMPCONFIG()
{
  if(remoteURL) GEN_DELETE remoteURL;

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOIP* DIOSTREAMICMPCONFIG ::GetLocalIP()
* @brief      Get local IP
* @ingroup    DATAIO
* 
* @return     DIOIP* DIOSTREAMICMPCONFIG :: : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOIP* DIOSTREAMICMPCONFIG ::GetLocalIP()
{
  return &localIP;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOURL* DIOSTREAMICMPCONFIG ::GetRemoteURL()
* @brief      Get remote URL
* @ingroup    DATAIO
* 
* @return     DIOURL* DIOSTREAMICMPCONFIG :: : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOURL* DIOSTREAMICMPCONFIG ::GetRemoteURL()
{
  return remoteURL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSTRING* DIOSTREAMICMPCONFIG::GetResolvedRemoteURL()
* @brief      Get resolved remote URL
* @ingroup    DATAIO
* 
* @return     XSTRING* : Pointer to the requested string; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOSTREAMICMPCONFIG::GetResolvedRemoteURL()
{
  return &resolvedremoteURL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOSTREAMICMPCONFIG ::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOSTREAMICMPCONFIG ::Clean()
{
  type                    = DIOSTREAMTYPE_UDP;
  remoteURL               = NULL;
}

