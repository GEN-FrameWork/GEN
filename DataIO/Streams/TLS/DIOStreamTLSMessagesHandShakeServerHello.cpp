/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOStreamTLSMessagesHandShakeServerHello.cpp
* 
* @class      DIOSTREAMTLSMESSAGESHANDSHAKESERVERHELLO
* @brief      Data Input/Output Stream TLS (Transport Layer Security) Handshake Server Hello Message class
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

#include "DIOStreamTLSMessagesHandShakeServerHello.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


static XBYTE DIOSTREAMTLS_MSG_HELLORETRYREQUEST_RANDOM[DIOSTREAMTLS_MSG_HELLORETRYREQUEST_RANDOM_SIZE] =
{
  0xCF, 0x21, 0xAD, 0x74, 0xE5, 0x9A, 0x61, 0x11,
  0xBE, 0x1D, 0x8C, 0x02, 0x1E, 0x65, 0xB8, 0x91,
  0xC2, 0xA2, 0x11, 0x16, 0x7A, 0xBB, 0x8C, 0x5E,
  0x07, 0x9E, 0x09, 0xE2, 0xC8, 0xA8, 0x33, 0x9C
};


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO()
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::~DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::~DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO()
{ 
  Extensions_DeleteAll();

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XWORD DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::GetLegacyVersion()
* @brief      get legacy version
* @ingroup    DATAIO
* 
* @return     XWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XWORD DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::GetLegacyVersion()
{
  return legacy_version;    
} 


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::SetLegacyVersion(XWORD legacy_version)
* @brief      set legacy version
* @ingroup    DATAIO
* 
* @param[in]  legacy_version : Legacy version value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::SetLegacyVersion(XWORD legacy_version)
{
  this->legacy_version = legacy_version;            
} 


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XBYTE* DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::GetRandom()
* @brief      get random
* @ingroup    DATAIO
* 
* @return     XBYTE* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XBYTE* DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::GetRandom()
{
  return random;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XBYTE DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::GetSessionIDLength()
* @brief      get session IDlength
* @ingroup    DATAIO
* 
* @return     XBYTE : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XBYTE DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::GetSessionIDLength()
{
  return sessionID_length;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::SetSessionIDLength(XBYTE sessionID_length)
* @brief      set session IDlength
* @ingroup    DATAIO
* 
* @param[in]  sessionID_length : Session ID length value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::SetSessionIDLength(XBYTE sessionID_length)
{
  this->sessionID_length = sessionID_length;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XBYTE* DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::GetSessionID()
* @brief      get session Id
* @ingroup    DATAIO
* 
* @return     XBYTE* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XBYTE* DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::GetSessionID()
{
  return sessionID;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XWORD DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::GetCiphersuitesLength()
* @brief      get ciphersuites length
* @ingroup    DATAIO
* 
* @return     XWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XWORD DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::GetCiphersuitesLength()
{
  return ciphersuites_length;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::SetCiphersuitesLength(XWORD ciphersuites_length)
* @brief      set ciphersuites length
* @ingroup    DATAIO
* 
* @param[in]  ciphersuites_length : Ciphersuites length value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::SetCiphersuitesLength(XWORD ciphersuites_length)
{
  this->ciphersuites_length = ciphersuites_length;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XVECTOR<XWORD>* DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::GetCipherSuites()
* @brief      get cipher suites
* @ingroup    DATAIO
* 
* @return     XVECTOR<XWORD>* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XVECTOR<XWORD>* DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::GetCipherSuites()
{
  return &ciphersuites;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XWORD DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::GetCipherSuite()
* @brief      Get the cipher suite selected by the server
* @ingroup    DATAIO
*
* @return     XWORD : Requested value.
*
* --------------------------------------------------------------------------------------------------------------------*/
XWORD DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::GetCipherSuite()
{
  return ciphersuites.IsEmpty()?0:ciphersuites.Get(0);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::SetCipherSuite(XWORD ciphersuite)
* @brief      Set the cipher suite selected by the server
* @ingroup    DATAIO
*
* @param[in]  ciphersuite : Cipher suite value.
*
* --------------------------------------------------------------------------------------------------------------------*/
void DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::SetCipherSuite(XWORD ciphersuite)
{
  ciphersuites.DeleteAll();
  ciphersuites.Add(ciphersuite);

  ciphersuites_length = sizeof(XWORD);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XBYTE DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::GetCompressionLength()
* @brief      get compression length
* @ingroup    DATAIO
* 
* @return     XBYTE : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XBYTE DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::GetCompressionLength()
{
  return compress_length;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::SetCompressionLength(XBYTE compress_length)
* @brief      set compression length
* @ingroup    DATAIO
* 
* @param[in]  compress_length : Compress length value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::SetCompressionLength(XBYTE compress_length)
{
  this->compress_length = compress_length;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XBYTE DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::GetCompressionMethod()
* @brief      get compression method
* @ingroup    DATAIO
* 
* @return     XBYTE : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XBYTE DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::GetCompressionMethod()
{
  return compress_method;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::SetCompressionMethod(XBYTE compress_method)
* @brief      set compression method
* @ingroup    DATAIO
* 
* @param[in]  compress_method : Compress method value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::SetCompressionMethod(XBYTE compress_method)
{
  this->compress_method = compress_method;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XWORD DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::Extensions_GetLenght()
* @brief      extensions  get lenght
* @ingroup    DATAIO
* 
* @return     XWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XWORD DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::Extensions_GetLenght()
{
  return extensions_lenght;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::Extensions_SetLenght(XWORD extensions_lenght)
* @brief      extensions  set lenght
* @ingroup    DATAIO
* 
* @param[in]  extensions_lenght : Extensions lenght value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::Extensions_SetLenght(XWORD extensions_lenght)
{
  this->extensions_lenght = extensions_lenght; 
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XVECTOR<DIOSTREAMTLS_MSG_EXTENSION*>* DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::Extensions_GetAll()
* @brief      extensions  get all
* @ingroup    DATAIO
* 
* @return     XVECTOR<DIOSTREAMTLS_MSG_EXTENSION*>* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XVECTOR<DIOSTREAMTLS_MSG_EXTENSION*>* DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::Extensions_GetAll()
{
  return &extensions;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::Extensions_Add(DIOSTREAMTLS_MSG_EXTENSION* extension)
* @brief      extensions  add
* @ingroup    DATAIO
* 
* @param[in]  extension : Extension pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::Extensions_Add(DIOSTREAMTLS_MSG_EXTENSION* extension)
{
  XDWORD extensionslength = 0;

  if(!extension)
    {
      return false;
    }

  for(XDWORD c=0; c<extensions.GetSize(); c++)
    {
      DIOSTREAMTLS_MSG_EXTENSION* currentextension = extensions.Get(c);
      if(currentextension && (currentextension->GetType() == extension->GetType()))
        {
          return false;
        }

      if(currentextension)
        {
          XDWORD extensionlength = currentextension->GetLengthBuffer();
          if(!extensionlength || ((extensionslength + extensionlength) > 0xFFFF))
            {
              return false;
            }

          extensionslength += extensionlength;
        }
    }

  XDWORD extensionlength = extension->GetLengthBuffer();
  if(!extensionlength || ((extensionslength + extensionlength) > 0xFFFF))
    {
      return false;
    }

  extensionslength += extensionlength;

  if(!extensions.Add(extension))
    {
      return false;
    }

  Extensions_SetLenght((XWORD)extensionslength);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::Extensions_DeleteAll()
* @brief      extensions  GEN_DELETE all
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::Extensions_DeleteAll()
{ 
  if(extensions.IsEmpty())
    {
      return true;
    }

  extensions.DeleteContents();
  extensions.DeleteAll();

  Extensions_SetLenght(0);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::SetToBuffer(XBUFFER& buffer, bool showdebug)
* @brief      set to buffer
* @ingroup    DATAIO
* 
* @param[in]  buffer : Buffer to use.
* @param[in]  showdebug : Showdebug value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::SetToBuffer(XBUFFER& buffer, bool showdebug)
{
  if((sessionID_length > DIOSTREAMTLS_MSG_SESSIONID_SIZE) || (ciphersuites.GetSize() != 1))
    {
      return false;
    }

  XBUFFER extensionbuffer;

  for(XDWORD c=0; c<extensions.GetSize(); c++)
    {
      DIOSTREAMTLS_MSG_EXTENSION* extension = extensions.Get(c);
      if(!extension || !extension->SetToBuffer(extensionbuffer, showdebug))
        {
          return false;
        }
    }

  if(extensionbuffer.GetSize() > 0xFFFF)
    {
      return false;
    }

  ciphersuites_length = sizeof(XWORD);
  compress_length      = 1;
  extensions_lenght    = (XWORD)extensionbuffer.GetSize();

  if(!buffer.Add(legacy_version))                                      return false;
  if(!buffer.Add((XBYTE*)random, DIOSTREAMTLS_MSG_RANDOM_SIZE))         return false;
  if(!buffer.Add(sessionID_length))                                    return false;
  if(sessionID_length && !buffer.Add((XBYTE*)sessionID, sessionID_length)) return false;
  if(!buffer.Add(ciphersuites.Get(0)))                                 return false;
  if(!buffer.Add(compress_method))                                     return false;
  if(!buffer.Add(extensions_lenght))                                   return false;
  if(extensions_lenght && !buffer.Add(extensionbuffer))                return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::GetFromBuffer(XBUFFER& buffer, bool showdebug)
* @brief      get from buffer
* @ingroup    DATAIO
* 
* @param[in]  buffer : Buffer to use.
* @param[in]  showdebug : Showdebug value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::GetFromBuffer(XBUFFER& buffer, bool showdebug)
{
  XBUFFER workbuffer;
  XDWORD  sizeconsumed = buffer.GetSize();

  workbuffer.Add(buffer);

  if(workbuffer.GetSize() < (sizeof(XWORD) + DIOSTREAMTLS_MSG_RANDOM_SIZE + sizeof(XBYTE) + sizeof(XWORD) + sizeof(XBYTE)))
    {
      return false;
    }

  Extensions_DeleteAll();
  ciphersuites.DeleteAll();

  if(!workbuffer.Extract(legacy_version)) return false;

  if(workbuffer.Extract(random, 0, DIOSTREAMTLS_MSG_RANDOM_SIZE) != DIOSTREAMTLS_MSG_RANDOM_SIZE)
    {
      return false;
    }

  if(!workbuffer.Extract(sessionID_length)) return false;
  if((sessionID_length > DIOSTREAMTLS_MSG_SESSIONID_SIZE) || (workbuffer.GetSize() < sessionID_length)) return false;

  memset(sessionID, 0, DIOSTREAMTLS_MSG_SESSIONID_SIZE);

  if(sessionID_length && (workbuffer.Extract(sessionID, 0, sessionID_length) != sessionID_length))
    {
      return false;
    }

  XWORD ciphersuite = 0;

  if(!workbuffer.Extract(ciphersuite) || !ciphersuites.Add(ciphersuite)) return false;

  ciphersuites_length = sizeof(XWORD);
  compress_length      = 1;

  if(!workbuffer.Extract(compress_method)) return false;

  if(workbuffer.IsEmpty())
    {
      extensions_lenght = 0;
      return (buffer.Extract(NULL, 0, sizeconsumed) == sizeconsumed);
    }

  if(!workbuffer.Extract(extensions_lenght)) return false;
  if(workbuffer.GetSize() != extensions_lenght) return false;

  DIOSTREAMTLS_MSG_EXTENSION_CONTEXT context = IsHelloRetryRequest()?DIOSTREAMTLS_MSG_EXTENSION_CONTEXT_HELLORETRYREQUEST:
                                                                    DIOSTREAMTLS_MSG_EXTENSION_CONTEXT_SERVERHELLO;

  while(!workbuffer.IsEmpty())
    {
      DIOSTREAMTLS_MSG_EXTENSION* extension = NULL;

      if(!DIOSTREAMTLS_MSG_EXTENSION_Extract(workbuffer, context, extension))
        {
          Extensions_DeleteAll();
          return false;
        }

      if(!Extensions_Add(extension))
        {
          GEN_DELETE extension;
          Extensions_DeleteAll();
          return false;
        }
    }

  Extensions_SetLenght(extensions_lenght);

  return (buffer.Extract(NULL, 0, sizeconsumed) == sizeconsumed);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::IsHelloRetryRequest()
* @brief      Check whether the random field identifies a HelloRetryRequest
* @ingroup    DATAIO
*
* @return     bool : true if the condition is met; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::IsHelloRetryRequest()
{
  return !memcmp(random, DIOSTREAMTLS_MSG_HELLORETRYREQUEST_RANDOM, DIOSTREAMTLS_MSG_HELLORETRYREQUEST_RANDOM_SIZE);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOSTREAMTLS_MSG_HANDSHAKE_SERVERHELLO::Clean()
{
  legacy_version        = 0;

  memset(random, 0, DIOSTREAMTLS_MSG_RANDOM_SIZE);

  sessionID_length      = 0;
  memset(sessionID, 0, DIOSTREAMTLS_MSG_SESSIONID_SIZE);  

  ciphersuites_length   = 0;

  compress_length       = 0;
  compress_method       = 0;

  extensions_lenght     = 0;
}

