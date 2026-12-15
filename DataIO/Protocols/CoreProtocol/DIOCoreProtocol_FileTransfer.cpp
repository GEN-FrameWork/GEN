/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOCoreProtocol_FileTransfer.cpp
* 
* @class      DIOCOREPROTOCOL_FILETRANSFER
* @brief      Data Input/Output Core Protocol File Transfer envelope and confirm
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



#ifdef DIO_COREPROTOCOL_FILETRANSFER_ACTIVE

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOCoreProtocol_FileTransfer.h"

#include "XFactory.h"
#include "XFile.h"
#include "XPath.h"
#include "XPathsManager.h"

#include "HashCRC32.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_FILETRANSFER::DIOCOREPROTOCOL_FILETRANSFER()
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_FILETRANSFER::DIOCOREPROTOCOL_FILETRANSFER()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_FILETRANSFER::~DIOCOREPROTOCOL_FILETRANSFER()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_FILETRANSFER::~DIOCOREPROTOCOL_FILETRANSFER()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSTRING* DIOCOREPROTOCOL_FILETRANSFER::GetOrigin()
* @brief      Get origin
* @ingroup    DATAIO
* 
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOCOREPROTOCOL_FILETRANSFER::GetOrigin()
{
  return &origin;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSTRING* DIOCOREPROTOCOL_FILETRANSFER::GetDestination()
* @brief      Get destination
* @ingroup    DATAIO
* 
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOCOREPROTOCOL_FILETRANSFER::GetDestination()
{
  return &destination;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCOREPROTOCOL_FILETRANSFER::GetFileSize()
* @brief      Get file size
* @ingroup    DATAIO
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_FILETRANSFER::GetFileSize()
{
  return filesize;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_FILETRANSFER::SetFileSize(XDWORD filesize)
* @brief      Set file size
* @ingroup    DATAIO
* 
* @param[in]  filesize : Filesize value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_FILETRANSFER::SetFileSize(XDWORD filesize)
{
  this->filesize = filesize;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOCOREPROTOCOL_FILETRANSFER::GetCRC32()
* @brief      Get CRC32
* @ingroup    DATAIO
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOCOREPROTOCOL_FILETRANSFER::GetCRC32()
{
  return crc32;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_FILETRANSFER::SetCRC32(XDWORD crc32)
* @brief      Set CRC32
* @ingroup    DATAIO
* 
* @param[in]  crc32 : CRC32 value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_FILETRANSFER::SetCRC32(XDWORD crc32)
{
  this->crc32 = crc32;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XBUFFER* DIOCOREPROTOCOL_FILETRANSFER::GetFileData()
* @brief      Get file data
* @ingroup    DATAIO
* 
* @return     XBUFFER* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XBUFFER* DIOCOREPROTOCOL_FILETRANSFER::GetFileData()
{
  return &filedata;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_FILETRANSFER::Serialize()
* @brief      Serialize meta fields (without file payload)
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_FILETRANSFER::Serialize()
{
  Primitive_Add<XSTRING*>(&origin     , DIOCOREPROTOCOL_FILETRANSFER_VAR_ORIGIN);
  Primitive_Add<XSTRING*>(&destination, DIOCOREPROTOCOL_FILETRANSFER_VAR_DESTINATION);
  Primitive_Add<XDWORD>  (filesize    , DIOCOREPROTOCOL_FILETRANSFER_VAR_FILESIZE);
  Primitive_Add<XDWORD>  (crc32       , DIOCOREPROTOCOL_FILETRANSFER_VAR_CRC32);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_FILETRANSFER::Deserialize()
* @brief      Deserialize meta fields (without file payload)
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_FILETRANSFER::Deserialize()
{
  Primitive_Extract<XSTRING>(origin     , DIOCOREPROTOCOL_FILETRANSFER_VAR_ORIGIN);
  Primitive_Extract<XSTRING>(destination, DIOCOREPROTOCOL_FILETRANSFER_VAR_DESTINATION);
  Primitive_Extract<XDWORD> (filesize   , DIOCOREPROTOCOL_FILETRANSFER_VAR_FILESIZE);
  Primitive_Extract<XDWORD> (crc32      , DIOCOREPROTOCOL_FILETRANSFER_VAR_CRC32);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_FILETRANSFER::SerializeEnvelope(XBUFFER& out)
* @brief      Serialize binary envelope (meta + optional file bytes)
* @ingroup    DATAIO
* 
* @param[out] out : Output buffer.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_FILETRANSFER::SerializeEnvelope(XBUFFER& out)
{
  XBUFFER originutf8;
  XBUFFER destutf8;

  out.Delete();

  origin.ConvertToUTF8(originutf8, false);
  destination.ConvertToUTF8(destutf8, false);

  if(!out.Add((XDWORD)DIOCOREPROTOCOL_FILETRANSFER_MAGIC))
    {
      return false;
    }

  if(!out.Add((XDWORD)DIOCOREPROTOCOL_FILETRANSFER_VERSION))
    {
      return false;
    }

  if(!out.Add((XDWORD)originutf8.GetSize()))
    {
      return false;
    }

  if(originutf8.GetSize() && !out.Add(originutf8))
    {
      return false;
    }

  if(!out.Add((XDWORD)destutf8.GetSize()))
    {
      return false;
    }

  if(destutf8.GetSize() && !out.Add(destutf8))
    {
      return false;
    }

  if(!out.Add(filesize))
    {
      return false;
    }

  if(!out.Add(crc32))
    {
      return false;
    }

  if(!out.Add((XDWORD)filedata.GetSize()))
    {
      return false;
    }

  if(filedata.GetSize() && !out.Add(filedata))
    {
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_FILETRANSFER::DeserializeEnvelope(XBUFFER& in)
* @brief      Deserialize binary envelope (meta + optional file bytes)
* @ingroup    DATAIO
* 
* @param[in]  in : Input buffer (consumed from the front).
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_FILETRANSFER::DeserializeEnvelope(XBUFFER& in)
{
  XDWORD  magic      = 0;
  XDWORD  version    = 0;
  XDWORD  originsize = 0;
  XDWORD  destsize   = 0;
  XDWORD  datasize   = 0;
  XBUFFER originutf8;
  XBUFFER destutf8;

  Clean();

  if(!in.Extract(magic, 0))
    {
      return false;
    }

  if(magic != DIOCOREPROTOCOL_FILETRANSFER_MAGIC)
    {
      return false;
    }

  if(!in.Extract(version, 0))
    {
      return false;
    }

  if(version != DIOCOREPROTOCOL_FILETRANSFER_VERSION)
    {
      return false;
    }

  if(!in.Extract(originsize, 0))
    {
      return false;
    }

  if(originsize)
    {
      if(!originutf8.Resize(originsize))
        {
          return false;
        }

      if(in.Extract(originutf8.Get(), 0, originsize) != originsize)
        {
          return false;
        }

      origin.ConvertFromUTF8(originutf8);
    }

  if(!in.Extract(destsize, 0))
    {
      return false;
    }

  if(destsize)
    {
      if(!destutf8.Resize(destsize))
        {
          return false;
        }

      if(in.Extract(destutf8.Get(), 0, destsize) != destsize)
        {
          return false;
        }

      destination.ConvertFromUTF8(destutf8);
    }

  if(!in.Extract(filesize, 0))
    {
      return false;
    }

  if(!in.Extract(crc32, 0))
    {
      return false;
    }

  if(!in.Extract(datasize, 0))
    {
      return false;
    }

  if(datasize)
    {
      if(!filedata.Resize(datasize))
        {
          return false;
        }

      if(in.Extract(filedata.Get(), 0, datasize) != datasize)
        {
          return false;
        }
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_FILETRANSFER::ResolvePath(XCHAR* path, XPATH& resolved)
* @brief      Resolve relative paths under ROOT assets; keep absolute paths as-is
* @ingroup    DATAIO
* 
* @param[in]  path : Path pointer to use.
* @param[out] resolved : Output resolved path.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_FILETRANSFER::ResolvePath(XCHAR* path, XPATH& resolved)
{
  XPATH   input;
  XSTRING namefile;

  if(!path || !path[0])
    {
      return false;
    }

  resolved.Empty();

  // Always land under GEN ROOT assets: keep only the file name from path.
  input = path;
  if(!input.GetNamefileExt(namefile) || namefile.IsEmpty())
    {
      namefile = path;
    }

  if(!GEN_XPATHSMANAGER.GetPathOfSection(XPATHSMANAGERSECTIONTYPE_ROOT, resolved))
    {
      return false;
    }

  resolved.Slash_Add();
  resolved += namefile.Get();

  return !resolved.IsEmpty();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_FILETRANSFER::ReadFileToBuffer(XCHAR* path, XBUFFER& data)
* @brief      Read file to buffer
* @ingroup    DATAIO
* 
* @param[in]  path : Path pointer to use.
* @param[out] data : Output data.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_FILETRANSFER::ReadFileToBuffer(XCHAR* path, XBUFFER& data)
{
  XPATH  resolved;
  bool   status = false;

  if(!ResolvePath(path, resolved))
    {
      return false;
    }

  data.Delete();

  XFILE* file = GEN_XFACTORY.Create_File();
  if(!file)
    {
      return false;
    }

  if(file->Open(resolved, true))
    {
      XDWORD size = (XDWORD)file->GetSize();

      if(!size)
        {
          status = true;
        }
       else
        {
          if(data.Resize(size))
            {
              status = file->Read(data.Get(), size);
            }
        }

      file->Close();
    }

  GEN_XFACTORY.Delete_File(file);

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_FILETRANSFER::WriteBufferToFile(XCHAR* path, XBUFFER& data)
* @brief      Write buffer to file
* @ingroup    DATAIO
* 
* @param[in]  path : Path pointer to use.
* @param[in]  data : Data value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_FILETRANSFER::WriteBufferToFile(XCHAR* path, XBUFFER& data)
{
  XPATH  resolved;
  bool   status = false;

  if(!ResolvePath(path, resolved))
    {
      return false;
    }

  XFILE* file = GEN_XFACTORY.Create_File();
  if(!file)
    {
      return false;
    }

  if(file->Create(resolved))
    {
      if(!data.GetSize())
        {
          status = true;
        }
       else
        {
          status = file->Write(data.Get(), data.GetSize());
        }

      file->Close();
    }

  GEN_XFACTORY.Delete_File(file);

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_FILETRANSFER::CalculeCRC32(XBUFFER& data, XDWORD& crc32)
* @brief      Calcule CRC32
* @ingroup    DATAIO
* 
* @param[in]  data : Data value.
* @param[out] crc32 : Output CRC32.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_FILETRANSFER::CalculeCRC32(XBUFFER& data, XDWORD& crc32)
{
  HASHCRC32 hashCRC32;

  crc32 = 0;

  if(!data.GetSize())
    {
      return true;
    }

  if(!hashCRC32.Do(data))
    {
      return false;
    }

  crc32 = hashCRC32.GetResultCRC32();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_FILETRANSFER::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_FILETRANSFER::Clean()
{
  origin.Empty();
  destination.Empty();
  filesize = 0;
  crc32    = 0;
  filedata.Delete();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_FILETRANSFERCONFIRM::DIOCOREPROTOCOL_FILETRANSFERCONFIRM()
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_FILETRANSFERCONFIRM::DIOCOREPROTOCOL_FILETRANSFERCONFIRM()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOCOREPROTOCOL_FILETRANSFERCONFIRM::~DIOCOREPROTOCOL_FILETRANSFERCONFIRM()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOCOREPROTOCOL_FILETRANSFERCONFIRM::~DIOCOREPROTOCOL_FILETRANSFERCONFIRM()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_FILETRANSFERCONFIRM::GetStatus()
* @brief      Get status
* @ingroup    DATAIO
* 
* @return     bool : Confirmation flag.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_FILETRANSFERCONFIRM::GetStatus()
{
  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_FILETRANSFERCONFIRM::SetStatus(bool status)
* @brief      Set status
* @ingroup    DATAIO
* 
* @param[in]  status : Confirmation flag.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_FILETRANSFERCONFIRM::SetStatus(bool status)
{
  this->status = status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSTRING* DIOCOREPROTOCOL_FILETRANSFERCONFIRM::GetError()
* @brief      Get error
* @ingroup    DATAIO
* 
* @return     XSTRING* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* DIOCOREPROTOCOL_FILETRANSFERCONFIRM::GetError()
{
  return &error;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_FILETRANSFERCONFIRM::Serialize()
* @brief      Serialize
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_FILETRANSFERCONFIRM::Serialize()
{
  Primitive_Add<bool>     (status , DIOCOREPROTOCOL_FILETRANSFERCONFIRM_VAR_STATUS);
  Primitive_Add<XSTRING*>(&error  , DIOCOREPROTOCOL_FILETRANSFERCONFIRM_VAR_ERROR);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOCOREPROTOCOL_FILETRANSFERCONFIRM::Deserialize()
* @brief      Deserialize
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOCOREPROTOCOL_FILETRANSFERCONFIRM::Deserialize()
{
  Primitive_Extract<bool>   (status, DIOCOREPROTOCOL_FILETRANSFERCONFIRM_VAR_STATUS);
  Primitive_Extract<XSTRING>(error , DIOCOREPROTOCOL_FILETRANSFERCONFIRM_VAR_ERROR);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOCOREPROTOCOL_FILETRANSFERCONFIRM::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOCOREPROTOCOL_FILETRANSFERCONFIRM::Clean()
{
  status = false;
  error.Empty();
}


#endif  /* DIO_COREPROTOCOL_FILETRANSFER_ACTIVE */
