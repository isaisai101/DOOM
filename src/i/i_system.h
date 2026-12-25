#pragma once
#include "doom.h"

typedef struct {
    float forward;   // 1 forward, -1 backward, 0 nothing
    float side;      // 1 right, -1 left
    float turn;      // 1 left, -1 right
} ticcmd_t;

void I_CheckEvents();

void I_Error(const char *msg);

void I_ReadInput(ticcmd_t *cmd);