/**
 * @file buddy.cpp
 * @brief ASCII pet dispatch and rendering
 */

#include "buddy.h"
#include "display.h"
#include "stats.h"
#include "esp_log.h"
#include <string.h>

#define TAG "buddy"

// Species count
static const uint8_t SPECIES_COUNT = 18;
static const char *species_names[] = {
    "blob", "axolotl", "cactus", "capybara", "cat", "chonk",
    "dragon", "duck", "ghost", "goose", "mushroom", "octopus",
    "owl", "penguin", "rabbit", "robot", "snail", "turtle"
};

// Species-specific palettes
static const Palette species_palettes[18] = {
    // blob
    {0x07E0, 0x0000, 0xFFFF, 0x8410, 0x0000},
    // axolotl
    {0xFCDF, 0x18E3, 0xFFFF, 0xAD55, 0x0000},
    // cactus
    {0x07E0, 0x0000, 0xFFFF, 0x8410, 0x0000},
    // capybara
    {0xBDD7, 0x0000, 0xFFFF, 0x8410, 0x0000},
    // cat
    {0xFFFF, 0x0000, 0x0000, 0x8410, 0x0000},
    // chonk
    {0xFDA0, 0x0000, 0xFFFF, 0x8410, 0x0000},
    // dragon
    {0x07E0, 0x0000, 0xFFFF, 0x8410, 0x0000},
    // duck
    {0xFFE0, 0x0000, 0xFFFF, 0x8410, 0x0000},
    // ghost
    {0xFFFF, 0x0000, 0x001F, 0x8410, 0x0000},
    // goose
    {0xFFFF, 0x0000, 0xF800, 0x8410, 0x0000},
    // mushroom
    {0xF800, 0x0000, 0xFFFF, 0x8410, 0x0000},
    // octopus
    {0xFCDF, 0x0000, 0xFFFF, 0x8410, 0x0000},
    // owl
    {0xBDD7, 0x0000, 0xFFFF, 0x8410, 0x0000},
    // penguin
    {0x0000, 0xFFFF, 0x0000, 0x8410, 0xFFFF},
    // rabbit
    {0xFFFF, 0x0000, 0xFCDF, 0x8410, 0x0000},
    // robot
    {0x8410, 0x0000, 0x07E0, 0x4A69, 0x0000},
    // snail
    {0x07FF, 0x0000, 0xFFFF, 0x8410, 0x0000},
    // turtle
    {0x07E0, 0x0000, 0xFFFF, 0x8410, 0x0000},
};

static uint8_t _species_idx = 0;
static Palette _current_palette;
static bool    _peek = false;
static PersonaState _last_state = P_SLEEP;
static uint32_t _frame_counter = 0;

// Forward declarations of species render functions
extern void buddy_blob_render(int cx, int yb, PersonaState st, uint8_t frame);
extern void buddy_axolotl_render(int cx, int yb, PersonaState st, uint8_t frame);
extern void buddy_cactus_render(int cx, int yb, PersonaState st, uint8_t frame);
extern void buddy_capybara_render(int cx, int yb, PersonaState st, uint8_t frame);
extern void buddy_cat_render(int cx, int yb, PersonaState st, uint8_t frame);
extern void buddy_chonk_render(int cx, int yb, PersonaState st, uint8_t frame);
extern void buddy_dragon_render(int cx, int yb, PersonaState st, uint8_t frame);
extern void buddy_duck_render(int cx, int yb, PersonaState st, uint8_t frame);
extern void buddy_ghost_render(int cx, int yb, PersonaState st, uint8_t frame);
extern void buddy_goose_render(int cx, int yb, PersonaState st, uint8_t frame);
extern void buddy_mushroom_render(int cx, int yb, PersonaState st, uint8_t frame);
extern void buddy_octopus_render(int cx, int yb, PersonaState st, uint8_t frame);
extern void buddy_owl_render(int cx, int yb, PersonaState st, uint8_t frame);
extern void buddy_penguin_render(int cx, int yb, PersonaState st, uint8_t frame);
extern void buddy_rabbit_render(int cx, int yb, PersonaState st, uint8_t frame);
extern void buddy_robot_render(int cx, int yb, PersonaState st, uint8_t frame);
extern void buddy_snail_render(int cx, int yb, PersonaState st, uint8_t frame);
extern void buddy_turtle_render(int cx, int yb, PersonaState st, uint8_t frame);

