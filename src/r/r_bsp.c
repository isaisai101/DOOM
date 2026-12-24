#include "doom.h"

int R_PointOnSide(float x, float y, node_t *node) {
    return node->dy * (x - node->x) <= (y - node->y) * node->dx;
}

int R_PointInSubsector(float x, float y, int v) {
    if (v & NF_SUBSECTOR) return v ^ NF_SUBSECTOR;
    
    return R_PointInSubsector(x, y, nodes[v].children[R_PointOnSide(x, y, &nodes[v])]);
}

void R_RenderSubsector(subsector_t *subsector) {
    for (int i = subsector->firstseg; i < subsector->firstseg + subsector->numsegs; i++) {
        // if (segs_left-- <= 0) return;

        seg_t seg = segs[i];
        vertex_t v1 = vertexes[seg.v1], v2 = vertexes[seg.v2];

        I_SetColor(COL_GREEN);
        AM_Line(v1.x, v1.y, v2.x, v2.y);
    }
}

void R_RenderBSPNode(int v) {
    if (v & NF_SUBSECTOR) {
        R_RenderSubsector(&subsectors[v^NF_SUBSECTOR]);
        return;
    }

    int side = R_PointOnSide(viewx, viewy, &nodes[v]);
    R_RenderBSPNode(nodes[v].children[side]);
    R_RenderBSPNode(nodes[v].children[side^1]);
}