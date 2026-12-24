#pragma once

#include "doom.h"

typedef struct {
    int x, y;
} vertex_t;

typedef struct {
    int v1, v2;
    int sidenum[2];
} linedef_t;

#define NF_SUBSECTOR (1 << 15)

typedef struct {
    int  x, y, dx, dy;    // the split line: start point + direction
    int  bbox[2][4];      // bounding box of each child: top, bottom, left, right
    int children[2];     // [0] = right (front) side, [1] = left (back) side
} node_t;

typedef struct {
    float floor_h, ceil_h;
} sector_t;

typedef struct {
    int sector;
} side_t;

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

typedef struct {
    float side;
    float depth;
} view_t;