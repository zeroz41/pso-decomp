// The De Rol Le breakup effects: TBoss2BreakParts_Mask (the pieces TBoss2DeRolLe spawns), TBoss2BreakParts_Shell (the pieces
// TBoss2Joint spawns), their base TBoss2BreakParts_Base and the breakup models they start from.
#include "types.h"
#include <ginja/MatrixStack.h>
#include "pso/boss/derolle/TBoss2BreakParts_Base.h"
#include "pso/boss/derolle/RandomAngle.h"
#include "pso/boss/dragon/TObjBoss1MokoHill.h"
#include "pso/system/vector.h"
#include "pso/effect/TBreakUpMdl.h"
#include "pso/boss/derolle/TObjBoss2CeilJunk.h"
#include <ginja/TextureState.h>
#include <ginja/ChunkMaterialState.h>
#include <ginja/ProjectedStripDraw.h>
#include "pso/boss/derolle/TBoss2DeRolLe.h"
#include "pso/system/BmlResource.h"
#include "pso/system/NinjaTypes.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/object/ambient/TObjLight.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixStack.h>
#include <ginja/MatrixVector.h>
#include "pso/render/model_render_state.h"
#include <ginja/DebugFont.h>
#include "ArrayCount.h"

extern const f32 breakup_unit;
extern const f32 breakup_zero;
extern const f32 breakup_bounce_factor;
extern const f32 breakup_rise_speed_min;
extern const f32 breakup_rise_speed_max;
extern const f32 breakup_back_speed_max;
extern const f32 breakup_spin_max;
extern const f32 breakup_spread_scale;
extern const f32 breakup_gravity;
extern const f32 breakup_fade_step;
extern const f32 breakup_floor_height;

TBreakUpMdlInfo *joint_breakup_model;
TBreakUpMdlInfo *body_breakup_model;
f32 boss2_breakup_water_level = boss2_water_level;

#pragma push
#pragma opt_common_subs off

s32 TBoss2BreakParts_Base::move_piece(BreakupPiece *piece) {
    f32 vel_y;
    f32 pos_y;
    f32 x;
    f32 z;
    s32 state;
    s32 spin;
    s32 sank = 0;
    state = piece->state;
    spin = piece->spin;
    switch (state) {
    case BreakupPiece::STATE_FALLING:
        piece->vel.y = (piece->vel.y - breakup_gravity);
        vec3_add_to(&piece->pos, &piece->vel);
        vel_y = piece->vel.y;
        if (vel_y < breakup_zero) {
            pos_y = piece->pos.y;
            if (pos_y < breakup_floor_height) {
                x = piece->pos.x;
                z = piece->pos.z;
                if ((x <= boss2_platform_max) && (x >= boss2_platform_min) && (z <= 76.0f) && (z >= -75.0f)) {
                    piece->vel.y = (vel_y * breakup_bounce_factor);
                    piece->state = BreakupPiece::STATE_FADING;
                } else if (pos_y < boss2_water_level) {
                    sank = 1;
                    piece->state = BreakupPiece::STATE_SINKING;
                }
            }
        }
        piece->ang_x = (piece->ang_x + spin);
        piece->ang_z = (piece->ang_z + (spin * 2));
        break;
    case BreakupPiece::STATE_FADING:
        piece->vel.y = (piece->vel.y - breakup_gravity);
        vec3_add_to(&piece->pos, &piece->vel);
        piece->alpha = (piece->alpha - breakup_fade_step);
        if (piece->alpha < breakup_zero) {
            piece->alpha = breakup_zero;
            piece->state = BreakupPiece::STATE_DONE;
        }
        piece->ang_x = (piece->ang_x + spin);
        piece->ang_z = (piece->ang_z + (spin * 2));
        break;
    case BreakupPiece::STATE_SINKING:
        piece->pos.y = __fmadds(breakup_gravity, piece->vel.y, piece->pos.y);
        piece->pos.z = (piece->pos.z + piece->vel.z);
        break;
    }
    return sank;
}

#pragma pop

void TBoss2BreakParts_Base::scale_piece_positions(TBreakUpMdlInfo *model, s32 n) {
    s32 i;
    push_matrix();
    set_matrix_identity(0);
    scale_matrix(0, boss2_model_scale, boss2_model_scale, boss2_model_scale);
    for (i = 0; i < n; i++) {
        rotate_vector_by_matrix(0, &model->m_records[i].pos, &model->m_records[i].pos);
    }
    pop_matrix();
}

