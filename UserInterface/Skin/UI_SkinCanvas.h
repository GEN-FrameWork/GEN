/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       UI_SkinCanvas.h
* 
* @class      UI_SKINCANVAS
* @brief      User Interface Skin Canvas class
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

#pragma once

/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "XRect.h"
#include "XPath.h"

#include "GRP2DRebuildAreas.h"

#include "UI_Element.h"
#include "UI_Skin.h"



/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/


enum UI_SKINCANVAS_TYPE
{
  UI_SKINCANVAS_TYPE_UNKNOWN          =  0  ,
  UI_SKINCANVAS_TYPE_FLAT                   ,

};


#define UI_SKINCANVAS_NAME_UNKNOWN					NL("")
#define UI_SKINCANVAS_NAME_FLAT							NL("FLAT")

#define UI_SKINCANVAS_PRESELECT_MAXEDGE		4
#define UI_SKINCANVAS_EDIT_MAXEDGE				10	

/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class GRPSCREEN;
class GRPVIEWPORT;
class GRP2DCANVAS;
class GRP2DPATH;
class UI_LAYOUT;
class UI_ELEMENT_TEXT;
class UI_ELEMENT_TEXTBOX;
class UI_ELEMENT_FORM;
class UI_ELEMENT_ANIMATION;
class UI_ELEMENT_CONSOLE;
class UI_ELEMENT_CONSOLE_LINE;
class UI_ELEMENT_PROGRESSBAR;
class UI_PROPERTY_SCROLLEABLE;
struct GRP2DGRADIENTSTOP;

class UI_SKINCANVAS_REBUILDAREAS : public GRP2DREBUILDAREAS
{
	public:
																		  UI_SKINCANVAS_REBUILDAREAS							(GRPSCREEN* screen, int viewportindex = 0);
    virtual													 ~UI_SKINCANVAS_REBUILDAREAS							();

		bool															RebuildAllAreas													();    
		bool															RebuildAllAreas													(UI_LAYOUT* layout);
		bool															RebuildAllAreas													(UI_ELEMENT* element);

    bool                              CreateRebuildArea												(double x, double y, double width, double height, UI_ELEMENT* element);

    GRPBITMAP*												GetBitmap																(double x, double y, double width, double height);
    void															PutBitmapNoAlpha												(double x, double y, GRPBITMAP* bitmap);

    void                              SetTargetCanvas                         (GRP2DCANVAS* newcanvas);
    GRP2DCANVAS*                      GetTargetCanvas                         ();
  
		GRP2DREBUILDAREA*									GetRebuildAreaByElement									(UI_ELEMENT* element);					

	private:

		void															Clean																		();

		void															MarkOverlappingAreasDirty							(GRP2DREBUILDAREA* area, GRPBITMAP* bitmap, int excludeindex);
		void															MarkElementSubtreeDirty									(UI_ELEMENT* element);

		GRPSCREEN*												screen;
		int																viewportindex;
		GRP2DCANVAS*											canvas;
};


// Plain last-known-bounds record for one progress-bar widget's element_progressrect/element_animation, keyed
// by the progress-bar element itself -- see the ProgressBounds_Find/Remember/HasChanged declarations and the
// GHOST-FILL FIX comment in Draw_ProgressBar() (UI_SkinCanvas.cpp). Deliberately a plain struct rather than
// reusing GRP2DREBUILDAREA: there is no bitmap or restore/discard lifecycle here, just four numbers per
// sub-element to compare against on the next tick.
class UI_PROGRESSBAR_LASTBOUNDS
{
	public:
																			UI_PROGRESSBAR_LASTBOUNDS	() : element(NULL), rectx(0.0), recty(0.0), rectwidth(0.0), rectheight(0.0),
																	                                     animx(0.0), animy(0.0), animwidth(0.0), animheight(0.0) { }

		UI_ELEMENT*								element;
		double										rectx;
		double										recty;
		double										rectwidth;
		double										rectheight;
		double										animx;
		double										animy;
		double										animwidth;
		double										animheight;
};

class UI_SKINCANVAS : public UI_SKIN, public UI_SKINCANVAS_REBUILDAREAS
{
  public:
																		  UI_SKINCANVAS														(GRPSCREEN* screen, int viewportindex = 0);
    virtual													 ~UI_SKINCANVAS														();

