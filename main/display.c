/**
 * @file display.c
 * @brief LCD显示抽象层 - 完全自包含的ST7789驱动
 * 
 * 直接使用esp_lcd API，不依赖bsp_lcd_init。
 * 在立创ESP32-S3开发板上：
 * - MOSI: GPIO40, CLK: GPIO41, DC: GPIO39
 * - CS: 通过PCA9557_IO0控制
 * - 背光: GPIO42 PWM
 */

#include "display.h"
#include "esp32_s3_szp.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_vendor.h"
#include "esp_lcd_panel_ops.h"
#include "driver/spi_master.h"
#include "driver/ledc.h"
#include "esp_psram.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

#define TAG "display"

// LCD panel handles (self-contained)
static esp_lcd_panel_io_handle_t lcd_io_handle = NULL;
static esp_lcd_panel_handle_t    lcd_panel_handle = NULL;

// Framebuffer in PSRAM
static uint16_t *framebuffer = NULL;

// Global display context (simulates TFT_eSprite)
DisplayContext spr = {
    .fb = NULL,
    .width = DISPLAY_W,
    .height = DISPLAY_H,
    .cursor_x = 0,
    .cursor_y = 0,
    .text_color = COLOR_WHITE,
    .bg_color = COLOR_BLACK,
    .text_size = 1,
    .text_datum_set = false,
};

// --- Backlight PWM (self-contained, not using BSP bsp_display_brightness_init) ---
static void backlight_init(void) {
    ledc_timer_config_t ledc_timer = {
        .speed_mode       = LEDC_LOW_SPEED_MODE,
        .duty_resolution  = LEDC_TIMER_10_BIT,
        .timer_num        = LEDC_TIMER_0,
        .freq_hz          = 5000,
        .clk_cfg          = LEDC_AUTO_CLK,
    };
    ledc_timer_config(&ledc_timer);

    ledc_channel_config_t ledc_channel = {
        .gpio_num   = BSP_LCD_BACKLIGHT,
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel    = LCD_LEDC_CH,
        .intr_type  = LEDC_INTR_DISABLE,
        .timer_sel  = LEDC_TIMER_0,
        .duty       = 0,
        .hpoint     = 0,
        .flags.output_invert = true,
    };
    ledc_channel_config(&ledc_channel);
}

esp_err_t display_backlight_on(void) {
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LCD_LEDC_CH, 1023);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LCD_LEDC_CH);
    return ESP_OK;
}

esp_err_t display_backlight_off(void) {
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LCD_LEDC_CH, 0);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LCD_LEDC_CH);
    return ESP_OK;
}

esp_err_t display_brightness_set(int pct) {
    if (pct < 0) pct = 0;
    if (pct > 100) pct = 100;
    uint32_t duty = (uint32_t)(1023 * pct / 100);
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LCD_LEDC_CH, duty);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LCD_LEDC_CH);
    return ESP_OK;
}

