/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOStreamI2CMPSSE.cpp
* 
* @class      DIOSTREAMI2CMPSSE
* @brief      Data Input/Output Stream I2C MPSSE class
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


#if defined(DIO_ACTIVE) && defined(DIO_STREAMI2C_ACTIVE) && defined(DIO_STREAMMPSSEI2C_ACTIVE)


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOStreamI2CMPSSE.h"

#include "XFactory.h"
#include "XBuffer.h"
#include "XThreadCollected.h"

#include "DIOStream_XEvent.h"
#include "DIOStreamI2CConfig.h"
#include "DIOMPSSE.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAMI2CMPSSE::DIOSTREAMI2CMPSSE() : DIOSTREAMI2C()
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMI2CMPSSE::DIOSTREAMI2CMPSSE() : DIOSTREAMI2C()
{
  Clean();

  threadconnection = CREATEXTHREAD(XTHREADGROUPID_DIOSTREAMI2C, NL("DIOSTREAMI2CMPSSE::DIOSTREAMI2CMPSSE"), ThreadConnection, (void*)this);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAMI2CMPSSE::~DIOSTREAMI2CMPSSE()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMI2CMPSSE::~DIOSTREAMI2CMPSSE()
{
  Close();

  if(threadconnection)
    {
      DELETEXTHREAD(XTHREADGROUPID_DIOSTREAMI2C, threadconnection);
      threadconnection = NULL;
    }

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSTREAMI2CMPSSE::Open()
* @brief      Open
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMI2CMPSSE::Open()
{
  if(!config)            return false;
  if(!threadconnection)  return false;

  if(config->GetAddressSize() == DIOSTREAMI2CCONFIG_ADDRESSSIZE_10BITS) return false;

  if(!GEN_DIOMPSSE_SHARED) GEN_DIOMPSSE_SHARED = GEN_NEW DIOMPSSE();
  if(!GEN_DIOMPSSE_SHARED) return false;

  diompsse = GEN_DIOMPSSE_SHARED;

  if(!diompsse->Acquire(DIOMPSSE_PROTOCOL_I2C, config->GetLocalDeviceName())) return false;

  if(!diompsse->ConfigureI2C(DIOMPSSE_I2C_CLOCK_DEFAULT))
    {
      diompsse->Release(DIOMPSSE_PROTOCOL_I2C);
      return false;
    }

  SetEvent(DIOSTREAMI2C_FSMEVENT_CONNECTED);

  status = DIOSTREAMSTATUS_CONNECTED;

  ResetXBuffers();
  ResetConnectionStatistics();

  return threadconnection->Ini();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSTREAMI2CMPSSE::WaitToFilledReadingBuffer(int filledto, int timeout)
* @brief      Wait to filled reading buffer
* @ingroup    DATAIO
* 
* @param[in]  filledto : Filledto value.
* @param[in]  timeout : Timeout value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMI2CMPSSE::WaitToFilledReadingBuffer(int filledto, int timeout)
{
  if(filledto == DIOSTREAM_SOMETHINGTOREAD) sizeread = 1; else sizeread = filledto;

  return DIOSTREAM::WaitToFilledReadingBuffer(sizeread, timeout);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOSTREAMI2CMPSSE::ReadDirect(XBYTE* buffer, XDWORD size)
* @brief      Read direct
* @ingroup    DATAIO
* 
* @param[in]  buffer : Buffer to use.
* @param[in]  size : Size value.
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOSTREAMI2CMPSSE::ReadDirect(XBYTE* buffer, XDWORD size)
{
  if(!config)   return 0;
  if(!diompsse) return 0;

  if(!diompsse->I2CRead(config->GetRemoteAddress(), buffer, size)) return 0;

  return size;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOSTREAMI2CMPSSE::WriteDirect(XBYTE* buffer, XDWORD size)
* @brief      Write direct
* @ingroup    DATAIO
* 
* @param[in]  buffer : Buffer to use.
* @param[in]  size : Size value.
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOSTREAMI2CMPSSE::WriteDirect(XBYTE* buffer, XDWORD size)
{
  if(!config)   return 0;
  if(!diompsse) return 0;

  if(!diompsse->I2CWrite(config->GetRemoteAddress(), buffer, size)) return 0;

  return size;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSTREAMI2CMPSSE::Close()
* @brief      Close
* @ingroup    DATAIO
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMI2CMPSSE::Close()
{
  if(!threadconnection) return false;

  threadconnection->End();

  if(diompsse)
    {
      diompsse->Release(DIOMPSSE_PROTOCOL_I2C);
      diompsse = NULL;
    }

  DIOMPSSE::DestroySharedIfIdle();

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOSTREAMI2CMPSSE::ThreadConnection(void* data)
* @brief      Thread connection
* @ingroup    DATAIO
* 
* @param[in]  data : Data buffer to use.
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOSTREAMI2CMPSSE::ThreadConnection(void* data)
{
  DIOSTREAMI2CMPSSE* diostream = (DIOSTREAMI2CMPSSE*)data;
  if(!diostream) return;

  if(diostream->GetEvent()==DIOSTREAMI2C_FSMEVENT_NONE)
    {
      switch(diostream->GetCurrentState())
        {
          case DIOSTREAMI2C_FSMSTATE_NONE                     : break;

          case DIOSTREAMI2C_FSMSTATE_CONNECTED                : break;

          case DIOSTREAMI2C_FSMSTATE_WAITINGTOREAD            : {
                                                                  if(!diostream->IsBlockWrite())
                                                                    {
                                                                      XDWORD size  = diostream->outbuffer->GetSize();
                                                                      if(size)
                                                                        {
                                                                          diostream->outbuffer->SetBlocked(true);
                                                                          XDWORD bw = diostream->WriteDirect(diostream->outbuffer->Get(), size);
                                                                          diostream->outbuffer->SetBlocked(false);

                                                                          if(bw) diostream->outbuffer->Extract(NULL, 0 , bw);
                                                                        }
                                                                    }

                                                                  if(!diostream->IsBlockRead())
                                                                    {
                                                                      if(diostream->sizeread)
                                                                        {
                                                                          XBYTE* _data = GEN_NEW XBYTE[diostream->sizeread];
                                                                          if(_data)
                                                                            {
                                                                              if(diostream->ReadDirect(_data, diostream->sizeread))
                                                                                {
                                                                                  diostream->inbuffer->Add(_data, diostream->sizeread);
                                                                                  diostream->sizeread = 0;
                                                                                }

                                                                              GEN_DELETE_ARRAY _data;
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                                break;

          case DIOSTREAMI2C_FSMSTATE_SENDINGDATA              : break;

          case DIOSTREAMI2C_FSMSTATE_DISCONNECTING            : break;
        }
    }
   else
    {
      if(diostream->GetEvent()<DIOSTREAMI2C_LASTEVENT)
        {
          diostream->CheckTransition();

          switch(diostream->GetCurrentState())
            {
              case DIOSTREAMI2C_FSMSTATE_NONE                 : break;

              case DIOSTREAMI2C_FSMSTATE_CONNECTED            : { DIOSTREAM_XEVENT xevent(diostream, DIOSTREAM_XEVENT_TYPE_CONNECTED);
                                                                  xevent.SetDIOStream(diostream);
                                                                  diostream->PostEvent(&xevent);

                                                                  diostream->SetEvent(DIOSTREAMI2C_FSMEVENT_WAITINGTOREAD);
                                                                }
                                                                break;

              case DIOSTREAMI2C_FSMSTATE_WAITINGTOREAD        : break;

              case DIOSTREAMI2C_FSMSTATE_SENDINGDATA          : break;

              case DIOSTREAMI2C_FSMSTATE_DISCONNECTING        : { DIOSTREAM_XEVENT xevent(diostream, DIOSTREAM_XEVENT_TYPE_DISCONNECTED);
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
* @fn         void DIOSTREAMI2CMPSSE::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOSTREAMI2CMPSSE::Clean()
{
  diompsse = NULL;
  sizeread = 0;
}


#endif
