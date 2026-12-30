/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOSPIEPAPERDisplaySSD1681.cpp
* 
* @class      DIOSPIEPAPERDISPLAYSSD1681
* @brief      Data Input/Output SPI Display e-Paper SSD1681 class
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

#include "DIOSPIEPAPERDisplaySSD1681.h"

#include <string.h>

#include "XBuffer.h"
#include "XTrace.h"

#include "DIOFactory.h"
#ifdef DIO_MPSSE_ACTIVE
#include "DIOMPSSE.h"
#endif
#include "DIOStreamSPI.h"
#include "DIOStreamSPIConfig.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


// Full refresh waveform used by the Waveshare 1.54 inch e-Paper V2 demo.
static const XBYTE DIOSPIEPAPERDISPLAYSSD1608_LUT_FULL[30] =
{
  0x02, 0x02, 0x01, 0x11, 0x12, 0x12, 0x22, 0x22,
  0x66, 0x69, 0x69, 0x59, 0x58, 0x99, 0x99, 0x88,
  0x00, 0x00, 0x00, 0x00, 0xF8, 0xB4, 0x13, 0x51,
  0x35, 0x51, 0x51, 0x19, 0x01, 0x00
};

// Full refresh waveform used by the Waveshare 1.54 inch e-Paper V2 demo.
static const XBYTE DIOSPIEPAPERDISPLAYSSD1681_LUT_FULL[159] =
{
  0x80, 0x48, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x40, 0x48, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x80, 0x48, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x40, 0x48, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x08, 0x01, 0x00, 0x08, 0x01, 0x00, 0x02,
  0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x22, 0x22, 0x22, 0x22, 0x22, 0x22, 0x00, 0x00, 0x00,
  0x22, 0x17, 0x41, 0x00, 0x32, 0x20
};


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSPIEPAPERDISPLAYSSD1681::DIOSPIEPAPERDISPLAYSSD1681(XDWORD width, XDWORD height)
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* @param[in]  width : Width value.
* @param[in]  height : Height value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSPIEPAPERDISPLAYSSD1681::DIOSPIEPAPERDISPLAYSSD1681(XDWORD width, XDWORD height)
{
  Clean();

  this->width   = width;
  this->height  = height;

  nativewidth   = width;
  nativeheight  = height;

  sizebuffer    = (((width + 7) / 8) * height);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSPIEPAPERDISPLAYSSD1681::~DIOSPIEPAPERDISPLAYSSD1681()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSPIEPAPERDISPLAYSSD1681::~DIOSPIEPAPERDISPLAYSSD1681()
{
  End();

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSPIEPAPERDISPLAYSSD1681::IniDevice()
* @brief      Ini device
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSPIEPAPERDISPLAYSSD1681::IniDevice()
{
  if(GetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_DC) != DIOGPIO_ID_NOTDEFINED)
    {
      GEN_DIOGPIO.SetMode(GetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_DC), DIOGPIO_MODE_OUTPUT);
      GEN_DIOGPIO.SetValue(GetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_DC), false);
    }

  if(GetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_RESET) != DIOGPIO_ID_NOTDEFINED)
    {
      GEN_DIOGPIO.SetMode(GetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_RESET), DIOGPIO_MODE_OUTPUT);
      GEN_DIOGPIO.SetValue(GetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_RESET), true);
    }

  if(GetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_BUSY) != DIOGPIO_ID_NOTDEFINED)
    {
      GEN_DIOGPIO.SetMode(GetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_BUSY), DIOGPIO_MODE_INPUT);
    }

  if(!DIODEVICESPI::IniDevice()) return false;

  diostreamcfg->SetSPIMode(DIOSTREAMSPI_MODE_0);
  diostreamcfg->SetNBitsWord(8);
  diostreamcfg->SetSpeed(1*1000*1000);
  diostreamcfg->SetDelay(0);
  diostreamcfg->SetIsOnlyWrite(true);

  if(diostream->Open())
    {
      if(diostream->WaitToConnected(timeout))
        {
          if(!Reset())          return false;
          if(!Initializate())   return false;

          return DIODEVICE::Ini();
        }
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSPIEPAPERDISPLAYSSD1681::Clear(XBYTE color)
* @brief      Clear
* @ingroup    DATAIO
* 
* @param[in]  color : Color value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSPIEPAPERDISPLAYSSD1681::Clear(XBYTE color)
{
  XBYTE fill = color ? 0xFF : 0x00;
  XBYTE* buffer;

  if(!IsInitialized()) return false;

  buffer = GEN_NEW XBYTE[GetSizeBuffer()];
  if(!buffer) return false;

  memset(buffer, fill, GetSizeBuffer());

  if(!Update(buffer))
    {
      GEN_DELETE_ARRAY buffer;
      return false;
    }

  GEN_DELETE_ARRAY buffer;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSPIEPAPERDISPLAYSSD1681::Update(XBYTE* buffer)
* @brief      Update
* @ingroup    DATAIO
* 
* @param[in]  buffer : Buffer to use. One bit per pixel, most significant bit first, 1 = white.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSPIEPAPERDISPLAYSSD1681::Update(XBYTE* buffer)
{
  int     bytesperrow;
  XBYTE*  nativebuffer;

  if(!IsInitialized())  return false;
  if(!buffer)           return false;

  bytesperrow  = (int)((nativewidth + 7) / 8);
  nativebuffer = GEN_NEW XBYTE[GetSizeBuffer()];
  if(!nativebuffer) return false;

  memset(nativebuffer, 0xFF, GetSizeBuffer());

  for(int y=0; y<(int)height; y++)
    {
      for(int x=0; x<(int)width; x++)
        {
          int   sourceindex = (y * (int)((width + 7) / 8)) + (x / 8);
          XBYTE sourcemask  = (XBYTE)(0x80 >> (x % 8));
          bool  white       = (buffer[sourceindex] & sourcemask) ? true : false;
          int   nativex     = x;
          int   nativey     = y;
          int   nativeindex;
          XBYTE nativemask;

          MapPixel(x, y, nativex, nativey);

          nativeindex = (nativey * bytesperrow) + (nativex / 8);
          nativemask  = (XBYTE)(0x80 >> (nativex % 8));

          if(white) nativebuffer[nativeindex] |= nativemask;
           else     nativebuffer[nativeindex] &= (XBYTE)~nativemask;
        }
    }

  canvasbuffer.Delete();
  canvasbuffer.Add(nativebuffer, GetSizeBuffer());
  GEN_DELETE_ARRAY nativebuffer;

  if(!SetMemoryArea()) return false;

  if(!SendCommand(DIOSPIEPAPERDISPLAYSSD1681_CMD_WRITE_RAM)) return false;
  if(!SendData(canvasbuffer.Get(), (int)GetSizeBuffer()))    return false;

  return Refresh();
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOSPIEPAPERDISPLAYSSD1681::UpdateLegacy(XBYTE* buffer)
* @brief      Update legacy
* @ingroup    DATAIO
*
* @param[in]  buffer : Buffer to use.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSPIEPAPERDISPLAYSSD1681::UpdateLegacy(XBYTE* buffer)
{
  int waited = 0;
  bool seenbusy = false;

  if(!IsInitialized())  return false;
  if(!buffer)           return false;

  GEN_DIOGPIO.SetValue(GetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_RESET), false);
  GEN_XSLEEP.MilliSeconds(10);
  GEN_DIOGPIO.SetValue(GetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_RESET), true);
  GEN_XSLEEP.MilliSeconds(10);

  if(!SendCommand(0x01)) return false;
  if(!SendData((XBYTE)((nativeheight - 1) & 0xFF))) return false;
  if(!SendData((XBYTE)(((nativeheight - 1) >> 8) & 0xFF))) return false;
  if(!SendData(0x00)) return false;

  if(!SendCommand(0x0C)) return false;
  if(!SendData(0xD7)) return false;
  if(!SendData(0xD6)) return false;
  if(!SendData(0x9D)) return false;

  if(!SendCommand(0x2C)) return false;
  if(!SendData(0xA8)) return false;

  if(!SendCommand(0x3A)) return false;
  if(!SendData(0x1A)) return false;

  if(!SendCommand(0x3B)) return false;
  if(!SendData(0x08)) return false;

  if(!SendCommand(0x11)) return false;
  if(!SendData(0x03)) return false;

  if(!SendCommand(0x32)) return false;
  if(!SendData((XBYTE*)DIOSPIEPAPERDISPLAYSSD1608_LUT_FULL, 30)) return false;

  if(!SetMemoryArea()) return false;
  if(!SendCommand(0x24)) return false;
  if(!SendData(buffer, (int)GetSizeBuffer())) return false;

  if(!SendCommand(0x22)) return false;
  if(!SendData(0xC4)) return false;
  if(!SendCommand(0x20)) return false;
  if(!SendCommand(0xFF)) return false;

  while(waited < 4000)
    {
      if(GEN_DIOGPIO.GetValue(GetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_BUSY))) seenbusy = true;
      if(seenbusy && !GEN_DIOGPIO.GetValue(GetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_BUSY))) return true;

      GEN_XSLEEP.MilliSeconds(10);
      waited += 10;
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSPIEPAPERDISPLAYSSD1681::PutPixel(XWORD x, XWORD y, bool color)
* @brief      Put pixel
* @ingroup    DATAIO
* 
* @param[in]  x : X coordinate.
* @param[in]  y : Y coordinate.
* @param[in]  color : Color value. true = white.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSPIEPAPERDISPLAYSSD1681::PutPixel(XWORD x, XWORD y, bool color)
{
  int   bytesperrow;
  int   index;
  XBYTE mask;
  XBYTE* buffer;

  if(!IsInitialized()) return false;
  if((x >= width) || (y >= height)) return false;

  if(canvasbuffer.GetSize() != GetSizeBuffer())
    {
      canvasbuffer.Delete();
      canvasbuffer.Resize(GetSizeBuffer());
      memset(canvasbuffer.Get(), 0xFF, GetSizeBuffer());
    }

  bytesperrow = (int)((width + 7) / 8);
  index       = ((int)y * bytesperrow) + ((int)x / 8);
  mask        = (XBYTE)(0x80 >> (x % 8));
  buffer      = canvasbuffer.Get();

  if(color) buffer[index] |= mask;
   else     buffer[index] &= (XBYTE)~mask;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSPIEPAPERDISPLAYSSD1681::End()
* @brief      End the object
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSPIEPAPERDISPLAYSSD1681::End()
{
  if(IsInitialized())
    {
      SendCommand(DIOSPIEPAPERDISPLAYSSD1681_CMD_DEEP_SLEEP);
      SendData(0x01);
      GEN_XSLEEP.MilliSeconds(100);
    }

  if(!DIODEVICESPI::End()) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSPIEPAPERDISPLAYSSD1681::SetRotation(int rotate)
* @brief      Set rotation
* @ingroup    DATAIO
* 
* @param[in]  rotate : Rotate value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSPIEPAPERDISPLAYSSD1681::SetRotation(int rotate)
{
  if(!IsInitialized()) return false;

  if((rotate != DIOSPIEPAPERDISPLAYSSD1681_ROTATION_0)   &&
     (rotate != DIOSPIEPAPERDISPLAYSSD1681_ROTATION_90)  &&
     (rotate != DIOSPIEPAPERDISPLAYSSD1681_ROTATION_180) &&
     (rotate != DIOSPIEPAPERDISPLAYSSD1681_ROTATION_270)) return false;

  rotation = rotate;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOSPIEPAPERDISPLAYSSD1681::GetRotation()
* @brief      Get rotation
* @ingroup    DATAIO
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOSPIEPAPERDISPLAYSSD1681::GetRotation()
{
  return rotation;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOSPIEPAPERDISPLAYSSD1681::GetBusyRoseOnReset()
* @brief      Get busy rose on reset
* @ingroup    DATAIO
*
* @return     bool : true if the condition is met; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSPIEPAPERDISPLAYSSD1681::GetBusyRoseOnReset()
{
  return busyroseonreset;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOSPIEPAPERDISPLAYSSD1681::GetBusyRoseOnInit()
* @brief      Get busy rose on init
* @ingroup    DATAIO
*
* @return     bool : true if the condition is met; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSPIEPAPERDISPLAYSSD1681::GetBusyRoseOnInit()
{
  return busyroseoninit;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         int DIOSPIEPAPERDISPLAYSSD1681::GetBusyHighSamples()
* @brief      Get busy high samples
* @ingroup    DATAIO
*
* @return     int : Requested value.
*
* --------------------------------------------------------------------------------------------------------------------*/
int DIOSPIEPAPERDISPLAYSSD1681::GetBusyHighSamples()
{
  return busyhighsamples;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOSPIEPAPERDISPLAYSSD1681::GetResetWentLow()
* @brief      Get reset went low
* @ingroup    DATAIO
*
* @return     bool : true if the condition is met; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSPIEPAPERDISPLAYSSD1681::GetResetWentLow()
{
  return resetwentlow;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOSPIEPAPERDISPLAYSSD1681::Restart(XBYTE spimode)
* @brief      Restart
* @ingroup    DATAIO
*
* @param[in]  spimode : SPI mode.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSPIEPAPERDISPLAYSSD1681::Restart(XBYTE spimode)
{
  if(!IsInitialized()) return false;
  if(!diostreamcfg)    return false;
  if(!diostream)       return false;

  diostreamcfg->SetSPIMode(spimode);

  #ifdef DIO_MPSSE_ACTIVE
  if(DIOMPSSE::IsCableName(diostreamcfg->GetLocalDeviceName()))
    {
      if(!GEN_DIOMPSSE_SHARED) return false;

      if(!GEN_DIOMPSSE_SHARED->ConfigureSPI(spimode, diostreamcfg->GetSpeed(), (XBYTE)diostreamcfg->GetNBitsWord())) return false;
    }
   else
  #endif
    {
      // The SPI backends apply the mode when the stream is opened.
      diostream->Close();

      if(!diostream->Open())                  return false;
      if(!diostream->WaitToConnected(timeout)) return false;
    }

  busyroseoninit = false;

  if(!Reset())        return false;
  if(!Initializate()) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSPIEPAPERDISPLAYSSD1681::Initializate()
* @brief      Initializate
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSPIEPAPERDISPLAYSSD1681::Initializate()
{
  if(!WaitUntilIdle()) return false;

  if(!SendCommand(DIOSPIEPAPERDISPLAYSSD1681_CMD_SWRESET)) return false;
  if(!WaitUntilIdle()) return false;

  if(!SendCommand(DIOSPIEPAPERDISPLAYSSD1681_CMD_DRIVER_OUTPUT)) return false;
  if(!SendData((XBYTE)((nativeheight - 1) & 0xFF))) return false;
  if(!SendData((XBYTE)(((nativeheight - 1) >> 8) & 0xFF))) return false;
  if(!SendData(0x01)) return false;

  if(!SendCommand(DIOSPIEPAPERDISPLAYSSD1681_CMD_DATA_ENTRY)) return false;
  if(!SendData(0x01)) return false;

  if(!SetMemoryArea()) return false;

  if(!SendCommand(DIOSPIEPAPERDISPLAYSSD1681_CMD_BORDER)) return false;
  if(!SendData(0x01)) return false;

  if(!SendCommand(DIOSPIEPAPERDISPLAYSSD1681_CMD_TEMP_SENSOR)) return false;
  if(!SendData(0x80)) return false;

  if(!SendCommand(DIOSPIEPAPERDISPLAYSSD1681_CMD_UPDATE_CTRL)) return false;
  if(!SendData(0xB1)) return false;
  if(!SendCommand(DIOSPIEPAPERDISPLAYSSD1681_CMD_MASTER_ACTIVATE)) return false;
  if(SampleBusy(500)) busyroseoninit = true;
  if(!WaitUntilIdle()) return false;

  if(!SendCommand(DIOSPIEPAPERDISPLAYSSD1681_CMD_RAM_X_COUNT)) return false;
  if(!SendData(0x00)) return false;
  if(!SendCommand(DIOSPIEPAPERDISPLAYSSD1681_CMD_RAM_Y_COUNT)) return false;
  if(!SendData((XBYTE)((nativeheight - 1) & 0xFF))) return false;
  if(!SendData((XBYTE)(((nativeheight - 1) >> 8) & 0xFF))) return false;

  if(!SetLut(DIOSPIEPAPERDISPLAYSSD1681_LUT_FULL)) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSPIEPAPERDISPLAYSSD1681::Reset()
* @brief      Reset
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSPIEPAPERDISPLAYSSD1681::Reset()
{
  if(GetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_RESET) == DIOGPIO_ID_NOTDEFINED) return false;
  if(GetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_DC)    == DIOGPIO_ID_NOTDEFINED) return false;

  busyroseonreset  = false;
  busyhighsamples  = 0;
  resetwentlow     = false;

  GEN_DIOGPIO.SetValue(GetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_RESET), true);
  GEN_XSLEEP.MilliSeconds(200);

  GEN_DIOGPIO.SetValue(GetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_RESET), false);
  GEN_XSLEEP.MilliSeconds(2);
  if(!GEN_DIOGPIO.GetValue(GetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_RESET))) resetwentlow = true;

  GEN_DIOGPIO.SetValue(GetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_RESET), true);
  GEN_XSLEEP.MilliSeconds(200);

  if(SampleBusy(400)) busyroseonreset = true;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSPIEPAPERDISPLAYSSD1681::WaitUntilIdle()
* @brief      Wait until idle
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSPIEPAPERDISPLAYSSD1681::WaitUntilIdle()
{
  int waited = 0;

  if(GetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_BUSY) == DIOGPIO_ID_NOTDEFINED) return false;

  while(GEN_DIOGPIO.GetValue(GetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_BUSY)))
    {
      if(waited >= DIOSPIEPAPERDISPLAYSSD1681_BUSY_TIMEOUT) return false;

      GEN_XSLEEP.MilliSeconds(10);
      waited += 10;
    }

  GEN_XSLEEP.MilliSeconds(10);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSPIEPAPERDISPLAYSSD1681::SetMemoryArea()
* @brief      Set memory area
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSPIEPAPERDISPLAYSSD1681::SetMemoryArea()
{
  if(!SendCommand(DIOSPIEPAPERDISPLAYSSD1681_CMD_RAM_X)) return false;
  if(!SendData(0x00)) return false;
  if(!SendData((XBYTE)(((nativewidth / 8) - 1) & 0xFF))) return false;

  if(!SendCommand(DIOSPIEPAPERDISPLAYSSD1681_CMD_RAM_Y)) return false;
  if(!SendData((XBYTE)((nativeheight - 1) & 0xFF))) return false;
  if(!SendData((XBYTE)(((nativeheight - 1) >> 8) & 0xFF))) return false;
  if(!SendData(0x00)) return false;
  if(!SendData(0x00)) return false;

  if(!SendCommand(DIOSPIEPAPERDISPLAYSSD1681_CMD_RAM_X_COUNT)) return false;
  if(!SendData(0x00)) return false;

  if(!SendCommand(DIOSPIEPAPERDISPLAYSSD1681_CMD_RAM_Y_COUNT)) return false;
  if(!SendData((XBYTE)((nativeheight - 1) & 0xFF))) return false;
  if(!SendData((XBYTE)(((nativeheight - 1) >> 8) & 0xFF))) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSPIEPAPERDISPLAYSSD1681::SetLut(const XBYTE* lut)
* @brief      Set lut
* @ingroup    DATAIO
* 
* @param[in]  lut : Lut pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSPIEPAPERDISPLAYSSD1681::SetLut(const XBYTE* lut)
{
  if(!lut) return false;

  if(!SendCommand(DIOSPIEPAPERDISPLAYSSD1681_CMD_WRITE_LUT)) return false;
  if(!SendData((XBYTE*)lut, 153)) return false;
  if(!WaitUntilIdle()) return false;

  if(!SendCommand(DIOSPIEPAPERDISPLAYSSD1681_CMD_END_OPTION)) return false;
  if(!SendData(lut[153])) return false;

  if(!SendCommand(DIOSPIEPAPERDISPLAYSSD1681_CMD_GATE_VOLTAGE)) return false;
  if(!SendData(lut[154])) return false;

  if(!SendCommand(DIOSPIEPAPERDISPLAYSSD1681_CMD_SOURCE_VOLTAGE)) return false;
  if(!SendData(lut[155])) return false;
  if(!SendData(lut[156])) return false;
  if(!SendData(lut[157])) return false;

  if(!SendCommand(DIOSPIEPAPERDISPLAYSSD1681_CMD_WRITE_VCOM)) return false;
  if(!SendData(lut[158])) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSPIEPAPERDISPLAYSSD1681::Refresh()
* @brief      Refresh
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSPIEPAPERDISPLAYSSD1681::Refresh()
{
  int waited = 0;
  bool seenbusy = false;

  if(!SendCommand(DIOSPIEPAPERDISPLAYSSD1681_CMD_UPDATE_CTRL)) return false;
  if(!SendData(0xC7)) return false;
  if(!SendCommand(DIOSPIEPAPERDISPLAYSSD1681_CMD_MASTER_ACTIVATE)) return false;

  if(GetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_BUSY) == DIOGPIO_ID_NOTDEFINED) return false;

  while(waited < DIOSPIEPAPERDISPLAYSSD1681_BUSY_TIMEOUT)
    {
      if(GEN_DIOGPIO.GetValue(GetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_BUSY)))
        {
          seenbusy = true;
          break;
        }

      GEN_XSLEEP.MilliSeconds(10);
      waited += 10;
    }

  if(!seenbusy) return false;

  return WaitUntilIdle();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSPIEPAPERDISPLAYSSD1681::SendCommand(XBYTE command)
* @brief      Send command
* @ingroup    DATAIO
* 
* @param[in]  command : Command value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSPIEPAPERDISPLAYSSD1681::SendCommand(XBYTE command)
{
  GEN_DIOGPIO.SetValue(GetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_DC), false);

  if(!diostream->Write(&command, 1))              return false;
  if(!diostream->WaitToFlushOutXBuffer(timeout))  return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSPIEPAPERDISPLAYSSD1681::SendData(XBYTE data)
* @brief      Send data
* @ingroup    DATAIO
* 
* @param[in]  data : Data value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSPIEPAPERDISPLAYSSD1681::SendData(XBYTE data)
{
  return SendData(&data, 1);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSPIEPAPERDISPLAYSSD1681::SendData(XBYTE* data, int size)
* @brief      Send data
* @ingroup    DATAIO
* 
* @param[in]  data : Data buffer to use.
* @param[in]  size : Size value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSPIEPAPERDISPLAYSSD1681::SendData(XBYTE* data, int size)
{
  GEN_DIOGPIO.SetValue(GetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_DC), true);

  if(!diostream->Write(data, size))               return false;
  if(!diostream->WaitToFlushOutXBuffer(timeout))  return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOSPIEPAPERDISPLAYSSD1681::MapPixel(int x, int y, int& nativex, int& nativey)
* @brief      Map pixel
* @ingroup    DATAIO
* 
* @param[in]  x : X coordinate.
* @param[in]  y : Y coordinate.
* @param[out] nativex : Native x coordinate.
* @param[out] nativey : Native y coordinate.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOSPIEPAPERDISPLAYSSD1681::MapPixel(int x, int y, int& nativex, int& nativey)
{
  switch(rotation)
    {
      case DIOSPIEPAPERDISPLAYSSD1681_ROTATION_90  : nativex = ((int)nativewidth  - 1) - y;
                                                    nativey = x;
                                                    break;

      case DIOSPIEPAPERDISPLAYSSD1681_ROTATION_180 : nativex = ((int)nativewidth  - 1) - x;
                                                    nativey = ((int)nativeheight - 1) - y;
                                                    break;

      case DIOSPIEPAPERDISPLAYSSD1681_ROTATION_270 : nativex = y;
                                                    nativey = ((int)nativeheight - 1) - x;
                                                    break;

      default                                     : nativex = x;
                                                    nativey = y;
                                                    break;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOSPIEPAPERDISPLAYSSD1681::SampleBusy(int milliseconds)
* @brief      Sample busy
* @ingroup    DATAIO
*
* @param[in]  milliseconds : Milliseconds value.
*
* @return     bool : true if the condition is met; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSPIEPAPERDISPLAYSSD1681::SampleBusy(int milliseconds)
{
  int  waited = 0;
  bool seen   = false;

  if(GetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_BUSY) == DIOGPIO_ID_NOTDEFINED) return false;

  while(waited < milliseconds)
    {
      if(GEN_DIOGPIO.GetValue(GetGPIOEntryID(DIODISPLAYDEVICE_INDEX_GPIOENTRYID_BUSY)))
        {
          seen = true;
          busyhighsamples++;
        }

      GEN_XSLEEP.MilliSeconds(1);
      waited++;
    }

  return seen;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOSPIEPAPERDISPLAYSSD1681::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOSPIEPAPERDISPLAYSSD1681::Clean()
{
  rotation         = DIOSPIEPAPERDISPLAYSSD1681_ROTATION_0;
  nativewidth      = 0;
  nativeheight     = 0;
  busyroseonreset  = false;
  busyroseoninit   = false;
  busyhighsamples  = 0;
  resetwentlow     = false;
}
