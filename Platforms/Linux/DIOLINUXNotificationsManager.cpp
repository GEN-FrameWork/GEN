/**-------------------------------------------------------------------------------------------------------------------
*
* @file       DIOLINUXNotificationsManager.cpp
*
* @class      DIOLINUXNOTIFICATIONSMANAGER
* @brief      LINUX Data Input/Output Notifications manager class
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

#include "DIOLINUXNotificationsManager.h"

#include "XBuffer.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXNOTIFICATIONSMANAGER::DIOLINUXNOTIFICATIONSMANAGER()
* @brief      Constructor of class
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXNOTIFICATIONSMANAGER::DIOLINUXNOTIFICATIONSMANAGER()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         DIOLINUXNOTIFICATIONSMANAGER::~DIOLINUXNOTIFICATIONSMANAGER()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXNOTIFICATIONSMANAGER::~DIOLINUXNOTIFICATIONSMANAGER()
{
  End();

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXNOTIFICATIONSMANAGER::Ini(XCHAR* ownertitle, XCHAR* appname)
* @brief      Initialize the object
* @ingroup    PLATFORM_LINUX
*
* @param[in]  ownertitle : Ownertitle pointer to use.
* @param[in]  appname : Appname pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXNOTIFICATIONSMANAGER::Ini(XCHAR* ownertitle, XCHAR* appname)
{
  DBusError error;

  if(!ownertitle || !appname) return false;

  End();

  this->ownertitle = ownertitle;
  this->appname    = appname;

  dbus_error_init(&error);

  connection = dbus_bus_get(DBUS_BUS_SESSION, &error);
  if(!connection)
    {
      dbus_error_free(&error);
      return false;
    }

  dbus_error_free(&error);

  if(!Service_IsAvailable())
    {
      End();
      return false;
    }

  initialized = true;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXNOTIFICATIONSMANAGER::Do(DIONOTIFICATION* notification)
* @brief      Execute the operation
* @ingroup    PLATFORM_LINUX
*
* @param[in]  notification : Notification pointer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXNOTIFICATIONSMANAGER::Do(DIONOTIFICATION* notification)
{
  DBusMessage*     message;
  DBusMessage*     reply;
  DBusMessageIter  iter;
  DBusMessageIter  actions;
  DBusMessageIter  hints;
  DBusError        error;
  XSTRING          empty;
  XSTRING*         title;
  XSTRING*         body;
  dbus_uint32_t    replacesid;
  dbus_int32_t     expiretimeout;
  bool             status;

  if(!initialized || !connection || !notification) return false;
  if(!notification->Get_Message()) return false;

  title = notification->Get_Title();
  body  = notification->Get_Message();
  if(!title || !title->GetSize()) title = &appname;

  message = dbus_message_new_method_call("org.freedesktop.Notifications", "/org/freedesktop/Notifications", "org.freedesktop.Notifications", "Notify");
  if(!message) return false;

  dbus_message_iter_init_append(message, &iter);

  replacesid    = 0;
  expiretimeout = -1;
  status        = true;

  if(!Text_Append(&iter, appname)) status = false;
  if(status && !dbus_message_iter_append_basic(&iter, DBUS_TYPE_UINT32, &replacesid)) status = false;
  if(status && !Text_Append(&iter, empty)) status = false;
  if(status && !Text_Append(&iter, (*title))) status = false;
  if(status && !Text_Append(&iter, (*body))) status = false;

  if(status && !dbus_message_iter_open_container(&iter, DBUS_TYPE_ARRAY, "s", &actions)) status = false;
  if(status && !dbus_message_iter_close_container(&iter, &actions)) status = false;

  if(status && !dbus_message_iter_open_container(&iter, DBUS_TYPE_ARRAY, "{sv}", &hints)) status = false;
  if(status && !dbus_message_iter_close_container(&iter, &hints)) status = false;

  if(status && !dbus_message_iter_append_basic(&iter, DBUS_TYPE_INT32, &expiretimeout)) status = false;

  if(!status)
    {
      dbus_message_unref(message);
      return false;
    }

  dbus_error_init(&error);

  reply = dbus_connection_send_with_reply_and_block(connection, message, DBUS_TIMEOUT_USE_DEFAULT, &error);
  dbus_message_unref(message);

  if(!reply)
    {
      dbus_error_free(&error);
      return false;
    }

  dbus_message_unref(reply);
  dbus_error_free(&error);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXNOTIFICATIONSMANAGER::End()
* @brief      End the object
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXNOTIFICATIONSMANAGER::End()
{
  if(connection)
    {
      dbus_connection_unref(connection);
      connection = NULL;
    }

  initialized = false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXNOTIFICATIONSMANAGER::Service_IsAvailable()
* @brief      Service is available
* @note       INTERNAL
* @ingroup    PLATFORM_LINUX
*
* @return     bool : true if the condition is met; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXNOTIFICATIONSMANAGER::Service_IsAvailable()
{
  DBusError error;
  dbus_bool_t hasowner;

  if(!connection) return false;

  dbus_error_init(&error);

  hasowner = dbus_bus_name_has_owner(connection, "org.freedesktop.Notifications", &error);
  if(dbus_error_is_set(&error))
    {
      dbus_error_free(&error);
      return false;
    }

  dbus_error_free(&error);

  return hasowner?true:false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOLINUXNOTIFICATIONSMANAGER::Text_Append(DBusMessageIter* iter, XSTRING& text)
* @brief      Text append
* @note       INTERNAL
* @ingroup    PLATFORM_LINUX
*
* @param[in]  iter : Iter pointer to use.
* @param[in]  text : Text value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXNOTIFICATIONSMANAGER::Text_Append(DBusMessageIter* iter, XSTRING& text)
{
  XBUFFER ascii;
  char*   value;

  if(!iter) return false;

  text.ConvertToASCII(ascii);
  value = ascii.GetPtrChar();
  if(!value) return false;

  return dbus_message_iter_append_basic(iter, DBUS_TYPE_STRING, &value)?true:false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOLINUXNOTIFICATIONSMANAGER::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_LINUX
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXNOTIFICATIONSMANAGER::Clean()
{
  connection  = NULL;
  initialized = false;
}
