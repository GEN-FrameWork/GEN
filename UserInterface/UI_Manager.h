/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       UI_Manager.h
* 
* @class      UI_MANAGER
* @brief      User Interface Manager class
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

#include "XVector.h"
#include "XPath.h"
#include "XObserver.h"
#include "XSubject.h"
#include "XFileXML.h"
#include "XString.h"
#include "XFileZIP.h"

#include "GRPProperties.h"

#include "UI_XEvent.h"
#include "UI_Element.h"
#include "UI_Skin.h"
#include "UI_Layout.h"
#include "UI_Length.h"



/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#define UI_MANAGER_LAYOUT_NOTFOUND          -1
#define UI_MANAGER_LAYOUT_COMMON            NL("COMMON")
#define UI_MANAGER_LAYOUT_TEXT_INI          NL("#[")
#define UI_MANAGER_LAYOUT_TEXT_END          NL("]")
#define UI_MANAGER_LAYOUT_TEXT_TRANSLATE    NL("TRANSLATE_")
/** XML attr on text carriers: translate="false" keeps body literal (default/absent = true). */
#define UI_MANAGER_LAYOUT_ATTR_TRANSLATE    NL("translate")

// EditText hardware key-repeat (Windows-like): first fire immediate, then after delay, then interval.
#define UI_MANAGER_EDITTEXT_REPEAT_DELAY_MS     400
#define UI_MANAGER_EDITTEXT_REPEAT_INTERVAL_MS   40
#define UI_MANAGER_EDITTEXT_MULTICLICK_MS       450
#define UI_MANAGER_EDITTEXT_MULTICLICK_SLOP_PX   6
#define UI_MANAGER_EDITTEXT_AUTOSCROLL_PX       10.0

enum UI_MANAGER_EDITTEXT_SEL_GRANULARITY
{
  UI_MANAGER_EDITTEXT_SEL_GRANULARITY_CHAR = 0 ,
  UI_MANAGER_EDITTEXT_SEL_GRANULARITY_WORD     ,
  UI_MANAGER_EDITTEXT_SEL_GRANULARITY_ALL

};

/*---- CLASS ---------------------------------------------------------------------------------------------------------*/

class GRPSCREEN;
class GRPCONTEXT;
class GRP2DCANVAS;
class GRPBITMAP;
class INPCURSORMOTION;
class INPBUTTON;
class XTIMER;
class XSTRING;
class UI_ANIMATION;
class UI_ELEMENT_TEXT;
class UI_ELEMENT_FORM;
class UI_VIRTUALKEYBOARD;
class UI_ELEMENT_EDITTEXT;
class UI_STYLE;
class UI_STYLESHEET;
class UI_COMPUTEDSTYLE;
class UI_SKINCANVAS;
class UI_PROPERTY_SCROLLEABLE;

class UI_MANAGER : public XOBSERVER, public XSUBJECT
{
  public:

    static bool                     GetIsInstanced                            ();
    static UI_MANAGER&              GetInstance                               ();
    static bool                     DelInstance                               ();

    bool                            Load                                      (XPATH& pathfile, GRPSCREEN* screen, int viewportindex = 0);
    bool                            LoadLayout                                (XPATH& pathfile, GRPSCREEN* screen, int viewportindex = 0);
  
    bool                            IsZippedFile                              (); 
    XPATH*                          GetUnzipPathFile                          (); 
    XFILEUNZIP*                     GetUnzipFile                              ();
    bool                            DeleteTemporalUnZipFile                   (XPATH& pathfile);
    bool                            CloseUnZipFile                            ();
    
    bool                            Layouts_Add                               (UI_LAYOUT* layout);
    XVECTOR<UI_LAYOUT*>*            Layouts_GetAll                            ();
    UI_LAYOUT*                      Layouts_Get                               (int index);
    UI_LAYOUT*                      Layouts_Get                               (XCHAR* name);
    UI_LAYOUT*                      Layouts_Get                               (XSTRING& tname);
    bool                            Layouts_DeleteAll                         ();     
    UI_LAYOUT*                      Layouts_GetCommonLayout                   ();
           
