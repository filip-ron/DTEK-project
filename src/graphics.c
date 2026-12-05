/*
 * graphics.c
 * Author: Filip Rönström
 *
 * Implements VGA graphics using double buffering and RGB332
 * color encoding. Handles drawing primitives, text rendering,
 * level themes, player animation and the graphical user interface.
 */

#include "graphics.h"
#include "config.h"
#include "font.h"
#include "level.h"
#include <stdlib.h>

// Defines the RGB332 color palatte used to render a specific level
typedef struct {
    uint8_t background;
    uint8_t background_grid;

    uint8_t ground;
    uint8_t ground_tile_seam;
    uint8_t ground_tile_highlight;
    uint8_t ground_line;

    uint8_t spike;
    uint8_t spike_border;

    uint8_t block;
    uint8_t block_border;
    uint8_t block_inner_border;
    uint8_t block_detail;
} LevelTheme;

static const LevelTheme level_themes[] = {
    
    // Level 1 - Blue
    {
    .background = COLOR_BACKGROUND,
    .background_grid = COLOR_BACKGROUND_GRID,

    .ground = COLOR_GROUND,
    .ground_tile_seam = COLOR_GROUND_TILE_SEAM,
    .ground_tile_highlight = COLOR_GROUND_TILE_HIGHLIGHT,
    .ground_line = COLOR_GROUND_LINE,

    .spike = COLOR_SPIKE,
    .spike_border = COLOR_SPIKE_BORDER,

    .block = COLOR_BLOCK,
    .block_border = COLOR_BLOCK_BORDER,
    .block_inner_border = COLOR_BLOCK_INNER_BORDER,
    .block_detail = COLOR_BLOCK_DETAIL

    }, 

    // Level 2 — Green
    {
    .background = 0x04,
    .background_grid = 0x08,

    .ground = 0x29,
    .ground_tile_seam = 0x04,
    .ground_tile_highlight = 0x4D,
    .ground_line = 0x1D,

    .spike = 0x5E,
    .spike_border = 0xBF,

    .block = 0x2D,
    .block_border = 0x5D,
    .block_inner_border = 0x08,
    .block_detail = 0x4D
    },

    // Level 3 — Yellow
    {
    .background = 0x24,
    .background_grid = 0x48,

    .ground = 0x68,
    .ground_tile_seam = 0x24,
    .ground_tile_highlight = 0xB0,
    .ground_line = 0xFD,

    .spike = 0xFC,
    .spike_border = 0xFF,

    .block = 0xB0,
    .block_border = 0xD9,
    .block_inner_border = 0x48,
    .block_detail = 0xD8
    },

    // Level 4 — Orange
    {
    .background = 0x40,
    .background_grid = 0x64,

    .ground = 0x88,
    .ground_tile_seam = 0x40,
    .ground_tile_highlight = 0xAC,
    .ground_line = 0xF0,

    .spike = 0xF4,
    .spike_border = 0xFD,

    .block = 0xA8,
    .block_border = 0xF5,
    .block_inner_border = 0x64,
    .block_detail = 0xCC
    },

    // Level 5 — Red
    {
    .background = 0x40,
    .background_grid = 0x61,

    .ground = 0x64,
    .ground_tile_seam = 0x40,
    .ground_tile_highlight = 0xA5,
    .ground_line = 0xE5,

    .spike = 0xE1,
    .spike_border = 0xED,

    .block = 0x81,
    .block_border = 0xE5,
    .block_inner_border = 0x41,
    .block_detail = 0xA5
    },

    // Level 6 — Dark purple and white
    {
    .background = 0x01,
    .background_grid = 0x21,

    .ground = 0x22,
    .ground_tile_seam = 0x00,
    .ground_tile_highlight = 0x46,
    .ground_line = 0xFF,

    .spike = 0xFF,
    .spike_border = 0xB7,

    .block = 0x42,
    .block_border = 0xB7,
    .block_inner_border = 0x01,
    .block_detail = 0x6B
    }
};

// Fall back to the default blue theme if the index is invalid
static const LevelTheme *graphics_get_theme(int level_index) {
    
    int theme_count = sizeof(level_themes) / sizeof(level_themes[0]);

    if (level_index < 0 || level_index >= theme_count) {
        return &level_themes[0];
    }

    return &level_themes[level_index];
}

/*
 * Precomputed values of sin(2*π*i/48), scaled by 1024.
 * Each entry represents a rotation step of 7.5 degrees.
 * Fixed-point arithmetic avoids runtime floating-point
 * trigonometric calculations.
 */
