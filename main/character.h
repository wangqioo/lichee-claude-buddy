/**
 * @file character.h
 * @brief GIF character rendering (simplified)
 * 
 * Uses AnimatedGIF library to decode and render GIF files.
 * For MVP, this provides basic GIF playback from SPIFFS.
 */

#pragma once

#include <stdint.h>
#include <stdbool.h>
#include "buddy.h"

#ifdef __cplusplus
extern "C" {
#endif

// Initialize GIF character subsystem
void character_init(void);

// Set current persona state for GIF rendering
void character_set_state(PersonaState state);

// Check if a GIF character is available
bool character_available(void);

// Force redraw next frame
void character_invalidate(void);

// Control peek mode
void character_set_peek(bool peek);

// Render current GIF frame
void character_render(void);

#ifdef __cplusplus
}
#endif