// --- LCD panel initialization (self-contained, replaces bsp_lcd_init) ---
static esp_err_t lcd_panel_init(void) {
    esp_err_t ret = ESP_OK;

    // Init backlight
    backlight_init();

    // Initialize SPI bus for LCD
    ESP_LOGD(TAG, "Initialize SPI bus");
    const spi_bus_config_t buscfg = {
        .sclk_io_num = BSP_LCD_SPI_CLK,
        .mosi_io_num = BSP_LCD_SPI_MOSI,
        .miso_io_num = GPIO_NUM_NC,
        .quadwp_io_num = GPIO_NUM_NC,
        .quadhd_io_num = GPIO_NUM_NC,
        .max_transfer_sz = BSP_LCD_H_RES * 40 * sizeof(uint16_t),
    };
    ESP_RETURN_ON_ERROR(spi_bus_initialize(BSP_LCD_SPI_NUM, &buscfg, SPI_DMA_CH_AUTO),
                        TAG, "SPI init failed");

    // Panel IO config
    ESP_LOGD(TAG, "Install panel IO");
    const esp_lcd_panel_io_spi_config_t io_config = {
        .dc_gpio_num = BSP_LCD_DC,
        .cs_gpio_num = BSP_LCD_SPI_CS,   // NC, handled by PCA9557
        .pclk_hz = BSP_LCD_PIXEL_CLOCK_HZ,
        .lcd_cmd_bits = LCD_CMD_BITS,
        .lcd_param_bits = LCD_PARAM_BITS,
        .spi_mode = 2,
        .trans_queue_depth = 10,
    };
    ESP_GOTO_ON_ERROR(esp_lcd_new_panel_io_spi((esp_lcd_spi_bus_handle_t)BSP_LCD_SPI_NUM,
                        &io_config, &lcd_io_handle), err, TAG, "New panel IO failed");

    // Initialize ST7789 driver
    ESP_LOGD(TAG, "Install LCD driver");
    const esp_lcd_panel_dev_config_t panel_config = {
        .reset_gpio_num = BSP_LCD_RST,
        .rgb_ele_order = LCD_RGB_ELEMENT_ORDER_RGB,
        .bits_per_pixel = BSP_LCD_BITS_PER_PIXEL,
    };
    ESP_GOTO_ON_ERROR(esp_lcd_new_panel_st7789(lcd_io_handle, &panel_config, &lcd_panel_handle),
                      err, TAG, "New panel failed");

    esp_lcd_panel_reset(lcd_panel_handle);
    lcd_cs(0);  // Pull CS low via PCA9557
    esp_lcd_panel_init(lcd_panel_handle);
    esp_lcd_panel_invert_color(lcd_panel_handle, true);
    esp_lcd_panel_swap_xy(lcd_panel_handle, true);
    esp_lcd_panel_mirror(lcd_panel_handle, true, false);

    esp_lcd_panel_disp_on_off(lcd_panel_handle, true);
    display_backlight_on();

    return ret;

err:
    if (lcd_panel_handle) {
        esp_lcd_panel_del(lcd_panel_handle);
        lcd_panel_handle = NULL;
    }
    if (lcd_io_handle) {
        esp_lcd_panel_io_del(lcd_io_handle);
        lcd_io_handle = NULL;
    }
    spi_bus_free(BSP_LCD_SPI_NUM);
    return ret;
}

