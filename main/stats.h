/**
 * @file stats.h
 * @brief NVS-backed statistics and settings storage
 * Adapted from original claude-desktop-buddy stats.h
 */

#pragma once

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    bool sound;
    bool bt;
    bool wifi;
    bool led;
    bool hud;
    uint8_t clock_rot;  // 0=auto, 1=portrait, 2=landscape
} Settings;

// Initialize NVS storage
void stats_init(void);

// Settings
Settings *stats_settings(void);
void stats_save_settings(void);

// Token tracking
void stats_on_bridge_tokens(uint32_t bridge_tokens);
uint32_t stats_level(void);

// Species (ASCII pet) selection
void stats_species_save(uint8_t idx);
uint8_t stats_species_load(void);

// Lifecycle stats
uint32_t stats_approvals(void);
uint32_t stats_denials(void);
uint32_t stats_naps(void);
void stats_increment_approval(void);
void stats_increment_denial(void);
void stats_increment_nap(void);

// Stats reporting for status command
typedef struct {
    uint32_t approvals;
    uint32_t denials;
    uint32_t velocity;   // approvals in last hour
    uint32_t naps;
    uint32_t level;
    uint32_t tokens_today;
} StatsReport;

void stats_get_report(StatsReport *r);

#ifdef __cplusplus
}
#endif