    bool                            Layout_PutBackground                      (XCHAR* layoutname);    
    bool                            Layout_PutBackgroundColor                 (XCHAR* layoutname);    
    bool                            Layout_PutBackgroundImage                 (XCHAR* layoutname);    
    bool                            Layout_PutBackgroundSeamlessPattern       (XCHAR* layoutname);    

    bool                            Layout_PutBackground                      (bool scale = false);    
    bool                            Layout_PutBackgroundColor                 ();    
    bool                            Layout_PutBackgroundImage                 (bool scale = false);    
    bool                            Layout_PutBackgroundSeamlessPattern       ();

    void                            InvalidateCompositionCachesForScreen     (GRPSCREEN* screen);
    void                            Elements_SetToRedrawForScreen             (GRPSCREEN* screen, bool exclude_chrome = false);

    #ifdef GRP_SCREEN_CUSTOMCHROMES_ACTIVE
    // Present-path focus frame. visible_w/h = pixels actually shown (0 = derive).
    // origin_x/y = AGG bottom-left of that visible rect inside the (possibly larger) canvas —
    // required when Windows 1:1 top-left present crops the bottom-right of a larger buffer.
    bool                            PaintCFGChromesFocusFrame                 (GRPSCREEN* screen, XDWORD visible_w = 0, XDWORD visible_h = 0, XDWORD origin_x = 0, XDWORD origin_y = 0);
    #endif

    bool                            Update                                    (UI_LAYOUT* layout);
    bool                            Update                                    (XCHAR* layoutname);
    bool                            Update                                    ();
        
    UI_ELEMENT*                     Element_Get                               (XCHAR* layoutname, XCHAR* name, UI_ELEMENT_TYPE type = UI_ELEMENT_TYPE_UNKNOWN);  
    UI_ELEMENT*                     Element_Get                               (XCHAR* layoutname, XSTRING& name, UI_ELEMENT_TYPE type = UI_ELEMENT_TYPE_UNKNOWN);       
    UI_ELEMENT*                     Element_Get                               (XCHAR* name, UI_ELEMENT_TYPE type);
    UI_ELEMENT*                     Element_Get                               (XSTRING& name, UI_ELEMENT_TYPE type);

    UI_LAYOUT*                      Element_GetLayout                         (UI_ELEMENT* element);
    UI_LAYOUT*                      Element_GetLayout                         (XCHAR* name, UI_ELEMENT_TYPE type = UI_ELEMENT_TYPE_UNKNOWN);    
    UI_LAYOUT*                      Element_GetLayout                         (XSTRING& name, UI_ELEMENT_TYPE type = UI_ELEMENT_TYPE_UNKNOWN);    

    bool                            Element_PutToLastPositionLayout           (UI_ELEMENT* element);      
    bool                            Element_PutToLastPositionLayout           (XCHAR* name, UI_ELEMENT_TYPE type = UI_ELEMENT_TYPE_UNKNOWN);      
    bool                            Element_PutToLastPositionLayout           (XSTRING& name, UI_ELEMENT_TYPE type = UI_ELEMENT_TYPE_UNKNOWN);    
    
