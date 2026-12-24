#pragma once

#include "doom.h"

#define NF_SUBSECTOR (1 << 15)

typedef struct {
    int  x, y, dx, dy;    // the split line: start point + direction
    int  bbox[2][4];      // bounding box of each child: top, bottom, left, right
    int children[2];     // [0] = right (front) side, [1] = left (back) side
} node_t;

typedef struct {
    int numsegs;    // how many segs it has
    int firstseg;   // index of its first seg in SEGS
} subsector_t;

typedef struct {
    int v1, v2;     // start and end vertex
    float angle;      // direction of the seg, in BAM (top 16 bits)
    int linedef;    // which linedef it was cut from
    int side;       // 0 = front side of that linedef, 1 = back side
    int offset;     // distance from the linedef's start, for texture alignment
} seg_t;

extern int numnodes;
extern node_t *nodes;
extern subsector_t *subsectors;
extern seg_t *segs;

int R_PointInSubsector(float x, float y, int v);

void R_RenderBSPNode(int v);