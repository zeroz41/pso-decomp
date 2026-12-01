#pragma defer_codegen on
#include "pso/boss/derolle/TObjBoss2Dust.h"
#include "pso/boss/derolle/Boss2CommonResource.h"
#include "pso/system/vector.h"
#include "pso/system/TrailStrip.h"
#include "pso/system/MatrixStack.h"
#include "pso/boss/derolle/TObjBoss2DustCtrl.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/math/MatrixTransforms.h"
#include "pso/math/MatrixVector.h"
#include "pso/system/MatrixStack.h"
#include "types.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/MatrixOps.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/math/AngleLookup.h"
#include "pso/render/DebugFont.h"
#include "pso/boss/derolle/RandomAngle.h"
#include "pso/math/AngleUnits.h"
#include "pso/system/ArrayCount.h"

Vec boss2_dust_points[6];
s32 boss2_dust_rotation_table[20];
TrailStripVertex boss2_dust_output_table[60];
s32 boss2_dust_random_angles[10];
s32 TObjBoss2DustCtrl_dust_counter;

#pragma push
#pragma readonly_strings on
const char *TObjBoss2DustCtrl::name = "TObjBoss2DustCtrl";
const char *TObjBoss2Dust::name = "TObjBoss2Dust";
#pragma pop

void TObjBoss2DustCtrl::init_strips() {
    s32 i;
    s32 j;

    for (i = 0; i < ARRAY_COUNT(boss2_dust_points); i++) {
        int a = (int)(10922.667f * (f32)i);
        f32 sine = sin_table_lookup(a);
        boss2_dust_points[i].x = 0.7f * sine;
        boss2_dust_points[i].y = 0.083333336f * (f32)i;
        boss2_dust_points[i].z = 0.7f * cos_table_lookup(a);
    }
    {
        s32 *p = boss2_dust_rotation_table;
        for (i = 0; i < ARRAY_COUNT(boss2_dust_rotation_table); i++) {
            *p++ = random_angle();
        }
    }
    {
        TrailStripVertex *o = boss2_dust_output_table;
        for (i = 0; i < ARRAY_COUNT(boss2_dust_output_table); i++) {
            o->x = 0.0f;
            o->y = 0.0f;
            o->z = 0.0f;
            o->color = 0xFF709070;
            o++;
        }
    }
    for (j = 0; j < ARRAY_COUNT(boss2_dust_random_angles); j++) {
        boss2_dust_random_angles[j] = random_angle();
    }
    TObjBoss2DustCtrl_dust_counter = 0;
}

void TObjBoss2DustCtrl::free_strips() {}

void TObjBoss2DustCtrl::create() {
    new TObjBoss2DustCtrl(tl_05);
}

TObjBoss2DustCtrl::TObjBoss2DustCtrl(TObject *parent) : TObject(parent) {
    m_name = TObjBoss2DustCtrl::name;
}

TObjBoss2DustCtrl::~TObjBoss2DustCtrl() {}

#pragma push
#pragma opt_propagation off
void TObjBoss2DustCtrl::run_task() {
    s32 *ang;
    TrailStripVertex *out;
    s32 *rot;
    s32 i;
    s32 j;

    rot = boss2_dust_rotation_table;
    out = boss2_dust_output_table;
    push_matrix();
    ang = boss2_dust_random_angles;
    for (i = 0; i < ARRAY_COUNT(boss2_dust_random_angles); i++) {
        set_matrix_identity(0);
        translate_matrix(0, 0.0f, 6.0f * sin_table_lookup(ang[i]), 0.0f);
        {
            s32 a = ang[i];
            s32 r;
            *rot += ANGLE_DEGREES(27);
            r = *rot++;
            ang[i] = a + 0x800;
            rotate_matrix_x(0, r);
        }
        *rot += 0x555;
        rotate_matrix_x(0, *rot++);
        for (j = 0; j < ARRAY_COUNT(boss2_dust_points); j++) {
            matrix_mult_vec(0, &boss2_dust_points[j], (Vec *)out++);
        }
    }
    pop_matrix();
}
#pragma pop

s32 TObjBoss2DustCtrl::next_strip_slot() {
    s32 slot = TObjBoss2DustCtrl_dust_counter;
    TObjBoss2DustCtrl_dust_counter = slot + 1;
    if (slot + 1 >= 10) {
        TObjBoss2DustCtrl_dust_counter = 0;
    }
    return slot;
}

void boss2_dust_draw_at(const Vec *position, s32 slot) {
    end_effect_render();
    push_matrix();
    post_translate_matrix(&position->x);
    draw_trail_strip(&boss2_dust_output_table[slot * 6], 6, 0);
    pop_matrix();
}

TObjBoss2Dust::TObjBoss2Dust(TObject *parent, const Vec *position) : TObject(parent) {
    m_name = TObjBoss2Dust::name;
    VecCopy(&this->position, position);
    ticks = 0;
    strip_slot = TObjBoss2DustCtrl::next_strip_slot();
}

TObjBoss2Dust::~TObjBoss2Dust() {}

void TObjBoss2Dust::run_task() {
    position.z -= boss2_tunnel_max_scroll_speed;
    ticks++;
    if (ticks >= 90) {
        queue_destruction();
    }
}

void TObjBoss2Dust::render() { boss2_dust_draw_at(&position, strip_slot); }

void init_boss2_tunnel(void) { load_boss2_common_resource(); TObjBoss2Tunnel::clear_target_flags(); TObjBoss2DustCtrl::init_strips(); }

void create_boss2_tunnel(void) { TObjBoss2Tunnel::create(); TObjBoss2Tunnel::create_parent_object(); TObjBoss2DustCtrl::create(); }

void free_boss2_tunnel(void) { TObjBoss2DustCtrl::free_strips(); TObjBoss2Tunnel::free_state(); free_boss2_common_resource(); }
