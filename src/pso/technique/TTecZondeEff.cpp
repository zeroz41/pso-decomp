#include "pso/ui/window/WindowVertexBufferAbi.h"
#include "pso/effect/particle/ParticleFactory.h"
#include <ginja/ChunkMaterialState.h>
#include "pso/technique/TTecZondeEff.h"
#include "pso/render/TFadeBase.h"
#include "pso/render/render_util.h"
#include "pso/system/vector.h"
#include "pso/technique/TTecCtrl.h"
#include "pso/map/FloorArea.h"

#include "types.h"
#include <ginja/GinjaView.h>
#include "pso/effect/TEffect.h"
#include "pso/system/task/TObject.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjAction.h"
#include "pso/boss/dragon/TObjBoss1MokoHill.h"
#include "pso/render/model_render_state.h"
#include <ginja/DebugFont.h>
#include "pso/technique/TechniqueRingwaveList.h"
#include "pso/technique/TTecZondeEffSub.h"
#include "pso/system/scene/OfflineGameScene.h"

const char *TTecZondeEff_class_name = "TTecZondeEff";
NJS_TEXLIST tec_zonde_texture_list;
s32 TTecZondeEff::beam_texture_id;

void TTecZondeEff::init_resources() {
    tec_zonde_texture_list.textures = technique_ringwave_texnames;
    tec_zonde_texture_list.nbTexture = 16;
    beam_texture_id = shared_effect_texture_list.textures[16].texture->surface->id;
}

void clear_zonde_beam_vertex_pointer(void) {
    TTecZondeEff::beam_texture_id = 0;
}

TTecZondeEff::TTecZondeEff(TObject *parent, Vec *from, Vec *dir, f32 length) : TObject(parent) {
    m_name = TTecZondeEff_class_name;
    scale = 1.0f;
    decay = 0x08000000;
    start = 20;
    VecCopy(&origin, from);
    VecCopy(&direction, dir);
    this->length = length;
    idx = 0;
    frame = 0;
    point_count = 13;
    init_bolt_points();
    randomize_bolt_jitter();
    timer = 0;
    power = 0xFF000000;
    active = 0;
}

TTecZondeEff::TTecZondeEff(TObject *parent, Vec *from, Vec *dir, s32 decay, s32 start, f32 length, f32 scale)
    : TObject(parent) {
    m_name = TTecZondeEff_class_name;
    this->scale = scale;
    this->decay = decay;
    this->start = start;
    VecCopy(&origin, from);
    VecCopy(&direction, dir);
    this->length = length;
    idx = 0;
    frame = 0;
    point_count = 13;
    init_bolt_points();
    randomize_bolt_jitter();
    timer = 0;
    power = 0xFF000000;
    active = 0;
}

TTecZondeEff::TTecZondeEff(TObject *parent, s32 decay, s32 start, f32 scale) : TObject(parent) {
    m_name = TTecZondeEff_class_name;
    this->scale = scale;
    this->decay = decay;
    this->start = start;
    idx = 0;
    frame = 0;
    point_count = 13;
    timer = 0;
    power = 0xFF000000;
    active = 0;
}

TTecZondeEff::~TTecZondeEff() {}

void TTecZondeEff::run_task() {
    s32 i;
    f32 s;
    beam_texture_id = tec_zonde_texture_list.textures[idx].texture->surface->id;
    if (timer > 120) {
        queue_destruction();
        return;
    }
    for (i = 0; i < point_count; i++) {
        widths[i] -= 0.05f;
        if (widths[i] <= 1.0f) {
            widths[i] = 1.0f;
        }
    }
    for (i = 0; i < point_count; i++) {
        s = widths[i];
        points[i].x = __fmadds(jitter_dirs[i].x, s, base_points[i].x);
        points[i].y = __fmadds(jitter_dirs[i].y, s, base_points[i].y);
        points[i].z = __fmadds(jitter_dirs[i].z, s, base_points[i].z);
    }
    active = 1;
    if (timer > start) {
        if (power > decay) {
            power -= decay;
            if ((f32)power <= 0.0f) {
                power = 0;
            }
        } else {
            power = 0;
            timer = 121;
        }
    }
    timer++;
}