typedef void (*species_render_fn)(int, int, PersonaState, uint8_t);
static const species_render_fn species_fns[18] = {
    buddy_blob_render, buddy_axolotl_render, buddy_cactus_render,
    buddy_capybara_render, buddy_cat_render, buddy_chonk_render,
    buddy_dragon_render, buddy_duck_render, buddy_ghost_render,
    buddy_goose_render, buddy_mushroom_render, buddy_octopus_render,
    buddy_owl_render, buddy_penguin_render, buddy_rabbit_render,
    buddy_robot_render, buddy_snail_render, buddy_turtle_render,
};

void buddy_init(void) {
    _species_idx = stats_species_load();
    if (_species_idx >= SPECIES_COUNT) _species_idx = 0;
    _current_palette = species_palettes[_species_idx];
    ESP_LOGI(TAG, "Buddy init: species=%s (%d)", species_names[_species_idx], _species_idx);
}

const Palette *buddy_palette(void) { return &_current_palette; }

uint8_t buddy_species_count(void) { return SPECIES_COUNT; }
uint8_t buddy_species_idx(void) { return _species_idx; }

void buddy_set_species_idx(uint8_t idx) {
    if (idx >= SPECIES_COUNT) idx = 0;
    _species_idx = idx;
    _current_palette = species_palettes[idx];
    stats_species_save(idx);
    _frame_counter = 0;
    _last_state = P_COUNT; // force redraw
}

void buddy_next_species(void) {
    buddy_set_species_idx((_species_idx + 1) % SPECIES_COUNT);
}

void buddy_invalidate(void) {
    _last_state = P_COUNT; // force full redraw
}

void buddy_set_peek(bool peek) {
    _peek = peek;
}

// Compute y position for pet body
static int _pet_y_base(void) {
    return _peek ? 50 : 90;
}

// Draw a single pixel in the pet area
static inline void _pixel(int x, int y, uint16_t color) {
    // Map from pet coordinates (0..135, 0..90) to framebuffer coordinates
    int fx = PET_OFFSET_X + x;
    int fy = PET_OFFSET_Y + (_peek ? y + 50 : y + 90);
    display_draw_pixel(fx, fy, color);
}

// Draw horizontal line
static inline void _hline(int x, int y, int w, uint16_t color) {
    int fy = PET_OFFSET_Y + (_peek ? y + 50 : y + 90);
    display_draw_fast_hline(PET_OFFSET_X + x, fy, w, color);
}

void buddy_render(PersonaState state) {
    // Advance frame counter
    if (state != _last_state) {
        _frame_counter = 0;
        _last_state = state;
    } else {
        _frame_counter++;
    }
    uint8_t frame = (_frame_counter / 4) % 7;  // 7-frame cycle at ~15fps

    const Palette *pal = &_current_palette;
    int cx = BUDDY_X_CENTER;
    int yb = _pet_y_base();

    // Clear pet area
    int clear_y = _peek ? 40 : 80;
    display_fill_rect(PET_OFFSET_X, clear_y, PET_AREA_W, _peek ? 180 : 160, pal->bg);

    // Draw species
    species_fns[_species_idx](cx, yb, state, frame);
}