void TBoss2BreakParts_Base::spread_piece_velocities(TBreakUpMdlInfo *model, s32 n) {
    s32 i;
    push_matrix();
    set_matrix_identity(0);
    scale_matrix(0, breakup_spread_scale, breakup_zero, breakup_spread_scale);
    for (i = 0; i < n; i++) {
        rotate_vector_by_matrix(0, &model->m_records[i].vel, &model->m_records[i].vel);
    }
    pop_matrix();
}

TBoss2BreakParts_Base::TBoss2BreakParts_Base(TObject *parent) : TObject(parent) {
    m_frames = 0;
}

TBoss2BreakParts_Base::~TBoss2BreakParts_Base() {}

void TBoss2BreakParts_Shell::create_model() {
    TBreakUpMdlInfo *model = new TBreakUpMdlInfo(TBoss2DeRolLe_Define::model_archive->models[6].model);
    joint_breakup_model = model;
    scale_piece_positions(model, 19);
    spread_piece_velocities(joint_breakup_model, 19);
}

void TBoss2BreakParts_Shell::free_model() {
    delete joint_breakup_model;
    joint_breakup_model = NULL;
}

TBoss2BreakParts_Shell::TBoss2BreakParts_Shell(TObject *parent, const Vec *pos) : TBoss2BreakParts_Base(parent) {
    f32 alpha;
    f32 spin_max = breakup_spin_max;
    BreakupPiece *p;
    Vec *v;
    s32 i;
    alpha = breakup_unit;
    for (i = 0, p = m_pieces; i < 19; i++, p++) {
        VecCopy(&p->pos, pos);
        vec3_add_to(&p->pos, &joint_breakup_model->m_records[i].pos);
        v = &p->vel;
        VecCopy(v, &joint_breakup_model->m_records[i].vel);
        v->y = random_range(breakup_rise_speed_min, breakup_rise_speed_max);
        v->z -= random_range(breakup_unit, breakup_back_speed_max);
        p->ang_x = random_angle();
        p->spin = (s32)(spin_max * rand_signed_unit());
        p->ang_z = random_angle();
        p->state = BreakupPiece::STATE_FALLING;
        p->alpha = alpha;
    }
}

TBoss2BreakParts_Shell::~TBoss2BreakParts_Shell() {}

void TBoss2BreakParts_Shell::run_task() {
    BreakupPiece *piece;
    s32 i;
    m_frames += 1;
    if (m_frames >= 160) {
        queue_destruction();
        return;
    }
    i = 0;
    do {
        piece = &m_pieces[i];
        if (move_piece(piece) != 0) {
            if ((i % 2) == 0) {
                TObjBoss2CeilJunk::create_particle(&piece->pos, 369);
            }
        }
        i += 1;
    } while (i < ARRAY_COUNT(m_pieces));
}

void TBoss2BreakParts_Shell::render() {
    BmlModelEntry *models = TBoss2DeRolLe_Define::model_archive->models;
    NJS_OBJECT *mdl = models[6].model;
    NJS_ARGB color = { 1.0f, 1.0f, 1.0f, 1.0f };
    NJS_OBJECT *node = mdl->child;
    Vec scale = { 0.0f, 0.0f, 0.0f };
    BreakupPiece *p = m_pieces;
    s32 i;

    scale.x = boss2_model_scale;
    scale.y = boss2_model_scale;
    scale.z = boss2_model_scale;
    set_texture_list(models[2].texlist);
    for (i = 0; i < 19; i++) {
        push_matrix();
        post_translate_matrix(&p->pos.x);
        rotate_matrix_by_node_angles(&p->ang_x, 0);
        scale_current_matrix(&scale.x);
        switch (p->state) {
        case BreakupPiece::STATE_FALLING:
        case BreakupPiece::STATE_SINKING:
            draw_chunk_model(node->model);
            break;
        case BreakupPiece::STATE_FADING:
            saved_model_render_flags = model_render_flags;
            model_render_flags |= 0x8810;
            color.a = p->alpha;
            set_constant_material(&color);
            set_chunk_material_override_pair(NJD_FST_MASK, NJD_FST_UA);
            set_chunk_blend(0x2500);
            draw_chunk_model(node->model);
            set_chunk_material_override_pair(NJD_FST_MASK, 0);
            model_render_flags = saved_model_render_flags;
            break;
        }
        pop_matrix();
        node = node->sibling;
        p++;
    }
    current_scene_light->debug_scene_light_hook();
}

void TBoss2BreakParts_Mask::create_model() {
    TBreakUpMdlInfo *model = new TBreakUpMdlInfo(TBoss2DeRolLe_Define::model_archive->models[5].model);
    body_breakup_model = model;
    spread_piece_velocities(model, 28);
}

void TBoss2BreakParts_Mask::free_model() {
    delete body_breakup_model;
    body_breakup_model = NULL;
}

