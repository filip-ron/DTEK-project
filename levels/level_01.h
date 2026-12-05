/*
 * level_01.h
 * Authors: Filip Rönström and Edward Åsbrink
 *
 * Obstacle layout and configuration for level 1.
 */
#ifndef LEVEL_01_H
#define LEVEL_01_H

#include "level.h"

// Spike positions, dimensions and orientations in world coordinates.
static const Spike level_01_spikes[] = {
    {.x = 180, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 300, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 325, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 550, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 750, .y = 175, .height = 25, .width = 25, .upside_down = false}
};

// Block positions and dimensions in world coordinates.
static const Block level_01_blocks[] = {
    {.x = 420, .y = 170, .height = 30, .width = 30},
    {.x = 620, .y = 150, .height = 50, .width = 50},
    {.x = 850, .y = 170, .height = 30, .width = 30}
};

// Level configuration with automatically calculated obstacle counts.
static const Level level_01 = {
    .spikes = level_01_spikes,
    .spike_count = sizeof(level_01_spikes) / sizeof(level_01_spikes[0]),
    
    .blocks = level_01_blocks,
    .block_count = sizeof(level_01_blocks) / sizeof(level_01_blocks[0]),

    .start_x = PLAYER_START_X,
    .start_y = PLAYER_START_Y,
    .finish_x = 950
};

#endif