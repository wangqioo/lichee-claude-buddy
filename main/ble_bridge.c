/**
 * @file ble_bridge.c
 * @brief BLE Nordic UART Service implementation using ESP-IDF Bluedroid
 * 
 * Wire protocol:
 *   Service UUID:  6e400001-b5a3-f393-e0a9-e50e24dcca9e
 *   RX (desktop→dev): 6e400002-... (write)
 *   TX (dev→desktop): 6e400003-... (notify)
 * 
 * Advertise name: "Claude-XXXX" (XXXX = last 2 bytes of BT MAC)
 */

#include "ble_bridge.h"
#include "esp_bt.h"
#include "esp_bt_main.h"
#include "esp_gap_ble_api.h"
#include "esp_gatts_api.h"
#include "esp_gatt_common_api.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/ringbuf.h"
#include "nvs_flash.h"
#include <string.h>

#define TAG "ble_bridge"

// Nordic UART Service UUIDs
#define NUS_SERVICE_UUID          "6E400001-B5A3-F393-E0A9-E50E24DCCA9E"
#define NUS_CHAR_TX_UUID          "6E400003-B5A3-F393-E0A9-E50E24DCCA9E"  // device→desktop (notify)
#define NUS_CHAR_RX_UUID          "6E400002-B5A3-F393-E0A9-E50E24DCCA9E"  // desktop→device (write)

// Application IDs
#define APP_ID                    0
#define NUS_SERVICE_HANDLE_IDX    0
#define NUS_CHAR_TX_HANDLE_IDX    1
#define NUS_CHAR_RX_HANDLE_IDX    2
#define NUS_MAX_HANDLES           8

// GATT handles
static uint16_t nus_service_handle = 0;
static uint16_t nus_char_tx_handle  = 0;
static uint16_t nus_char_rx_handle  = 0;
static uint16_t nus_char_rx_cccd_handle = 0;

static uint16_t gl_profile_tab[APP_ID][NUS_MAX_HANDLES];
static esp_gatt_if_t gatts_if = ESP_GATT_IF_NONE;
static uint16_t conn_id = 0;
static bool is_connected = false;
static bool is_secure = false;
static char device_name[16] = "Claude";

// Ring buffer for received data (desktop → device)
static RingbufHandle_t rx_ringbuf = NULL;

// Notify semaphore (limit TX congestion)
static SemaphoreHandle_t notify_sem = NULL;