static const int rotation_sin[PLAYER_ROTATION_STEPS] = {
       0,  134,  265,  392,  512,  623,
     724,  812,  887,  946,  989, 1015,
    1024, 1015,  989,  946,  887,  812,
     724,  623,  512,  392,  265,  134,
       0, -134, -265, -392, -512, -623,
    -724, -812, -887, -946, -989,-1015,
   -1024,-1015, -989, -946, -887, -812,
    -724, -623, -512, -392, -265, -134
};

// Two 320x240 framebuffers, using one byte per pixel (RGB332).
#define FRAME_A_ADDRESS 0x08000000
#define FRAME_B_ADDRESS 0x08012C00

// Memory-mapped VGA DMA controller and register indices.
#define VGA_DMA_ADDRESS 0x04000100

#define VGA_BUFFER_REG 0
#define VGA_BACKBUFFER_REG 1
#define VGA_RESOLUTION_REG 2
#define VGA_STATUS_REG 3

static volatile uint8_t *draw_buffer;
static volatile uint32_t *vga_control = (volatile uint32_t *) VGA_DMA_ADDRESS;




void graphics_draw_pixel(int x, int y, uint8_t color) {
    if (x < 0 || x >= VGA_WIDTH || y < 0 || y >= VGA_HEIGHT) {
        return;
    }

    draw_buffer[y * VGA_WIDTH + x] = color;
}

void graphics_clear(uint8_t color) {
    for(int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        draw_buffer[i] = color;
    }
}

void graphics_draw_rect(int x, int y, int width, int height, uint8_t color) {
    if(width <= 0 || height <= 0) { 
        return;
    }

    // Calculate rectangle boundaries
    int x_start = x;
    int y_start = y;
    int x_end = x + width;
    int y_end = y + height;

    // Clip to screen boundaries
    if(x_start < 0) x_start = 0;
    if(y_start < 0) y_start = 0;
    if(x_end > VGA_WIDTH) x_end = VGA_WIDTH;
    if(y_end > VGA_HEIGHT) y_end = VGA_HEIGHT;

    // Rectangle is completely outside the screen
    if((x_start >= x_end) ||(y_start >= y_end)) {
        return;
    }

    // Write directly into framebuffer after clipping
    // Avoiding repeated bounds checks for individual pixels
    for( int py = y_start; py < y_end; py++) {
        int row_offset = py * VGA_WIDTH;

        for(int px = x_start; px < x_end; px++) {
            draw_buffer[row_offset + px] = color;
        }
    }
}

static void graphics_draw_horizontal_line(int x, int y, int width, uint8_t color) {
    if( width <= 0 || y < 0 || y >= VGA_HEIGHT) {
        return;
    }

    int x_start = x;
    int x_end = x + width;

    if(x_start < 0) x_start = 0;
    if(x_end > VGA_WIDTH) x_end = VGA_WIDTH;
    if(x_start >= x_end) return;

    int row_offset = y * VGA_WIDTH;

    for(int px = x_start; px < x_end; px++) {
        draw_buffer[row_offset + px] = color;
    }
}
/*
 * Draws an isosceles triangle using horizontal scanlines.
 * Each row increases in width linearly from the tip to the base.
 * Reversing the row progression produces an upside-down triangle.
 */
void graphics_draw_triangle(int x, int y, int width, int height, uint8_t color, bool upside_down) {
    if(width <= 0 || height <= 0) {
        return;
    }

    if (height == 1) {
        graphics_draw_rect(x, y, width, 1, color);
        return;
    }

    // Determine the distance from the tip based on orientation.
    for(int dy = 0; dy < height; dy++){
        int distance_from_tip = upside_down
            ? height - 1 - dy
            : dy;

        // Interpolate the row width and center it horizontally.
        int rowWidth = 1 +  (((width - 1) * distance_from_tip) / (height - 1));
        int offsetX = (width - rowWidth) / 2;

       graphics_draw_horizontal_line(x + offsetX, y + dy, rowWidth, color);
    }
}

static void  graphics_draw_level_selection(const GameState *state) {
    int index = state->selected_level_index;

    if (index < 0 || index >= level_get_count()) {
        
        graphics_draw_centered_text(65, "UNAVAILABLE LEVEL", COLOR_TEXT_RED, 1);

        return;
    }

    char text[] = "LEVEL 1";

    text[6] = '1' + index;

    graphics_draw_centered_text(65, text, COLOR_TEXT_YELLOW, 2);

}

