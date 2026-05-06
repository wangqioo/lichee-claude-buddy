/**
 * @file buttons.c
 * @brief BOOT key (GPIO0) handling with debounce and long/short detection
 */

#include "buttons.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_log.h"
#include "esp_timer.h"

#define TAG "buttons"
#define BTN_GPIO   GPIO_NUM_0

// Debounce and timing thresholds (ms)
#define DEBOUNCE_MS     50
#define SHORT_MAX_MS    500
#define LONG_MIN_MS     1000
#define DOUBLE_GAP_MS   400

static QueueHandle_t _btn_queue = NULL;
static volatile bool _startup_held = false;

// ISR handler
static void IRAM_ATTR btn_isr_handler(void *arg) {
    uint32_t gpio_num = (uint32_t)arg;
    int level = gpio_get_level(gpio_num);
    // Send edge event: 0=falling (press), 1=rising (release)
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    xQueueSendFromISR(_btn_queue, &level, &xHigherPriorityTaskWoken);
    if (xHigherPriorityTaskWoken) {
        portYIELD_FROM_ISR();
    }
}

// Debounce read
static int _debounced_read(void) {
    int v0 = gpio_get_level(BTN_GPIO);
    vTaskDelay(pdMS_TO_TICKS(10));
    int v1 = gpio_get_level(BTN_GPIO);
    vTaskDelay(pdMS_TO_TICKS(10));
    int v2 = gpio_get_level(BTN_GPIO);
    return (v0 + v1 + v2 >= 2) ? 1 : 0;
}

void buttons_init(void) {
    // Check if held at boot
    int boot_level = gpio_get_level(BTN_GPIO);
    _startup_held = (boot_level == 0);

    // Configure GPIO
    gpio_config_t io_conf = {
        .intr_type = GPIO_INTR_ANYEDGE,
        .mode = GPIO_MODE_INPUT,
        .pin_bit_mask = (1ULL << BTN_GPIO),
        .pull_up_en = true,
        .pull_down_en = false,
    };
    gpio_config(&io_conf);

    // Create queue for edge events
    _btn_queue = xQueueCreate(16, sizeof(int));

    // Install ISR
    gpio_install_isr_service(0);
    gpio_isr_handler_add(BTN_GPIO, btn_isr_handler, (void *)BTN_GPIO);

    ESP_LOGI(TAG, "Button initialized, GPIO%d, startup_held=%d", BTN_GPIO, _startup_held);
}

ButtonEvent buttons_poll(void) {
    static uint64_t _last_press_time = 0;
    static uint64_t _last_release_time = 0;
    static bool _waiting_release = false;
    static uint64_t _press_start = 0;

    uint64_t now = esp_timer_get_time() / 1000;
    int edge;
    
    while (xQueueReceive(_btn_queue, &edge, 0) == pdTRUE) {
        if (edge == 0) {
            // Falling edge: button pressed
            _press_start = now;
            _waiting_release = true;
        } else {
            // Rising edge: button released
            if (_waiting_release) {
                uint64_t duration = now - _press_start;
                _waiting_release = false;

                if (duration >= LONG_MIN_MS) {
                    _last_release_time = now;
                    _last_press_time = 0;
                    return BTN_LONG;
                } else if (duration >= DEBOUNCE_MS) {
                    // Short press: check for double-click
                    if (_last_release_time > 0 && (now - _last_release_time) < DOUBLE_GAP_MS) {
                        _last_release_time = 0;
                        _last_press_time = 0;
                        return BTN_DOUBLE;
                    }
                    _last_release_time = now;
                    _last_press_time = now;
                }
            }
        }
    }

    // Check if a short press expired without double-click
    if (_last_press_time > 0 && (now - _last_press_time) > DOUBLE_GAP_MS) {
        _last_press_time = 0;
        return BTN_SHORT;
    }

    return BTN_NONE;
}

bool buttons_is_held(void) {
    return gpio_get_level(BTN_GPIO) == 0;
}

bool buttons_startup_held(void) {
    return _startup_held;
}
