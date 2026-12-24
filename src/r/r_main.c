#include "doom.h"

float viewx, viewy, viewz, viewangle;

int segs_left;

void R_Update() {
    viewx     = player.mo.x;
    viewy     = player.mo.y;
    viewangle = player.dir;
    viewz     = player.viewz;      // floor height + eye height (41), plus walking bob

    segs_left = SDL_GetTicks() / 10;   // one more seg every second
    R_RenderBSPNode(numnodes - 1);
}
