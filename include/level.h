/*
 * level.h
 * Authors: Filip Rönström and Edward Åsbrink
 *
 * Defines the level data structure and public interface
 * for level management.
 */

#ifndef LEVEL_H
#define LEVEL_H

#include "game.h"

// Static level definition containing obstacle arrays
// and world-coordinate starting and finish positions.
typedef struct {
    // Triangular obstacles
    const Spike *spikes;
    int spike_count;

    // Rectangular obstacles
    const Block *blocks;
    int block_count;

    // Level boundaries and starting position
    int start_x;
    int start_y;
    int finish_x;
} Level;

const Level *level_get(int index);

bool level_load(GameState *state, const Level *level);

void level_reset_player(GameState *state, const Level *level);

int level_get_progress(const GameState *state, const Level *level);

int level_get_count(void);




#endif