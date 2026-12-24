#include "doom.h"

void R_RenderSubsector(subsector_t *subsector) {
    for (int i = subsector->firstseg; i < subsector->firstseg + subsector->numsegs; i++) {
        R_RenderSeg(&segs[i]);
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

sector_t* R_PointInSector(float x, float y, int v) {
    if (v & NF_SUBSECTOR) {
        subsector_t *ss = &subsectors[v ^ NF_SUBSECTOR];
        seg_t *seg      = &segs[ss->firstseg];
        linedef_t *line = &linedefs[seg->linedef];
        side_t *side    = &sides[line->sidenum[seg->side]];
        return &sectors[side->sector];
    }
    
    return R_PointInSector(x, y, nodes[v].children[R_PointOnSide(x, y, &nodes[v])]);
}