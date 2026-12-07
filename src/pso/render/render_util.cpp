#pragma defer_codegen off
#define RENDER_UTIL_CPP
#include "pso/render/render_util.h"
#include <dolphin/gx.h>
#include <ginja/AngleLookup.h>
#include <ginja/MatrixVector.h>
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include <ginja/GinjaMaterial.h>
#include "pso/render/model_render_state.h"
#include <ginja/ChunkMaterialState.h>
#include <ginja/ChunkModelDraw.h>
#include <ginja/MaterialAlphaCompare.h>
#include <ginja/ModelDrawContext.h>
#include <ginja/MatrixStack.h>
#include "pso/camera/TCameraCtrl.h"
#include "AngleUnits.h"

struct TevChannelTable {
    GXTevColorChan chan[4];
};

struct TevSwapSelTable {
    GXTevSwapSel sel[4];
};

static const TevChannelTable tev_channel_table = { GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA };
static const TevSwapSelTable tev_swap_sel_table = { GX_TEV_SWAP1, GX_TEV_SWAP2, GX_TEV_SWAP3, GX_TEV_SWAP0 };

s32 calc_triangle_normal(const Vec *tri, Vec *out) {
    Vec a;
    Vec b;
    Vec n;
    f32 len_sq;
    f32 len;
    a.x = tri[1].x - tri[0].x;
    a.y = tri[1].y - tri[0].y;
    a.z = tri[1].z - tri[0].z;
    b.x = tri[2].x - tri[0].x;
    b.y = tri[2].y - tri[0].y;
    b.z = tri[2].z - tri[0].z;
    n.x = __fmsubs(a.y, b.z, a.z * b.y);
    n.y = __fmsubs(a.z, b.x, a.x * b.z);
    n.z = __fmsubs(a.x, b.y, a.y * b.x);
    len_sq = __fmadds(n.z, n.z, __fmadds(n.x, n.x, n.y * n.y));
    if (is_near_zero(len_sq)) {
        return 0;
    }
    len = sqrt_double(len_sq);
    out->x = n.x / len;
    out->y = n.y / len;
    out->z = n.z / len;
    return 1;
}

u32 calc_gx_tile_index(u32 x, u32 y, s16 width) {
    u32 index = ((x >> 2) << 4) + (x & 3);
    index += ((y >> 2) * width) << 2;
    index += (y & 3) << 2;
    return index;
}

void init_tev_swap() {
    GXSetTevSwapModeTable(GX_TEV_SWAP1, GX_CH_RED, GX_CH_RED, GX_CH_RED, GX_CH_ALPHA);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
}

void set_tev_swap_mode(u8 table) {
    if (table < 4) {
        TevSwapSelTable swaps = tev_swap_sel_table;
        GXSetTevSwapMode(GX_TEVSTAGE0, swaps.sel[table], swaps.sel[table]);
    }
}

void set_tev_swap_channels(u8 r, u8 g, u8 b, u8 a) {
    if (r >= 4) {
        return;
    }
    // The original tests g twice and never b or a.
    if (g >= 4 || g >= 4) {
        return;
    }
    {
        TevChannelTable chans = tev_channel_table;
        GXSetTevSwapModeTable(GX_TEV_SWAP1, chans.chan[r], chans.chan[g], chans.chan[b], chans.chan[a]);
        GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP1, GX_TEV_SWAP1);
    }
}

#include "pso/render/RenderUtilHelpers.h"

NJS_ARGB chunk_material_color_half_alpha_f32 = { 0.5f, 0.0f, 0.0f, 0.0f };
NJS_ARGB debug_color_purple_half_alpha = { 0.5f, 0.5f, 0.0f, 0.5f };
NJS_ARGB debug_color_green_half_alpha = { 0.5f, 0.0f, 1.0f, 0.0f };
NJS_ARGB debug_color_blue_alpha30 = { 0.3f, 0.0f, 0.0f, 1.0f };
NJS_ARGB debug_color_blue = { 1.0f, 0.0f, 0.0f, 1.0f };
NJS_ARGB trap_ancient_light_color = { 0.2f, 1.0f, 1.0f, 1.0f };

