#ifndef GAME_CONTROLLER_H
#define GAME_CONTROLLER_H

#include "game.h"
#include "level.h"

void game_update_controls(GameState *state, const Level *level);
void game_update(GameState *state, const Level *level, bool jump);

#endif