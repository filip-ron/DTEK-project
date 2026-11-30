#include "level.h"
#include "../levels/level_01.h"

// Retrieve a level by its index
const Level *level_get(int index) {
    switch (index) {
        case 0:
            return &level_01;
        
        default:
            return 0;
    }
}

// Reset player and camera
void level_reset_player(GameState *state, const Level *level) {
    if (state == 0 || level == 0) {
        return;
    }

    state->player.x = level->start_x;
    state->player.y = level->start_y;

    state->player.width = PLAYER_WIDTH;
    state->player.height = PLAYER_HEIGHT;

    state->camera_x = state->player.x - PLAYER_SCREEN_X;
}

// Load level data into GameState
bool level_load(GameState *state, const Level *level) {
    if (state == 0 || level == 0) {
        return false;
    }

    // Validate obstacle counts
    if (level->spike_count < 0 ||
        level->spike_count > MAX_SPIKES ||
        level->block_count < 0 ||
        level->block_count > MAX_BLOCKS) {
            return false;
        }
    
    // Validate obstacle arrays
    if ((level->spike_count > 0 && level->spikes == 0) ||
        (level->block_count > 0 && level->blocks == 0)) {
            return false;
        }
    
    // Validate finish position
    if (level->finish_x <= level->start_x) {
        return false;
    }

    // Copy spikes
    state->spike_count = level->spike_count;

    for (int i = 0; i < level->spike_count; i++) {
        state->spikes[i] = level->spikes[i];
    }

    // Copy blocks
    state->block_count = level->block_count;

    for (int i = 0; i < level->block_count; i++) {
        state->blocks[i] = level->blocks[i];
    }

    level_reset_player(state, level);

    return true;
}

// Caluclate current level progress
int level_get_progress(const GameState *state, const Level *level) {
    if (state == 0 || level == 0) {
        return 0;
    }

    if (level->finish_x <= level->start_x) {
        return 0;
    }

    if (state->player.x <= level->start_x) {
        return 0;
    }

    if (state->player.x >= level->finish_x) {
        return 100;
    }

    int distance_travelled = state->player.x - level->start_x;
    int total_distance = level->finish_x - level->start_x;

    return (distance_travelled * 100) / total_distance;
}