u32 saved_model_render_flags;
u32 saved_chunk_polygon_flags_and_mask;
u32 saved_chunk_polygon_flags_or_mask;
u32 color_draw_saved_render_flags;
u32 color_draw_saved_and_mask;
u32 color_draw_saved_or_mask;

void set_cull_none() {
    GXSetCullMode(GX_CULL_NONE);
}

void set_cull_front() {
    GXSetCullMode(GX_CULL_FRONT);
}

void set_cull_back() {
    GXSetCullMode(GX_CULL_BACK);
}

void set_shadow_material_state() {
    NJS_ARGB color;
    color.r = 0.0f;
    color.g = 0.0f;
    color.b = 0.0f;
    color.a = 0.65f;
    set_constant_material(&color);
    model_render_flags |= 0x400;
}

NJS_ARGB saved_model_draw_color;
NJS_ARGB lbl_8050BED0; // no reference in the game
// Each scratch block starts on a 32-byte boundary.
Vec scratch_vec ATTRIBUTE_ALIGN(32);
Vec scratch_vec2 ATTRIBUTE_ALIGN(32);
Vec scratch_vec3 ATTRIBUTE_ALIGN(32);
Vec scratch_vec4 ATTRIBUTE_ALIGN(32);
f32 scratch_vec5[16] ATTRIBUTE_ALIGN(32);
u32 scratch_rotation[16];
NJS_ARGB player_feedback_light_color;
NJS_ARGB color_draw_saved_color;
DepthAlphaState depth_buffer_settings;
DepthAlphaState depth_buffer_config_copy;
DepthAlphaState saved_depth_alpha_scene_state;

void init_depth_alpha_state() {
    depth_buffer_settings.alpha_compare = GX_ALWAYS;
    depth_buffer_settings.z_before_tex = 1;
    depth_buffer_settings.z_compare = 1;
    depth_buffer_settings.z_func = GX_LESS;
    depth_buffer_settings.z_update = 1;
    depth_buffer_settings.alpha_ref = 0xBF;
    depth_buffer_settings.draw_list_mask = 1;
    depth_buffer_config_copy.copy(&depth_buffer_settings);
    saved_depth_alpha_scene_state.copy(&depth_buffer_settings);
}

void DepthAlphaState::copy(DepthAlphaState *src) {
    alpha_compare = src->alpha_compare;
    z_before_tex = src->z_before_tex;
    z_compare = src->z_compare;
    z_func = src->z_func;
    z_update = src->z_update;
    alpha_ref = src->alpha_ref;
    draw_list_mask = src->draw_list_mask;
}

void install_depth_alpha_state() {
    depth_buffer_settings.alpha_compare = GX_ALWAYS;
    depth_buffer_settings.z_before_tex = 1;
    depth_buffer_settings.z_compare = 1;
    depth_buffer_settings.z_func = GX_LESS;
    depth_buffer_settings.z_update = 1;
    depth_buffer_settings.alpha_ref = 0xBF;
    depth_buffer_settings.draw_list_mask = 1;
    depth_buffer_config_copy.copy(&depth_buffer_settings);
    saved_depth_alpha_scene_state.copy(&depth_buffer_settings);
    set_chunk_draw_end_callback(restore_saved_depth_alpha_state);
    set_ginja_draw_end_callback(restore_saved_depth_alpha_state);
}

void restore_draw_list_mask() {
    set_ginja_draw_list_mask(saved_depth_alpha_scene_state.draw_list_mask);
}

void set_draw_list_mask(u32 mask) {
    depth_buffer_settings.draw_list_mask = mask;
    set_ginja_draw_list_mask(mask);
}

void restore_depth_buffer_settings() {
    depth_buffer_settings.copy(&saved_depth_alpha_scene_state);
}

void save_depth_buffer_settings() {
    saved_depth_alpha_scene_state.copy(&depth_buffer_settings);
}

void restore_alpha_ref() {
    model_render_flags &= ~1;
    set_material_alpha_compare_reference(saved_depth_alpha_scene_state.alpha_ref);
}

void set_alpha_ref_override(u8 ref) {
    model_render_flags |= 1;
    depth_buffer_settings.alpha_ref = ref;
    set_material_alpha_compare_reference(ref);
}

