/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       INPButton.cpp
* 
* @class      INPBUTTON
* @brief      Input Button Class
* @ingroup    INPUT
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

#include "INPButton.h"

#include <string.h>

#include "XTimer.h"
#include "XFactory.h"
#include "XTrace.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         INPBUTTON::INPBUTTON()
* @brief      Constructor of class
* @ingroup    INPUT
* 
* --------------------------------------------------------------------------------------------------------------------*/
INPBUTTON::INPBUTTON()
{
  Clean();

  xtimerpress=GEN_XFACTORY.CreateTimer();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         INPBUTTON::~INPBUTTON()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    INPUT
* 
* --------------------------------------------------------------------------------------------------------------------*/
INPBUTTON::~INPBUTTON()
{
  if(xtimerpress) GEN_XFACTORY.DeleteTimer(xtimerpress);

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         INPBUTTON_ID INPBUTTON::GetID()
* @brief      Get ID
* @ingroup    INPUT
* 
* @return     INPBUTTON_ID : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
INPBUTTON_ID INPBUTTON::GetID()
{
  return ID;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void INPBUTTON::SetID(INPBUTTON_ID ID)
* @brief      Set ID
* @ingroup    INPUT
* 
* @param[in]  ID : GEN_NEW ID to Set
* 
* --------------------------------------------------------------------------------------------------------------------*/
void INPBUTTON::SetID(INPBUTTON_ID ID)
{
  this->ID = ID;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XWORD INPBUTTON::GetKeyCode()
* @brief      Get key code
* @ingroup    INPUT
* 
* @return     XWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XWORD INPBUTTON::GetKeyCode()
{
  return keycode;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void INPBUTTON::SetKeyCode(XWORD keycode)
* @brief      Set key code
* @ingroup    INPUT
* 
* @param[in]  keycode : GEN_NEW Key Code of button
* 
* --------------------------------------------------------------------------------------------------------------------*/
void INPBUTTON::SetKeyCode(XWORD keycode)
{
  this->keycode = keycode;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XCHAR INPBUTTON::GetSymbol()
* @brief      Get symbol
* @ingroup    INPUT
* 
* @return     XCHAR : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XCHAR INPBUTTON::GetSymbol()
{
  return symbol;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void INPBUTTON::SetSymbol(XCHAR symbol)
* @brief      Set symbol
* @ingroup    INPUT
* 
* @param[in]  symbol : GEN_NEW Symbol of key
* 
* --------------------------------------------------------------------------------------------------------------------*/
void INPBUTTON::SetSymbol(XCHAR symbol)
{
  this->symbol = symbol;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         INPBUTTON_STATE INPBUTTON::GetState()
* @brief      Get state
* @ingroup    INPUT
* 
* @return     INPBUTTON_STATE : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
INPBUTTON_STATE INPBUTTON::GetState()
{
  return state;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void INPBUTTON::SetState(INPBUTTON_STATE state)
* @brief      Set state
* @ingroup    INPUT
* 
* @param[in]  state : GEN_NEW state
* 
* --------------------------------------------------------------------------------------------------------------------*/
void INPBUTTON::SetState(INPBUTTON_STATE state)
{
  this->state = state;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         float INPBUTTON::GetPressure()
* @brief      Get pressure
* @ingroup    INPUT
* 
* @return     float : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
float INPBUTTON::GetPressure()
{
  return pressure;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void INPBUTTON::SetPressure(float pressure)
* @brief      Set pressure
* @ingroup    INPUT
* 
* @param[in]  pressure : GEN_NEW pressure
* 
* --------------------------------------------------------------------------------------------------------------------*/
void INPBUTTON::SetPressure(float pressure)
{
  this->pressure = pressure;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool INPBUTTON::IsPressed()
* @brief      Is pressed
* @ingroup    INPUT
* 
* @return     bool : true if the condition is met; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool INPBUTTON::IsPressed()
{
  return pressed;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool INPBUTTON::IsPressedWithRelease()
* @brief      Is pressed with release
* @ingroup    INPUT
* 
* @return     bool : true if the condition is met; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool INPBUTTON::IsPressedWithRelease()
{
  if(!presswithrelease)
    {
      if(!IsPressed()) return false;
      presswithrelease = true;
    }
   else
    {
      if(IsPressed()) return false;
      presswithrelease = false;

      return true;
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void INPBUTTON::SetPressed(bool ispressed)
* @brief      Set pressed
* @ingroup    INPUT
* 
* @param[in]  ispressed : Ispressed value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void INPBUTTON::SetPressed(bool ispressed)
{
  if(pressed != ispressed)
    {
      if(ispressed)
        {
          if(xtimerpress) xtimerpress->Reset();
        }
    }

  pressed = ispressed;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XQWORD INPBUTTON::GetTimePressed()
* @brief      Get time pressed
* @ingroup    INPUT
* 
* @return     XQWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XQWORD INPBUTTON::GetTimePressed()
{
  if(!xtimerpress) return 0;

  return xtimerpress->GetMeasureMilliSeconds();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool INPBUTTON::CreateButton(XVECTOR<INPBUTTON*>* buttons, int keycode, INPBUTTON_ID ID, XCHAR symbol)
* @brief      Create button
* @ingroup    INPUT
* 
* @param[in]  buttons : vector to add GEN_NEW button
* @param[in]  keycode : key code of GEN_NEW button
* @param[in]  ID : ID of GEN_NEW button
* @param[in]  symbol : symbol of GEN_NEW button
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool INPBUTTON::CreateButton(XVECTOR<INPBUTTON*>* buttons, int keycode, INPBUTTON_ID ID, XCHAR symbol)
{
  if(!buttons) return false;

  INPBUTTON* button;

  button = GEN_NEW INPBUTTON();
  if(!button) return false;

  button->SetKeyCode(keycode);
  button->SetID(ID);
  button->SetSymbol(symbol);

  buttons->Add(button);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void INPBUTTON::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    INPUT
* 
* --------------------------------------------------------------------------------------------------------------------*/
void INPBUTTON::Clean()
{
  ID               = INPBUTTON_ID_NOBUTTON;
  keycode          = 0;
  symbol           = 0x00;

  state            = INPBUTTON_STATE_UNKNOWN;

  pressure         = 0.0f;
  pressed          = false;
  presswithrelease = false;
  timepress        = 0;

  xtimerpress      = NULL;
};

