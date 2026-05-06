/**
 * @file buddy.h
 * @brief ASCII pet rendering system
 * Adapted from original claude-desktop-buddy buddy.h
 */

#pragma once

#include <stdint.h>
#include <stdbool.h>

// Forward declaration of PersonaState
typedef enum {
    P_SLEEP = 0,
    P_IDLE,
    P_BUSY,
    P_ATTENTION,
    P_CELEBRATE,
    P_DIZZY,
    P_HEART,
    P_COUNT
} PersonaState;

// Color palette for ASCII pets
typedef struct {
    uint16_t body;
    uint16_t bg;
    uint16_t text;
    uint16_t text_dim;
    uint16_t ink;
} Palette;

// Return current palette (may change with species)
const Palette *buddy_palette(void);

// Species management
uint8_t buddy_species_count(void);
uint8_t buddy_species_idx(void);
void    buddy_set_species_idx(uint8_t idx);
void    buddy_next_species(void);

// Rendering
void buddy_render(PersonaState state);
void buddy_invalidate(void);
void buddy_set_peek(bool peek);

// Pet positions
#define BUDDY_X_CENTER  67    // center X within pet area
#define BUDDY_Y_OVERLAY 6     // particles appear here (Zzz, hearts)

// Initialize buddy system
void buddy_init(void);
