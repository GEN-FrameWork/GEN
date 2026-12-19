/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOStreamEnumBluetoothDevices.cpp
* 
* @class      DIOSTREAMENUMBLUETOOTHDEVICES
* @brief      Data Input/Output Stream Enum Bluetooth Devices class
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

#include "DIOStreamEnumBluetoothDevices.h"

#include "DIOStreamDeviceBluetooth.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAMENUMBLUETOOTHDEVICES::DIOSTREAMENUMBLUETOOTHDEVICES()
* @brief      Constructor of class
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMENUMBLUETOOTHDEVICES::DIOSTREAMENUMBLUETOOTHDEVICES()
{
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAMENUMBLUETOOTHDEVICES::~DIOSTREAMENUMBLUETOOTHDEVICES()
* @brief      Destructor of class
* @note       VIRTUAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMENUMBLUETOOTHDEVICES::~DIOSTREAMENUMBLUETOOTHDEVICES()
{  
  Clean();
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOMAC* DIOSTREAMENUMBLUETOOTHDEVICES::GetDeviceSelect()
* @brief      Get device select
* @ingroup    DATAIO
* 
* @return     DIOMAC* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOMAC* DIOSTREAMENUMBLUETOOTHDEVICES::GetDeviceSelect()
{
  return &deviceselectMAC;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSTREAMENUMBLUETOOTHDEVICES::SetDeviceSelect(XBYTE* MAC)
* @brief      Set device select
* @ingroup    DATAIO
* 
* @param[in]  MAC : MAC pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMENUMBLUETOOTHDEVICES::SetDeviceSelect(XBYTE* MAC)
{
  return deviceselectMAC.Set(MAC);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSTREAMENUMBLUETOOTHDEVICES::SetDeviceSelect(XCHAR* MAC)
* @brief      Set device select
* @ingroup    DATAIO
* 
* @param[in]  MAC : MAC pointer to use.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMENUMBLUETOOTHDEVICES::SetDeviceSelect(XCHAR* MAC)
{
  XSTRING _MAC;

  _MAC = MAC;

  return SetDeviceSelect(_MAC);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOSTREAMENUMBLUETOOTHDEVICES::SetDeviceSelect(XSTRING& MAC)
* @brief      Set device select
* @ingroup    DATAIO
* 
* @param[in]  MAC : MAC value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOSTREAMENUMBLUETOOTHDEVICES::SetDeviceSelect(XSTRING& MAC)
{
  return deviceselectMAC.Set(MAC);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAMDEVICEBLUETOOTH* DIOSTREAMENUMBLUETOOTHDEVICES::GetDeviceByMAC(XCHAR* MAC)
* @brief      Get device by MAC
* @ingroup    DATAIO
* 
* @param[in]  MAC : MAC pointer to use.
* 
* @return     DIOSTREAMDEVICEBLUETOOTH* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMDEVICEBLUETOOTH* DIOSTREAMENUMBLUETOOTHDEVICES::GetDeviceByMAC(XCHAR* MAC)
{ 
  if(devices.IsEmpty()) return NULL;

  XSTRING MACstring;

  MACstring = MAC;
  if(MACstring.IsEmpty())  return NULL;

  for(XDWORD c=0; c<devices.GetSize(); c++)
    {      
      DIOSTREAMDEVICEBLUETOOTH* device = (DIOSTREAMDEVICEBLUETOOTH*)devices.Get(c);
      if(device)
        {
          DIOMAC* MAC = device->GetMAC();
          if(MAC)
            {
              XSTRING MACdevicestr;

              MAC->GetXString(MACdevicestr);

              if(!MACdevicestr.Compare(MACstring, true)) return device;
            }
        }      
    }

  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOSTREAMDEVICEBLUETOOTH* DIOSTREAMENUMBLUETOOTHDEVICES::GetDeviceByMAC(DIOMAC* MAC)
* @brief      Get device by MAC
* @ingroup    DATAIO
* 
* @param[in]  MAC : MAC pointer to use.
* 
* @return     DIOSTREAMDEVICEBLUETOOTH* : Pointer to the requested object; NULL if it is not available.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOSTREAMDEVICEBLUETOOTH* DIOSTREAMENUMBLUETOOTHDEVICES::GetDeviceByMAC(DIOMAC* MAC)
{
  if(devices.IsEmpty()) return NULL;

  if(!MAC) return NULL;

  for(XDWORD c=0; c<devices.GetSize(); c++)
    {      
      DIOSTREAMDEVICEBLUETOOTH* device = (DIOSTREAMDEVICEBLUETOOTH*)devices.Get(c);
      if(device)
        {
          DIOMAC* MACdev = device->GetMAC();
          if(MACdev)
            {
              if(MACdev->IsEqual(MAC)) return device;
            }
        }      
    }

  return NULL;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOSTREAMENUMBLUETOOTHDEVICES::Clean()
* @brief      Clean the attributes of the class: Default initialize
* @note       INTERNAL
* @ingroup    DATAIO
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOSTREAMENUMBLUETOOTHDEVICES::Clean()
{

}

