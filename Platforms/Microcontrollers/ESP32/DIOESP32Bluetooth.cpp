/**-------------------------------------------------------------------------------------------------------------------
* 
* @file       DIOESP32Bluetooth.cpp
* 
* @class      DIOESP32BLUETOOTH
* @brief      ESP32 shared Bluetooth driver services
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

/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Defines.h"


/*---- INCLUDES ------------------------------------------------------------------------------------------------------*/

#include "DIOESP32Bluetooth.h"

#include <string.h>

#include "freertos/FreeRTOS.h"
#include "nvs_flash.h"

// Bluedroid public headers compare undefined feature macros with TRUE, so TRUE and FALSE must be undefined here.
#undef TRUE
#undef FALSE

#include "esp_bt.h"
#include "esp_bt_main.h"
#include "esp_bt_device.h"

#ifdef DIO_STREAMBLUETOOTH_ACTIVE
#include "esp_gap_bt_api.h"
#include "esp_spp_api.h"
#endif

#ifdef DIO_STREAMBLUETOOTHLE_ACTIVE
#include "esp_gap_ble_api.h"
#include "esp_gattc_api.h"
#include "esp_gatt_defs.h"
#include "esp_gatt_common_api.h"
#endif

#ifndef TRUE
#define TRUE                  1
#endif

#ifndef FALSE
#define FALSE                 0
#endif

#include "XBuffer.h"
#include "XSleep.h"

#include "XESP32Rand.h"


/*---- PRECOMPILATION INCLUDES ---------------------------------------------------------------------------------------*/

#include "GEN_Control.h"


/*---- GENERAL VARIABLE ----------------------------------------------------------------------------------------------*/

typedef struct
{
  XBYTE                                 data[DIOESP32BLUETOOTH_RXBUFFERSIZE];
  XDWORD                                size;
} DIOESP32BLUETOOTH_RX;

typedef struct
{
  DIOESP32BLUETOOTH_DEVICE              devices[DIOESP32BLUETOOTH_MAXSCAN];
  int                                   count;
  volatile bool                         isscanning;
} DIOESP32BLUETOOTH_SCAN;

static portMUX_TYPE                     DIOESP32BLUETOOTH_lock = portMUX_INITIALIZER_UNLOCKED;
static bool                             DIOESP32BLUETOOTH_isini = false;

#ifdef DIO_STREAMBLUETOOTH_ACTIVE
static DIOESP32BLUETOOTH_SCAN           DIOESP32BLUETOOTH_classicscan;
static DIOESP32BLUETOOTH_RX             DIOESP32BLUETOOTH_spprx;
static volatile bool                    DIOESP32BLUETOOTH_sppini = false;
static volatile DIOESP32BLUETOOTH_STATE DIOESP32BLUETOOTH_sppstate = DIOESP32BLUETOOTH_STATE_IDLE;
static volatile uint32_t                DIOESP32BLUETOOTH_spphandle = 0;
static volatile bool                    DIOESP32BLUETOOTH_sppwriting = false;
static volatile bool                    DIOESP32BLUETOOTH_sppcong = false;
static bool                             DIOESP32BLUETOOTH_sppserver = false;
static esp_bd_addr_t                    DIOESP32BLUETOOTH_sppmac;
static esp_spp_sec_t                    DIOESP32BLUETOOTH_sppsec = ESP_SPP_SEC_NONE;
static esp_bt_pin_code_t                DIOESP32BLUETOOTH_pin;
static uint8_t                          DIOESP32BLUETOOTH_pinsize = 0;
static XBYTE                            DIOESP32BLUETOOTH_spptx[DIOESP32BLUETOOTH_TXCHUNKSIZE];
#endif

#ifdef DIO_STREAMBLUETOOTHLE_ACTIVE
static DIOESP32BLUETOOTH_SCAN           DIOESP32BLUETOOTH_blescan;
static DIOESP32BLUETOOTH_RX             DIOESP32BLUETOOTH_gattrx;
static DIOESP32BLUETOOTH_DEVICE         DIOESP32BLUETOOTH_bleknown[DIOESP32BLUETOOTH_MAXSCAN];
static int                              DIOESP32BLUETOOTH_bleknowncount = 0;
static volatile esp_gatt_if_t           DIOESP32BLUETOOTH_gattif = ESP_GATT_IF_NONE;
static volatile bool                    DIOESP32BLUETOOTH_blescanready = false;
static volatile DIOESP32BLUETOOTH_STATE DIOESP32BLUETOOTH_gattstate = DIOESP32BLUETOOTH_STATE_IDLE;
static volatile uint16_t                DIOESP32BLUETOOTH_gattconn = 0;
static volatile bool                    DIOESP32BLUETOOTH_gattlinked = false;
static volatile bool                    DIOESP32BLUETOOTH_gattwriting = false;
static volatile uint16_t                DIOESP32BLUETOOTH_gattmtu = 23;
static esp_bd_addr_t                    DIOESP32BLUETOOTH_gattmac;
static esp_bt_uuid_t                    DIOESP32BLUETOOTH_gattservice;
static esp_bt_uuid_t                    DIOESP32BLUETOOTH_gattchar;
static uint16_t                         DIOESP32BLUETOOTH_gattstart = 0;
static uint16_t                         DIOESP32BLUETOOTH_gattend = 0;
static uint16_t                         DIOESP32BLUETOOTH_gatthandle = 0;
static uint8_t                          DIOESP32BLUETOOTH_gattprops = 0;
static XBYTE                            DIOESP32BLUETOOTH_gatttx[DIOESP32BLUETOOTH_TXCHUNKSIZE];
#endif


