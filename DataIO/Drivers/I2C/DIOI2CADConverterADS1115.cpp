/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOI2CADConverterADS1115.cpp
* 
* @class      DIOI2CADCONVERTERADS1115
* @brief      Data Input/Output I2C ADS1115 (16-bit AD converter) class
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


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOI2CADConverterADS1115.h"

#include "XFactory.h"
#include "XBuffer.h"
#include "XTrace.h"
#include "XSleep.h"

#include "DIOFactory.h"
#include "DIOStreamI2CConfig.h"
#include "DIOStreamI2C.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

#define DIOI2CADCONVERTERADS1115_REG_CONVERSION          0x00
#define DIOI2CADCONVERTERADS1115_REG_CONFIG              0x01

#define DIOI2CADCONVERTERADS1115_CONFIG_OS               0x8000
#define DIOI2CADCONVERTERADS1115_CONFIG_MUX_SINGLE       0x4000
#define DIOI2CADCONVERTERADS1115_CONFIG_PGA_4096         0x0200
#define DIOI2CADCONVERTERADS1115_CONFIG_MODE_SINGLE      0x0100
#define DIOI2CADCONVERTERADS1115_CONFIG_DR_128           0x0080
#define DIOI2CADCONVERTERADS1115_CONFIG_COMP_DISABLE     0x0003

#define DIOI2CADCONVERTERADS1115_FULLSCALE_VOLTS          4.096f
#define DIOI2CADCONVERTERADS1115_FULLSCALE_COUNTS        32768.0f


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOI2CADCONVERTERADS1115::DIOI2CADCONVERTERADS1115() : DIODEVICEI2C()
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOI2CADCONVERTERADS1115::DIOI2CADCONVERTERADS1115() : DIODEVICEI2C()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOI2CADCONVERTERADS1115::~DIOI2CADCONVERTERADS1115()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOI2CADCONVERTERADS1115::~DIOI2CADCONVERTERADS1115()
{
  End();

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOI2CADCONVERTERADS1115::ReadChannel(XBYTE channel, XWORDSIG& raw, float& voltage)
* @brief      Read one single-ended channel
* @ingroup    DATAIO
* 
* @param[in]  channel : Channel value, 0 to 3.
* @param[out] raw : Signed conversion result.
* @param[out] voltage : Voltage of the selected channel.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOI2CADCONVERTERADS1115::ReadChannel(XBYTE channel, XWORDSIG& raw, float& voltage)
{
  XWORD config = 0;
  XWORD value  = 0;
  int   waits  = 0;

  raw     = 0;
  voltage = 0.0f;

  if(!IsInitialized()) return false;
  if(channel > DIOI2CADCONVERTERADS1115_CHANNEL_A3) return false;

  config  = DIOI2CADCONVERTERADS1115_CONFIG_OS;
  config |= (XWORD)(DIOI2CADCONVERTERADS1115_CONFIG_MUX_SINGLE | ((XWORD)channel << 12));
  config |= DIOI2CADCONVERTERADS1115_CONFIG_PGA_4096;
  config |= DIOI2CADCONVERTERADS1115_CONFIG_MODE_SINGLE;
  config |= DIOI2CADCONVERTERADS1115_CONFIG_DR_128;
  config |= DIOI2CADCONVERTERADS1115_CONFIG_COMP_DISABLE;

  if(!WriteRegister(DIOI2CADCONVERTERADS1115_REG_CONFIG, config)) return false;

  GEN_XSLEEP.MilliSeconds(10);

  do
    {
      if(!ReadRegister(DIOI2CADCONVERTERADS1115_REG_CONFIG, config)) return false;
      if(config & DIOI2CADCONVERTERADS1115_CONFIG_OS) break;

      GEN_XSLEEP.MilliSeconds(2);
      waits++;
    }
   while(waits < 50);

  if(!(config & DIOI2CADCONVERTERADS1115_CONFIG_OS)) return false;

  if(!ReadRegister(DIOI2CADCONVERTERADS1115_REG_CONVERSION, value)) return false;

  raw     = (XWORDSIG)value;
  voltage = ((float)raw * DIOI2CADCONVERTERADS1115_FULLSCALE_VOLTS) / DIOI2CADCONVERTERADS1115_FULLSCALE_COUNTS;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOI2CADCONVERTERADS1115::End()
* @brief      End the object
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOI2CADCONVERTERADS1115::End()
{
  if(!DIODEVICEI2C::End()) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOI2CADCONVERTERADS1115::IniDevice()
* @brief      Ini device
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOI2CADCONVERTERADS1115::IniDevice()
{
  XWORD config = 0;

  if(!DIODEVICEI2C::IniDevice()) return false;

  if(diostream->Open())
    {
      if(diostream->WaitToConnected(timeout))
        {
          if(!ReadRegister(DIOI2CADCONVERTERADS1115_REG_CONFIG, config)) return false;

          return DIODEVICE::Ini();
        }
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOI2CADCONVERTERADS1115::WriteRegister(XBYTE reg, XWORD value)
* @brief      Write a 16-bit register
* @ingroup    DATAIO
* 
* @param[in]  reg : Register address.
* @param[in]  value : Register value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOI2CADCONVERTERADS1115::WriteRegister(XBYTE reg, XWORD value)
{
  XBYTE data[3];

  if(!diostream) return false;

  data[0] = reg;
  data[1] = (XBYTE)((value >> 8) & 0xFF);
  data[2] = (XBYTE)(value & 0xFF);

  diostream->ResetXBuffers();

  if(!diostream->Write(data, 3))                 return false;
  if(!diostream->WaitToFlushOutXBuffer(timeout)) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOI2CADCONVERTERADS1115::ReadRegister(XBYTE reg, XWORD& value)
* @brief      Read a 16-bit register
* @ingroup    DATAIO
* 
* @param[in]  reg : Register address.
* @param[out] value : Register value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOI2CADCONVERTERADS1115::ReadRegister(XBYTE reg, XWORD& value)
{
  XBYTE data[2] = { 0, 0 };

  value = 0;

  if(!diostream) return false;

  diostream->ResetXBuffers();

  if(!diostream->Write(&reg, 1))                            return false;
  if(!diostream->WaitToFlushOutXBuffer(timeout))            return false;
  if(!diostream->WaitToFilledReadingBuffer(2, timeout))     return false;
  if(diostream->Read(data, 2) != 2)                         return false;

  value  = (XWORD)data[0];
  value <<= 8;
  value |= (XWORD)data[1];

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOI2CADCONVERTERADS1115::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOI2CADCONVERTERADS1115::Clean()
{

}