static const uint8_t *graphics_get_glyph(char character) {

// Convert lowercase letter into uppercase
if (character >= 'a' && character <= 'z') {
    character = character - 'a' + 'A';
}

// Letters
if (character >= 'A' && character <= 'Z') {
    return font_letters[character - 'A'];
}

// Digits
if ( character >= '0' && character <= '9') {
    return font_digits[character - '0'];
}

// Special characters
switch (character) {
    case ' ': return font_space;
    case '-': return font_dash;
    case ':': return font_colon;
    case '%': return font_percent;
    case '!': return font_exclamation;
    case '/': return font_slash;
    case '?': return font_question;

    default: return font_question;
}

}

/*
 * Renders a character from its 5x7 bitmap representation.
 * Each set bit is drawn as a scale-by-scale rectangle,
 * allowing text to be enlarged without floating-point operations.
 */
void graphics_draw_char(int x, int y, char character, uint8_t color, int scale) {
    
    if (scale <= 0) {
        return;
    }

    const uint8_t *glyph = graphics_get_glyph(character);

    for (int row = 0; row < FONT_HEIGHT; row++) {
        for (int col = 0; col < FONT_WIDTH; col++) {

            // Read the current row from the most significant glyph bit.
            uint8_t mask = 1u << (FONT_WIDTH - 1 - col);

            if (glyph[row] & mask) {
                graphics_draw_rect(x + col * scale,  y + row * scale, scale, scale, color);

            }
        }
    }
}

void graphics_draw_text(int x, int y, const char *text, uint8_t color, int scale) {
    if (text == 0 || scale <= 0) {
        return;
    }

    while (*text != '\0') {
        graphics_draw_char(x, y, *text, color, scale
        );

        x += (FONT_WIDTH + FONT_SPACEING) * scale;

        text++;
    }
}

int graphics_text_width(const char *text, int scale) {
   
    if (text == 0 || scale <= 0) {
        return 0;
    }

    int length = 0;

    while (*text != '\0') {
        length++;
        text++;
    }

    if (length == 0) {
        return 0;
    }

    // Include spacing between characters, but not after the last one.
    return (length * FONT_WIDTH + (length - 1) * FONT_SPACEING) * scale;
}


void graphics_draw_centered_text(int y, const char *text, uint8_t color, int scale) {
    int width = graphics_text_width(text, scale);

    int x = (VGA_WIDTH - width) / 2;

    graphics_draw_text(x, y, text, color, scale);
}

void graphics_draw_progress(int percentage) {

    // Clamp percentage between 0 and 100
    if (percentage < 0) {
        percentage = 0;
    }

    if (percentage > 100) {
        percentage = 100;
    }

    int inner_width =
        PROGRESS_BAR_WIDTH - 2 * PROGRESS_BAR_BORDER;

    int inner_height =
        PROGRESS_BAR_HEIGHT - 2 * PROGRESS_BAR_BORDER;

    int fill_width = (inner_width * percentage) / 100;

    // Outer border
    graphics_draw_rect(PROGRESS_BAR_X, PROGRESS_BAR_Y, PROGRESS_BAR_WIDTH, PROGRESS_BAR_HEIGHT, COLOR_PROGRESS_BORDER);

    // Empty progress bar
    graphics_draw_rect(PROGRESS_BAR_X + PROGRESS_BAR_BORDER, PROGRESS_BAR_Y + PROGRESS_BAR_BORDER, inner_width, inner_height, COLOR_PROGRESS_BACKGROUND);

    // Filled portion
    graphics_draw_rect(PROGRESS_BAR_X + PROGRESS_BAR_BORDER, PROGRESS_BAR_Y + PROGRESS_BAR_BORDER, fill_width, inner_height, COLOR_PROGRESS_FILL);

    // Convert the percentage to text without using sprintf,
    // since the application is built without the standard C library.
    char text[5];
    int index = 0;

    if (percentage == 100) {
        text[index++] = '1';
        text[index++] = '0';
        text[index++] = '0';
    } else {
        if ( percentage >= 10) {
            text[index++] = '0' + percentage / 10;
        } 
        text[index++] = '0' + percentage % 10;
    }

    text[index++] = '%';
    text[index] = '\0';

    // Draw percentage next to the bar
    graphics_draw_text(PROGRESS_BAR_X + PROGRESS_BAR_WIDTH + 8, PROGRESS_BAR_Y + 1,text, COLOR_TEXT_WHITE,1);
}

/*
 * Initializes double buffering by assigning one framebuffer
 * to the display controller and the other to the renderer.
 */
