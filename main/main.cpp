/**
 * @file main.cpp
 * @brief lichee-claude-buddy — Claude Desktop Pet for 立创ESP32-S3
 * 
 * Main entry point. Initializes hardware, starts BLE bridge,
 * and runs the pet animation loop with Claude Desktop state integration.
 * 
 * Architecture:
 *   - UI task (Core 0): 60fps rendering loop, state machine, pet animations
 *   - BLE handled by Bluedroid internal tasks
 *   - Data polling integrated into UI task
 */

#include "esp32_s3_szp.h"
#include "display.h"
#include "ble_bridge.h"
#include "data.h"
#include "stats.h"
#include "buttons.h"
#include "buddy.h"
#include "character.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "esp_system.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "nvs_flash.h"
#include "driver/gpio.h"
#include <string.h>
#include <math.h>

#define TAG "main"

// ─── Display dimensions ───
#define W  DISPLAY_W
#define H  DISPLAY_H
#define CX (W / 2)
#define CY_BASE 130

// ─── Timing ───
#define SCREEN_OFF_MS  30000
#define FRAME_MS       16     // ~60fps

// ─── Global state ───
static TamaState    tama;
static PersonaState base_state   = P_SLEEP;
static PersonaState active_state  = P_SLEEP;
static uint32_t     one_shot_until = 0;
static bool         screen_off = false;
static bool         dimmed = false;
static uint32_t     last_interact = 0;
static bool         buddy_mode = true;  // true=ASCII, false=GIF (if available)
static uint8_t      bright_level = 4;   // 0..4 → 20..100% brightness
static uint32_t     prompt_arrived_ms = 0;

// ─── Sensor ───
static float        accel_baseline = 1.0f;
static bool         napping = false;
static uint32_t     nap_start_ms = 0;
static t_sQMI8658   qmi_data;

// ─── Forward declarations ───
static void apply_brightness(void);
static void wake(void);
static void check_nap(void);
static bool check_shake(void);
static PersonaState derive(const TamaState *s);
static void trigger_one_shot(PersonaState s, uint32_t dur_ms);

// ─── Brightness ───
static void apply_brightness(void) {
    int pct = 20 + bright_level * 20;
    display_brightness_set(pct);
}

static void wake(void) {
    last_interact = esp_timer_get_time() / 1000;
    if (screen_off) {
        display_backlight_on();
        apply_brightness();
        screen_off = false;
        ESP_LOGI(TAG, "Screen wake");
    }
    if (dimmed) {
        apply_brightness();
        dimmed = false;
    }
}

// ─── Face-down nap detection ───
static void check_nap(void) {
    qmi8658_fetch_angleFromAcc(&qmi_data);
    float az = (float)qmi_data.acc_z / 16384.0f;  // normalize
    float ax = (float)qmi_data.acc_x / 16384.0f;
    float ay = (float)qmi_data.acc_y / 16384.0f;

    bool face_down = (az < -0.7f && fabsf(ax) < 0.4f && fabsf(ay) < 0.4f);
    uint32_t now = esp_timer_get_time() / 1000;

    if (face_down && !napping) {
        nap_start_ms = now;
        napping = true;
        stats_increment_nap();
        ESP_LOGI(TAG, "Nap started (face down)");
    } else if (!face_down && napping) {
        napping = false;
        wake();
        ESP_LOGI(TAG, "Nap ended");
    }
}

// ─── Shake detection ───
static bool check_shake(void) {
    qmi8658_fetch_angleFromAcc(&qmi_data);
    float ax = (float)qmi_data.acc_x / 16384.0f;
    float ay = (float)qmi_data.acc_y / 16384.0f;
    float az = (float)qmi_data.acc_z / 16384.0f;
    float mag = sqrtf(ax*ax + ay*ay + az*az);
    float delta = fabsf(mag - accel_baseline);
    accel_baseline = accel_baseline * 0.95f + mag * 0.05f;
    return delta > 0.8f;
}

