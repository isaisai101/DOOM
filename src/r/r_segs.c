#include "doom.h"

#define NEAR_Z 1.0f

static int ceilingclip[SCREEN_WIDTH];   // last filled pixel from the top
static int floorclip[SCREEN_WIDTH];     // last filled pixel from the bottom

// map point -> relative to the player
static view_t transform(float x, float y) {
    float dx = x - viewx, dy = y - viewy;
    float c = cosf(viewangle), s = sinf(viewangle);

    view_t p;
    p.side  = dx * s - dy * c;   // right is positive
    p.depth = dx * c + dy * s;   // ahead is positive
    return p;
}

// cuts off the part behind the player
static bool clip(view_t *a, view_t *b) {
    if (a->depth < NEAR_Z && b->depth < NEAR_Z) return false;

    if (a->depth < NEAR_Z) {
        float t = (NEAR_Z - a->depth) / (b->depth - a->depth);
        a->side += t * (b->side - a->side);
        a->depth = NEAR_Z;
    } else if (b->depth < NEAR_Z) {
        float t = (NEAR_Z - b->depth) / (a->depth - b->depth);
        b->side += t * (a->side - b->side);
        b->depth = NEAR_Z;
    }
    return true;
}

static float project_x(view_t p) {
    return SCREEN_WIDTH / 2.0f + p.side / p.depth * FOCAL;
}

// draws only in the open range, then shrinks it
static void fill(int x, int y1, int y2, color_t color) {
    int top = ceilingclip[x] + 1, bot = floorclip[x] - 1;
    y1 = imax(y1, top);
    y2 = imin(y2, bot);
    if (y1 > y2) return;

    R_DrawColumn(x, y1, y2, color);

    if (y1 == top) ceilingclip[x] = y2;
    if (y2 == bot) floorclip[x] = y1;
}

void R_ClearClips(void) {
    for (int i = 0; i < SCREEN_WIDTH; i++) {
        ceilingclip[i] = -1;
        floorclip[i] = SCREEN_HEIGHT;
    }
}

void R_RenderSeg(seg_t *seg) {
    view_t a = transform(vertexes[seg->v1].x, vertexes[seg->v1].y);
    view_t b = transform(vertexes[seg->v2].x, vertexes[seg->v2].y);
    if (!clip(&a, &b)) return;

    float sx1 = project_x(a), sx2 = project_x(b);
    if (sx1 >= sx2) return;

    linedef_t *linedef = &linedefs[seg->linedef];
    side_t *front_side = &sides[linedef->sidenum[seg->side]];
    side_t *back_side = (linedef->sidenum[seg->side^1] == -1 ? NULL : &sides[linedef->sidenum[seg->side^1]]);
    sector_t *front = &sectors[front_side->sector];
    sector_t *back = (!back_side ? NULL : &sectors[back_side->sector]);

    bool solid = true;
    float open_top = 0, open_bot = 0;

    if (back != NULL) {
        open_top = fminf(front->ceil_h,  back->ceil_h);
        open_bot = fmaxf(front->floor_h, back->floor_h);
        solid = open_top <= open_bot;
    }
    
    float scale_a = FOCAL / a.depth, scale_b = FOCAL / b.depth;
    float mid = SCREEN_HEIGHT / 2.0f;

    int from = imax(0, (int)ceilf(sx1));
    int to   = imin(SCREEN_WIDTH - 1, (int)ceilf(sx2) - 1);
    for (int i = from; i <= to; i++) {
        if (ceilingclip[i] + 1 >= floorclip[i]) continue;

        float t = (i - sx1) / (sx2 - sx1);
        float scale = scale_a + t * (scale_b - scale_a);

        int yc = mid - (front->ceil_h - viewz) * scale;
        int yf = mid - (front->floor_h - viewz) * scale;

        int key = front_side->sector;

        fill(i, ceilingclip[i] + 1, yc - 1, COL_RAND(key, 50));    // ceiling, darkest
        fill(i, yf + 1, floorclip[i] - 1, COL_RAND(key, 80));      // floor

        if (solid) {
            fill(i, yc, yf, COL_RAND(key, 150));                   // wall, brightest
            continue;
        }

        int yo_top = mid - (open_top - viewz) * scale;
        int yo_bot = mid - (open_bot - viewz) * scale;        
        fill(i, yc, yo_top - 1, COL_RAND(key, 120));
        fill(i, yo_bot + 1, yf, COL_RAND(key, 105));
    }
}