void graphics_init(void) {

    // Set framebuffer A as the initial displayed buffer
    vga_control[VGA_BACKBUFFER_REG] = FRAME_A_ADDRESS;
    vga_control[VGA_BUFFER_REG] = 0;

    // Wait until the controller has completed the swap
    while(vga_control[VGA_STATUS_REG] & 1) {}

    // Use framebuffer B for drawing the next frame
    vga_control[VGA_BACKBUFFER_REG] = FRAME_B_ADDRESS;
    draw_buffer = (volatile uint8_t *) FRAME_B_ADDRESS;

}

/*
 * Requests a framebuffer swap and waits for completion.
 * The previously displayed buffer becomes the new drawing buffer.
 * This prevents drawing directly into the displayed frame.
 */
void graphics_swap_buffers(void) {
#ifndef GRAPHICS_TEST    
    vga_control[VGA_BUFFER_REG] = 0;

    while(vga_control[VGA_STATUS_REG] & 1) {}

    draw_buffer = (volatile uint8_t *) vga_control[VGA_BACKBUFFER_REG];
#endif
}

static void graphics_draw_block(int x, int y, int width, int height, const LevelTheme *theme) {
    if (width <= 0 || height <= 0) {
        return;
    }

    int border = BLOCK_BORDER_WIDTH;
    int inset = border + BLOCK_INNER_BORDER_WIDTH;

    // Outer border
    graphics_draw_rect(x, y, width, height, theme->block_border);

    // Inner border
    graphics_draw_rect(x + border, y + border, width - 2 * border, height - 2 * border, theme->block_inner_border);

    // Block interior
    graphics_draw_rect(x + inset, y + inset, width - 2 * inset, height - 2 * inset, theme->block);

    // Generate a repeating diagonal pattern using local pixel
    // coordinates, without storing a separate block texture.
    for (int dy = inset + 1; dy < height - inset - 1; dy++) {

        for (int dx = inset + 1; dx < width - inset - 1; dx++) {
            if ((dx + dy) % BLOCK_DETAIL_SPACING == 0) {
                graphics_draw_pixel(x + dx, y + dy, theme->block_detail);
            }
        }
    }
}

static void graphics_draw_player(int x, int y, int width, int height) {

    if (width <= 0 || height <= 0) {
        return;
    } 

    int border = PLAYER_BORDER_WIDTH;
    int inset = border + PLAYER_INNER_BORDER_WIDTH;

    // Outer border
    graphics_draw_rect(x, y, width, height, COLOR_PLAYER_BORDER);

    // Inner border
    graphics_draw_rect(x + border, y + border, width - 2 * border, height - 2 * border, COLOR_PLAYER_INNER_BORDER);

    // Player Interior
    graphics_draw_rect(x + inset, y + inset, width - 2 * inset, height - 2 * inset, COLOR_PLAYER);

    // Only draw facial details if the player is large enough
    if (width < 16 || height < 16) {
        return;
    }

    int eye_width = width / 6;
    int eye_height = height / 5;
    int eye_y = y + height / 4;

    int left_eye_x = x + width / 4;
    int right_eye_x = x + width - width / 4 - eye_width;

    // Left eye
    graphics_draw_rect(left_eye_x, eye_y, eye_width, eye_height, COLOR_PLAYER_FACE);

    // Right eye
    graphics_draw_rect(right_eye_x, eye_y, eye_width, eye_height, COLOR_PLAYER_FACE);

    // Mouth
    graphics_draw_rect(x + width / 4, y + height * 13 / 20, width - 2 * (width / 4), height / 10, COLOR_PLAYER_FACE);
}


/*
 * Returns the color of a pixel in the unrotated player sprite.
 * Used by the rotation renderer to sample the original sprite
 * without allocating a separate sprite buffer.
 */
static uint8_t graphics_player_pixel(int x, int y, int width, int height) {

    int border = PLAYER_BORDER_WIDTH;
    int inset = border + PLAYER_INNER_BORDER_WIDTH;

    // Outer border
    if (x < border || x >= width - border || y < border || y >= height - border) {

        return COLOR_PLAYER_BORDER;
    }

    // Inner border
    if (x < inset || x >= width - inset || y < inset || y >= height - inset) {

        return COLOR_PLAYER_INNER_BORDER;
    }

    // Small players have no facial features
    if (width < 16 || height < 16) {
        return COLOR_PLAYER;
    }

    int eye_width = width / 6;
    int eye_height = height / 5;
    int eye_y = height / 4;

    int left_eye_x = width / 4;
    int right_eye_x = width - width / 4 - eye_width;
    
    // Eyes
    if (y >= eye_y && y < eye_y + eye_height) {

        if((x >= left_eye_x && x < left_eye_x + eye_width) || (x >= right_eye_x && x < right_eye_x + eye_width)) {
            
            return COLOR_PLAYER_FACE;
        }
    }

    // Mouth
    int mouth_x = width / 4;
    int mouth_y = height * 13 / 20;
    int mouth_width = width - 2 * mouth_x;
    int mouth_height = height / 10;

    if (x >= mouth_x && x < mouth_x + mouth_width && y >= mouth_y && y < mouth_y + mouth_height) {
        
        return COLOR_PLAYER_FACE;
    }

    // Main player color
    return COLOR_PLAYER;
}


