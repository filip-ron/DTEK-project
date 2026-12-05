/*
 * player.h
 * Author: Edward Åsbrink
 *
 * Public interface for player initialization and movement.
 */

#ifndef PLAYER_H
#define PLAYER_H

#include "game.h"

void player_init(Player *player, int x, int y);
void player_update(Player *player, bool jump);

#endif