		static void												GetScrollViewportSize										(UI_ELEMENT* element, double& width, double& height);
		// Scrollbar / scroll-policy box. Same as the element viewport, except PROPERTYLIST insets
		// the sticky header so only the variable rows scroll and the bar starts under the titles.
		static void												GetScrollContentBox											(UI_ELEMENT* element, double x_position, double y_position, double& box_left, double& box_top, double& box_right, double& box_bottom, double& viewport_w, double& viewport_h);

		GRPSCREEN*                        GetScreen																(); 
		GRP2DCANVAS*                      GetCanvas																();
    void                              SetCanvasOverride                       (GRP2DCANVAS* override_canvas);

		double														GetPaintDensity													() const;
		void															SetPaintDensity													(double density);
		
		bool															LoadFonts																();

		bool															GetFatherSize														(UI_ELEMENT* element, double& width, double& height);
		double														GetPositionWithoutDefine								(double position);
		bool															SetAroundFromSubElements								(UI_ELEMENT* element);
		bool															AddPositionSubElements									(UI_ELEMENT* element);
		bool															CalculePosition													(UI_ELEMENT* element, double fatherwidth, double fatherheight, bool adjustsizemargin = false);

    double														GetWidthString													(XCHAR* string, XDWORD sizefont = 12);  
    double														GetHeightString													(XCHAR* string, XDWORD sizefont = 12);  
				           
	  virtual bool                      CalculateBoundaryLine_Scroll						(UI_ELEMENT* element, bool adjustsizemargin = false);
	  virtual bool                      CalculateBoundaryLine_Text							(UI_ELEMENT* element, bool adjustsizemargin = false);
	  virtual bool                      CalculateBoundaryLine_TextBox						(UI_ELEMENT* element, bool adjustsizemargin = false);
	  virtual bool                      CalculateBoundaryLine_Console						(UI_ELEMENT* element, bool adjustsizemargin = false);
	  virtual bool                      CalculateBoundaryLine_PropertyList			(UI_ELEMENT* element, bool adjustsizemargin = false);
	  virtual bool                      CalculateBoundaryLine_Tree							(UI_ELEMENT* element, bool adjustsizemargin = false);
	  virtual bool                      CalculateBoundaryLine_Tooltip					(UI_ELEMENT* element, bool adjustsizemargin = false);
	  virtual bool                      CalculateBoundaryLine_Image   					(UI_ELEMENT* element, bool adjustsizemargin = false);
		virtual bool                      CalculateBoundaryLine_Animation					(UI_ELEMENT* element, bool adjustsizemargin = false);
		virtual bool                      CalculateBoundaryLine_Video							(UI_ELEMENT* element, bool adjustsizemargin = false);
		virtual bool                      CalculateBoundaryLine_Option						(UI_ELEMENT* element, bool adjustsizemargin = false);
		virtual bool                      CalculateBoundaryLine_MultiOption				(UI_ELEMENT* element, bool adjustsizemargin = false);
	  virtual bool                      CalculateBoundaryLine_Button						(UI_ELEMENT* element, bool adjustsizemargin = false);
		virtual bool                      CalculateBoundaryLine_CheckBox					(UI_ELEMENT* element, bool adjustsizemargin = false);
		virtual bool                      CalculateBoundaryLine_RadioButton				(UI_ELEMENT* element, bool adjustsizemargin = false);
		virtual bool                      CalculateBoundaryLine_RadioGroup				(UI_ELEMENT* element, bool adjustsizemargin = false);
		virtual bool                      CalculateBoundaryLine_EditText					(UI_ELEMENT* element, bool adjustsizemargin = false);	  
	  virtual bool                      CalculateBoundaryLine_Form							(UI_ELEMENT* element, bool adjustsizemargin = false);
		virtual bool                      CalculateBoundaryLine_Menu							(UI_ELEMENT* element, bool adjustsizemargin = false);
		virtual bool                      CalculateBoundaryLine_ListBox						(UI_ELEMENT* element, bool adjustsizemargin = false);
		virtual bool                      CalculateBoundaryLine_ProgressBar				(UI_ELEMENT* element, bool adjustsizemargin = false);
    virtual bool                      CalculateBoundaryLine_ProgressRadial		(UI_ELEMENT* element, bool adjustsizemargin = false);
		virtual bool                      CalculateBoundaryLine_ProgressImage			(UI_ELEMENT* element, bool adjustsizemargin = false);
		virtual bool                      CalculateBoundaryLine_StatisticsChart		(UI_ELEMENT* element, bool adjustsizemargin = false);

