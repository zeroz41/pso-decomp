#ifndef PSO_RENDER_COLOR_LINE_LIST_H
#define PSO_RENDER_COLOR_LINE_LIST_H

#include "types.h"
#include "pso/system/NinjaTypes.h"

// A fullscreen fade's draw list (TBoss4Fade, TChCrEffFade): the strip, then the four colours it points at.
struct FadeStrip : public NJS_POINT2COL {
    NJS_COLOR colors[4];
};

void draw_color_lines(NJS_POINT2COL *lines, s32 count, s32 flags, f32 scale);

// Draws poly with draw_polygon_2d. With flag 2 each colour word is rotated left a byte for the draw and back
// afterwards.
void draw_strip_swap_color(NJS_POINT2COL *poly, s32 count, s32 flags, f32 scale);

#endif
