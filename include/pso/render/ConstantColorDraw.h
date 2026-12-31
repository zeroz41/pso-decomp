#ifndef PSO_RENDER_CONSTANTCOLORDRAW_H
#define PSO_RENDER_CONSTANTCOLORDRAW_H

#include "types.h"
#include "pso/system/NinjaTypes.h"
#include "pso/render/model_render_state.h"
#include "pso/render/render_util.h"

// A model draw in one constant colour: the colour (ahead of the vptr) and the save / restore of the model render
// state around the draw (class name inferred). TMainCursor sets the colour from its colour table and fades its alpha out.
// Members of TMainCursor (+0x4C), TLockOnCursor (+0x48) and TPlyPhotonChair (+0xD0).
class ConstantColorDraw {
public:
    NJS_ARGB color;

    ConstantColorDraw();
    virtual ~ConstantColorDraw();
    void get_color(NJS_ARGB *out);
    void set_color(NJS_ARGB *src);
    f32 get_alpha();
    void set_alpha(f32 alpha);
    void clear_color();

    // render_util.cpp: save the model render state, draw with a fixed material colour, restore it.
    // The saved state lives in render_util's globals.
    void begin_constant_color_draw_argb(f32 a, f32 r, f32 g, f32 b);
    void begin_constant_color_draw(const NJS_ARGB *draw_color);
    // Draws in this object's own colour.
    void begin_constant_color_draw_self();
    void restore_model_draw_state();
    void save_model_draw_state();
    void set_global_draw_flag_bits(u32 bits);
    void restore_model_render_flags();
    void restore_model_material_color();
    void restore_chunk_polygon_masks();
    void save_chunk_polygon_masks();
    void save_model_material_color();
    void save_model_render_flags();
};

LAYOUT_ASSERT(ConstantColorDraw_size, sizeof(ConstantColorDraw) == 0x14);

inline ConstantColorDraw::ConstantColorDraw() {
    clear_color();
}

inline ConstantColorDraw::~ConstantColorDraw() {}

inline void ConstantColorDraw::set_color(NJS_ARGB *src) {
    color = *src;
}

inline void ConstantColorDraw::set_alpha(f32 alpha) {
    color.a = alpha;
}

inline f32 ConstantColorDraw::get_alpha() {
    return color.a;
}

inline void ConstantColorDraw::clear_color() {
    color.b = 0.0f;
    color.g = 0.0f;
    color.r = 0.0f;
    color.a = 0.0f;
}

inline void ConstantColorDraw::set_global_draw_flag_bits(u32 bits) {
    model_render_flags |= bits;
}

inline void ConstantColorDraw::restore_model_render_flags() {
    model_render_flags = color_draw_saved_render_flags;
}

inline void ConstantColorDraw::restore_model_material_color() {
    model_material_color = color_draw_saved_color;
}

inline void ConstantColorDraw::restore_chunk_polygon_masks() {
    chunk_polygon_flags_and_mask = color_draw_saved_and_mask;
    chunk_polygon_flags_or_mask = color_draw_saved_or_mask;
}

inline void ConstantColorDraw::save_chunk_polygon_masks() {
    color_draw_saved_and_mask = chunk_polygon_flags_and_mask;
    color_draw_saved_or_mask = chunk_polygon_flags_or_mask;
}

inline void ConstantColorDraw::save_model_material_color() {
    color_draw_saved_color = model_material_color;
}

inline void ConstantColorDraw::save_model_render_flags() {
    color_draw_saved_render_flags = model_render_flags;
}

#endif
