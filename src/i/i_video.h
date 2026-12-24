#pragma once

#include "doom.h"

#define SCREEN_WIDTH 1920
#define SCREEN_HEIGHT 1080

extern color_t screen[SCREEN_WIDTH * SCREEN_HEIGHT];
extern bool closewindow;

void I_InitGraphics(void);     // create window + renderer
void I_ShutdownGraphics(void);
void I_StartFrame(void);       // clear the screen
void I_FinishUpdate(void);     // show the finished frame
void I_SetColor(color_t col);
void I_DrawPoint(float x, float y);
void I_DrawLine(float x1, float y1, float x2, float y2);
void I_StartFrame();
void I_FinishFrame();