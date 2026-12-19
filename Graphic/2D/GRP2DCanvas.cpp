/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       GRP2DCanvas.cpp
* 
* @class      GRP2DCANVAS
* @brief      Graphics Canvas class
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

#include "GRP2DCanvas.h"

#include "GRP2DRebuildAreas.h"
#include "GRPViewPort.h"



/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"




/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/



/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/




/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRP2DCANVAS_VECTORFONT_CONFIG::GRP2DCANVAS_VECTORFONT_CONFIG()
* @brief      Constructor of class
* @ingroup    GRAPHIC
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRP2DCANVAS_VECTORFONT_CONFIG::GRP2DCANVAS_VECTORFONT_CONFIG()
{
  Clean();    
  color = GEN_NEW GRP2DCOLOR_RGBA8(0, 0, 0);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRP2DCANVAS_VECTORFONT_CONFIG::~GRP2DCANVAS_VECTORFONT_CONFIG()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    GRAPHIC
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRP2DCANVAS_VECTORFONT_CONFIG::~GRP2DCANVAS_VECTORFONT_CONFIG()
{
  if(color) 
    {
      GEN_DELETE color;   
      color = NULL;
    }      

  Clean();                                                                                                                                                                                              
} 


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRP2DCANVAS_VECTORFONT_CONFIG::GetSize(double& width, double& height)
* @brief      Get size
* @ingroup    GRAPHIC
* 
* @param[in]  width : Width value.
* @param[in]  height : Height value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRP2DCANVAS_VECTORFONT_CONFIG::GetSize(double& width, double& height)
{
  width   = this->width;
  height  = this->height;    

  return true;
}

 
/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRP2DCANVAS_VECTORFONT_CONFIG::SetSize(double width, double height)
* @brief      Set size
* @ingroup    GRAPHIC
* 
* @param[in]  width : Width value.
* @param[in]  height : Height value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRP2DCANVAS_VECTORFONT_CONFIG::SetSize(double width, double height)
{
  this->width   = width;
  this->height  = height; 

  return true;   
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         double GRP2DCANVAS_VECTORFONT_CONFIG::GetSize()
* @brief      Get size
* @ingroup    GRAPHIC
* 
* @return     double : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
double GRP2DCANVAS_VECTORFONT_CONFIG::GetSize()
{
  if(height > width) return height;
    else if(height < width) return width;
      else if(height == width) return width;
  
  return width;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRP2DCANVAS_VECTORFONT_CONFIG::SetSize(double size)
* @brief      Set size
* @ingroup    GRAPHIC
* 
* @param[in]  size : Size value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRP2DCANVAS_VECTORFONT_CONFIG::SetSize(double size)
{
  this->width  = size;
  this->height = size;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         double GRP2DCANVAS_VECTORFONT_CONFIG::GetWidth()
* @brief      Get width
* @ingroup    GRAPHIC
* 
* @return     double : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
double GRP2DCANVAS_VECTORFONT_CONFIG::GetWidth()                                 
{ 
  return width;               
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS_VECTORFONT_CONFIG::SetWidth(double width)
* @brief      Set width
* @ingroup    GRAPHIC
* 
* @param[in]  width : Width value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS_VECTORFONT_CONFIG::SetWidth(double width)                     
{ 
  this->width = width;        
}

    
/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         double GRP2DCANVAS_VECTORFONT_CONFIG::GetHeight()
* @brief      Get height
* @ingroup    GRAPHIC
* 
* @return     double : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
double GRP2DCANVAS_VECTORFONT_CONFIG::GetHeight()                                 
{ 
  return height;              
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS_VECTORFONT_CONFIG::SetHeight(double height)
* @brief      Set height
* @ingroup    GRAPHIC
* 
* @param[in]  height : Height value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS_VECTORFONT_CONFIG::SetHeight(double height)                    
{ 
  this->height = height;      
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRP2DCOLOR_RGBA8* GRP2DCANVAS_VECTORFONT_CONFIG::GetColor()
* @brief      Get color
* @ingroup    GRAPHIC
* 
* @return     GRP2DCOLOR_RGBA8* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRP2DCOLOR_RGBA8* GRP2DCANVAS_VECTORFONT_CONFIG::GetColor()                                 
{
  return color;               
}

  
/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS_VECTORFONT_CONFIG::SetColor(GRP2DCOLOR_RGBA8* color)
* @brief      Set color
* @ingroup    GRAPHIC
* 
* @param[in]  color : Color value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS_VECTORFONT_CONFIG::SetColor(GRP2DCOLOR_RGBA8* color)          
{ 
  if(!color) return;

  this->color->r = color->r;
  this->color->g = color->g;
  this->color->b = color->b;
  this->color->a = color->a;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRP2DCANVAS_VECTORFONT_CONFIG::IsKerning()
* @brief      Is kerning
* @ingroup    GRAPHIC
* 
* @return     bool : true if the condition is met; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRP2DCANVAS_VECTORFONT_CONFIG::IsKerning()
{
  return iskerning;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS_VECTORFONT_CONFIG::SetKerning(bool iskerning)
* @brief      Set kerning
* @ingroup    GRAPHIC
* 
* @param[in]  iskerning : Iskerning value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS_VECTORFONT_CONFIG::SetKerning(bool iskerning)
{
  this->iskerning = iskerning;
}

  
/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS_VECTORFONT_CONFIG::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    GRAPHIC
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS_VECTORFONT_CONFIG::Clean()
{
  width       = 0.0f;
  height      = 0.0f;
  color       = NULL;
  iskerning   = false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         GRP2DCANVAS_VECTORFONT_FACE::GRP2DCANVAS_VECTORFONT_FACE()
* @brief      Constructor of class
* @ingroup    GRAPHIC
*
* --------------------------------------------------------------------------------------------------------------------*/
GRP2DCANVAS_VECTORFONT_FACE::GRP2DCANVAS_VECTORFONT_FACE()
{
  name.Empty();
  pathfile.Empty();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         GRP2DCANVAS_VECTORFONT_FACE::~GRP2DCANVAS_VECTORFONT_FACE()
* @brief      Destructor of class
* @ingroup    GRAPHIC
*
* --------------------------------------------------------------------------------------------------------------------*/
GRP2DCANVAS_VECTORFONT_FACE::~GRP2DCANVAS_VECTORFONT_FACE()
{
  name.Empty();
  pathfile.Empty();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRP2DCANVAS::GRP2DCANVAS()
* @brief      Constructor of class
* @ingroup    GRAPHIC
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRP2DCANVAS::GRP2DCANVAS()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRP2DCANVAS::~GRP2DCANVAS()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    GRAPHIC
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRP2DCANVAS::~GRP2DCANVAS()
{
  RebuildAllAreas();
  DeleteAllRebuildAreas();

  vectorfont_faces.DeleteContents();
  vectorfont_faces.DeleteAll();
  vectorfont_selected.Empty();

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRP2DCANVAS::Buffer_Create()
* @brief      Buffer create
* @ingroup    GRAPHIC
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRP2DCANVAS::Buffer_Create()
{
  buffersize = (width * height * GetBytesperPixel());
  buffer     = GEN_NEW XBYTE[buffersize];
  if(!buffer)
    {
      return false;
    }

  // A freshly allocated buffer holds whatever the heap left in it. Nothing in the engine guarantees that
  // every single pixel is written before the first Update(): repainting is driven by rebuild areas, so any
  // region that no layout actually covers keeps showing the raw memory as garbage. The strip a custom
  // window chrome paints over with a semi-transparent caption is exactly such a region, which is why the
  // garbage used to be visible along the top of the window on the first frames. It is worse than a cosmetic
  // one-off: the FIRST rebuild area created over an uncovered region captures that garbage as its saved
  // "background" and restores it on every later repaint. Start from a known, fully transparent surface.
  Buffer_SetToZero();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XBYTE* GRP2DCANVAS::Buffer_Get()
* @brief      Buffer get
* @ingroup    GRAPHIC
* 
* @return     XBYTE* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XBYTE* GRP2DCANVAS::Buffer_Get()
{
  return buffer;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD GRP2DCANVAS::Buffer_GetSize()
* @brief      Buffer get size
* @ingroup    GRAPHIC
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD GRP2DCANVAS::Buffer_GetSize()
{
  return buffersize;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRP2DCANVAS::Buffer_SetToZero()
* @brief      Buffer set to zero
* @ingroup    GRAPHIC
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRP2DCANVAS::Buffer_SetToZero()
{
  if(!Buffer_Get()) 
    {
      return false;
    }

  memset(Buffer_Get(), 0, buffersize);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRP2DCANVAS::Buffer_Delete()
* @brief      Buffer delete
* @ingroup    GRAPHIC
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRP2DCANVAS::Buffer_Delete()
{
  if(!buffer) 
    {
      return false;
    }

  GEN_DELETE_ARRAY buffer;
  buffer = NULL;

  buffersize = 0;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS::Clear(const GRP2DCOLOR* color)
* @brief      Clear
* @ingroup    GRAPHIC
* 
* @param[in]  color : Color value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS::Clear(const GRP2DCOLOR* color)
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS::GetClipBox(double& x1, double& y1, double& x2, double& y2)
* @brief      Get clip box
* @ingroup    GRAPHIC
* 
* @param[in]  x1 : X1 value.
* @param[in]  y1 : Y1 value.
* @param[in]  x2 : X2 value.
* @param[in]  y2 : Y2 value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS::GetClipBox(double& x1, double& y1, double& x2, double& y2)
{
  x1 = lastcliprect.x1;
  y1 = lastcliprect.y1;
  x2 = lastcliprect.x2;
  y2 = lastcliprect.y2;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS::GetClipBox(XRECT& rect)
* @brief      Get clip box
* @ingroup    GRAPHIC
* 
* @param[in]  rect : Rectangle to use.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS::GetClipBox(XRECT& rect)
{
  rect.CopyFrom(lastcliprect);   
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XRECT& GRP2DCANVAS::GetClipBox()
* @brief      Get clip box
* @ingroup    GRAPHIC
* 
* @return     XRECT& : Reference to the requested object.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XRECT& GRP2DCANVAS::GetClipBox()
{
  return lastcliprect;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS::SetClipBox(double x1, double y1, double x2, double y2)
* @brief      Set clip box
* @ingroup    GRAPHIC
* 
* @param[in]  x1 : X1 value.
* @param[in]  y1 : Y1 value.
* @param[in]  x2 : X2 value.
* @param[in]  y2 : Y2 value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void  GRP2DCANVAS::SetClipBox(double x1, double y1, double x2, double y2)
{
  lastcliprect.x1 = x1;
  lastcliprect.y1 = y1;
  lastcliprect.x2 = x2;
  lastcliprect.y2 = y2;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS::SetClipBox(XRECT& rect)
* @brief      Set clip box
* @ingroup    GRAPHIC
* 
* @param[in]  rect : Rectangle to use.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS::SetClipBox(XRECT& rect)
{
  lastcliprect.CopyFrom(rect);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRP2DCOLOR* GRP2DCANVAS::GetPixel(double x, double y)
* @brief      Get pixel
* @ingroup    GRAPHIC
* 
* @param[in]  x : x pos of pixel
* @param[in]  y : y pos of pixel
* 
* @return     GRP2DCOLOR* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRP2DCOLOR* GRP2DCANVAS::GetPixel(double x, double y)
{
  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS::PutPixel(double x, double y, const GRP2DCOLOR* color)
* @brief      Put pixel
* @ingroup    GRAPHIC
* 
* @param[in]  x : x pos to put pixel
* @param[in]  y : y pos to put pixel
* @param[in]  color : color to put
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS::PutPixel(double x, double y, const GRP2DCOLOR* color)
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS::PutBlendPixel(double x, double y, const GRP2DCOLOR* color, double alpha)
* @brief      Put blend pixel
* @ingroup    GRAPHIC
* 
* @param[in]  x : x pos to put pixel
* @param[in]  y : y pos to put pixel
* @param[in]  color : color to put
* @param[in]  alpha : alpha to put pixel
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS::PutBlendPixel(double x, double y, const GRP2DCOLOR* color, double alpha)
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRP2DCOLOR* GRP2DCANVAS::GetFillColor()
* @brief      Get fill color
* @ingroup    GRAPHIC
* 
* @return     GRP2DCOLOR* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRP2DCOLOR* GRP2DCANVAS::GetFillColor()
{
  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS::SetFillColor(const GRP2DCOLOR* color)
* @brief      Set fill color
* @ingroup    GRAPHIC
* 
* @param[in]  color : color to fill
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS::SetFillColor(const GRP2DCOLOR* color)
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRP2DCOLOR* GRP2DCANVAS::GetLineColor()
* @brief      Get line color
* @ingroup    GRAPHIC
* 
* @return     GRP2DCOLOR* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRP2DCOLOR* GRP2DCANVAS::GetLineColor()
{
  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS::SetLineColor(const GRP2DCOLOR* color)
* @brief      Set line color
* @ingroup    GRAPHIC
* 
* @param[in]  color : color to lines
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS::SetLineColor(const GRP2DCOLOR* color)
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         double GRP2DCANVAS::GetLineWidth()
* @brief      Get line width
* @ingroup    GRAPHIC
* 
* @return     double : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
double GRP2DCANVAS::GetLineWidth()
{
  return linewidth;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS::SetLineWidth(double linewidth)
* @brief      Set line width
* @ingroup    GRAPHIC
* 
* @param[in]  linewidth : GEN_NEW line width
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS::SetLineWidth(double linewidth)
{
  this->linewidth = linewidth;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         double GRP2DCANVAS::GetDashLength()
* @brief      Get dash length
* @ingroup    GRAPHIC
* 
* @return     double : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
double GRP2DCANVAS::GetDashLength()
{
  return dashlength;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS::SetDashLenght(double dashlength)
* @brief      Set dash lenght
* @ingroup    GRAPHIC
* 
* @param[in]  dashlength : GEN_NEW dash lenght
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS::SetDashLenght(double dashlength)
{
  this->dashlength = dashlength;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS::Line(double x1, double y1, double x2, double y2)
* @brief      Line
* @ingroup    GRAPHIC
* 
* @param[in]  x1 : X1 value.
* @param[in]  y1 : Y1 value.
* @param[in]  x2 : X2 value.
* @param[in]  y2 : Y2 value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS::Line(double x1, double y1, double x2, double y2)
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS::Rectangle(double x1, double y1, double x2, double y2, bool isfill)
* @brief      Rectangle
* @ingroup    GRAPHIC
* 
* @param[in]  x1 : X1 value.
* @param[in]  y1 : Y1 value.
* @param[in]  x2 : X2 value.
* @param[in]  y2 : Y2 value.
* @param[in]  isfill : Isfill value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS::Rectangle(double x1, double y1, double x2, double y2, bool isfill)
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS::Circle(double x, double y, double radius, bool isfill)
* @brief      Circle
* @ingroup    GRAPHIC
* 
* @param[in]  x : x center position
* @param[in]  y : y center position
* @param[in]  radius : radius of circle
* @param[in]  isfill : is fill
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS::Circle(double x, double y, double radius, bool isfill)
{
  Ellipse(x, y, radius, radius, isfill);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS::Ellipse(double x, double y, double rx, double ry, bool isfill)
* @brief      Ellipse
* @ingroup    GRAPHIC
* 
* @param[in]  x : x center position
* @param[in]  y : y center position
* @param[in]  rx : x radius of ellipse
* @param[in]  ry : y radius of ellipse
* @param[in]  isfill : is fill
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS::Ellipse(double x, double y, double rx, double ry, bool isfill)
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS::Polygon(GRP2DVERTEXS& vertexs, bool isfill)
* @brief      Polygon
* @ingroup    GRAPHIC
* 
* @param[in]  vertexs : vector of vertex
* @param[in]  isfill : is fill
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS::Polygon(GRP2DVERTEXS& vertexs, bool isfill)
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS::Path(GRP2DPATH& path, bool isfill)
* @brief      Path
* @ingroup    GRAPHIC
* 
* @param[in]  path : path with the segments
* @param[in]  isfill : is fill
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS::Path(GRP2DPATH& path, bool isfill)
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS::PathGradientLinear(GRP2DPATH& path, bool evenodd, double x1, double y1, double x2, double y2, GRP2DGRADIENTSTOP* stops, int nstops)
* @brief      Path gradient linear (base : nothing; implemented by the AGG canvas)
* @ingroup    GRAPHIC
* 
* @param[in]  path : Path to use.
* @param[in]  evenodd : Evenodd value.
* @param[in]  x1 : X1 value.
* @param[in]  y1 : Y1 value.
* @param[in]  x2 : X2 value.
* @param[in]  y2 : Y2 value.
* @param[in]  stops : Stops pointer to use.
* @param[in]  nstops : Nstops value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS::PathGradientLinear(GRP2DPATH& path, bool evenodd, double x1, double y1, double x2, double y2, GRP2DGRADIENTSTOP* stops, int nstops)
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS::PathGradientRadial(GRP2DPATH& path, bool evenodd, double cx, double cy, double r, GRP2DGRADIENTSTOP* stops, int nstops)
* @brief      Path gradient radial (base : nothing; implemented by the AGG canvas)
* @ingroup    GRAPHIC
* 
* @param[in]  path : Path to use.
* @param[in]  evenodd : Evenodd value.
* @param[in]  cx : Cx value.
* @param[in]  cy : Cy value.
* @param[in]  r : R value.
* @param[in]  stops : Stops pointer to use.
* @param[in]  nstops : Nstops value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS::PathGradientRadial(GRP2DPATH& path, bool evenodd, double cx, double cy, double r, GRP2DGRADIENTSTOP* stops, int nstops)
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS::PathGradientLinearStroke(GRP2DPATH& path, double linewidth, double x1, double y1, double x2, double y2, GRP2DGRADIENTSTOP* stops, int nstops)
* @brief      Path gradient linear stroke (base : nothing; implemented by the AGG canvas)
* @ingroup    GRAPHIC
* 
* @param[in]  path : Path to use.
* @param[in]  linewidth : Linewidth value.
* @param[in]  x1 : X1 value.
* @param[in]  y1 : Y1 value.
* @param[in]  x2 : X2 value.
* @param[in]  y2 : Y2 value.
* @param[in]  stops : Stops pointer to use.
* @param[in]  nstops : Nstops value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS::PathGradientLinearStroke(GRP2DPATH& path, double linewidth, double x1, double y1, double x2, double y2, GRP2DGRADIENTSTOP* stops, int nstops)
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS::PathGradientRadialStroke(GRP2DPATH& path, double linewidth, double cx, double cy, double r, GRP2DGRADIENTSTOP* stops, int nstops)
* @brief      Path gradient radial stroke (base : nothing; implemented by the AGG canvas)
* @ingroup    GRAPHIC
* 
* @param[in]  path : Path to use.
* @param[in]  linewidth : Linewidth value.
* @param[in]  cx : Cx value.
* @param[in]  cy : Cy value.
* @param[in]  r : R value.
* @param[in]  stops : Stops pointer to use.
* @param[in]  nstops : Nstops value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS::PathGradientRadialStroke(GRP2DPATH& path, double linewidth, double cx, double cy, double r, GRP2DGRADIENTSTOP* stops, int nstops)
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS::RoundRect(double x1, double y1, double x2, double y2, double radius, bool isfill)
* @brief      Round rect
* @ingroup    GRAPHIC
* 
* @param[in]  x1 : X1 value.
* @param[in]  y1 : Y1 value.
* @param[in]  x2 : X2 value.
* @param[in]  y2 : Y2 value.
* @param[in]  radius : Radius value.
* @param[in]  isfill : Isfill value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS::RoundRect(double x1, double y1, double x2, double y2, double radius, bool isfill)
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRPBITMAP* GRP2DCANVAS::GetBitmap(double x, double y, double width, double height)
* @brief      Get bitmap
* @ingroup    GRAPHIC
* 
* @param[in]  x : X coordinate.
* @param[in]  y : Y coordinate.
* @param[in]  width : Width value.
* @param[in]  height : Height value.
* 
* @return     GRPBITMAP* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRPBITMAP* GRP2DCANVAS::GetBitmap(double x, double y, double width, double height)
{
  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS::PutBitmapNoAlpha(double x, double y, GRPBITMAP* bitmap)
* @brief      Put bitmap no alpha
* @ingroup    GRAPHIC
* 
* @param[in]  x : X coordinate.
* @param[in]  y : Y coordinate.
* @param[in]  bitmap : Bitmap pointer to use.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS::PutBitmapNoAlpha(double x, double y, GRPBITMAP* bitmap)
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS::PutBitmap(double x, double y, GRPBITMAP* bitmap)
* @brief      Put bitmap
* @ingroup    GRAPHIC
* 
* @param[in]  x : x pos of bitmap
* @param[in]  y : y pos of bitmap
* @param[in]  bitmap : bitmap class to draw
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS::PutBitmap(double x, double y, GRPBITMAP* bitmap)
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS::PutBitmapAlpha(double x, double y, GRPBITMAP* bitmap, double alpha)
* @brief      Put bitmap alpha
* @ingroup    GRAPHIC
* 
* @param[in]  x : X coordinate.
* @param[in]  y : Y coordinate.
* @param[in]  bitmap : Bitmap pointer to use.
* @param[in]  alpha : Alpha value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS::PutBitmapAlpha(double x, double y, GRPBITMAP* bitmap, double alpha)
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS::PutBitmapFrame(double x, double y, GRPBITMAPFRAME* bitmapframe, double alpha)
* @brief      Put bitmap frame
* @ingroup    GRAPHIC
* 
* @param[in]  x : x pos of bitmap
* @param[in]  y : y pos of bitmap
* @param[in]  bitmapframe : bitmap frame class to draw
* @param[in]  alpha : bitmap frame class to draw
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS::PutBitmapFrame(double x, double y, GRPBITMAPFRAME* bitmapframe, double alpha)
{
  if(!bitmapframe)              return;
  if(!bitmapframe->GetBitmap()) return;

  if(alpha == 100)
         PutBitmap(x + bitmapframe->GetAjustX(), y + bitmapframe->GetAjustY(), bitmapframe->GetBitmap());
   else  PutBitmapAlpha(x + bitmapframe->GetAjustX(), y + bitmapframe->GetAjustY(), bitmapframe->GetBitmap(), alpha);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRP2DCANVAS::RasterFont_Select(XCHAR* fontname)
* @brief      Raster font select
* @ingroup    GRAPHIC
* 
* @param[in]  fontname : Fontname pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRP2DCANVAS::RasterFont_Select(XCHAR* fontname)
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRP2DCANVAS::RasterFont_Select(XSTRING* fontname)
* @brief      Raster font select
* @ingroup    GRAPHIC
* 
* @param[in]  fontname : Fontname pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRP2DCANVAS::RasterFont_Select(XSTRING* fontname)
{
  return RasterFont_Select(fontname->Get());
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRP2DCOLOR* GRP2DCANVAS::RasterFont_GetColor()
* @brief      Raster font get color
* @ingroup    GRAPHIC
* 
* @return     GRP2DCOLOR* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRP2DCOLOR* GRP2DCANVAS::RasterFont_GetColor()
{
  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS::RasterFont_SetColor(const GRP2DCOLOR* c)
* @brief      Raster font set color
* @ingroup    GRAPHIC
* 
* @param[in]  c : C value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS::RasterFont_SetColor(const GRP2DCOLOR* c)
{

}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         double GRP2DCANVAS::RasterFont_GetWidth(XCHAR* string)
* @brief      Raster font get width
* @ingroup    GRAPHIC
* 
* @param[in]  string : String to use.
* 
* @return     double : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
double GRP2DCANVAS::RasterFont_GetWidth(XCHAR* string)
{
  return 0.0f;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         double GRP2DCANVAS::RasterFont_GetHeight()
* @brief      Raster font get height
* @ingroup    GRAPHIC
* 
* @return     double : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
double GRP2DCANVAS::RasterFont_GetHeight()
{
  return 0.0f;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRP2DCANVAS::RasterFont_Printf(double x, double y, XCHAR* mask, ...)
* @brief      Raster font printf
* @ingroup    GRAPHIC
* 
* @param[in]  x : X coordinate.
* @param[in]  y : Y coordinate.
* @param[in]  mask : Mask pointer to use.
* @param[in]  ... : Variable argument list.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRP2DCANVAS::RasterFont_Printf(double x, double y, XCHAR* mask, ...)
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRP2DCANVAS::VectorFont_Load(XCHAR* fontnamefile)
* @brief      Vector font load
* @ingroup    GRAPHIC
* 
* @param[in]  fontnamefile : Fontnamefile pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRP2DCANVAS::VectorFont_Load(XCHAR* fontnamefile)
{
  XPATH fnamefile;

  fnamefile = fontnamefile;

  return VectorFont_Load(fnamefile);        
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRP2DCANVAS::VectorFont_Load(XPATH& fontnamefile)
* @brief      Vector font load
* @ingroup    GRAPHIC
* 
* @param[in]  fontnamefile : Fontnamefile value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRP2DCANVAS::VectorFont_Load(XPATH& fontnamefile)
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         GRP2DCANVAS_VECTORFONT_FACE* GRP2DCANVAS::VectorFont_FindFace(XCHAR* logicalname)
* @brief      Find a registered vector font face by logical name
* @note       INTERNAL
* @ingroup    GRAPHIC
*
* @param[in]  logicalname : Logical face name (e.g. "default", "cjk").
*
* @return     GRP2DCANVAS_VECTORFONT_FACE* : Face entry, or NULL if not registered.
*
* --------------------------------------------------------------------------------------------------------------------*/
GRP2DCANVAS_VECTORFONT_FACE* GRP2DCANVAS::VectorFont_FindFace(XCHAR* logicalname)
{
  if(!logicalname) return NULL;

  for(XDWORD c=0; c<vectorfont_faces.GetSize(); c++)
    {
      GRP2DCANVAS_VECTORFONT_FACE* face = vectorfont_faces.Get(c);
      if(face && !face->name.Compare(logicalname, true)) return face;
    }

  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool GRP2DCANVAS::VectorFont_Register(XCHAR* logicalname, XPATH& fontpath)
* @brief      Register (or replace) a logical vector font name bound to a file path
* @ingroup    GRAPHIC
*
* @param[in]  logicalname : Logical name used by Select / UI (GRP2DCANVAS_VECTORFONT_DEFAULT for skin primary).
* @param[in]  fontpath : Absolute or resolved path to the TTF/OTF file.
*
* @return     bool : true if registered; false if name/path invalid.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool GRP2DCANVAS::VectorFont_Register(XCHAR* logicalname, XPATH& fontpath)
{
  if(!logicalname || !logicalname[0]) return false;
  if(fontpath.IsEmpty()) return false;

  GRP2DCANVAS_VECTORFONT_FACE* face = VectorFont_FindFace(logicalname);
  if(face)
    {
      face->pathfile = fontpath;
      return true;
    }

  face = GEN_NEW GRP2DCANVAS_VECTORFONT_FACE();
  if(!face) return false;

  face->name.Set(logicalname);
  face->pathfile = fontpath;
  vectorfont_faces.Add(face);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool GRP2DCANVAS::VectorFont_Select(XCHAR* logicalname)
* @brief      Make a registered vector font the active face for measure/print
* @note       Phase 0: single AGG FreeType engine — Select reloads the face file via VectorFont_Load.
* @ingroup    GRAPHIC
*
* @param[in]  logicalname : Registered name, or NULL/empty for GRP2DCANVAS_VECTORFONT_DEFAULT.
*
* @return     bool : true if the face is active (already selected or loaded); false if unknown/unloadable.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool GRP2DCANVAS::VectorFont_Select(XCHAR* logicalname)
{
  XCHAR* name = logicalname;
  if(!name || !name[0]) name = GRP2DCANVAS_VECTORFONT_DEFAULT;

  if(!vectorfont_selected.IsEmpty() && !vectorfont_selected.Compare(name, true)) return true;

  GRP2DCANVAS_VECTORFONT_FACE* face = VectorFont_FindFace(name);
  if(!face) return false;

  if(!VectorFont_Load(face->pathfile)) return false;

  vectorfont_selected.Set(name);
  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         XSTRING* GRP2DCANVAS::VectorFont_GetSelected()
* @brief      Get the logical name of the currently selected vector font
* @ingroup    GRAPHIC
*
* @return     XSTRING* : Selected name (may be empty before first successful Load/Select).
*
* --------------------------------------------------------------------------------------------------------------------*/
XSTRING* GRP2DCANVAS::VectorFont_GetSelected()
{
  return &vectorfont_selected;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool GRP2DCANVAS::VectorFont_HasChar(XDWORD codepoint)
* @brief      True if the active face has a real glyph for codepoint (Phase 5)
* @note       Base: optimistic true. AGG overrides with FreeType glyph_index != 0.
* @ingroup    GRAPHIC
*
* --------------------------------------------------------------------------------------------------------------------*/
bool GRP2DCANVAS::VectorFont_HasChar(XDWORD codepoint)
{
  (void)codepoint;
  return true;
}






/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void GRP2DCANVAS::VectorFont_WidthCache_Clear()
* @brief      Invalidate GetWidthStack LRU slots.
* @ingroup    GRAPHIC
*
*---------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS::VectorFont_WidthCache_Clear()
{
  for(XDWORD i=0; i<GRP2DCANVAS_VECTORFONT_WIDTHCACHE_SLOTS; i++)
    {
      vectorfont_widthcache[i].valid = false;
      vectorfont_widthcache[i].width = 0.0;
    }
  vectorfont_widthcache_cursor = 0;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool GRP2DCANVAS::VectorFont_WidthCache_Lookup(...)
* @brief      Lookup GetWidthStack result.
* @ingroup    GRAPHIC
*
*---------------------------------------------------------------------------------------------------------------------*/
bool GRP2DCANVAS::VectorFont_WidthCache_Lookup(XDWORD texthash, XDWORD faceshash, XDWORD sizehash, double& outwidth)
{
  for(XDWORD i=0; i<GRP2DCANVAS_VECTORFONT_WIDTHCACHE_SLOTS; i++)
    {
      GRP2DCANVAS_VECTORFONT_WIDTHCACHE& slot = vectorfont_widthcache[i];
      if(!slot.valid) continue;
      if(slot.texthash != texthash || slot.faceshash != faceshash || slot.sizehash != sizehash) continue;
      outwidth = slot.width;
      return true;
    }
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         void GRP2DCANVAS::VectorFont_WidthCache_Store(...)
* @brief      Store GetWidthStack result in the next LRU slot.
* @ingroup    GRAPHIC
*
*---------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS::VectorFont_WidthCache_Store(XDWORD texthash, XDWORD faceshash, XDWORD sizehash, double width)
{
  GRP2DCANVAS_VECTORFONT_WIDTHCACHE& slot = vectorfont_widthcache[vectorfont_widthcache_cursor % GRP2DCANVAS_VECTORFONT_WIDTHCACHE_SLOTS];
  slot.texthash  = texthash;
  slot.faceshash = faceshash;
  slot.sizehash  = sizehash;
  slot.width     = width;
  slot.valid     = true;
  vectorfont_widthcache_cursor = (vectorfont_widthcache_cursor + 1) % GRP2DCANVAS_VECTORFONT_WIDTHCACHE_SLOTS;
}




/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         double GRP2DCANVAS::VectorFont_GetWidthStack(XCHAR** faces, XDWORD nfaces, XCHAR* string)
* @brief      Measure string width using a font-family stack (Phase 5)
* @note       Basic Latin / whitespace: probe stack front→back (default/Nunito first).
*             Other scripts: probe back→front (language/CJK face first). Same-face runs share
*             one Select + one GetWidth. Optional LRU avoids remasuring identical strings.
* @ingroup    GRAPHIC
*
* --------------------------------------------------------------------------------------------------------------------*/
double GRP2DCANVAS::VectorFont_GetWidthStack(XCHAR** faces, XDWORD nfaces, XCHAR* string)
{
  if(!string) return 0.0;
  if(!faces || !nfaces) return VectorFont_GetWidth(string);

  XDWORD texthash  = GRP2DCANVAS::GRP2DCanvas_HashXChars(string);
  XDWORD faceshash = GRP2DCANVAS::GRP2DCanvas_HashFaceStack(faces, nfaces);
  XDWORD sizehash  = (XDWORD)(vectorfont_config.GetHeight() * 64.0) ^ ((XDWORD)(vectorfont_config.GetWidth() * 64.0) << 1);
  double cached    = 0.0;
  if(VectorFont_WidthCache_Lookup(texthash, faceshash, sizehash, cached)) return cached;

  XSTRING previous;
  XSTRING* selected = VectorFont_GetSelected();
  if(selected && !selected->IsEmpty()) previous = selected->Get();

  XSTRING text;
  text = string;

  double width = 0.0;
  XDWORD n     = text.GetSize();
  XDWORD i     = 0;

  while(i < n)
    {
      XCHAR ch = text.Get()[i];
      int   face_i = GRP2DCANVAS::GRP2DCanvas_ResolveStackFace(this, faces, nfaces, ch);

      XDWORD j = i + 1;
      while(j < n)
        {
          if(GRP2DCANVAS::GRP2DCanvas_ResolveStackFace(this, faces, nfaces, text.Get()[j]) != face_i) break;
          j++;
        }

      if(face_i >= 0) VectorFont_Select(faces[(XDWORD)face_i]);
       else            VectorFont_Select(GRP2DCANVAS_VECTORFONT_DEFAULT);

      XSTRING run;
      run.Set(text.Get() + i, j - i);
      if(face_i >= 0 || VectorFont_HasChar((XDWORD)ch) ||
         (ch == _C(' ')) || (ch == _C('\t')) || (ch == _C('\n')) || (ch == _C('\r')))
        {
          width += VectorFont_GetWidth(run.Get());
        }

      i = j;
    }

  if(!previous.IsEmpty()) VectorFont_Select(previous.Get());
   else                    VectorFont_Select(GRP2DCANVAS_VECTORFONT_DEFAULT);

  VectorFont_WidthCache_Store(texthash, faceshash, sizehash, width);
  return width;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool GRP2DCANVAS::VectorFont_PrintStack(double x, double y, XCHAR** faces, XDWORD nfaces, XCHAR* string)
* @brief      Print string using a font-family stack (Phase 5)
* @note       Same probe order and same-face run grouping as GetWidthStack.
* @ingroup    GRAPHIC
*
* --------------------------------------------------------------------------------------------------------------------*/
bool GRP2DCANVAS::VectorFont_PrintStack(double x, double y, XCHAR** faces, XDWORD nfaces, XCHAR* string)
{
  if(!string) return false;
  if(!faces || !nfaces) return VectorFont_Print(x, y, string);

  XSTRING previous;
  XSTRING* selected = VectorFont_GetSelected();
  if(selected && !selected->IsEmpty()) previous = selected->Get();

  XSTRING text;
  text = string;

  double cursor = x;
  XDWORD n      = text.GetSize();
  XDWORD i      = 0;

  while(i < n)
    {
      XCHAR ch = text.Get()[i];
      int   face_i = GRP2DCANVAS::GRP2DCanvas_ResolveStackFace(this, faces, nfaces, ch);

      XDWORD j = i + 1;
      while(j < n)
        {
          if(GRP2DCANVAS::GRP2DCanvas_ResolveStackFace(this, faces, nfaces, text.Get()[j]) != face_i) break;
          j++;
        }

      if(face_i >= 0) VectorFont_Select(faces[(XDWORD)face_i]);
       else            VectorFont_Select(GRP2DCANVAS_VECTORFONT_DEFAULT);

      XSTRING run;
      run.Set(text.Get() + i, j - i);
      if(face_i >= 0 || VectorFont_HasChar((XDWORD)ch) ||
         (ch == _C(' ')) || (ch == _C('\t')) || (ch == _C('\n')) || (ch == _C('\r')))
        {
          double w = VectorFont_GetWidth(run.Get());
          VectorFont_Print(cursor, y, run.Get());
          cursor += w;
        }

      i = j;
    }

  if(!previous.IsEmpty()) VectorFont_Select(previous.Get());
   else                    VectorFont_Select(GRP2DCANVAS_VECTORFONT_DEFAULT);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         GRP2DCANVAS_VECTORFONT_CONFIG* GRP2DCANVAS::Vectorfont_GetConfig()
* @brief      Vectorfont get config
* @ingroup    GRAPHIC
* 
* @return     GRP2DCANVAS_VECTORFONT_CONFIG* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
GRP2DCANVAS_VECTORFONT_CONFIG* GRP2DCANVAS::Vectorfont_GetConfig()
{
  return &vectorfont_config;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XPATH* GRP2DCANVAS::VectorFont_GetPathFile()
* @brief      Vector font get path file
* @ingroup    GRAPHIC
* 
* @return     XPATH* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XPATH* GRP2DCANVAS::VectorFont_GetPathFile()
{
  return &vectorfont_pathfile;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRP2DCANVAS::VectorFont_CopyFrom(GRP2DCANVAS* canvas)
* @brief      Vector font copy from another canvas
* @ingroup    GRAPHIC
* 
* @param[in]  canvas : source canvas
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRP2DCANVAS::VectorFont_CopyFrom(GRP2DCANVAS* canvas)
{
  if(!canvas) return false;

  GRP2DCANVAS_VECTORFONT_CONFIG* sourceconfig = canvas->Vectorfont_GetConfig();
  GRP2DCANVAS_VECTORFONT_CONFIG* targetconfig = Vectorfont_GetConfig();

  if(sourceconfig && targetconfig)
    {
      double width  = 0.0;
      double height = 0.0;

      sourceconfig->GetSize(width, height);

      targetconfig->SetSize(width, height);
      targetconfig->SetColor(sourceconfig->GetColor());
      targetconfig->SetKerning(sourceconfig->IsKerning());
    }

  XPATH* sourcepathfile = canvas->VectorFont_GetPathFile();
  if(!sourcepathfile) return false;
  if(sourcepathfile->IsEmpty()) return false;

  return VectorFont_Load((*sourcepathfile));
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         double GRP2DCANVAS::VectorFont_GetWidth(XCHAR* string)
* @brief      Vector font get width
* @ingroup    GRAPHIC
* 
* @param[in]  string : String to use.
* 
* @return     double : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
double GRP2DCANVAS::VectorFont_GetWidth(XCHAR* string)
{
  return 0.0f;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         double GRP2DCANVAS::VectorFont_GetHeight(XCHAR* string)
* @brief      Vector font get height
* @ingroup    GRAPHIC
* 
* @param[in]  string : String to use.
* 
* @return     double : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
double GRP2DCANVAS::VectorFont_GetHeight(XCHAR* string)
{
  return 0.0f;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         double GRP2DCANVAS::VectorFont_GetHeight()
* @brief      Vector font get height
* @ingroup    GRAPHIC
* 
* @return     double : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
double GRP2DCANVAS::VectorFont_GetHeight()
{
  return 0.0f;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRP2DCANVAS::VectorFont_Print(double x, double y, XCHAR* outstring)
* @brief      Vector font print
* @ingroup    GRAPHIC
* 
* @param[in]  x : X coordinate.
* @param[in]  y : Y coordinate.
* @param[in]  outstring : Output outstring.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRP2DCANVAS::VectorFont_Print(double x, double y, XCHAR* outstring)
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRP2DCANVAS::VectorFont_Printf(double x, double y, XCHAR* mask, ...)
* @brief      Vector font printf
* @ingroup    GRAPHIC
* 
* @param[in]  x : X coordinate.
* @param[in]  y : Y coordinate.
* @param[in]  mask : Mask pointer to use.
* @param[in]  ... : Variable argument list.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRP2DCANVAS::VectorFont_Printf(double x, double y, XCHAR* mask, ...)
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRP2DCANVAS::CopyBufferRenderToScreen(GRPSCREEN* screen)
* @brief      Copy buffer render to screen
* @ingroup    GRAPHIC
* 
* @param[in]  screen : Screen object to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRP2DCANVAS::CopyBufferRenderToScreen(GRPSCREEN* screen)
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRP2DCANVAS::CopyBufferRenderToBufferScreen(XBYTE* buffer, XDWORD width, XDWORD height, bool isinverse)
* @brief      Copy buffer render to buffer screen
* @ingroup    GRAPHIC
* 
* @param[in]  buffer : Buffer to use.
* @param[in]  width : Width value.
* @param[in]  height : Height value.
* @param[in]  isinverse : Isinverse value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRP2DCANVAS::CopyBufferRenderToBufferScreen(XBYTE* buffer, XDWORD width, XDWORD height, bool isinverse)
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRP2DCANVAS::CopyBufferRenderFromViewport(GRPVIEWPORT* viewport)
* @brief      Copy buffer render from viewport
* @ingroup    GRAPHIC
* 
* @param[in]  viewport : Viewport pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRP2DCANVAS::CopyBufferRenderFromViewport(GRPVIEWPORT* viewport)
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRP2DCANVAS::ReleaseDrawFramerate()
* @brief      Release draw framerate
* @ingroup    GRAPHIC
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRP2DCANVAS::ReleaseDrawFramerate()
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool GRP2DCANVAS::DrawFramerate(GRPSCREEN* screen, double x, double y)
* @brief      Draw framerate
* @ingroup    GRAPHIC
* 
* @param[in]  screen : Screen object to use.
* @param[in]  x : X coordinate.
* @param[in]  y : Y coordinate.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool GRP2DCANVAS::DrawFramerate(GRPSCREEN* screen, double x, double y)
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         static XDWORD GRP2DCANVAS::GRP2DCanvas_HashXChars(XCHAR* s)
* @brief      djb2 hash for cache keys (GEN-wide typography helpers).
* @ingroup    GRAPHIC
*
*---------------------------------------------------------------------------------------------------------------------*/
XDWORD GRP2DCANVAS::GRP2DCanvas_HashXChars(XCHAR* s)
{
  XDWORD h = 5381;
  if(!s) return h;
  while(*s) { h = ((h << 5) + h) + (XDWORD)(*s); s++; }
  return h;
}

/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         static XDWORD GRP2DCANVAS::GRP2DCanvas_HashFaceStack(XCHAR** faces, XDWORD nfaces)
* @brief      Hash ordered face-name stack for GetWidthStack cache keys.
* @ingroup    GRAPHIC
*
*---------------------------------------------------------------------------------------------------------------------*/
XDWORD GRP2DCANVAS::GRP2DCanvas_HashFaceStack(XCHAR** faces, XDWORD nfaces)
{
  XDWORD h = 5381;
  if(!faces) return h;
  for(XDWORD i=0; i<nfaces; i++)
    {
      h = ((h << 5) + h) + (XDWORD)i;
      h ^= GRP2DCANVAS::GRP2DCanvas_HashXChars(faces[i]);
    }
  return h;
}

int GRP2DCANVAS::GRP2DCanvas_ResolveStackFace(GRP2DCANVAS* canvas, XCHAR** faces, XDWORD nfaces, XCHAR ch)
{
  if(!canvas || !faces || !nfaces) return -1;

  bool space = ((ch == _C(' ')) || (ch == _C('\t')) || (ch == _C('\n')) || (ch == _C('\r')));
  bool latin = space || ((ch >= 0x20) && (ch <= 0x7E));

  for(XDWORD step=0; step<nfaces; step++)
    {
      XDWORD f = latin ? step : (nfaces - 1 - step);
      XCHAR* face = faces[f];
      if(!face || !face[0]) continue;
      if(!canvas->VectorFont_Select(face)) continue;
      if(!space && !canvas->VectorFont_HasChar((XDWORD)ch)) continue;
      return (int)f;
    }

  return -1;
}
/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         static int GRP2DCANVAS::GRP2DCanvas_ResolveStackFace(...)
* @brief      Pick stack face for one codepoint (Latin front→back, other scripts back→front).
* @return     Face index, or -1 to use VECTORFONT_DEFAULT fallback.
* @ingroup    GRAPHIC
*
*---------------------------------------------------------------------------------------------------------------------*/

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void GRP2DCANVAS::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    GRAPHIC
* 
* --------------------------------------------------------------------------------------------------------------------*/
void GRP2DCANVAS::Clean()
{
  buffer        = NULL;
  buffersize    = 0;

  linewidth     = 1.0f;
  dashlength    = 1.0f;

  vectorfont_widthcache_cursor = 0;
  for(XDWORD i=0; i<GRP2DCANVAS_VECTORFONT_WIDTHCACHE_SLOTS; i++)
    {
      vectorfont_widthcache[i].texthash  = 0;
      vectorfont_widthcache[i].faceshash = 0;
      vectorfont_widthcache[i].sizehash  = 0;
      vectorfont_widthcache[i].width     = 0.0;
      vectorfont_widthcache[i].valid     = false;
    }
}










