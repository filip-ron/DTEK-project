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
#define MAX_SPIKES 20
#define MAX_BLOCKS 40

// Game timing
#define GAME_TICK_HZ 60


#endif
