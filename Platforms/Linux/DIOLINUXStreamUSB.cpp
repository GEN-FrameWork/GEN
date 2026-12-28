/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOLINUXStreamUSB.cpp
* 
* @class      DIOLINUXSTREAMUSB
* @brief      LINUX Data Input/Output Stream USB class
* @ingroup    PLATFORM_LINUX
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


#if defined(DIO_ACTIVE) && defined(DIO_STREAMUSB_ACTIVE)


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <ctype.h>
#include <signal.h>
#include <dirent.h>
#include <string.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <iostream>
#include <errno.h>
#include <termios.h>
#include <sys/ioctl.h>
#include <linux/usbdevice_fs.h>
#include <linux/usb/ch9.h>

#include "DIOLINUXStreamUSB.h"

#include "XFactory.h"
#include "XBase.h"
#include "XString.h"
#include "XTrace.h"

#include "DIOStream_XEvent.h"
#include "DIOStreamUSBConfig.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOLINUXSTREAMUSB::DIOLINUXSTREAMUSB() : DIOSTREAMUSB(), XFSMACHINE(0)
* @brief      Constructor of class
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXSTREAMUSB::DIOLINUXSTREAMUSB() : DIOSTREAMUSB(), XFSMACHINE(0)
{
  Clean();

  AddState( DIOLINUXUSBFSMSTATE_NONE              ,
            DIOLINUXUSBFSMEVENT_CONNECTED       , DIOLINUXUSBFSMSTATE_CONNECTED        ,
            DIOLINUXUSBFSMEVENT_DISCONNECTING   , DIOLINUXUSBFSMSTATE_DISCONNECTING    ,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOLINUXUSBFSMSTATE_CONNECTED       ,
            DIOLINUXUSBFSMEVENT_WAITINGTOREAD   , DIOLINUXUSBFSMSTATE_WAITINGTOREAD    ,
            DIOLINUXUSBFSMEVENT_SENDINGDATA     , DIOLINUXUSBFSMSTATE_SENDINGDATA      ,
            DIOLINUXUSBFSMEVENT_DISCONNECTING   , DIOLINUXUSBFSMSTATE_DISCONNECTING    ,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOLINUXUSBFSMSTATE_WAITINGTOREAD   ,
            DIOLINUXUSBFSMEVENT_CONNECTED       , DIOLINUXUSBFSMSTATE_CONNECTED        ,
            DIOLINUXUSBFSMEVENT_SENDINGDATA     , DIOLINUXUSBFSMSTATE_SENDINGDATA      ,
            DIOLINUXUSBFSMEVENT_DISCONNECTING   , DIOLINUXUSBFSMSTATE_DISCONNECTING    ,
            XFSMACHINESTATE_EVENTDEFEND);

  AddState( DIOLINUXUSBFSMSTATE_DISCONNECTING   ,
            DIOLINUXUSBFSMEVENT_CONNECTED       , DIOLINUXUSBFSMSTATE_CONNECTED        ,
            DIOLINUXUSBFSMEVENT_WAITINGTOREAD   , DIOLINUXUSBFSMSTATE_WAITINGTOREAD    ,
            DIOLINUXUSBFSMEVENT_SENDINGDATA     , DIOLINUXUSBFSMSTATE_SENDINGDATA      ,
            XFSMACHINESTATE_EVENTDEFEND);

  threadconnection = CREATEXTHREAD(XTHREADGROUPID_DIOSTREAMUSB, NL("DIOLINUXSTREAMUSB::DIOLINUXSTREAMUSB"), ThreadConnection, (void*)this);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOLINUXSTREAMUSB::~DIOLINUXSTREAMUSB()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOLINUXSTREAMUSB::~DIOLINUXSTREAMUSB()
{
  Close();

  if(threadconnection) DELETEXTHREAD(XTHREADGROUPID_DIOSTREAMUSB, threadconnection);

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAMSTATUS DIOLINUXSTREAMUSB::GetStatus()
* @brief      Get status
* @ingroup    PLATFORM_LINUX
* 
* @return     DIOSTREAMSTATUS : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMSTATUS DIOLINUXSTREAMUSB::GetStatus()
{
  if(fd<0)    return DIOSTREAMSTATUS_DISCONNECTED;
  if(!config) return DIOSTREAMSTATUS_DISCONNECTED;

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXSTREAMUSB::Open()
* @brief      Open
* @ingroup    PLATFORM_LINUX
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXSTREAMUSB::Open()
{
  if(!config) return false;

  XBUFFER charstr;

  (*config->GetResource()).ConvertToASCII(charstr);  
  fd= open(charstr.GetPtrChar(), O_RDWR | O_NOCTTY | O_NONBLOCK);  
  if(fd<0) return false;

  if(IsRawMode())
    {
      if(!ClaimInterface(0))
        {
          close(fd);
          fd = -1;
          return false;
        }

      status = DIOSTREAMSTATUS_CONNECTED;

      ResetXBuffers();
      ResetConnectionStatistics();

      return true;
    }

  //fcntl(fd, F_SETFL, FNDELAY);
  //fcntl(fd, F_SETFL, 0);

  SetEvent(DIOLINUXUSBFSMEVENT_CONNECTED);

  status = DIOSTREAMSTATUS_CONNECTED;

  ResetXBuffers();

  ResetConnectionStatistics();

  return threadconnection->Ini();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXSTREAMUSB::Disconnect()
* @brief      Disconnect
* @ingroup    PLATFORM_LINUX
* 
* @return     bool : true if the condition is met; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXSTREAMUSB::Disconnect()                                
{ 
  return false; 
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXSTREAMUSB::Close()
* @brief      Close
* @ingroup    PLATFORM_LINUX
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXSTREAMUSB::Close()
{
  if(IsRawMode())
    {
      if(isinterfaceclaimed) ReleaseInterface(0);

      if(fd>=0)
        {
          close(fd);
          fd = -1;
        }

      status = DIOSTREAMSTATUS_DISCONNECTED;

      return true;
    }

  if(!threadconnection) return false;

  threadconnection->End();

  if(GetStatus()==DIOSTREAMSTATUS_DISCONNECTED) return false;

  if(fd>=0)
    {
      close(fd);
      fd = -1;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXSTREAMUSB::CleanBuffers()
* @brief      Clean buffers
* @note       INTERNAL
* @ingroup    PLATFORM_LINUX
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXSTREAMUSB::CleanBuffers()
{
  if(GetStatus()==DIOSTREAMSTATUS_DISCONNECTED) return false;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOLINUXSTREAMUSB::ThreadConnection(void* data)
* @brief      Thread connection
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  data : Data buffer to use.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXSTREAMUSB::ThreadConnection(void* data)
{
  DIOLINUXSTREAMUSB* diostream = (DIOLINUXSTREAMUSB*)data;
  if(!diostream) return;

  if(diostream->GetEvent()==DIOLINUXUSBFSMEVENT_NONE) // No hay nuevos Eventos
    {
      switch(diostream->GetCurrentState())
        {
          case DIOLINUXUSBFSMSTATE_NONE                   : break;

          case DIOLINUXUSBFSMSTATE_CONNECTED                : break;

          case DIOLINUXUSBFSMSTATE_WAITINGTOREAD            : {
                                                                if(!diostream->IsBlockRead())
                                                                  {
                                                                    XBYTE buffer[DIOSTREAM_MAXBUFFER];

                                                                    XDWORD br = diostream->ReadBuffer(buffer, DIOSTREAM_MAXBUFFER);
                                                                    if(br)
                                                                      {
                                                                        //XTRACE_PRINTDATABLOCKCOLOR(XTRACE_COLOR_GREEN, (XBYTE*)diostream->buffer, (int)br);
                                                                        diostream->inbuffer->Add(buffer, br);
                                                                      }
                                                                  }

                                                                if(!diostream->IsBlockWrite())
                                                                  {
                                                                    int esize = diostream->outbuffer->GetSize();
                                                                    if(esize)
                                                                      {
                                                                        if(esize > DIOSTREAM_MAXBUFFER) esize = DIOSTREAM_MAXBUFFER;

                                                                        diostream->outbuffer->SetBlocked(true);
                                                                        XDWORD bw = diostream->WriteBuffer(diostream->outbuffer->Get(), esize);
                                                                        diostream->outbuffer->SetBlocked(false);

                                                                        if(bw)
                                                                          {
                                                                            //XTRACE_PRINTDATABLOCKCOLOR(XTRACE_COLOR_RED, (XBYTE*)diostream->buffer, (int)bw);
                                                                            diostream->outbuffer->Extract(NULL , 0, bw);
                                                                          }
                                                                         else
                                                                          {
                                                                            //XTRACE_PRINTDATABLOCKCOLOR(XTRACE_COLOR_PURPLE, (XBYTE*)diostream->buffer, (int)bw);
                                                                          }
                                                                      }
                                                                  }
                                                              }
                                                              break;


          case DIOLINUXUSBFSMSTATE_SENDINGDATA              : break;

          case DIOLINUXUSBFSMSTATE_DISCONNECTING            : break;

        }
    }
   else
    {
      if(diostream->GetEvent()<DIOLINUXUSB_LASTEVENT)
        {
          diostream->CheckTransition();

          switch(diostream->GetCurrentState())
            {
              case DIOLINUXUSBFSMSTATE_NONE               : break;

              case DIOLINUXUSBFSMSTATE_CONNECTED            : { DIOSTREAM_XEVENT xevent(diostream, DIOSTREAM_XEVENT_TYPE_CONNECTED);
                                                                xevent.SetDIOStream(diostream);
                                                                diostream->PostEvent(&xevent);

                                                                diostream->SetEvent(DIOLINUXUSBFSMEVENT_WAITINGTOREAD);
                                                              }
                                                              break;

              case DIOLINUXUSBFSMSTATE_WAITINGTOREAD        : break;

              case DIOLINUXUSBFSMSTATE_SENDINGDATA          : break;

              case DIOLINUXUSBFSMSTATE_DISCONNECTING        : { DIOSTREAM_XEVENT xevent(diostream, DIOSTREAM_XEVENT_TYPE_DISCONNECTED);
                                                                xevent.SetDIOStream(diostream);
                                                                diostream->PostEvent(&xevent);

                                                                diostream->threadconnection->Run(false);
                                                                diostream->status       = DIOSTREAMSTATUS_DISCONNECTED;
                                                              }
                                                              break;
            }
        }
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOLINUXSTREAMUSB::ReadBuffer(XBYTE* buffer, XDWORD size)
* @brief      Read buffer
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  buffer : Buffer to use.
* @param[in]  size : Size value.
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOLINUXSTREAMUSB::ReadBuffer(XBYTE* buffer, XDWORD size)
{
  if(GetStatus()==DIOSTREAMSTATUS_DISCONNECTED) return 0;

  fd_set         fds;
  struct timeval tv;

  tv.tv_sec  = 0;
  tv.tv_usec = readtimeout;

  FD_ZERO(&fds);
  FD_SET(fd, &fds);

  int br = 0;

  if(select(fd+1, &fds, NULL, NULL, &tv) > 0)
    {
      br = read(fd, buffer, size);

      if(br< 0)
        {
          return 0;
        }
    }

  return (XDWORD)br;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOLINUXSTREAMUSB::WriteBuffer(XBYTE* buffer, XDWORD size)
* @brief      Write buffer
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  buffer : Buffer to use.
* @param[in]  size : Size value.
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOLINUXSTREAMUSB::WriteBuffer(XBYTE* buffer, XDWORD size)
{
  if(GetStatus()==DIOSTREAMSTATUS_DISCONNECTED) return 0;

  fd_set         fds;
  struct timeval tv;

  tv.tv_sec  = 0;
  tv.tv_usec = writetimeout;

  FD_ZERO(&fds);
  FD_SET(fd, &fds);

  int bw = 0;

  if(select(fd+1, NULL , &fds, NULL, &tv) > 0)
    {
      bw = write(fd, buffer, size);
      if(bw<0) return 0;
    }

  return (XDWORD)bw;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOLINUXSTREAMUSB::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
static bool LINUXUSB_ReadSysfsInt(const char* path, int* value)
{
  FILE* file;
  int   data = 0;

  if((!path) || (!value)) return false;

  file = fopen(path, "r");
  if(!file) return false;

  if(fscanf(file, "%d", &data) != 1)
    {
      fclose(file);
      return false;
    }

  fclose(file);
  *value = data;

  return true;
}


static bool LINUXUSB_WriteSysfs(const char* path, const char* text)
{
  int fdwrite;
  int size;

  if((!path) || (!text)) return false;

  fdwrite = open(path, O_WRONLY);
  if(fdwrite < 0) return false;

  size = (int)strlen(text);
  if(write(fdwrite, text, size) != size)
    {
      close(fdwrite);
      return false;
    }

  close(fdwrite);

  return true;
}


static bool LINUXUSB_FindInterfaceSysfs(const char* resource, int interfaceindex, char* interfacepath, int interfacepathsize, char* interfacename, int interfacenamesize)
{
  int            bus  = 0;
  int            dev  = 0;
  DIR*           dir;
  struct dirent* entry;

  if((!resource) || (!interfacepath) || (!interfacename)) return false;
  if(sscanf(resource, "/dev/bus/usb/%d/%d", &bus, &dev) != 2) return false;

  dir = opendir("/sys/bus/usb/devices");
  if(!dir) return false;

  while((entry = readdir(dir)) != NULL)
    {
      char devicepath[512];
      char buspath[576];
      char devpath[576];
      int  sysbus = 0;
      int  sysdev = 0;
      DIR* devdir;
      struct dirent* deventry;

      if(entry->d_name[0] == '.') continue;

      snprintf(devicepath, sizeof(devicepath), "/sys/bus/usb/devices/%s", entry->d_name);
      snprintf(buspath, sizeof(buspath), "%s/busnum", devicepath);
      snprintf(devpath, sizeof(devpath), "%s/devnum", devicepath);

      if(!LINUXUSB_ReadSysfsInt(buspath, &sysbus)) continue;
      if(!LINUXUSB_ReadSysfsInt(devpath, &sysdev)) continue;
      if((sysbus != bus) || (sysdev != dev)) continue;

      devdir = opendir(devicepath);
      if(!devdir) continue;

      while((deventry = readdir(devdir)) != NULL)
        {
          char ifacepath[640];
          char ifacenumpath[704];
          int  ifacenum = -1;

          if(deventry->d_name[0] == '.') continue;

          snprintf(ifacepath, sizeof(ifacepath), "%s/%s", devicepath, deventry->d_name);
          snprintf(ifacenumpath, sizeof(ifacenumpath), "%s/bInterfaceNumber", ifacepath);

          if(!LINUXUSB_ReadSysfsInt(ifacenumpath, &ifacenum)) continue;
          if(ifacenum != interfaceindex) continue;

          strncpy(interfacepath, ifacepath, interfacepathsize-1);
          interfacepath[interfacepathsize-1] = 0;
          strncpy(interfacename, deventry->d_name, interfacenamesize-1);
          interfacename[interfacenamesize-1] = 0;

          closedir(devdir);
          closedir(dir);
          return true;
        }

      closedir(devdir);
    }

  closedir(dir);

  return false;
}


static bool LINUXUSB_DisconnectKernelDriver(DIOSTREAMUSBCONFIG* config, int interfaceindex)
{
  XBUFFER charstr;
  char    interfacepath[640];
  char    interfacename[128];
  char    driverpath[704];
  char    driverlink[640];
  char    unbindpath[768];
  char*   drivername;
  ssize_t linksize;

  if(!config) return false;
  if(!config->GetResource()) return false;

  (*config->GetResource()).ConvertToASCII(charstr);
  if(!LINUXUSB_FindInterfaceSysfs(charstr.GetPtrChar(), interfaceindex, interfacepath, sizeof(interfacepath), interfacename, sizeof(interfacename))) return false;

  snprintf(driverpath, sizeof(driverpath), "%s/driver", interfacepath);
  linksize = readlink(driverpath, driverlink, sizeof(driverlink)-1);
  if(linksize < 0) return true;

  driverlink[linksize] = 0;
  drivername = strrchr(driverlink, '/');
  if(drivername) drivername++;
   else drivername = driverlink;

  snprintf(unbindpath, sizeof(unbindpath), "/sys/bus/usb/drivers/%s/unbind", drivername);

  return LINUXUSB_WriteSysfs(unbindpath, interfacename);
}


static bool LINUXUSB_ConnectKernelDriver(DIOSTREAMUSBCONFIG* config, int interfaceindex)
{
  XBUFFER charstr;
  char    interfacepath[640];
  char    interfacename[128];
  char    driverpath[704];
  char    bindpath[768];

  if(!config) return false;
  if(!config->GetResource()) return false;

  (*config->GetResource()).ConvertToASCII(charstr);
  if(!LINUXUSB_FindInterfaceSysfs(charstr.GetPtrChar(), interfaceindex, interfacepath, sizeof(interfacepath), interfacename, sizeof(interfacename))) return false;

  snprintf(driverpath, sizeof(driverpath), "%s/driver", interfacepath);
  if(access(driverpath, F_OK) == 0) return true;

  snprintf(bindpath, sizeof(bindpath), "/sys/bus/usb/drivers_probe");

  return LINUXUSB_WriteSysfs(bindpath, interfacename);
}


bool DIOLINUXSTREAMUSB::ClaimInterface(int interfaceindex)
{
  unsigned int iface = (unsigned int)interfaceindex;

  if(fd<0) return false;
  if(isinterfaceclaimed) return true;

  if(ioctl(fd, USBDEVFS_CLAIMINTERFACE, &iface) < 0)
    {
      if(ioctl(fd, USBDEVFS_DISCONNECT, &iface) < 0)
        {
          if(!LINUXUSB_DisconnectKernelDriver(config, interfaceindex)) return false;
        }

      if(ioctl(fd, USBDEVFS_CLAIMINTERFACE, &iface) < 0) return false;
    }

  isinterfaceclaimed = true;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOLINUXSTREAMUSB::ReleaseInterface(int interfaceindex)
* @brief      Release interface
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  interfaceindex : Interfaceindex value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOLINUXSTREAMUSB::ReleaseInterface(int interfaceindex)
{
  unsigned int iface = (unsigned int)interfaceindex;

  if(fd<0) return false;

  if(ioctl(fd, USBDEVFS_RELEASEINTERFACE, &iface) < 0) return false;

  isinterfaceclaimed = false;

  if(ioctl(fd, USBDEVFS_CONNECT, &iface) < 0) LINUXUSB_ConnectKernelDriver(config, interfaceindex);

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOLINUXSTREAMUSB::ControlTransfer(XBYTE requesttype, XBYTE request, XWORD value, XWORD index, XBYTE* buffer, XWORD size, int timeout)
* @brief      Control transfer
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  requesttype : Requesttype value.
* @param[in]  request : Request value.
* @param[in]  value : Value value.
* @param[in]  index : Index value.
* @param[in]  buffer : Buffer to use.
* @param[in]  size : Size value.
* @param[in]  timeout : Timeout value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOLINUXSTREAMUSB::ControlTransfer(XBYTE requesttype, XBYTE request, XWORD value, XWORD index, XBYTE* buffer, XWORD size, int timeout)
{
  struct usbdevfs_ctrltransfer ctrl;

  if(fd<0) return -1;

  ctrl.bRequestType = requesttype;
  ctrl.bRequest     = request;
  ctrl.wValue       = value;
  ctrl.wIndex       = index;
  ctrl.wLength      = size;
  ctrl.timeout      = (timeout > 0) ? (unsigned int)timeout : 1000;
  ctrl.data         = buffer;

  return ioctl(fd, USBDEVFS_CONTROL, &ctrl);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOLINUXSTREAMUSB::BulkWrite(XBYTE endpoint, XBYTE* buffer, XDWORD size, int timeout)
* @brief      Bulk write
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  endpoint : Endpoint value.
* @param[in]  buffer : Buffer to use.
* @param[in]  size : Size value.
* @param[in]  timeout : Timeout value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOLINUXSTREAMUSB::BulkWrite(XBYTE endpoint, XBYTE* buffer, XDWORD size, int timeout)
{
  struct usbdevfs_bulktransfer bulk;

  if(fd<0)    return -1;
  if(!buffer) return -1;

  bulk.ep      = endpoint ? endpoint : bulkoutendpoint;
  bulk.len     = size;
  bulk.timeout = (timeout > 0) ? (unsigned int)timeout : 1000;
  bulk.data    = buffer;

  return ioctl(fd, USBDEVFS_BULK, &bulk);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int DIOLINUXSTREAMUSB::BulkRead(XBYTE endpoint, XBYTE* buffer, XDWORD size, int timeout)
* @brief      Bulk read
* @ingroup    PLATFORM_LINUX
* 
* @param[in]  endpoint : Endpoint value.
* @param[in]  buffer : Buffer to use.
* @param[in]  size : Size value.
* @param[in]  timeout : Timeout value.
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int DIOLINUXSTREAMUSB::BulkRead(XBYTE endpoint, XBYTE* buffer, XDWORD size, int timeout)
{
  struct usbdevfs_bulktransfer bulk;
  int                          nread;

  if(fd<0)    return -1;
  if(!buffer) return -1;

  bulk.ep      = endpoint ? endpoint : bulkinendpoint;
  bulk.len     = size;
  bulk.timeout = (timeout > 0) ? (unsigned int)timeout : 1000;
  bulk.data    = buffer;

  nread = ioctl(fd, USBDEVFS_BULK, &bulk);
  if(nread < 0)
    {
      if(errno == ETIMEDOUT) return 0;
      return -1;
    }

  return nread;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOLINUXSTREAMUSB::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    PLATFORM_LINUX
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOLINUXSTREAMUSB::Clean()
{
  fd            = -1;
  readtimeout   = 3000;
  writetimeout  = 3000;
}


#endif

