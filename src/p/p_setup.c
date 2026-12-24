#include "doom.h"

typedef struct {
    int16_t x, y;
} rawvertex_t;

typedef struct {
    int16_t v1, v2;        // start and end vertex: INDEXES into the VERTEXES array
    int16_t flags;         // bits: blocks player, two-sided, secret, ...
    int16_t special;       // action number: 0 = nothing, 1 = door, ... 
    int16_t tag;           // links the line to sectors with the same tag (which door it opens)
    int16_t sidenum[2];    // front and back SIDEDEF index; -1 = no side there
} rawlinedef_t;


typedef struct {
    int16_t x, y;      // position on the map
    int16_t angle;     // facing direction in degrees: 0 = east, 90 = north
    int16_t type;      // what it is
    int16_t options;   // flags: which difficulty levels it appears on, etc.
} rawthing_t;


typedef struct {
    int16_t  x, y, dx, dy;    // the split line: start point + direction
    int16_t  bbox[2][4];      // bounding box of each child: top, bottom, left, right
    uint16_t children[2];     // [0] = right (front) side, [1] = left (back) side
} rawnode_t;

typedef struct {
    int16_t numsegs;    // how many segs it has
    int16_t firstseg;   // index of its first seg in SEGS
} rawsubsector_t;

typedef struct {
    int16_t v1, v2;     // start and end vertex
    int16_t angle;      // direction of the seg, in BAM (top 16 bits)
    int16_t linedef;    // which linedef it was cut from
    int16_t side;       // 0 = front side of that linedef, 1 = back side
    int16_t offset;     // distance from the linedef's start, for texture alignment
} rawseg_t;

typedef struct {
    int16_t floor_h, ceil_h;
    char    floor_tex[8], ceil_tex[8];   // texture names
    int16_t light;                       // brightness, 0 to 255
    int16_t special, tag;                // effects, and links to switches
} rawsector_t;

typedef struct {
    int16_t x_offset, y_offset;
    char    upper_tex[8], lower_tex[8], middle_tex[8];
    int16_t sector;                      // index into sectors
} rawside_t;

int numvertexes;
int numlinedefs;
int numnodes;
vertex_t *vertexes;
linedef_t *linedefs;
node_t *nodes;
subsector_t *subsectors;
seg_t *segs;
sector_t *sectors;
side_t *sides;

void *W_LoadLump(int lump, size_t elemsize)
{
    int bytes = W_LumpLength(lump);
    void *data = mymalloc(bytes);
    if (!W_ReadLump(lump, bytes, data)) {
        free(data);
        return NULL;
    }
    return data;
}

int P_LoadVertexes(int lump) {
    int bytes = W_LumpLength(lump);
    int len = bytes / sizeof(rawvertex_t);

    rawvertex_t *raw = W_LoadLump(lump, sizeof(rawvertex_t));
    if (!raw) return 0;

    numvertexes = len;

    vertexes = mymalloc(len * sizeof(vertex_t));
    for (int i = 0; i < len; i++) {
        vertexes[i].x = raw[i].x;
        vertexes[i].y = raw[i].y;
    }
    free(raw);

    return 1;
}

int P_LoadLinedefs(int lump) {
    int bytes = W_LumpLength(lump);
    int len = bytes / sizeof(rawlinedef_t);

    rawlinedef_t *raw = W_LoadLump(lump, sizeof(rawlinedef_t));
    if (!raw) return 0;

    numlinedefs = len;

    linedefs = mymalloc(len * sizeof(linedef_t));
    for (int i = 0; i < len; i++) {
        linedefs[i].v1 = raw[i].v1;
        linedefs[i].v2 = raw[i].v2;
        linedefs[i].sidenum[0] = raw[i].sidenum[0];   // raw is uint16_t
        linedefs[i].sidenum[1] = (raw[i].sidenum[1] == 0xFFFF) ? -1 : raw[i].sidenum[1];   // raw is uint16_t
    }
    free(raw);

    return 1;
}

