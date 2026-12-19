/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       GRPFactory.cpp
* 
* @class      GRPFACTORY
* @brief      Graphics Factory class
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

#include "GRPFactory.h"

#include "GRPScreen.h"
#include "GRP2DCanvasAGG.h"
#include "GRPBitmap.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

GRPFACTORY* GRPFACTORY::instance = NULL;


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRPFACTORY::GRPFACTORY()
* @brief      Constructor of class
* @ingroup    GRAPHIC
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRPFACTORY::GRPFACTORY()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRPFACTORY::~GRPFACTORY()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    GRAPHIC
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRPFACTORY::~GRPFACTORY()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPFACTORY::GetIsInstanced()
* @brief      Get is instanced
* @ingroup    GRAPHIC
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPFACTORY::GetIsInstanced()
{
  return instance!=NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRPFACTORY& GRPFACTORY::GetInstance()
* @brief      Get instance
* @ingroup    GRAPHIC
* 
* @return     GRPFACTORY& : Reference to the requested object.
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRPFACTORY& GRPFACTORY::GetInstance()
{
  if(!instance)
    {
      instance = GEN_NEW GRPFACTORY();
    }

  return (*instance);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPFACTORY::SetInstance(GRPFACTORY* _instance)
* @brief      Set instance
* @ingroup    GRAPHIC
* 
* @param[in]  _instance : Instance pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPFACTORY::SetInstance(GRPFACTORY* _instance)
{
  if(!_instance) return false;

  instance = _instance;

  return (instance)?true:false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPFACTORY::DelInstance()
* @brief      Del instance
* @ingroup    GRAPHIC
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPFACTORY::DelInstance()
{
  if(!instance) return false;

  GEN_DELETE instance;
  instance = NULL;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRPSCREEN* GRPFACTORY::CreateScreen()
* @brief      Create screen
* @ingroup    GRAPHIC
* 
* @return     GRPSCREEN* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRPSCREEN* GRPFACTORY::CreateScreen()
{
  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPFACTORY::DeleteScreen(GRPSCREEN* screen)
* @brief      Delete screen
* @ingroup    GRAPHIC
* 
* @param[in]  screen : screen class to delete
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPFACTORY::DeleteScreen(GRPSCREEN* screen)
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRP2DCANVAS* GRPFACTORY::CreateCanvas(GRPPROPERTIES* properties)
* @brief      Create canvas
* @ingroup    GRAPHIC
* 
* @param[in]  properties : properties to generate canvas
* 
* @return     GRP2DCANVAS* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRP2DCANVAS* GRPFACTORY::CreateCanvas(GRPPROPERTIES* properties)
{
  GRP2DCANVAS*      canvas = NULL;
  GRPPROPERTYMODE mode   = GRPPROPERTYMODE_XX_UNKNOWN;

  if(!properties) 
    {
      return NULL;
    }

  mode = properties->GetMode();
  if(mode == GRPPROPERTYMODE_XX_UNKNOWN) 
    {
      return NULL;
    }

  if(!properties->GetWidth() || !properties->GetHeight()) 
    {
      return NULL;
    }

  switch(mode)
    {
      case GRPPROPERTYMODE_08_INDEX     : break;
      case GRPPROPERTYMODE_16_RGBA_4444 : break;
      case GRPPROPERTYMODE_16_RGBA_5551 : canvas =  (GRP2DCANVAS*)GEN_NEW GRP2DCANVASAGG<agg::pixfmt_rgb555, agg::rgba8>();   break;
      case GRPPROPERTYMODE_16_RGB_565   : canvas =  (GRP2DCANVAS*)GEN_NEW GRP2DCANVASAGG<agg::pixfmt_rgb565, agg::rgba8>();   break;
      case GRPPROPERTYMODE_16_SRGB_565  : break;
      case GRPPROPERTYMODE_24_RGB_888   : canvas =  (GRP2DCANVAS*)GEN_NEW GRP2DCANVASAGG<agg::pixfmt_rgb24 , agg::rgba8>();   break;
      case GRPPROPERTYMODE_24_BGR_888   : canvas =  (GRP2DCANVAS*)GEN_NEW GRP2DCANVASAGG<agg::pixfmt_bgr24 , agg::rgba8>();   break;
      case GRPPROPERTYMODE_32_RGBA_8888 : canvas =  (GRP2DCANVAS*)GEN_NEW GRP2DCANVASAGG<agg::pixfmt_rgba32, agg::rgba8>();   break;
      case GRPPROPERTYMODE_32_BGRA_8888 : canvas =  (GRP2DCANVAS*)GEN_NEW GRP2DCANVASAGG<agg::pixfmt_bgra32, agg::rgba8>();   break;
                               default  : break;
    }

  if(canvas)  
    {
      canvas->CopyPropertysFrom(properties);
    }

  return canvas;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPFACTORY::DeleteCanvas(GRP2DCANVAS* canvas)
* @brief      Delete canvas
* @ingroup    GRAPHIC
* 
* @param[in]  canvas : canvas to delete
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPFACTORY::DeleteCanvas(GRP2DCANVAS* canvas)
{
  if(!canvas) 
    {
      return false;
    }

  canvas->Buffer_Delete();

  GEN_DELETE canvas;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRPBITMAP* GRPFACTORY::CreateBitmap(int width, int height, GRPPROPERTYMODE mode, bool isbufferinverse)
* @brief      Create bitmap
* @ingroup    GRAPHIC
* 
* @param[in]  width : Width value.
* @param[in]  height : Height value.
* @param[in]  mode : Mode value.
* @param[in]  isbufferinverse : Isbufferinverse value.
* 
* @return     GRPBITMAP* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRPBITMAP* GRPFACTORY::CreateBitmap(int width, int height, GRPPROPERTYMODE mode, bool isbufferinverse)
{
  GRPBITMAP* bitmap = NULL;

  if(mode == GRPPROPERTYMODE_XX_UNKNOWN) return NULL;

  switch(mode)
    {
      case GRPPROPERTYMODE_08_INDEX     : break;
      case GRPPROPERTYMODE_16_RGBA_4444 : break;
      case GRPPROPERTYMODE_16_RGBA_5551 : bitmap =  (GRPBITMAP*)GEN_NEW GRPBITMAPPIXELFORMATBUFFER<agg::pixfmt_rgb555, agg::rgba8>(width, height, mode, isbufferinverse);   break;
      case GRPPROPERTYMODE_16_RGB_565   : bitmap =  (GRPBITMAP*)GEN_NEW GRPBITMAPPIXELFORMATBUFFER<agg::pixfmt_rgb565, agg::rgba8>(width, height, mode, isbufferinverse);   break;
      case GRPPROPERTYMODE_16_SRGB_565  : break;
      case GRPPROPERTYMODE_24_RGB_888   : bitmap =  (GRPBITMAP*)GEN_NEW GRPBITMAPPIXELFORMATBUFFER<agg::pixfmt_rgb24 , agg::rgba8>(width, height, mode, isbufferinverse);   break;
      case GRPPROPERTYMODE_24_BGR_888   : bitmap =  (GRPBITMAP*)GEN_NEW GRPBITMAPPIXELFORMATBUFFER<agg::pixfmt_bgr24 , agg::rgba8>(width, height, mode, isbufferinverse);   break;
      case GRPPROPERTYMODE_32_RGBA_8888 : bitmap =  (GRPBITMAP*)GEN_NEW GRPBITMAPPIXELFORMATBUFFER<agg::pixfmt_rgba32, agg::rgba8>(width, height, mode, isbufferinverse);   break;
      case GRPPROPERTYMODE_32_BGRA_8888 : bitmap =  (GRPBITMAP*)GEN_NEW GRPBITMAPPIXELFORMATBUFFER<agg::pixfmt_bgra32, agg::rgba8>(width, height, mode, isbufferinverse);   break;

                            default     : break;
    }

  return bitmap;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPFACTORY::DeleteBitmap(GRPBITMAP* bitmap)
* @brief      Delete bitmap
* @ingroup    GRAPHIC
* 
* @param[in]  bitmap : bitmap class to delete
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPFACTORY::DeleteBitmap(GRPBITMAP* bitmap)
{
  if(!bitmap) return false;

  GEN_DELETE bitmap;

  return false;
}


#ifdef GRP_DESKTOPMANAGER_ACTIVE

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRPDESKTOPMANAGER* GRPFACTORY::CreateDesktopManager()
* @brief      Create desktop manager
* @ingroup    GRAPHIC
* 
* @return     GRPDESKTOPMANAGER* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRPDESKTOPMANAGER* GRPFACTORY::CreateDesktopManager()
{
  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRPFACTORY::DeleteDesktopManager(GRPDESKTOPMANAGER* desktopmanager)
* @brief      Delete desktop manager
* @ingroup    GRAPHIC
* 
* @param[in]  desktopmanager : Desktopmanager pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRPFACTORY::DeleteDesktopManager(GRPDESKTOPMANAGER* desktopmanager)
{
  return false;
}

#endif


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRPFACTORY::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    GRAPHIC
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRPFACTORY::Clean()
{

}

