/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOLINUXDBus.h
* 
* @class      DIOLINUXDBUS
* @brief      LINUX Data Input/Output DBus class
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

#pragma once

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include <dbus/dbus.h>

#include "XSubject.h"
#include "XString.h"
#include "XVariant.h"
#include "XVector.h"
#include "XThreadCollected.h"
#include "XBuffer.h"

/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define DIOLINUXDBUS_IFACE_PROPERTIES                 NL("org.freedesktop.DBus.Properties")
#define DIOLINUXDBUS_IFACE_OBJECTMANAGER              NL("org.freedesktop.DBus.ObjectManager")
#define DIOLINUXDBUS_READWRITETIMEOUT                 50

/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class XMUTEX;

class DIOLINUXDBUS_PROPERTIES
{
  public:
                                        DIOLINUXDBUS_PROPERTIES     ();
    virtual                            ~DIOLINUXDBUS_PROPERTIES     ();

    bool                                Add                         (XCHAR* name, XVARIANT& value);
    bool                                Add                         (XSTRING& name, XVARIANT& value);

    bool                                Get                         (XCHAR* name, XVARIANT& value);
    bool                                Get                         (XSTRING& name, XVARIANT& value);
    bool                                Get                         (XCHAR* name, XSTRING& value);
    bool                                Get                         (XCHAR* name, bool& value);
    bool                                Get                         (XCHAR* name, XDWORD& value);
    bool                                Get                         (XCHAR* name, int& value);
    bool                                Get                         (XCHAR* name, XBUFFER& value);

    bool                                IsExist                     (XCHAR* name);

    XDWORD                              GetSize                     ();
    XSTRING*                            GetName                     (XDWORD index);
    XVARIANT*                           GetValue                    (XDWORD index);

    bool                                DeleteAll                   ();

  private:

    void                                Clean                       ();

    XVECTOR<XSTRING*>                   names;
    XVECTOR<XVARIANT*>                  values;
};


class DIOLINUXDBUS_INTERFACE
{
  public:
                                        DIOLINUXDBUS_INTERFACE      ();
    virtual                            ~DIOLINUXDBUS_INTERFACE      ();

    XSTRING*                            GetName                     ();
    DIOLINUXDBUS_PROPERTIES*            GetProperties               ();

  private:

    void                                Clean                       ();

    XSTRING                             name;
    DIOLINUXDBUS_PROPERTIES             properties;
};


class DIOLINUXDBUS_MANAGEDOBJECT
{
  public:
                                        DIOLINUXDBUS_MANAGEDOBJECT  ();
    virtual                            ~DIOLINUXDBUS_MANAGEDOBJECT  ();

    XSTRING*                            GetPath                     ();
    XVECTOR<DIOLINUXDBUS_INTERFACE*>*   GetInterfaces               ();
    DIOLINUXDBUS_INTERFACE*             GetInterface                (XCHAR* name);
    DIOLINUXDBUS_PROPERTIES*            GetProperties               (XCHAR* iface);

    bool                                DeleteAllInterfaces         ();

  private:

    void                                Clean                       ();

    XSTRING                             path;
    XVECTOR<DIOLINUXDBUS_INTERFACE*>    interfaces;
};


class DIOLINUXDBUS_MESSAGE
{
  public:
                                        DIOLINUXDBUS_MESSAGE        ();
    virtual                            ~DIOLINUXDBUS_MESSAGE        ();

    XSTRING*                            GetDestination              ();
    XSTRING*                            GetPath                     ();
    XSTRING*                            GetIFace                    ();
    XSTRING*                            GetMethod                   ();
    XSTRING*                            GetSender                   ();

    bool                                Create                      ();
    bool                                CreateReturn                (DBusMessage* call);
    bool                                CreateError                 (DBusMessage* call, XCHAR* errorname, XCHAR* errormessage);
    bool                                UpdateFromHandler           ();

    DBusMessage*                        GetHandler                  ();
    bool                                SetHandler                  (DBusMessage* handler);
    bool                                Delete                      ();