// --- GATT Event Handler ---
static void gatts_event_handler(esp_gatts_cb_event_t event, esp_gatt_if_t gatts_if,
                                 esp_ble_gatts_cb_param_t *param) {
    switch (event) {
    case ESP_GATTS_REG_EVT:
        ESP_LOGI(TAG, "GATT server registered, app_id=%d", param->reg.app_id);
        esp_ble_gap_set_device_name(device_name);
        // Set advertising data
        esp_ble_adv_data_t adv_data = {0};
        adv_data.set_scan_rsp = false;
        adv_data.include_name = true;
        adv_data.include_txpower = false;
        adv_data.flag = (ESP_BLE_ADV_FLAG_GEN_DISC | ESP_BLE_ADV_FLAG_BREDR_NOT_SPT);
        esp_ble_gap_config_adv_data(&adv_data);
        // Create NUS service
        esp_ble_gatts_create_service(gatts_if, APP_ID, NUS_SERVICE_HANDLE_IDX, NUS_SERVICE_HANDLE_IDX);
        break;

    case ESP_GATTS_READ_EVT:
        break;

    case ESP_GATTS_WRITE_EVT: {
        // Desktop writes to RX characteristic → push to ring buffer
        esp_ble_gatts_cb_param_t *write_param = &param->write;
        if (write_param->handle == nus_char_rx_handle && write_param->len > 0) {
            BaseType_t xHigherPriorityTaskWoken = pdFALSE;
            xRingbufferSendFromISR(rx_ringbuf, write_param->value, write_param->len, &xHigherPriorityTaskWoken);
            if (xHigherPriorityTaskWoken) {
                portYIELD_FROM_ISR();
            }
        }
        // Handle CCCD write for TX characteristic
        if (write_param->handle == nus_char_rx_cccd_handle) {
            bool notify_enabled = (write_param->value[0] & 0x01) != 0;
            ESP_LOGI(TAG, "CCCD notify %s", notify_enabled ? "enabled" : "disabled");
            if (notify_enabled && notify_sem) {
                xSemaphoreGive(notify_sem);
            }
        }
        esp_ble_gatts_send_response(gatts_if, param->write.conn_id,
                                     param->write.trans_id, ESP_GATT_OK, NULL);
        break;
    }

    case ESP_GATTS_MTU_EVT:
        ESP_LOGI(TAG, "MTU changed: %d", param->mtu.mtu);
        break;

    case ESP_GATTS_CONNECT_EVT:
        conn_id = param->connect.conn_id;
        is_connected = true;
        is_secure = false;
        ESP_LOGI(TAG, "BLE connected, conn_id=%d", conn_id);
        // Update connection parameters for faster data
        esp_ble_conn_update_params_t conn_params = {0};
        memcpy(conn_params.bda, param->connect.remote_bda, sizeof(esp_bd_addr_t));
        conn_params.latency = 0;
        conn_params.max_int = 0x20;    // 40ms
        conn_params.min_int = 0x10;    // 20ms
        conn_params.timeout = 400;     // 4s
        esp_ble_gap_update_conn_params(&conn_params);
        break;

    case ESP_GATTS_DISCONNECT_EVT:
        is_connected = false;
        is_secure = false;
        conn_id = 0;
        ESP_LOGI(TAG, "BLE disconnected");
        // Restart advertising
        esp_ble_gap_start_advertising(gl_profile_tab[APP_ID][NUS_SERVICE_HANDLE_IDX]);
        break;

    case ESP_GATTS_CREATE_EVT:
        gl_profile_tab[APP_ID][param->create.service_id.id.inst_id] = param->create.service_handle;
        nus_service_handle = param->create.service_handle;
        ESP_LOGI(TAG, "NUS service created, handle=%d", nus_service_handle);
        
        // Add TX characteristic (device→desktop, notify)
        esp_bt_uuid_t char_tx_uuid;
        char_tx_uuid.len = ESP_UUID_LEN_128;
        sscanf(NUS_CHAR_TX_UUID,
               "%02hhx%02hhx%02hhx%02hhx-%02hhx%02hhx-%02hhx%02hhx-%02hhx%02hhx-%02hhx%02hhx%02hhx%02hhx%02hhx%02hhx",
               &char_tx_uuid.uuid.uuid128[15], &char_tx_uuid.uuid.uuid128[14],
               &char_tx_uuid.uuid.uuid128[13], &char_tx_uuid.uuid.uuid128[12],
               &char_tx_uuid.uuid.uuid128[11], &char_tx_uuid.uuid.uuid128[10],
               &char_tx_uuid.uuid.uuid128[9],  &char_tx_uuid.uuid.uuid128[8],
               &char_tx_uuid.uuid.uuid128[7],  &char_tx_uuid.uuid.uuid128[6],
               &char_tx_uuid.uuid.uuid128[5],  &char_tx_uuid.uuid.uuid128[4],
               &char_tx_uuid.uuid.uuid128[3],  &char_tx_uuid.uuid.uuid128[2],
               &char_tx_uuid.uuid.uuid128[1],  &char_tx_uuid.uuid.uuid128[0]);

        esp_gatt_char_prop_t tx_prop = ESP_GATT_CHAR_PROP_BIT_NOTIFY;
        esp_ble_gatts_add_char(nus_service_handle, &char_tx_uuid,
                               ESP_GATT_PERM_READ,
                               tx_prop,
                               NULL, NULL);
        break;

    case ESP_GATTS_ADD_CHAR_EVT: {
        uint16_t handle = param->add_char.attr_handle;
        if (gl_profile_tab[APP_ID][NUS_CHAR_TX_HANDLE_IDX] == 0) {
            // TX characteristic added
            gl_profile_tab[APP_ID][NUS_CHAR_TX_HANDLE_IDX] = handle;
            nus_char_tx_handle = handle;
            
            // Add CCCD descriptor for TX
            esp_bt_uuid_t desc_uuid = {
                .len = ESP_UUID_LEN_16,
                .uuid = {.uuid16 = ESP_GATT_UUID_CHAR_CLIENT_CONFIG}
            };
            esp_ble_gatts_add_char_descr(nus_service_handle, &desc_uuid,
                                         ESP_GATT_PERM_READ | ESP_GATT_PERM_WRITE,
                                         NULL, NULL);
        } else if (gl_profile_tab[APP_ID][NUS_CHAR_TX_HANDLE_IDX] != 0 &&
                   nus_char_rx_handle == 0 && nus_char_rx_cccd_handle == 0) {
            // CCCD handle for TX
            nus_char_rx_cccd_handle = handle;
            
            // Now add RX characteristic (desktop→device, write, write_no_response)
            esp_bt_uuid_t char_rx_uuid;
            char_rx_uuid.len = ESP_UUID_LEN_128;
            sscanf(NUS_CHAR_RX_UUID,
                   "%02hhx%02hhx%02hhx%02hhx-%02hhx%02hhx-%02hhx%02hhx-%02hhx%02hhx-%02hhx%02hhx%02hhx%02hhx%02hhx%02hhx",
                   &char_rx_uuid.uuid.uuid128[15], &char_rx_uuid.uuid.uuid128[14],
                   &char_rx_uuid.uuid.uuid128[13], &char_rx_uuid.uuid.uuid128[12],
                   &char_rx_uuid.uuid.uuid128[11], &char_rx_uuid.uuid.uuid128[10],
                   &char_rx_uuid.uuid.uuid128[9],  &char_rx_uuid.uuid.uuid128[8],
                   &char_rx_uuid.uuid.uuid128[7],  &char_rx_uuid.uuid.uuid128[6],
                   &char_rx_uuid.uuid.uuid128[5],  &char_rx_uuid.uuid.uuid128[4],
                   &char_rx_uuid.uuid.uuid128[3],  &char_rx_uuid.uuid.uuid128[2],
                   &char_rx_uuid.uuid.uuid128[1],  &char_rx_uuid.uuid.uuid128[0]);

            esp_gatt_char_prop_t rx_prop = ESP_GATT_CHAR_PROP_BIT_WRITE;
            esp_ble_gatts_add_char(nus_service_handle, &char_rx_uuid,
                                   ESP_GATT_PERM_WRITE,
                                   rx_prop,
                                   NULL, NULL);
        } else {
            // RX characteristic added
            gl_profile_tab[APP_ID][NUS_CHAR_RX_HANDLE_IDX] = handle;
            nus_char_rx_handle = handle;
            
            // Service is complete, start service and advertising
            esp_ble_gatts_start_service(nus_service_handle);
            
            esp_ble_adv_params_t adv_params = {0};
            adv_params.adv_int_min = 0x20;
            adv_params.adv_int_max = 0x30;
            adv_params.adv_type = ADV_TYPE_IND;
            adv_params.own_addr_type = BLE_ADDR_TYPE_PUBLIC;
            adv_params.channel_map = ADV_CHNL_ALL;
            adv_params.adv_filter_policy = ADV_FILTER_ALLOW_SCAN_ANY_CON_ANY;
            esp_ble_gap_start_advertising(&adv_params);
            ESP_LOGI(TAG, "NUS service started, advertising as '%s'", device_name);
        }
        break;
    }

    case ESP_GATTS_ADD_CHAR_DESCR_EVT:
        break;

    case ESP_GATTS_START_EVT:
        ESP_LOGI(TAG, "Service started");
        break;

    default:
        break;
    }
}

