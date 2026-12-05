/*
 * config.h
 * Authors: Filip Rönström and Edward Åsbrink
 *
 * Shared configuration for display dimensions, player physics,
 * graphical appearance, level limits and game timing.
 */

#ifndef CONFIG_H
#define CONFIG_H

// VGA display
#define VGA_WIDTH 320
#define VGA_HEIGHT 240

// Ground
#define GROUND_Y 200
#define GROUND_HEIGHT (VGA_HEIGHT - GROUND_Y)
#define GROUND_LINE_HEIGHT 2

// Player
#define PLAYER_WIDTH 20
#define PLAYER_HEIGHT 20
#define PLAYER_SCREEN_X 50
#define PLAYER_START_X PLAYER_SCREEN_X
#define PLAYER_START_Y (GROUND_Y - PLAYER_HEIGHT)

// Player physics (pixels and game ticks)
// Positive vertical movement is downward.
#define SCROLL_SPEED 4 // Pixels per tick
#define JUMP_VELOCITY (-13) // Pixels per tick
#define GRAVITY 1 // Pixels per tick squared
#define MAX_FALL_SPEED 10 // Pixels per tick

// Visual player rotation, independent of collision geometry.
#define PLAYER_ROTATION_STEPS 48 // Steps per full rotation
#define PLAYER_ROTATION_SPEED 1 // Rotation steps per tick
 
#define PLAYER_ROTATION_QUARTER (PLAYER_ROTATION_STEPS / 4)
#define PLAYER_ROTATION_HALF (PLAYER_ROTATION_STEPS / 2)

// Fixed-point scaling factor for trigonometric calculations.
#define PLAYER_ROTATION_SCALE 1024

// UI colors using 8-bit RGB332 encoding (3 red, 3 green, 2 blue bits).
#define COLOR_TEXT_WHITE 0xFF
#define COLOR_TEXT_CYAN 0x1F
#define COLOR_TEXT_YELLOW 0xFC
#define COLOR_TEXT_RED 0xE0
#define COLOR_TEXT_GREEN 0x1C

#define COLOR_UI_PANEL 0x25
#define COLOR_UI_BUTTON 0x08

// UI dimensions
#define UI_PANEL_X 20
#define UI_PANEL_Y 55
#define UI_PANEL_WIDTH 280
#define UI_PANEL_HEIGHT 115
#define UI_BORDER_WIDTH 2

// Progress bar dimensions
#define PROGRESS_BAR_X 60
#define PROGRESS_BAR_Y 12
#define PROGRESS_BAR_WIDTH 170
#define PROGRESS_BAR_HEIGHT 10
#define PROGRESS_BAR_BORDER 2

// Progress bar colors
#define COLOR_PROGRESS_BORDER 0xFF
#define COLOR_PROGRESS_BACKGROUND 0x25
#define COLOR_PROGRESS_FILL 0x1C

// Default theme - Level 1 (Blue)
#define COLOR_BACKGROUND 0x01
#define COLOR_BACKGROUND_GRID 0x26

#define COLOR_GROUND 0x25
#define COLOR_GROUND_LINE 0x6F
#define COLOR_GROUND_TILE_SEAM 0x01
#define COLOR_GROUND_TILE_HIGHLIGHT 0x4A

#define COLOR_SPIKE 0x6F
#define COLOR_SPIKE_BORDER 0xBF

#define COLOR_BLOCK 0x26
#define COLOR_BLOCK_BORDER 0x6F
#define COLOR_BLOCK_INNER_BORDER 0x01
#define COLOR_BLOCK_DETAIL 0x4A

// Ground tile pattern
#define GROUND_TILE_WIDTH 32
#define GROUND_TILE_HEIGHT 20
#define GROUND_TILE_SEAM_WIDTH 2

// Background grid and parallax scrolling
#define BACKGROUND_GRID_SPACING 32
// Background moves at one quarter of the camera speed.
#define BACKGROUND_PARALLAX_DIVISOR 4

// Player sprite colors
#define COLOR_PLAYER 0x67
#define COLOR_PLAYER_BORDER 0x21
#define COLOR_PLAYER_INNER_BORDER 0xBB
#define COLOR_PLAYER_FACE COLOR_PLAYER_BORDER

// Player and obstacle decoration dimensions
#define PLAYER_INNER_BORDER_WIDTH 1

#define BLOCK_BORDER_WIDTH 2
#define BLOCK_INNER_BORDER_WIDTH 1
#define BLOCK_DETAIL_SPACING 8

#define PLAYER_BORDER_WIDTH 2
#define SPIKE_BORDER_WIDTH 2

// Finish marker
#define FINISH_POLE_HEIGHT 70
#define FINISH_POLE_WIDTH 2

#define FINISH_FLAG_CELL_SIZE 8
#define FINISH_FLAG_COLUMNS 5
#define FINISH_FLAG_ROWS 3

#define FINISH_DASH_HEIGHT 10
#define FINISH_DASH_SPACING 20

#define COLOR_FINISH_WHITE 0xFF
#define COLOR_FINISH_BLACK 0x00

// Maximum obstacle capacities per level
#define MAX_SPIKES 100
#define MAX_BLOCKS 80

// Target gameplay update frequency in ticks per second
#define GAME_TICK_HZ 60

// Attempt counter
#define ATTEMPT_TEXT_Y 40
#define ATTEMPT_TEXT_SCALE 2

// Display the attempt number for one second,
// then fade it out over the following second.
#define ATTEMPT_VISIBLE_TICKS GAME_TICK_HZ
#define ATTEMPT_FADE_TICKS GAME_TICK_HZ

#define ATTEMPT_TOTAL_TICKS (ATTEMPT_VISIBLE_TICKS + ATTEMPT_FADE_TICKS)


#endif
