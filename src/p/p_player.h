#pragma once

#include "doom.h"

typedef struct {
    int x, y;
    float dir;
    vertex_t mo;
    float viewz;
} player_t;

extern player_t player;