/*---- CLASS MEMBERS -------------------------------------------------------------------------------------------------*/


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         static void DIOESP32BLUETOOTH_RxPush(DIOESP32BLUETOOTH_RX* rx, const XBYTE* data, XDWORD size)
* @brief      Store received data from the Bluetooth task
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  rx : rx value.
* @param[in]  data : data value.
* @param[in]  size : size value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
static void DIOESP32BLUETOOTH_RxPush(DIOESP32BLUETOOTH_RX* rx, const XBYTE* data, XDWORD size)
{
  if(!data || !size) return;

  portENTER_CRITICAL(&DIOESP32BLUETOOTH_lock);

  XDWORD free = DIOESP32BLUETOOTH_RXBUFFERSIZE - rx->size;
  if(size > free) size = free;

  memcpy(rx->data + rx->size, data, size);
  rx->size += size;

  portEXIT_CRITICAL(&DIOESP32BLUETOOTH_lock);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         static XDWORD DIOESP32BLUETOOTH_RxPop(DIOESP32BLUETOOTH_RX* rx, XBYTE* buffer, XDWORD size)
* @brief      Take the received data
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  rx : rx value.
* @param[in]  buffer : buffer value.
* @param[in]  size : size value.
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
static XDWORD DIOESP32BLUETOOTH_RxPop(DIOESP32BLUETOOTH_RX* rx, XBYTE* buffer, XDWORD size)
{
  portENTER_CRITICAL(&DIOESP32BLUETOOTH_lock);

  if(size > rx->size) size = rx->size;
  if(size)
    {
      memcpy(buffer, rx->data, size);
      rx->size -= size;
      if(rx->size) memmove(rx->data, rx->data + size, rx->size);
    }

  portEXIT_CRITICAL(&DIOESP32BLUETOOTH_lock);

  return size;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         static void DIOESP32BLUETOOTH_RxClear(DIOESP32BLUETOOTH_RX* rx)
* @brief      Clear the received data
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  rx : rx value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
static void DIOESP32BLUETOOTH_RxClear(DIOESP32BLUETOOTH_RX* rx)
{
  portENTER_CRITICAL(&DIOESP32BLUETOOTH_lock);
  rx->size = 0;
  portEXIT_CRITICAL(&DIOESP32BLUETOOTH_lock);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         static void DIOESP32BLUETOOTH_ScanPush(DIOESP32BLUETOOTH_SCAN* scan, DIOESP32BLUETOOTH_DEVICE* device)
* @brief      Queue a device found while scanning
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  scan : scan value.
* @param[in]  device : device value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
static void DIOESP32BLUETOOTH_ScanPush(DIOESP32BLUETOOTH_SCAN* scan, DIOESP32BLUETOOTH_DEVICE* device)
{
  portENTER_CRITICAL(&DIOESP32BLUETOOTH_lock);

  int index = scan->count;
  for(int c=0; c<scan->count; c++)
    {
      if(!memcmp(scan->devices[c].MAC, device->MAC, 6)) { index = c; break; }
    }

  if(index < DIOESP32BLUETOOTH_MAXSCAN)
    {
      if((index < scan->count) && !device->name[0]) memcpy(device->name, scan->devices[index].name, sizeof(device->name));
      scan->devices[index] = (*device);
      if(index == scan->count) scan->count++;
    }

  portEXIT_CRITICAL(&DIOESP32BLUETOOTH_lock);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         static bool DIOESP32BLUETOOTH_ScanPop(DIOESP32BLUETOOTH_SCAN* scan, DIOESP32BLUETOOTH_DEVICE& device)
* @brief      Take a device found while scanning
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  scan : scan value.
* @param[in]  device : device value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
static bool DIOESP32BLUETOOTH_ScanPop(DIOESP32BLUETOOTH_SCAN* scan, DIOESP32BLUETOOTH_DEVICE& device)
{
  bool status = false;

  portENTER_CRITICAL(&DIOESP32BLUETOOTH_lock);

  if(scan->count)
    {
      device = scan->devices[0];
      scan->count--;
      if(scan->count) memmove(&scan->devices[0], &scan->devices[1], scan->count * sizeof(DIOESP32BLUETOOTH_DEVICE));
      status = true;
    }

  portEXIT_CRITICAL(&DIOESP32BLUETOOTH_lock);

  return status;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         static void DIOESP32BLUETOOTH_ScanClear(DIOESP32BLUETOOTH_SCAN* scan)
* @brief      Clear the devices found while scanning
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  scan : scan value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
static void DIOESP32BLUETOOTH_ScanClear(DIOESP32BLUETOOTH_SCAN* scan)
{
  portENTER_CRITICAL(&DIOESP32BLUETOOTH_lock);
  scan->count = 0;
  portEXIT_CRITICAL(&DIOESP32BLUETOOTH_lock);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         static void DIOESP32BLUETOOTH_CopyName(DIOESP32BLUETOOTH_DEVICE* device, const void* name, int size)
* @brief      Copy a device name
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  device : device value.
* @param[in]  name : name value.
* @param[in]  size : size value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
static void DIOESP32BLUETOOTH_CopyName(DIOESP32BLUETOOTH_DEVICE* device, const void* name, int size)
{
  if(!name || (size <= 0)) return;
  if(size > DIOESP32BLUETOOTH_MAXNAME) size = DIOESP32BLUETOOTH_MAXNAME;

  memcpy(device->name, name, size);
  device->name[size] = 0;
}


#ifdef DIO_STREAMBLUETOOTH_ACTIVE

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         static void DIOESP32BLUETOOTH_GapCallback(esp_bt_gap_cb_event_t event, esp_bt_gap_cb_param_t* param)
* @brief      Handle the classic Bluetooth GAP events
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  event : event value.
* @param[in]  param : param value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
static void DIOESP32BLUETOOTH_GapCallback(esp_bt_gap_cb_event_t event, esp_bt_gap_cb_param_t* param)
{
  switch(event)
    {
      case ESP_BT_GAP_DISC_RES_EVT            : { DIOESP32BLUETOOTH_DEVICE device;
                                                  memset(&device, 0, sizeof(device));
                                                  memcpy(device.MAC, param->disc_res.bda, 6);

                                                  for(int c=0; c<param->disc_res.num_prop; c++)
                                                    {
                                                      esp_bt_gap_dev_prop_t* prop = &param->disc_res.prop[c];

                                                      switch(prop->type)
                                                        {
                                                          case ESP_BT_GAP_DEV_PROP_BDNAME : DIOESP32BLUETOOTH_CopyName(&device, prop->val, prop->len);
                                                                                            break;

                                                          case ESP_BT_GAP_DEV_PROP_RSSI   : device.rssi = *((int8_t*)prop->val);
                                                                                            break;

                                                          case ESP_BT_GAP_DEV_PROP_EIR    : if(!device.name[0])
                                                                                              {
                                                                                                uint8_t  size = 0;
                                                                                                uint8_t* name = esp_bt_gap_resolve_eir_data((uint8_t*)prop->val, ESP_BT_EIR_TYPE_CMPL_LOCAL_NAME, &size);
                                                                                                if(!name) name = esp_bt_gap_resolve_eir_data((uint8_t*)prop->val, ESP_BT_EIR_TYPE_SHORT_LOCAL_NAME, &size);
                                                                                                DIOESP32BLUETOOTH_CopyName(&device, name, size);
                                                                                              }
                                                                                            break;

                                                                                  default : break;
                                                        }
                                                    }

                                                  DIOESP32BLUETOOTH_ScanPush(&DIOESP32BLUETOOTH_classicscan, &device);
                                                }
                                                break;

      case ESP_BT_GAP_DISC_STATE_CHANGED_EVT  : if(param->disc_st_chg.state == ESP_BT_GAP_DISCOVERY_STOPPED) DIOESP32BLUETOOTH_classicscan.isscanning = false;
                                                break;

      case ESP_BT_GAP_PIN_REQ_EVT             : esp_bt_gap_pin_reply(param->pin_req.bda, DIOESP32BLUETOOTH_pinsize ? true : false, DIOESP32BLUETOOTH_pinsize, DIOESP32BLUETOOTH_pin);
                                                break;

      case ESP_BT_GAP_CFM_REQ_EVT             : esp_bt_gap_ssp_confirm_reply(param->cfm_req.bda, true);
                                                break;

                                      default : break;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         static void DIOESP32BLUETOOTH_SPPCallback(esp_spp_cb_event_t event, esp_spp_cb_param_t* param)
* @brief      Handle the serial port profile events
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  event : event value.
* @param[in]  param : param value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
static void DIOESP32BLUETOOTH_SPPCallback(esp_spp_cb_event_t event, esp_spp_cb_param_t* param)
{
  switch(event)
    {
      case ESP_SPP_INIT_EVT           : DIOESP32BLUETOOTH_sppini = (param->init.status == ESP_SPP_SUCCESS);
                                        break;

      case ESP_SPP_DISCOVERY_COMP_EVT : if(DIOESP32BLUETOOTH_sppstate != DIOESP32BLUETOOTH_STATE_CONNECTING) break;

                                        if((param->disc_comp.status == ESP_SPP_SUCCESS) && param->disc_comp.scn_num)
                                          {
                                            if(esp_spp_connect(DIOESP32BLUETOOTH_sppsec, ESP_SPP_ROLE_MASTER, param->disc_comp.scn[0], DIOESP32BLUETOOTH_sppmac) != ESP_OK)
                                              {
                                                DIOESP32BLUETOOTH_sppstate = DIOESP32BLUETOOTH_STATE_CLOSED;
                                              }
                                          }
                                         else DIOESP32BLUETOOTH_sppstate = DIOESP32BLUETOOTH_STATE_CLOSED;
                                        break;

      case ESP_SPP_START_EVT          : if(param->start.status == ESP_SPP_SUCCESS) esp_bt_gap_set_scan_mode(ESP_BT_CONNECTABLE, ESP_BT_GENERAL_DISCOVERABLE);
                                         else                                      DIOESP32BLUETOOTH_sppstate = DIOESP32BLUETOOTH_STATE_CLOSED;
                                        break;

      case ESP_SPP_CL_INIT_EVT        : if(param->cl_init.status != ESP_SPP_SUCCESS) DIOESP32BLUETOOTH_sppstate = DIOESP32BLUETOOTH_STATE_CLOSED;
                                         else                                        DIOESP32BLUETOOTH_spphandle = param->cl_init.handle;
                                        break;

      case ESP_SPP_OPEN_EVT           : if((param->open.status == ESP_SPP_SUCCESS) && (DIOESP32BLUETOOTH_sppstate == DIOESP32BLUETOOTH_STATE_CONNECTING))
                                          {
                                            DIOESP32BLUETOOTH_spphandle = param->open.handle;
                                            DIOESP32BLUETOOTH_sppstate  = DIOESP32BLUETOOTH_STATE_CONNECTED;
                                          }
                                         else
                                          {
                                            if(param->open.status == ESP_SPP_SUCCESS) esp_spp_disconnect(param->open.handle);
                                             else                                     DIOESP32BLUETOOTH_sppstate = DIOESP32BLUETOOTH_STATE_CLOSED;
                                          }
                                        break;

      case ESP_SPP_SRV_OPEN_EVT       : if((param->srv_open.status == ESP_SPP_SUCCESS) && DIOESP32BLUETOOTH_sppserver && (DIOESP32BLUETOOTH_sppstate == DIOESP32BLUETOOTH_STATE_CONNECTING))
                                          {
                                            DIOESP32BLUETOOTH_spphandle = param->srv_open.handle;
                                            DIOESP32BLUETOOTH_sppstate  = DIOESP32BLUETOOTH_STATE_CONNECTED;
                                          }
                                         else esp_spp_disconnect(param->srv_open.handle);
                                        break;

      case ESP_SPP_CLOSE_EVT          : if(param->close.handle == DIOESP32BLUETOOTH_spphandle)
                                          {
                                            DIOESP32BLUETOOTH_spphandle = 0;
                                            if(DIOESP32BLUETOOTH_sppstate != DIOESP32BLUETOOTH_STATE_IDLE) DIOESP32BLUETOOTH_sppstate = DIOESP32BLUETOOTH_STATE_CLOSED;
                                          }
                                        break;

      case ESP_SPP_DATA_IND_EVT       : if(param->data_ind.handle == DIOESP32BLUETOOTH_spphandle) DIOESP32BLUETOOTH_RxPush(&DIOESP32BLUETOOTH_spprx, param->data_ind.data, param->data_ind.len);
                                        break;

      case ESP_SPP_WRITE_EVT          : DIOESP32BLUETOOTH_sppcong    = param->write.cong;
                                        DIOESP32BLUETOOTH_sppwriting = false;
                                        break;

      case ESP_SPP_CONG_EVT           : DIOESP32BLUETOOTH_sppcong = param->cong.cong;
                                        break;

                              default : break;
    }
}


#endif


#ifdef DIO_STREAMBLUETOOTHLE_ACTIVE

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         static void DIOESP32BLUETOOTH_BLEGapCallback(esp_gap_ble_cb_event_t event, esp_ble_gap_cb_param_t* param)
* @brief      Handle the Bluetooth LE GAP events
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  event : event value.
* @param[in]  param : param value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
static void DIOESP32BLUETOOTH_BLEGapCallback(esp_gap_ble_cb_event_t event, esp_ble_gap_cb_param_t* param)
{
  switch(event)
    {
      case ESP_GAP_BLE_SCAN_PARAM_SET_COMPLETE_EVT  : DIOESP32BLUETOOTH_blescanready = (param->scan_param_cmpl.status == ESP_BT_STATUS_SUCCESS);
                                                      break;

      case ESP_GAP_BLE_SCAN_START_COMPLETE_EVT      : if(param->scan_start_cmpl.status != ESP_BT_STATUS_SUCCESS) DIOESP32BLUETOOTH_blescan.isscanning = false;
                                                      break;

      case ESP_GAP_BLE_SCAN_STOP_COMPLETE_EVT       : DIOESP32BLUETOOTH_blescan.isscanning = false;
                                                      break;

      case ESP_GAP_BLE_SCAN_RESULT_EVT              : if(param->scan_rst.search_evt == ESP_GAP_SEARCH_INQ_CMPL_EVT)
                                                        {
                                                          DIOESP32BLUETOOTH_blescan.isscanning = false;
                                                          break;
                                                        }

                                                      if(param->scan_rst.search_evt == ESP_GAP_SEARCH_INQ_RES_EVT)
                                                        {
                                                          DIOESP32BLUETOOTH_DEVICE device;
                                                          memset(&device, 0, sizeof(device));

                                                          memcpy(device.MAC, param->scan_rst.bda, 6);
                                                          device.rssi        = param->scan_rst.rssi;
                                                          device.addresstype = (XBYTE)param->scan_rst.ble_addr_type;

                                                          int advsize = param->scan_rst.adv_data_len + param->scan_rst.scan_rsp_len;
                                                          if(advsize > DIOESP32BLUETOOTH_MAXADV) advsize = DIOESP32BLUETOOTH_MAXADV;
                                                          memcpy(device.adv, param->scan_rst.ble_adv, advsize);
                                                          device.advsize = (XBYTE)advsize;

                                                          uint8_t  size = 0;
                                                          uint8_t* name = esp_ble_resolve_adv_data_by_type(device.adv, device.advsize, ESP_BLE_AD_TYPE_NAME_CMPL, &size);
                                                          if(!name) name = esp_ble_resolve_adv_data_by_type(device.adv, device.advsize, ESP_BLE_AD_TYPE_NAME_SHORT, &size);
                                                          DIOESP32BLUETOOTH_CopyName(&device, name, size);

                                                          // Remember the address type needed to connect later.
                                                          portENTER_CRITICAL(&DIOESP32BLUETOOTH_lock);
                                                          int index = DIOESP32BLUETOOTH_bleknowncount;
                                                          for(int c=0; c<DIOESP32BLUETOOTH_bleknowncount; c++)
                                                            {
                                                              if(!memcmp(DIOESP32BLUETOOTH_bleknown[c].MAC, device.MAC, 6)) { index = c; break; }
                                                            }
                                                          if(index < DIOESP32BLUETOOTH_MAXSCAN)
                                                            {
                                                              memcpy(DIOESP32BLUETOOTH_bleknown[index].MAC, device.MAC, 6);
                                                              DIOESP32BLUETOOTH_bleknown[index].addresstype = device.addresstype;
                                                              if(index == DIOESP32BLUETOOTH_bleknowncount) DIOESP32BLUETOOTH_bleknowncount++;
                                                            }
                                                          portEXIT_CRITICAL(&DIOESP32BLUETOOTH_lock);

                                                          DIOESP32BLUETOOTH_ScanPush(&DIOESP32BLUETOOTH_blescan, &device);
                                                        }
                                                      break;

                                            default : break;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         static void DIOESP32BLUETOOTH_GATTFail()
* @brief      Mark the GATT connection as failed
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
static void DIOESP32BLUETOOTH_GATTFail()
{
  if(DIOESP32BLUETOOTH_gattstate != DIOESP32BLUETOOTH_STATE_IDLE) DIOESP32BLUETOOTH_gattstate = DIOESP32BLUETOOTH_STATE_CLOSED;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         static void DIOESP32BLUETOOTH_GATTCallback(esp_gattc_cb_event_t event, esp_gatt_if_t gattif, esp_ble_gattc_cb_param_t* param)
* @brief      Handle the GATT client events
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  event : event value.
* @param[in]  gattif : gattif value.
* @param[in]  param : param value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
static void DIOESP32BLUETOOTH_GATTCallback(esp_gattc_cb_event_t event, esp_gatt_if_t gattif, esp_ble_gattc_cb_param_t* param)
{
  if(event == ESP_GATTC_REG_EVT)
    {
      if(param->reg.status == ESP_GATT_OK) DIOESP32BLUETOOTH_gattif = gattif;
      return;
    }

  if((gattif != ESP_GATT_IF_NONE) && (gattif != DIOESP32BLUETOOTH_gattif)) return;

  switch(event)
    {
      case ESP_GATTC_CONNECT_EVT        : if(memcmp(param->connect.remote_bda, DIOESP32BLUETOOTH_gattmac, 6)) break;

                                          DIOESP32BLUETOOTH_gattconn   = param->connect.conn_id;
                                          DIOESP32BLUETOOTH_gattlinked = true;

                                          if(DIOESP32BLUETOOTH_gattstate != DIOESP32BLUETOOTH_STATE_CONNECTING)
                                            {
                                              esp_ble_gattc_close(DIOESP32BLUETOOTH_gattif, param->connect.conn_id);
                                              break;
                                            }

                                          esp_ble_gattc_send_mtu_req(DIOESP32BLUETOOTH_gattif, param->connect.conn_id);
                                          break;

      case ESP_GATTC_OPEN_EVT           : if(param->open.status != ESP_GATT_OK) DIOESP32BLUETOOTH_GATTFail();
                                           else                                 DIOESP32BLUETOOTH_gattmtu = param->open.mtu;
                                          break;

      case ESP_GATTC_CFG_MTU_EVT        : if(param->cfg_mtu.status == ESP_GATT_OK) DIOESP32BLUETOOTH_gattmtu = param->cfg_mtu.mtu;
                                          break;

      case ESP_GATTC_DIS_SRVC_CMPL_EVT  : if(DIOESP32BLUETOOTH_gattstate != DIOESP32BLUETOOTH_STATE_CONNECTING) break;

                                          if(param->dis_srvc_cmpl.status != ESP_GATT_OK)
                                            {
                                              DIOESP32BLUETOOTH_GATTFail();
                                              break;
                                            }

                                          if(esp_ble_gattc_search_service(DIOESP32BLUETOOTH_gattif, param->dis_srvc_cmpl.conn_id, DIOESP32BLUETOOTH_gattservice.len ? &DIOESP32BLUETOOTH_gattservice : NULL) != ESP_OK)
                                            {
                                              DIOESP32BLUETOOTH_GATTFail();
                                            }
                                          break;

      case ESP_GATTC_SEARCH_RES_EVT     : if(!DIOESP32BLUETOOTH_gatthandle)
                                            {
                                              esp_gattc_char_elem_t element;
                                              uint16_t              count = 1;

                                              if((esp_ble_gattc_get_char_by_uuid(DIOESP32BLUETOOTH_gattif, param->search_res.conn_id, param->search_res.start_handle, param->search_res.end_handle, DIOESP32BLUETOOTH_gattchar, &element, &count) == ESP_GATT_OK) && count)
                                                {
                                                  DIOESP32BLUETOOTH_gattstart  = param->search_res.start_handle;
                                                  DIOESP32BLUETOOTH_gattend    = param->search_res.end_handle;
                                                  DIOESP32BLUETOOTH_gatthandle = element.char_handle;
                                                  DIOESP32BLUETOOTH_gattprops  = element.properties;
                                                }
                                            }
                                          break;

      case ESP_GATTC_SEARCH_CMPL_EVT    : if(DIOESP32BLUETOOTH_gattstate != DIOESP32BLUETOOTH_STATE_CONNECTING) break;

                                          if((param->search_cmpl.status != ESP_GATT_OK) || !DIOESP32BLUETOOTH_gatthandle)
                                            {
                                              DIOESP32BLUETOOTH_GATTFail();
                                              break;
                                            }

                                          if(DIOESP32BLUETOOTH_gattprops & (ESP_GATT_CHAR_PROP_BIT_NOTIFY | ESP_GATT_CHAR_PROP_BIT_INDICATE))
                                            {
                                              if(esp_ble_gattc_register_for_notify(DIOESP32BLUETOOTH_gattif, DIOESP32BLUETOOTH_gattmac, DIOESP32BLUETOOTH_gatthandle) != ESP_OK) DIOESP32BLUETOOTH_GATTFail();
                                            }
                                           else
                                            {
                                              if(DIOESP32BLUETOOTH_gattprops & ESP_GATT_CHAR_PROP_BIT_READ)
                                                {
                                                  if(esp_ble_gattc_read_char(DIOESP32BLUETOOTH_gattif, DIOESP32BLUETOOTH_gattconn, DIOESP32BLUETOOTH_gatthandle, ESP_GATT_AUTH_REQ_NONE) != ESP_OK) DIOESP32BLUETOOTH_GATTFail();
                                                }
                                               else DIOESP32BLUETOOTH_gattstate = DIOESP32BLUETOOTH_STATE_CONNECTED;
                                            }
                                          break;

      case ESP_GATTC_READ_CHAR_EVT      : if(DIOESP32BLUETOOTH_gattstate != DIOESP32BLUETOOTH_STATE_CONNECTING) break;

                                          if(param->read.status != ESP_GATT_OK)
                                            {
                                              DIOESP32BLUETOOTH_GATTFail();
                                              break;
                                            }

                                          DIOESP32BLUETOOTH_RxPush(&DIOESP32BLUETOOTH_gattrx, param->read.value, param->read.value_len);
                                          DIOESP32BLUETOOTH_gattstate = DIOESP32BLUETOOTH_STATE_CONNECTED;
                                          break;

      case ESP_GATTC_REG_FOR_NOTIFY_EVT : { if(DIOESP32BLUETOOTH_gattstate != DIOESP32BLUETOOTH_STATE_CONNECTING) break;

                                            if(param->reg_for_notify.status != ESP_GATT_OK)
                                              {
                                                DIOESP32BLUETOOTH_GATTFail();
                                                break;
                                              }

                                            esp_bt_uuid_t          uuid;
                                            esp_gattc_descr_elem_t descriptor;
                                            uint16_t               count = 1;

                                            memset(&uuid, 0, sizeof(uuid));
                                            uuid.len         = ESP_UUID_LEN_16;
                                            uuid.uuid.uuid16 = ESP_GATT_UUID_CHAR_CLIENT_CONFIG;

                                            if((esp_ble_gattc_get_descr_by_char_handle(DIOESP32BLUETOOTH_gattif, DIOESP32BLUETOOTH_gattconn, DIOESP32BLUETOOTH_gatthandle, uuid, &descriptor, &count) != ESP_GATT_OK) || !count)
                                              {
                                                DIOESP32BLUETOOTH_GATTFail();
                                                break;
                                              }

                                            uint8_t value[2] = { (uint8_t)((DIOESP32BLUETOOTH_gattprops & ESP_GATT_CHAR_PROP_BIT_NOTIFY) ? 1 : 2), 0 };

                                            if(esp_ble_gattc_write_char_descr(DIOESP32BLUETOOTH_gattif, DIOESP32BLUETOOTH_gattconn, descriptor.handle, sizeof(value), value, ESP_GATT_WRITE_TYPE_RSP, ESP_GATT_AUTH_REQ_NONE) != ESP_OK)
                                              {
                                                DIOESP32BLUETOOTH_GATTFail();
                                              }
                                          }
                                          break;

      case ESP_GATTC_WRITE_DESCR_EVT    : if(DIOESP32BLUETOOTH_gattstate != DIOESP32BLUETOOTH_STATE_CONNECTING) break;

                                          if(param->write.status == ESP_GATT_OK) DIOESP32BLUETOOTH_gattstate = DIOESP32BLUETOOTH_STATE_CONNECTED;
                                           else                                  DIOESP32BLUETOOTH_GATTFail();
                                          break;

      case ESP_GATTC_NOTIFY_EVT         : if(param->notify.handle == DIOESP32BLUETOOTH_gatthandle) DIOESP32BLUETOOTH_RxPush(&DIOESP32BLUETOOTH_gattrx, param->notify.value, param->notify.value_len);
                                          break;

      case ESP_GATTC_WRITE_CHAR_EVT     : DIOESP32BLUETOOTH_gattwriting = false;
                                          if(param->write.status != ESP_GATT_OK) DIOESP32BLUETOOTH_GATTFail();
                                          break;

      case ESP_GATTC_DISCONNECT_EVT     : if(memcmp(param->disconnect.remote_bda, DIOESP32BLUETOOTH_gattmac, 6)) break;

                                          DIOESP32BLUETOOTH_gattlinked = false;
                                          DIOESP32BLUETOOTH_GATTFail();
                                          break;

                                default : break;
    }
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         static bool DIOESP32BLUETOOTH_ParseUUID(XSTRING* text, esp_bt_uuid_t* uuid)
* @brief      Parse a 16, 32 or 128 bit UUID
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  text : text value.
* @param[in]  uuid : uuid value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
static bool DIOESP32BLUETOOTH_ParseUUID(XSTRING* text, esp_bt_uuid_t* uuid)
{
  memset(uuid, 0, sizeof(esp_bt_uuid_t));

  if(!text || text->IsEmpty()) return false;

  XBYTE digits[32];
  int   count = 0;

  for(XDWORD c=0; c<text->GetSize(); c++)
    {
      XCHAR ch = text->Get()[c];
      if(!ch) break;

      if((ch == _C('-')) || (ch == _C('{')) || (ch == _C('}')) || (ch == _C(' '))) continue;

      if((ch == _C('0')) && !count && ((c + 1) < text->GetSize()) && ((text->Get()[c+1] == _C('x')) || (text->Get()[c+1] == _C('X'))))
        {
          c++;
          continue;
        }

      int value;
      if((ch >= _C('0')) && (ch <= _C('9')))      value = ch - _C('0');
       else if((ch >= _C('a')) && (ch <= _C('f'))) value = ch - _C('a') + 10;
       else if((ch >= _C('A')) && (ch <= _C('F'))) value = ch - _C('A') + 10;
       else return false;

      if(count >= 32) return false;
      digits[count++] = (XBYTE)value;
    }

  if((count != 4) && (count != 8) && (count != 32)) return false;

  XBYTE bytes[16];
  int   size = count / 2;
  for(int c=0; c<size; c++) bytes[c] = (XBYTE)((digits[c*2] << 4) | digits[c*2 + 1]);

  if(size == 2)
    {
      uuid->len         = ESP_UUID_LEN_16;
      uuid->uuid.uuid16 = (uint16_t)((bytes[0] << 8) | bytes[1]);
    }
   else
    {
      if(size == 4)
        {
          uuid->len         = ESP_UUID_LEN_32;
          uuid->uuid.uuid32 = ((uint32_t)bytes[0] << 24) | ((uint32_t)bytes[1] << 16) | ((uint32_t)bytes[2] << 8) | (uint32_t)bytes[3];
        }
       else
        {
          // Bluetooth stores 128 bit UUIDs least significant byte first.
          uuid->len = ESP_UUID_LEN_128;
          for(int c=0; c<16; c++) uuid->uuid.uuid128[c] = bytes[15 - c];
        }
    }

  return true;
}


#endif


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32BLUETOOTH::Ini()
* @brief      Initialize the Bluetooth controller and stack
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32BLUETOOTH::Ini()
{
  if(DIOESP32BLUETOOTH_isini) return true;

  esp_err_t result = nvs_flash_init();
  if((result == ESP_ERR_NVS_NO_FREE_PAGES) || (result == ESP_ERR_NVS_NEW_VERSION_FOUND))
    {
      if(nvs_flash_erase() != ESP_OK) return false;
      result = nvs_flash_init();
    }
  if(result != ESP_OK) return false;

  #if defined(DIO_STREAMBLUETOOTH_ACTIVE) && defined(DIO_STREAMBLUETOOTHLE_ACTIVE)
  esp_bt_mode_t mode = ESP_BT_MODE_BTDM;
  #elif defined(DIO_STREAMBLUETOOTH_ACTIVE)
  esp_bt_mode_t mode = ESP_BT_MODE_CLASSIC_BT;
  esp_bt_controller_mem_release(ESP_BT_MODE_BLE);
  #else
  esp_bt_mode_t mode = ESP_BT_MODE_BLE;
  #ifdef HW_ESP32_MCU_ESP32
  esp_bt_controller_mem_release(ESP_BT_MODE_CLASSIC_BT);
  #endif
  #endif

  XESP32RAND::PrepareRadioStart();

  esp_bt_controller_config_t controller = BT_CONTROLLER_INIT_CONFIG_DEFAULT();
  if(esp_bt_controller_init(&controller) != ESP_OK)
    {
      XESP32RAND::SetRadioActive(XESP32RAND_RADIO_BLUETOOTH, false);
      return false;
    }

  if(esp_bt_controller_enable(mode) != ESP_OK)
    {
      esp_bt_controller_deinit();
      XESP32RAND::SetRadioActive(XESP32RAND_RADIO_BLUETOOTH, false);
      return false;
    }

  esp_bluedroid_config_t bluedroid = BT_BLUEDROID_INIT_CONFIG_DEFAULT();
  if((esp_bluedroid_init_with_cfg(&bluedroid) != ESP_OK) || (esp_bluedroid_enable() != ESP_OK))
    {
      esp_bt_controller_disable();
      esp_bt_controller_deinit();
      XESP32RAND::SetRadioActive(XESP32RAND_RADIO_BLUETOOTH, false);
      return false;
    }

  XESP32RAND::SetRadioActive(XESP32RAND_RADIO_BLUETOOTH, true);

  #ifdef DIO_STREAMBLUETOOTH_ACTIVE
  esp_spp_cfg_t spp;
  memset(&spp, 0, sizeof(spp));
  spp.mode              = ESP_SPP_MODE_CB;
  spp.enable_l2cap_ertm = true;

  if(esp_bt_gap_register_callback(DIOESP32BLUETOOTH_GapCallback) != ESP_OK) return false;
  if(esp_spp_register_callback(DIOESP32BLUETOOTH_SPPCallback) != ESP_OK)    return false;
  if(esp_spp_enhanced_init(&spp) != ESP_OK)                                 return false;

  for(int waited=0; !DIOESP32BLUETOOTH_sppini && (waited < DIOESP32BLUETOOTH_INITTIMEOUT); waited += 10) GEN_XSLEEP.MilliSeconds(10);
  if(!DIOESP32BLUETOOTH_sppini) return false;

  esp_bt_gap_set_device_name(DIOESP32BLUETOOTH_DEVICENAME);

  esp_bt_io_cap_t iocap = ESP_BT_IO_CAP_NONE;
  esp_bt_gap_set_security_param(ESP_BT_SP_IOCAP_MODE, &iocap, sizeof(uint8_t));
  #endif

  #ifdef DIO_STREAMBLUETOOTHLE_ACTIVE
  if(esp_ble_gap_register_callback(DIOESP32BLUETOOTH_BLEGapCallback) != ESP_OK) return false;
  if(esp_ble_gattc_register_callback(DIOESP32BLUETOOTH_GATTCallback) != ESP_OK) return false;
  if(esp_ble_gattc_app_register(0) != ESP_OK)                                   return false;

  esp_ble_gatt_set_local_mtu(DIOESP32BLUETOOTH_TXCHUNKSIZE);

  esp_ble_scan_params_t scan;
  memset(&scan, 0, sizeof(scan));
  scan.scan_type          = BLE_SCAN_TYPE_ACTIVE;
  scan.own_addr_type      = BLE_ADDR_TYPE_PUBLIC;
  scan.scan_filter_policy = BLE_SCAN_FILTER_ALLOW_ALL;
  scan.scan_interval      = ESP_BLE_GAP_SCAN_ITVL_MS(50);
  scan.scan_window        = ESP_BLE_GAP_SCAN_WIN_MS(30);
  scan.scan_duplicate     = BLE_SCAN_DUPLICATE_DISABLE;

  if(esp_ble_gap_set_scan_params(&scan) != ESP_OK) return false;

  for(int waited=0; ((DIOESP32BLUETOOTH_gattif == ESP_GATT_IF_NONE) || !DIOESP32BLUETOOTH_blescanready) && (waited < DIOESP32BLUETOOTH_INITTIMEOUT); waited += 10) GEN_XSLEEP.MilliSeconds(10);
  if((DIOESP32BLUETOOTH_gattif == ESP_GATT_IF_NONE) || !DIOESP32BLUETOOTH_blescanready) return false;
  #endif

  DIOESP32BLUETOOTH_isini = true;

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32BLUETOOTH::GetLocalMAC(XBYTE* MAC)
* @brief      Get the address of the local Bluetooth controller
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  MAC : MAC value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32BLUETOOTH::GetLocalMAC(XBYTE* MAC)
{
  if(!MAC || !Ini()) return false;

  const uint8_t* address = esp_bt_dev_get_address();
  if(!address) return false;

  memcpy(MAC, address, 6);

  return true;
}


#ifdef DIO_STREAMBLUETOOTH_ACTIVE

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32BLUETOOTH::Classic_ScanStart()
* @brief      Start discovering classic Bluetooth devices
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32BLUETOOTH::Classic_ScanStart()
{
  if(!Ini()) return false;
  if(DIOESP32BLUETOOTH_classicscan.isscanning) return false;

  DIOESP32BLUETOOTH_ScanClear(&DIOESP32BLUETOOTH_classicscan);
  DIOESP32BLUETOOTH_classicscan.isscanning = true;

  if(esp_bt_gap_start_discovery(ESP_BT_INQ_MODE_GENERAL_INQUIRY, DIOESP32BLUETOOTH_INQUIRYLENGTH, 0) != ESP_OK)
    {
      DIOESP32BLUETOOTH_classicscan.isscanning = false;
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32BLUETOOTH::Classic_IsScanning()
* @brief      Is discovering classic Bluetooth devices
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32BLUETOOTH::Classic_IsScanning()
{
  return DIOESP32BLUETOOTH_classicscan.isscanning;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32BLUETOOTH::Classic_ScanStop()
* @brief      Stop discovering classic Bluetooth devices
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32BLUETOOTH::Classic_ScanStop()
{
  if(!DIOESP32BLUETOOTH_classicscan.isscanning) return;

  esp_bt_gap_cancel_discovery();
  DIOESP32BLUETOOTH_classicscan.isscanning = false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32BLUETOOTH::Classic_ScanGetNext(DIOESP32BLUETOOTH_DEVICE& device)
* @brief      Get the next classic Bluetooth device found
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  device : device value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32BLUETOOTH::Classic_ScanGetNext(DIOESP32BLUETOOTH_DEVICE& device)
{
  return DIOESP32BLUETOOTH_ScanPop(&DIOESP32BLUETOOTH_classicscan, device);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32BLUETOOTH::SPP_Open(bool isserver, XBYTE* MAC, int channel, XSTRING* PIN)
* @brief      Open a serial port profile connection
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  isserver : isserver value.
* @param[in]  MAC : MAC value.
* @param[in]  channel : channel value.
* @param[in]  PIN : PIN value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32BLUETOOTH::SPP_Open(bool isserver, XBYTE* MAC, int channel, XSTRING* PIN)
{
  if(!Ini()) return false;
  if(DIOESP32BLUETOOTH_sppstate != DIOESP32BLUETOOTH_STATE_IDLE) return false;
  if(!isserver && !MAC) return false;

  DIOESP32BLUETOOTH_RxClear(&DIOESP32BLUETOOTH_spprx);

  DIOESP32BLUETOOTH_pinsize = 0;
  DIOESP32BLUETOOTH_sppsec  = ESP_SPP_SEC_NONE;

  if(PIN && !PIN->IsEmpty())
    {
      XBUFFER pin;
      if(!PIN->ConvertToUTF8(pin, false)) return false;
      if(pin.GetSize() > sizeof(DIOESP32BLUETOOTH_pin)) return false;

      memcpy(DIOESP32BLUETOOTH_pin, pin.Get(), pin.GetSize());
      DIOESP32BLUETOOTH_pinsize = (uint8_t)pin.GetSize();
      DIOESP32BLUETOOTH_sppsec  = ESP_SPP_SEC_AUTHENTICATE | ESP_SPP_SEC_ENCRYPT;
    }

  DIOESP32BLUETOOTH_sppserver  = isserver;
  DIOESP32BLUETOOTH_spphandle  = 0;
  DIOESP32BLUETOOTH_sppwriting = false;
  DIOESP32BLUETOOTH_sppcong    = false;
  DIOESP32BLUETOOTH_sppstate   = DIOESP32BLUETOOTH_STATE_CONNECTING;

  esp_err_t result;

  if(isserver)
    {
      result = esp_spp_start_srv(DIOESP32BLUETOOTH_sppsec, ESP_SPP_ROLE_SLAVE, (uint8_t)((channel > 0) ? channel : 0), DIOESP32BLUETOOTH_DEVICENAME);
    }
   else
    {
      memcpy(DIOESP32BLUETOOTH_sppmac, MAC, 6);

      if(channel > 0) result = esp_spp_connect(DIOESP32BLUETOOTH_sppsec, ESP_SPP_ROLE_MASTER, (uint8_t)channel, DIOESP32BLUETOOTH_sppmac);
       else           result = esp_spp_start_discovery(DIOESP32BLUETOOTH_sppmac);
    }

  if(result != ESP_OK)
    {
      DIOESP32BLUETOOTH_sppstate = DIOESP32BLUETOOTH_STATE_IDLE;
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32BLUETOOTH_STATE DIOESP32BLUETOOTH::SPP_GetState()
* @brief      Get the serial port profile connection state
* @ingroup    PLATFORM_ESP32
* 
* @return     DIOESP32BLUETOOTH_STATE : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32BLUETOOTH_STATE DIOESP32BLUETOOTH::SPP_GetState()
{
  return DIOESP32BLUETOOTH_sppstate;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOESP32BLUETOOTH::SPP_Read(XBYTE* buffer, XDWORD size)
* @brief      Read serial port profile data
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  buffer : buffer value.
* @param[in]  size : size value.
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOESP32BLUETOOTH::SPP_Read(XBYTE* buffer, XDWORD size)
{
  return DIOESP32BLUETOOTH_RxPop(&DIOESP32BLUETOOTH_spprx, buffer, size);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOESP32BLUETOOTH::SPP_Write(XBYTE* buffer, XDWORD size)
* @brief      Write serial port profile data
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  buffer : buffer value.
* @param[in]  size : size value.
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOESP32BLUETOOTH::SPP_Write(XBYTE* buffer, XDWORD size)
{
  if(DIOESP32BLUETOOTH_sppstate != DIOESP32BLUETOOTH_STATE_CONNECTED) return 0;
  if(DIOESP32BLUETOOTH_sppwriting || DIOESP32BLUETOOTH_sppcong)       return 0;
  if(!buffer || !size)                                                return 0;

  if(size > DIOESP32BLUETOOTH_TXCHUNKSIZE) size = DIOESP32BLUETOOTH_TXCHUNKSIZE;
  memcpy(DIOESP32BLUETOOTH_spptx, buffer, size);

  DIOESP32BLUETOOTH_sppwriting = true;

  if(esp_spp_write(DIOESP32BLUETOOTH_spphandle, (int)size, DIOESP32BLUETOOTH_spptx) != ESP_OK)
    {
      DIOESP32BLUETOOTH_sppwriting = false;
      return 0;
    }

  return size;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32BLUETOOTH::SPP_Close()
* @brief      Close the serial port profile connection
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32BLUETOOTH::SPP_Close()
{
  if(DIOESP32BLUETOOTH_sppstate == DIOESP32BLUETOOTH_STATE_IDLE) return;

  uint32_t handle = DIOESP32BLUETOOTH_spphandle;

  DIOESP32BLUETOOTH_sppstate  = DIOESP32BLUETOOTH_STATE_IDLE;
  DIOESP32BLUETOOTH_spphandle = 0;

  if(handle) esp_spp_disconnect(handle);

  if(DIOESP32BLUETOOTH_sppserver)
    {
      esp_bt_gap_set_scan_mode(ESP_BT_NON_CONNECTABLE, ESP_BT_NON_DISCOVERABLE);
      esp_spp_stop_srv();
      DIOESP32BLUETOOTH_sppserver = false;
    }
}


#endif


#ifdef DIO_STREAMBLUETOOTHLE_ACTIVE

/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32BLUETOOTH::BLE_ScanStart()
* @brief      Start scanning Bluetooth LE devices
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32BLUETOOTH::BLE_ScanStart()
{
  if(!Ini()) return false;
  if(DIOESP32BLUETOOTH_blescan.isscanning) return false;

  DIOESP32BLUETOOTH_ScanClear(&DIOESP32BLUETOOTH_blescan);
  DIOESP32BLUETOOTH_blescan.isscanning = true;

  if(esp_ble_gap_start_scanning(DIOESP32BLUETOOTH_BLESCANTIME) != ESP_OK)
    {
      DIOESP32BLUETOOTH_blescan.isscanning = false;
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32BLUETOOTH::BLE_IsScanning()
* @brief      Is scanning Bluetooth LE devices
* @ingroup    PLATFORM_ESP32
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32BLUETOOTH::BLE_IsScanning()
{
  return DIOESP32BLUETOOTH_blescan.isscanning;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32BLUETOOTH::BLE_ScanStop()
* @brief      Stop scanning Bluetooth LE devices
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32BLUETOOTH::BLE_ScanStop()
{
  if(!DIOESP32BLUETOOTH_blescan.isscanning) return;

  esp_ble_gap_stop_scanning();
  DIOESP32BLUETOOTH_blescan.isscanning = false;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32BLUETOOTH::BLE_ScanGetNext(DIOESP32BLUETOOTH_DEVICE& device)
* @brief      Get the next Bluetooth LE device found
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  device : device value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32BLUETOOTH::BLE_ScanGetNext(DIOESP32BLUETOOTH_DEVICE& device)
{
  return DIOESP32BLUETOOTH_ScanPop(&DIOESP32BLUETOOTH_blescan, device);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         bool DIOESP32BLUETOOTH::GATT_Open(XBYTE* MAC, XSTRING* serviceUUID, XSTRING* characteristicUUID)
* @brief      Connect to a GATT characteristic
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  MAC : MAC value.
* @param[in]  serviceUUID : serviceUUID value.
* @param[in]  characteristicUUID : characteristicUUID value.
* 
* @return     bool : true if the operation is successful; otherwise false.
* 
* --------------------------------------------------------------------------------------------------------------------*/
bool DIOESP32BLUETOOTH::GATT_Open(XBYTE* MAC, XSTRING* serviceUUID, XSTRING* characteristicUUID)
{
  if(!MAC || !Ini()) return false;
  if(DIOESP32BLUETOOTH_gattstate != DIOESP32BLUETOOTH_STATE_IDLE) return false;

  if(!DIOESP32BLUETOOTH_ParseUUID(characteristicUUID, &DIOESP32BLUETOOTH_gattchar)) return false;

  memset(&DIOESP32BLUETOOTH_gattservice, 0, sizeof(DIOESP32BLUETOOTH_gattservice));
  if(serviceUUID && !serviceUUID->IsEmpty())
    {
      if(!DIOESP32BLUETOOTH_ParseUUID(serviceUUID, &DIOESP32BLUETOOTH_gattservice)) return false;
    }

  BLE_ScanStop();

  esp_ble_addr_type_t addresstype = BLE_ADDR_TYPE_PUBLIC;
  bool                known       = false;

  portENTER_CRITICAL(&DIOESP32BLUETOOTH_lock);
  for(int c=0; c<DIOESP32BLUETOOTH_bleknowncount; c++)
    {
      if(!memcmp(DIOESP32BLUETOOTH_bleknown[c].MAC, MAC, 6))
        {
          addresstype = (esp_ble_addr_type_t)DIOESP32BLUETOOTH_bleknown[c].addresstype;
          known       = true;
          break;
        }
    }
  portEXIT_CRITICAL(&DIOESP32BLUETOOTH_lock);

  // Static random addresses have their two most significant bits set.
  if(!known && ((MAC[0] & 0xC0) == 0xC0)) addresstype = BLE_ADDR_TYPE_RANDOM;

  DIOESP32BLUETOOTH_RxClear(&DIOESP32BLUETOOTH_gattrx);

  memcpy(DIOESP32BLUETOOTH_gattmac, MAC, 6);
  DIOESP32BLUETOOTH_gattstart   = 0;
  DIOESP32BLUETOOTH_gattend     = 0;
  DIOESP32BLUETOOTH_gatthandle  = 0;
  DIOESP32BLUETOOTH_gattprops   = 0;
  DIOESP32BLUETOOTH_gattmtu     = 23;
  DIOESP32BLUETOOTH_gattlinked  = false;
  DIOESP32BLUETOOTH_gattwriting = false;
  DIOESP32BLUETOOTH_gattstate   = DIOESP32BLUETOOTH_STATE_CONNECTING;

  esp_ble_gatt_creat_conn_params_t params;
  memset(&params, 0, sizeof(params));
  memcpy(params.remote_bda, MAC, 6);
  params.remote_addr_type = addresstype;
  params.own_addr_type    = BLE_ADDR_TYPE_PUBLIC;
  params.is_direct        = true;
  params.is_aux           = false;
  params.phy_mask         = 0;

  if(esp_ble_gattc_enh_open(DIOESP32BLUETOOTH_gattif, &params) != ESP_OK)
    {
      DIOESP32BLUETOOTH_gattstate = DIOESP32BLUETOOTH_STATE_IDLE;
      return false;
    }

  return true;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         DIOESP32BLUETOOTH_STATE DIOESP32BLUETOOTH::GATT_GetState()
* @brief      Get the GATT connection state
* @ingroup    PLATFORM_ESP32
* 
* @return     DIOESP32BLUETOOTH_STATE : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
DIOESP32BLUETOOTH_STATE DIOESP32BLUETOOTH::GATT_GetState()
{
  return DIOESP32BLUETOOTH_gattstate;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOESP32BLUETOOTH::GATT_Read(XBYTE* buffer, XDWORD size)
* @brief      Read data received from the GATT characteristic
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  buffer : buffer value.
* @param[in]  size : size value.
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOESP32BLUETOOTH::GATT_Read(XBYTE* buffer, XDWORD size)
{
  return DIOESP32BLUETOOTH_RxPop(&DIOESP32BLUETOOTH_gattrx, buffer, size);
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         XDWORD DIOESP32BLUETOOTH::GATT_Write(XBYTE* buffer, XDWORD size)
* @brief      Write data to the GATT characteristic
* @ingroup    PLATFORM_ESP32
* 
* @param[in]  buffer : buffer value.
* @param[in]  size : size value.
* 
* @return     XDWORD : Requested value.
* 
* --------------------------------------------------------------------------------------------------------------------*/
XDWORD DIOESP32BLUETOOTH::GATT_Write(XBYTE* buffer, XDWORD size)
{
  if(DIOESP32BLUETOOTH_gattstate != DIOESP32BLUETOOTH_STATE_CONNECTED) return 0;
  if(DIOESP32BLUETOOTH_gattwriting || !buffer || !size)                return 0;

  esp_gatt_write_type_t type;
  if(DIOESP32BLUETOOTH_gattprops & ESP_GATT_CHAR_PROP_BIT_WRITE)         type = ESP_GATT_WRITE_TYPE_RSP;
   else if(DIOESP32BLUETOOTH_gattprops & ESP_GATT_CHAR_PROP_BIT_WRITE_NR) type = ESP_GATT_WRITE_TYPE_NO_RSP;
   else return 0;

  XDWORD maxsize = (DIOESP32BLUETOOTH_gattmtu > 3) ? (XDWORD)(DIOESP32BLUETOOTH_gattmtu - 3) : 20;
  if(maxsize > DIOESP32BLUETOOTH_TXCHUNKSIZE) maxsize = DIOESP32BLUETOOTH_TXCHUNKSIZE;
  if(size > maxsize) size = maxsize;

  memcpy(DIOESP32BLUETOOTH_gatttx, buffer, size);

  DIOESP32BLUETOOTH_gattwriting = true;

  if(esp_ble_gattc_write_char(DIOESP32BLUETOOTH_gattif, DIOESP32BLUETOOTH_gattconn, DIOESP32BLUETOOTH_gatthandle, (uint16_t)size, DIOESP32BLUETOOTH_gatttx, type, ESP_GATT_AUTH_REQ_NONE) != ESP_OK)
    {
      DIOESP32BLUETOOTH_gattwriting = false;
      return 0;
    }

  return size;
}


/**-------------------------------------------------------------------------------------------------------------------
* 
* @fn         void DIOESP32BLUETOOTH::GATT_Close()
* @brief      Close the GATT connection
* @ingroup    PLATFORM_ESP32
* 
* --------------------------------------------------------------------------------------------------------------------*/
void DIOESP32BLUETOOTH::GATT_Close()
{
  if(DIOESP32BLUETOOTH_gattstate == DIOESP32BLUETOOTH_STATE_IDLE) return;

  DIOESP32BLUETOOTH_STATE state = DIOESP32BLUETOOTH_gattstate;
  DIOESP32BLUETOOTH_gattstate = DIOESP32BLUETOOTH_STATE_IDLE;

  if(DIOESP32BLUETOOTH_gatthandle && (DIOESP32BLUETOOTH_gattprops & (ESP_GATT_CHAR_PROP_BIT_NOTIFY | ESP_GATT_CHAR_PROP_BIT_INDICATE)))
    {
      esp_ble_gattc_unregister_for_notify(DIOESP32BLUETOOTH_gattif, DIOESP32BLUETOOTH_gattmac, DIOESP32BLUETOOTH_gatthandle);
    }

  if(DIOESP32BLUETOOTH_gattlinked)
    {
      esp_ble_gattc_close(DIOESP32BLUETOOTH_gattif, DIOESP32BLUETOOTH_gattconn);
      DIOESP32BLUETOOTH_gattlinked = false;
    }
   else
    {
      if(state == DIOESP32BLUETOOTH_STATE_CONNECTING)
        {
          esp_ble_gattc_cancel_open_params_t params;
          memset(&params, 0, sizeof(params));
          params.gattc_if = DIOESP32BLUETOOTH_gattif;
          memcpy(params.remote_bda, DIOESP32BLUETOOTH_gattmac, 6);
          esp_ble_gattc_cancel_open(&params);
        }
    }
}


#endif
