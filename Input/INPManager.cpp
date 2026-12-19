/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       INPManager.cpp
* 
* @class      INPMANAGER
* @brief      Input Manager class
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

#include "INPManager.h"

#include "XFactory.h"

#include "INPButton.h"
#include "INPDevice.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

INPMANAGER* INPMANAGER::instance = NULL;


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool INPMANAGER::GetIsInstanced()
* @brief      Get is instanced
* @ingroup    INPUT
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool INPMANAGER::GetIsInstanced()
{
  return instance!=NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         INPMANAGER& INPMANAGER::GetInstance()
* @brief      Get instance
* @ingroup    INPUT
* 
* @return     INPMANAGER& : Reference to the requested object.
* 
* --------------------------------------------------------------------------------------------------------------------*/
INPMANAGER& INPMANAGER::GetInstance()
{
  if(!instance) instance = GEN_NEW INPMANAGER();

  return (*instance);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool INPMANAGER::DelInstance()
* @brief      Del instance
* @ingroup    INPUT
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool INPMANAGER::DelInstance()
{
  if(!instance) 
    {
      return false;
    }

  GEN_DELETE instance;
  instance = NULL;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool INPMANAGER::AddDevice(INPDEVICE* device)
* @brief      Add device
* @ingroup    INPUT
* 
* @param[in]  device : device to add
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool INPMANAGER::AddDevice(INPDEVICE* device)
{
  if(!device)             
    {
      return false;
    }

  if(!device->IsCreated()) 
    {
      return false;
    }

  if(devicemap_xmutex)
    {
      devicemap_xmutex->Lock();
    }

  devicemap.Add(device->GetType(), device);

  if(devicemap_xmutex)
    {
      devicemap_xmutex->UnLock();
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool INPMANAGER::DelDevice(INPDEVICE* device)
* @brief      Del device
* @ingroup    INPUT
* 
* @param[in]  device : device to delete
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool INPMANAGER::DelDevice(INPDEVICE* device)
{
  if(!device)               
    {
      return false;
    }

  if(!device->IsCreated())  
    {
      return false;
    }

 if(devicemap_xmutex)
    {
      devicemap_xmutex->Lock();
    }

  devicemap.Delete(device->GetType(), device);
  GEN_DELETE device;

  if(devicemap_xmutex)
    {
      devicemap_xmutex->UnLock();
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool INPMANAGER::DeleteAllDevices()
* @brief      Delete all devices
* @ingroup    INPUT
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool INPMANAGER::DeleteAllDevices()
{
  if(devicemap.IsEmpty()) 
    {
      return false;
    }

 if(devicemap_xmutex)
    {
      devicemap_xmutex->Lock();
    }

  devicemap.DeleteElementContents();
  devicemap.DeleteAll();

  if(devicemap_xmutex)
    {
      devicemap_xmutex->UnLock();
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         int INPMANAGER::GetNDevices()
* @brief      Get N devices
* @ingroup    INPUT
* 
* @return     int : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
int INPMANAGER::GetNDevices()
{
  return devicemap.GetSize();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         INPDEVICE* INPMANAGER::GetDevice(int index)
* @brief      Get device
* @ingroup    INPUT
* 
* @param[in]  index : index of device
* 
* @return     INPDEVICE* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
INPDEVICE* INPMANAGER::GetDevice(int index)
{
  if(devicemap.IsEmpty()) 
    {
      return NULL;
    }

  if(devicemap_xmutex)
    {
      devicemap_xmutex->Lock();
    }

  INPDEVICE* device = devicemap.GetElement(index);

  if(devicemap_xmutex)
    {
      devicemap_xmutex->UnLock();
    }

  return device;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         INPDEVICE* INPMANAGER::GetDevice(INPDEVICE_TYPE type)
* @brief      Get device
* @ingroup    INPUT
* 
* @param[in]  type : type of device
* 
* @return     INPDEVICE* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
INPDEVICE* INPMANAGER::GetDevice(INPDEVICE_TYPE type)
{
  if(devicemap.IsEmpty()) 
    {
      return NULL;
    }

  int index =  devicemap.Find(type);
  if(index == -1) 
    {
      return NULL;
    }

  if(devicemap_xmutex)
    {
      devicemap_xmutex->Lock();
    }

  INPDEVICE* device = devicemap.GetElement(index);

  if(devicemap_xmutex)
    {
      devicemap_xmutex->UnLock();
    }

  return device;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool INPMANAGER::Update()
* @brief      Update
* @ingroup    INPUT
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool INPMANAGER::Update()
{
  if(devicemap.IsEmpty())  
    {
      return false;
    }

  if(devicemap_xmutex)
    {
      devicemap_xmutex->Lock();
    }

  for(XDWORD c=0;c<devicemap.GetSize();c++)
    {
      INPDEVICE* device = devicemap.GetElement(c);
      if(device) 
        {
          device->Update();
        }
    }

  if(devicemap_xmutex)
    {
      devicemap_xmutex->UnLock();
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         INPMANAGER::INPMANAGER()
* @brief      Constructor of class
* @ingroup    INPUT
* 
* --------------------------------------------------------------------------------------------------------------------*/
INPMANAGER::INPMANAGER()
{
  Clean();

  devicemap_xmutex = GEN_XFACTORY.Create_Mutex();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         INPMANAGER::~INPMANAGER()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    INPUT
* 
* --------------------------------------------------------------------------------------------------------------------*/
INPMANAGER::~INPMANAGER()
{
  DeleteAllDevices();

  if(devicemap_xmutex)
    {
      GEN_XFACTORY.Delete_Mutex(devicemap_xmutex);
    }

  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void INPMANAGER::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    INPUT
* 
* --------------------------------------------------------------------------------------------------------------------*/
void INPMANAGER::Clean()
{
  devicemap_xmutex = NULL;
  devicemap.DeleteAll();
}

