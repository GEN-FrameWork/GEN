/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOWebServer_XEvent.cpp
* 
* @class      DIOWEBSERVER_XEVENT
* @brief      Data Input/Output Web Server eXtended Event class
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

#include "DIOWebServer_XEvent.h"

#include "XEvent.h"
#include "XString.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOWEBSERVER_XEVENT::DIOWEBSERVER_XEVENT(XSUBJECT* subject, XDWORD type, XDWORD family): XEVENT(subject, type, family)
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* @param[in]  subject : Subject pointer to use.
* @param[in]  type : Type value.
* @param[in]  family : Family value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOWEBSERVER_XEVENT::DIOWEBSERVER_XEVENT(XSUBJECT* subject, XDWORD type, XDWORD family): XEVENT(subject, type, family)
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOWEBSERVER_XEVENT::~DIOWEBSERVER_XEVENT()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOWEBSERVER_XEVENT::~DIOWEBSERVER_XEVENT()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOWEBSERVER* DIOWEBSERVER_XEVENT::GetServer()
* @brief      Get server
* @ingroup    DATAIO
* 
* @return     DIOWEBSERVER* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOWEBSERVER* DIOWEBSERVER_XEVENT::GetServer()
{
  return server;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOWEBSERVER_XEVENT::SetServer(DIOWEBSERVER* server)
* @brief      Set server
* @ingroup    DATAIO
* 
* @param[in]  server : Server pointer to use.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOWEBSERVER_XEVENT::SetServer(DIOWEBSERVER* server)
{
  this->server = server;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOWEBSERVER_CONNECTION* DIOWEBSERVER_XEVENT::GetConnection()
* @brief      Get connection
* @ingroup    DATAIO
* 
* @return     DIOWEBSERVER_CONNECTION* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOWEBSERVER_CONNECTION* DIOWEBSERVER_XEVENT::GetConnection()
{
  return connection;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOWEBSERVER_XEVENT::SetConnection(DIOWEBSERVER_CONNECTION* connection)
* @brief      Set connection
* @ingroup    DATAIO
* 
* @param[in]  connection : Connection pointer to use.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOWEBSERVER_XEVENT::SetConnection(DIOWEBSERVER_CONNECTION* connection)
{
  this->connection = connection;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOWEBSERVER_REQUEST* DIOWEBSERVER_XEVENT::GetRequest()
* @brief      Get request
* @ingroup    DATAIO
* 
* @return     DIOWEBSERVER_REQUEST* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOWEBSERVER_REQUEST* DIOWEBSERVER_XEVENT::GetRequest()
{
  return request;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOWEBSERVER_XEVENT::SetRequest(DIOWEBSERVER_REQUEST* request)
* @brief      Set request
* @ingroup    DATAIO
* 
* @param[in]  request : Request pointer to use.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOWEBSERVER_XEVENT::SetRequest(DIOWEBSERVER_REQUEST* request)
{
  this->request = request;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOWEBSERVER_XEVENT::GetTimeOut()
* @brief      Get time out
* @ingroup    DATAIO
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOWEBSERVER_XEVENT::GetTimeOut()
{
  return timeout;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOWEBSERVER_XEVENT::SetTimeOut(int timeout)
* @brief      Set time out
* @ingroup    DATAIO
* 
* @param[in]  timeout : Timeout value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOWEBSERVER_XEVENT::SetTimeOut(int timeout)
{
  this->timeout = timeout;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOWEBSERVER_QUERYSTRINGS* DIOWEBSERVER_XEVENT::GetQueryString()
* @brief      Get query string
* @ingroup    DATAIO
* 
* @return     DIOWEBSERVER_QUERYSTRINGS* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOWEBSERVER_QUERYSTRINGS*  DIOWEBSERVER_XEVENT::GetQueryString()
{
  return querystring;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOWEBSERVER_XEVENT::SetQueryString(DIOWEBSERVER_QUERYSTRINGS* querystring)
* @brief      Set query string
* @ingroup    DATAIO
* 
* @param[in]  querystring : Querystring pointer to use.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOWEBSERVER_XEVENT::SetQueryString(DIOWEBSERVER_QUERYSTRINGS* querystring)
{
  this->querystring = querystring;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XBUFFER* DIOWEBSERVER_XEVENT::GetReadDataWebSocket()
* @brief      Get read data web socket
* @ingroup    DATAIO
* 
* @return     XBUFFER* : Pointer to the requested buffer; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XBUFFER* DIOWEBSERVER_XEVENT::GetReadDataWebSocket()
{
  return &readdatawebsocket;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSTRING* DIOWEBSERVER_XEVENT::GetOutputString()
* @brief      Get output string
* @ingroup    DATAIO
* 
* @return     XSTRING* : Pointer to the requested string; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOWEBSERVER_XEVENT::GetOutputString()
{
  return &outputstring;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XBUFFER* DIOWEBSERVER_XEVENT::GetOutputBuffer()
* @brief      Get output buffer
* @ingroup    DATAIO
* 
* @return     XBUFFER* : Pointer to the requested buffer; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XBUFFER* DIOWEBSERVER_XEVENT::GetOutputBuffer()
{
  return &outputbuffer;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWEBSERVER_XEVENT::IsRequestAuthenticate()
* @brief      Is request authenticate
* @ingroup    DATAIO
* 
* @return     bool : true if the condition is met; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWEBSERVER_XEVENT::IsRequestAuthenticate()
{
  return isrequestauthenticate;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOWEBSERVER_XEVENT::SetIsRequestAuthenticate(bool isrequestauthenticate)
* @brief      Set is request authenticate
* @ingroup    DATAIO
* 
* @param[in]  isrequestauthenticate : Isrequestauthenticate value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOWEBSERVER_XEVENT::SetIsRequestAuthenticate(bool isrequestauthenticate)
{
  this->isrequestauthenticate = isrequestauthenticate;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOWEBHEADER_RESULT DIOWEBSERVER_XEVENT::GetResult()
* @brief      Get result
* @ingroup    DATAIO
* 
* @return     DIOWEBHEADER_RESULT : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOWEBHEADER_RESULT DIOWEBSERVER_XEVENT::GetResult()
{
  return result;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOWEBSERVER_XEVENT::SetResult(DIOWEBHEADER_RESULT result)
* @brief      Set result
* @ingroup    DATAIO
* 
* @param[in]  result : Output result.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOWEBSERVER_XEVENT::SetResult(DIOWEBHEADER_RESULT result)
{
  this->result = result;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOWEBSERVER_XEVENT::GetStatus()
* @brief      Get status
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOWEBSERVER_XEVENT::GetStatus()
{
  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOWEBSERVER_XEVENT::SetStatus(bool status)
* @brief      Set status
* @ingroup    DATAIO
* 
* @param[in]  status : Status value to read or update.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOWEBSERVER_XEVENT::SetStatus(bool status)
{
  this->status = status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOWEBSERVER_XEVENT::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOWEBSERVER_XEVENT::Clean()
{
  server                 = NULL;
  connection             = NULL;
  request                = NULL;

  timeout                = 0;

  querystring            = NULL;

  isrequestauthenticate  = false;

  status                 = false;
}