// ─── State derivation ───
static PersonaState derive(const TamaState *s) {
    if (!s->connected)            return P_SLEEP;
    if (s->sessions_waiting > 0)  return P_ATTENTION;
    if (s->recently_completed)    return P_CELEBRATE;
    if (s->sessions_running >= 3) return P_BUSY;
    if (s->sessions_running > 0)  return P_BUSY;
    return P_IDLE;
}

static void trigger_one_shot(PersonaState s, uint32_t dur_ms) {
    active_state = s;
    one_shot_until = esp_timer_get_time() / 1000 + dur_ms;
    ESP_LOGI(TAG, "One-shot: state=%d dur=%lu", s, dur_ms);
}

// ─── Render status bar ───
static void draw_status_bar(const TamaState *s) {
    const Palette *pal = buddy_palette();
    
    // Status bar at top of screen (outside pet area)
    display_fill_rect(0, 0, W, 14, pal->bg);
    
    display_set_text_color(pal->text_dim, pal->bg);
    display_set_text_size(1);
    
    char status[40];
    if (!s->connected) {
        snprintf(status, sizeof(status), "No Claude connected");
    } else if (s->sessions_waiting > 0) {
        snprintf(status, sizeof(status), "Approve: %s", s->prompt_tool);
        display_set_text_color(COL_HOT, pal->bg);
    } else if (s->sessions_running > 0) {
        snprintf(status, sizeof(status), "Running: %d/%d", s->sessions_running, s->sessions_total);
    } else {
        snprintf(status, sizeof(status), "Idle | %s", s->msg);
    }
    
    display_set_cursor(4, 3);
    display_print(status);
    
    // Token counter on right
    char tokens[16];
    snprintf(tokens, sizeof(tokens), "%luK", s->tokens_today / 1000);
    display_set_cursor(W - 6 * strlen(tokens) - 4, 3);
    display_set_text_color(pal->text_dim, pal->bg);
    display_print(tokens);
}

// ─── Main render function ───
static void render_frame(void) {
    display_fill_sprite(0x0000);  // Clear to black
    
    const Palette *pal = buddy_palette();
    uint32_t now = esp_timer_get_time() / 1000;

    // Handle screen timeout
    if (!screen_off && !napping && (now - last_interact) > SCREEN_OFF_MS) {
        screen_off = true;
        display_backlight_off();
        ESP_LOGI(TAG, "Screen sleep");
    }

    if (screen_off) {
        // Show nothing, just flush black
        display_flush();
        return;
    }

    // Dim after 15s idle
    if (!dimmed && !napping && (now - last_interact) > 15000) {
        dimmed = true;
        display_brightness_set(5);  // Very dim
    }

    // Check nap
    check_nap();

    // Derive base state
    base_state = derive(&tama);

    // Apply one-shot
    if (one_shot_until > 0) {
        if (now >= one_shot_until) {
            one_shot_until = 0;
            active_state = base_state;
        }
    } else {
        active_state = base_state;
    }

    // Nap overrides
    if (napping && active_state != P_ATTENTION) {
        active_state = P_SLEEP;
    }

    // Draw status bar (unless in SLEEP)
    if (active_state != P_SLEEP) {
        draw_status_bar(&tama);
    }

    // Render pet
    if (buddy_mode) {
        buddy_render(active_state);
    } else {
        character_set_state(active_state);
        character_render();
    }

    // Draw prompt alert line at bottom if pending
    if (tama.sessions_waiting > 0 && tama.prompt_tool[0]) {
        display_fill_rect(0, H - 14, W, 14, COL_HOT);
        display_set_text_color(COLOR_WHITE, COL_HOT);
        display_set_text_size(1);
        char hint[40];
        snprintf(hint, sizeof(hint), "[Approve: %s]", tama.prompt_hint);
        display_set_cursor(4, H - 11);
        display_print(hint);
    }

    // Flush framebuffer to LCD
    display_flush();
}

