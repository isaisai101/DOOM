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

int numvertexes;
int numlinedefs;
int numnodes;
vertex_t *vertexes;
linedef_t *linedefs;
node_t *nodes;
subsector_t *subsectors;
seg_t *segs;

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

int P_LoadLines(int lump) {
    int bytes = W_LumpLength(lump);
    int len = bytes / sizeof(rawlinedef_t);

    rawlinedef_t *raw = W_LoadLump(lump, sizeof(rawlinedef_t));
    if (!raw) return 0;

    numlinedefs = len;

    linedefs = mymalloc(len * sizeof(linedef_t));
    for (int i = 0; i < len; i++) {
        linedefs[i].v1 = raw[i].v1;
        linedefs[i].v2 = raw[i].v2;
        for (int j = 0; j < 2; j++)
            linedefs[i].sidenum[j] = raw[i].sidenum[j];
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
}

int P_LoadSegs(int lump) {
    int bytes = W_LumpLength(lump);
    int len = bytes / sizeof(rawseg_t);

    rawseg_t *raw = W_LoadLump(lump, sizeof(rawseg_t));
    if (!raw) return 0;

    int16_t v1, v2;     // start and end vertex
    int16_t angle;      // direction of the seg, in BAM (top 16 bits)
    int16_t linedef;    // which linedef it was cut from
    int16_t side;       // 0 = front side of that linedef, 1 = back side
    int16_t offset;     // distance from the linedef's start, for texture alignment

    segs = mymalloc(len * sizeof(seg_t));
    for (int i = 0; i < len; i++) {
        segs[i].v1 = raw[i].v1, segs[i].v2 = raw[i].v2;
        segs[i].angle = (uint16_t)raw[i].angle * (2 * M_PI / 65536.0f);
        segs[i].linedef = raw[i].linedef;
        segs[i].side = raw[i].side;
        segs[i].offset = raw[i].offset;
    }
}

int P_SetupLevel(const char *mapname) {
    int m = W_FindLump(mapname);
    if (m < 0) return 0;
    if (!P_LoadVertexes(m + ML_VERTEXES)) return 0;
    if (!P_LoadLines(m + ML_LINEDEFS)) return 0;

    if (!P_LoadThings(W_FindLump("THINGS"))) return 0;

    // BSP
    if (!P_LoadNodes(W_FindLump("NODES"))) return 0;
    if (!P_LoadSubsectors(W_FindLump("SSECTORS"))) return 0;
    if (!P_LoadSegs(W_FindLump("SEGS"))) return 0;
    return 1;
}