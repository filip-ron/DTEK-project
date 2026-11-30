#ifndef LEVEL_H
#define LEVEL_H

#include "game.h"

typedef struct {
    const Spike *spikes;
    int spike_count;

    const Block *blocks;
    int block_count;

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