    bool                            Element_SetModal                          (UI_ELEMENT* element_modal);
    UI_ELEMENT*                     Element_GetModal                          ();
    // True while a visible modal is active (Element_SetModal). Pointer hover/click must stay inside it.
    bool                            Element_IsModalActive                     ();
    // True if element is the active modal or a compose descendant (apps: gate custom hit-tests e.g. Tree_UpdateInput).
    bool                            Element_IsInActiveModal                   (UI_ELEMENT* element);
    // True when a visible modal is up AND element is outside that modal — block selection/scrollbar, not redraws.
    bool                            Element_ModalBlocksInteraction            (UI_ELEMENT* element);
    bool                            Element_DrawModalOnTop                    ();
    void                            ModalLayer_Invalidate                     ();
    // Expand the remembered modal paint AABB with a combo-dropdown rect (left, top, w, h).
    // OpenMenu/CloseMenu call this so shrink restore still works when ModalLayer_Rect cannot
    // see the popup (programmatic menus may sit outside the form VisibleRect bookkeeping).
    bool                            ModalLayer_UnionRect                      (double rx, double ry, double rw, double rh);
    // Sticky combo-popup AABB while the dropdown is open (merged into DrawModalOnTop's "new" rect).
    // Live underlay: content repaints under the overhang each frame; DrawModalOnTop re-captures
    // that rect before painting the menu; dismiss PutBitmap's the last fresh capture once.
    // Works with or without Element_GetModal(): pass live canvas from the combo's layout when
    // there is no modal (UI_CameraMonitor root combos). Optional live=NULL falls back to the modal skin.
    void                            ModalLayer_SetComboMenuRect               (double rx, double ry, double rw, double rh, GRP2DCANVAS* live = NULL);
    void                            ModalLayer_ClearComboMenuRect             ();
    // True after CloseMenu until DrawModalOnTop / ComboMenu_FlushClearPending consumes the clear.
    bool                            ModalLayer_IsComboMenuClearPending        ();
    // Non-modal dismiss: PutBitmap underlay + dirty/Update content under the last popup rect now
    // (DrawModalOnTop will not run without a modal). Safe no-op if nothing pending.
    bool                            ComboMenu_FlushClearPending               (GRP2DCANVAS* live);
    bool                            ModalLayer_IsLayoutDrawDeferred           (UI_ELEMENT* element);
    bool                            ModalLayer_IsCompositing                  ();
    bool                            ModalLayer_IsRebuildProtected             (UI_ELEMENT* element);
    bool                            ModalLayer_SuppressesContentDraw          (UI_ELEMENT* element);  // always false; modal paints last
    bool                            ChromeCaption_SuppressesContentDraw       (UI_ELEMENT* element);
    bool                            Overlay_SuppressesContentDraw             (UI_ELEMENT* element);
    void                            Overlay_ClearSuppressedContentDirt        ();

    void                            PropagateRebuildOverlapDirtAcrossSharedCanvases();

    bool                            Elements_SetToRedraw                      ();
    bool                            Elements_SetToRedraw                      (UI_ELEMENT* element, bool recursive = true);

    bool                            Elements_RebuildDrawAreas                 ();
    bool                            Elements_RebuildDrawAreas                 (UI_LAYOUT* layout); 
    bool                            Elements_RebuildDrawAreas                 (UI_LAYOUT* layout, UI_ELEMENT* element);
    bool                            Elements_RebuildDrawAreas                 (XCHAR* layoutname); 
    bool                            Elements_RebuildDrawAreas                 (XCHAR* layoutname, UI_ELEMENT* element);
    
    int                             GetOutputTextChangeID                     (XSTRING* text, int start, XSTRING& value);
    UI_ANIMATION*                   GetOrAddAnimationCache                    (UI_SKIN_DRAWMODE drawmode, GRPPROPERTYMODE grppropertymode, XCHAR* name, XCHAR* resource, GRP2DCANVAS* referencecanvas = NULL, double width = 0.0, double height = 0.0);
    
    bool                            SetLevelAuto                              (UI_ELEMENT* element, UI_ELEMENT* father, XDWORD addlevel = 0);

    bool                            SetPreselectElement                       (UI_ELEMENT* element = NULL);
    UI_ELEMENT*                     GetPreselectElement                       ();
    bool                            ResetPreselect                            ();
    bool                            ForgetPreselectIfUnder                    (UI_ELEMENT* root);
      
    bool                            SendEvent                                 (int event, ...);
    bool                            ChangeAutomaticTextElementValue           (UI_ELEMENT* element, XSTRING* maskvalue, XSTRING* maskresolved);
    bool                            ChangeTextElementValue                    (UI_ELEMENT* element, XSTRING* text, XSTRING& value);
    
    bool                            ChangeTextElementValue                    (UI_LAYOUT* layout);
    bool                            ChangeTextElementValue                    (UI_LAYOUT* layout, UI_ELEMENT* element);

    bool                            SubscribeInputEvents                      (bool active);    
    bool                            SubscribeOutputEvents                     (bool active, XOBSERVER* observer, XSUBJECT* subject); 

