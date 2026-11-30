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

// Player physics
#define SCROLL_SPEED 4
#define JUMP_VELOCITY (-13)
#define GRAVITY 1
#define MAX_FALL_SPEED 10

// UI colors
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

// Game object colors
#define COLOR_BACKGROUND 0x01
#define COLOR_GROUND 0x49
#define COLOR_GROUND_LINE 0x1A

#define COLOR_PLAYER 0x67
#define COLOR_PLAYER_BORDER 0x21

#define COLOR_SPIKE 0xE1
#define COLOR_SPIKE_BORDER 0xA1

#define COLOR_BLOCK 0x45

#define PLAYER_BORDER_WIDTH 2
#define SPIKE_BORDER_WIDTH 2



// Level
#define MAX_SPIKES 100
#define MAX_BLOCKS 80

// Game timing
#define GAME_TICK_HZ 60


#endif