		void                               ReapplyProgressBarAllocationLayout			(UI_ELEMENT_PROGRESSBAR* element_progressbar, bool adjustsizemargin = false);

		virtual bool                      SetElementPosition											(UI_ELEMENT* element, double x_position, double y_position);

		virtual bool                      RestoreOnHide														(UI_ELEMENT* element);

		void                               RestoreCompositionCaches								();
		void                               RestoreRebuildAreas										();
		void                               InvalidateCompositionCaches							();

		XDWORD                             CompositionCacheCount									();

		// Erase alpha-blended glyph ink for a text element BEFORE its string/language changes
		// (restore TextBackdrop + paintable father FormBackdrop). Used by chrome title language switch.
		bool                               PrepareTextContentChange								(UI_ELEMENT* element);

		// Drop TextBackdrop without restoring (caller already painted an opaque wash under the glyphs).
		// Used when a list row selection color changes so Draw_Text re-captures the new wash instead of
		// punching a stale white caption box into the gray selection bar.
		bool                               DiscardTextBackdrop										(UI_ELEMENT* element);

		// Same for AnimBackdrop: selection wash change must not restore a stale white icon plate into gray.
		bool                               DiscardAnimBackdrop										(UI_ELEMENT* element);

		// Same for OptionBackdrop: overlay icons on a live console must not PutBitmapNoAlpha a stale
		// capture that still holds a previous overlay-scrollbar thumb fragment.
		bool                               DiscardOptionBackdrop									(UI_ELEMENT* element);

		// Drop FormBackdrop without restoring. Used after modal dismiss + Layout_PutBackground so a
		// later invisible-path RestoreOnHide cannot stamp the stale plate over freshly painted content.
		bool                               DiscardFormBackdrop										(UI_ELEMENT* element);

		// After shared-slot MultiOption peels / hidden-twin RestoreOnHide, compact under-icon legend
		// forms (height<=28) can keep a gray plate until the next tick. Call once at end of layout
		// Update (and again after chrome) to page-fill + redraw those legends in the same frame.
		bool                               CompactLegendsNeedRepair								() const { return compact_legends_need_repair; }
		void                               CompactLegendsMarkNeedRepair					()       { compact_legends_need_repair = true; }
		bool                               RepaintCompactLegendForms							(UI_LAYOUT* layout);

		// Language-change leaf erase: drop intersecting rebuild areas (no restore) then blit layout
		// background into the element AABB. Avoids global RestoreRebuildAreas (chrome-suppressed menus).
		bool                               EraseElementRebuildArea								(UI_ELEMENT* element);
		bool                               EraseElementWithLayoutBackground				(UI_ELEMENT* element);

	  virtual bool                      Draw_Scroll															(UI_ELEMENT* element);
	  virtual bool                      Draw_Text																(UI_ELEMENT* element);
		virtual bool											Draw_TextBox														(UI_ELEMENT* element);
		virtual bool											Draw_Console														(UI_ELEMENT* element);
		virtual bool											Draw_PropertyList												(UI_ELEMENT* element);
		virtual bool											Draw_Tree																(UI_ELEMENT* element);
		virtual bool											Draw_Tooltip														(UI_ELEMENT* element);
	  virtual bool                      Draw_Image  														(UI_ELEMENT* element);
		virtual bool                      Draw_Animation													(UI_ELEMENT* element);
		virtual bool                      Draw_Video															(UI_ELEMENT* element);
		virtual bool                      Draw_Option															(UI_ELEMENT* element);
		virtual bool                      Draw_MultiOption												(UI_ELEMENT* element);
	  virtual bool                      Draw_Button															(UI_ELEMENT* element);
		virtual bool											Draw_CheckBox														(UI_ELEMENT* element);
		virtual bool											Draw_RadioButton												(UI_ELEMENT* element);
		virtual bool											Draw_RadioGroup													(UI_ELEMENT* element);
		virtual bool											Draw_EditText														(UI_ELEMENT* element);		
	  virtual bool                      Draw_Form																(UI_ELEMENT* element);
		virtual bool											Draw_Menu																(UI_ELEMENT* element);
		virtual bool											Draw_ListBox														(UI_ELEMENT* element);
		virtual bool											Draw_ProgressBar												(UI_ELEMENT* element);
    virtual bool                      Draw_ProgressRadial											(UI_ELEMENT* element);
    virtual bool                      Draw_ProgressImage											(UI_ELEMENT* element);
    virtual bool                      Draw_StatisticsChart										(UI_ELEMENT* element);