    bool                            CreaterVirtualKeyboard                    (UI_LAYOUT* layout, GRPSCREEN* screen);
    bool                            DeleteVirtualKeyboard                     ();

    bool                            UIScale_PrepareLayout                     (UI_LAYOUT* layout);

    bool                            Layouts_SetUIScale                        (UI_LAYOUT* layout, double scale);

    bool                            Layouts_ApplyFitUIScale                   (UI_LAYOUT* layout);

    bool                            Layouts_ReresolveStyleLengths             (UI_LAYOUT* layout);

    bool                            Layouts_SetDesignSize                     (UI_LAYOUT* layout, XDWORD width, XDWORD height);

    bool                            Layouts_ApplyTranslations                 ();
    bool                            Layouts_ApplyTranslations                 (UI_LAYOUT* layout);

    // Phase 3 / callers outside UI_MANAGER: true when mask is only #[TRANSLATE_N] (no live placeholders).
    bool                            MaskText_IsTranslateOnly                  (XSTRING* masktext);

    // Overlay scrollbar thumb drag. Call each input tick with the pointer in screen px and the
    // mouse/touch pressed state. Returns true while the pointer is captured by a scrollbar
    // (press on track/thumb, drag, or the release that ends a drag) so the app can skip
    // element selection / content swipe / other drags for that gesture.
    bool                            ScrollBar_OnPointer                       (int screen_x, int screen_y, bool pressed);
    bool                            ScrollBar_IsDragging                      ();
    UI_ELEMENT*                     ScrollBar_GetDragElement                  ();

    // EditText caret/selection drag. Same contract as ScrollBar_OnPointer: call each input tick
    // with framebuffer (top-down) pointer coords. Returns true while an EditText owns the gesture.
    bool                            EditText_OnPointer                        (int screen_x, int screen_y, bool pressed);

    // Hardware EditText focus (when no virtual keyboard is active).
    bool                            EditText_HasFocus                         ();
    UI_ELEMENT*                     EditText_GetFocus                         ();
    bool                            EditText_ClearFocus                       (bool sanitize = true);

  private:
                                    UI_MANAGER                                ();
                                    UI_MANAGER                                (UI_MANAGER const&);
    virtual                        ~UI_MANAGER                                ();

    void                            operator =                                (UI_MANAGER const&);

    bool                            MaskText_HasTranslate                     (XSTRING* masktext);
    bool                            ResolveTranslateMasks                     (XSTRING* masktext, XSTRING& resolved);
    bool                            ExpandNestedLiveMasks                     (UI_ELEMENT* element, XSTRING& text);
    bool                            ApplyTranslateMasksToElement              (UI_LAYOUT* layout, UI_ELEMENT* element);

    UI_SKIN*                        Skin_Create                               (XSTRING& skintypename, UI_SKIN_DRAWMODE drawmode, GRPSCREEN* screen, int viewportindex = 0);

    #ifdef GRP_SCREEN_CUSTOMCHROMES_ACTIVE
    bool                            IsCFGChromesLayout                        (UI_LAYOUT* layout);
    #endif

    bool                            GetLayoutElementValue                     (XFILEXMLELEMENT* node, XCHAR* leyend, double& value);
    bool                            GetLayoutElementValue                     (XFILEXMLELEMENT* node, XCHAR* leyend, XSTRING& value);    

    bool                            GetLayoutElement_CalculateBoundaryLine    (UI_LAYOUT* layout, UI_ELEMENT* element, bool adjustsizemargin = false);
    bool                            GetParentSizeFont                         (XFILEXMLELEMENT* node, double& sizefont);
    bool                            ResolvePercentValue                       (XSTRING& valuestr, double basis, double& out);

    void                            BuildLengthContext                        (UI_LAYOUT* layout, double basis, double fontsize, UI_LENGTH_CONTEXT& out);
    bool                            ResolveStyleLength                        (XSTRING& valuestr, UI_LENGTH_CONTEXT& context, double& out);

    bool                            ApplyStyleLengthsFromBag                 (UI_ELEMENT* element, UI_LAYOUT* layout, UI_STYLE& style);
    void                            ReresolveElementStyleLengthsRecursive     (UI_ELEMENT* element, UI_LAYOUT* layout);