TBoss2BreakParts_Mask::TBoss2BreakParts_Mask(TObject *parent, const f32 (*matrix)[4]) : TBoss2BreakParts_Base(parent) {
    BreakupPiece *p = m_pieces;
    s32 i;
    Vec *v;
    m_matrix = matrix;
    push_matrix();
    set_matrix_identity(0);
    ::concat_matrix(NULL, m_matrix);
    v = &m_origin;
    v->x = breakup_zero;
    v->y = breakup_zero;
    v->z = breakup_zero;
    matrix_mult_vec(NULL, v, v);
    for (i = 0; i < 28; i++, p++) {
        matrix_mult_vec(NULL, &body_breakup_model->m_records[i].pos, &p->pos);
        rotate_vector_by_matrix(0, &body_breakup_model->m_records[i].vel, &p->vel);
        p->vel.y = random_range(breakup_rise_speed_min, breakup_rise_speed_max);
        p->vel.z -= random_range(breakup_unit, breakup_back_speed_max);
        p->ang_x = 0;
        p->spin = (s32)(breakup_spin_max * rand_signed_unit());
        p->ang_z = 0;
        p->state = BreakupPiece::STATE_FALLING;
        p->alpha = breakup_unit;
    }
    pop_matrix();
}

TBoss2BreakParts_Mask::~TBoss2BreakParts_Mask() {}

void TBoss2BreakParts_Mask::run_task() {
    BreakupPiece *piece;
    s32 i;
    m_frames += 1;
    if (m_frames >= 160) {
        queue_destruction();
        return;
    }
    i = 0;
    do {
        piece = &m_pieces[i];
        if (move_piece(piece) != 0) {
            if ((i % 2) == 0) {
                TObjBoss2CeilJunk::create_particle(&piece->pos, 368);
            }
        }
        i += 1;
    } while (i < ARRAY_COUNT(m_pieces));
}

void TBoss2BreakParts_Mask::render() {
    NJS_OBJECT *n;
    BreakupPiece *p = m_pieces;
    s32 i;
    BmlModelEntry *models;
    NJS_OBJECT *mesh;
    models = TBoss2DeRolLe_Define::model_archive->models;
    mesh = models[5].model;
    {
        NJS_ARGB c = { 1.0f, 1.0f, 1.0f, 1.0f };
        n = mesh->child;
        set_texture_list(models[2].texlist);
        push_matrix();
        for (i = 0; i < 28; i++, n = n->sibling, p++) {
            push_matrix();
            post_translate_matrix(&p->pos.x);
            rotate_matrix_z(0, p->ang_z);
            rotate_matrix_x(0, p->ang_x);
            translate_matrix(0, -m_origin.x, -m_origin.y, -m_origin.z);
            ::concat_matrix(NULL, m_matrix);
            switch (p->state) {
            case BreakupPiece::STATE_FALLING:
            case BreakupPiece::STATE_SINKING:
                draw_chunk_model(n->model);
                break;
            case BreakupPiece::STATE_FADING:
                saved_model_render_flags = model_render_flags;
                model_render_flags = saved_model_render_flags | 0x8810;
                c.a = p->alpha;
                set_constant_material(&c);
                set_chunk_material_override_pair(NJD_FST_MASK, NJD_FST_UA);
                set_chunk_blend(0x2500);
                draw_chunk_model(n->model);
                set_chunk_material_override_pair(NJD_FST_MASK, 0);
                model_render_flags = saved_model_render_flags;
                break;
            }
            pop_matrix();
        }
    }
    pop_matrix();
    current_scene_light->debug_scene_light_hook();
}

extern const f32 breakup_unit = 1.0f;
extern const f32 breakup_zero = 0.0f;
extern const f32 breakup_bounce_factor = -0.8f;
extern const f32 breakup_rise_speed_min = 2.0f;
extern const f32 breakup_rise_speed_max = 6.0f;
extern const f32 breakup_back_speed_max = 5.0f;
extern const f32 breakup_spin_max = 3400.0f;
extern const f32 random_unit_scale = (1.0f / 32768.0f);
extern const f32 random_angle_range = 65536.0f;
extern const f32 breakup_spread_scale = 1.1f;
extern const f32 breakup_gravity = 0.2f;
extern const f32 breakup_fade_step = 0.05f;
extern const f32 boss2_water_level = -10.0f;
extern const f32 boss2_tunnel_splash_y = -5.0f;
extern const f32 boss2_model_scale = 2.0f;
extern const f32 breakup_floor_height = 1.15f;
extern const f32 boss2_platform_max = 76.0f;
extern const f32 boss2_platform_min = -75.0f;
