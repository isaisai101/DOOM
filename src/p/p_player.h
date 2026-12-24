#pragma once

#include "doom.h"

typedef struct {
    int x, y;
    float dir;
    vertex_t mom;
} player_t;

extern player_t player;