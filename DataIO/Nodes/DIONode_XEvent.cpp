/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIONode_XEvent.cpp
* 
* @class      DIONODE_XEVENT
* @brief      Data Input/Output Node eXtended Event class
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

#include "DIONode_XEvent.h"

#include "DIONodeItem.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIONODE_XEVENT::DIONODE_XEVENT(XSUBJECT* subject, XDWORD type, XDWORD family): XEVENT(subject, type, family)
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* @param[in]  subject : Subject pointer to use.
* @param[in]  type : Type value.
* @param[in]  family : Family value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIONODE_XEVENT::DIONODE_XEVENT(XSUBJECT* subject, XDWORD type, XDWORD family): XEVENT(subject, type, family)
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIONODE_XEVENT::~DIONODE_XEVENT()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIONODE_XEVENT::~DIONODE_XEVENT()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIONODEITEM* DIONODE_XEVENT::GetNodeItem()
* @brief      Get node item
* @ingroup    DATAIO
* 
* @return     DIONODEITEM* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIONODEITEM* DIONODE_XEVENT::GetNodeItem()
{
  return nodeitem;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIONODE_XEVENT::SetNodeItem(DIONODEITEM* nodeitem)
* @brief      Set node item
* @ingroup    DATAIO
* 
* @param[in]  nodeitem : Nodeitem pointer to use.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIONODE_XEVENT::SetNodeItem(DIONODEITEM* nodeitem)
{
  this->nodeitem = nodeitem;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIONODE_XEVENT::GetIndexValue()
* @brief      Get index value
* @ingroup    DATAIO
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIONODE_XEVENT::GetIndexValue()
{
  return indexvalue;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIONODE_XEVENT::SetIndexValue(XDWORD indexvalue)
* @brief      Set index value
* @ingroup    DATAIO
* 
* @param[in]  indexvalue : Indexvalue value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIONODE_XEVENT::SetIndexValue(XDWORD indexvalue)
{
  this->indexvalue = indexvalue;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIONODE_XEVENT::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIONODE_XEVENT::Clean()
{
   nodeitem     = NULL;
   indexvalue   = 0;  
}