/*
 * Rotates the player sprite around its center using inverse
 * rotation and fixed-point arithmetic.
 *
 * Each destination pixel is mapped back to the original sprite.
 * This avoids gaps that could occur with forward pixel mapping.
 * Rotation affects only the visual appearance, not the hitbox.
 *
 * Special cases for 0 and 180 degrees avoid unnecessary
 * rotation calculations.
 */
static void graphics_draw_rotated_player(int x, int y, int width, int height, int rotation_step) {

    if (width <= 0 || height <= 0) {
        return;
    }

    // Normalize rotation
    rotation_step %= PLAYER_ROTATION_STEPS;

    if (rotation_step < 0) {
        rotation_step += PLAYER_ROTATION_STEPS;
    }

    // Fast path: upright player
    if (rotation_step == 0) {
        
        graphics_draw_player(x, y, width, height);
        return;
    }

    // Fast path: upside-down player
    if (rotation_step == PLAYER_ROTATION_HALF) {

        for (int dy = 0; dy < height; dy++) {

            for (int dx = 0; dx < width; dx++) {

                uint8_t color = graphics_player_pixel(width - 1 - dx, height - 1 - dy, width, height);

                graphics_draw_pixel(x + dx, y + dy, color);
            }
        }
        return;
    }

    // Retrieve sine and cosine
    // Cosine is obtained by shifting the sine table by 90 degrees.
    int sin_a = rotation_sin[rotation_step];

    int cos_a = rotation_sin[(rotation_step + PLAYER_ROTATION_QUARTER) % PLAYER_ROTATION_STEPS];

    // Doubled coordinates preserves half-pixel centers
    // accurately using integer arithmetic
    int center_x2 = 2 * x + width - 1;
    int center_y2 = 2 * y + height - 1;

    // Bounding area large enough for any rotation
    int radius = (width + height + 1) / 2;

    int center_x = x + width / 2;
    int center_y = y + height / 2;

    for (int dy = center_y - radius; dy < center_y + radius; dy++) {

        for (int dx = center_x - radius; dx < center_x + radius; dx++) {

            // Skip pixels outside the screen
            if (dx < 0 || dx >= VGA_WIDTH || dy < 0 || dy >= VGA_HEIGHT) {
                
                continue;
            }

            // Express the destination pixel relative to the player
            // center, using doubled coordinates for half-pixel precision
            int rel_x2 = 2 * dx - center_x2;
            int rel_y2 = 2 * dy - center_y2;

            // Apply the inverse rotation matrix and translate the result
            // into the original sprite's local coordinate system.
            int source_x = rel_x2 * cos_a + rel_y2 * sin_a + width * PLAYER_ROTATION_SCALE;
            int source_y = -rel_x2 * sin_a + rel_y2 * cos_a + height * PLAYER_ROTATION_SCALE;

            // Rejects pixel outside original sprite
            if (source_x < 0 || source_x >= 2 * width * PLAYER_ROTATION_SCALE || source_y < 0 || source_y >= 2 * height * PLAYER_ROTATION_SCALE) {

                continue;
            }

            // Remove both the coordinate doubling and fixed-point scaling
            // to obtain the orginial spirte's integer pixel coordinates.
            int sx = source_x / (2 * PLAYER_ROTATION_SCALE);
            int sy = source_y / (2 * PLAYER_ROTATION_SCALE);

            uint8_t color = graphics_player_pixel(sx, sy, width, height);

            graphics_draw_pixel(dx, dy, color);
        }
    }
}

/*
 * Draws a repeating background grid that moves more slowly
 * than the camera, creating a parallax depth effect.
 */
