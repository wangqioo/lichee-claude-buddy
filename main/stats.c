/**
 * @file stats.c
 * @brief NVS-backed statistics implementation
 */

#include "stats.h"
#include "nvs_flash.h"
#include "nvs.h"
#include "esp_log.h"
#include <string.h>

#define TAG "stats"
#define NVS_NAMESPACE "buddy"

static Settings _settings = {
    .sound = true,
    .bt = true,
    .wifi = false,
    .led = true,
    .hud = true,
    .clock_rot = 0,
};

static uint32_t _total_approvals = 0;
static uint32_t _total_denials = 0;
static uint32_t _total_naps = 0;
static uint32_t _total_tokens = 0;
static uint32_t _level = 0;
static uint32_t _species_idx = 0;

static uint32_t _approvals_this_hour = 0;
static uint32_t _hour_start = 0;

static nvs_handle_t _nvs = 0;

static void _nvs_open(void) {
    if (_nvs == 0) {
        nvs_open(NVS_NAMESPACE, NVS_READWRITE, &_nvs);
    }
}

void stats_init(void) {
    _nvs_open();

    // Load settings
    size_t sz = sizeof(Settings);
    if (nvs_get_blob(_nvs, "settings", &_settings, &sz) != ESP_OK) {
        // Use defaults
        stats_save_settings();
    }

    // Load counts
    nvs_get_u32(_nvs, "appr", &_total_approvals);
    nvs_get_u32(_nvs, "deny", &_total_denials);
    nvs_get_u32(_nvs, "nap",  &_total_naps);
    nvs_get_u32(_nvs, "tokens", &_total_tokens);
    nvs_get_u32(_nvs, "lvl",  &_level);
    nvs_get_u32(_nvs, "species", &_species_idx);

    ESP_LOGI(TAG, "Stats loaded: appr=%lu deny=%lu naps=%lu level=%lu species=%lu",
             _total_approvals, _total_denials, _total_naps, _level, _species_idx);
}

Settings *stats_settings(void) {
    return &_settings;
}

void stats_save_settings(void) {
    _nvs_open();
    nvs_set_blob(_nvs, "settings", &_settings, sizeof(Settings));
    nvs_commit(_nvs);
}

void stats_on_bridge_tokens(uint32_t bridge_tokens) {
    if (bridge_tokens > _total_tokens) {
        uint32_t old_level = _level;
        _total_tokens = bridge_tokens;
        _level = bridge_tokens / 50000;  // Level every 50K tokens
        
        if (_level > old_level) {
            nvs_set_u32(_nvs, "lvl", _level);
            nvs_set_u32(_nvs, "tokens", _total_tokens);
            nvs_commit(_nvs);
        }
    }
}

uint32_t stats_level(void) {
    return _level;
}

void stats_species_save(uint8_t idx) {
    _species_idx = idx;
    _nvs_open();
    nvs_set_u32(_nvs, "species", idx);
    nvs_commit(_nvs);
}

uint8_t stats_species_load(void) {
    return (uint8_t)_species_idx;
}

void stats_increment_approval(void) {
    _total_approvals++;
    _approvals_this_hour++;
    _nvs_open();
    nvs_set_u32(_nvs, "appr", _total_approvals);
    nvs_commit(_nvs);
}

void stats_increment_denial(void) {
    _total_denials++;
    _nvs_open();
    nvs_set_u32(_nvs, "deny", _total_denials);
    nvs_commit(_nvs);
}

void stats_increment_nap(void) {
    _total_naps++;
    _nvs_open();
    nvs_set_u32(_nvs, "nap", _total_naps);
    nvs_commit(_nvs);
}

uint32_t stats_approvals(void) { return _total_approvals; }
uint32_t stats_denials(void)  { return _total_denials; }
uint32_t stats_naps(void)     { return _total_naps; }

void stats_get_report(StatsReport *r) {
    r->approvals = _total_approvals;
    r->denials = _total_denials;
    r->velocity = _approvals_this_hour;
    r->naps = _total_naps;
    r->level = _level;
    r->tokens_today = 0;  // computed from bridge data
}