  protected: 

		bool															GetFontSize															(XCHAR* text, XDWORD& width, XDWORD& height);
		bool															SetFontSize															(XDWORD size);

		bool															DrawBackgroundColor											(UI_ELEMENT* element, GRP2DCANVAS* canvas, double x_position, double y_position);

		static void												AppendRoundRectPathPerCorner						(GRP2DPATH& path, double minx, double miny, double maxx, double maxy, double rTL, double rTR, double rBR, double rBL);
		static void												DrawElementBoxShadow										(GRP2DCANVAS* canvas, UI_ELEMENT* element, double x_position, double y_position);

		bool															PreDrawFunction													(UI_ELEMENT* element, GRP2DCANVAS* canvas, XRECT& clip_rect, double& x_position, double& y_position, XDWORD edge = 5);
		bool															PostDrawFunction												(UI_ELEMENT* element, GRP2DCANVAS* canvas, XRECT& clip_rect, double x_position, double y_position);

		bool															DrawScrollBars													(UI_ELEMENT* element, UI_PROPERTY_SCROLLEABLE* scrolleable, GRP2DCANVAS* canvas, double x_position, double y_position);
		bool															ResolveScrollPolicy											(UI_ELEMENT* element, UI_PROPERTY_SCROLLEABLE* scrolleable);
			
		double														TextBox_SizeLine												(UI_ELEMENT_TEXTBOX* element_textbox, GRP2DCANVAS* canvas, double x_position, double y_position, int nline, XSTRING& characterstr, XDWORD index_char, XVECTOR<UI_SKIN_TEXTBOX_PART*>& parts);
		bool															TextBox_GenerateLines										(UI_ELEMENT_TEXTBOX* element, GRP2DCANVAS* canvas, double x_position, double y_position, XVECTOR<UI_SKIN_TEXTBOX_PART*>& parts); 

		#ifdef USERINTERFACE_DEBUG
		bool															Debug_Draw															(UI_ELEMENT* element, double x_position, double y_position);	
		#endif

		XDWORD														fontsize;
    GRPSCREEN*												screen;
	  int																viewportindex;
		XPATH															fontpathfile;
    GRP2DCANVAS*                      canvas_override;
		double														paint_density;

	private:

    static void UI_SkinCanvas_ProgressRadial_AppendArc(GRP2DPATH& path, double cx, double cy, double r, double startdeg, double spandeg, bool& firstpoint);
    static void DrawScrollPill(GRP2DCANVAS* canvas, double a, double b, double c, double d, double formradius);
    static void UI_SkinCanvas_ProgressBar_DrawRect(GRP2DCANVAS* canvas, double x1, double y1, double x2, double y2, double radius);
    static void UI_SkinCanvas_AppendRoundRectPath(GRP2DPATH& path, double minx, double miny, double maxx, double maxy, double r);
    static bool UI_SkinCanvas_RoundedRectInside(int px, int py, int w, int h, double rTL, double rTR, double rBR, double rBL);
    static void UI_SkinCanvas_PunchRoundRectCornerTips(GRP2DCANVAS* canvas, GRP2DREBUILDAREA* backdrop, double minx, double miny, double maxx, double maxy, double rTL, double rTR, double rBR, double rBL, const GRP2DCOLOR_RGBA8* parent_override);
    static bool UI_SkinCanvas_DrawFramedPanelBackground(GRP2DCANVAS* canvas, GRPSCREEN* screen, UI_ELEMENT* element, double x_position, double y_position, double box_w, double box_h);
    static bool UI_SkinCanvas_DrawFramedLeafBackground(GRP2DCANVAS* canvas, UI_ELEMENT* element, double x_position, double y_position, double box_w, double box_h);
    static GRPBITMAP* UI_SkinCanvas_BuildSoftShadowBitmap(int shape_w, int shape_h, double rTL, double rTR, double rBR, double rBL, UI_COLOR* shadow_color, int blur_radius);
    static void UI_SkinCanvas_CompositeSoftShadowBitmap(GRP2DCANVAS* canvas, GRPBITMAP* bitmap, double minx, double miny, int blur_radius);
    static bool UI_SkinCanvas_DrawSoftShadow_Impl(GRP2DCANVAS* canvas, double minx, double miny, double maxx, double maxy, double rTL, double rTR, double rBR, double rBL, UI_COLOR* shadow_color, int blur_radius);
    static bool UI_SkinCanvas_DrawSoftShadow(GRP2DCANVAS* canvas, double minx, double miny, double maxx, double maxy, double rTL, double rTR, double rBR, double rBL, UI_COLOR* shadow_color, int blur_radius);
    static bool UI_SkinCanvas_DrawSoftRingGlow(GRP2DCANVAS* canvas, double cx, double cy, double outer_r, double inner_r, UI_COLOR* shadow_color, int blur_radius);
    static bool UI_SkinCanvas_DrawSoftShadow_FormCached(GRP2DCANVAS* canvas, UI_ELEMENT_FORM* element_form, double minx, double miny, double maxx, double maxy, double rTL, double rTR, double rBR, double rBL, UI_COLOR* shadow_color, int blur_radius);
    static void UI_SkinCanvas_MarkSubtreeDirty(UI_ELEMENT* element);
    static void UI_SkinCanvas_FillRectOpaque(GRP2DCANVAS* canvas, double x, double y, double w, double h, XBYTE r, XBYTE g, XBYTE b);
    static bool UI_SkinCanvas_IsBackdropPoisonPixel(GRP2DCOLOR* px);
    static bool UI_SkinCanvas_BitmapHasBackdropPoison(GRPBITMAP* bmp);
    static void UI_SkinCanvas_FillBitmapOpaque(GRPBITMAP* bmp, XBYTE r, XBYTE g, XBYTE b);
    static bool UI_SkinCanvas_ResolvePageRGB(UI_LAYOUT* prefer, XBYTE& r, XBYTE& g, XBYTE& b);
    static void UI_SkinCanvas_DirtyOverlappingLayoutSiblings(UI_ELEMENT* element, double x, double y, double w, double h);
    static void UI_SkinCanvas_RestoreBackdropIntersection(UI_SKINCANVAS* skin, GRP2DREBUILDAREA* entry, double clip_l, double clip_t, double clip_r, double clip_b);
    static void UI_SkinCanvas_ProgressBar_DrawGradientRect(GRP2DCANVAS* canvas, double x1, double y1, double x2, double y2, double radius, GRP2DGRADIENTSTOP* stops, double gx1, double gy1, double gx2, double gy2);
    static double UI_SKINCANVAS_ResolveMaxSize(UI_ELEMENT* element, double fathersize);
    static double UI_SKINCANVAS_GetWidthStacked(UI_SKIN* skin, GRP2DCANVAS* canvas, XCHAR* string, XCHAR* primaryface = NULL);
    static bool UI_SKINCANVAS_PrintStacked(UI_SKIN* skin, GRP2DCANVAS* canvas, double x, double y, XCHAR* string, XCHAR* primaryface = NULL);
    static void UI_SKINCANVAS_WarnUnknownFaceOnce(XCHAR* facename, XCHAR* elementname);
    static void UI_SKINCANVAS_SelectResolvedFace(UI_SKIN* skin, GRP2DCANVAS* canvas, XCHAR* explicitface, XSTRING* masktext, XCHAR* elementname, XSTRING& previous);
    static void UI_SKINCANVAS_SelectTextFace(UI_SKIN* skin, GRP2DCANVAS* canvas, UI_ELEMENT_TEXT* element_text, XSTRING& previous);
    static XDWORD UI_SKINCANVAS_BuildTextFaceStack(UI_SKIN* skin, UI_ELEMENT_TEXT* element_text, XCHAR** outfaces, XDWORD maxfaces, XSTRING& langstorage, XCHAR* primaryface = NULL);
    static void UI_SKINCANVAS_SelectTextBoxFace(UI_SKIN* skin, GRP2DCANVAS* canvas, UI_ELEMENT_TEXTBOX* element_textbox, XSTRING& previous);
    static void UI_SKINCANVAS_RestoreTextFace(GRP2DCANVAS* canvas, XSTRING& previous);
    static void UI_SkinCanvas_GlueRadioButtonImages(UI_ELEMENT_ANIMATION* animation);
    static void UI_SkinCanvas_SyncChildBoundaryFromAbs(UI_ELEMENT* father, UI_ELEMENT* child);
    static void UI_SkinCanvas_SyncRadioFlexChildOffsets(UI_ELEMENT* radio);
    static void UI_SkinCanvas_OpticalNudgeRadioGlyphToText(UI_ELEMENT* radio);
    static void UI_SkinCanvas_ApplyRadioFlexChildAbs(UI_SKINCANVAS* skin, UI_ELEMENT* radio);
    static void UI_SkinCanvas_AlignRadioButtonGlyphAndText(UI_SKINCANVAS* skin, UI_ELEMENT* element, bool adjustsizemargin, bool write_boundary);
    static void UI_SkinCanvas_DistributeRadioGroupPeers(UI_SKINCANVAS* skin, UI_ELEMENT* group);
    static void UI_SkinCanvas_ShiftSubElementsPosition(UI_ELEMENT* element, double dx, double dy);
    static void UI_SkinCanvas_ProgressImage_Layout(int allocation, double imgw, double imgh, double textw, double texth, double gap, double& bw, double& bh, double& ox, double& oy, double& tx, double& ty);
    static void UI_SkinCanvas_ConsolePalette(XBYTE colorindex, int& r, int& g, int& b, int& a, bool light_panel);
    static XDWORD UI_SkinCanvas_ConsoleWrapEnd(UI_SKIN* skin, GRP2DCANVAS* canvas, XCHAR* text, XDWORD start, XDWORD n, double max_text_w, XCHAR* primaryface = NULL);
    static XDWORD UI_SkinCanvas_ConsoleMeasureRows(UI_SKIN* skin, GRP2DCANVAS* canvas, UI_ELEMENT_CONSOLE_LINE* line, bool wordwrap, double max_text_w, XCHAR* primaryface = NULL);
    static double UI_SkinCanvas_ConsoleRowBefore(UI_SKIN* skin, GRP2DCANVAS* canvas, UI_ELEMENT_CONSOLE* console, XDWORD index, bool wordwrap, double max_text_w, XCHAR* face);
    static XDWORD& UI_SkinCanvas_OverlaySeen(UI_ELEMENT* element);
    static void UI_SkinCanvas_DirtyConsoleOverlays(UI_ELEMENT* console);
    static void UI_SkinCanvas_PropertyListClip(GRP2DCANVAS* canvas, XRECT& parent, double left, double top, double right, double bottom);
    static void UI_SkinCanvas_TreeRect(GRP2DCANVAS* canvas, double x1, double y1, double x2, double y2);
    static void UI_SkinCanvas_TreeDotsV(GRP2DCANVAS* canvas, double x, double y1, double y2);
    static void UI_SkinCanvas_TreeDotsH(GRP2DCANVAS* canvas, double y, double x1, double x2);
    static void UI_SkinCanvas_ContentExtent(UI_ELEMENT* element, bool vx, bool vy, double margin, double& minx, double& maxx, double& miny, double& maxy);
    static void UI_SkinCanvas_TextObstacle(double x, double ltop, double lbot, const double* ol, const double* orr, const double* ot, const double* ob, int n, double& jumpx, double& aheadleft, double& aheadright);