int P_LoadThings(int lump) {
    int bytes = W_LumpLength(lump);
    int len = bytes / sizeof(rawthing_t);

    rawthing_t *raw = W_LoadLump(lump, sizeof(rawthing_t));
    if (!raw) return 0;

    for (int i = 0; i < len; i++) {
        if (raw[i].type == 1) {
            player.x = raw[i].x, player.y = raw[i].y;
            player.dir = DEG2RAD(raw[i].angle);
        }
    }
    free(raw);

    return 1;
}

int P_LoadNodes(int lump) {
    int bytes = W_LumpLength(lump);
    int len = bytes / sizeof(rawnode_t);

    rawnode_t *raw = W_LoadLump(lump, sizeof(rawnode_t));
    if (!raw) return 0;

    numnodes = len;

    nodes = mymalloc(len * sizeof(node_t));
    for (int i = 0; i < len; i++) {
        nodes[i].x = raw[i].x, nodes[i].y = raw[i].y;
        nodes[i].dx = raw[i].dx, nodes[i].dy = raw[i].dy;
        for (int j = 0; j < 2; j++) {
            for (int k = 0; k < 4; k++) 
                nodes[i].bbox[j][k] = raw[i].bbox[j][k];
            nodes[i].children[j] = raw[i].children[j];
        }
    }
    free(raw);

    return 1;
}

int P_LoadSubsectors(int lump) {    
    int bytes = W_LumpLength(lump);
    int len = bytes / sizeof(rawsubsector_t);

    rawsubsector_t *raw = W_LoadLump(lump, sizeof(rawsubsector_t));
    if (!raw) return 0;

    subsectors = mymalloc(len * sizeof(subsector_t));
    for (int i = 0; i < len; i++) {
        subsectors[i].numsegs = raw[i].numsegs;
        subsectors[i].firstseg = raw[i].firstseg;
    }

    return 1;
}

int P_LoadSegs(int lump) {
    int bytes = W_LumpLength(lump);
    int len = bytes / sizeof(rawseg_t);

    rawseg_t *raw = W_LoadLump(lump, sizeof(rawseg_t));
    if (!raw) return 0;

    segs = mymalloc(len * sizeof(seg_t));
    for (int i = 0; i < len; i++) {
        segs[i].v1 = raw[i].v1, segs[i].v2 = raw[i].v2;
        segs[i].angle = (uint16_t)raw[i].angle * (2 * M_PI / 65536.0f);
        segs[i].linedef = raw[i].linedef;
        segs[i].side = raw[i].side;
        segs[i].offset = raw[i].offset;
    }

    return 1;
}

int P_LoadSides(int lump) {
    int bytes = W_LumpLength(lump);
    int len = bytes / sizeof(rawside_t);

    rawside_t *raw = W_LoadLump(lump, sizeof(rawside_t));
    if (!raw) return 0;

    sides = mymalloc(len * sizeof(side_t));
    for (int i = 0; i < len; i++) {
        sides[i].sector = raw[i].sector;
    }

    return 1;
}

int P_LoadSectors(int lump) {
    int bytes = W_LumpLength(lump);
    int len = bytes / sizeof(rawsector_t);

    rawsector_t *raw = W_LoadLump(lump, sizeof(rawsector_t));
    if (!raw) return 0;

    sectors = mymalloc(len * sizeof(sector_t));
    for (int i = 0; i < len; i++) {
        sectors[i].ceil_h = raw[i].ceil_h;
        sectors[i].floor_h = raw[i].floor_h;
    }

    return 1;
}

int P_SetupLevel(const char *mapname) {
    int m = W_FindLump(mapname);
    if (m < 0) return 0;
    if (!P_LoadVertexes(m + ML_VERTEXES)) return 0;
    if (!P_LoadLinedefs(m + ML_LINEDEFS)) return 0;
    if (!P_LoadSides(m + ML_SIDEDEFS)) return 0;
    if (!P_LoadSectors(m + ML_SECTORS)) return 0;
    if (!P_LoadThings(m + ML_THINGS)) return 0;
    // BSP
    if (!P_LoadNodes(m + ML_NODES)) return 0;
    if (!P_LoadSubsectors(m + ML_SSECTORS)) return 0;
    if (!P_LoadSegs(m + ML_SEGS)) return 0;
    return 1;
}