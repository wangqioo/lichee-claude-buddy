/**
 * @file data.c
 * @brief Claude Desktop BLE protocol parser implementation
 * 
 * Uses ArduinoJson for JSON parsing.
 * Supports both BLE and USB/Serial transports.
 */

#include "data.h"
#include "ble_bridge.h"
#include "stats.h"
#include "esp_log.h"
#include "esp_timer.h"
#include <string.h>
#include <ArduinoJson.h>

#define TAG "data"

// --- Internal state ---
static uint32_t _last_live_ms = 0;
static uint32_t _last_bt_byte_ms = 0;
static bool     _demo_mode = false;
static uint8_t  _demo_idx = 0;
static uint32_t _demo_next = 0;
static bool     _rtc_valid = false;

// Demo scenarios
typedef struct {
    const char *name;
    uint8_t total, running, waiting;
    bool completed;
    uint32_t tokens;
} _Fake;

static const _Fake _FAKES[] = {
    {"asleep",    0, 0, 0, false, 0},
    {"one idle",  1, 0, 0, false, 12000},
    {"busy",      4, 3, 0, false, 89000},
    {"attention", 2, 1, 1, false, 45000},
    {"completed", 1, 0, 0, true,  142000},
};

void data_init(void) {
    _last_live_ms = 0;
    _last_bt_byte_ms = 0;
    _demo_mode = false;
    _rtc_valid = false;
}

bool data_connected(void) {
    if (_last_live_ms == 0) return false;
    return (esp_timer_get_time() / 1000 - _last_live_ms) <= 30000;
}

bool data_bt_active(void) {
    if (_last_bt_byte_ms == 0) return false;
    return (esp_timer_get_time() / 1000 - _last_bt_byte_ms) <= 15000;
}

bool data_demo(void) { return _demo_mode; }

void data_set_demo(bool on) {
    _demo_mode = on;
    if (on) { _demo_idx = 0; _demo_next = esp_timer_get_time() / 1000; }
}

bool data_rtc_valid(void) { return _rtc_valid; }

const char *data_scenario_name(void) {
    if (_demo_mode) return _FAKES[_demo_idx].name;
    if (data_connected()) return data_bt_active() ? "bt" : "usb";
    return "none";
}

void data_send_cmd(const char *json) {
    size_t len = strlen(json);
    // Send to BLE
    ble_bridge_write((const uint8_t *)json, len);
    // Also send newline
    ble_bridge_write((const uint8_t *)"\n", 1);
    // Log to serial for debug
    printf("%s\n", json);
}

// --- Line buffer for BLE reassembly ---
#define LINE_BUF_SIZE 1024
typedef struct {
    char buf[LINE_BUF_SIZE];
    uint16_t len;
} LineBuf;

static LineBuf _bt_line = {{0}, 0};
static LineBuf _usb_line = {{0}, 0};

static void _feed_line(LineBuf *lb, char c, TamaState *out) {
    if (c == '\n' || c == '\r') {
        if (lb->len > 0) {
            lb->buf[lb->len] = 0;
            if (lb->buf[0] == '{') {
                _apply_json(lb->buf, out);
            }
            lb->len = 0;
        }
    } else if (lb->len < LINE_BUF_SIZE - 1) {
        lb->buf[lb->len++] = c;
    }
}

