/*
 * game_controller.h
 * Author: Edward Åsbrinks
 *
 * Public interface for game initialization,
 * control handling and gameplay updates.
 */

#ifndef GAME_CONTROLLER_H
#define GAME_CONTROLLER_H

#include "game.h"
#include "level.h"

bool game_init(GameState *state);

void game_update_controls(GameState *state);

void game_update(GameState *state, bool jump);

#endif