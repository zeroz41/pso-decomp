#include "types.h"
#include "pso/system/BmlAccessors.h"
#include "pso/system/BmlResource.h"
#include "pso/boss/olgaflow/TBoss6PlotFalz.h"
#include <ginja/ChunkModelDraw.h>
#include <ginja/MatrixStack.h>
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TObject.h"
#include "pso/map/TObjMapCsn.h"
#include "pso/system/vector.h"
#include "pso/boss/olgaflow/TBoss6Demo15_TYPE2_WAIT.h"
#include "pso/boss/olgaflow/TBoss6Type1.h"
#include <ginja/AngleLookup.h>
#include <ginja/MatrixVector.h>
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixStack.h>
#include "pso/network/TLobby.h"
#include "pso/system/SoundEffect.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/ui/hud/TNowLoading.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "AngleUnits.h"
#include "ArrayCount.h"
#include "fused.h"

const char *TBoss6Demo15_TYPE2_WAIT::class_name = "TBoss6Demo15_TYPE2_WAIT";

static const Vec wait_demo_parts_origin = { -10000.0f, 0.0f, 0.0f };
static const WaitDemoCsnEntry wait_demo_csn_entries[10] = {
    { { -10010.0f, 0.0f, -30.0f }, { 145.0f, 100.0f, 80.0f }, 0 },
    { { -10040.0f, 0.0f, 50.0f }, { 110.0f, 75.0f, 100.0f }, 0 },
    { { -10095.0f, 0.0f, -35.0f }, { 80.0f, 15.0f, 15.0f }, 0xD800 },
    { { -10000.0f, 0.0f, -125.0f }, { 30.0f, 10.0f, 150.0f }, 0xEE00 },
    { { -9958.0f, 0.0f, -95.0f }, { 15.0f, 10.0f, 50.0f }, 0 },
    { { -9930.0f, 0.0f, -37.0f }, { 38.0f, 40.0f, 100.0f }, 0xEE00 },
    { { -9982.0f, 0.0f, 125.0f }, { 17.0f, 10.0f, 75.0f }, 0xFA00 },
    { { -9958.0f, 0.0f, 140.0f }, { 45.0f, 10.0f, 5.0f }, 0x1000 },
    { { -10005.0f, 0.0f, 137.0f }, { 45.0f, 10.0f, 5.0f }, 0xDC00 },
    { { -10112.0f, 0.0f, 125.0f }, { 20.0f, 10.0f, 120.0f }, 0xF2C0 },
};
static const Vec wait_demo_orbit_center = { -10000.0f, 0.0f, 0.0f };

__declspec(section ".data") s32 wait_demo_part_motion_ids[2] = { 31, 33 };

TBoss6Demo15_TYPE2_WAIT *TBoss6Demo15_TYPE2_WAIT::alloc(TBoss6PlotFalz *plot) {
    return new TBoss6Demo15_TYPE2_WAIT(plot);
}

#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off

TBoss6Demo15_TYPE2_WAIT::TBoss6Demo15_TYPE2_WAIT(TBoss6PlotFalz *plot) : TObject(plot) {
    s32 id;
    BmlResource *bml;
    s32 i;
    m_name = TBoss6Demo15_TYPE2_WAIT::class_name;
    this->plot = plot;
    bml = TBoss6PlotFalz::get_scene_archive();
    for (i = 0; i < 2; i++) {
        {
            s32 t = boss6_type1_part_model_ids[i];
            id = t;
            parts[i].model = get_bml_model(bml, t);
        }
        parts[i].texlist = get_bml_texlist(bml, id);
        parts[i].motion = get_bml_motion(bml, wait_demo_part_motion_ids[i]);
    }
    create_csn_objects();
    reset_orbit();
    update_orbit_position();
    VecCopy(&prev_position, &position);
    emitter = create_particle_emitter(&position, 549);
    if (emitter != NULL) {
        emitter->set_flags(PARTICLE_FLAG_ANY_DISTANCE);
    }
    player_near = 0;
}

#pragma pop