		void															Clean																		();		

		GRP2DREBUILDAREA*								ProgressBackdrop_Find										(UI_ELEMENT* element);
		bool													ProgressBackdrop_Capture								(UI_ELEMENT* element, double x, double y, double width, double height);

		XVECTOR<GRP2DREBUILDAREA*>				progressbackdrops;

		UI_PROGRESSBAR_LASTBOUNDS*				ProgressBounds_Find											(UI_ELEMENT* element);
		void													ProgressBounds_Remember								(UI_ELEMENT* element, double rectx, double recty, double rectwidth, double rectheight, double animx, double animy, double animwidth, double animheight);
		bool													ProgressBounds_HasChanged							(UI_ELEMENT* element, double rectx, double recty, double rectwidth, double rectheight, double animx, double animy, double animwidth, double animheight);

		XVECTOR<UI_PROGRESSBAR_LASTBOUNDS*>	progressbarlastbounds;

		GRP2DREBUILDAREA*								FormBackdrop_Find												(UI_ELEMENT* element);
		bool													FormBackdrop_Capture										(UI_ELEMENT* element, double x, double y, double width, double height);

		bool													FormBackdrop_MatchesArea								(GRP2DREBUILDAREA* formbackdrop, double x, double y, double width, double height);
		bool													FormBackdrop_Delete										(UI_ELEMENT* element);