void TTecZondeEff::render() {
    NJS_TEXTURE_VTX verts[26];
    Vec screen_points[13];
    f32 strip_widths[13];
    f32 strip_heights[13];
    u32 id;
    if (active == 0 || get_current_floor_area() == AREA_PIONEER2_EP1 || get_current_floor_area() == AREA_LOBBY) {
        return;
    }
    if (!all_parents_unqueued_for_destruction()) {
        return;
    }
    id = model_render_flags;
    saved_model_render_flags = id;
    model_render_flags = id | 0x10;
    begin_effect_render();
    set_depth_buffer_settings_1();
    if (project_lightning_points(screen_points, strip_widths, strip_heights) != 0 &&
        build_lightning_strip(verts, screen_points, strip_widths, strip_heights) != 0) {
        set_additive_blend();
        draw_window_vertices(verts, point_count * 2, (u32)beam_texture_id, 1);
        set_default_alpha_blend();
    }
    end_effect_render();
    set_constant_material(&chunk_material_color_half_alpha_f32);
    model_render_flags = saved_model_render_flags;
    restore_saved_depth_alpha_state();
}

void TTecZondeEff::init_bolt_points() {
    f32 x0 = origin.x;
    f32 y0 = origin.y;
    f32 z0 = origin.z;
    f32 dx = direction.x;
    f32 dy = direction.y;
    f32 dz = direction.z;
    s32 i;
    for (i = 0; i < point_count; i++) {
        f32 t = (length * (f32)i) / (point_count - 1);
        base_points[i].x = __fmadds(dx, t, x0);
        base_points[i].y = __fmadds(dy, t, y0);
        base_points[i].z = __fmadds(dz, t, z0);
        if (!is_split_screen()) {
            spawn_particle_effect(&base_points[i], 496);
        }
    }
}

void TTecZondeEff::randomize_bolt_jitter() {
    Vec *dir;
    axis_id axis = calc_dominant_axis();
    s32 i;
    f32 k;
    dir = jitter_dirs;
    for (i = 0; i < point_count; i++, dir++) {
        calc_lightning_scatter_direction(axis, dir);
    }
    k = 8.0f;
    for (i = 1; i < point_count - 1; i++) {
        widths[i] = k * rand_signed_unit();
    }
    widths[0] = 0.0f;
    widths[point_count - 1] = 0.0f;
}

TTecZondeEff::axis_id TTecZondeEff::calc_dominant_axis() {
    f32 abs_z;
    f32 abs_x;
    f32 abs_y;

    abs_x = fabs_float(this->direction.x);
    abs_y = fabs_float(this->direction.y);
    abs_z = fabs_float(this->direction.z);
    if (abs_x > abs_y) {
        if (abs_x > abs_z) {
            return AXIS_X;
        }
        return AXIS_Z;
    }
    if (abs_y > abs_z) {
        return AXIS_Y;
    }
    return AXIS_Z;
}

void TTecZondeEff::calc_lightning_scatter_direction(axis_id axis, Vec *out) {
    switch (axis) {
    case AXIS_X: {
        f32 a, inv, q, p, b;
        inv = 1.0f / direction.x;
        p = direction.y;
        q = direction.z;
        a = 10.0f * rand_signed_unit();
        b = 10.0f * rand_signed_unit();
        out->y = a;
        out->z = b;
        out->x = inv * __fmadds(a, p, b * q);
        normalize_vector_safe(out);
        break;
    }
    case AXIS_Y: {
        f32 a, inv, q, p, b;
        inv = 1.0f / direction.y;
        p = direction.z;
        q = direction.x;
        a = 10.0f * rand_signed_unit();
        b = 10.0f * rand_signed_unit();
        out->z = a;
        out->x = b;
        out->y = inv * __fmadds(a, p, b * q);
        normalize_vector_safe(out);
        break;
    }
    case AXIS_Z: {
        f32 a, inv, q, p, b;
        inv = 1.0f / direction.z;
        p = direction.x;
        q = direction.y;
        a = 10.0f * rand_signed_unit();
        b = 10.0f * rand_signed_unit();
        out->x = a;
        out->y = b;
        out->z = inv * __fmadds(a, p, b * q);
        normalize_vector_safe(out);
        break;
    }
    }
}

