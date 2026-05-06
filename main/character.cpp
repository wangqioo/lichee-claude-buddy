/**
 * @file character.cpp
 * @brief GIF character rendering — simplified MVP version
 * 
 * Reads GIF files from SPIFFS /characters/ directory and renders them.
 * For MVP: if no GIF available, returns false and ASCII pets are used.
 */

#include "character.h"
#include "display.h"
#include "esp_log.h"
#include <string.h>

#define TAG "character"

static bool _available = false;
static bool _peek = false;
static PersonaState _state = P_IDLE;

void character_init(void) {
    // Check if /spiffs/characters/manifest.json exists
    FILE *f = fopen("/spiffs/characters/manifest.json", "r");
    if (f) {
        fclose(f);
        _available = true;
        ESP_LOGI(TAG, "GIF character pack found");
    } else {
        _available = false;
        ESP_LOGI(TAG, "No GIF character pack, using ASCII pets");
    }
}

void character_set_state(PersonaState state) {
    _state = state;
}

bool character_available(void) {
    return _available;
}

void character_invalidate(void) {
    // Force redraw on next render
}

void character_set_peek(bool peek) {
    _peek = peek;
}

void character_render(void) {
    // MVP: GIF rendering is a stub. Full implementation would:
    // 1. Read manifest.json to find the GIF file for current state
    // 2. Use AnimatedGIF library to decode next frame
    // 3. Draw to framebuffer using display_draw_bitmap
    
    // For now, just display a placeholder
    if (!_available) return;
    
    (void)_peek;
    (void)_state;
    // TODO: Implement full GIF rendering
    ESP_LOGD(TAG, "GIF render stub: state=%d peek=%d", _state, _peek);
}
