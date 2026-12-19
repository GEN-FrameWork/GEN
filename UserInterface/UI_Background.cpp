/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       UI_Background.cpp
* 
* @class      UI_BACKGROUND
* @brief      User Interface Background class
* @ingroup    USERINTERFACE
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

#include "UI_Background.h"

#include "GRPBitmapFile.h"

#include "UI_Manager.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         UI_BACKGROUND::UI_BACKGROUND()
* @brief      Constructor of class
* @ingroup    USERINTERFACE
* 
* --------------------------------------------------------------------------------------------------------------------*/
UI_BACKGROUND::UI_BACKGROUND()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         UI_BACKGROUND::~UI_BACKGROUND()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    USERINTERFACE
* 
* --------------------------------------------------------------------------------------------------------------------*/
UI_BACKGROUND::~UI_BACKGROUND()
{
  if(bitmap)
    {
      GEN_DELETE bitmap;
    }

  if(patternbitmap)
    {
      GEN_DELETE patternbitmap;
    }

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         UI_COLOR* UI_BACKGROUND::GetColor()
* @brief      Get color
* @ingroup    USERINTERFACE
* 
* @return     UI_COLOR* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
UI_COLOR* UI_BACKGROUND::GetColor()
{
  return &color;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XSTRING* UI_BACKGROUND::GetBitmapFileName()
* @brief      Get bitmap file name
* @note       This is also the source file for GetPatternBitmap() when the layout uses "backgroundseamlesspattern" -
*             the same "backgroundimg" resource is either stretched to the layout (GetBitmap()) or tiled
*             (GetPatternBitmap()), never both, depending on that flag.
* @ingroup    USERINTERFACE
* 
* @return     XSTRING* : Pointer to the requested string; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* UI_BACKGROUND::GetBitmapFileName()
{
  return &bitmapfilename;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRPBITMAP* UI_BACKGROUND::GetBitmap()
* @brief      Get bitmap
* @ingroup    USERINTERFACE
* 
* @return     GRPBITMAP* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRPBITMAP* UI_BACKGROUND::GetBitmap()
{
  return bitmap;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool UI_BACKGROUND::SetBitmap(GRPBITMAP* bitmap)
* @brief      Set bitmap
* @ingroup    USERINTERFACE
* 
* @param[in]  bitmap : Bitmap pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool UI_BACKGROUND::SetBitmap(GRPBITMAP* bitmap)
{
  this->bitmap = bitmap;

  return bitmap?true:false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRPBITMAP* UI_BACKGROUND::GetPatternBitmap()
* @brief      Get pattern bitmap
* @note       Unlike GetBitmap(), the returned bitmap is meant to be tiled (seamless pattern) rather than drawn
*             once covering the whole layout; see UI_MANAGER::Layout_PutBackgroundSeamlessPattern(). It is loaded
*             from the very same "backgroundimg" resource as GetBitmap() - see GetBitmapFileName() - only routed
*             here instead, at CreateLayouts() time, when "backgroundseamlesspattern" resolves to true; a layout
*             therefore never has both GetBitmap() and GetPatternBitmap() set at the same time.
* @ingroup    USERINTERFACE
* 
* @return     GRPBITMAP* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRPBITMAP* UI_BACKGROUND::GetPatternBitmap()
{
  return patternbitmap;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool UI_BACKGROUND::SetPatternBitmap(GRPBITMAP* patternbitmap)
* @brief      Set pattern bitmap
* @ingroup    USERINTERFACE
* 
* @param[in]  patternbitmap : Patternbitmap pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool UI_BACKGROUND::SetPatternBitmap(GRPBITMAP* patternbitmap)
{
  this->patternbitmap = patternbitmap;

  return patternbitmap?true:false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void UI_BACKGROUND::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    USERINTERFACE
* 
* --------------------------------------------------------------------------------------------------------------------*/
void UI_BACKGROUND::Clean()
{
  bitmap         = NULL;
  patternbitmap  = NULL;
}

