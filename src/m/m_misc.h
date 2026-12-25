#pragma once

#include "doom.h"

typedef struct { uint8_t r, g, b; } color_t;

#define COL_BLACK  ((color_t){   0,   0,   0 })
#define COL_WHITE  ((color_t){ 255, 255, 255 })
#define COL_RED    ((color_t){ 255,   0,   0 })
#define COL_GREEN  ((color_t){ 0,   255,   0 })
#define COL_BLUE   ((color_t){ 0,   0,   255 })
#define COL_YELLOW ((color_t){ 255, 255,   0 })
#define COL_GRAY   ((color_t){ 128, 128, 128 })
#define HUE(n) ((n) * 0.618034f * 6.28318f)
#define COL_RAND(n, light) ((color_t){                     \
    .r = (light) * (1 + 0.5f * cosf(HUE(n))),              \
    .g = (light) * (1 + 0.5f * cosf(HUE(n) - 2.0944f)),    \
    .b = (light) * (1 + 0.5f * cosf(HUE(n) + 2.0944f)) })


#define PI 3.14159265f
#define DEG2RAD(d) ((d) * (float)PI / 180.0f)

static inline int imin(int a, int b) { return a < b ? a : b; }
static inline int imax(int a, int b) { return a > b ? a : b; }

void* mymalloc(size_t size);