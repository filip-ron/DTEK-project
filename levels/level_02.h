/*
 * level_02.h
 * Authors: Filip Rönström and Edward Åsbrink
 *
 * Obstacle layout and configuration for level 2.
 */

#ifndef LEVEL_02_H
#define LEVEL_02_H

#include "level.h"

// Spike positions, dimensions and orientations in world coordinates.
static const Spike level_02_spikes[] = {
    {.x = 250, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 275, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 610, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 750, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 775, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 1110, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 1250, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 1275, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 1610, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 1750, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 1775, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 2110, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 2250, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 2275, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 2610, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 2750, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 2775, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 3110, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 3250, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 3275, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 3610, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 3750, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 3775, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 4110, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 4250, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 4275, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 4610, .y = 175, .height = 25, .width = 25, .upside_down = false},
};

// Block positions and dimensions in world coordinates.
static const Block level_02_blocks[] = {
    {.x = 400, .y = 170, .height = 30, .width = 40},
    {.x = 440, .y = 150, .height = 50, .width = 45},
    {.x = 900, .y = 170, .height = 30, .width = 40},
    {.x = 940, .y = 150, .height = 50, .width = 45},
    {.x = 1400, .y = 170, .height = 30, .width = 40},
    {.x = 1440, .y = 150, .height = 50, .width = 45},
    {.x = 1900, .y = 170, .height = 30, .width = 40},
    {.x = 1940, .y = 150, .height = 50, .width = 45},
    {.x = 2400, .y = 170, .height = 30, .width = 40},
    {.x = 2440, .y = 150, .height = 50, .width = 45},
    {.x = 2900, .y = 170, .height = 30, .width = 40},
    {.x = 2940, .y = 150, .height = 50, .width = 45},
    {.x = 3400, .y = 170, .height = 30, .width = 40},
    {.x = 3440, .y = 150, .height = 50, .width = 45},
    {.x = 3900, .y = 170, .height = 30, .width = 40},
    {.x = 3940, .y = 150, .height = 50, .width = 45},
    {.x = 4400, .y = 170, .height = 30, .width = 40},
    {.x = 4440, .y = 150, .height = 50, .width = 45},
};

// Level configuration with automatically calculated obstacle counts.
static const Level level_02 = {
    .spikes = level_02_spikes,
    .spike_count = sizeof(level_02_spikes) / sizeof(level_02_spikes[0]),
    .blocks = level_02_blocks,
    .block_count = sizeof(level_02_blocks) / sizeof(level_02_blocks[0]),
    .start_x = PLAYER_START_X,
    .start_y = PLAYER_START_Y,
    .finish_x = 4850
};

#endif
