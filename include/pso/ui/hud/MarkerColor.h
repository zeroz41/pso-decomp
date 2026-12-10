#ifndef PSO_UI_HUD_MARKERCOLOR_H
#define PSO_UI_HUD_MARKERCOLOR_H

#include "types.h"
#include "pso/system/NinjaTypes.h"

// A colour (ahead of the vptr): TMainCursor sets it from its colour table and fades its alpha out.
// Members of TMainCursor (+0x4C), TLockOnCursor (+0x48) and TPlyPhotonChair (+0xD0).
class MarkerColor {
public:
    NJS_ARGB color;

    MarkerColor();
    virtual ~MarkerColor();
    void get_color(NJS_ARGB *out);
    void set_color(NJS_ARGB *src);
    f32 get_alpha();
    void set_alpha(f32 alpha);
    void clear_marker_color();

    // A constant-colour draw (render_util.cpp): save the model render state, draw with a fixed material colour,
    // restore it. Every caller passes its MarkerColor; the saved state lives in render_util's globals.
    void begin_constant_color_draw_argb(f32 a, f32 r, f32 g, f32 b);
    void begin_constant_color_draw(const NJS_ARGB *draw_color);
    // Draws in this marker's own colour.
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

LAYOUT_ASSERT(MarkerColor_size, sizeof(MarkerColor) == 0x14);

#endif
