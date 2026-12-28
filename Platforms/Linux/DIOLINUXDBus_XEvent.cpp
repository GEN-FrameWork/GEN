/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOLINUXDBus_XEvent.cpp
* 
* @class      DIOLINUXDBUS_XEVENT
* @brief      LINUX Data Input/Output DBus eXtended Event class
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


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOLINUXDBus_XEvent.h"

#include "DIOLINUXDBus.h"
#include "XString.h"
#include "XPath.h"
#include "XEvent.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOLINUXDBUS_XEVENT::DIOLINUXDBUS_XEVENT(XSUBJECT* subject, XDWORD type) : XEVENT(subject, type, XEVENT_TYPE_LINUX_DBUS)
* @brief      Constructor of class
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  subject : Subject pointer to use.
* 
* @param[in]  type : Event type.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUS_XEVENT::DIOLINUXDBUS_XEVENT(XSUBJECT* subject, XDWORD type) : XEVENT(subject, type, XEVENT_TYPE_LINUX_DBUS)
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOLINUXDBUS_XEVENT::~DIOLINUXDBUS_XEVENT()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUS_XEVENT::~DIOLINUXDBUS_XEVENT()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOLINUXDBUS_SIGNAL* DIOLINUXDBUS_XEVENT::GetSignal()
* @brief      Get signal
* @ingroup    PLATFORM_LINUX
* 
* @return     DIOLINUXDBUS_SIGNAL* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUS_SIGNAL* DIOLINUXDBUS_XEVENT::GetSignal()
{
  return signal;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOLINUXDBUS_XEVENT::SetSignal(DIOLINUXDBUS_SIGNAL* signal)
* @brief      Set signal
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  signal : Signal pointer to use.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXDBUS_XEVENT::SetSignal(DIOLINUXDBUS_SIGNAL* signal)
{
  this->signal = signal;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOLINUXDBUS_MESSAGE* DIOLINUXDBUS_XEVENT::GetMessage()
* @brief      Get message
* @ingroup    PLATFORM_LINUX
* 
* @return     DIOLINUXDBUS_MESSAGE* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXDBUS_MESSAGE* DIOLINUXDBUS_XEVENT::GetMessage()
{
  return message;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* DIOLINUXDBUS_XEVENT::GetPath()
* @brief      Get path
* @ingroup    PLATFORM_LINUX
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOLINUXDBUS_XEVENT::GetPath()
{
  return &path;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* DIOLINUXDBUS_XEVENT::GetIFace()
* @brief      Get interface
* @ingroup    PLATFORM_LINUX
*
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
*
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOLINUXDBUS_XEVENT::GetIFace()
{
  return &iface;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOLINUXDBUS_XEVENT::SetMessage(DIOLINUXDBUS_MESSAGE* message)
* @brief      Set message
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  message : Message text.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXDBUS_XEVENT::SetMessage(DIOLINUXDBUS_MESSAGE* message)
{
  this->message = message;

  if(message)
    {
      if(message->GetPath())  path  = (*message->GetPath());
      if(message->GetIFace()) iface = (*message->GetIFace());
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOLINUXDBUS_XEVENT::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXDBUS_XEVENT::Clean()
{  
  signal  = NULL;
  message = NULL;
  path.Empty();
  iface.Empty();
}