TBoss6Demo15_TYPE2_WAIT::~TBoss6Demo15_TYPE2_WAIT() {
    if (emitter != NULL) {
        TParticleCtrl::release(emitter);
        emitter = NULL;
    }
    destroy_csn_objects();
}

void TBoss6Demo15_TYPE2_WAIT::run_task() {
    if (TObjEneDD::query_teammate_state() == 0) {
        advance_offset();
        VecCopy(&prev_position, &position);
        update_orbit_position();
        if (emitter != NULL) {
            emitter->set_position(&position);
        }
        check_any_player_near();
        play_persistent_sound(0x4003A126, this, &position, 0, 0);
        if (plot->get_scene_state() != TBoss6PlotFalz::STATE_DEMO_WAIT_T2) {
            queue_destruction();
        }
    }
}

void TBoss6Demo15_TYPE2_WAIT::render() {
    draw_parts();
}

void TBoss6Demo15_TYPE2_WAIT::create_csn_objects() {
    ObjectSetData set;
    s32 i;
    s32 j;
    for (j = 0; j < ARRAY_COUNT(csn_objects); j++) {
        csn_objects[j] = NULL;
    }
    set.set_params[0] = 2;
    set.set_params[1] = 0;
    for (i = 0; i < ARRAY_COUNT(wait_demo_csn_entries); i++) {
        const WaitDemoCsnEntry *e = &wait_demo_csn_entries[i];
        VecCopy(&set.position, &e->position);
        set.rotation[0] = 0;
        set.rotation[1] = e->rotation_y;
        set.rotation[2] = 0;
        VecCopy(&set.scale, &e->scale);
        csn_objects[i] = static_cast<TObjMapCsn *>(TObjMapCsn::create(&set));
    }
}

void TBoss6Demo15_TYPE2_WAIT::destroy_csn_objects() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(csn_objects); i++) {
        if (csn_objects[i] != NULL) {
            csn_objects[i]->queue_destruction();
            csn_objects[i] = NULL;
        }
    }
}

void TBoss6Demo15_TYPE2_WAIT::check_any_player_near() {
    Vec v;
    s32 n;
    s32 i;
    TObjPlayer *p;
    player_near = 0;
    n = TLobby::get_game_mode();
    for (i = 0; i < n; i++) {
        p = TObjPlayer::get_player_data(i);
        if (TBoss6PlotFalz::is_active(p)) {
            VecCopy(&v, &position);
            subtract_vector(&v, &p->position);
            v.y = 0.0f;
            if (vector_length(&v) <= 25.0f) {
                player_near = 1;
                return;
            }
        }
    }
}

void TBoss6Demo15_TYPE2_WAIT::reset_orbit() {
    orbit_angle = ANGLE_DEGREES(135);
    radius_phase = 0;
}

void TBoss6Demo15_TYPE2_WAIT::advance_offset() {
    orbit_angle += 54.613335f;
    radius_phase += 873.81335f;
}

#pragma fp_contract on

void TBoss6Demo15_TYPE2_WAIT::update_orbit_position() {
    f32 radius = FUSED_MUL_ADD(40.0f, sin_table_lookup(radius_phase), 230.0f);
    f32 s = sin_table_lookup(orbit_angle);
    f32 c = cos_table_lookup(orbit_angle);
    VecCopy(&position, &wait_demo_orbit_center);
    position.x = __fmadds(s, radius, position.x);
    position.z = __fmadds(c, radius, position.z);
    position.y += 20.0f;
}

#pragma fp_contract reset

s32 TBoss6Demo15_TYPE2_WAIT::get_plot_state() {
    return player_near;
}

void TBoss6Demo15_TYPE2_WAIT::draw_parts() {
    s32 i;
    push_matrix();
    set_motion_packed_rotation();
    post_translate_matrix(&wait_demo_parts_origin.x);
    for (i = 0; i < 2; i++) {
        set_texture_list(parts[i].texlist);
        draw_model_motion(parts[i].model, parts[i].motion, 0.0f);
    }
    clear_motion_packed_rotation();
    pop_matrix();
}
