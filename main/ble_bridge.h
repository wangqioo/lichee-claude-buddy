/**
 * @file ble_bridge.h
 * @brief BLE Nordic UART Service bridge for ESP-IDF Bluedroid
 * 
 * Advertises as "Claude-XXXX" and provides the Nordic UART Service:
 * - RX characteristic: desktop writes to device
 * - TX characteristic: device notifies to desktop
 * 
 * Protocol: newline-delimited JSON over BLE
 */

#pragma once

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialize BLE with the given device name suffix.
 * Advertises "Claude-XXXX" where XXXX = last 2 bytes of BT MAC.
 */
esp_err_t ble_bridge_init(const char *name);

/**
 * @brief Write bytes to the TX characteristic (sends notification to desktop).
 * Data is queued and sent as fast as the BLE stack allows.
 */
esp_err_t ble_bridge_write(const uint8_t *data, size_t len);

/**
 * @brief Check if any BLE data is available for reading.
 * @return number of bytes available
 */
int ble_bridge_available(void);

/**
 * @brief Read one byte from the BLE RX buffer.
 * @return byte value (0-255), or -1 if no data
 */
int ble_bridge_read(void);

/**
 * @brief Check if BLE is connected to a desktop client.
 */
bool ble_bridge_connected(void);

/**
 * @brief Clear stored BLE bonds (unpair).
 */
esp_err_t ble_bridge_clear_bonds(void);

/**
 * @brief Check if the link is encrypted (LE Secure Connections).
 */
bool ble_bridge_is_secure(void);

#ifdef __cplusplus
}
#endif
