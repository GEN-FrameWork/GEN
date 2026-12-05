/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       GRPVideoFile.cpp
* 
* @class      GRPVIDEOFILE
* @brief      Graphic Video File class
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

#include "GRPVideoFile.h"

#include "XFactory.h"
#include "XPath.h"
#include "XString.h"

#include "GRPProperties.h"
#include "GRPBitmap.h"
#include "GRPBitmapSequence.h"

#ifdef GRP_VIDEO_FILE_AVI_ACTIVE
#include "GRPVideoFileAVI.h"
#endif

#ifdef GRP_VIDEO_FILE_MP4_ACTIVE
#include "GRPVideoFileMP4.h"
#endif


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/





/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRPVIDEOFILE_PROPERTYS::GRPVIDEOFILE_PROPERTYS()
* @brief      Constructor of class
* @ingroup    GRAPHIC
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRPVIDEOFILE_PROPERTYS::GRPVIDEOFILE_PROPERTYS()
{
  Clean();
}
 

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRPVIDEOFILE_PROPERTYS::~GRPVIDEOFILE_PROPERTYS()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    GRAPHIC
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRPVIDEOFILE_PROPERTYS::~GRPVIDEOFILE_PROPERTYS()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRPVIDEOFILE_PROPERTYS::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    GRAPHIC
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRPVIDEOFILE_PROPERTYS::Clean()
{
  width             = 0;
  height            = 0;
  nframes           = 0;
  framerate         = 0;
  bitrate           = 0;
  quality           = 0;
  pixelformat       = GRPPROPERTYMODE_24_RGB_888;
  framesareencoded  = true;

  hasaudio          = false;
  audiosamplerate   = GRPVIDEOFILE_DEFAULTAUDIOSAMPLERATE;
  audiochannels     = GRPVIDEOFILE_DEFAULTAUDIOCHANNELS;
  audiobitrate      = GRPVIDEOFILE_DEFAULTAUDIOBITRATE;

  codecstr.Empty();
  audiocodecstr.Empty();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRPVIDEOFILE::GRPVIDEOFILE()
* @brief      Constructor of class
* @ingroup    GRAPHIC
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRPVIDEOFILE::GRPVIDEOFILE()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRPVIDEOFILE::~GRPVIDEOFILE()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    GRAPHIC
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRPVIDEOFILE::~GRPVIDEOFILE()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRPVIDEOFILE* GRPVIDEOFILE::CreateByExtension(XCHAR* xpath)
* @brief      Create by extension
* @ingroup    GRAPHIC
* 
* @param[in]  xpath : Path to use.
* 
* @return     GRPVIDEOFILE* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRPVIDEOFILE* GRPVIDEOFILE::CreateByExtension(XCHAR* xpath)
{
  if(!xpath) return NULL;

  XPATH   path;
  XSTRING ext;

  path = xpath;
  if(!path.GetExt(ext)) return NULL;

  #ifdef GRP_VIDEO_FILE_AVI_ACTIVE
  if(!ext.Compare(NL(".avi"), true) || !ext.Compare(NL("avi"), true))
    {
      return GEN_NEW GRPVIDEOFILEAVI();
    }
  #endif

  #ifdef GRP_VIDEO_FILE_MP4_ACTIVE
  if(!ext.Compare(NL(".mp4"), true) || !ext.Compare(NL("mp4"), true) ||
     !ext.Compare(NL(".m4v"), true) || !ext.Compare(NL("m4v"), true))
    {
      return GEN_NEW GRPVIDEOFILEMP4();
    }
  #endif

  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPVIDEOFILE::DeleteInstance(GRPVIDEOFILE* videofile)
* @brief      Delete instance
* @ingroup    GRAPHIC
* 
* @param[in]  videofile : Videofile pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILE::DeleteInstance(GRPVIDEOFILE* videofile)
{
  if(!videofile) return false;

  GEN_DELETE videofile;
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool GRPVIDEOFILE::ProbePropertys(XCHAR* xpath, GRPVIDEOFILE_PROPERTYS& out)
* @brief      Reads container metadata (nframes/fps/size) without keeping the file open.
* @ingroup    GRAPHIC
*
*---------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILE::ProbePropertys(XCHAR* xpath, GRPVIDEOFILE_PROPERTYS& out)
{
  out = GRPVIDEOFILE_PROPERTYS();
  if(!xpath || !(*xpath)) return false;

  GRPVIDEOFILE* vf = CreateByExtension(xpath);
  if(!vf) return false;

  bool ok = vf->Open(xpath);
  if(ok && vf->GetPropertys())
    {
      out = *(vf->GetPropertys());
      ok  = (out.nframes > 0 && out.framerate > 0);
    }
   else
    {
      ok = false;
    }

  vf->Close();
  DeleteInstance(vf);
  return ok;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPVIDEOFILE::Open(XCHAR* xpath)
* @brief      Open
* @ingroup    GRAPHIC
* 
* @param[in]  xpath : Path to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILE::Open(XCHAR* xpath)
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPVIDEOFILE::Create(XCHAR* xpath, GRPVIDEOFILE_PROPERTYS& propertys)
* @brief      Create resource
* @ingroup    GRAPHIC
* 
* @param[in]  xpath : Path to use.
* @param[in]  propertys : Propertys value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILE::Create(XCHAR* xpath, GRPVIDEOFILE_PROPERTYS& propertys)
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRPVIDEOFILE_PROPERTYS* GRPVIDEOFILE::GetPropertys()
* @brief      Get propertys
* @ingroup    GRAPHIC
* 
* @return     GRPVIDEOFILE_PROPERTYS* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRPVIDEOFILE_PROPERTYS*  GRPVIDEOFILE::GetPropertys()
{
  return &propertys;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XBYTE* GRPVIDEOFILE::GetDataFrame(XDWORD index_frame, XDWORD& sizeframe)
* @brief      Get data frame
* @ingroup    GRAPHIC
* 
* @param[in]  index_frame : Index frame value.
* @param[in]  sizeframe : Sizeframe value.
* 
* @return     XBYTE* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XBYTE* GRPVIDEOFILE::GetDataFrame(XDWORD index_frame, XDWORD& sizeframe)
{
  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPVIDEOFILE::AddFrame(XBYTE* dataframe, XDWORD dataframesize)
* @brief      Add frame
* @ingroup    GRAPHIC
* 
* @param[in]  dataframe : Dataframe pointer to use.
* @param[in]  dataframesize : Dataframesize value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILE::AddFrame(XBYTE* dataframe, XDWORD dataframesize)
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRPBITMAP* GRPVIDEOFILE::GetBitmapFrame(XDWORD index_frame)
* @brief      Get bitmap frame
* @ingroup    GRAPHIC
* 
* @param[in]  index_frame : Index frame value.
* 
* @return     GRPBITMAP* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRPBITMAP* GRPVIDEOFILE::GetBitmapFrame(XDWORD index_frame)
{
  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPVIDEOFILE::AddBitmapFrame(GRPBITMAP* bitmap)
* @brief      Add bitmap frame
* @ingroup    GRAPHIC
* 
* @param[in]  bitmap : Bitmap pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILE::AddBitmapFrame(GRPBITMAP* bitmap)
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool GRPVIDEOFILE::AddAudioSamples(XBYTE* pcm, XDWORD nbytes, XDWORD nsamples, XDWORD samplerate, XDWORD channels)
* @brief      Add PCM S16LE audio samples (base stub)
* @ingroup    GRAPHIC
*
* @param[in]  pcm : Interleaved S16LE PCM pointer.
* @param[in]  nbytes : Byte size of pcm.
* @param[in]  nsamples : Sample frames (per channel).
* @param[in]  samplerate : Sample rate in Hz.
* @param[in]  channels : Channel count.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILE::AddAudioSamples(XBYTE* pcm, XDWORD nbytes, XDWORD nsamples, XDWORD samplerate, XDWORD channels)
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool GRPVIDEOFILE::DecodeAudioPCM(XBUFFER& pcm, XDWORD& samplerate, XDWORD& channels)
* @brief      Decode whole audio track to interleaved S16LE (base stub).
* @ingroup    GRAPHIC
*
*---------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILE::DecodeAudioPCM(XBUFFER& pcm, XDWORD& samplerate, XDWORD& channels)
{
  pcm.Delete();
  samplerate = 0;
  channels   = 0;
  return false;
}

    
/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPVIDEOFILE::Close()
* @brief      Close
* @ingroup    GRAPHIC
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPVIDEOFILE::Close()
{
 return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRPVIDEOFILE::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    GRAPHIC
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRPVIDEOFILE::Clean()
{

}
