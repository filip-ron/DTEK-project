/*
 * collision.h
 * Author: Edward Åsbrink
 *
 * Public interface for collision detection and resolution.
 */

#ifndef COLLISION_H
#define COLLISION_H

#include "game.h"

void collision_update(GameState *state, int previous_y);

#endif