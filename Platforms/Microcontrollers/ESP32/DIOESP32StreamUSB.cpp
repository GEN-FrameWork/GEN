/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOESP32StreamUSB.cpp
* 
* @class      DIOESP32STREAMUSB
* @brief      Data Input/Output ESP32 Stream USB class
* @ingroup    PLATFORM_ESP32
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

#ifdef DIO_STREAMUSB_ACTIVE

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOESP32StreamUSB.h"

#include <string.h>

#include "GEN_ESP32_Board.h"

#ifndef XESP32_HAL_HAS_USBSERIALJTAG
#error "DIOESP32STREAMUSB needs a chip with USB-Serial-JTAG"
#endif

#include "driver/usb_serial_jtag.h"

#include "XFactory.h"
#include "XThreadCollected.h"

#include "DIOStream_XEvent.h"
#include "DIOStreamUSBConfig.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32STREAMUSB::DIOESP32STREAMUSB() : DIOSTREAMUSB(), XFSMACHINE(0)
* @brief      Constructor of class
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  DIOSTREAMUSB : DIOSTREAMUSB value.
* @param[in]  0 : 0 value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32STREAMUSB::DIOESP32STREAMUSB() : DIOSTREAMUSB(), XFSMACHINE(0)
{
  Clean();

  AddState( DIOESP32USBFSMSTATE_NONE              ,
            DIOESP32USBFSMEVENT_CONNECTED         , DIOESP32USBFSMSTATE_CONNECTED          ,
            DIOESP32USBFSMEVENT_DISCONNECTING     , DIOESP32USBFSMSTATE_DISCONNECTING      ,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOESP32USBFSMSTATE_CONNECTED         ,
            DIOESP32USBFSMEVENT_WAITINGTOREAD     , DIOESP32USBFSMSTATE_WAITINGTOREAD      ,
            DIOESP32USBFSMEVENT_DISCONNECTING     , DIOESP32USBFSMSTATE_DISCONNECTING      ,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOESP32USBFSMSTATE_WAITINGTOREAD     ,
            DIOESP32USBFSMEVENT_CONNECTED         , DIOESP32USBFSMSTATE_CONNECTED          ,
            DIOESP32USBFSMEVENT_DISCONNECTING     , DIOESP32USBFSMSTATE_DISCONNECTING      ,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOESP32USBFSMSTATE_DISCONNECTING     ,
            DIOESP32USBFSMEVENT_CONNECTED         , DIOESP32USBFSMSTATE_CONNECTED          ,
            DIOESP32USBFSMEVENT_WAITINGTOREAD     , DIOESP32USBFSMSTATE_WAITINGTOREAD      ,
            XFSMACHINESTATE_EVENTDEFEND);

  threadconnection = CREATEXTHREAD(XTHREADGROUPID_DIOSTREAMUSB, NL("DIOESP32STREAMUSB::DIOESP32STREAMUSB"), ThreadConnection, (void*)this);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32STREAMUSB::~DIOESP32STREAMUSB()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32STREAMUSB::~DIOESP32STREAMUSB()
{
  Close();

  if(threadconnection) DELETEXTHREAD(XTHREADGROUPID_DIOSTREAMUSB, threadconnection);

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAMSTATUS DIOESP32STREAMUSB::GetStatus()
* @brief      Get status
* @ingroup    PLATFORM_ESP32
* 
* @return     DIOSTREAMSTATUS : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMSTATUS DIOESP32STREAMUSB::GetStatus()
{
  if(!config) return DIOSTREAMSTATUS_DISCONNECTED;

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMUSB::Open()
* @brief      Open the USB-Serial-JTAG port
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMUSB::Open()
{
  if(!config)           return false;
  if(!threadconnection) return false;
  if(!inbuffer)         return false;
  if(!outbuffer)        return false;
  if(isdriver)          return false;

  // Only the virtual serial port is available. Raw host transfers are not.
  if(IsRawMode() || config->IsRawMode()) return false;

  if(usb_serial_jtag_is_driver_installed()) return false;

  usb_serial_jtag_driver_config_t usbconfig;

  memset(&usbconfig, 0, sizeof(usbconfig));

  usbconfig.tx_buffer_size = DIOESP32STREAMUSB_DRIVERBUFFERSIZE;
  usbconfig.rx_buffer_size = DIOESP32STREAMUSB_DRIVERBUFFERSIZE;

  if(usb_serial_jtag_driver_install(&usbconfig) != ESP_OK) return false;

  isdriver = true;

  SetCurrentState(DIOESP32USBFSMSTATE_NONE);
  SetEvent(DIOESP32USBFSMEVENT_CONNECTED);

  status = DIOSTREAMSTATUS_CONNECTED;

  ResetXBuffers();
  ResetConnectionStatistics();

  if(!threadconnection->Ini())
    {
      Close();
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOESP32STREAMUSB::ReadDirect(XBYTE* buffer, XDWORD size)
* @brief      Read bytes from the USB driver
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  buffer : buffer value.
* @param[in]  size : size value.
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOESP32STREAMUSB::ReadDirect(XBYTE* buffer, XDWORD size)
{
  if(!isdriver) return 0;
  if(!buffer)   return 0;
  if(!size)     return 0;

  int br = usb_serial_jtag_read_bytes(buffer, size, 0);

  return (br > 0) ? (XDWORD)br : 0;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOESP32STREAMUSB::WriteDirect(XBYTE* buffer, XDWORD size)
* @brief      Write bytes to the USB driver
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  buffer : buffer value.
* @param[in]  size : size value.
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOESP32STREAMUSB::WriteDirect(XBYTE* buffer, XDWORD size)
{
  if(!isdriver) return 0;
  if(!buffer)   return 0;
  if(!size)     return 0;

  if(!usb_serial_jtag_is_connected()) return 0;

  if(size > DIOESP32STREAMUSB_CHUNKSIZE) size = DIOESP32STREAMUSB_CHUNKSIZE;

  int bw = usb_serial_jtag_write_bytes(buffer, size, 0);

  return (bw > 0) ? (XDWORD)bw : 0;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMUSB::Disconnect()
* @brief      Disconnect
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMUSB::Disconnect()
{
  if(!isdriver) return false;

  return SetEvent(DIOESP32USBFSMEVENT_DISCONNECTING);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMUSB::Close()
* @brief      Close the USB port
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMUSB::Close()
{
  if(!threadconnection) return false;

  threadconnection->End();

  ReleaseDriver();

  SetEvent(DIOESP32USBFSMEVENT_NONE);
  SetCurrentState(DIOESP32USBFSMSTATE_NONE);

  status = DIOSTREAMSTATUS_DISCONNECTED;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMUSB::CleanBuffers()
* @brief      Discard the buffered data
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMUSB::CleanBuffers()
{
  if(!isdriver) return false;

  ResetXBuffers();

  while(usb_serial_jtag_read_bytes(buffer, sizeof(buffer), 0) > 0) { }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMUSB::ClaimInterface(int interfaceindex)
* @brief      Claim a USB interface. Host mode is not supported
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  interfaceindex : interfaceindex value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMUSB::ClaimInterface(int interfaceindex)
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32STREAMUSB::ReleaseInterface(int interfaceindex)
* @brief      Release a USB interface. Host mode is not supported
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  interfaceindex : interfaceindex value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32STREAMUSB::ReleaseInterface(int interfaceindex)
{
  return false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOESP32STREAMUSB::ControlTransfer(XBYTE requesttype, XBYTE request, XWORD value, XWORD index, XBYTE* buffer, XWORD size, int timeout)
* @brief      USB control transfer. Host mode is not supported
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  requesttype : requesttype value.
* @param[in]  request : request value.
* @param[in]  value : value value.
* @param[in]  index : index value.
* @param[in]  buffer : buffer value.
* @param[in]  size : size value.
* @param[in]  timeout : timeout value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOESP32STREAMUSB::ControlTransfer(XBYTE requesttype, XBYTE request, XWORD value, XWORD index, XBYTE* buffer, XWORD size, int timeout)
{
  return -1;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOESP32STREAMUSB::BulkWrite(XBYTE endpoint, XBYTE* buffer, XDWORD size, int timeout)
* @brief      USB bulk write. Host mode is not supported
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  endpoint : endpoint value.
* @param[in]  buffer : buffer value.
* @param[in]  size : size value.
* @param[in]  timeout : timeout value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOESP32STREAMUSB::BulkWrite(XBYTE endpoint, XBYTE* buffer, XDWORD size, int timeout)
{
  return -1;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOESP32STREAMUSB::BulkRead(XBYTE endpoint, XBYTE* buffer, XDWORD size, int timeout)
* @brief      USB bulk read. Host mode is not supported
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  endpoint : endpoint value.
* @param[in]  buffer : buffer value.
* @param[in]  size : size value.
* @param[in]  timeout : timeout value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOESP32STREAMUSB::BulkRead(XBYTE endpoint, XBYTE* buffer, XDWORD size, int timeout)
{
  return -1;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32STREAMUSB::ReleaseDriver()
* @brief      Release the USB driver
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32STREAMUSB::ReleaseDriver()
{
  if(!isdriver) return;

  if(usb_serial_jtag_is_connected()) usb_serial_jtag_wait_tx_done(pdMS_TO_TICKS(100));

  usb_serial_jtag_driver_uninstall();

  isdriver = false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32STREAMUSB::ThreadConnection(void* param)
* @brief      Cooperative thread of the USB stream
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  param : param value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32STREAMUSB::ThreadConnection(void* param)
{
  DIOESP32STREAMUSB* diostream = (DIOESP32STREAMUSB*)param;
  if(!diostream) return;

  if(diostream->GetEvent() == DIOESP32USBFSMEVENT_NONE)
    {
      switch(diostream->GetCurrentState())
        {
          case DIOESP32USBFSMSTATE_NONE                     : break;
          case DIOESP32USBFSMSTATE_CONNECTED                : break;

          case DIOESP32USBFSMSTATE_WAITINGTOREAD            : { if(!diostream->isdriver) break;

                                                                if(!diostream->IsBlockRead() && !diostream->inbuffer->IsBlocked())
                                                                  {
                                                                    XDWORD br = diostream->ReadDirect(diostream->buffer, DIOESP32STREAMUSB_CHUNKSIZE);
                                                                    if(br) diostream->inbuffer->Add(diostream->buffer, br);
                                                                  }

                                                                if(!diostream->IsBlockWrite() && !diostream->outbuffer->IsBlocked())
                                                                  {
                                                                    XDWORD size = diostream->outbuffer->GetSize();
                                                                    if(size > DIOESP32STREAMUSB_CHUNKSIZE) size = DIOESP32STREAMUSB_CHUNKSIZE;

                                                                    if(size)
                                                                      {
                                                                        diostream->outbuffer->Get(diostream->buffer, (int)size, 0);

                                                                        XDWORD bw = diostream->WriteDirect(diostream->buffer, size);
                                                                        if(bw) diostream->outbuffer->Extract(NULL, 0, bw);
                                                                      }
                                                                  }
                                                              }
                                                              break;

          case DIOESP32USBFSMSTATE_DISCONNECTING            : break;
        }
    }
   else
    {
      if(diostream->GetEvent() < DIOESP32USB_LASTEVENT)
        {
          diostream->CheckTransition();

          switch(diostream->GetCurrentState())
            {
              case DIOESP32USBFSMSTATE_NONE                 : break;

              case DIOESP32USBFSMSTATE_CONNECTED            : { DIOSTREAM_XEVENT xevent(diostream, DIOSTREAM_XEVENT_TYPE_CONNECTED);

                                                                xevent.SetDIOStream(diostream);
                                                                diostream->PostEvent(&xevent);

                                                                diostream->SetEvent(DIOESP32USBFSMEVENT_WAITINGTOREAD);
                                                              }
                                                              break;

              case DIOESP32USBFSMSTATE_WAITINGTOREAD        : break;

              case DIOESP32USBFSMSTATE_DISCONNECTING        : { DIOSTREAM_XEVENT xevent(diostream, DIOSTREAM_XEVENT_TYPE_DISCONNECTED);

                                                                xevent.SetDIOStream(diostream);
                                                                diostream->PostEvent(&xevent);

                                                                diostream->threadconnection->Run(false);
                                                                diostream->status = DIOSTREAMSTATUS_DISCONNECTED;
                                                              }
                                                              break;
            }
        }
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32STREAMUSB::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32STREAMUSB::Clean()
{
  threadconnection = NULL;
  isdriver         = false;

  memset(buffer, 0, sizeof(buffer));
}


#endif
