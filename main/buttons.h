/**
 * @file buttons.h
 * @brief Input handling: BOOT key (GPIO0) + optional touch
 */

#pragma once

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// Button event types
typedef enum {
    BTN_NONE = 0,
    BTN_SHORT,    // < 500ms press
    BTN_LONG,     // > 1000ms press  
    BTN_DOUBLE,   // double-click
} ButtonEvent;

// Init button GPIO + install ISR
void buttons_init(void);

// Poll for latest button event (non-blocking, clears after read)
ButtonEvent buttons_poll(void);

// Check if button is currently held
bool buttons_is_held(void);

// Check if BOOT key was held during startup (for factory reset)
bool buttons_startup_held(void);

#ifdef __cplusplus
}
#endif
