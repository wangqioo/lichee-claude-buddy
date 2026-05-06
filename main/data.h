/**
 * @file data.h
 * @brief Claude Desktop BLE wire protocol parser
 * 
 * Parses heartbeat snapshots, turn events, permissions, time sync,
 * and other JSON commands received over BLE.
 * Adapted from original claude-desktop-buddy data.h
 */

#pragma once

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// State snapshot from Claude Desktop
typedef struct {
    uint8_t  sessions_total;
    uint8_t  sessions_running;
    uint8_t  sessions_waiting;
    bool     recently_completed;
    uint32_t tokens_today;
    uint32_t last_updated;
    char     msg[48];
    bool     connected;

    // Recent transcript lines
    char     lines[8][92];
    uint8_t  n_lines;
    uint16_t line_gen;  // bumps when lines change

    // Pending permission prompt
    char     prompt_id[40];
    char     prompt_tool[20];
    char     prompt_hint[44];
} TamaState;

// Initialize the data layer
void data_init(void);

// Poll for new data from BLE (non-blocking, call each loop iteration)
void data_poll(TamaState *out);

// Check if connected to Claude Desktop (data received in last 30s)
bool data_connected(void);

// Check if BLE is currently the active transport
bool data_bt_active(void);

// Demo mode: auto-cycle fake scenarios
void data_set_demo(bool on);
bool data_demo(void);

// Time sync from desktop
bool data_rtc_valid(void);

// Get scenario name for debugging
const char *data_scenario_name(void);

// Send a command to the desktop
void data_send_cmd(const char *json);

#ifdef __cplusplus
}
#endif
