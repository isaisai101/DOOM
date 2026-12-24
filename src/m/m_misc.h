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

#define DEG2RAD(d) ((d) * (float)M_PI / 180.0f)

static inline int imin(int a, int b) { return a < b ? a : b; }
static inline int imax(int a, int b) { return a > b ? a : b; }

void* mymalloc(size_t size);