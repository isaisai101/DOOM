#include "doom.h"

static float scale;
static vertex_t mnv, mxv;

void AM_Init() {
    mnv = mxv = vertexes[0];
    for (int i = 1; i < numvertexes; i++) {
        mnv.x = imin(mnv.x, vertexes[i].x);  mnv.y = imin(mnv.y, vertexes[i].y);
        mxv.x = imax(mxv.x, vertexes[i].x);  mxv.y = imax(mxv.y, vertexes[i].y);
    }
    float sx = (float)(SCREEN_WIDTH  - 1) / (mxv.x - mnv.x);
    float sy = (float)(SCREEN_HEIGHT - 1) / (mxv.y - mnv.y);
    scale = sx < sy ? sx : sy;
}

static float AM_X(int x) { return (x - mnv.x) * scale; }
static float AM_Y(int y) { return SCREEN_HEIGHT - 1 - (y - mnv.y) * scale; }

void AM_Line(float x1, float y1, float x2, float y2) {
    I_DrawLine(AM_X(x1), AM_Y(y1), AM_X(x2), AM_Y(y2));
}

void AM_Point(float x, float y) {
    I_DrawPoint(AM_X(x), AM_Y(y));
}

void AM_DrawFOV() {
    float len = 3000.0f;                       // how long the lines are, in map units
    float left  = player.dir + FOV / 2;     // angles grow counter-clockwise, so + is left
    float right = player.dir - FOV / 2;

    // the end point of each line, in MAP coordinates
    float lx = player.x + cosf(left)  * len,  ly = player.y + sinf(left)  * len;
    float rx = player.x + cosf(right) * len,  ry = player.y + sinf(right) * len;

    I_SetColor(COL_YELLOW);
    AM_Line(player.x, player.y, lx, ly);
    AM_Line(player.x, player.y, rx, ry);
}

void AM_DrawMap() {
    // for (int i = 0; i < numlinedefs; i++) {
    //     vertex_t *a = &vertexes[linedefs[i].v1];
    //     vertex_t *b = &vertexes[linedefs[i].v2];
    //     I_SetColor(COL_WHITE);
    //     AM_Line(a->x, a->y, b->x, b->y);
    // }

    AM_DrawFOV();

    I_SetColor(COL_RED);
    AM_Point(player.x, player.y);
}