    bool                                GetResult                   (XDWORD& result);
    bool                                GetResult                   (XSTRING& result);
    bool                                GetResult                   (XVECTOR<XSTRING*>& result);
    bool                                GetResult                   (bool& result);
    bool                                GetResult                   (int& result);
    bool                                GetResult                   (XBUFFER& result);

  private:

    void                                Clean                       ();

    DBusMessage*                        handler;

    XSTRING                             destination;
    XSTRING                             path;
    XSTRING                             iface;
    XSTRING                             method;
    XSTRING                             sender;
};


class DIOLINUXDBUS_ARGUMENTS
{
  public:
                                        DIOLINUXDBUS_ARGUMENTS      (bool in, DIOLINUXDBUS_MESSAGE* message);
    virtual                            ~DIOLINUXDBUS_ARGUMENTS      ();

    DBusMessageIter*                    GetHandler                  ();

    int                                 GetArgType                  ();
    bool                                Next                        ();
    bool                                Recurse                     (DIOLINUXDBUS_ARGUMENTS& subarguments);

    bool                                Append                      (bool value);
    bool                                Append                      (XCHAR* value);
    bool                                Append                      (XBYTE value);
    bool                                Append                      (XWORD value);
    bool                                Append                      (XDWORD value);
    bool                                Append                      (int value);
    bool                                AppendObjectPath            (XCHAR* value);
    bool                                AppendBuffer                (XBUFFER& value);

    bool                                AppendIterator              (bool value);
    bool                                AppendIterator              (XCHAR* value);
    bool                                AppendIterator              (XBYTE value);
    bool                                AppendIterator              (XWORD value);
    bool                                AppendIterator              (XDWORD value);
    bool                                AppendIterator              (int value);
    bool                                AppendIteratorObjectPath    (XCHAR* value);
    bool                                AppendIteratorBuffer        (XBUFFER& value);

    bool                                OpenContainer               (int type, XCHAR* signature, DBusMessageIter& subiter);
    bool                                CloseContainer              (DBusMessageIter& subiter);
    bool                                AppendDictStringVariant     (XCHAR* key, XVARIANT& value);
    bool                                AppendDictStringString      (XCHAR* key, XCHAR* value);

    bool                                ReadBoolean                 (bool& value);
    bool                                ReadByte                    (XBYTE& value);
    bool                                ReadInt16                   (int& value);
    bool                                ReadUInt16                  (XWORD& value);
    bool                                ReadInt32                   (int& value);
    bool                                ReadUInt32                  (XDWORD& value);
    bool                                ReadString                  (XSTRING& value);
    bool                                ReadObjectPath              (XSTRING& value);
    bool                                ReadBuffer                  (XBUFFER& value);
    bool                                ReadStringArray             (XVECTOR<XSTRING*>& result);
    bool                                ReadVariant                 (XVARIANT& result);
    bool                                ReadProperties              (DIOLINUXDBUS_PROPERTIES& properties);

    bool                                GetResultInteractor         (XVARIANT& result);

  private:

    void                                Clean                       ();
    bool                                ConvertASCII                (XCHAR* value, XBUFFER& charstr);

    bool                                in;
    DIOLINUXDBUS_MESSAGE*               message;
    DBusMessageIter                     iter;
    bool                                issubiterator;
};


class DIOLINUXDBUS_SIGNAL
{
  public:
                                        DIOLINUXDBUS_SIGNAL         ();
    virtual                            ~DIOLINUXDBUS_SIGNAL         ();

    XSTRING*                            GetType                     ();
    XSTRING*                            GetName                     ();
    XSTRING*                            GetMatch                    ();

  private:

    void                                Clean                       ();

    XSTRING                             type;
    XSTRING                             name;
    XSTRING                             match;
};


class DIOLINUXDBUS;

class DIOLINUXDBUS_METHODHANDLER
{
  public:
    virtual                            ~DIOLINUXDBUS_METHODHANDLER  ()  {                 }

    virtual bool                        HandleMethod                (DIOLINUXDBUS* dbus, DIOLINUXDBUS_MESSAGE& call, DIOLINUXDBUS_MESSAGE& reply) = 0;
};


