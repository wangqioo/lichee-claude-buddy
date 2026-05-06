/**
 * @file display.h
 * @brief 立创ESP32-S3 LCD显示抽象层
 * 
 * 替代M5StickCPlus的TFT_eSprite，提供：
 * - 直接SPI操作ST7789 (320x240 RGB565)
 * - 像素绘制、矩形填充、文字渲染
 * - 模拟sprite渲染——双缓冲在PSRAM中，完成后整帧推送到LCD
 */

#pragma once

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

// LCD dimensions
#define DISPLAY_W  320
#define DISPLAY_H  240

// Pet rendering area (centered, original 135x240 aspect)
#define PET_AREA_W  135
#define PET_AREA_H  240
#define PET_OFFSET_X  ((DISPLAY_W - PET_AREA_W) / 2)  // 92
#define PET_OFFSET_Y  0

// Colors (RGB565)
#define COLOR_BLACK   0x0000
#define COLOR_WHITE   0xFFFF
#define COLOR_RED     0xF800
#define COLOR_GREEN   0x07E0
#define COLOR_BLUE    0x001F
#define COLOR_YELLOW  0xFFE0
#define COLOR_CYAN    0x07FF
#define COLOR_MAGENTA 0xF81F
#define COLOR_ORANGE  0xFD20
#define COLOR_GRAY    0x8410

// Color palette matching M5StickCPlus constants
#define COL_HOT       0xFA20   // red-orange
#define COL_PANEL     0x2104   // overlay panel bg

/**
 * @brief LCD显示上下文，模拟TFT_eSprite
 */
typedef struct {
    uint16_t *fb;         // framebuffer in PSRAM
    int      width;
    int      height;
    int      cursor_x;
    int      cursor_y;
    uint16_t text_color;
    uint16_t bg_color;
    uint8_t  text_size;   // 1=6x8, 2=12x16, etc.
    bool     text_datum_set; // whether datum is set (TL vs MC)
} DisplayContext;

// Global display context (like the 'spr' global in original)
extern DisplayContext spr;

// --- Initialization ---
esp_err_t display_init(void);
esp_err_t display_backlight_on(void);
esp_err_t display_backlight_off(void);
esp_err_t display_brightness_set(int pct);  // 0-100

// --- Sprite operations ---
void     display_fill_sprite(uint16_t color);
void     display_flush(void);  // push framebuffer to LCD

// --- Drawing primitives ---
void     display_draw_pixel(int x, int y, uint16_t color);
void     display_fill_rect(int x, int y, int w, int h, uint16_t color);
void     display_draw_line(int x0, int y0, int x1, int y1, uint16_t color);
void     display_draw_fast_hline(int x, int y, int w, uint16_t color);
void     display_draw_fast_vline(int x, int y, int h, uint16_t color);
void     display_fill_round_rect(int x, int y, int w, int h, int r, uint16_t color);
void     display_draw_round_rect(int x, int y, int w, int h, int r, uint16_t color);
void     display_fill_triangle(int x0, int y0, int x1, int y1, int x2, int y2, uint16_t color);

// --- Text ---
void     display_set_cursor(int x, int y);
void     display_set_text_color(uint16_t fg, uint16_t bg);
void     display_set_text_size(uint8_t size);
void     display_set_text_datum(uint8_t datum);  // 0=TL, 4=MC
void     display_print(const char *str);
void     display_printf(const char *fmt, ...);
void     display_draw_string(const char *str, int x, int y);

// --- Bitmap ---
void     display_draw_bitmap(int x, int y, int w, int h, const uint16_t *data);

#ifdef __cplusplus
}
#endif