    bool                            GetLayoutElement_Base                     (XFILEXMLELEMENT* node, UI_LAYOUT* layout, UI_ELEMENT* element, bool adjusttoparent = false);
    bool                            GetLayoutElement_Base                     (UI_STYLE& style, XSTRING& fathertagname, UI_LAYOUT* layout, UI_ELEMENT* element, bool adjusttoparent = false);

    bool                            GetLayoutElement_Base                     (XFILEXMLELEMENT* node, UI_LAYOUT* layout, UI_ELEMENT* element, UI_COMPUTEDSTYLE& outstyle, bool adjusttoparent = false);
    UI_ELEMENT*                     GetLayoutElement_Text                     (XFILEXMLELEMENT* node, UI_LAYOUT* layout, UI_ELEMENT* father, UI_ELEMENT* element_legacy = NULL);
    UI_ELEMENT*                     GetLayoutElement_TextBox                  (XFILEXMLELEMENT* node, UI_LAYOUT* layout, UI_ELEMENT* father, UI_ELEMENT* element_legacy = NULL);
    UI_ELEMENT*                     GetLayoutElement_Console                  (XFILEXMLELEMENT* node, UI_LAYOUT* layout, UI_ELEMENT* father, UI_ELEMENT* element_legacy = NULL);
    UI_ELEMENT*                     GetLayoutElement_PropertyList             (XFILEXMLELEMENT* node, UI_LAYOUT* layout, UI_ELEMENT* father, UI_ELEMENT* element_legacy = NULL);
    UI_ELEMENT*                     GetLayoutElement_Tree                     (XFILEXMLELEMENT* node, UI_LAYOUT* layout, UI_ELEMENT* father, UI_ELEMENT* element_legacy = NULL);
    UI_ELEMENT*                     GetLayoutElement_Tooltip                  (XFILEXMLELEMENT* node, UI_LAYOUT* layout, UI_ELEMENT* father, UI_ELEMENT* element_legacy = NULL);
    UI_ELEMENT*                     GetLayoutElement_Image                    (XFILEXMLELEMENT* node, UI_LAYOUT* layout, UI_ELEMENT* father, UI_ELEMENT* element_legacy = NULL);
    bool                            IsVectorResource                          (XCHAR* resource);
    UI_ELEMENT*                     GetLayoutElement_Animation                (XFILEXMLELEMENT* node, UI_LAYOUT* layout, UI_ELEMENT* father, UI_ELEMENT* element_legacy = NULL);
    UI_ELEMENT*                     GetLayoutElement_Video                    (XFILEXMLELEMENT* node, UI_LAYOUT* layout, UI_ELEMENT* father, UI_ELEMENT* element_legacy = NULL);
    UI_ELEMENT*                     GetLayoutElement_Option                   (XFILEXMLELEMENT* node, UI_LAYOUT* layout, UI_ELEMENT* father, UI_ELEMENT* element_legacy = NULL);
    UI_ELEMENT*                     GetLayoutElement_MultiOption              (XFILEXMLELEMENT* node, UI_LAYOUT* layout, UI_ELEMENT* father, UI_ELEMENT* element_legacy = NULL);
    UI_ELEMENT*                     GetLayoutElement_Button                   (XFILEXMLELEMENT* node, UI_LAYOUT* layout, UI_ELEMENT* father, UI_ELEMENT* element_legacy = NULL);
    UI_ELEMENT*                     GetLayoutElement_CheckBox                 (XFILEXMLELEMENT* node, UI_LAYOUT* layout, UI_ELEMENT* father, UI_ELEMENT* element_legacy = NULL);
    UI_ELEMENT*                     GetLayoutElement_RadioButton              (XFILEXMLELEMENT* node, UI_LAYOUT* layout, UI_ELEMENT* father, UI_ELEMENT* element_legacy = NULL);
    UI_ELEMENT*                     GetLayoutElement_RadioGroup               (XFILEXMLELEMENT* node, UI_LAYOUT* layout, UI_ELEMENT* father, UI_ELEMENT* element_legacy = NULL);
    UI_ELEMENT*                     GetLayoutElement_EditText                 (XFILEXMLELEMENT* node, UI_LAYOUT* layout, UI_ELEMENT* father, UI_ELEMENT* element_legacy = NULL);
    UI_ELEMENT*                     GetLayoutElement_Combo                    (XFILEXMLELEMENT* node, UI_LAYOUT* layout, UI_ELEMENT* father, UI_ELEMENT* element_legacy = NULL);
    UI_ELEMENT*                     GetLayoutElement_Form                     (XFILEXMLELEMENT* node, UI_LAYOUT* layout, UI_ELEMENT* father, UI_ELEMENT* element_legacy = NULL);
    UI_ELEMENT*                     GetLayoutElement_Menu                     (XFILEXMLELEMENT* node, UI_LAYOUT* layout, UI_ELEMENT* father, UI_ELEMENT* element_legacy = NULL);
    UI_ELEMENT*                     GetLayoutElement_ListBox                  (XFILEXMLELEMENT* node, UI_LAYOUT* layout, UI_ELEMENT* father, UI_ELEMENT* element_legacy = NULL);
    UI_ELEMENT*                     GetLayoutElement_ProgressBar              (XFILEXMLELEMENT* node, UI_LAYOUT* layout, UI_ELEMENT* father, UI_ELEMENT* element_legacy = NULL);
    UI_ELEMENT*                     GetLayoutElement_ProgressRadial           (XFILEXMLELEMENT* node, UI_LAYOUT* layout, UI_ELEMENT* father, UI_ELEMENT* element_legacy = NULL);
    UI_ELEMENT*                     GetLayoutElement_ProgressImage            (XFILEXMLELEMENT* node, UI_LAYOUT* layout, UI_ELEMENT* father, UI_ELEMENT* element_legacy = NULL);
    UI_ELEMENT*                     GetLayoutElement_StatisticsChart          (XFILEXMLELEMENT* node, UI_LAYOUT* layout, UI_ELEMENT* father, UI_ELEMENT* element_legacy = NULL);

