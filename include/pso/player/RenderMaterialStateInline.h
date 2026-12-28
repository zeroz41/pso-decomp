#ifndef PSO_PLAYER_RENDERMATERIALSTATEINLINE_H
#define PSO_PLAYER_RENDERMATERIALSTATEINLINE_H

#include "pso/player/TObjPlayer.h"

// Defined inline for TItem.cpp and the player files.

SHARED_INLINE f32 RenderMaterialState::get_alpha() {
    return fade_color.a;
}

#endif
