#pragma once

#include "doom.h"

#define MOVE_FORWARD (25 / 32.0f)
#define MOVE_SIDE    (24 / 32.0f)
#define TURN_STEP    DEG2RAD(3.5f)
#define FRICTION     0.90625f

typedef struct {
    float x, y, momx, momy;
    float dir;
    ticcmd_t cmd;
} player_t;

extern player_t player;

void P_PlayerTick();