    UI_ELEMENT*                     CreatePartialLayout                       (XFILEXMLELEMENT* nodeelement, UI_LAYOUT* layout, UI_ELEMENT* father);
    void                            PrepareElementStyleState                  (UI_ELEMENT* element);
    void                            RefreshFlexProgressBarTracks              (UI_ELEMENT* element, UI_SKIN* skin);
    bool                            CreateLayouts                             (XFILEXML& xml, XPATH& xmlpathfile, GRPSCREEN* screen, int viewportindex = 0);
    
    GRPBITMAP*                      LoadBackgroundBitmap                      (XSTRING& namefilebitmap, GRPPROPERTYMODE mode, GRP2DCANVAS* referencecanvas = NULL, double width = 0.0, double height = 0.0);
    GRPBITMAP*                      LoadBackgroundVectorFileToBitmap          (XSTRING& namefilevector, GRP2DCANVAS* referencecanvas, double width, double height);
    bool                            PutBitmapAsSeamlessPattern                (GRP2DCANVAS* canvas, GRPSCREEN* screen, GRPBITMAP* pattern);

    bool                            CreateCacheElements                       (XFILEXMLELEMENT* nodeelement, UI_SKIN_DRAWMODE drawmode, GRPPROPERTYMODE grppropertymode, bool recursive = true); 
    
    bool                            RegisterEvents                            (bool active); 

    UI_ELEMENT*                     PreSelectElement                          (UI_ELEMENT* element, int x, int y);
    
    bool                            SelectElement                             (UI_ELEMENT* element);
    bool                            SelectedElement                           (UI_ELEMENT* element);
    
    bool                            UnSelectedElement                         (UI_ELEMENT* element);
    bool                            UnSelectedElement                         ();

