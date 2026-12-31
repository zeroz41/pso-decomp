#ifndef PSO_RENDER_SCREENSPRITE_H
#define PSO_RENDER_SCREENSPRITE_H

#include "types.h"

struct NJS_SPRITE;

// The screen rectangle and texture rectangle of the quad draw_screen_sprite draws.
struct TLobbyScreenQuad {
    f32 x0, y0, x1, y1;
    f32 u0, v0, u1, v1;
};

// Draws one frame of a sprite on the screen; flags 1 rotates the quad by the
// sprite's angle, 2 tints it with the model material colour, 0x20 blends.
void draw_screen_sprite(NJS_SPRITE *sprite, s32 frame_index, s32 flags, f32 depth);

#endif