// --- GAP Event Handler ---
static void gap_event_handler(esp_gap_ble_cb_event_t event, esp_ble_gap_cb_param_t *param) {
    switch (event) {
    case ESP_GAP_BLE_ADV_DATA_SET_COMPLETE_EVT:
        ESP_LOGI(TAG, "Advertising data configured");
        break;

    case ESP_GAP_BLE_SEC_REQ_EVT:
        ESP_LOGI(TAG, "Security request received");
        esp_ble_set_encryption(param->sec_req.bd_addr, ESP_BLE_SEC_ENCRYPT);
        break;

    case ESP_GAP_BLE_AUTH_CMPL_EVT:
        if (param->ble_security.auth_cmpl.success) {
            is_secure = true;
            ESP_LOGI(TAG, "BLE encryption established");
        } else {
            ESP_LOGI(TAG, "BLE encryption failed, reason=0x%x",
                     param->ble_security.auth_cmpl.fail_reason);
        }
        break;

    case ESP_GAP_BLE_KEY_EVT:
        ESP_LOGI(TAG, "BLE key event (pairing)");
        break;

    case ESP_GAP_BLE_NC_REQ_EVT:
        ESP_LOGI(TAG, "Numeric comparison request (passkey)");
        // Accept any passkey for simplicity
        esp_ble_confirm_reply(param->ble_security.ble_req.bd_addr, true);
        break;

    case ESP_GAP_BLE_PASSKEY_NOTIF_EVT:
        ESP_LOGI(TAG, "Passkey: %06u", param->ble_security.key_notif.passkey);
        break;

    default:
        break;
    }
}