    bool                            EditText_SetFocus                         (UI_ELEMENT_EDITTEXT* edit);
    bool                            EditText_UpdateHardwareInput              ();
    bool                            EditText_UpdateMouseSelection             ();
    XDWORD                          EditText_GetUIScreenHeight                ();
    UI_LAYOUT*                      EditText_ResolveLayout                    (UI_ELEMENT* element);
    bool                            EditText_InsertChar                       (UI_ELEMENT_EDITTEXT* edit, XCHAR character);
    bool                            EditText_DeleteSelection                  (UI_ELEMENT_EDITTEXT* edit);
    bool                            EditText_ClipboardCopy                    (UI_ELEMENT_EDITTEXT* edit);
    bool                            EditText_ClipboardPaste                   (UI_ELEMENT_EDITTEXT* edit);
    bool                            EditText_ClipboardCut                     (UI_ELEMENT_EDITTEXT* edit);
    XDWORD                          EditText_CaretIndexFromDesignX            (UI_ELEMENT_EDITTEXT* edit, int design_x);
    bool                            EditText_IsWordChar                       (XCHAR ch);
    XDWORD                          EditText_WordBoundaryLeft                 (XSTRING* text, XDWORD index);
    XDWORD                          EditText_WordBoundaryRight                (XSTRING* text, XDWORD index);
    XDWORD                          EditText_WordJumpLeft                     (XSTRING* text, XDWORD index);
    XDWORD                          EditText_WordJumpRight                    (XSTRING* text, XDWORD index);
    void                            EditText_SelectWordAt                     (UI_ELEMENT_EDITTEXT* edit, XDWORD index);
    bool                            EditText_ApplyDragSelection               (UI_ELEMENT_EDITTEXT* edit, int design_x);
    bool                            EditText_NotifyChanged                    (UI_ELEMENT_EDITTEXT* edit);
    bool                            EditText_RepeatShouldFire                 (INPBUTTON* button, int button_id);
    void                            EditText_RepeatReset                      ();
    void                            EditText_SelectionDragEnd                 ();

    bool                            UseMotionInElement                        (UI_ELEMENT* element, INPCURSORMOTION* cursormotion);
    bool                            UseMotion                                 (INPCURSORMOTION* cursormotion);

    void                            MapScreenToDesign                         (UI_LAYOUT* layout, int screen_x, int screen_y, int& design_x, int& design_y);

    bool                            UIScale_EnsureDesignCanvas                (UI_LAYOUT* layout);
    bool                            UIScale_BeginFrame                        (UI_LAYOUT* layout);
    bool                            UIScale_Present                           (UI_LAYOUT* layout);
    void                            UIScale_EndFrame                          (UI_LAYOUT* layout);
    void                            UIScale_ResetLiveComposition              (UI_LAYOUT* layout);
    void                            UIScale_PresentSharpOverlay               (UI_LAYOUT* layout, GRP2DCANVAS* live);
    void                            UIScale_PresentSharpOverlay_Element       (UI_LAYOUT* layout, UI_ELEMENT* element, GRP2DCANVAS* live, double density);
    void                            UIScale_InvalidateSharpOverlays           (UI_LAYOUT* layout);
    void                            UIScale_InvalidateSharpOverlays_Element   (UI_ELEMENT* element);

    bool                            SelectScrollBar                           (int x, int y);
    bool                            SelectScrollBarInElement                  (UI_ELEMENT* element, int x, int y);

    bool                            ScrollBar_BeginDragInElement              (UI_ELEMENT* element, int design_x, int design_y);
    bool                            ScrollBar_BeginDrag                       (int screen_x, int screen_y);
    bool                            ScrollBar_ApplyDrag                       (int screen_x, int screen_y);
    void                            ScrollBar_EndDrag                         ();
    bool                            ScrollBar_AxisHit                         (UI_ELEMENT* element, UI_PROPERTY_SCROLLEABLE* scrolleable, int axis, int design_x, int design_y, bool begin_grab);

    void                            HandleEvent_UI                            (UI_XEVENT* event);
    void                            HandleEvent                               (XEVENT* xevent);
    
    static bool UI_Manager_IsComboPoisonLime(GRP2DCOLOR* px);
    static bool UI_Manager_BitmapHasComboPoisonLime(GRPBITMAP* bmp);
    static GRPBITMAP* UI_Manager_CaptureComboRect(GRP2DCANVAS* live, double rx, double ry, double rw, double rh);
    static bool UI_Element_HoverNeedsRedraw(UI_ELEMENT* element);

