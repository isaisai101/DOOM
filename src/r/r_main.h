#pragma once

#include "doom.h"

#define FOV   DEG2RAD(90)
#define HFOV  (FOV / 2.0f)
#define FOCAL ((SCREEN_WIDTH / 2.0f) / tanf(HFOV))

extern float viewx, viewy, viewz, viewangle;

void R_Update();
int R_PointOnSide(float x, float y, node_t *node);