// --- Public API ---
esp_err_t ble_bridge_init(const char *name) {
    if (name) {
        strncpy(device_name, name, sizeof(device_name) - 1);
        device_name[sizeof(device_name) - 1] = 0;
    }

    // Create ring buffer for RX data
    rx_ringbuf = xRingbufferCreate(4096, RINGBUF_TYPE_BYTEBUF);
    if (!rx_ringbuf) {
        ESP_LOGE(TAG, "Failed to create RX ring buffer");
        return ESP_ERR_NO_MEM;
    }

    // Create notify semaphore
    notify_sem = xSemaphoreCreateBinary();

    // Release BLE classic memory (not needed)
    ESP_ERROR_CHECK(esp_bt_controller_mem_release(ESP_BT_MODE_CLASSIC_BT));

    // Initialize BT controller
    esp_bt_controller_config_t bt_cfg = BT_CONTROLLER_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_bt_controller_init(&bt_cfg));
    ESP_ERROR_CHECK(esp_bt_controller_enable(ESP_BT_MODE_BLE));

    // Initialize Bluedroid stack
    ESP_ERROR_CHECK(esp_bluedroid_init());
    ESP_ERROR_CHECK(esp_bluedroid_enable());

    // Register GAP and GATT callbacks
    ESP_ERROR_CHECK(esp_ble_gap_register_callback(gap_event_handler));
    ESP_ERROR_CHECK(esp_ble_gatts_register_callback(gatts_event_handler));
    ESP_ERROR_CHECK(esp_ble_gatts_app_register(APP_ID));

    // Set security IO capability
    esp_ble_auth_req_t auth_req = ESP_LE_AUTH_REQ_SC_BOND;
    esp_ble_io_cap_t iocap = ESP_IO_CAP_NONE;  // Just Works pairing
    esp_ble_gap_set_security_param(ESP_BLE_SM_AUTHEN_REQ_MODE, &auth_req, sizeof(auth_req));
    esp_ble_gap_set_security_param(ESP_BLE_SM_IOCAP_MODE, &iocap, sizeof(iocap));
    
    // Customize device name
    uint8_t mac[6];
    esp_read_mac(mac, ESP_MAC_BT);
    snprintf(device_name, sizeof(device_name), "Claude-%02X%02X", mac[4], mac[5]);
    esp_ble_gap_set_device_name(device_name);

    ESP_LOGI(TAG, "BLE bridge initialized as '%s'", device_name);
    return ESP_OK;
}

esp_err_t ble_bridge_write(const uint8_t *data, size_t len) {
    if (!is_connected || !nus_char_tx_handle) {
        return ESP_ERR_INVALID_STATE;
    }

    // Wait for notification semaphore to avoid TX congestion
    if (xSemaphoreTake(notify_sem, pdMS_TO_TICKS(100)) != pdTRUE) {
        return ESP_ERR_TIMEOUT;
    }

    esp_err_t ret = esp_ble_gatts_send_indicate(gatts_if, conn_id,
                                                 nus_char_tx_handle, len,
                                                 (uint8_t *)data, false);
    return ret;
}

int ble_bridge_available(void) {
    if (!rx_ringbuf) return 0;
    size_t item_size;
    if (xRingbufferReceive(rx_ringbuf, &item_size, 0) != NULL) {
        // Put it back — we just wanted to peek
        // Ring buffer doesn't support peek, so this is approximate
        return (int)item_size;
    }
    return 0;
}

int ble_bridge_read(void) {
    if (!rx_ringbuf) return -1;
    size_t item_size;
    uint8_t *data = (uint8_t *)xRingbufferReceiveUpTo(rx_ringbuf, &item_size, 0, 1);
    if (data && item_size > 0) {
        int byte = data[0];
        vRingbufferReturnItem(rx_ringbuf, data);
        // Consume the byte by reading into a single-byte buffer
        uint8_t discard;
        xRingbufferReceive(rx_ringbuf, &item_size, 0);
        return byte;
    }
    return -1;
}

bool ble_bridge_connected(void) {
    return is_connected;
}

esp_err_t ble_bridge_clear_bonds(void) {
    // Erase bond data from NVS
    nvs_handle_t nvs_handle;
    esp_err_t ret = nvs_open("ble_bonds", NVS_READWRITE, &nvs_handle);
    if (ret == ESP_OK) {
        nvs_erase_all(nvs_handle);
        nvs_commit(nvs_handle);
        nvs_close(nvs_handle);
    }
    // Also remove bonds via Bluedroid
    esp_ble_remove_bond_device_all();
    ESP_LOGI(TAG, "BLE bonds cleared");
    return ESP_OK;
}

bool ble_bridge_is_secure(void) {
    return is_secure;
}