    void                            Clean                                     ();   

    void                            ModalLayer_Release                        ();
    bool                            ModalLayer_RebuildOffscreen               (UI_SKINCANVAS* skin_canvas, UI_ELEMENT* modal);
    bool                            ModalLayer_Rect                           (UI_ELEMENT* modal, double& x, double& y, double& w, double& h, bool include_combo_menus = true);

    static UI_MANAGER*              instance; 

    bool                            iszippedfile;
    XPATH                           unzippathfile;
    XFILEUNZIP*                     unzipfile;
        
    
    XVECTOR<UI_LAYOUT*>             layouts;
    int                             layout_commonindex;
   
    XMUTEX*                         xmutex_modal;
    UI_ELEMENT*                     element_modal;

    GRPBITMAP*                      modal_layer_bitmap;
    double                          modal_layer_x;
    double                          modal_layer_y;
    double                          modal_layer_w;
    double                          modal_layer_h;
    bool                            modal_layer_valid;
    bool                            modal_layer_compositing;
    bool                            modal_combo_menu_active;
    double                          modal_combo_menu_x;
    double                          modal_combo_menu_y;
    double                          modal_combo_menu_w;
    double                          modal_combo_menu_h;
    // One-shot: after CloseMenu, PutBitmap last live underlay into this narrow rect.
    bool                            modal_combo_menu_clear_pending;
    double                          modal_combo_menu_clear_x;
    double                          modal_combo_menu_clear_y;
    double                          modal_combo_menu_clear_w;
    double                          modal_combo_menu_clear_h;
    // Last pre-menu underlay (refreshed every frame while combo open after content paints).
    GRPBITMAP*                      modal_combo_menu_backdrop;

    void                            ModalLayer_FreeComboMenuBackdrop          ();
    bool                            ModalLayer_CaptureComboMenuBackdrop       (GRP2DCANVAS* live, double rx, double ry, double rw, double rh);
    void                            ModalLayer_DirtyContentUnderCombo         ();
    // Expand sticky/capture rect by border AA pad (clamped to canvas). Combo RoundRect stroke
    // sits ~1px outside BoundaryLine; without this a hairline ghost remains on dismiss.
    bool                            ModalLayer_PadComboMenuRect               (GRP2DCANVAS* live, double& rx, double& ry, double& rw, double& rh);

    XMUTEX*                         xmutex_UIevent;
    
    int                             last_xposition;
    int                             last_yposition;

    UI_ELEMENT*                     preselect_element;

    UI_ELEMENT*                     scrollbar_drag_element;
    int                             scrollbar_drag_axis;     // UI_PROPERTY_SCROLLEABLE_TYPE_VERTICAL / HORIZONTAL
    bool                            scrollbar_drag_active;
    bool                            scrollbar_drag_prevpressed;
    double                          scrollbar_drag_grab;     // pointer offset inside the thumb along the axis
    double                          scrollbar_drag_thumb;    // thumb length cached at grab time

    UI_VIRTUALKEYBOARD*             virtualkeyboard;
    UI_ELEMENT_EDITTEXT*            element_editfocus;
    int                             edittext_repeat_id;       // INPBUTTON_ID currently repeating (or NOBUTTON)
    XQWORD                          edittext_repeat_next_ms;  // next fire threshold vs button GetTimePressed()
    bool                            edittext_sel_dragging;
    bool                            edittext_sel_drag_moved;
    bool                            edittext_sel_prevpressed;
    bool                            edittext_sel_click_owned;   // OnPointer already placed caret/selection this press
    int                             edittext_sel_granularity;  // UI_MANAGER_EDITTEXT_SEL_GRANULARITY_*
    XDWORD                          edittext_sel_drag_origin;  // caret index at press (word-drag base)
    int                             edittext_click_count;
    int                             edittext_click_x;
    int                             edittext_click_y;
    UI_ELEMENT_EDITTEXT*            edittext_click_edit;
    XTIMER*                         edittext_click_timer;

    XDWORD                          layout_translate_language;
};




/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/





