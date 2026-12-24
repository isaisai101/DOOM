#pragma once

#include "doom.h"

#define FOV DEG2RAD(90)
#define HFOV DEG2RAD(45)

extern float viewx, viewy, viewz, viewangle;

void R_Update();

extern int segs_left;