static void graphics_draw_background(int camera_x, const LevelTheme *theme) {

    graphics_clear(theme->background);

    // Wrap the reduced camera offset within one grid interval.
    int offset = (camera_x / BACKGROUND_PARALLAX_DIVISOR) % BACKGROUND_GRID_SPACING;

    // Handle negative camera positions
    if (offset < 0) {
        offset += BACKGROUND_GRID_SPACING;
    }

    // Vertical grid lines
    for (int x = -offset; x < VGA_WIDTH; x += BACKGROUND_GRID_SPACING) {
        graphics_draw_rect(x, 0, 1, GROUND_Y, theme->background_grid);
    }

    // Horizontal grid lines
    for (int y = 0; y < GROUND_Y; y += BACKGROUND_GRID_SPACING) {
        graphics_draw_rect(0, y, VGA_WIDTH, 1, theme->background_grid);
    }
}

/*
 * Draws a repeating ground texture that scrolls with the camera.
 * Modulo arithmetic allows the tile pattern to repeat indefinitely.
 */
static void graphics_draw_ground(int camera_x, const LevelTheme *theme) {

    // Base ground surface
    graphics_draw_rect(0, GROUND_Y, VGA_WIDTH, GROUND_HEIGHT, theme->ground);

    int offset = camera_x % GROUND_TILE_WIDTH;

    // Handle negative camera positions
    if (offset < 0) {
        offset += GROUND_TILE_WIDTH;
    }

    int row = 0;

    for (int y = GROUND_Y; y < VGA_HEIGHT; y += GROUND_TILE_HEIGHT, row++) {

        // Shift every second row by half a tile (brick texture)
        int row_offset = (offset + (row % 2) * (GROUND_TILE_WIDTH / 2)) % GROUND_TILE_WIDTH;

        // Horizontal seam between tile rows
        if (row > 0) {
            graphics_draw_rect(0, y, VGA_WIDTH, GROUND_TILE_SEAM_WIDTH, theme->ground_tile_seam);
        }

        for (int x = -row_offset; x < VGA_WIDTH; x += GROUND_TILE_WIDTH) {
            
            // Vertical tile seem
            graphics_draw_rect(x, y, GROUND_TILE_SEAM_WIDTH, GROUND_TILE_HEIGHT, theme->ground_tile_seam);

            // Highlight along top of each tile
            graphics_draw_rect(x + GROUND_TILE_SEAM_WIDTH, y + 4, GROUND_TILE_WIDTH - GROUND_TILE_SEAM_WIDTH, 1, theme->ground_tile_highlight);
        } 
    }

    // Finally draw ground's top edge
    graphics_draw_rect(0, GROUND_Y, VGA_WIDTH, GROUND_LINE_HEIGHT, theme->ground_line);

}

// Renders the finish marker at the level's finish position
// using camera-relative screen coordinates.
static void graphics_draw_finish(const GameState *state, const LevelTheme *theme) {

    const Level *level = level_get(state->active_level_index);

    if (level == NULL) {
        return;
    }

    int screen_x = level->finish_x - state->camera_x;

    int flag_width = FINISH_FLAG_COLUMNS * FINISH_FLAG_CELL_SIZE;

    // Skip the marker if completely outside the screen
    if (screen_x + FINISH_POLE_WIDTH + flag_width <= 0 || screen_x >= VGA_WIDTH) {
        return;
    }

    int pole_y = GROUND_Y - FINISH_POLE_HEIGHT;

    // Dashed vertical finish line
    for (int y = 0; y < GROUND_Y; y += FINISH_DASH_SPACING) {

        graphics_draw_rect(screen_x, y, FINISH_POLE_WIDTH, FINISH_DASH_HEIGHT, theme->ground_line);
    }

    // Flagpole
    graphics_draw_rect(screen_x, pole_y, FINISH_POLE_WIDTH, FINISH_POLE_HEIGHT, COLOR_FINISH_WHITE);

    // Checkered flag
    for (int row = 0; row < FINISH_FLAG_ROWS; row++) {
        
        for (int col = 0; col < FINISH_FLAG_COLUMNS; col++) {

            uint8_t color = (row + col) % 2 == 0
                ? COLOR_FINISH_WHITE
                : COLOR_FINISH_BLACK;

            
                graphics_draw_rect(screen_x + FINISH_POLE_WIDTH + col * FINISH_FLAG_CELL_SIZE, pole_y + row * FINISH_FLAG_CELL_SIZE, FINISH_FLAG_CELL_SIZE, FINISH_FLAG_CELL_SIZE, color);
        }
    }

    // Finish label
    int text_width = graphics_text_width("FINISH", 1);

    graphics_draw_text(screen_x - text_width / 2, pole_y - 15, "FINISH", COLOR_FINISH_WHITE, 1);
}

/*
 * Linearly interpolates between two RGB332 colors.
 * Each color channel is blended independently using integer
 * arithmetic to preserve the packed RGB332 representation.
 */
