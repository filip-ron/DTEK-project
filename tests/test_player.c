#include <assert.h>
#include <stdio.h>
#include "player.h"

int main(void) {

    Player player;

    // Test 1: Initialization
    player_init(&player, PLAYER_START_X, PLAYER_START_Y);

    assert(player.x == PLAYER_START_X);
    assert(player.y == PLAYER_START_Y);
    assert(player.width == PLAYER_WIDTH);
    assert(player.height == PLAYER_HEIGHT);
    assert(player.velocity_y == 0);
    assert(player.grounded);

    // Test 2: Airborne initialization
    player_init(&player, 50, 100);
    assert(!player.grounded);

    // Test 3: Horizontal movement
    player_init(&player, PLAYER_START_X, PLAYER_START_Y);
    player_update(&player, false);

    assert(player.x == PLAYER_START_X + SCROLL_SPEED);

    // Test 4: Jump
    player_init(&player, PLAYER_START_X, PLAYER_START_Y);
    player_update(&player, true);

    assert(player.velocity_y == JUMP_VELOCITY + GRAVITY);
    assert(player.y < PLAYER_START_Y);
    assert(!player.grounded);

    // Test 5: No mid-air jumping
    player_init(&player, 50, 100);
    player.velocity_y = -3;

    player_update(&player, true);

    assert(player.velocity_y == -3 + GRAVITY);

    // Test 6: Gravity
    player_init(&player, 50, 100);
    player_update(&player, false);

    assert(player.velocity_y == GRAVITY);
    assert(player.y == 100 + GRAVITY);

    // Test 7: Maximum falling speed
    player_init(&player, 50, 100);
    player.velocity_y = MAX_FALL_SPEED;

    player_update(&player, false);

    assert(player.velocity_y == MAX_FALL_SPEED);

    // Test 8: Vertical movement
    player_init(&player, 50, 100);
    player.velocity_y = 3;

    player_update(&player, false);

    assert(player.y == 100 + 3 + GRAVITY);

    printf("All 8 player tests passed!\n");

    return 0;
}