		GRP2DREBUILDAREA*								FormBackdrop_FindOverlapping						(double x, double y, double width, double height);

		XVECTOR<GRP2DREBUILDAREA*>				formbackdrops;

		XVECTOR<UI_ELEMENT*>					formhiddentracked;

		GRP2DREBUILDAREA*								RadialBackdrop_Find											(UI_ELEMENT* element);
		bool													RadialBackdrop_Capture									(UI_ELEMENT* element, double x, double y, double width, double height);

		XVECTOR<GRP2DREBUILDAREA*>				radialbackdrops;

		GRP2DREBUILDAREA*								TextBackdrop_Find											(UI_ELEMENT* element);
		bool													TextBackdrop_MatchesArea								(GRP2DREBUILDAREA* textbackdrop, GRP2DREBUILDAREA* ownarea);
		bool													TextBackdrop_Delete										(UI_ELEMENT* element);
		bool													TextBackdrop_Capture										(UI_ELEMENT* element, double x, double y, double width, double height);

		bool													TextBackdrop_InvalidateOverlapping					(double x, double y, double width, double height, UI_ELEMENT* source = NULL);

		XVECTOR<GRP2DREBUILDAREA*>				textbackdrops;

		// Static/section icons (type=animation) alpha-blend like text; orphan rebuild discard without a
		// persistent backdrop stacks PutBitmapAlpha and darkens (UI_Options ic_list / GALLERYS header).
		GRP2DREBUILDAREA*								AnimBackdrop_Find											(UI_ELEMENT* element);
		bool													AnimBackdrop_MatchesArea								(GRP2DREBUILDAREA* animbackdrop, GRP2DREBUILDAREA* ownarea);
		bool													AnimBackdrop_Delete										(UI_ELEMENT* element);
		bool													AnimBackdrop_Capture										(UI_ELEMENT* element, double x, double y, double width, double height);
		bool													AnimBackdrop_InvalidateOverlapping					(double x, double y, double width, double height, UI_ELEMENT* source = NULL);

		XVECTOR<GRP2DREBUILDAREA*>				animbackdrops;

		GRP2DREBUILDAREA*								OptionBackdrop_Find											(UI_ELEMENT* element);
		bool													OptionBackdrop_Delete										(UI_ELEMENT* element);
		bool													OptionBackdrop_Capture									(UI_ELEMENT* element, double x, double y, double width, double height);
		bool													OptionBackdrop_InvalidateOverlapping					(double x, double y, double width, double height, bool force = false);
		GRP2DREBUILDAREA*								OptionBackdrop_FindOverlapping							(double x, double y, double width, double height);

		XVECTOR<GRP2DREBUILDAREA*>				optionbackdrops;

		// Set when a MultiOption face peel or hidden shared-slot twin may have contaminated
		// under-icon legend strips; cleared by RepaintCompactLegendForms().
		bool													compact_legends_need_repair;
};




/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/