static uint8_t graphics_blend_color(uint8_t foreground, uint8_t background, int remaining, int duration) {

    if (remaining <= 0) {
        return background;
    }

    if (remaining >= duration) {
        return foreground;
    }

    int inverse = duration - remaining;

    // Extract RGB332 color channels
    int fg_r = (foreground >> 5) & 0x07;
    int fg_g = (foreground >> 2) & 0x07;
    int fg_b = foreground & 0x03;

    int bg_r = (background >> 5) & 0x07;
    int bg_g = (background >> 2) & 0x07;
    int bg_b = background & 0x03;

    // Blend each color channel separately
    int r = ((fg_r * remaining + bg_r * inverse) / duration);
    int g = ((fg_g * remaining + bg_g * inverse) / duration);
    int b = ((fg_b * remaining + bg_b * inverse) / duration);

    // Reassemble RGB332
    return (uint8_t)((r << 5) | (g << 2) | b);
}

/*
 * Displays the current attempt number at the beginning
 * of an attempt, then gradually fades the text toward
 * the level's background color.
 */
static void graphics_draw_attempt(const GameState *state, const LevelTheme *theme) {

    // Only display during active gameplay
    if (state->status != GAME_RUNNING || state->attempt_count == 0 || state->attempt_ticks >= ATTEMPT_TOTAL_TICKS) {
        return;
    }

    uint8_t color = COLOR_TEXT_WHITE;

    // Fade towards the levels backgorund color
    if (state->attempt_ticks > ATTEMPT_VISIBLE_TICKS) {

        int remaining = ATTEMPT_TOTAL_TICKS - state->attempt_ticks;

        color = graphics_blend_color(COLOR_TEXT_WHITE, theme->background, remaining, ATTEMPT_FADE_TICKS);
    }

    // Format the attempt number manually to avoid standard
    // library dependencies.
    char text[19] = "ATTEMPT ";

    char digits[10];
    int digit_count = 0;

    unsigned int number = state->attempt_count;

    // Extract diigts in reverse order
    do {
        digits[digit_count++] = '0' + number % 10;
        number /= 10;
    } while (number > 0);
    
    
    // Copy digits in correct order
    int index = 8;

    while (digit_count > 0) {
        text[index++] = digits[--digit_count];
    }

    text[index] = '\0';

    graphics_draw_centered_text(ATTEMPT_TEXT_Y, text, color, ATTEMPT_TEXT_SCALE);
}

/*
 * Renders the gameplay scene using the active level's theme.
 * World coordinates are converted to screen coordinates by
 * subtracting the horizontal camera position.
 *
 * Off-screen obstacles are culled to reduce rendering work.
 */
static void graphics_render_gameplay(const GameState *state) {

    const LevelTheme *theme = graphics_get_theme(state->active_level_index);
    
    graphics_draw_background(state->camera_x, theme);

    graphics_draw_ground(state->camera_x, theme);

    graphics_draw_finish(state, theme);

    int player_screen_x = state->player.x - state->camera_x;

    graphics_draw_rotated_player(player_screen_x, state->player.y, state->player.width, state->player.height, state->player.rotation_step);


    for(int i = 0; i < state->spike_count; i++) {
        int screen_x = state->spikes[i].x - state->camera_x;  //Finds the relative position of each spike from its world position minus where the camera is

        if((screen_x + state->spikes[i].width) <= 0 || screen_x >= VGA_WIDTH) {
            continue;                  // Skip spikes outside the visible screen
        }

        // Draw the outer triangle to form the spike border.
        graphics_draw_triangle(
            screen_x, 
            state->spikes[i].y, 
            state->spikes[i].width, 
            state->spikes[i].height, 
            theme->spike_border, 
            state->spikes[i].upside_down
        ); 

        // Draw a smaller inner triangle to create the spike interior.
        graphics_draw_triangle(
            screen_x + SPIKE_BORDER_WIDTH,
            state->spikes[i].y + SPIKE_BORDER_WIDTH,
            state->spikes[i].width - (2 * SPIKE_BORDER_WIDTH),
            state->spikes[i].height - (2 * SPIKE_BORDER_WIDTH),
            theme->spike,
            state->spikes[i].upside_down
        );
    }

    for(int i = 0; i < state->block_count; i++) {
        int screen_x = state->blocks[i].x - state->camera_x;

        if((screen_x + state->blocks[i].width) <= 0 || screen_x >= VGA_WIDTH) {
            continue;
        }

        graphics_draw_block(
            screen_x,
            state->blocks[i].y,
            state->blocks[i].width,
            state->blocks[i].height,
            theme
        );
    }
    graphics_draw_attempt(state, theme);
}

