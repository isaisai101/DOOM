#include "doom.h"

void R_DrawColumn(int x, int y1, int y2, color_t color) {
    for (int i = y1; i <= y2; i++)
        screen[i * SCREEN_WIDTH + x] = color;
}