// --- Display init (main entry point) ---
esp_err_t display_init(void) {
    ESP_LOGI(TAG, "Initializing ST7789 display (320x240)");

    // Allocate framebuffer in PSRAM
    size_t fb_size = DISPLAY_W * DISPLAY_H * sizeof(uint16_t);
    framebuffer = (uint16_t *)heap_caps_malloc(fb_size, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    if (!framebuffer) {
        ESP_LOGW(TAG, "PSRAM alloc failed, trying internal RAM");
        framebuffer = (uint16_t *)heap_caps_malloc(fb_size, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    }
    if (!framebuffer) {
        ESP_LOGE(TAG, "Failed to allocate framebuffer (%zu bytes)", fb_size);
        return ESP_ERR_NO_MEM;
    }
    memset(framebuffer, 0, fb_size);
    spr.fb = framebuffer;

    // Init LCD panel (SPI + ST7789 + backlight)
    ESP_ERROR_CHECK(lcd_panel_init());

    // Clear screen to black
    memset(framebuffer, 0, fb_size);
    display_flush();

    ESP_LOGI(TAG, "Display initialized OK");
    return ESP_OK;
}

// --- Flush framebuffer to LCD via SPI ---
void display_flush(void) {
    if (!framebuffer || !lcd_panel_handle) return;
    
    // Issue LCD command to set drawing window for full screen
    // Then push pixel data
    esp_lcd_panel_draw_bitmap(lcd_panel_handle, 0, 0,
                              DISPLAY_W, DISPLAY_H,
                              framebuffer);
}

// --- Sprite fill ---
void display_fill_sprite(uint16_t color) {
    if (!framebuffer) return;
    uint32_t count = DISPLAY_W * DISPLAY_H;
    // Optimize: write 32-bit pairs
    uint32_t *p = (uint32_t *)framebuffer;
    uint32_t c32 = ((uint32_t)color << 16) | color;
    uint32_t half = count / 2;
    for (uint32_t i = 0; i < half; i++) {
        p[i] = c32;
    }
    if (count & 1) {
        framebuffer[count - 1] = color;
    }
}

// --- Drawing primitives ---
static inline void set_pixel_fb(int x, int y, uint16_t color) {
    if (x < 0 || x >= DISPLAY_W || y < 0 || y >= DISPLAY_H || !framebuffer) return;
    framebuffer[y * DISPLAY_W + x] = color;
}

void display_draw_pixel(int x, int y, uint16_t color) {
    set_pixel_fb(x, y, color);
}

void display_draw_fast_hline(int x, int y, int w, uint16_t color) {
    if (!framebuffer) return;
    if (y < 0 || y >= DISPLAY_H) return;
    if (x < 0) { w += x; x = 0; }
    if (x + w > DISPLAY_W) w = DISPLAY_W - x;
    if (w <= 0) return;
    
    uint16_t *p = &framebuffer[y * DISPLAY_W + x];
    for (int i = 0; i < w; i++) p[i] = color;
}

void display_draw_fast_vline(int x, int y, int h, uint16_t color) {
    if (!framebuffer) return;
    if (x < 0 || x >= DISPLAY_W) return;
    if (y < 0) { h += y; y = 0; }
    if (y + h > DISPLAY_H) h = DISPLAY_H - y;
    if (h <= 0) return;
    
    for (int i = 0; i < h; i++) {
        framebuffer[(y + i) * DISPLAY_W + x] = color;
    }
}

void display_fill_rect(int x, int y, int w, int h, uint16_t color) {
    if (!framebuffer) return;
    if (x < 0) { w += x; x = 0; }
    if (y < 0) { h += y; y = 0; }
    if (x + w > DISPLAY_W) w = DISPLAY_W - x;
    if (y + h > DISPLAY_H) h = DISPLAY_H - y;
    if (w <= 0 || h <= 0) return;
    
    for (int row = 0; row < h; row++) {
        uint16_t *p = &framebuffer[(y + row) * DISPLAY_W + x];
        for (int col = 0; col < w; col++) p[col] = color;
    }
}

void display_draw_line(int x0, int y0, int x1, int y1, uint16_t color) {
    int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    int dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    int err = dx + dy;
    while (1) {
        set_pixel_fb(x0, y0, color);
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

void display_fill_round_rect(int x, int y, int w, int h, int r, uint16_t color) {
    if (r <= 0) { display_fill_rect(x, y, w, h, color); return; }
    if (r * 2 > w) r = w / 2;
    if (r * 2 > h) r = h / 2;
    display_fill_rect(x + r, y, w - 2*r, h, color);
    display_fill_rect(x, y + r, w, h - 2*r, color);
    for (int dy = 0; dy <= r; dy++) {
        int dx = (int)(sqrtf((float)(r*r - dy*dy)) + 0.5f);
        display_draw_fast_hline(x + r - dx, y + r - dy, 2*dx, color);
        display_draw_fast_hline(x + r - dx, y + h - r + dy - 1, 2*dx, color);
    }
}

void display_draw_round_rect(int x, int y, int w, int h, int r, uint16_t color) {
    if (r <= 0) {
        display_draw_fast_hline(x, y, w, color);
        display_draw_fast_hline(x, y + h - 1, w, color);
        display_draw_fast_vline(x, y, h, color);
        display_draw_fast_vline(x + w - 1, y, h, color);
        return;
    }
    display_draw_fast_hline(x + r, y, w - 2*r, color);
    display_draw_fast_hline(x + r, y + h - 1, w - 2*r, color);
    display_draw_fast_vline(x, y + r, h - 2*r, color);
    display_draw_fast_vline(x + w - 1, y + r, h - 2*r, color);
    for (int dy = 0; dy <= r; dy++) {
        int dx = (int)(sqrtf((float)(r*r - dy*dy)) + 0.5f);
        set_pixel_fb(x + r - dx, y + r - dy, color);
        set_pixel_fb(x + w - r + dx - 1, y + r - dy, color);
        set_pixel_fb(x + r - dx, y + h - r + dy - 1, color);
        set_pixel_fb(x + w - r + dx - 1, y + h - r + dy - 1, color);
    }
}

void display_fill_triangle(int x0, int y0, int x1, int y1, int x2, int y2, uint16_t color) {
    if (y0 > y1) { int t; t = x0; x0 = x1; x1 = t; t = y0; y0 = y1; y1 = t; }
    if (y1 > y2) { int t; t = x1; x1 = x2; x2 = t; t = y1; y1 = y2; y2 = t; }
    if (y0 > y1) { int t; t = x0; x0 = x1; x1 = t; t = y0; y0 = y1; y1 = t; }
    
    for (int y = y0; y <= y2; y++) {
        if (y < 0 || y >= DISPLAY_H) continue;
        float eps = 1e-6f;
        int x_left, x_right;
        if (y <= y1) {
            x_left  = x0 + (int)((x1 - x0) * (y - y0) / (float)(y1 - y0 + eps));
            x_right = x0 + (int)((x2 - x0) * (y - y0) / (float)(y2 - y0 + eps));
        } else {
            x_left  = x1 + (int)((x2 - x1) * (y - y1) / (float)(y2 - y1 + eps));
            x_right = x0 + (int)((x2 - x0) * (y - y0) / (float)(y2 - y0 + eps));
        }
        if (x_left > x_right) { int t = x_left; x_left = x_right; x_right = t; }
        display_draw_fast_hline(x_left, y, x_right - x_left + 1, color);
    }
}

// --- ASCII 6x8 font ---
// [Same font table as before, keeping it compact]
static const uint8_t font6x8[96][6] = {
    [0]  = {0x00,0x00,0x00,0x00,0x00,0x00}, // space
    [1]  = {0x00,0x00,0x5F,0x00,0x00,0x00}, // !
    [2]  = {0x00,0x07,0x00,0x07,0x00,0x00}, // "
    [3]  = {0x14,0x7F,0x14,0x7F,0x14,0x00}, // #
    [4]  = {0x24,0x2A,0x7F,0x2A,0x12,0x00}, // $
    [5]  = {0x23,0x13,0x08,0x64,0x62,0x00}, // %
    [6]  = {0x36,0x49,0x55,0x22,0x50,0x00}, // &
    [7]  = {0x00,0x05,0x03,0x00,0x00,0x00}, // '
    [8]  = {0x00,0x1C,0x22,0x41,0x00,0x00}, // (
    [9]  = {0x00,0x41,0x22,0x1C,0x00,0x00}, // )
    [10] = {0x08,0x2A,0x1C,0x2A,0x08,0x00}, // *
    [11] = {0x08,0x08,0x3E,0x08,0x08,0x00}, // +
    [12] = {0x00,0x50,0x30,0x00,0x00,0x00}, // ,
    [13] = {0x08,0x08,0x08,0x08,0x08,0x00}, // -
    [14] = {0x00,0x60,0x60,0x00,0x00,0x00}, // .
    [15] = {0x20,0x10,0x08,0x04,0x02,0x00}, // /
    [16] = {0x3E,0x51,0x49,0x45,0x3E,0x00}, // 0
    [17] = {0x00,0x42,0x7F,0x40,0x00,0x00}, // 1
    [18] = {0x42,0x61,0x51,0x49,0x46,0x00}, // 2
    [19] = {0x21,0x41,0x45,0x4B,0x31,0x00}, // 3
    [20] = {0x18,0x14,0x12,0x7F,0x10,0x00}, // 4
    [21] = {0x27,0x45,0x45,0x45,0x39,0x00}, // 5
    [22] = {0x3C,0x4A,0x49,0x49,0x30,0x00}, // 6
    [23] = {0x01,0x71,0x09,0x05,0x03,0x00}, // 7
    [24] = {0x36,0x49,0x49,0x49,0x36,0x00}, // 8
    [25] = {0x06,0x49,0x49,0x29,0x1E,0x00}, // 9
    [26] = {0x00,0x36,0x36,0x00,0x00,0x00}, // :
    [27] = {0x00,0x56,0x36,0x00,0x00,0x00}, // ;
    [28] = {0x00,0x08,0x14,0x22,0x41,0x00}, // <
    [29] = {0x14,0x14,0x14,0x14,0x14,0x00}, // =
    [30] = {0x41,0x22,0x14,0x08,0x00,0x00}, // >
    [31] = {0x02,0x01,0x51,0x09,0x06,0x00}, // ?
    [32] = {0x32,0x49,0x79,0x41,0x3E,0x00}, // @
    [33] = {0x7E,0x11,0x11,0x11,0x7E,0x00}, // A
    [34] = {0x7F,0x49,0x49,0x49,0x36,0x00}, // B
    [35] = {0x3E,0x41,0x41,0x41,0x22,0x00}, // C
    [36] = {0x7F,0x41,0x41,0x22,0x1C,0x00}, // D
    [37] = {0x7F,0x49,0x49,0x49,0x41,0x00}, // E
    [38] = {0x7F,0x09,0x09,0x01,0x01,0x00}, // F
    [39] = {0x3E,0x41,0x41,0x51,0x32,0x00}, // G
    [40] = {0x7F,0x08,0x08,0x08,0x7F,0x00}, // H
    [41] = {0x00,0x41,0x7F,0x41,0x00,0x00}, // I
    [42] = {0x20,0x40,0x41,0x3F,0x01,0x00}, // J
    [43] = {0x7F,0x08,0x14,0x22,0x41,0x00}, // K
    [44] = {0x7F,0x40,0x40,0x40,0x40,0x00}, // L
    [45] = {0x7F,0x02,0x04,0x02,0x7F,0x00}, // M
    [46] = {0x7F,0x04,0x08,0x10,0x7F,0x00}, // N
    [47] = {0x3E,0x41,0x41,0x41,0x3E,0x00}, // O
    [48] = {0x7F,0x09,0x09,0x09,0x06,0x00}, // P
    [49] = {0x3E,0x41,0x51,0x21,0x5E,0x00}, // Q
    [50] = {0x7F,0x09,0x19,0x29,0x46,0x00}, // R
    [51] = {0x46,0x49,0x49,0x49,0x31,0x00}, // S
    [52] = {0x01,0x01,0x7F,0x01,0x01,0x00}, // T
    [53] = {0x3F,0x40,0x40,0x40,0x3F,0x00}, // U
    [54] = {0x1F,0x20,0x40,0x20,0x1F,0x00}, // V
    [55] = {0x7F,0x20,0x18,0x20,0x7F,0x00}, // W
    [56] = {0x63,0x14,0x08,0x14,0x63,0x00}, // X
    [57] = {0x03,0x04,0x78,0x04,0x03,0x00}, // Y
    [58] = {0x61,0x51,0x49,0x45,0x43,0x00}, // Z
    [59] = {0x00,0x00,0x7F,0x41,0x41,0x00}, // [
    [61] = {0x41,0x41,0x7F,0x00,0x00,0x00}, // ]
    [62] = {0x04,0x02,0x01,0x02,0x04,0x00}, // ^
    [63] = {0x40,0x40,0x40,0x40,0x40,0x00}, // _
    [65] = {0x20,0x54,0x54,0x54,0x78,0x00}, // a
    [66] = {0x7F,0x48,0x44,0x44,0x38,0x00}, // b
    [67] = {0x38,0x44,0x44,0x44,0x20,0x00}, // c
    [68] = {0x38,0x44,0x44,0x48,0x7F,0x00}, // d
    [69] = {0x38,0x54,0x54,0x54,0x18,0x00}, // e
    [70] = {0x08,0x7E,0x09,0x01,0x02,0x00}, // f
    [71] = {0x08,0x14,0x54,0x54,0x3C,0x00}, // g
    [72] = {0x7F,0x08,0x04,0x04,0x78,0x00}, // h
    [73] = {0x00,0x44,0x7D,0x40,0x00,0x00}, // i
    [74] = {0x20,0x40,0x44,0x3D,0x00,0x00}, // j
    [75] = {0x00,0x7F,0x10,0x28,0x44,0x00}, // k
    [76] = {0x00,0x41,0x7F,0x40,0x00,0x00}, // l
    [77] = {0x7C,0x04,0x18,0x04,0x78,0x00}, // m
    [78] = {0x7C,0x08,0x04,0x04,0x78,0x00}, // n
    [79] = {0x38,0x44,0x44,0x44,0x38,0x00}, // o
    [80] = {0x7C,0x14,0x14,0x14,0x08,0x00}, // p
    [81] = {0x08,0x14,0x14,0x18,0x7C,0x00}, // q
    [82] = {0x7C,0x08,0x04,0x04,0x08,0x00}, // r
    [83] = {0x48,0x54,0x54,0x54,0x20,0x00}, // s
    [84] = {0x04,0x3F,0x44,0x40,0x20,0x00}, // t
    [85] = {0x3C,0x40,0x40,0x20,0x7C,0x00}, // u
    [86] = {0x1C,0x20,0x40,0x20,0x1C,0x00}, // v
    [87] = {0x3C,0x40,0x30,0x40,0x3C,0x00}, // w
    [88] = {0x44,0x28,0x10,0x28,0x44,0x00}, // x
    [89] = {0x0C,0x50,0x50,0x50,0x3C,0x00}, // y
    [90] = {0x44,0x64,0x54,0x4C,0x44,0x00}, // z
    [91] = {0x00,0x08,0x36,0x41,0x00,0x00}, // {
    [92] = {0x00,0x00,0x7F,0x00,0x00,0x00}, // |
    [93] = {0x00,0x41,0x36,0x08,0x00,0x00}, // }
    [94] = {0x08,0x04,0x08,0x10,0x08,0x00}, // ~
    [60] = {0x02,0x04,0x08,0x10,0x20,0x00}, // backslash
    [64] = {0x00,0x01,0x02,0x04,0x00,0x00}, // `
};

static inline int glyph_index(char c) {
    if (c >= 32 && c <= 126) return c - 32;
    return 0;
}

// --- Text API ---
void display_set_cursor(int x, int y) {
    spr.cursor_x = x;
    spr.cursor_y = y;
}

void display_set_text_color(uint16_t fg, uint16_t bg) {
    spr.text_color = fg;
    spr.bg_color = bg;
}

void display_set_text_size(uint8_t size) {
    if (size < 1) size = 1;
    spr.text_size = size;
}

void display_set_text_datum(uint8_t datum) {
    spr.text_datum_set = (datum != 0);
}

static void draw_glyph(int x, int y, char c, uint16_t fg, uint16_t bg, uint8_t scale) {
    int idx = glyph_index(c);
    for (int row = 0; row < 8; row++) {
        uint8_t line = font6x8[idx][row];
        for (int col = 0; col < 6; col++) {
            uint16_t color = (line & (0x80 >> col)) ? fg : bg;
            for (int sy = 0; sy < scale; sy++) {
                for (int sx = 0; sx < scale; sx++) {
                    set_pixel_fb(x + col * scale + sx, y + row * scale + sy, color);
                }
            }
        }
    }
}

void display_print(const char *str) {
    if (!str) return;
    int x = spr.cursor_x;
    int y = spr.cursor_y;
    int sw = 6 * spr.text_size;
    int sh = 8 * spr.text_size;
    
    while (*str) {
        if (*str == '\n') {
            x = spr.cursor_x;
            y += sh;
            str++;
            continue;
        }
        draw_glyph(x, y, *str, spr.text_color, spr.bg_color, spr.text_size);
        x += sw;
        str++;
    }
    spr.cursor_x = x;
    spr.cursor_y = y;
}

void display_printf(const char *fmt, ...) {
    char buf[128];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    display_print(buf);
}

void display_draw_string(const char *str, int x, int y) {
    if (!str) return;
    uint16_t fg = spr.text_color;
    uint16_t bg = spr.bg_color;
    uint8_t scale = spr.text_size;
    int sw = 6 * scale;
    
    if (spr.text_datum_set) {
        int len = strlen(str);
        x -= (len * sw) / 2;
        y -= (8 * scale) / 2;
    }
    
    int orig_x = x;
    while (*str) {
        if (*str == '\n') {
            x = orig_x;
            y += 8 * scale;
            str++;
            continue;
        }
        draw_glyph(x, y, *str, fg, bg, scale);
        x += sw;
        str++;
    }
}

void display_draw_bitmap(int x, int y, int w, int h, const uint16_t *data) {
    if (!data || !framebuffer) return;
    for (int row = 0; row < h; row++) {
        for (int col = 0; col < w; col++) {
            set_pixel_fb(x + col, y + row, data[row * w + col]);
        }
    }
}
