/*
 * game.h
 * Primary author: Edward Åsbrink
 * Additional contributions: Filip Rönström
 * (rotation, selected level and attempt tracking fields).
 *
 * Defines game entities, game states and the shared
 * game state used by the gameplay and graphics modules.
 */

#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include "config.h"

typedef struct {
    // Position and dimension
    int x;
    int y;
    int width;
    int height;

    // Physics
    int velocity_y;
    bool grounded;

    // Visual rotation
    int rotation_step;
    int rotation_target;
} Player;

// Triangular obstacle defined in world coordinates.
typedef struct {
    int x;
    int y;
    int width;
    int height;
    bool upside_down;
} Spike;

// Rectangular obstacle defined in world coordinates.
typedef struct {
    int x;
    int y;
    int width;
    int height;
} Block;

typedef enum {
    GAME_MENU,
    GAME_RUNNING,
    GAME_PAUSED,
    GAME_OVER,
    GAME_WON
} GameStatus;

typedef struct {
    Player player;

    // Level obstacles
    Spike spikes[MAX_SPIKES];
    int spike_count;

    Block blocks[MAX_BLOCKS];
    int block_count;

    // Camera and current game status
    int camera_x;
    GameStatus status;

    // Menu selection and currently loaded level
    int selected_level_index;
    int active_level_index;

    // Attempt number and elapsed display ticks
    unsigned int attempt_count;
    unsigned int attempt_ticks;
} GameState;




#endif