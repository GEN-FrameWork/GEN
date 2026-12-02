/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       GRPVideoFileAVI.cpp
* 
* @class      GRPVIDEOFILEAVI
* @brief      Graphic Video File AVI class
* @ingroup    GRAPHIC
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

#include "GRPVideoFileAVI.h"

#include <string.h>

#include "XFactory.h"
#include "XBuffer.h"

#include "GRPProperties.h"
#include "GRPBitmap.h"
#include "GRPBitmapSequence.h"

#ifdef GRP_BITMAP_FILE_JPG_ACTIVE
#include "GRPBitmapFileJPG.h"
#endif


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRPVIDEOFILEAVI::GRPVIDEOFILEAVI()
* @brief      Constructor of class
* @ingroup    GRAPHIC
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRPVIDEOFILEAVI::GRPVIDEOFILEAVI()
{
  Clean();

  fileRIFF = GEN_NEW XFILERIFF();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRPVIDEOFILEAVI::~GRPVIDEOFILEAVI()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    GRAPHIC
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRPVIDEOFILEAVI::~GRPVIDEOFILEAVI()
{
  if(fileRIFF)
    {
      GEN_DELETE fileRIFF;
      fileRIFF = NULL;
    }

  indexentrys.DeleteContents();
  indexentrys.DeleteAll();

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPVIDEOFILEAVI::Open(XCHAR* path)
* @brief      Open
* @ingroup    GRAPHIC
* 
* @param[in]  path : Path to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILEAVI::Open(XCHAR* path)
{
  if(!fileRIFF->Open(path)) return false;

  if(!fileRIFF->ReadAllLists()) return false; 

  XDWORD sizedata = 0;

  memset((XBYTE*)&mainheader, 0, sizeof(GRPVIDEOFILEAVI_MAINHEADER));
  memset((XBYTE*)&streamheader, 0, sizeof(GRPVIDEOFILEAVI_STREAMHEADER));
  memset((XBYTE*)&bitmapheader, 0, sizeof(GRPVIDEOFILEAVI_BITMAPHEADER));

  XFILERIFF_LIST* chunk_mainheader = fileRIFF->GetChunk(NL("avih"), NL("hdrl"));
  if(!chunk_mainheader) return false;
  
  fileRIFF->GetChunkData(chunk_mainheader, (XBYTE*)&mainheader, sizedata);

  XFILERIFF_LIST* strl_list = fileRIFF->GetList(NL("strl"), NL("hdrl"));
  if(!strl_list) return false;

  XFILERIFF_LIST* strh_chunk = fileRIFF->GetChunk(NL("strh"), NL("strl"));
  if(!strh_chunk) return false;

  fileRIFF->GetChunkData(strh_chunk, (XBYTE*)&streamheader, sizedata);
  
  XFILERIFF_LIST* strf_chunk = fileRIFF->GetChunk(NL("strf"), NL("strl"));
  if(!strf_chunk) return false;
  
  fileRIFF->GetChunkData(strf_chunk, (XBYTE*)&bitmapheader, sizedata);

  propertys.width       = mainheader.width;
  propertys.height      = mainheader.height;  
  propertys.nframes     = mainheader.totalframes;
  if(streamheader.scale)  propertys.framerate = streamheader.rate / streamheader.scale;
                     else propertys.framerate = streamheader.rate;

  {
    XCHAR fourcc[5] = { 0, 0, 0, 0, 0 };
    XDWORD handler  = streamheader.fcchandler;

    fourcc[0] = (XCHAR)( handler        & 0xFF);
    fourcc[1] = (XCHAR)((handler >>  8) & 0xFF);
    fourcc[2] = (XCHAR)((handler >> 16) & 0xFF);
    fourcc[3] = (XCHAR)((handler >> 24) & 0xFF);

    propertys.codecstr = fourcc;
  }

  frames_node = fileRIFF->GetListNode(NL("movi"));
  if(!frames_node) return false;

  XFILERIFF_LIST* index_list = fileRIFF->GetChunk(NL("idx1"), NL("AVI "));
  if(!index_list) return false;
 
  fileRIFF->GetFileBase()->SetPosition(index_list->GetPositionFileData());

  indexentrys.DeleteContents();
  indexentrys.DeleteAll();

  for(XDWORD index=0; index < propertys.nframes; index++)
    { 
      GRPVIDEOFILEAVI_INDEXENTRY* indexentry = GEN_NEW GRPVIDEOFILEAVI_INDEXENTRY;
      if(!indexentry) return false;  

      if(!fileRIFF->GetFileBase()->Read((XBYTE*)indexentry, sizeof(GRPVIDEOFILEAVI_INDEXENTRY))) return false;

      indexentrys.Add(indexentry);
    }

  iscreate = false;
   
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPVIDEOFILEAVI::Create(XCHAR* path, GRPVIDEOFILE_PROPERTYS& propertys)
* @brief      Create resource
* @ingroup    GRAPHIC
* 
* @param[in]  path : Path to use.
* @param[in]  propertys : Propertys value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILEAVI::Create(XCHAR* path, GRPVIDEOFILE_PROPERTYS& propertys)
{
  if(!fileRIFF->Create(path)) return false; 

  this->propertys = propertys;

  if(!this->propertys.framerate) this->propertys.framerate = GRPVIDEOFILE_DEFAULTFRAMERATE;
  if(this->propertys.codecstr.IsEmpty()) this->propertys.codecstr = GRPVIDEOFILEAVI_DEFAULT_CODEC;
  if(!this->propertys.quality) this->propertys.quality = GRPVIDEOFILE_DEFAULTQUALITY;

  XDWORD framerate = this->propertys.framerate;
  XDWORD microsec  = 1000000 / framerate;

  //--------------------------------------------------------------------
  // AVI (Root)

  avi_node = fileRIFF->CreateListNode(NL("RIFF"), NL("AVI "));
  if(!avi_node) return false;

  fileRIFF->UpdateFilePosition(avi_node);  
  if(!fileRIFF->WriteListToFile(avi_node->GetData())) return false;  

  fileRIFF->GetXTreeList()->SetRoot(avi_node);


  //--------------------------------------------------------------------
  // AVI->hdrl

  hdrl_node = fileRIFF->CreateListNode(NL("LIST"), NL("hdrl"));
  if(!hdrl_node) return false;

  fileRIFF->UpdateFilePosition(hdrl_node);  
  if(!fileRIFF->WriteListToFile(hdrl_node->GetData())) return false;  

  avi_node->AddChild(hdrl_node);


  //--------------------------------------------------------------------
  // AVI->hdrl->avih

  avih_node = fileRIFF->CreateChunkNode(NL("avih"), sizeof(GRPVIDEOFILEAVI_MAINHEADER));
  if(!avih_node) return false;

  memset((XBYTE*)&mainheader, 0, sizeof(GRPVIDEOFILEAVI_MAINHEADER));
  
  mainheader.microsecperframe     = microsec;               
  mainheader.maxbytespersec       = 0;                 
  mainheader.paddinggranularity   = 0;             
  mainheader.flags                = GRPVIDEOFILEAVI_FLAG_HASINDEX | GRPVIDEOFILEAVI_FLAG_ISINTERLEAVED | GRPVIDEOFILEAVI_FLAG_TRUSTCKTYPE;
  mainheader.totalframes          = 0;                    
  mainheader.initialframes        = 0;
  mainheader.streams              = 1;
  mainheader.suggestedbuffersize  = 0;
  mainheader.width                = this->propertys.width;
  mainheader.height               = this->propertys.height;
  mainheader.reserved[0]          = 0;
  mainheader.reserved[1]          = 0;
  mainheader.reserved[2]          = 0;
  mainheader.reserved[3]          = 0;
  
  fileRIFF->UpdateFilePosition(avih_node);    
  if(!fileRIFF->WriteListToFile(avih_node->GetData(), (XBYTE*)&mainheader, sizeof(GRPVIDEOFILEAVI_MAINHEADER))) return false;  
  
  hdrl_node->AddChild(avih_node);


  //--------------------------------------------------------------------
  // AVI->hdrl->strl
  
  strl_node = fileRIFF->CreateListNode(NL("LIST"), NL("strl"));
  if(!strl_node) return false;

  fileRIFF->UpdateFilePosition(strl_node);  
  if(!fileRIFF->WriteListToFile(strl_node->GetData())) return false;  

  hdrl_node->AddChild(strl_node);


  //--------------------------------------------------------------------
  // AVI->hdrl->strl->strh
  
  strh_node = fileRIFF->CreateChunkNode(NL("strh"), sizeof(GRPVIDEOFILEAVI_STREAMHEADER));
  if(!strh_node) return false;

  memset((XBYTE*)&streamheader, 0, sizeof(GRPVIDEOFILEAVI_STREAMHEADER));

  streamheader.fcctype              = fileRIFF->GetTypeFromString(NL("vids"));
  streamheader.fcchandler           = fileRIFF->GetTypeFromString(this->propertys.codecstr.Get());  
  streamheader.flags                = 0;
  streamheader.priority             = 0;
  streamheader.language             = 0;
  streamheader.initialframes        = 0;
  streamheader.scale                = 1;
  streamheader.rate                 = framerate;
  streamheader.start                = 0;
  streamheader.length               = 0;
  streamheader.suggestedbuffersize  = 0;
  streamheader.quality              = 0xFFFFFFFF;
  streamheader.samplesize           = 0;
  streamheader.rect[0]              = 0;
  streamheader.rect[1]              = 0;
  streamheader.rect[2]              = (XDWORDSIG)this->propertys.width;
  streamheader.rect[3]              = (XDWORDSIG)this->propertys.height;
  
  fileRIFF->UpdateFilePosition(strh_node);    
  if(!fileRIFF->WriteListToFile(strh_node->GetData(), (XBYTE*)&streamheader, sizeof(GRPVIDEOFILEAVI_STREAMHEADER))) return false;  
  
  strl_node->AddChild(strh_node);


  //--------------------------------------------------------------------
  // AVI->hdrl->strl->strf
  
  strf_node = fileRIFF->CreateChunkNode(NL("strf"), sizeof(GRPVIDEOFILEAVI_BITMAPHEADER));
  if(!strf_node) return false;

  memset((XBYTE*)&bitmapheader, 0, sizeof(GRPVIDEOFILEAVI_BITMAPHEADER));

  bitmapheader.size                 = sizeof(GRPVIDEOFILEAVI_BITMAPHEADER);
  bitmapheader.width                = (XDWORDSIG)this->propertys.width;
  bitmapheader.height               = (XDWORDSIG)this->propertys.height;
  bitmapheader.planes               = 1;
  bitmapheader.bitcount             = 24;
  bitmapheader.compression          = fileRIFF->GetTypeFromString(this->propertys.codecstr.Get());
  bitmapheader.sizeimage            = this->propertys.width * this->propertys.height * 3;
  bitmapheader.xpelspermeter        = 0;
  bitmapheader.ypelspermeter        = 0;
  bitmapheader.clrused              = 0;
  bitmapheader.clrimportant         = 0;
    
  fileRIFF->UpdateFilePosition(strf_node);    
  if(!fileRIFF->WriteListToFile(strf_node->GetData(), (XBYTE*)&bitmapheader, sizeof(GRPVIDEOFILEAVI_BITMAPHEADER))) return false;  
  
  strl_node->AddChild(strf_node);


  //--------------------------------------------------------------------
  // AVI->MOVI
  
  movi_node = fileRIFF->CreateListNode(NL("LIST"), NL("movi"));
  if(!movi_node) return false;

  fileRIFF->UpdateFilePosition(movi_node);  
  if(!fileRIFF->WriteListToFile(movi_node->GetData())) return false;  

  avi_node->AddChild(movi_node);

  //--------------------------------------------------------------------
  

  offsetforentrys = 4;
  maxframesize    = 0;
  iscreate        = true;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XBYTE* GRPVIDEOFILEAVI::GetDataFrame(XDWORD index_frame, XDWORD& sizeframe)
* @brief      Get data frame
* @ingroup    GRAPHIC
* 
* @param[in]  index_frame : Index frame value.
* @param[in]  sizeframe : Sizeframe value.
* 
* @return     XBYTE* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XBYTE* GRPVIDEOFILEAVI::GetDataFrame(XDWORD index_frame, XDWORD& sizeframe)
{
  sizeframe = 0;

  if(index_frame >= propertys.nframes)  return NULL;

  GRPVIDEOFILEAVI_INDEXENTRY* indexentry = indexentrys.Get(index_frame);
  if(!indexentry) return NULL;

  if(!frames_node) return NULL;

  XFILERIFF_LIST* movi_list = frames_node->GetData();
  if(!movi_list) return NULL;

  // idx1 offsets are relative to the 'movi' FOURCC; list positionfiledata points at first child.
  XQWORD framepos = movi_list->GetPositionFileData() + (indexentry->chunkoffset - 4) + 8;

  XDWORD datasize = indexentry->chunklength;
  if(!datasize) return NULL;

  XBYTE* data = GEN_NEW XBYTE[datasize];
  if(!data) return NULL;
  
  if(!fileRIFF->GetFileBase()->SetPosition(framepos))
    {
      GEN_DELETE_ARRAY data;
      return NULL;
    }

  if(!fileRIFF->GetFileBase()->Read(data, datasize))
    {
      GEN_DELETE_ARRAY data;
      return NULL;
    }

  sizeframe = datasize;

  return data;  
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPVIDEOFILEAVI::AddFrame(XBYTE* dataframe, XDWORD dataframesize)
* @brief      Add frame
* @ingroup    GRAPHIC
* 
* @param[in]  dataframe : Dataframe pointer to use.
* @param[in]  dataframesize : Dataframesize value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILEAVI::AddFrame(XBYTE* dataframe, XDWORD dataframesize)
{
  if(!dataframe)      return false;
  if(!dataframesize)  return false;
  if(!movi_node)      return false;
  if(!iscreate)       return false;

  XDWORD framesize = dataframesize;

  //--------------------------------------------------------------------
  // AVI->movi->00dc
  
  XFILERIFF_LIST_NODE* frame_node = fileRIFF->CreateChunkNode(GRPVIDEOFILEAVI_TYPECHUNKFRAME, framesize);
  if(!frame_node) return false;
    
  fileRIFF->UpdateFilePosition(frame_node);    
  if(!fileRIFF->WriteListToFile(frame_node->GetData(), dataframe, framesize)) return false;  

  if(framesize % 2)
    {
      XBYTE pad = 0;
      if(!fileRIFF->GetFileBase()->Write(&pad, 1)) return false;
    }

  mainheader.totalframes++;
  propertys.nframes = mainheader.totalframes;
  movi_node->AddChild(frame_node);

  if(framesize > maxframesize) maxframesize = framesize;

  GRPVIDEOFILEAVI_INDEXENTRY* indexentry = GEN_NEW GRPVIDEOFILEAVI_INDEXENTRY();
  if(indexentry) 
    {
      indexentry->chunkID     = fileRIFF->GetTypeFromString(GRPVIDEOFILEAVI_TYPECHUNKFRAME);
      indexentry->flags       = GRPVIDEOFILEAVI_INDEXFLAG_KEYFRAME;
      indexentry->chunklength = framesize;
      indexentry->chunkoffset = offsetforentrys;

      indexentrys.Add(indexentry);

      offsetforentrys += (framesize + 8);
      if(framesize % 2) offsetforentrys++;
    }
 
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRPBITMAP* GRPVIDEOFILEAVI::GetBitmapFrame(XDWORD index_frame)
* @brief      Get bitmap frame
* @ingroup    GRAPHIC
* 
* @param[in]  index_frame : Index frame value.
* 
* @return     GRPBITMAP* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRPBITMAP* GRPVIDEOFILEAVI::GetBitmapFrame(XDWORD index_frame)
{
  #ifndef GRP_BITMAP_FILE_JPG_ACTIVE
  return NULL;
  #else

  XDWORD sizeframe = 0;
  XBYTE* data      = GetDataFrame(index_frame, sizeframe);
  if(!data) return NULL;

  GRPBITMAPFILEJPG jpg;
  GRPBITMAP*       bitmap = jpg.CreateBitmapFromBuffer(data, sizeframe, propertys.pixelformat);

  GEN_DELETE_ARRAY data;

  return bitmap;

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPVIDEOFILEAVI::AddBitmapFrame(GRPBITMAP* bitmap)
* @brief      Add bitmap frame
* @ingroup    GRAPHIC
* 
* @param[in]  bitmap : Bitmap pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILEAVI::AddBitmapFrame(GRPBITMAP* bitmap)
{
  #ifndef GRP_BITMAP_FILE_JPG_ACTIVE
  return false;
  #else

  if(!bitmap) return false;

  XDWORD quality = propertys.quality;
  if(!quality) quality = GRPVIDEOFILE_DEFAULTQUALITY;

  XBUFFER jpegbuffer;
  GRPBITMAPFILEJPG jpg;

  if(!jpg.CreateBufferFromBitmap(bitmap, jpegbuffer, (int)quality)) return false;
  if(!jpegbuffer.GetSize()) return false;

  return AddFrame(jpegbuffer.Get(), jpegbuffer.GetSize());

  #endif
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPVIDEOFILEAVI::Close()
* @brief      Close
* @ingroup    GRAPHIC
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILEAVI::Close()
{
  if(iscreate)
    {
      XDWORD framerate = propertys.framerate;
      if(!framerate) framerate = GRPVIDEOFILE_DEFAULTFRAMERATE;

      mainheader.suggestedbuffersize = maxframesize;
      mainheader.maxbytespersec      = maxframesize * framerate;

      streamheader.length              = mainheader.totalframes;
      streamheader.suggestedbuffersize = maxframesize;

      CreateIndexofFrames();

      fileRIFF->AdjustSizeOfLists(fileRIFF->GetXTreeList()->GetRoot());

      if(!fileRIFF->WriteListToFile(avih_node->GetData(), (XBYTE*)&mainheader, sizeof(GRPVIDEOFILEAVI_MAINHEADER))) return false;
      if(!fileRIFF->WriteListToFile(strh_node->GetData(), (XBYTE*)&streamheader, sizeof(GRPVIDEOFILEAVI_STREAMHEADER))) return false;

      avi_node  = NULL;
      hdrl_node = NULL;
      avih_node = NULL;
      strl_node = NULL;
      strh_node = NULL;
      strf_node = NULL;
      movi_node = NULL;
    }

  fileRIFF->Close();

  indexentrys.DeleteContents();
  indexentrys.DeleteAll();

  iscreate = false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPVIDEOFILEAVI::CreateAndWriteJUNK(XFILERIFF_LIST_NODE* father_node, XDWORD datasize)
* @brief      Create and write JUNK
* @ingroup    GRAPHIC
* 
* @param[in]  father_node : Father node pointer to use.
* @param[in]  datasize : Datasize value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILEAVI::CreateAndWriteJUNK(XFILERIFF_LIST_NODE* father_node, XDWORD datasize)
{
  if(!father_node) return false;

  XFILERIFF_LIST_NODE* junk_node = fileRIFF->CreateChunkNode(NL("JUNK"), datasize);
  if(!junk_node) return false;

  XBYTE* data = GEN_NEW XBYTE[datasize];
  if(!data) return false;

  memset(data, 0, datasize);

  fileRIFF->UpdateFilePosition(junk_node);    
  if(!fileRIFF->WriteListToFile(junk_node->GetData(), data, datasize)) return false; 

  father_node->AddChild(junk_node);

  GEN_DELETE_ARRAY data;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPVIDEOFILEAVI::CreateIndexofFrames()
* @brief      Create indexof frames
* @ingroup    GRAPHIC
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILEAVI::CreateIndexofFrames()
{
  if(!avi_node) return false;

  XDWORD sizeindex = sizeof(GRPVIDEOFILEAVI_INDEXENTRY) * mainheader.totalframes;
  
  XFILERIFF_LIST_NODE* index_node = fileRIFF->CreateChunkNode(NL("idx1"), sizeindex);
  if(!index_node) return false;

  fileRIFF->UpdateFilePosition(index_node);    
  if(!fileRIFF->WriteListToFile(index_node->GetData(), NULL, sizeindex)) return false;  

  avi_node->AddChild(index_node);

  for(XDWORD c=0; c<indexentrys.GetSize(); c++)
    {
      GRPVIDEOFILEAVI_INDEXENTRY* indexentry = indexentrys.Get(c);  
      if(indexentry)
        {
          if(!fileRIFF->GetFileBase()->Write((XBYTE*)indexentry, sizeof(GRPVIDEOFILEAVI_INDEXENTRY))) return false;
        }
    }
  
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRPVIDEOFILEAVI::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    GRAPHIC
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRPVIDEOFILEAVI::Clean()
{
  iscreate        = false;

  memset((XBYTE*)&mainheader, 0, sizeof(GRPVIDEOFILEAVI_MAINHEADER));
  memset((XBYTE*)&streamheader, 0, sizeof(GRPVIDEOFILEAVI_STREAMHEADER));
  memset((XBYTE*)&bitmapheader, 0, sizeof(GRPVIDEOFILEAVI_BITMAPHEADER));

  avi_node        = NULL;
  hdrl_node       = NULL;
  avih_node       = NULL;
  strl_node       = NULL;
  strh_node       = NULL;
  strf_node       = NULL;
  movi_node       = NULL;

  frames_node     = NULL;
  offsetforentrys = 0;
  maxframesize    = 0;
}
