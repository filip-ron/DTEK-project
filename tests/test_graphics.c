
#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include "graphics.h"
#include "config.h"
#include "level.h"

static uint8_t expected_background(int x, int y, int camera_x) {
    int offset = (camera_x / BACKGROUND_PARALLAX_DIVISOR) % BACKGROUND_GRID_SPACING;
    if (offset < 0) offset += BACKGROUND_GRID_SPACING;
    return ((x + offset) % BACKGROUND_GRID_SPACING == 0 ||
            y % BACKGROUND_GRID_SPACING == 0)
        ? COLOR_BACKGROUND_GRID : COLOR_BACKGROUND;
}

int main(void) {
    graphics_init();

    // ============================================================
    // Test 1: Normal rectangle
    // ============================================================
    graphics_clear(0x00);
    graphics_draw_rect(10, 20, 30, 15, 0xFF);

    assert(graphics_get_pixel(10, 20) == 0xFF);
    assert(graphics_get_pixel(39, 34) == 0xFF);
    assert(graphics_get_pixel(40, 34) == 0x00);
    assert(graphics_get_pixel(39, 35) == 0x00);

    printf("Test 1 passed: Normal rectangle\n");


    // ============================================================
    // Test 2: Rectangle clipping
    // ============================================================
    graphics_clear(0x00);
    graphics_draw_rect(-10, 20, 30, 10, 0xFF);

    assert(graphics_get_pixel(0, 20) == 0xFF);
    assert(graphics_get_pixel(19, 29) == 0xFF);
    assert(graphics_get_pixel(20, 20) == 0x00);

    printf("Test 2 passed: Rectangle clipping\n");


    // ============================================================
    // Test 3: Completely off-screen rectangle
    // ============================================================
    graphics_clear(0x00);
    graphics_draw_rect(350, 20, 30, 10, 0xFF);

    assert(graphics_get_pixel(319, 20) == 0x00);

    printf("Test 3 passed: Off-screen rectangle\n");


    // ============================================================
    // Test 4: Zero-width rectangle
    // ============================================================
    graphics_clear(0x00);
    graphics_draw_rect(10, 20, 0, 10, 0xFF);

    assert(graphics_get_pixel(10, 20) == 0x00);

    printf("Test 4 passed: Zero-width rectangle\n");


    // ============================================================
    // Test 5: Normal triangle
    // ============================================================
    graphics_clear(0x00);
    graphics_draw_triangle(100, 50, 7, 4, 0xFF, false);

    assert(graphics_get_pixel(103, 50) == 0xFF);
    assert(graphics_get_pixel(100, 53) == 0xFF);
    assert(graphics_get_pixel(106, 53) == 0xFF);
    assert(graphics_get_pixel(100, 50) == 0x00);

    printf("Test 5 passed: Normal triangle\n");


    // ============================================================
    // Test 6: Upside-down triangle
    // ============================================================
    graphics_clear(0x00);
    graphics_draw_triangle(100, 50, 7, 4, 0xFF, true);

    assert(graphics_get_pixel(100, 50) == 0xFF);
    assert(graphics_get_pixel(106, 50) == 0xFF);
    assert(graphics_get_pixel(103, 53) == 0xFF);
    assert(graphics_get_pixel(100, 53) == 0x00);

    printf("Test 6 passed: Upside-down triangle\n");


    // ============================================================
    // Test 7: Triangle clipping
    // ============================================================
    graphics_clear(0x00);
    graphics_draw_triangle(-3, 50, 7, 4, 0xFF, false);

    assert(graphics_get_pixel(0, 53) == 0xFF);
    assert(graphics_get_pixel(3, 53) == 0xFF);
    assert(graphics_get_pixel(4, 53) == 0x00);

    printf("Test 7 passed: Triangle clipping\n");


    // ============================================================
    // Test 8: Single-row triangle
    // ============================================================
    graphics_clear(0x00);
    graphics_draw_triangle(100, 50, 7, 1, 0xFF, false);

    assert(graphics_get_pixel(100, 50) == 0xFF);
    assert(graphics_get_pixel(106, 50) == 0xFF);
    assert(graphics_get_pixel(103, 49) == 0x00);
    assert(graphics_get_pixel(103, 51) == 0x00);

    printf("Test 8 passed: Single-row triangle\n");


    // ============================================================
    // Test 9: Ground rendering and highlight
    // ============================================================
    GameState ground_state = {0};
       ground_state.status = GAME_RUNNING;

       graphics_render(&ground_state);

       // Background above the ground
       assert(graphics_get_pixel(100, GROUND_Y - 1) == expected_background(100, GROUND_Y - 1, 0));

       // Ground highlight
       for (int y = GROUND_Y; y < GROUND_Y + GROUND_LINE_HEIGHT; y++) {
              assert(graphics_get_pixel(100, y)
              == COLOR_GROUND_LINE);
       }

       // Regular ground below the highlight
       assert(graphics_get_pixel(100, GROUND_Y + GROUND_LINE_HEIGHT)
              == COLOR_GROUND);

       assert(graphics_get_pixel(100, VGA_HEIGHT - 1)
              == COLOR_GROUND);

       printf("Test 9 passed: Ground rendering and highlight\n");


    // ============================================================
    // Test 10: Player rendering with border
    // ============================================================
    GameState player_state = {0};
    player_state.status = GAME_RUNNING;

    player_state.player.x = PLAYER_SCREEN_X;
    player_state.player.y = 100;
    player_state.player.width = 20;
    player_state.player.height = 20;
    player_state.camera_x = 0;

    graphics_render(&player_state);

    // Outer border
    assert(graphics_get_pixel(PLAYER_SCREEN_X, 100)
           == COLOR_PLAYER_BORDER);
    assert(graphics_get_pixel(PLAYER_SCREEN_X + 19, 119)
           == COLOR_PLAYER_BORDER);
    assert(graphics_get_pixel(PLAYER_SCREEN_X + 1, 110)
           == COLOR_PLAYER_BORDER);

    // Inner border and bright interior
    assert(graphics_get_pixel(PLAYER_SCREEN_X + 2, 102)
           == COLOR_PLAYER_INNER_BORDER);
    assert(graphics_get_pixel(PLAYER_SCREEN_X + 17, 117)
           == COLOR_PLAYER_INNER_BORDER);
    assert(graphics_get_pixel(PLAYER_SCREEN_X + 10, 110)
           == COLOR_PLAYER);

    // Outside player
    assert(graphics_get_pixel(PLAYER_SCREEN_X - 1, 100) == expected_background(PLAYER_SCREEN_X - 1, 100, 0));
    assert(graphics_get_pixel(PLAYER_SCREEN_X + 20, 100) == expected_background(PLAYER_SCREEN_X + 20, 100, 0));
    assert(graphics_get_pixel(PLAYER_SCREEN_X, 120) == expected_background(PLAYER_SCREEN_X, 120, 0));

    printf("Test 10 passed: Player rendering with border\n");


    // ============================================================
    // Test 11: Normal spike with border
    // ============================================================
    GameState spike_state = {0};
    spike_state.status = GAME_RUNNING;

    spike_state.spike_count = 1;
    spike_state.spikes[0].x = 100;
    spike_state.spikes[0].y = 100;
    spike_state.spikes[0].width = 15;
    spike_state.spikes[0].height = 12;
    spike_state.spikes[0].upside_down = false;

    graphics_render(&spike_state);

    // Outer triangle border
    assert(graphics_get_pixel(107, 100)
           == COLOR_SPIKE_BORDER);
    assert(graphics_get_pixel(100, 111)
           == COLOR_SPIKE_BORDER);
    assert(graphics_get_pixel(114, 111)
           == COLOR_SPIKE_BORDER);

    // Inner triangle
    assert(graphics_get_pixel(107, 105)
           == COLOR_SPIKE);

    // Outside triangle
    assert(graphics_get_pixel(100, 100) == expected_background(100, 100, 0));

    printf("Test 11 passed: Normal spike with border\n");


    // ============================================================
    // Test 12: Upside-down spike with border
    // ============================================================
    GameState upside_down_state = {0};
    upside_down_state.status = GAME_RUNNING;

    upside_down_state.spike_count = 1;
    upside_down_state.spikes[0].x = 100;
    upside_down_state.spikes[0].y = 100;
    upside_down_state.spikes[0].width = 15;
    upside_down_state.spikes[0].height = 12;
    upside_down_state.spikes[0].upside_down = true;

    graphics_render(&upside_down_state);

    // Outer triangle border
    assert(graphics_get_pixel(100, 100)
           == COLOR_SPIKE_BORDER);
    assert(graphics_get_pixel(114, 100)
           == COLOR_SPIKE_BORDER);
    assert(graphics_get_pixel(107, 111)
           == COLOR_SPIKE_BORDER);

    // Inner triangle
    assert(graphics_get_pixel(107, 106)
           == COLOR_SPIKE);

    // Outside triangle
    assert(graphics_get_pixel(100, 111) == expected_background(100, 111, 0));

    printf("Test 12 passed: Upside-down spike with border\n");


    // ============================================================
    // Test 13: Block rendering
    // ============================================================
    GameState block_state = {0};
    block_state.status = GAME_RUNNING;

    block_state.block_count = 1;
    block_state.blocks[0].x = 100;
    block_state.blocks[0].y = 100;
    block_state.blocks[0].width = 20;
    block_state.blocks[0].height = 20;

    graphics_render(&block_state);

    // Outer border
    assert(graphics_get_pixel(100, 100) == COLOR_BLOCK_BORDER);
    assert(graphics_get_pixel(119, 119) == COLOR_BLOCK_BORDER);
    assert(graphics_get_pixel(101, 110) == COLOR_BLOCK_BORDER);

    // Inner border
    assert(graphics_get_pixel(102, 110) == COLOR_BLOCK_INNER_BORDER);
    assert(graphics_get_pixel(117, 110) == COLOR_BLOCK_INNER_BORDER);

    // Interior
    assert(graphics_get_pixel(103, 110) == COLOR_BLOCK);
    assert(graphics_get_pixel(110, 110) == COLOR_BLOCK);

    // Decorative pattern
    assert(graphics_get_pixel(104, 104) == COLOR_BLOCK_DETAIL);
    assert(graphics_get_pixel(108, 108) == COLOR_BLOCK_DETAIL);

    // Outside block
    assert(graphics_get_pixel(99, 100) == expected_background(99, 100, 0));
    assert(graphics_get_pixel(120, 100) == expected_background(120, 100, 0));

    printf("Test 13 passed: Block rendering\n");


    // ============================================================
    // Test 14: Camera scrolling with spikes
    // ============================================================
    GameState camera_state = {0};
    camera_state.status = GAME_RUNNING;

    camera_state.camera_x = 50;
    camera_state.spike_count = 1;
    camera_state.spikes[0].x = 150;
    camera_state.spikes[0].y = 100;
    camera_state.spikes[0].width = 7;
    camera_state.spikes[0].height = 4;
    camera_state.spikes[0].upside_down = false;

    graphics_render(&camera_state);

    // World x = 150, camera x = 50 -> screen x = 100
    assert(graphics_get_pixel(103, 100)
           == COLOR_SPIKE_BORDER);

    // Original world position should be empty
    assert(graphics_get_pixel(153, 100) == expected_background(153, 100, camera_state.camera_x));

    printf("Test 14 passed: Camera scrolling with spikes\n");


    // ============================================================
    // Test 15: Completely off-screen spike
    // ============================================================
    GameState offscreen_state = {0};
    offscreen_state.status = GAME_RUNNING;

    offscreen_state.spike_count = 1;
    offscreen_state.spikes[0].x = 400;
    offscreen_state.spikes[0].y = 100;
    offscreen_state.spikes[0].width = 20;
    offscreen_state.spikes[0].height = 20;

    graphics_render(&offscreen_state);

    assert(graphics_get_pixel(319, 100) == expected_background(319, 100, 0));

    printf("Test 15 passed: Off-screen spike\n");


    // ============================================================
    // Test 16: Camera scrolling with blocks
    // ============================================================
    GameState camera_block_state = {0};
    camera_block_state.status = GAME_RUNNING;

    camera_block_state.camera_x = 80;
    camera_block_state.block_count = 1;
    camera_block_state.blocks[0].x = 150;
    camera_block_state.blocks[0].y = 100;
    camera_block_state.blocks[0].width = 20;
    camera_block_state.blocks[0].height = 20;

    graphics_render(&camera_block_state);

    // Outer border after camera translation
    assert(graphics_get_pixel(70, 100) == COLOR_BLOCK_BORDER);
    assert(graphics_get_pixel(89, 119) == COLOR_BLOCK_BORDER);

    // Inner border
    assert(graphics_get_pixel(72, 110) == COLOR_BLOCK_INNER_BORDER);

    // Interior
    assert(graphics_get_pixel(80, 110) == COLOR_BLOCK);

    // Decorative pattern follows the block
    assert(graphics_get_pixel(74, 104) == COLOR_BLOCK_DETAIL);

    printf("Test 16 passed: Camera scrolling with blocks\n");


    // ============================================================
    // Test 17: Frame clearing
    // ============================================================
    GameState first_frame = {0};
    GameState second_frame = {0};

    first_frame.status = GAME_RUNNING;
    second_frame.status = GAME_RUNNING;

    first_frame.player.x = PLAYER_SCREEN_X;
    first_frame.player.y = 100;
    first_frame.player.width = 20;
    first_frame.player.height = 20;

    graphics_render(&first_frame);

    // Player exists in first frame
    assert(graphics_get_pixel(PLAYER_SCREEN_X, 100)
           == COLOR_PLAYER_BORDER);
    assert(graphics_get_pixel(PLAYER_SCREEN_X + 10, 110)
           == COLOR_PLAYER);

    // Render second frame without a player
    graphics_render(&second_frame);

    // Old player pixels should now be background
    assert(graphics_get_pixel(PLAYER_SCREEN_X, 100) == expected_background(PLAYER_SCREEN_X, 100, 0));
    assert(graphics_get_pixel(PLAYER_SCREEN_X + 10, 110) == expected_background(PLAYER_SCREEN_X + 10, 110, 0));

    // Ground should still exist
    assert(graphics_get_pixel(PLAYER_SCREEN_X, GROUND_Y)
           == COLOR_GROUND_LINE);

    printf("Test 17 passed: Frame clearing\n");


    // ============================================================
    // Test 18: Camera follows player in world coordinates
    // ============================================================
    GameState follow_state = {0};
    follow_state.status = GAME_RUNNING;

    follow_state.player.x = PLAYER_SCREEN_X;
    follow_state.player.y = 100;
    follow_state.player.width = 20;
    follow_state.player.height = 20;
    follow_state.camera_x = 0;

    graphics_render(&follow_state);

    // Verify initial player position
    assert(graphics_get_pixel(PLAYER_SCREEN_X, 100)
           == COLOR_PLAYER_BORDER);
    assert(graphics_get_pixel(PLAYER_SCREEN_X + 10, 110)
           == COLOR_PLAYER);

    // Move the player forward in world coordinates
    follow_state.player.x += 100;

    // Camera follows the player
    follow_state.camera_x =
        follow_state.player.x - PLAYER_SCREEN_X;

    graphics_render(&follow_state);

    // Player should remain at the same screen position
    assert(graphics_get_pixel(PLAYER_SCREEN_X, 100)
           == COLOR_PLAYER_BORDER);
    assert(graphics_get_pixel(PLAYER_SCREEN_X + 10, 110)
           == COLOR_PLAYER);

    // Player should not appear at its world position
    assert(graphics_get_pixel(PLAYER_SCREEN_X + 100, 100) == expected_background(PLAYER_SCREEN_X + 100, 100, follow_state.camera_x));

    printf("Test 18 passed: Camera follows player\n");


// Test 19: Character rendering
graphics_clear(0x00);

graphics_draw_char(10, 10, 'A', 0xFF, 1);

// First row: 01110
assert(graphics_get_pixel(10, 10) == 0x00);
assert(graphics_get_pixel(11, 10) == 0xFF);
assert(graphics_get_pixel(12, 10) == 0xFF);
assert(graphics_get_pixel(13, 10) == 0xFF);
assert(graphics_get_pixel(14, 10) == 0x00);

// Fourth row: 11111
for (int x = 10; x < 15; x++) {
    assert(graphics_get_pixel(x, 13) == 0xFF);
}

printf("Test 19 passed: Character rendering\n");


// Test 20: Character scaling
graphics_clear(0x00);

graphics_draw_char(10, 10, 'A', 0xFF, 2);

// First active font pixel becomes a 2x2 rectangle
assert(graphics_get_pixel(12, 10) == 0xFF);
assert(graphics_get_pixel(13, 10) == 0xFF);
assert(graphics_get_pixel(12, 11) == 0xFF);
assert(graphics_get_pixel(13, 11) == 0xFF);

// First inactive font pixel remains empty
assert(graphics_get_pixel(10, 10) == 0x00);
assert(graphics_get_pixel(11, 11) == 0x00);

// Outside character boundaries
assert(graphics_get_pixel(20, 10) == 0x00);
assert(graphics_get_pixel(12, 24) == 0x00);

printf("Test 20 passed: Character scaling\n");


// Test 21: String rendering and spacing
graphics_clear(0x00);

graphics_draw_text(10, 10, "AA", 0xFF, 1);

// First character
assert(graphics_get_pixel(11, 10) == 0xFF);

// Second character starts at x = 16
assert(graphics_get_pixel(17, 10) == 0xFF);

// Spacing column between characters
for (int y = 10; y < 17; y++) {
    assert(graphics_get_pixel(15, y) == 0x00);
}

printf("Test 21 passed: Text spacing\n");


// Test 22: Text width calculation
assert(graphics_text_width("A", 1) == 5);
assert(graphics_text_width("AB", 1) == 11);
assert(graphics_text_width("ABC", 1) == 17);
assert(graphics_text_width("ABC", 2) == 34);
assert(graphics_text_width("A B", 1) == 17);
assert(graphics_text_width("", 1) == 0);
assert(graphics_text_width("ABC", 0) == 0);

printf("Test 22 passed: Text width\n");


// Test 23: Centered text
graphics_clear(0x00);

graphics_draw_centered_text(10, "AA", 0xFF, 2);

// Text width = 22
// Starting x = (320 - 22) / 2 = 149
int text_start = (VGA_WIDTH - 22) / 2;

assert(graphics_get_pixel(text_start + 2, 10) == 0xFF);
assert(graphics_get_pixel(text_start - 1, 10) == 0x00);

printf("Test 23 passed: Centered text\n");


// Test 24: Character clipping
graphics_clear(0x00);

// Partially outside left and top boundaries
graphics_draw_char(-2, -1, 'A', 0xFF, 1);

// Fourth glyph row appears at screen y = 2
assert(graphics_get_pixel(0, 2) == 0xFF);
assert(graphics_get_pixel(1, 2) == 0xFF);
assert(graphics_get_pixel(2, 2) == 0xFF);
assert(graphics_get_pixel(3, 2) == 0x00);

// Partially outside right and bottom boundaries
graphics_draw_char(
    VGA_WIDTH - 2,
    VGA_HEIGHT - 2,
    'A',
    0xFF,
    1
);

assert(
    graphics_get_pixel(VGA_WIDTH - 1, VGA_HEIGHT - 2)
    == 0xFF
);

printf("Test 24 passed: Text clipping\n");


// Test 25: Lowercase conversion
graphics_clear(0x00);

graphics_draw_char(10, 10, 'A', 0xFF, 1);
graphics_draw_char(20, 10, 'a', 0xFF, 1);

for (int y = 0; y < 7; y++) {
    for (int x = 0; x < 5; x++) {
        assert(
            graphics_get_pixel(10 + x, 10 + y) ==
            graphics_get_pixel(20 + x, 10 + y)
        );
    }
}

printf("Test 25 passed: Lowercase conversion\n");


// Test 26: Transparent text background
graphics_clear(0x49);

graphics_draw_char(10, 10, 'A', 0xFF, 1);

// Inactive font pixel preserves background
assert(graphics_get_pixel(10, 10) == 0x49);

// Active font pixel changes color
assert(graphics_get_pixel(11, 10) == 0xFF);

// Space must preserve background
graphics_draw_char(20, 20, ' ', 0xFF, 1);

for (int y = 20; y < 27; y++) {
    for (int x = 20; x < 25; x++) {
        assert(graphics_get_pixel(x, y) == 0x49);
    }
}

printf("Test 26 passed: Transparent text\n");


// Test 27: Invalid text parameters
graphics_clear(0x00);

graphics_draw_char(10, 10, 'A', 0xFF, 0);
graphics_draw_char(10, 10, 'A', 0xFF, -1);

graphics_draw_text(10, 10, "", 0xFF, 1);
graphics_draw_text(10, 10, 0, 0xFF, 1);

assert(graphics_text_width(0, 1) == 0);

for (int y = 0; y < VGA_HEIGHT; y++) {
    for (int x = 0; x < VGA_WIDTH; x++) {
        assert(graphics_get_pixel(x, y) == 0x00);
    }
}

printf("Test 27 passed: Invalid text parameters\n");


// Test 28: Main menu rendering
GameState menu_state = {0};
menu_state.status = GAME_MENU;

graphics_render(&menu_state);

// Start button border and background
assert(graphics_get_pixel(45, 91) == COLOR_TEXT_GREEN);
assert(graphics_get_pixel(47, 93) == COLOR_UI_BUTTON);

// Decorative player
assert(graphics_get_pixel(25, GROUND_Y - PLAYER_HEIGHT)
       == COLOR_PLAYER_BORDER);

assert(graphics_get_pixel(
    25 + PLAYER_BORDER_WIDTH,
    GROUND_Y - PLAYER_HEIGHT + PLAYER_BORDER_WIDTH
) == COLOR_PLAYER_INNER_BORDER);

// Ground
assert(graphics_get_pixel(100, GROUND_Y)
       == COLOR_GROUND_LINE);

// Check title text
int menu_title_pixels = 0;

for (int y = 20; y < 48; y++) {
    for (int x = 0; x < VGA_WIDTH; x++) {
        if (graphics_get_pixel(x, y) == COLOR_TEXT_CYAN) {
            menu_title_pixels++;
        }
    }
}

assert(menu_title_pixels > 0);

printf("Test 28 passed: Main menu rendering\n");

// Level selection rendering
GameState selection_state = {0};

selection_state.status = GAME_MENU;

// Check all available levels
for (int index = 0; index < level_get_count(); index++) {

    selection_state.selected_level_index = index;

    graphics_render(&selection_state);

    int yellow_pixels = 0;

    for (int y = 65; y < 79; y++) {
        for (int x = 0; x < VGA_WIDTH; x++) {

            if (graphics_get_pixel(x, y) ==
                COLOR_TEXT_YELLOW) {

                yellow_pixels++;
            }
        }
    }

    assert(yellow_pixels > 0);
}

// Check both unavailable levels
for (int invalid = 6; invalid <= 7; invalid++) {
selection_state.selected_level_index = invalid;

graphics_render(&selection_state);

int unavailable_pixels = 0;

for (int y = 65; y < 72; y++) {
    for (int x = 0; x < VGA_WIDTH; x++) {

        if (graphics_get_pixel(x, y) ==
            COLOR_TEXT_RED) {

            unavailable_pixels++;
        }
    }
}

assert(unavailable_pixels > 0);

}

printf("Tests 45 and 46 passed: Level selection rendering\n");


// Test 29: Running state rendering
GameState running_state = {0};
running_state.status = GAME_RUNNING;

running_state.player.x = PLAYER_SCREEN_X;
running_state.player.y = PLAYER_START_Y;
running_state.player.width = PLAYER_WIDTH;
running_state.player.height = PLAYER_HEIGHT;

graphics_render(&running_state);

assert(graphics_get_pixel(PLAYER_SCREEN_X, PLAYER_START_Y)
       == COLOR_PLAYER_BORDER);

assert(graphics_get_pixel(UI_PANEL_X, UI_PANEL_Y) == expected_background(UI_PANEL_X, UI_PANEL_Y, 0));

assert(graphics_get_pixel(45, 91) == expected_background(45, 91, 0));

printf("Test 29 passed: Running state rendering\n");


// Test 30: Pause screen rendering
running_state.status = GAME_PAUSED;

graphics_render(&running_state);

assert(graphics_get_pixel(UI_PANEL_X, UI_PANEL_Y)
       == COLOR_TEXT_YELLOW);

assert(graphics_get_pixel(
    UI_PANEL_X + UI_BORDER_WIDTH,
    UI_PANEL_Y + UI_BORDER_WIDTH
) == COLOR_UI_PANEL);

// Gameplay remains visible
assert(graphics_get_pixel(PLAYER_SCREEN_X, PLAYER_START_Y)
       == COLOR_PLAYER_BORDER);

int pause_title_pixels = 0;

for (int y = 70; y < 91; y++) {
    for (int x = 30; x < 290; x++) {
        if (graphics_get_pixel(x, y) == COLOR_TEXT_YELLOW) {
            pause_title_pixels++;
        }
    }
}

assert(pause_title_pixels > 0);

printf("Test 30 passed: Pause screen rendering\n");


// Test 31: Game over screen rendering
running_state.status = GAME_OVER;

graphics_render(&running_state);

assert(graphics_get_pixel(UI_PANEL_X, UI_PANEL_Y)
       == COLOR_TEXT_RED);

assert(graphics_get_pixel(
    UI_PANEL_X + UI_BORDER_WIDTH,
    UI_PANEL_Y + UI_BORDER_WIDTH
) == COLOR_UI_PANEL);

int game_over_title_pixels = 0;

for (int y = 70; y < 91; y++) {
    for (int x = 30; x < 290; x++) {
        if (graphics_get_pixel(x, y) == COLOR_TEXT_RED) {
            game_over_title_pixels++;
        }
    }
}

assert(game_over_title_pixels > 0);

printf("Test 31 passed: Game over screen rendering\n");


// Test 32: Victory screen rendering
running_state.status = GAME_WON;

graphics_render(&running_state);

assert(graphics_get_pixel(UI_PANEL_X, UI_PANEL_Y)
       == COLOR_TEXT_GREEN);

assert(graphics_get_pixel(
    UI_PANEL_X + UI_BORDER_WIDTH,
    UI_PANEL_Y + UI_BORDER_WIDTH
) == COLOR_UI_PANEL);

int victory_title_pixels = 0;

for (int y = 70; y < 91; y++) {
    for (int x = 30; x < 290; x++) {
        if (graphics_get_pixel(x, y) == COLOR_TEXT_GREEN) {
            victory_title_pixels++;
        }
    }
}

assert(victory_title_pixels > 0);

printf("Test 32 passed: Victory screen rendering\n");


// Test 33: Overlay disappears when resuming
running_state.status = GAME_PAUSED;

graphics_render(&running_state);

assert(graphics_get_pixel(UI_PANEL_X, UI_PANEL_Y)
       == COLOR_TEXT_YELLOW);

running_state.status = GAME_RUNNING;

graphics_render(&running_state);

assert(graphics_get_pixel(UI_PANEL_X, UI_PANEL_Y) == expected_background(UI_PANEL_X, UI_PANEL_Y, 0));

assert(graphics_get_pixel(
    UI_PANEL_X + UI_BORDER_WIDTH,
    UI_PANEL_Y + UI_BORDER_WIDTH
) == expected_background(
    UI_PANEL_X + UI_BORDER_WIDTH,
    UI_PANEL_Y + UI_BORDER_WIDTH
, 0));

assert(graphics_get_pixel(PLAYER_SCREEN_X, PLAYER_START_Y)
       == COLOR_PLAYER_BORDER);

printf("Test 33 passed: Overlay removal\n");


// Test 34: Rendering does not modify game state
running_state.status = GAME_PAUSED;
running_state.player.x = 150;
running_state.camera_x = 100;

graphics_render(&running_state);

assert(running_state.status == GAME_PAUSED);
assert(running_state.player.x == 150);
assert(running_state.camera_x == 100);
assert(running_state.player.y == PLAYER_START_Y);

printf("Test 34 passed: Game state preservation\n");


// Test 35: Invalid game status
GameState invalid_state = {0};
invalid_state.status = (GameStatus)99;

graphics_render(&invalid_state);

for (int y = 0; y < VGA_HEIGHT; y++) {
    for (int x = 0; x < VGA_WIDTH; x++) {
        assert(graphics_get_pixel(x, y) == COLOR_BACKGROUND);
    }
}

printf("Test 35 passed: Invalid game status\n");


// Test 36: Null game state
graphics_clear(0xFF);

graphics_render(0);

for (int y = 0; y < VGA_HEIGHT; y++) {
    for (int x = 0; x < VGA_WIDTH; x++) {
        assert(graphics_get_pixel(x, y) == 0xFF);
    }
}

printf("Test 36 passed: Null game state\n");


// Test 37: Empty progress bar
graphics_clear(0x00);

graphics_draw_progress(0);

assert(graphics_get_pixel(
    PROGRESS_BAR_X,
    PROGRESS_BAR_Y
) == COLOR_PROGRESS_BORDER);

assert(graphics_get_pixel(
    PROGRESS_BAR_X + PROGRESS_BAR_BORDER,
    PROGRESS_BAR_Y + PROGRESS_BAR_BORDER
) == COLOR_PROGRESS_BACKGROUND);

printf("Test 37 passed: Empty progress bar\n");


// Test 38: Half-filled progress bar
graphics_clear(0x00);

graphics_draw_progress(50);

int progress_inner_x =
    PROGRESS_BAR_X + PROGRESS_BAR_BORDER;

int progress_inner_y =
    PROGRESS_BAR_Y + PROGRESS_BAR_BORDER;

int progress_inner_width =
    PROGRESS_BAR_WIDTH - 2 * PROGRESS_BAR_BORDER;

int half_width = progress_inner_width / 2;

assert(graphics_get_pixel(
    progress_inner_x,
    progress_inner_y
) == COLOR_PROGRESS_FILL);

assert(graphics_get_pixel(
    progress_inner_x + half_width - 1,
    progress_inner_y
) == COLOR_PROGRESS_FILL);

assert(graphics_get_pixel(
    progress_inner_x + half_width,
    progress_inner_y
) == COLOR_PROGRESS_BACKGROUND);

printf("Test 38 passed: Half-filled progress bar\n");


// Test 39: Full progress bar
graphics_clear(0x00);

graphics_draw_progress(100);

for (int x = 0; x < progress_inner_width; x++) {
    assert(graphics_get_pixel(
        progress_inner_x + x,
        progress_inner_y
    ) == COLOR_PROGRESS_FILL);
}

// Right border remains intact
assert(graphics_get_pixel(
    PROGRESS_BAR_X + PROGRESS_BAR_WIDTH - 1,
    progress_inner_y
) == COLOR_PROGRESS_BORDER);

printf("Test 39 passed: Full progress bar\n");


// Test 40: Negative percentage
graphics_clear(0x00);

graphics_draw_progress(-20);

for (int x = 0; x < progress_inner_width; x++) {
    assert(graphics_get_pixel(
        progress_inner_x + x,
        progress_inner_y
    ) == COLOR_PROGRESS_BACKGROUND);
}

printf("Test 40 passed: Negative percentage\n");


// Test 41: Percentage above 100
graphics_clear(0x00);

graphics_draw_progress(150);

for (int x = 0; x < progress_inner_width; x++) {
    assert(graphics_get_pixel(
        progress_inner_x + x,
        progress_inner_y
    ) == COLOR_PROGRESS_FILL);
}

printf("Test 41 passed: Percentage above 100\n");


// Test 42: Percentage text rendering
graphics_clear(0x00);

graphics_draw_progress(42);

int percentage_text_x =
    PROGRESS_BAR_X + PROGRESS_BAR_WIDTH + 8;

int percentage_text_y = PROGRESS_BAR_Y + 1;

// Compare with directly rendered text
graphics_draw_text(
    percentage_text_x,
    percentage_text_y + 30,
    "42%",
    COLOR_TEXT_WHITE,
    1
);

for (int y = 0; y < 7; y++) {
    for (int x = 0; x < 17; x++) {
        assert(graphics_get_pixel(
            percentage_text_x + x,
            percentage_text_y + y
        ) == graphics_get_pixel(
            percentage_text_x + x,
            percentage_text_y + y + 30
        ));
    }
}

printf("Test 42 passed: Percentage text rendering\n");


// Test 43: Three-digit percentage text
graphics_clear(0x00);

graphics_draw_progress(100);

graphics_draw_text(
    percentage_text_x,
    percentage_text_y + 30,
    "100%",
    COLOR_TEXT_WHITE,
    1
);

for (int y = 0; y < 7; y++) {
    for (int x = 0; x < 23; x++) {
        assert(graphics_get_pixel(
            percentage_text_x + x,
            percentage_text_y + y
        ) == graphics_get_pixel(
            percentage_text_x + x,
            percentage_text_y + y + 30
        ));
    }
}

printf("Test 43 passed: Three-digit percentage text\n");


// Test 44: Single-digit percentage text
graphics_clear(0x00);

graphics_draw_progress(5);

graphics_draw_text(
    percentage_text_x,
    percentage_text_y + 30,
    "5%",
    COLOR_TEXT_WHITE,
    1
);

for (int y = 0; y < 7; y++) {
    for (int x = 0; x < 23; x++) {
        assert(graphics_get_pixel(
            percentage_text_x + x,
            percentage_text_y + y
        ) == graphics_get_pixel(
            percentage_text_x + x,
            percentage_text_y + y + 30
        ));
    }
}

printf("Test 44 passed: Single-digit percentage text\n");

GameState clipped_block_state = {0};

clipped_block_state.status = GAME_RUNNING;
clipped_block_state.camera_x = 110;
clipped_block_state.block_count = 1;

clipped_block_state.blocks[0] = (Block) {
    .x = 100,
    .y = 100,
    .width = 20,
    .height = 20
};

graphics_render(&clipped_block_state);

// Visible interior
assert(graphics_get_pixel(0, 110) == COLOR_BLOCK);

// Visible inner border
assert(graphics_get_pixel(7, 110) == COLOR_BLOCK_INNER_BORDER);

// Visible outer border
assert(graphics_get_pixel(9, 110) == COLOR_BLOCK_BORDER);

// Outside the block
assert(graphics_get_pixel(10, 110) == expected_background(10, 110, clipped_block_state.camera_x));

printf("Test 47 passed: Partially off-screen block\n");

GameState small_block_state = {0};

small_block_state.status = GAME_RUNNING;
small_block_state.block_count = 1;

small_block_state.blocks[0] = (Block) {
    .x = 100,
    .y = 100,
    .width = 3,
    .height = 3
};

graphics_render(&small_block_state);

// Small blocks should still render safely
for (int y = 100; y < 103; y++) {
    for (int x = 100; x < 103; x++) {

        assert(graphics_get_pixel(x, y) ==
               COLOR_BLOCK_BORDER);
    }
}

// Verify no pixels outside the block were modified
assert(graphics_get_pixel(99, 100) == expected_background(99, 100, 0));
assert(graphics_get_pixel(103, 100) == expected_background(103, 100, 0));
assert(graphics_get_pixel(100, 103) == expected_background(100, 103, 0));

printf("Test 48 passed: Small block dimensions\n");



// Test 49: Player inner border and interior
graphics_render(&player_state);
for (int d = 2; d < 18; d++) {
    assert(graphics_get_pixel(PLAYER_SCREEN_X + d, 102) == COLOR_PLAYER_INNER_BORDER);
    assert(graphics_get_pixel(PLAYER_SCREEN_X + d, 117) == COLOR_PLAYER_INNER_BORDER);
    assert(graphics_get_pixel(PLAYER_SCREEN_X + 2, 100 + d) == COLOR_PLAYER_INNER_BORDER);
    assert(graphics_get_pixel(PLAYER_SCREEN_X + 17, 100 + d) == COLOR_PLAYER_INNER_BORDER);
}
assert(graphics_get_pixel(PLAYER_SCREEN_X + 3, 103) == COLOR_PLAYER);
assert(graphics_get_pixel(PLAYER_SCREEN_X + 16, 116) == COLOR_PLAYER);
printf("Test 49 passed: Player inner border\n");

// Test 50: Player eyes and mouth
for (int dy = 5; dy < 9; dy++) {
    for (int dx = 0; dx < 3; dx++) {
        uint8_t expected = COLOR_PLAYER_FACE;
        assert(graphics_get_pixel(PLAYER_SCREEN_X + 5 + dx, 100 + dy) == expected);
        assert(graphics_get_pixel(PLAYER_SCREEN_X + 12 + dx, 100 + dy) == expected);
    }
}
for (int dy = 13; dy < 15; dy++) {
    for (int dx = 5; dx < 15; dx++) {
        assert(graphics_get_pixel(PLAYER_SCREEN_X + dx, 100 + dy) == COLOR_PLAYER_FACE);
    }
}
assert(graphics_get_pixel(PLAYER_SCREEN_X + 10, 106) == COLOR_PLAYER);
assert(graphics_get_pixel(PLAYER_SCREEN_X + 10, 112) == COLOR_PLAYER);
assert(graphics_get_pixel(PLAYER_SCREEN_X + 10, 115) == COLOR_PLAYER);
printf("Test 50 passed: Player eyes and mouth\n");

// Test 51: Partially off-screen player
GameState clipped_player_state = player_state;
clipped_player_state.camera_x = PLAYER_SCREEN_X + 10;
graphics_render(&clipped_player_state);
assert(graphics_get_pixel(0, 110) == COLOR_PLAYER);
assert(graphics_get_pixel(2, 106) == COLOR_PLAYER_FACE);
assert(graphics_get_pixel(3, 105) == COLOR_PLAYER_FACE);
assert(graphics_get_pixel(7, 110) == COLOR_PLAYER_INNER_BORDER);
assert(graphics_get_pixel(9, 110) == COLOR_PLAYER_BORDER);
assert(graphics_get_pixel(10, 110) == expected_background(10, 110, clipped_player_state.camera_x));
printf("Test 51 passed: Partially off-screen player\n");

// Test 52: Small player dimensions without facial details
GameState small_player_state = player_state;
small_player_state.player.width = 10;
small_player_state.player.height = 10;
graphics_render(&small_player_state);
for (int dy = 0; dy < 10; dy++) {
    for (int dx = 0; dx < 10; dx++) {
        uint8_t expected;
        if (dx < 2 || dx >= 8 || dy < 2 || dy >= 8) {
            expected = COLOR_PLAYER_BORDER;
        } else if (dx == 2 || dx == 7 || dy == 2 || dy == 7) {
            expected = COLOR_PLAYER_INNER_BORDER;
        } else {
            expected = COLOR_PLAYER;
        }
        assert(graphics_get_pixel(PLAYER_SCREEN_X + dx, 100 + dy) == expected);
    }
}
assert(graphics_get_pixel(PLAYER_SCREEN_X + 10, 100) == expected_background(PLAYER_SCREEN_X + 10, 100, 0));
assert(graphics_get_pixel(PLAYER_SCREEN_X, 110) == expected_background(PLAYER_SCREEN_X, 110, 0));
small_player_state.player.width = 3;
small_player_state.player.height = 3;
graphics_render(&small_player_state);
for (int dy = 0; dy < 3; dy++) {
    for (int dx = 0; dx < 3; dx++) {
        assert(graphics_get_pixel(PLAYER_SCREEN_X + dx, 100 + dy) == COLOR_PLAYER_BORDER);
    }
}
assert(graphics_get_pixel(PLAYER_SCREEN_X + 3, 100) == expected_background(PLAYER_SCREEN_X + 3, 100, 0));
printf("Test 52 passed: Small player dimensions\n");

// Test 53: Stationary background grid
GameState grid_state = {0};
grid_state.status = GAME_RUNNING;
graphics_render(&grid_state);
assert(graphics_get_pixel(32, 15) == COLOR_BACKGROUND_GRID);
assert(graphics_get_pixel(33, 15) == COLOR_BACKGROUND);
assert(graphics_get_pixel(15, 32) == COLOR_BACKGROUND_GRID);
assert(graphics_get_pixel(15, 33) == COLOR_BACKGROUND);
printf("Test 53 passed: Background grid\n");

// Test 54: Parallax displacement and wrapping
int grid_cameras[] = {4, 8, 124, 128, 132, -4};
for (unsigned int i = 0; i < sizeof(grid_cameras)/sizeof(grid_cameras[0]); i++) {
    grid_state.camera_x = grid_cameras[i];
    graphics_render(&grid_state);
    for (int y = 0; y < GROUND_Y; y++) {
        for (int x = 0; x < VGA_WIDTH; x++) {
            assert(graphics_get_pixel(x, y) == expected_background(x, y, grid_state.camera_x));
        }
    }
}
printf("Test 54 passed: Parallax scrolling and wrapping\n");

// Test 55: Foreground objects cover the grid
GameState layered_state = player_state;
layered_state.player.x = 32;
layered_state.player.y = 96;
graphics_render(&layered_state);
assert(graphics_get_pixel(32, 96) == COLOR_PLAYER_BORDER);
assert(graphics_get_pixel(32, 110) == COLOR_PLAYER_BORDER);
assert(graphics_get_pixel(32, GROUND_Y) == COLOR_GROUND_LINE);
assert(graphics_get_pixel(32, GROUND_Y + GROUND_LINE_HEIGHT) == COLOR_GROUND_TILE_SEAM);
printf("Test 55 passed: Background layering\n");

// Test 56: Stationary staggered ground tiles
GameState tile_state = {0};
tile_state.status = GAME_RUNNING;
graphics_render(&tile_state);
assert(graphics_get_pixel(32, GROUND_Y + 5) == COLOR_GROUND_TILE_SEAM);
assert(graphics_get_pixel(33, GROUND_Y + 5) == COLOR_GROUND_TILE_SEAM);
assert(graphics_get_pixel(34, GROUND_Y + 5) == COLOR_GROUND);
assert(graphics_get_pixel(16, GROUND_Y + 25) == COLOR_GROUND_TILE_SEAM);
assert(graphics_get_pixel(32, GROUND_Y + 25) == COLOR_GROUND);
assert(graphics_get_pixel(10, GROUND_Y + 20) == COLOR_GROUND_TILE_SEAM);
assert(graphics_get_pixel(10, GROUND_Y + 4) == COLOR_GROUND_TILE_HIGHLIGHT);
printf("Test 56 passed: Staggered ground tiles\n");

// Test 57: Full-speed scrolling, wrapping and negative camera
int tile_cameras[] = {0, 4, 31, 32, 36, -4};
for (unsigned int i = 0; i < sizeof(tile_cameras)/sizeof(tile_cameras[0]); i++) {
    tile_state.camera_x = tile_cameras[i];
    graphics_render(&tile_state);
    for (int x = 0; x < VGA_WIDTH; x++) {
        int phase = ((x + tile_state.camera_x) % 32 + 32) % 32;
        int lower_phase = (phase + 16) % 32;
        assert(graphics_get_pixel(x, GROUND_Y + 5) ==
               (phase < 2 ? COLOR_GROUND_TILE_SEAM : COLOR_GROUND));
        assert(graphics_get_pixel(x, GROUND_Y + 25) ==
               (lower_phase < 2 ? COLOR_GROUND_TILE_SEAM : COLOR_GROUND));
    }
}
printf("Test 57 passed: Ground scrolling and wrapping\n");

// Test 58: Ground highlight stays fixed and menu tiles are stationary
for (int x = 0; x < VGA_WIDTH; x++) {
    assert(graphics_get_pixel(x, GROUND_Y) == COLOR_GROUND_LINE);
    assert(graphics_get_pixel(x, GROUND_Y + 1) == COLOR_GROUND_LINE);
}
tile_state.status = GAME_MENU;
tile_state.camera_x = 13;
graphics_render(&tile_state);
assert(graphics_get_pixel(32, GROUND_Y + 5) == COLOR_GROUND_TILE_SEAM);
assert(graphics_get_pixel(34, GROUND_Y + 5) == COLOR_GROUND);
printf("Test 58 passed: Fixed ground highlight and menu tiles\n");

// Test 59: All six palettes render their expected colours
// Columns: background, grid, ground, seam, highlight, ground line,
// spike, spike border, block, block border, inner border, detail.
const uint8_t palettes[6][12] = {
    {COLOR_BACKGROUND, COLOR_BACKGROUND_GRID, COLOR_GROUND,
     COLOR_GROUND_TILE_SEAM, COLOR_GROUND_TILE_HIGHLIGHT, COLOR_GROUND_LINE,
     COLOR_SPIKE, COLOR_SPIKE_BORDER, COLOR_BLOCK, COLOR_BLOCK_BORDER,
     COLOR_BLOCK_INNER_BORDER, COLOR_BLOCK_DETAIL},
    {0x04,0x08,0x29,0x04,0x4D,0x1D,0x5E,0xBF,0x2D,0x5D,0x08,0x4D},
    {0x24,0x48,0x68,0x24,0xB0,0xFD,0xFC,0xFF,0xB0,0xD9,0x48,0xD8},
    {0x40,0x64,0x88,0x40,0xAC,0xF0,0xF4,0xFD,0xA8,0xF5,0x64,0xCC},
    {0x40,0x61,0x64,0x40,0xA5,0xE5,0xE1,0xED,0x81,0xE5,0x41,0xA5},
    {0x01,0x21,0x22,0x00,0x46,0xFF,0xFF,0xB7,0x42,0xB7,0x01,0x6B}
};
GameState theme_state = {0};
theme_state.status = GAME_RUNNING;
theme_state.player = player_state.player;
theme_state.spike_count = 1;
theme_state.spikes[0] = (Spike){.x=100,.y=100,.width=15,.height=12};
theme_state.block_count = 1;
theme_state.blocks[0] = (Block){.x=150,.y=100,.width=20,.height=20};
for (int i = 0; i < 6; i++) {
    theme_state.active_level_index = i;
    graphics_render(&theme_state);
    const uint8_t *p = palettes[i];
    assert(graphics_get_pixel(33,15) == p[0]);
    assert(graphics_get_pixel(32,15) == p[1]);
    assert(graphics_get_pixel(34,GROUND_Y+5) == p[2]);
    assert(graphics_get_pixel(32,GROUND_Y+5) == p[3]);
    assert(graphics_get_pixel(10,GROUND_Y+4) == p[4]);
    assert(graphics_get_pixel(10,GROUND_Y) == p[5]);
    assert(graphics_get_pixel(107,105) == p[6]);
    assert(graphics_get_pixel(107,100) == p[7]);
    assert(graphics_get_pixel(160,110) == p[8]);
    assert(graphics_get_pixel(150,100) == p[9]);
    assert(graphics_get_pixel(152,110) == p[10]);
    assert(graphics_get_pixel(154,104) == p[11]);
    assert(graphics_get_pixel(PLAYER_SCREEN_X+10,110) == COLOR_PLAYER);
}
printf("Test 59 passed: Six level palettes\n");

// Test 60: Active level, not selected level, determines gameplay colours
 theme_state.active_level_index = 1;
 theme_state.selected_level_index = 2;
 graphics_render(&theme_state);
 assert(graphics_get_pixel(33,15) == palettes[1][0]);
 theme_state.status = GAME_PAUSED;
 graphics_render(&theme_state);
 assert(graphics_get_pixel(33,15) == palettes[1][0]);
 printf("Test 60 passed: Active level theme and pause\n");

// Test 61: Invalid indices fall back to blue; menu remains blue
 theme_state.status = GAME_RUNNING;
 for (int i = -1; i <= 6; i += 7) {
     theme_state.active_level_index = i;
     graphics_render(&theme_state);
     assert(graphics_get_pixel(33,15) == COLOR_BACKGROUND);
 }
 theme_state.status = GAME_MENU;
 theme_state.active_level_index = 4;
 theme_state.selected_level_index = 1;
 graphics_render(&theme_state);
 assert(graphics_get_pixel(33,15) == COLOR_BACKGROUND);
 printf("Test 61 passed: Theme fallback and menu\n");

// Test 62: Finish marker geometry and checkerboard
GameState finish_state = {0};
finish_state.status = GAME_RUNNING;
const Level *finish_level = level_get(0);
assert(finish_level != NULL);
finish_state.camera_x = finish_level->finish_x - 240;
graphics_render(&finish_state);
assert(graphics_get_pixel(240, 2) == COLOR_GROUND_LINE);
assert(graphics_get_pixel(240, GROUND_Y - 1) == COLOR_TEXT_WHITE);
assert(graphics_get_pixel(242, GROUND_Y - 70) == COLOR_TEXT_WHITE);
assert(graphics_get_pixel(250, GROUND_Y - 70) == 0x00);
assert(graphics_get_pixel(242, GROUND_Y - 62) == 0x00);
printf("Test 62 passed: Finish marker geometry\n");

// Test 63: Full-speed scrolling and clipping
finish_state.camera_x += 4;
graphics_render(&finish_state);
assert(graphics_get_pixel(236, GROUND_Y - 1) == COLOR_TEXT_WHITE);
finish_state.camera_x = finish_level->finish_x + 10;
graphics_render(&finish_state);
assert(graphics_get_pixel(0, GROUND_Y - 70) == 0x00);
finish_state.camera_x = finish_level->finish_x - VGA_WIDTH - 40;
graphics_render(&finish_state);
uint8_t expected_bg = graphics_get_pixel(319, GROUND_Y - 1);
finish_state.active_level_index = -1;
graphics_render(&finish_state);
assert(graphics_get_pixel(319, GROUND_Y - 1) == expected_bg);
printf("Test 63 passed: Finish scrolling and clipping\n");

// Test 64: Active level determines finish position and accent
finish_state.active_level_index = 1;
finish_state.selected_level_index = 0;
finish_level = level_get(1);
assert(finish_level != NULL);
finish_state.camera_x = finish_level->finish_x - 240;
graphics_render(&finish_state);
assert(graphics_get_pixel(240, 2) == palettes[1][5]);
finish_state.active_level_index = -1;
graphics_render(&finish_state);
assert(graphics_get_pixel(240, GROUND_Y - 1) != COLOR_TEXT_WHITE);
finish_state.status = GAME_MENU;
finish_state.active_level_index = 1;
graphics_render(&finish_state);
assert(graphics_get_pixel(240, 2) != COLOR_GROUND_LINE);
printf("Test 64 passed: Active finish and invalid level\n");

// Test 65: Attempt label matches the font renderer, including multiple digits.
GameState attempt_state = {0};
attempt_state.status = GAME_RUNNING;
attempt_state.attempt_count = 123;
attempt_state.attempt_ticks = 0;
graphics_render(&attempt_state);
int attempt_width = graphics_text_width("ATTEMPT 123", 2);
int attempt_x = (VGA_WIDTH - attempt_width) / 2;
uint8_t attempt_pixels[320 * 14];
for (int dy = 0; dy < 14; dy++) {
    for (int dx = 0; dx < attempt_width; dx++) {
        attempt_pixels[dy * 320 + dx] = graphics_get_pixel(attempt_x + dx, ATTEMPT_TEXT_Y + dy);
    }
}
attempt_state.attempt_count = 0;
graphics_render(&attempt_state);
graphics_draw_centered_text(ATTEMPT_TEXT_Y, "ATTEMPT 123", COLOR_TEXT_WHITE, 2);
for (int dy = 0; dy < 14; dy++) {
    for (int dx = 0; dx < attempt_width; dx++) {
        assert(attempt_pixels[dy * 320 + dx] == graphics_get_pixel(attempt_x + dx, ATTEMPT_TEXT_Y + dy));
    }
}
printf("Test 65 passed: Attempt label and multiple digits\n");

// Test 66: Full brightness, midpoint fade and disappearance.
attempt_state.attempt_count = 123;
attempt_state.attempt_ticks = GAME_TICK_HZ;
graphics_render(&attempt_state);
// First glyph A: top row starts at glyph column 1.
assert(graphics_get_pixel(attempt_x + 2, ATTEMPT_TEXT_Y) == COLOR_TEXT_WHITE);
attempt_state.attempt_ticks = GAME_TICK_HZ + GAME_TICK_HZ / 2;
graphics_render(&attempt_state);
assert(graphics_get_pixel(attempt_x + 2, ATTEMPT_TEXT_Y) == 0x6E);
attempt_state.attempt_ticks = 2 * GAME_TICK_HZ;
graphics_render(&attempt_state);
uint8_t expired_pixel = graphics_get_pixel(attempt_x + 2, ATTEMPT_TEXT_Y);
attempt_state.attempt_count = 0;
graphics_render(&attempt_state);
assert(graphics_get_pixel(attempt_x + 2, ATTEMPT_TEXT_Y) == expired_pixel);
printf("Test 66 passed: Attempt fade and expiration\n");

// Test 67: Attempt text does not appear on paused screens or in the menu.
for (int mode = 0; mode < 2; mode++) {
    attempt_state.status = mode == 0 ? GAME_PAUSED : GAME_MENU;
    attempt_state.attempt_count = 0;
    graphics_render(&attempt_state);
    for (int dy = 0; dy < 14; dy++) {
        for (int dx = 0; dx < attempt_width; dx++) {
            attempt_pixels[dy * 320 + dx] = graphics_get_pixel(attempt_x + dx, ATTEMPT_TEXT_Y + dy);
        }
    }
    attempt_state.attempt_count = 123;
    attempt_state.attempt_ticks = 0;
    graphics_render(&attempt_state);
    for (int dy = 0; dy < 14; dy++) {
        for (int dx = 0; dx < attempt_width; dx++) {
            assert(attempt_pixels[dy * 320 + dx] == graphics_get_pixel(attempt_x + dx, ATTEMPT_TEXT_Y + dy));
        }
    }
}
printf("Test 67 passed: Attempt hidden outside gameplay\n");
// Test 68: A quarter turn rotates the entire sprite clockwise.
GameState rotation_state = {0};
rotation_state.status = GAME_RUNNING;
rotation_state.active_level_index = -1;
rotation_state.player.x = 50;
rotation_state.player.y = 100;
rotation_state.player.width = PLAYER_WIDTH;
rotation_state.player.height = PLAYER_HEIGHT;
uint8_t upright[PLAYER_HEIGHT][PLAYER_WIDTH];
graphics_render(&rotation_state);
for (int y = 0; y < PLAYER_HEIGHT; y++) {
    for (int x = 0; x < PLAYER_WIDTH; x++) {
        upright[y][x] = graphics_get_pixel(50 + x, 100 + y);
    }
}
rotation_state.player.rotation_step = PLAYER_ROTATION_QUARTER;
graphics_render(&rotation_state);
for (int y = 0; y < PLAYER_HEIGHT; y++) {
    for (int x = 0; x < PLAYER_WIDTH; x++) {
        assert(graphics_get_pixel(50 + x, 100 + y) == upright[PLAYER_HEIGHT - 1 - x][y]);
    }
}
printf("Test 68 passed: Clockwise quarter turn\n");

// Test 69: A 45-degree rotation extends outside the original square.
rotation_state.player.rotation_step = PLAYER_ROTATION_STEPS / 8;
graphics_render(&rotation_state);
assert(graphics_get_pixel(59, 97) == COLOR_PLAYER_BORDER);
assert(graphics_get_pixel(50, 100) == expected_background(50, 100, 0));
assert(graphics_get_pixel(59, 109) == COLOR_PLAYER);
printf("Test 69 passed: Diagonal rotation and transparent corners\n");

// Test 70: Rotated sprites clip at the screen boundary.
rotation_state.player.x = -10;
graphics_render(&rotation_state);
assert(graphics_get_pixel(0, 109) == COLOR_PLAYER);
assert(graphics_get_pixel(319, 109) == expected_background(319, 109, 0));
printf("Test 70 passed: Rotated sprite clipping\n");
// Test 71: Half turn flips both axes, including the face.
rotation_state.player.x = 50;
rotation_state.player.rotation_step = PLAYER_ROTATION_HALF;
graphics_render(&rotation_state);
for (int y = 0; y < PLAYER_HEIGHT; y++) {
    for (int x = 0; x < PLAYER_WIDTH; x++) {
        assert(graphics_get_pixel(50 + x, 100 + y) ==
               upright[PLAYER_HEIGHT - 1 - y][PLAYER_WIDTH - 1 - x]);
    }
}
printf("Test 71 passed: Half turn\n");
// Test 72: Finish markers for the three new levels.
for (int i = 3; i < 6; i++) {
    GameState new_finish = {0};
    new_finish.status = GAME_RUNNING;
    new_finish.active_level_index = i;
    const Level *new_level = level_get(i);
    assert(new_level != NULL);
    new_finish.camera_x = new_level->finish_x - 240;
    graphics_render(&new_finish);
    assert(graphics_get_pixel(240, 2) == palettes[i][5]);
    assert(graphics_get_pixel(240, GROUND_Y - 1) == COLOR_TEXT_WHITE);
}
printf("Test 72 passed: New level finish markers\n");
printf("\nAll 72 graphics tests passed!\n");

return 0;


}