// --- JSON parser ---
static void _apply_json(const char *line, TamaState *out) {
    JsonDocument doc;
    DeserializationError err = deserializeJson(doc, line);
    if (err) {
        ESP_LOGW(TAG, "JSON parse error: %s", err.c_str());
        return;
    }

    uint32_t now = esp_timer_get_time() / 1000;

    // Time sync: {"time":[epoch_sec, tz_offset_sec]}
    JsonArray t = doc["time"];
    if (!t.isNull() && t.size() == 2) {
        time_t local = (time_t)t[0].as<uint32_t>() + (int32_t)t[1];
        struct tm lt;
        gmtime_r(&local, &lt);
        // Store in RTC if available
        _rtc_valid = true;
        _last_live_ms = now;
        ESP_LOGI(TAG, "Time synced: %02d:%02d:%02d", lt.tm_hour, lt.tm_min, lt.tm_sec);
        return;
    }

    // Heartbeat snapshot
    out->sessions_total     = doc["total"]     | out->sessions_total;
    out->sessions_running   = doc["running"]   | out->sessions_running;
    out->sessions_waiting   = doc["waiting"]   | out->sessions_waiting;
    out->recently_completed = doc["completed"] | false;

    uint32_t bridge_tokens = doc["tokens"] | 0;
    if (!doc["tokens"].isNull()) {
        stats_on_bridge_tokens(bridge_tokens);
    }
    out->tokens_today = doc["tokens_today"] | out->tokens_today;

    const char *m = doc["msg"];
    if (m) {
        strncpy(out->msg, m, sizeof(out->msg) - 1);
        out->msg[sizeof(out->msg) - 1] = 0;
    }

    // Recent transcript entries
    JsonArray la = doc["entries"];
    if (!la.isNull()) {
        uint8_t n = 0;
        for (JsonVariant v : la) {
            if (n >= 8) break;
            const char *s = v.as<const char *>();
            strncpy(out->lines[n], s ? s : "", 91);
            out->lines[n][91] = 0;
            n++;
        }
        if (n != out->n_lines || (n > 0 && strcmp(out->lines[n-1], out->msg) != 0)) {
            out->line_gen++;
        }
        out->n_lines = n;
    }

    // Pending permission prompt
    JsonObject pr = doc["prompt"];
    if (!pr.isNull()) {
        const char *pid = pr["id"];
        const char *pt  = pr["tool"];
        const char *ph  = pr["hint"];
        strncpy(out->prompt_id,   pid ? pid : "", sizeof(out->prompt_id) - 1);
        out->prompt_id[sizeof(out->prompt_id) - 1] = 0;
        strncpy(out->prompt_tool, pt  ? pt  : "", sizeof(out->prompt_tool) - 1);
        out->prompt_tool[sizeof(out->prompt_tool) - 1] = 0;
        strncpy(out->prompt_hint, ph  ? ph  : "", sizeof(out->prompt_hint) - 1);
        out->prompt_hint[sizeof(out->prompt_hint) - 1] = 0;
    } else {
        out->prompt_id[0] = 0;
        out->prompt_tool[0] = 0;
        out->prompt_hint[0] = 0;
    }

    out->last_updated = now;
    _last_live_ms = now;
}

// --- Main poll function ---
void data_poll(TamaState *out) {
    uint32_t now = esp_timer_get_time() / 1000;

    // Demo mode
    if (_demo_mode) {
        if (now >= _demo_next) {
            _demo_idx = (_demo_idx + 1) % 5;
            _demo_next = now + 8000;
        }
        const _Fake *s = &_FAKES[_demo_idx];
        out->sessions_total = s->total;
        out->sessions_running = s->running;
        out->sessions_waiting = s->waiting;
        out->recently_completed = s->completed;
        out->tokens_today = s->tokens;
        out->last_updated = now;
        out->connected = true;
        snprintf(out->msg, sizeof(out->msg), "demo: %s", s->name);
        return;
    }

    // Feed BLE data into line buffer
    while (ble_bridge_available() > 0) {
        int c = ble_bridge_read();
        if (c < 0) break;
        _last_bt_byte_ms = now;
        _feed_line(&_bt_line, (char)c, out);
    }

    out->connected = data_connected();
    if (!out->connected) {
        out->sessions_total = 0;
        out->sessions_running = 0;
        out->sessions_waiting = 0;
        out->recently_completed = false;
        out->last_updated = now;
        strncpy(out->msg, "No Claude connected", sizeof(out->msg) - 1);
        out->msg[sizeof(out->msg) - 1] = 0;
    }
}