s32 TTecZondeEff::project_lightning_points(Vec *out, f32 *strip_widths, f32 *strip_heights) {
    f32 sy0 = screen_projection.distance;
    f32 sx0 = screen_projection.distance * (480.0f / (480.0f * screen_projection.width));
    f32 cx = screen_projection.center_x;
    f32 cy = screen_projection.center_y;
    s32 i;
    for (i = 0; i < point_count; i++) {
        Vec v;
        f32 w;
        f32 sx;
        f32 sy;
        matrix_mult_vec(0, &points[i], &v);
        if (v.z >= 1.0f) {
            scale = scale;
            v.z = 1.0f;
        }
        w = 1.0f / (-v.z);
        v.y = -v.y;
        sx = sx0 * w;
        sy = sy0 * w;
        out[i].x = __fmadds(v.x, sx, cx);
        out[i].y = __fmadds(v.y, sy, cy);
        out[i].z = w;
        strip_widths[i] = sx * scale;
        strip_heights[i] = 1.8f * sy;
    }
    return 1;
}

s32 TTecZondeEff::build_lightning_strip(NJS_TEXTURE_VTX *out, Vec *pts, f32 *widths, f32 *heights) {
    f32 px;
    f32 py;
    f32 pz;
    f32 nx;
    f32 ny;
    f32 dx;
    f32 dy;
    f32 v = 0.0f;
    f32 inv;
    f32 ox;
    f32 oy;
    f32 scale = 1.0f;
    u32 color;
    NJS_TEXTURE_VTX *o;
    Vec *p;
    s32 i;
    px = pts->x;
    py = pts->y;
    pz = pts->z;
    color = 0xFFFFFF | power;
    p = pts + 1;
    o = out;
    for (i = 0; i < (point_count - 1); i++) {
        ny = p->y;
        nx = p->x;
        dy = ny - py;
        dx = nx - px;
        if (__fmadds(dx, dx, dy * dy) == 0.0f) {
            return 0;
        }
        inv = 1.0f / newton_sqrtf(__fmadds(dx, dx, dy * dy));
        dx *= inv;
        dy *= inv;
        ox = scale * (dy * widths[i]);
        oy = scale * ((-dx) * heights[i]);
        o[0].x = px + ox;
        o[0].y = py + oy;
        o[0].w = pz;
        o[0].u = 0.0f;
        o[0].v = v;
        o[0].color = color;
        o[1].x = px - ox;
        o[1].y = py - oy;
        o[1].w = pz;
        o[1].u = 1.0f;
        o[1].v = v;
        v += 1.0f;
        o[1].color = color;
        o += 2;
        px = nx;
        py = ny;
        pz = p->z;
        p++;
    }
    ox = scale * (dy * widths[point_count - 1]);
    oy = scale * ((-dx) * heights[point_count - 1]);
    o[0].x = px + ox;
    o[0].y = py + oy;
    o[0].w = pz;
    o[0].u = 0.0f;
    o[0].v = v;
    o[0].color = color;
    o[1].x = px - ox;
    o[1].y = py - oy;
    o[1].w = pz;
    o[1].u = 1.0f;
    o[1].v = v;
    o[1].color = color;
    return 1;
}

TTecZondeEffSub::TTecZondeEffSub(Vec *hit_pos, Vec *source_pos, TObject *parent, s32 effect_id) : TObject(parent) {
    VecCopy(&m_hit_pos, hit_pos);
    VecCopy(&m_source_pos, source_pos);
    m_effect_id = effect_id;
    m_timer = 0;
    spawn_particle_effect_with_flags(&m_hit_pos, m_effect_id, PARTICLE_FLAG_ANY_DISTANCE);
}

TTecZondeEffSub::~TTecZondeEffSub() {}

void TTecZondeEffSub::run_task() {
    m_timer += 1;
    if (m_timer >= 70) {
        queue_destruction();
    }
}
