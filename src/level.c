/*
 * level.c
 * Authors: Filip Rönström and Edward Åsbrink
 *
 * Handles level registration, validation, loading,
 * player resetting and progress calculation.
 */

#include "level.h"
#include "player.h"

#include "../levels/level_01.h"
#include "../levels/level_02.h"
#include "../levels/level_03.h"
#include "../levels/level_04.h"
#include "../levels/level_05.h"
#include "../levels/level_06.h"


// Registry of available levels, ordered by their selection index.
static const Level *levels[] = {
    &level_01,
    &level_02,
    &level_03,
    &level_04,
    &level_05,
    &level_06
};

// Retrieve a level by its index
const Level *level_get(int index) {
    if (index < 0 || index >= level_get_count()) {
        return 0;
    }
    return levels[index];
}

// Calculate the number of registered levels from the array size.
int level_get_count(void) {
    return sizeof(levels) / sizeof(levels[0]);
}

// Reset player and camera
void level_reset_player(GameState *state, const Level *level) {
    if (state == 0 || level == 0) {
        return;
    }

   player_init(&state->player, level->start_x, level->start_y);

   state->camera_x =
    state->player.x - PLAYER_SCREEN_X;
}

/*
 * Validates a level definition before copying its obstacle
 * data into the runtime game state.
 * Resets the player and camera after successful loading.
 * Returns false if the level definition is invalid.
 */
bool level_load(GameState *state, const Level *level) {
    if (state == 0 || level == 0) {
        return false;
    }

    // Ensure obstacle counts fit within the GameState arrays.
    if (level->spike_count < 0 ||
        level->spike_count > MAX_SPIKES ||
        level->block_count < 0 ||
        level->block_count > MAX_BLOCKS) {
            return false;
        }

    // Ensure obstacle arrays exist when their counts are nonzero.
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

/*
 * Calculates level completion as an integer percentage.
 * Progress is measured relative to the level's starting
 * position and limited to the range 0-100.
 */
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

    // Multiply before dividing to preserve precision in integer arithmetic.
    return (distance_travelled * 100) / total_distance;
}
