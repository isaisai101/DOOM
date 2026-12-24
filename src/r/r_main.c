#include "doom.h"

float viewx, viewy, viewz, viewangle;

int segs_left;

void R_Update() {
    viewx     = player.x;
    viewy     = player.y;
    viewangle = player.dir;
    viewz = R_PointInSector(viewx, viewy, numnodes - 1)->floor_h + 41;      // floor height + eye height (41), plus walking bob

    R_ClearClips();
    R_RenderBSPNode(numnodes - 1);
}

int R_PointOnSide(float x, float y, node_t *node) {
    return node->dy * (x - node->x) <= (y - node->y) * node->dx;
}