class DIOLINUXDBUS_OBJECT
{
  public:
                                        DIOLINUXDBUS_OBJECT         ();
    virtual                            ~DIOLINUXDBUS_OBJECT         ();

    XSTRING*                            GetPath                     ();
    DIOLINUXDBUS_METHODHANDLER*         GetHandler                  ();
    void                                SetHandler                  (DIOLINUXDBUS_METHODHANDLER* handler);

  private:

    void                                Clean                       ();

    XSTRING                             path;
    DIOLINUXDBUS_METHODHANDLER*         handler;
};


class DIOLINUXDBUS : public XSUBJECT
{
  public:
                                        DIOLINUXDBUS                ();
    virtual                            ~DIOLINUXDBUS                ();

    bool                                Ini                         (DBusBusType type = DBUS_BUS_SYSTEM);

    bool                                IsConnected                 ();

    bool                                NameHasOwner                (XCHAR* name, bool& result);

    DBusConnection*                     GetConnection               ();
    XSTRING*                            GetConnectionName           ();

    bool                                CallMethod                  (DIOLINUXDBUS_MESSAGE& message, DIOLINUXDBUS_MESSAGE& reply);
    bool                                Send                        (DIOLINUXDBUS_MESSAGE& message);

    bool                                Properties_Get              (XCHAR* destination, XCHAR* path, XCHAR* iface, XCHAR* name, XVARIANT& result);
    bool                                Properties_GetAll           (XCHAR* destination, XCHAR* path, XCHAR* iface, DIOLINUXDBUS_PROPERTIES& properties);
    bool                                Properties_Set              (XCHAR* destination, XCHAR* path, XCHAR* iface, XCHAR* name, XVARIANT& value);

    bool                                ObjectManager_GetManagedObjects(XCHAR* destination, XCHAR* path, XVECTOR<DIOLINUXDBUS_MANAGEDOBJECT*>* objects);

    bool                                Signal_Add                  (XCHAR* type, XCHAR* name);
    bool                                Signal_Add                  (XSTRING& type, XSTRING& name);
    bool                                Signal_AddMatch             (XCHAR* match);
    bool                                Signal_IsTypeAdd            (XCHAR* type);
    bool                                Signal_DeleteAll            ();

    bool                                Object_Register             (XCHAR* path, DIOLINUXDBUS_METHODHANDLER* handler);
    bool                                Object_UnRegisterAll        ();

    bool                                End                         ();

    static bool                         TraceError                  (DBusError& error);
    static bool                         ParseManagedObjects         (DIOLINUXDBUS_MESSAGE& reply, XVECTOR<DIOLINUXDBUS_MANAGEDOBJECT*>* objects);
    static bool                         ParseInterfacesAdded        (DIOLINUXDBUS_MESSAGE& message, DIOLINUXDBUS_MANAGEDOBJECT& object);
    static bool                         ParsePropertiesChanged      (DIOLINUXDBUS_MESSAGE& message, XSTRING& iface, DIOLINUXDBUS_PROPERTIES& properties);
    static bool                         FlattenDictBuffers          (XVARIANT& dict, XBUFFER& data);

  private:

    static void                         Thread_Signals              (void* param);

    bool                                Lock                        ();
    bool                                UnLock                      ();

    bool                                Signal_IsTypeAddLock        (XCHAR* type);
    bool                                Signal_RemoveMatches        ();

    void                                HandleIncomingMessage       (DBusMessage* handler_message);
    bool                                HandleMethodCall            (DBusMessage* handler_message);

    void                                Clean                       ();

    DBusBusType                         type;
    DBusConnection*                     connection;
    XSTRING                             connection_name;

    XVECTOR<DIOLINUXDBUS_SIGNAL*>       signals;
    XVECTOR<XSTRING*>                   matchrules;
    XVECTOR<DIOLINUXDBUS_OBJECT*>       objects;

    XTHREADCOLLECTED*                   thread_signals;
    XMUTEX*                             xmutex;
};


/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/