void set_depth_buffer_settings_2() {
    depth_buffer_settings.z_before_tex = 0;
    depth_buffer_settings.z_compare = 1;
    depth_buffer_settings.z_func = GX_ALWAYS;
    depth_buffer_settings.z_update = 0;
    depth_buffer_settings.alpha_ref = 0;
    GXSetZCompLoc(GX_FALSE);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_FALSE);
    set_material_alpha_compare_reference(0);
}

void setup_alpha_test_render_state(s32 ref) {
    depth_buffer_settings.z_before_tex = 0;
    depth_buffer_settings.z_compare = 1;
    depth_buffer_settings.z_func = GX_LEQUAL;
    depth_buffer_settings.z_update = 1;
    depth_buffer_settings.alpha_ref = ref;
    GXSetZCompLoc(GX_FALSE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetAlphaCompare(GX_GREATER, ref, GX_AOP_AND, GX_ALWAYS, 0);
}

void set_depth_buffer_settings_1() {
    depth_buffer_settings.z_before_tex = 0;
    depth_buffer_settings.z_compare = 1;
    depth_buffer_settings.z_func = GX_LEQUAL;
    depth_buffer_settings.z_update = 0;
    depth_buffer_settings.alpha_ref = 0;
    GXSetZCompLoc(GX_FALSE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    set_material_alpha_compare_reference(0);
}

void set_depth_buffer_settings_3() {
    depth_buffer_settings.alpha_compare = GX_ALWAYS;
    depth_buffer_settings.z_before_tex = 1;
    depth_buffer_settings.z_compare = 1;
    depth_buffer_settings.z_func = GX_LESS;
    depth_buffer_settings.z_update = 1;
    depth_buffer_settings.alpha_ref = 0xBF;
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZCompLoc(GX_TRUE);
    GXSetZMode(GX_TRUE, GX_LESS, GX_TRUE);
    set_material_alpha_compare_reference(depth_buffer_settings.alpha_ref);
}

void restore_saved_depth_alpha_state(void) {
    depth_buffer_settings.copy(&saved_depth_alpha_scene_state);
    GXSetAlphaCompare((GXCompare)depth_buffer_settings.alpha_compare, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZCompLoc(depth_buffer_settings.z_before_tex);
    GXSetZMode(depth_buffer_settings.z_compare, (GXCompare)depth_buffer_settings.z_func,
               depth_buffer_settings.z_update);
    set_material_alpha_compare_reference(depth_buffer_settings.alpha_ref);
}

u32 calc_pulse_flash_color(u8 r, u8 g, u8 b, s32 frame, s32 period, s32 start, s32 peak, s32 end) {
    f32 t;
    s32 phase;
    phase = frame % period;
    if (phase < start || phase > end) {
        return 0xFF000000 | (r << 16) | (g << 8) | b;
    }
    if (phase < peak) {
        t = (f32)(phase - start) / (f32)(peak - start);
    } else {
        t = (f32)(end - phase) / (f32)(end - peak);
    }
    r = __fmadds((f32)(0xFF - r), t, r);
    g = __fmadds((f32)(0xFF - g), t, g);
    b = __fmadds((f32)(0xFF - b), t, b);
    return 0xFF000000 | (r << 16) | (g << 8) | b;
}

ZeroedGlobalObject::~ZeroedGlobalObject() {}

ZeroedGlobalObject::ZeroedGlobalObject() {
    first_word = 0;
}

// Debug-draw entry points; their bodies are compiled out of the release game.
void debug_draw_line(const Vec *from, const Vec *to, u32 from_color, u32 to_color) {}

void debug_draw_marker(const Vec *pos, f32 size) {}

void debug_draw_box(const Vec *pos, const s32 *rotation, const Vec *size, const NJS_ARGB *color) {}

extern "C" void debug_draw_uniform_scaled(const Vec *pos, const NJS_ARGB *color, f32 size) {
    Vec scale;
    scale.x = size;
    scale.y = size;
    scale.z = size;
    debug_draw_scaled(pos, &scale, color);
}

void debug_draw_scaled(const Vec *pos, Vec *scale, const NJS_ARGB *color) {}

void debug_draw_sphere(const Vec *pos, const NJS_ARGB *color, f32 radius) {}

f32 horizontal_distance_squared(const Vec *a, const Vec *b) {
    f32 dx = b->x - a->x;
    f32 dz = b->z - a->z;
    return __fmadds(dx, dx, dz * dz);
}

// Normalizes v and returns 1, or returns 0 when v is (nearly) zero.
s32 normalize_if_nonzero(Vec *v) {
    if (vec_squared_length(v) < 1e-5f * 1e-5f) {
        return 0;
    }
    normalize_vector(v);
    return 1;
}

void calc_direction_vector(s32 angle, Vec *out, f32 length) {
    out->x = length * sin_table_lookup(angle);
    out->y = 0.0f;
    out->z = length * cos_table_lookup(angle);
}

void calc_circle_offset_pos(s32 angle, Vec *center, Vec *out, f32 radius) {
    out->x = __fmadds(radius, sin_table_lookup(angle), center->x);
    out->y = center->y;
    out->z = __fmadds(radius, cos_table_lookup(angle), center->z);
}

s32 calc_angle_to(Vec *from, Vec *to) {
    return RADIANS_TO_ANGLE * atan2_float(to->x - from->x, to->z - from->z);
}

s32 f32_bits(f32 value) {
    union {
        f32 f;
        s32 i;
    } u;

    u.f = value;
    return u.i;
}

f32 bits_to_f32(s32 bits) {
    union {
        f32 f;
        s32 i;
    } u;

    u.i = bits;
    return u.f;
}

void set_inverse_alpha_blend() {
    set_color_blending_mode(0, 5);
    set_color_blending_mode(1, 6);
}

void set_inverse_color_blend() {
    set_color_blending_mode(0, 5);
    set_color_blending_mode(1, 7);
}

// Ninja's default blending: source alpha over inverse source alpha.
void set_default_alpha_blend() {
    set_color_blending_mode(0, 8);
    set_color_blending_mode(1, 6);
}

// Source alpha added onto the destination.
void set_additive_blend() {
    set_color_blending_mode(0, 8);
    set_color_blending_mode(1, 10);
}

s32 angle_difference_abs(s32 a, s32 b) {
    s16 d = (u16)b - (u16)a;
    if (d < 0) {
        d = -d;
    }
    return (u16)d;
}

s32 angle_diff_s16(s32 a, s32 b) {
    return (s16)((u16)b - (u16)a);
}

f32 approach_vector_fixed_distance(const Vec *from, const Vec *to, Vec *out, f32 step) {
    Vec d;
    f32 len;
    d.x = to->x - from->x;
    d.y = to->y - from->y;
    d.z = to->z - from->z;
    len = vector_length(&d);
    if (len <= step || 0.0f == len) {
        out->x = to->x;
        out->y = to->y;
        out->z = to->z;
        return 0.0f;
    }
    normalize_vector(&d);
    d.x *= step;
    d.y *= step;
    d.z *= step;
    d.x += from->x;
    d.y += from->y;
    d.z += from->z;
    out->x = d.x;
    out->y = d.y;
    out->z = d.z;
    return len;
}

s32 clamp_s32(s32 value, s32 min, s32 max) {
    if (value < min) {
        value = min;
    }
    if (value > max) {
        return max;
    }
    return value;
}

void get_current_date_stamp(CardWriteDate *out) {
    DateStamp now;
    getDateStamp(&now);
    out->year = now.year;
    out->month = now.month;
    out->day = now.day;
    out->hour = now.hour;
    out->minute = now.minute;
    out->second = now.second;
    out->weekday = now.weekday;
}

void direction_to_rotation_yx(Vec *dir, s32 *rot_a, s32 *rot_b) {
    *rot_a = -(s32)(RADIANS_TO_ANGLE * atan2_float(dir->z, dir->x));
    *rot_b = RADIANS_TO_ANGLE * atan2_float(dir->y, newton_sqrtf(dir->z * dir->z + dir->x * dir->x));
}

void direction_to_rotation_xz(u8 *dir, s32 *rot_a, s32 *rot_b) {
    Vec *v = (Vec *)dir;
    *rot_b = -(s32)(RADIANS_TO_ANGLE * atan2_float(v->x, v->y));
    *rot_a = RADIANS_TO_ANGLE * atan2_float(v->z, newton_sqrtf(v->x * v->x + v->y * v->y));
}

void direction_to_rotation_xy(Vec *dir, s32 *rot_a, s32 *rot_b) {
    *rot_a = -(s32)(RADIANS_TO_ANGLE * atan2_float(dir->y, dir->z));
    *rot_b = RADIANS_TO_ANGLE * atan2_float(dir->x, newton_sqrtf(dir->y * dir->y + dir->z * dir->z));
}

s32 approach_angle_adaptive(s32 from, s32 to) {
    u16 a = from;
    u16 b = to;
    s16 d = b - a;
    s32 step;
    if (d > -0x3000 && d < 0x3000) {
        step = (d >> 1) - (d >> 2);
    } else {
        step = d >> 1;
    }
    return (u16)(a + step);
}

s32 lerp_angle_half(s32 from, s32 to) {
    u16 a = from;
    u16 b = to;
    return (u16)(a + ((s16)(b - a) >> 1));
}

s32 approach_angle_limited(s32 from, s32 to, s32 max_step) {
    s16 d = (u16)to - (u16)from;
    s16 out;
    if (d > max_step || d < -max_step) {
        if (d & 0x8000) {
            out = (u16)from - max_step;
        } else {
            out = (u16)from + max_step;
        }
        return (u16)out;
    }
    return (u16)to;
}

void vsub(const Vec *a, const Vec *b, Vec *out) {
    out->x = b->x - a->x;
    out->y = b->y - a->y;
    out->z = b->z - a->z;
}

f32 vec_distance_squared(Vec *a, Vec *b) {
    f32 dx = b->x - a->x;
    f32 dz = b->z - a->z;
    return __fmadds(dz, dz, __fmadds(dx, dx, (b->y - a->y) * (b->y - a->y)));
}

// The original pools +1e-5f before -1e-5f although it loads -1e-5f first, which no source
// order reproduces here; the two constants are read by address and defined at the end of this file.
extern "C" const f32 near_zero_epsilon;     // 1e-5f
extern "C" const f32 near_zero_neg_epsilon; // -1e-5f

s32 is_near_zero(f32 value) {
    if (near_zero_neg_epsilon < value && value < near_zero_epsilon) {
        return 1;
    }
    return 0;
}

s32 vec_has_nonfinite(Vec *v) {
    bool result = false;
    if (is_float_nonfinite(v->x) || is_float_nonfinite(v->y) || is_float_nonfinite(v->z)) {
        result = true;
    }
    return result;
}

void begin_constant_color_draw_argb(void *owner, f32 a, f32 r, f32 g, f32 b) {
    NJS_ARGB color;
    color.a = a;
    color.r = r;
    color.g = g;
    color.b = b;
    set_global_draw_flag_bits(owner, 0x810);
    set_chunk_material_override_pair(-1, NJD_FST_UA);
    set_constant_material(&color);
}

void begin_constant_color_draw(void *owner, const NJS_ARGB *color) {
    set_global_draw_flag_bits(owner, 0x810);
    set_chunk_material_override_pair(-1, NJD_FST_UA);
    set_constant_material(color);
}

void begin_constant_color_draw_self(NJS_ARGB *color) {
    set_global_draw_flag_bits(color, 0x810);
    set_chunk_material_override_pair(-1, NJD_FST_UA);
    set_constant_material(color);
}

void restore_model_draw_state(void *owner) {
    restore_chunk_polygon_masks(owner);
    restore_model_material_color(owner);
    restore_model_render_flags(owner);
}

void save_model_draw_state(void *owner) {
    save_model_render_flags(owner);
    save_model_material_color(owner);
    save_chunk_polygon_masks(owner);
}

__declspec(section ".sdata2") extern const f32 near_zero_epsilon = 1e-05f;
__declspec(section ".sdata2") extern const f32 near_zero_neg_epsilon = -1e-05f;
