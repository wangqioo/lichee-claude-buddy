/**
 * @file buddy_common.h
 * @brief Shared macros and helpers for ASCII pet species files
 * Adapted from original claude-desktop-buddy buddy_common.h
 */

#pragma once

#include "buddy.h"
#include "display.h"
#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>
#include <math.h>

// Extern wrappers declared in buddy.cpp
extern "C" {
    void spr_drawPixel(int x, int y, uint16_t color);
    void spr_fillRect(int x, int y, int w, int h, uint16_t color);
    void spr_setTextColor(uint16_t fg, uint16_t bg);
    void spr_setTextSize(uint8_t sz);
    void spr_setCursor(int x, int y);
    void spr_print(const char *s);
    void spr_printf(const char *fmt, ...);
    void spr_drawRoundRect(int x, int y, int w, int h, int r, uint16_t color);
    void spr_fillRoundRect(int x, int y, int w, int h, int r, uint16_t color);
    void spr_fillTriangle(int x0, int y0, int x1, int y1, int x2, int y2, uint16_t color);
    void spr_setTextDatum(uint8_t d);
    void spr_drawString(const char *s, int x, int y);
    void spr_drawFastHLine(int x, int y, int w, uint16_t color);
    void spr_drawFastVLine(int x, int y, int h, uint16_t color);
    void spr_fillCircle(int cx, int cy, int r, uint16_t color);
    void spr_drawCircle(int cx, int cy, int r, uint16_t color);
}

// Get current palette colors
extern const Palette *buddy_palette(void);
#define BUDDY_WHITE  buddy_palette()->text
#define BUDDY_DIM    buddy_palette()->text_dim
#define BUDDY_BG     buddy_palette()->bg
#define BUDDY_BODY   buddy_palette()->body
#define BUDDY_INK    buddy_palette()->ink

// Extra colors for effects
#define BUDDY_RED    0xF800
#define BUDDY_YEL    0xFFE0
#define BUDDY_GREEN  0x07E0
#define BUDDY_CYAN   0x07FF
#define BUDDY_HEART  0xF81F  // magenta/pink

// Y position for pet body (set by buddy.cpp per frame)
#define BUDDY_Y_BASE   (90)

// Draw a multi-line ASCII sprite
static inline void buddyPrintSprite(const char *const *lines, int num_lines,
                                     int y_off, uint16_t color, int x_off) {
    spr_setTextColor(color, buddy_palette()->bg);
    spr_setTextSize(1);
    for (int i = 0; i < num_lines; i++) {
        if (lines[i]) {
            spr_setCursor(BUDDY_X_CENTER + x_off - (int)(strlen(lines[i]) * 6 / 2), 
                          BUDDY_Y_BASE - 30 + i * 8 + y_off);
            spr_print(lines[i]);
        }
    }
}

// Overload without x_off
static inline void buddyPrintSprite4(const char *const *lines, int num_lines,
                                      int y_off, uint16_t color) {
    buddyPrintSprite(lines, num_lines, y_off, color, 0);
}

// Set cursor in pet coordinate space
static inline void buddySetCursor(int x, int y) {
    spr_setCursor(x, y);
}

// Set text color
static inline void buddySetColor(uint16_t color) {
    spr_setTextColor(color, buddy_palette()->bg);
}

// Print text
static inline void buddyPrint(const char *s) {
    spr_print(s);
}

// Draw filled circle
static inline void buddyFillCircle(int cx, int cy, int r, uint16_t color) {
    spr_fillCircle(cx, cy, r, color);
}

// Draw rectangle
static inline void buddyFillRect(int x, int y, int w, int h, uint16_t color) {
    spr_fillRect(x, y, w, h, color);
}

// Draw pixel
static inline void buddyDrawPixel(int x, int y, uint16_t color) {
    spr_drawPixel(x, y, color);
}

// Draw line
static inline void buddyDrawLine(int x0, int y0, int x1, int y1, uint16_t color) {
    // Use pixel drawing
    spr_drawPixel(x0, y0, color);
}

// Draw fast H line
static inline void buddyDrawFastHLine(int x, int y, int w, uint16_t color) {
    spr_drawFastHLine(x, y, w, color);
}

// Draw fast V line
static inline void buddyDrawFastVLine(int x, int y, int h, uint16_t color) {
    spr_drawFastVLine(x, y, h, color);
}

// Fill triangle
static inline void buddyFillTriangle(int x0, int y0, int x1, int y1, int x2, int y2, uint16_t color) {
    spr_fillTriangle(x0, y0, x1, y1, x2, y2, color);
}

// Draw circle
static inline void buddyDrawCircle(int cx, int cy, int r, uint16_t color) {
    spr_drawCircle(cx, cy, r, color);
}

// Macro override to use 4-param version
#define buddyPrintSprite(P, N, Y, C) buddyPrintSprite4(P, N, Y, C)