// Helper functions for species code (mapped to display_* equivalent)
extern "C" {
    void spr_drawPixel(int x, int y, uint16_t color) { _pixel(x, y, color); }
    void spr_drawLine(int x0, int y0, int x1, int y1, uint16_t color) {
        (void)x0; (void)y0; (void)x1; (void)y1; (void)color;
        // Simplified: use pixel drawing for lines
        if (x0 == x1) {
            // Vertical line
            int fy0 = PET_OFFSET_Y + (_peek ? y0 + 50 : y0 + 90);
            display_draw_fast_vline(PET_OFFSET_X + x0, fy0, y1 - y0 + 1, color);
        } else if (y0 == y1) {
            // Horizontal line
            _hline(x0, y0, x1 - x0 + 1, color);
        }
    }
    void spr_fillRect(int x, int y, int w, int h, uint16_t color) {
        int fy = PET_OFFSET_Y + (_peek ? y + 50 : y + 90);
        display_fill_rect(PET_OFFSET_X + x, fy, w, h, color);
    }
    void spr_setTextColor(uint16_t fg, uint16_t bg) {
        display_set_text_color(fg, bg);
    }
    void spr_setTextSize(uint8_t sz) { display_set_text_size(sz); }
    void spr_setCursor(int x, int y) {
        int fy = PET_OFFSET_Y + (_peek ? y + 50 : y + 90);
        display_set_cursor(PET_OFFSET_X + x, fy);
    }
    void spr_print(const char *s) { display_print(s); }
    void spr_printf(const char *fmt, ...) {
        char buf[64];
        va_list args;
        va_start(args, fmt);
        vsnprintf(buf, sizeof(buf), fmt, args);
        va_end(args);
        display_print(buf);
    }
    void spr_drawRoundRect(int x, int y, int w, int h, int r, uint16_t color) {
        int fy = PET_OFFSET_Y + (_peek ? y + 50 : y + 90);
        display_draw_round_rect(PET_OFFSET_X + x, fy, w, h, r, color);
    }
    void spr_fillRoundRect(int x, int y, int w, int h, int r, uint16_t color) {
        int fy = PET_OFFSET_Y + (_peek ? y + 50 : y + 90);
        display_fill_round_rect(PET_OFFSET_X + x, fy, w, h, r, color);
    }
    void spr_fillTriangle(int x0, int y0, int x1, int y1, int x2, int y2, uint16_t color) {
        int fy0 = PET_OFFSET_Y + (_peek ? y0 + 50 : y0 + 90);
        int fy1 = PET_OFFSET_Y + (_peek ? y1 + 50 : y1 + 90);
        int fy2 = PET_OFFSET_Y + (_peek ? y2 + 50 : y2 + 90);
        display_fill_triangle(PET_OFFSET_X + x0, fy0,
                              PET_OFFSET_X + x1, fy1,
                              PET_OFFSET_X + x2, fy2, color);
    }
    void spr_setTextDatum(uint8_t d) { display_set_text_datum(d); }
    void spr_drawString(const char *s, int x, int y) {
        int fy = PET_OFFSET_Y + (_peek ? y + 50 : y + 90);
        display_draw_string(s, PET_OFFSET_X + x, fy);
    }
    void spr_drawFastHLine(int x, int y, int w, uint16_t color) {
        _hline(x, y, w, color);
    }
    void spr_drawFastVLine(int x, int y, int h, uint16_t color) {
        int fy = PET_OFFSET_Y + (_peek ? y + 50 : y + 90);
        display_draw_fast_vline(PET_OFFSET_X + x, fy, h, color);
    }
    void spr_drawCircle(int cx, int cy, int r, uint16_t color) {
        // Approximate with a box for now
        (void)cx; (void)cy; (void)r; (void)color;
    }
    void spr_fillCircle(int cx, int cy, int r, uint16_t color) {
        int fy = PET_OFFSET_Y + (_peek ? cy + 50 : cy + 90);
        int fx = PET_OFFSET_X + cx;
        for (int dy = -r; dy <= r; dy++) {
            int dx = (int)(sqrtf(r*r - dy*dy) + 0.5f);
            display_draw_fast_hline(fx - dx, fy + dy, 2*dx + 1, color);
        }
    }
}
