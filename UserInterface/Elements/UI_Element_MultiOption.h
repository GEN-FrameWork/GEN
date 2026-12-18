/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       UI_Element_MultiOption.h
* 
* @class      UI_ELEMENT_MULTIOPTION
* @brief      User Interface Element Multi Option class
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




/*---- DEFINES & ENUMS  ----------------------------------------------------------------------------------------------*/

#include "UI_Property_Selectable.h"
#include "UI_Property_Scrolleable.h"
#include "UI_Element.h"



/*---- CLASS ---------------------------------------------------------------------------------------------------------*/


class UI_ELEMENT_MULTIOPTION : public UI_ELEMENT, public UI_PROPERTY_SCROLLEABLE, public UI_PROPERTY_SELECTABLE
{
  public:
									  UI_ELEMENT_MULTIOPTION			();
    virtual				 ~UI_ELEMENT_MULTIOPTION		  ();

    // Last face painted by UI_SKINCANVAS::Draw_MultiOption (Active/Preselect/Selected/…).
    // Used to peel the previous face on hover without requiring MustReDraw.
    bool                      HasLastDrawnState                   () const;
    UI_PROPERTY_SELECTABLE_STATE GetLastDrawnState                () const;
    void                      SetLastDrawnState                   (UI_PROPERTY_SELECTABLE_STATE state);
	 
  private:

		void						Clean												();

    bool                              last_drawn_valid;
    UI_PROPERTY_SELECTABLE_STATE      last_drawn_state;
};




/*---- INLINE FUNCTIONS + PROTOTYPES ---------------------------------------------------------------------------------*/