// ─── Init sequence helper ───
static void init_hardware(void) {
    ESP_LOGI(TAG, "=== lichee-claude-buddy starting ===");

    // 1. NVS
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        nvs_flash_erase();
        nvs_flash_init();
    }

    // 2. I2C bus (required for PCA9557, QMI8658)
    ESP_ERROR_CHECK(bsp_i2c_init());
    ESP_LOGI(TAG, "I2C initialized");

    // 3. PCA9557 IO expander (required for LCD CS)
    pca9557_init();
    ESP_LOGI(TAG, "PCA9557 initialized");

    // 4. Display
    ESP_ERROR_CHECK(display_init());
    ESP_LOGI(TAG, "Display initialized");

    // 5. QMI8658 IMU
    esp_err_t imu_ret = qmi8658_init();
    if (imu_ret != ESP_OK) {
        ESP_LOGW(TAG, "QMI8658 not found, shake/nap disabled");
    } else {
        ESP_LOGI(TAG, "QMI8658 initialized");
    }

    // 6. SPIFFS (for GIF characters)
    ret = bsp_spiffs_mount();
    if (ret != ESP_OK) {
        ESP_LOGI(TAG, "SPIFFS mount failed (first boot?), formatting...");
        // Format will be handled on next mount attempt
    } else {
        ESP_LOGI(TAG, "SPIFFS mounted");
    }

    // 7. Stats (NVS-backed)
    stats_init();

    // 8. Buddy (ASCII pets)
    buddy_init();

    // 9. GIF characters
    character_init();

    // 10. Buttons
    buttons_init();

    // 11. BLE bridge (starts advertising)
    ESP_ERROR_CHECK(ble_bridge_init(NULL));  // NULL = auto name "Claude-XXXX"
    ESP_LOGI(TAG, "BLE bridge initialized");

    // Start demo mode if boot key held
    if (buttons_startup_held()) {
        data_set_demo(true);
        ESP_LOGI(TAG, "Demo mode enabled (boot key held)");
    }

    apply_brightness();
    ESP_LOGI(TAG, "=== Hardware init complete ===");
}

// ─── Main FreeRTOS task ───
static void pet_task(void *arg) {
    (void)arg;
    
    TickType_t last_wake = xTaskGetTickCount();
    uint32_t shake_cooldown = 0;
    uint32_t last_button_check = 0;

    while (1) {
        uint32_t now = esp_timer_get_time() / 1000;

        // Poll data from BLE
        data_poll(&tama);

        // Check for new prompt (trigger attention LED blink via status bar)
        if (tama.sessions_waiting > 0 && prompt_arrived_ms == 0) {
            prompt_arrived_ms = now;
        }
        if (tama.sessions_waiting == 0) {
            prompt_arrived_ms = 0;
        }

        // Handle button
        if (now - last_button_check >= 50) {
            last_button_check = now;
            ButtonEvent btn = buttons_poll();
            if (btn == BTN_SHORT) {
                wake();
                // Toggle demo mode  
                data_set_demo(!data_demo());
                ESP_LOGI(TAG, "Demo mode: %s", data_demo() ? "ON" : "OFF");
            } else if (btn == BTN_LONG) {
                wake();
                // Cycle to next pet
                buddy_next_species();
                ESP_LOGI(TAG, "Next pet: %d", buddy_species_idx());
            }
        }

        // Check shake
        if (now > shake_cooldown && check_shake()) {
            wake();
            trigger_one_shot(P_DIZZY, 3000);
            shake_cooldown = now + 5000;
            ESP_LOGI(TAG, "Shake detected!");
        }

        // Render frame
        render_frame();

        // Maintain ~60fps
        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(FRAME_MS));
    }
}

// ─── App main ───
extern "C" void app_main(void) {
    init_hardware();

    // Create pet rendering task on Core 0
    xTaskCreatePinnedToCore(
        pet_task,
        "pet_task",
        8192,   // stack size (bytes)
        NULL,
        5,      // priority
        NULL,
        0       // Core 0
    );
    
    ESP_LOGI(TAG, "Pet task started. BLE advertising as 'Claude-XXXX'...");
    
    // Main task exits; FreeRTOS scheduler keeps running
    // (pet_task on Core 0, Bluedroid internals on either core)
    vTaskDelete(NULL);
}
