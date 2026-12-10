#ifndef PSO_RENDER_RENDERUTILHELPERS_H
#define PSO_RENDER_RENDERUTILHELPERS_H

#ifndef RENDER_UTIL_CPP
#error "RenderUtilHelpers.h holds definitions of render_util.cpp; include it only there"
#endif

#include "pso/render/model_render_state.h"
#include "pso/render/render_util.h"
#include "pso/ui/hud/MarkerColor.h"

// MSL's double sqrt and the draw-state save and restore helpers, defined here and compiled only by
// render_util.cpp, which includes this after set_tev_swap_channels.

// MSL float.c; NAN and INFINITY read them as floats.
extern unsigned int __float_nan[];
extern unsigned int __float_huge[];

#pragma push
#pragma pool_data off

f64 sqrt_double(f64 x) {
    if (x > 0.0) {
        f64 guess = __frsqrte(x);
        guess = 0.5 * guess * __fnmsub(x, guess * guess, 3.0);
        guess = 0.5 * guess * __fnmsub(x, guess * guess, 3.0);
        guess = 0.5 * guess * __fnmsub(x, guess * guess, 3.0);
        guess = 0.5 * guess * __fnmsub(x, guess * guess, 3.0);
        return x * guess;
    }
    if (0.0 == x) {
        return 0.0;
    }
    if (x) {
        return *(f32 *)__float_nan;
    }
    return *(f32 *)__float_huge;
}

#pragma pop

void MarkerColor::set_global_draw_flag_bits(u32 bits) {
    model_render_flags |= bits;
}

void MarkerColor::restore_model_render_flags() {
    model_render_flags = color_draw_saved_render_flags;
}

void MarkerColor::restore_model_material_color() {
    copy_argb(&model_material_color, &color_draw_saved_color);
}

void MarkerColor::restore_chunk_polygon_masks() {
    chunk_polygon_flags_and_mask = color_draw_saved_and_mask;
    chunk_polygon_flags_or_mask = color_draw_saved_or_mask;
}

void MarkerColor::save_chunk_polygon_masks() {
    color_draw_saved_and_mask = chunk_polygon_flags_and_mask;
    color_draw_saved_or_mask = chunk_polygon_flags_or_mask;
}

void MarkerColor::save_model_material_color() {
    copy_argb(&color_draw_saved_color, &model_material_color);
}

void MarkerColor::save_model_render_flags() {
    color_draw_saved_render_flags = model_render_flags;
}

#endif
