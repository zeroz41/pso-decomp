#ifndef PSO_PLAYER_RENDERMATERIALSTATEINLINE_H
#define PSO_PLAYER_RENDERMATERIALSTATEINLINE_H

// Included at the end of TObjPlayer.h.

#include "pso/player/TObjPlayer.h"

inline f32 RenderMaterialState::get_alpha() {
    return fade_color.a;
}

#endif
