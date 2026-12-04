#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include "config.h"

typedef struct {
    int x;
    int y;
    int width;
    int height;
    int velocity_y;
    bool grounded;
    int rotation_step;
    int rotation_target;
} Player;


typedef struct {
    int x;
    int y;
    int width;
    int height;
    bool upside_down;
} Spike;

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

    Spike spikes[MAX_SPIKES];
    int spike_count;

    Block blocks[MAX_BLOCKS];
    int block_count;

    int camera_x;
    GameStatus status;

    int selected_level_index;
    int active_level_index;

    unsigned int attempt_count;
    unsigned int attempt_ticks;
} GameState;




#endif