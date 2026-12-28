/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOMPSSE.cpp
* 
* @class      DIOMPSSE
* @brief      Data Input/Output Multi-Protocol Synchronous Serial Engine (MPSSE) class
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

#include <string.h>

#include "DIOMPSSE.h"

#include "XFactory.h"
#include "XThread.h"
#include "XTimer.h"

#include "DIOFactory.h"
#include "DIOStreamConfig.h"
#include "DIOStreamDeviceUSB.h"
#include "DIOStreamUSBConfig.h"
#include "DIOStreamUSBLocalEnumDevices.h"
#include "DIOStreamUSB.h"
#include "DIOStream.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

DIOMPSSE* GEN_DIOMPSSE_SHARED = NULL;


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOMPSSE::DIOMPSSE()
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOMPSSE::DIOMPSSE()
{
  Clean();

  dioenumUSBdevices  = (DIOSTREAMUSBLOCALENUMDEVICES*)GEN_DIOFACTORY.CreateStreamEnumDevices(DIOSTREAMENUMTYPE_USB_LOCAL);
  if(dioenumUSBdevices)  diostreamUSBcfg = GEN_NEW DIOSTREAMUSBCONFIG();

  xmutex = GEN_XFACTORY.Create_Mutex();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOMPSSE::~DIOMPSSE()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOMPSSE::~DIOMPSSE()
{
  Close();

  if(dioenumUSBdevices) GEN_DIOFACTORY.DeleteStreamEnumDevices(dioenumUSBdevices);

  if(diostreamUSBcfg)   GEN_DELETE diostreamUSBcfg;

  if(xmutex) GEN_XFACTORY.Delete_Mutex(xmutex);

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOMPSSE_CHIP_TYPE DIOMPSSE::GetChipType()
* @brief      Get chip type
* @ingroup    DATAIO
* 
* @return     DIOMPSSE_CHIP_TYPE : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOMPSSE_CHIP_TYPE DIOMPSSE::GetChipType()
{
  return chiptype;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XCHAR* DIOMPSSE::GetChipTypeName()
* @brief      Get chip type name
* @ingroup    DATAIO
* 
* @return     XCHAR* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XCHAR* DIOMPSSE::GetChipTypeName()
{
  switch(chiptype)
    {
      case DIOMPSSE_CHIP_TYPE_AM       :  return NL("AM");
      case DIOMPSSE_CHIP_TYPE_BM       :  return NL("BM");
      case DIOMPSSE_CHIP_TYPE_2232C    :  return NL("2232C");
      case DIOMPSSE_CHIP_TYPE_R        :  return NL("R");
      case DIOMPSSE_CHIP_TYPE_2232H    :  return NL("2232H");
      case DIOMPSSE_CHIP_TYPE_4232H    :  return NL("4232H");
      case DIOMPSSE_CHIP_TYPE_232H     :  return NL("232H");
                            default    :  return NL("Unknown");
    }

  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMPSSE::Open(int index)
* @brief      Open
* @ingroup    DATAIO
* 
* @param[in]  index : Index value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::Open(int index)
{
  if(isopen) return true;

  if(!SelectDevice(index, NULL)) return false;
  if(!OpenUSBRaw())              return false;
  if(!InitMPSSE())
    {
      Close();
      return false;
    }

  isopen = true;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMPSSE::Open(XSTRING* localdevicename)
* @brief      Open
* @ingroup    DATAIO
* 
* @param[in]  localdevicename : Localdevicename to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::Open(XSTRING* localdevicename)
{
  if(isopen) return true;

  if(!SelectDevice(-1, localdevicename)) return false;
  if(!OpenUSBRaw())                      return false;
  if(!InitMPSSE())
    {
      Close();
      return false;
    }

  isopen = true;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMPSSE::IsOpen()
* @brief      Is open
* @ingroup    DATAIO
* 
* @return     bool : true if the condition is met; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::IsOpen()
{
  return isopen;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMPSSE::Reset()
* @brief      Reset
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::Reset()
{
  if(!ControlOut(DIOMPSSE_SIO_RESET_REQUEST, DIOMPSSE_SIO_RESET_SIO, 1)) return false;
  if(!ControlOut(DIOMPSSE_SIO_RESET_REQUEST, DIOMPSSE_SIO_RESET_PURGE_RX, 1)) return false;
  if(!ControlOut(DIOMPSSE_SIO_RESET_REQUEST, DIOMPSSE_SIO_RESET_PURGE_TX, 1)) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMPSSE::Close()
* @brief      Close
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::Close()
{
  if(diostreamusb)
    {
      if(isopen)
        {
          SetPins(0x00, 0x00);
          ControlOut(DIOMPSSE_SIO_SET_BITMODE_REQUEST, 0x0000, 1);
        }

      diostreamusb->ReleaseInterface(0);
      diostreamusb->Close();
      GEN_DIOFACTORY.DeleteStreamIO(diostreamusb);
      diostreamusb = NULL;
    }

  isopen        = false;
  protocol      = DIOMPSSE_PROTOCOL_NONE;
  acquirecount  = 0;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMPSSE::Acquire(DIOMPSSE_PROTOCOL protocol, XSTRING* localdevicename)
* @brief      Acquire
* @ingroup    DATAIO
* 
* @param[in]  protocol : Protocol value.
* @param[in]  localdevicename : Localdevicename to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::Acquire(DIOMPSSE_PROTOCOL protocol, XSTRING* localdevicename)
{
  if(xmutex) xmutex->Lock();

  if(this->protocol != DIOMPSSE_PROTOCOL_NONE && this->protocol != protocol)
    {
      if(xmutex) xmutex->UnLock();
      return false;
    }

  if(!isopen)
    {
      if(!Open(localdevicename))
        {
          if(xmutex) xmutex->UnLock();
          return false;
        }
    }

  this->protocol = protocol;
  acquirecount++;

  if(xmutex) xmutex->UnLock();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMPSSE::Release(DIOMPSSE_PROTOCOL protocol)
* @brief      Release
* @ingroup    DATAIO
* 
* @param[in]  protocol : Protocol value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::Release(DIOMPSSE_PROTOCOL protocol)
{
  if(xmutex) xmutex->Lock();

  if(this->protocol != protocol)
    {
      if(xmutex) xmutex->UnLock();
      return false;
    }

  if(acquirecount > 0) acquirecount--;

  if(!acquirecount)
    {
      Close();
    }

  if(xmutex) xmutex->UnLock();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOMPSSE::DestroySharedIfIdle()
* @brief      Destroy shared if idle
* @ingroup    DATAIO
*
* @return     bool : true if the shared instance is idle or already absent.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::DestroySharedIfIdle()
{
  DIOMPSSE* shared = GEN_DIOMPSSE_SHARED;
  bool      idle   = false;

  if(!shared) return true;

  if(shared->xmutex) shared->xmutex->Lock();

  idle = ((!shared->acquirecount) && (!shared->isopen));

  if(shared->xmutex) shared->xmutex->UnLock();

  if(!idle) return false;

  if(GEN_DIOMPSSE_SHARED == shared)
    {
      GEN_DIOMPSSE_SHARED = NULL;
      GEN_DELETE shared;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMPSSE::ConfigureI2C(XDWORD clockhz)
* @brief      Configure I2C
* @ingroup    DATAIO
* 
* @param[in]  clockhz : Clockhz value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::ConfigureI2C(XDWORD clockhz)
{
  XBYTE commands[16];
  int   n = 0;

  if(!isopen) return false;
  if(!clockhz) clockhz = DIOMPSSE_I2C_CLOCK_DEFAULT;

  commands[n++] = 0x8A;
  commands[n++] = 0x97;
  commands[n++] = 0x8C;
  commands[n++] = 0x9E;
  commands[n++] = 0x07;
  commands[n++] = 0x00;

  commands[n++] = 0x85;

  if(!WriteMPSSE(commands, n)) return false;
  if(!SetI2CClock(clockhz))    return false;

  return SetPins(0xFF, 0xFB);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMPSSE::I2CWrite(int address, XBYTE* buffer, XDWORD size)
* @brief      I2C write
* @ingroup    DATAIO
* 
* @param[in]  address : Address value.
* @param[in]  buffer : Buffer to use.
* @param[in]  size : Size value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::I2CWrite(int address, XBYTE* buffer, XDWORD size)
{
  bool ack = false;

  if(!isopen) return false;
  if(!I2CStart()) return false;
  if(!I2CWriteByte((XBYTE)((address << 1) & 0xFE), ack) || !ack)
    {
      I2CStop();
      return false;
    }

  for(XDWORD c=0; c<size; c++)
    {
      if(!I2CWriteByte(buffer[c], ack) || !ack)
        {
          I2CStop();
          return false;
        }
    }

  return I2CStop();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMPSSE::I2CRead(int address, XBYTE* buffer, XDWORD size)
* @brief      I2C read
* @ingroup    DATAIO
* 
* @param[in]  address : Address value.
* @param[in]  buffer : Buffer to use.
* @param[in]  size : Size value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::I2CRead(int address, XBYTE* buffer, XDWORD size)
{
  bool  ack = false;
  XBYTE commands[8];
  int   n;

  if(!isopen) return false;
  if(!buffer) return false;

  if(!I2CStart()) return false;
  if(!I2CWriteByte((XBYTE)(((address << 1) & 0xFE) | 0x01), ack) || !ack)
    {
      I2CStop();
      return false;
    }

  for(XDWORD c=0; c<size; c++)
    {
      if(!I2CReadByte(buffer[c], (c != (size - 1))))
        {
          I2CStop();
          return false;
        }
    }

  return I2CStop();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMPSSE::ConfigureSPI(XBYTE mode, XDWORD clockhz, XBYTE nbitsword)
* @brief      Configure SPI
* @ingroup    DATAIO
* 
* @param[in]  mode : Mode value.
* @param[in]  clockhz : Clockhz value.
* @param[in]  nbitsword : Nbitsword value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::ConfigureSPI(XBYTE mode, XDWORD clockhz, XBYTE nbitsword)
{
  XBYTE commands[8];
  int   n = 0;

  if(!isopen) return false;
  if(nbitsword && (nbitsword != 8)) return false;

  spimode = mode & 0x03;

  if(!clockhz) clockhz = 1000000;
  if(clockhz > DIOMPSSE_SPI_CLOCK_MAX) clockhz = DIOMPSSE_SPI_CLOCK_MAX;

  commands[n++] = 0x8A;
  commands[n++] = 0x97;
  commands[n++] = 0x8D;
  commands[n++] = 0x9E;
  commands[n++] = 0x00;
  commands[n++] = 0x00;

  if(!WriteMPSSE(commands, n)) return false;
  if(!SetClock(clockhz))       return false;

  pindir    = (XBYTE)(0x0B | gpiodir);
  pinstater = (XBYTE)(0x08 | gpiovalue);
  if(spimode & 0x02) pinstater |= 0x01;

  return SetPins(pinstater, pindir);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMPSSE::SPITransfer(XBYTE* bufferread, XBYTE* bufferwrite, XDWORD size)
* @brief      SPI transfer
* @ingroup    DATAIO
* 
* @param[in]  bufferread : Bufferread pointer to use.
* @param[in]  bufferwrite : Bufferwrite pointer to use.
* @param[in]  size : Size value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::SPITransfer(XBYTE* bufferread, XBYTE* bufferwrite, XDWORD size)
{
  XBYTE* commands;
  XDWORD commandsize;
  XDWORD offset;
  XDWORD chunk;
  XBYTE  opcode = 0x31;
  bool   status = false;

  if(!isopen) return false;
  if(!size)   return true;

  if(xmutex) xmutex->Lock();

  switch(spimode)
    {
      case 0  :
      case 3  : opcode = 0x31; break;
      case 1  :
      case 2  : opcode = 0x34; break;
    }

  pinstater &= (XBYTE)~0x08;
  if(!SetPins(pinstater, pindir))
    {
      if(xmutex) xmutex->UnLock();
      return false;
    }

  status  = true;
  offset  = 0;

  while(status && (offset < size))
    {
      chunk = size - offset;
      if(chunk > DIOMPSSE_SPI_MAXTRANSFER) chunk = DIOMPSSE_SPI_MAXTRANSFER;

      commandsize = 3 + chunk + 1;
      commands = GEN_NEW XBYTE[commandsize];
      if(!commands)
        {
          status = false;
          break;
        }

      commands[0] = opcode;
      commands[1] = (XBYTE)((chunk - 1) & 0xFF);
      commands[2] = (XBYTE)(((chunk - 1) >> 8) & 0xFF);

      for(XDWORD c=0; c<chunk; c++)
        {
          commands[3 + c] = bufferwrite ? bufferwrite[offset + c] : 0x00;
        }

      commands[3 + chunk] = 0x87;

      if(WriteMPSSE(commands, commandsize))
        {
          XBYTE*  readtarget = bufferread ? &bufferread[offset] : NULL;
          XBYTE   discard[DIOMPSSE_SPI_MAXTRANSFER];

          if(!readtarget) readtarget = discard;

          status = ReadMPSSE(readtarget, chunk, 3000);
          if(!status) DrainInput();
        }
       else
        {
          status = false;
        }

      GEN_DELETE_ARRAY commands;

      offset += chunk;
    }

  pinstater |= 0x08;
  SetPins(pinstater, pindir);

  if(xmutex) xmutex->UnLock();

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOMPSSE::SetADBUSGPIO(XBYTE pin, bool value)
* @brief      Set ADBUS GPIO
* @ingroup    DATAIO
*
* @param[in]  pin : ADBUS pin, 4 to 7.
* @param[in]  value : Pin value.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::SetADBUSGPIO(XBYTE pin, bool value)
{
  XBYTE mask = 0;

  if((pin < 4) || (pin > 7)) return false;

  mask = (XBYTE)(1 << pin);

  if(xmutex) xmutex->Lock();

  gpiodir |= mask;
  if(value) gpiovalue |= mask;
   else     gpiovalue &= (XBYTE)~mask;

  if(isopen)
    {
      pindir |= mask;
      if(value) pinstater |= mask;
       else     pinstater &= (XBYTE)~mask;

      if(!SetPins(pinstater, pindir))
        {
          if(xmutex) xmutex->UnLock();
          return false;
        }
    }

  if(xmutex) xmutex->UnLock();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOMPSSE::SetADBUSGPIODirection(XBYTE pin, bool output)
* @brief      Set ADBUS GPIO direction
* @ingroup    DATAIO
*
* @param[in]  pin : ADBUS pin, 4 to 7.
* @param[in]  output : true if the pin is an output.
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::SetADBUSGPIODirection(XBYTE pin, bool output)
{
  XBYTE mask = 0;

  if((pin < 4) || (pin > 7)) return false;

  mask = (XBYTE)(1 << pin);

  if(xmutex) xmutex->Lock();

  if(output) gpiodir |= mask;
   else      gpiodir &= (XBYTE)~mask;

  if(isopen)
    {
      if(output) pindir |= mask;
       else      pindir &= (XBYTE)~mask;

      if(!SetPins(pinstater, pindir))
        {
          if(xmutex) xmutex->UnLock();
          return false;
        }
    }

  if(xmutex) xmutex->UnLock();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOMPSSE::GetADBUSGPIO(XBYTE pin)
* @brief      Get ADBUS GPIO
* @ingroup    DATAIO
*
* @param[in]  pin : ADBUS pin, 4 to 7.
*
* @return     bool : true if the pin is high.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::GetADBUSGPIO(XBYTE pin)
{
  XBYTE commands[2];
  XBYTE value = 0;
  bool  status = false;

  if((pin < 4) || (pin > 7)) return false;
  if(!isopen)                return false;

  if(xmutex) xmutex->Lock();

  DrainInput();

  commands[0] = 0x81;
  commands[1] = 0x87;

  if(WriteMPSSE(commands, 2))
    {
      if(ReadMPSSE(&value, 1, 1000)) status = true;
    }

  if(xmutex) xmutex->UnLock();

  if(!status) return false;

  return (value & (1 << pin)) ? true : false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMPSSE::IsCableName(XSTRING* localdevicename)
* @brief      Is cable name
* @ingroup    DATAIO
* 
* @param[in]  localdevicename : Localdevicename to use.
* 
* @return     bool : true if the condition is met; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::IsCableName(XSTRING* localdevicename)
{
  if(!localdevicename)        return false;
  if(localdevicename->IsEmpty()) return false;

  if(localdevicename->Find(NL("/dev/i2c-"), true) != XSTRING_NOTFOUND)   return false;
  if(localdevicename->Find(NL("/dev/spidev"), true) != XSTRING_NOTFOUND) return false;
  if(localdevicename->Find(NL("/dev/spi"), true) != XSTRING_NOTFOUND)    return false;
  if(localdevicename->Find(NL("spi"), true) == 0)                        return false;

  if(!localdevicename->Compare(NL("C232HM"), true))            return true;
  if(!localdevicename->Compare(NL("C232HM-EDHSL-0"), true))    return true;
  if(!localdevicename->Compare(NL("MPSSE"), true))             return true;
  if(localdevicename->Find(NL("MPSSE:"), true) == 0)           return true;

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMPSSE::EnumDevices()
* @brief      Enum devices
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::EnumDevices()
{
  if(!dioenumUSBdevices) return false;

  if(!dioenumUSBdevices->Search()) return false;

  XVECTOR<DIOSTREAMDEVICE*>* devices = dioenumUSBdevices->GetDevices();
  if(!devices)            return false;
  if(devices->IsEmpty())  return false;

  DIOSTREAMDEVICEUSB* device;
  int                 index = 0;

  do{ device = (DIOSTREAMDEVICEUSB*)devices->Get(index);
      if(device)
        {
          if((device->GetVendorID() == 0x403) &&  ((device->GetProductID() == 0x6001) ||
                                                   (device->GetProductID() == 0x6010) ||
                                                   (device->GetProductID() == 0x6011) ||
                                                   (device->GetProductID() == 0x6014)))
            {
              index++;
            }
           else
            {
              devices->Delete(device);
              GEN_DELETE device;
            }
        }

    } while(device);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMPSSE::SelectDevice(int index, XSTRING* localdevicename)
* @brief      Select device
* @ingroup    DATAIO
* 
* @param[in]  index : Index value.
* @param[in]  localdevicename : Localdevicename to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::SelectDevice(int index, XSTRING* localdevicename)
{
  XVECTOR<DIOSTREAMDEVICE*>* devices;
  DIOSTREAMDEVICEUSB*        device;
  DIOSTREAMDEVICEUSB*        selected = NULL;
  int                        found = 0;
  XSTRING                    serial;

  if(!EnumDevices()) return false;

  devices = dioenumUSBdevices->GetDevices();
  if(!devices)           return false;
  if(devices->IsEmpty()) return false;

  if(localdevicename && (localdevicename->Find(NL("MPSSE:"), true) == 0))
    {
      serial = localdevicename->Get();
      serial.DeleteCharacters(0, 6);
    }

  for(int c=0; c<(int)devices->GetSize(); c++)
    {
      device = (DIOSTREAMDEVICEUSB*)devices->Get(c);
      if(!device) continue;

      if(device->GetDescriptor()->GetBCDDevice() != 0x900) continue;

      if(!serial.IsEmpty())
        {
          if(device->GetSerialString()->Compare(serial.Get(), true)) continue;
        }

      if(device->GetResource()->Find(NL("/dev/bus/usb/"), true) != XSTRING_NOTFOUND)
        {
          selected = device;
        }
       else if(!selected)
        {
          selected = device;
        }

      found++;
    }

  if(index >= 0)
    {
      selected = NULL;
      found    = 0;
      for(int c=0; c<(int)devices->GetSize(); c++)
        {
          device = (DIOSTREAMDEVICEUSB*)devices->Get(c);
          if(!device) continue;
          if(device->GetDescriptor()->GetBCDDevice() != 0x900) continue;
          if(found == index)
            {
              selected = device;
              break;
            }
          found++;
        }
    }

  if(!selected) return false;

  if((index < 0) && localdevicename && !localdevicename->Compare(NL("MPSSE"), true))
    {
      int ft232hcount = 0;
      for(int c=0; c<(int)devices->GetSize(); c++)
        {
          device = (DIOSTREAMDEVICEUSB*)devices->Get(c);
          if(device && (device->GetDescriptor()->GetBCDDevice() == 0x900))
            {
              if(device->GetResource()->Find(NL("/dev/bus/usb/"), true) != XSTRING_NOTFOUND) ft232hcount++;
               else if(device->GetResource()->Find(NL("/dev/bus/"), true) == XSTRING_NOTFOUND) ft232hcount++;
            }
        }

      if(ft232hcount > 1) return false;
    }

  USBdevice = selected;

  switch(USBdevice->GetDescriptor()->GetBCDDevice())
    {
      case 0x200  : if(USBdevice->GetDescriptor()->GetSerialNumber() == 0) chiptype = DIOMPSSE_CHIP_TYPE_BM;
                    break;

      case 0x400  : chiptype = DIOMPSSE_CHIP_TYPE_BM;                                         break;
      case 0x500  : chiptype = DIOMPSSE_CHIP_TYPE_2232C;                                      break;
      case 0x600  : chiptype = DIOMPSSE_CHIP_TYPE_R;                                          break;
      case 0x700  : chiptype = DIOMPSSE_CHIP_TYPE_2232H;                                      break;
      case 0x800  : chiptype = DIOMPSSE_CHIP_TYPE_4232H;                                      break;
      case 0x900  : chiptype = DIOMPSSE_CHIP_TYPE_232H;                                       break;

          default : chiptype = DIOMPSSE_CHIP_TYPE_UNKNOWN;                                    break;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMPSSE::OpenUSBRaw()
* @brief      Open USB raw
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::OpenUSBRaw()
{
  if(!USBdevice)        return false;
  if(!diostreamUSBcfg)  return false;

  diostreamUSBcfg->SetVendorID(USBdevice->GetVendorID());
  diostreamUSBcfg->SetProductID(USBdevice->GetProductID());
  diostreamUSBcfg->GetResource()->Set((*USBdevice->GetResource()));
  diostreamUSBcfg->SetRawMode(true);

  if(diostreamusb)
    {
      diostreamusb->Close();
      GEN_DIOFACTORY.DeleteStreamIO(diostreamusb);
      diostreamusb = NULL;
    }

  diostreamusb = (DIOSTREAMUSB*)GEN_DIOFACTORY.CreateStreamIO(diostreamUSBcfg);
  if(!diostreamusb) return false;

  diostreamusb->SetConfig(diostreamUSBcfg);
  diostreamusb->SetRawMode(true);

  if(!diostreamusb->Open())
    {
      GEN_DIOFACTORY.DeleteStreamIO(diostreamusb);
      diostreamusb = NULL;
      return false;
    }

  if(!diostreamusb->ClaimInterface(0))
    {
      diostreamusb->Close();
      GEN_DIOFACTORY.DeleteStreamIO(diostreamusb);
      diostreamusb = NULL;
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMPSSE::InitMPSSE()
* @brief      Init MPSSE
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::InitMPSSE()
{
  if(!Reset())                                                                    return false;
  if(!ControlOut(DIOMPSSE_SIO_SET_LATENCY_TIMER_REQUEST, 1, 1))                    return false;
  if(!ControlOut(DIOMPSSE_SIO_SET_BITMODE_REQUEST, 0x0000, 1))                     return false;
  if(!ControlOut(DIOMPSSE_SIO_SET_BITMODE_REQUEST, (XWORD)(DIOMPSSE_BITMODE_MPSSE << 8), 1)) return false;

  for(int attempt=0; attempt<5; attempt++)
    {
      DrainInput();

      if(CheckSync()) return true;

      DrainInput();
      Reset();
      ControlOut(DIOMPSSE_SIO_SET_BITMODE_REQUEST, 0x0000, 1);
      ControlOut(DIOMPSSE_SIO_SET_BITMODE_REQUEST, (XWORD)(DIOMPSSE_BITMODE_MPSSE << 8), 1);
    }

  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMPSSE::CheckSync()
* @brief      Check sync
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::CheckSync()
{
  XBYTE command = 0xAA;
  XBYTE response[2];

  if(!WriteMPSSE(&command, 1)) return false;
  if(!ReadMPSSE(response, 2, 1000)) return false;
  if((response[0] != 0xFA) || (response[1] != 0xAA)) return false;

  command = 0xAB;
  if(!WriteMPSSE(&command, 1)) return false;
  if(!ReadMPSSE(response, 2, 1000)) return false;
  if((response[0] != 0xFA) || (response[1] != 0xAB)) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMPSSE::ControlOut(XBYTE request, XWORD value, XWORD index)
* @brief      Control out
* @ingroup    DATAIO
* 
* @param[in]  request : Request value.
* @param[in]  value : Value value.
* @param[in]  index : Index value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::ControlOut(XBYTE request, XWORD value, XWORD index)
{
  if(!diostreamusb) return false;

  return (diostreamusb->ControlTransfer(DIOMPSSE_REQUESTTYPE_OUT, request, value, index, NULL, 0, 1000) >= 0);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMPSSE::WriteMPSSE(XBYTE* buffer, XDWORD size)
* @brief      Write MPSSE
* @ingroup    DATAIO
* 
* @param[in]  buffer : Buffer to use.
* @param[in]  size : Size value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::WriteMPSSE(XBYTE* buffer, XDWORD size)
{
  int written;

  if(!diostreamusb) return false;
  if(!buffer)       return false;

  written = diostreamusb->BulkWrite(diostreamusb->GetBulkOutEndpoint(), buffer, size, 1000);
  if(written != (int)size) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMPSSE::ReadRawPacket(XBYTE* buffer, XDWORD size, int& nread, int timeout)
* @brief      Read raw packet
* @ingroup    DATAIO
* 
* @param[in]  buffer : Buffer to use.
* @param[in]  size : Size value.
* @param[out] nread : Nread value.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::ReadRawPacket(XBYTE* buffer, XDWORD size, int& nread, int timeout)
{
  if(!diostreamusb) return false;

  nread = diostreamusb->BulkRead(diostreamusb->GetBulkInEndpoint(), buffer, size, timeout);
  if(nread < 0) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMPSSE::ReadMPSSE(XBYTE* buffer, XDWORD size, int timeout)
* @brief      Read MPSSE
* @ingroup    DATAIO
* 
* @param[in]  buffer : Buffer to use.
* @param[in]  size : Size value.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::ReadMPSSE(XBYTE* buffer, XDWORD size, int timeout)
{
  XBYTE* raw;
  XDWORD rawsize;
  XDWORD copied = 0;
  XWORD  packetsize;
  XTIMER xtimer;

  if(!buffer) return false;
  if(!size)   return true;

  packetsize = diostreamusb ? diostreamusb->GetBulkMaxPacketSize() : 512;
  if(packetsize < 64) packetsize = 64;

  rawsize = size + ((size / (packetsize - 2)) + 4) * 2 + packetsize;
  raw = GEN_NEW XBYTE[rawsize];
  if(!raw) return false;

  xtimer.Reset();

  while(copied < size)
    {
      int nread = 0;
      if(!ReadRawPacket(raw, rawsize, nread, 50)) nread = 0;

      if(nread > 2)
        {
          int offset = 0;
          while((offset < nread) && (copied < size))
            {
              int chunk = packetsize;
              if((offset + chunk) > nread) chunk = nread - offset;
              if(chunk > 2)
                {
                  int payload = chunk - 2;
                  if((copied + payload) > size) payload = (int)(size - copied);
                  memcpy(&buffer[copied], &raw[offset + 2], payload);
                  copied += payload;
                }
              offset += chunk;
            }
        }

      if(copied >= size) break;
      if((int)xtimer.GetMeasureMilliSeconds() > timeout)
        {
          GEN_DELETE_ARRAY raw;
          return false;
        }
    }

  GEN_DELETE_ARRAY raw;

  return (copied == size);
}


/**-------------------------------------------------------------------------------------------------------------------
*
* @fn         bool DIOMPSSE::DrainInput()
* @brief      Drain input
* @ingroup    DATAIO
*
* @return     bool : true if the operation is successful; otherwise false.
*
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::DrainInput()
{
  XBYTE raw[512];
  int   nread;

  if(!diostreamusb) return false;

  for(int c=0; c<64; c++)
    {
      nread = 0;
      if(!ReadRawPacket(raw, sizeof(raw), nread, 20)) return false;
      if(nread <= 2) return true;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMPSSE::SetClock(XDWORD clockhz)
* @brief      Set clock
* @ingroup    DATAIO
* 
* @param[in]  clockhz : Clockhz value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::SetClock(XDWORD clockhz)
{
  XBYTE commands[3];
  XWORD divisor = ClockDivisor(clockhz);

  commands[0] = 0x86;
  commands[1] = (XBYTE)(divisor & 0xFF);
  commands[2] = (XBYTE)((divisor >> 8) & 0xFF);

  return WriteMPSSE(commands, 3);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMPSSE::SetI2CClock(XDWORD clockhz)
* @brief      Set I2C clock
* @ingroup    DATAIO
* 
* @param[in]  clockhz : Clockhz value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::SetI2CClock(XDWORD clockhz)
{
  XBYTE commands[3];
  XWORD divisor = I2CClockDivisor(clockhz);

  commands[0] = 0x86;
  commands[1] = (XBYTE)(divisor & 0xFF);
  commands[2] = (XBYTE)((divisor >> 8) & 0xFF);

  return WriteMPSSE(commands, 3);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMPSSE::SetPins(XBYTE value, XBYTE direction)
* @brief      Set pins
* @ingroup    DATAIO
* 
* @param[in]  value : Value value.
* @param[in]  direction : Direction value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::SetPins(XBYTE value, XBYTE direction)
{
  XBYTE commands[3];

  pinstater = value;
  pindir    = direction;

  commands[0] = 0x80;
  commands[1] = value;
  commands[2] = direction;

  return WriteMPSSE(commands, 3);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMPSSE::I2CStart()
* @brief      I2C start
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::I2CStart()
{
  XBYTE commands[24];
  int   n = 0;

  for(int c=0; c<4; c++)
    {
      commands[n++] = 0x80;
      commands[n++] = 0xFD;
      commands[n++] = 0xFB;
    }

  for(int c=0; c<4; c++)
    {
      commands[n++] = 0x80;
      commands[n++] = 0xFC;
      commands[n++] = 0xFB;
    }

  pinstater = 0xFC;
  pindir    = 0xFB;

  return WriteMPSSE(commands, n);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMPSSE::I2CStop()
* @brief      I2C stop
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::I2CStop()
{
  XBYTE commands[36];
  int   n = 0;

  for(int c=0; c<4; c++)
    {
      commands[n++] = 0x80;
      commands[n++] = 0xFC;
      commands[n++] = 0xFB;
    }

  for(int c=0; c<4; c++)
    {
      commands[n++] = 0x80;
      commands[n++] = 0xFD;
      commands[n++] = 0xFB;
    }

  for(int c=0; c<4; c++)
    {
      commands[n++] = 0x80;
      commands[n++] = 0xFF;
      commands[n++] = 0xFB;
    }

  pinstater = 0xFF;
  pindir    = 0xFB;

  return WriteMPSSE(commands, n);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMPSSE::I2CWriteByte(XBYTE data, bool& ack)
* @brief      I2C write byte
* @ingroup    DATAIO
* 
* @param[in]  data : Data buffer to use.
* @param[out] ack : Ack value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::I2CWriteByte(XBYTE data, bool& ack)
{
  XBYTE commands[10];
  XBYTE response = 0xFF;
  int   n = 0;

  commands[n++] = 0x11;
  commands[n++] = 0x00;
  commands[n++] = 0x00;
  commands[n++] = data;
  commands[n++] = 0x80;
  commands[n++] = 0xFE;
  commands[n++] = 0xFB;
  commands[n++] = 0x22;
  commands[n++] = 0x00;
  commands[n++] = 0x87;

  if(!WriteMPSSE(commands, n))       return false;
  if(!ReadMPSSE(&response, 1, 1000)) return false;

  ack = ((response & 0x01) == 0);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOMPSSE::I2CReadByte(XBYTE& data, bool ack)
* @brief      I2C read byte
* @ingroup    DATAIO
* 
* @param[out] data : Data value.
* @param[in]  ack : Ack value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOMPSSE::I2CReadByte(XBYTE& data, bool ack)
{
  XBYTE commands[10];
  int   n = 0;

  commands[n++] = 0x20;
  commands[n++] = 0x00;
  commands[n++] = 0x00;
  commands[n++] = 0x13;
  commands[n++] = 0x00;
  commands[n++] = ack ? 0x00 : 0xFF;
  commands[n++] = 0x80;
  commands[n++] = 0xFE;
  commands[n++] = 0xFB;
  commands[n++] = 0x87;

  if(!WriteMPSSE(commands, n))   return false;
  if(!ReadMPSSE(&data, 1, 1000)) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XWORD DIOMPSSE::ClockDivisor(XDWORD clockhz)
* @brief      Clock divisor
* @ingroup    DATAIO
* 
* @param[in]  clockhz : Clockhz value.
* 
* @return     XWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XWORD DIOMPSSE::ClockDivisor(XDWORD clockhz)
{
  XDWORD divisor;

  if(!clockhz) clockhz = 100000;
  if(clockhz > DIOMPSSE_SPI_CLOCK_MAX) clockhz = DIOMPSSE_SPI_CLOCK_MAX;

  divisor = (DIOMPSSE_SPI_CLOCK_MAX / clockhz);
  if(divisor) divisor -= 1;

  return (XWORD)divisor;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XWORD DIOMPSSE::I2CClockDivisor(XDWORD clockhz)
* @brief      I2C clock divisor
* @ingroup    DATAIO
* 
* @param[in]  clockhz : Clockhz value.
* 
* @return     XWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XWORD DIOMPSSE::I2CClockDivisor(XDWORD clockhz)
{
  XDWORD divisor;

  if(!clockhz) clockhz = DIOMPSSE_I2C_CLOCK_DEFAULT;

  divisor = (60000000 / (clockhz * 2));
  if(divisor) divisor -= 1;

  divisor = (divisor * 2) / 3;

  return (XWORD)divisor;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOMPSSE::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOMPSSE::Clean()
{
  chiptype          = DIOMPSSE_CHIP_TYPE_UNKNOWN;
  isopen            = false;
  protocol          = DIOMPSSE_PROTOCOL_NONE;
  acquirecount      = 0;

  dioenumUSBdevices = NULL;
  diostreamUSBcfg   = NULL;
  USBdevice         = NULL;
  diostreamusb      = NULL;

  pinstater         = 0;
  pindir            = 0;
  spimode           = 0;
  gpiodir           = 0;
  gpiovalue         = 0;
  xmutex            = NULL;
}
