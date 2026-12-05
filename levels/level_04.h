/*
 * level_04.h
 * Authors: Filip Rönström and Edward Åsbrink
 *
 * Obstacle layout and configuration for level 4.
 */
#ifndef LEVEL_04_H
#define LEVEL_04_H

#include "level.h"

// Spike positions, dimensions and orientations in world coordinates.
static const Spike level_04_spikes[] = {
    {.x = 250, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 270, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 550, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 650, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 670, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 690, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 1050, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 1070, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 1090, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 1350, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 1450, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 1470, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 1850, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 1870, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 1890, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 2150, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 2250, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 2270, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 2290, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 2650, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 2670, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 2950, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 3050, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 3070, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 3090, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 3450, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 3470, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 3490, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 3750, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 3850, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 3870, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 4250, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 4270, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 4290, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 4550, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 4650, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 4670, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 4690, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 5050, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 5070, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 5350, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 5450, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 5470, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 5490, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 5850, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 5870, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 5890, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 6150, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 6250, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 6270, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 6650, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 6670, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 6690, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 6950, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 7050, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 7070, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 7090, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 7450, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 7470, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 7750, .y = 175, .height = 25, .width = 25, .upside_down = false},
    {.x = 7850, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 7870, .y = 180, .height = 20, .width = 20, .upside_down = false},
    {.x = 7890, .y = 180, .height = 20, .width = 20, .upside_down = false},
};

// Block positions and dimensions in world coordinates.
static const Block level_04_blocks[] = {
    {.x = 390, .y = 165, .height = 35, .width = 40},
    {.x = 430, .y = 150, .height = 50, .width = 44},
    {.x = 790, .y = 160, .height = 40, .width = 40},
    {.x = 1190, .y = 170, .height = 30, .width = 40},
    {.x = 1230, .y = 155, .height = 45, .width = 44},
    {.x = 1590, .y = 165, .height = 35, .width = 40},
    {.x = 1990, .y = 160, .height = 40, .width = 40},
    {.x = 2030, .y = 145, .height = 55, .width = 44},
    {.x = 2390, .y = 170, .height = 30, .width = 40},
    {.x = 2790, .y = 165, .height = 35, .width = 40},
    {.x = 2830, .y = 150, .height = 50, .width = 44},
    {.x = 3190, .y = 160, .height = 40, .width = 40},
    {.x = 3590, .y = 170, .height = 30, .width = 40},
    {.x = 3630, .y = 155, .height = 45, .width = 44},
    {.x = 3990, .y = 165, .height = 35, .width = 40},
    {.x = 4390, .y = 160, .height = 40, .width = 40},
    {.x = 4430, .y = 145, .height = 55, .width = 44},
    {.x = 4790, .y = 170, .height = 30, .width = 40},
    {.x = 5190, .y = 165, .height = 35, .width = 40},
    {.x = 5230, .y = 150, .height = 50, .width = 44},
    {.x = 5590, .y = 160, .height = 40, .width = 40},
    {.x = 5990, .y = 170, .height = 30, .width = 40},
    {.x = 6030, .y = 155, .height = 45, .width = 44},
    {.x = 6390, .y = 165, .height = 35, .width = 40},
    {.x = 6790, .y = 160, .height = 40, .width = 40},
    {.x = 6830, .y = 145, .height = 55, .width = 44},
    {.x = 7190, .y = 170, .height = 30, .width = 40},
    {.x = 7590, .y = 165, .height = 35, .width = 40},
    {.x = 7630, .y = 150, .height = 50, .width = 44},
    {.x = 7990, .y = 160, .height = 40, .width = 40},
};

// Level configuration with automatically calculated obstacle counts.
static const Level level_04 = {
    .spikes = level_04_spikes,
    .spike_count = sizeof(level_04_spikes) / sizeof(level_04_spikes[0]),
    .blocks = level_04_blocks,
    .block_count = sizeof(level_04_blocks) / sizeof(level_04_blocks[0]),
    .start_x = PLAYER_START_X,
    .start_y = PLAYER_START_Y,
    .finish_x = 8450
};

#endif
