#pragma once

#include "doom.h"

typedef struct {
    int x, y;
} vertex_t;

typedef struct {
    int v1, v2;
    int sidenum[2];
} linedef_t;