// Draw rectangular UI panel with a colored border
    static void graphics_draw_panel(int x, int y, int width, int height, uint8_t border_color, uint8_t fill_color) {
       
        graphics_draw_rect(x, y, width, height, border_color);

        graphics_draw_rect(x + UI_BORDER_WIDTH, y + UI_BORDER_WIDTH, width - 2 * UI_BORDER_WIDTH, height - 2 * UI_BORDER_WIDTH, fill_color);
    }

    // Render main menu
    static void graphics_render_menu(const GameState *state) {

        const LevelTheme *theme = graphics_get_theme(0);

        graphics_draw_background(0, theme);

        graphics_draw_ground(0, theme);

        // Game title
        graphics_draw_centered_text(8, "GEOMETRY", COLOR_TEXT_CYAN, 3);

        graphics_draw_centered_text(32, "DASH", COLOR_TEXT_YELLOW, 3);

        // Level selection
        graphics_draw_level_selection(state);

        graphics_draw_centered_text(81, "SW0-2 - SELECT LEVEL",COLOR_TEXT_CYAN, 1);

        // Start button
        graphics_draw_panel(45, 91, 230, 30, COLOR_TEXT_GREEN, COLOR_UI_BUTTON);

        graphics_draw_centered_text(99, "FLICK SW6 TO START", COLOR_TEXT_WHITE, 2);

        graphics_draw_centered_text(132, "BTN1 - JUMP", COLOR_TEXT_WHITE, 1);

        graphics_draw_centered_text(145, "SW9 - PAUSE / RESUME",COLOR_TEXT_WHITE, 1);

        graphics_draw_centered_text(158, "SW8 - RESTART",COLOR_TEXT_WHITE, 1);

        graphics_draw_centered_text(171, "SW7 - MENU", COLOR_TEXT_WHITE, 1);

        // Decorative player
        graphics_draw_player(25, GROUND_Y - PLAYER_HEIGHT, PLAYER_WIDTH, PLAYER_HEIGHT);

        // Decorative spike
        graphics_draw_triangle(265, GROUND_Y - 25,25, 25,theme->spike, false);
    }

    // Reusable overlay
    static void graphics_render_overlay(const char *title, const char *instruction, uint8_t accent_color) {
        graphics_draw_panel(UI_PANEL_X, UI_PANEL_Y, UI_PANEL_WIDTH, UI_PANEL_HEIGHT, accent_color, COLOR_UI_PANEL);

        graphics_draw_centered_text(70, title, accent_color, 3);

        graphics_draw_centered_text(110, instruction, COLOR_TEXT_WHITE, 2);

        graphics_draw_centered_text(140, "FLICK SW7 FOR MENU", COLOR_TEXT_WHITE, 2);
    }

    static void graphics_render_pause(void) {
        graphics_render_overlay("PAUSED", "FLICK SW9 TO RESUME",COLOR_TEXT_YELLOW);
    }

    static void graphics_render_game_over(void) {
        graphics_render_overlay("GAME OVER", "FLICK SW8 TO RESTART", COLOR_TEXT_RED);
    }

    static void graphics_render_victory(void) {
        graphics_render_overlay("VICTORY", "FLICK SW8 TO REPLAY", COLOR_TEXT_GREEN);
    }

    /*
    * Selects the appropriate renderer based on the game state.
    * Pause, game-over and victory screens reuse the gameplay
    * scene with a state-specific overlay.
    */
    void graphics_render(const GameState *state) {

        if ( state == 0) {
            return;
        }

        switch (state->status) {
            
            case GAME_MENU:
                graphics_render_menu(state);
                break;
            
            case GAME_RUNNING:
                graphics_render_gameplay(state);
                break;

            case GAME_PAUSED:
                graphics_render_gameplay(state);
                graphics_render_pause();
                break;

            case GAME_OVER:
                graphics_render_gameplay(state);
                graphics_render_game_over();
                break;

            case GAME_WON:
                graphics_render_gameplay(state);
                graphics_render_victory();
                break;

            default:
                graphics_clear(COLOR_BACKGROUND);
                break;

        }
    }

    /*
 * Draws a complete frame into the back buffer,
 * without presenting it to the display.
 */
void graphics_draw_frame(const GameState *state)
{
    graphics_render(state);

    if (state->status != GAME_MENU) {
        const Level *level = level_get(state->active_level_index);

        int progress = level_get_progress(state, level);

        graphics_draw_progress(progress);
    }
}
