#include "pso/enemy/EnemyPlacement.h"
#include "pso/enemy/EnemyMovement.h"
#include "pso/enemy/darkgunner/DarkGunner.h"
#include "pso/system/BmlAccessors.h"
#include "pso/object/base/EntityId.h"
#include "pso/enemy/EnemyRtIndex.h"
#include "pso/object/base/ActorStatusFlags.h"

#define TOBJECT_OUT_OF_LINE_HELPERS
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/npc/NpcAnimationBinding.h"

#include "pso/effect/enemy/TEneEffHamon.h"

#include <ginja/ChunkMaterialState.h>

#include "types.h"

#include "pso/enemy/darkgunner/TObjEneDarkGunnerShot.h"

#include "pso/render/NinjaUtil.h"

#include "pso/object/base/TObjChara.h"

#include "pso/enemy/darkgunner/TObjEneDarkGunCenter.h"

#include "pso/player/TObjPlayer.h"

#include "pso/enemy/TObjEnemyCustom.h"

#include "pso/enemy/TObjEnemy.h"

#include "pso/object/base/TObjMotion.h"

#include "pso/enemy/darkgunner/TObjEneDarkGunner.h"

#include <ginja/MatrixReflect.h>

#include "pso/system/SoundEffect.h"

#include <ginja/MatrixTransforms.h>

#include <ginja/AngleLookup.h>

#include <stdlib.h>

#include "pso/render/render_util.h"

#include <ginja/ProjectedStripDraw.h>

#include <ginja/MatrixStack.h>

#include "pso/map/CsnQuery.h"

#include "pso/system/task/TObject.h"

#include "pso/system/vector.h"

#include "pso/render/MaterialShadeFade.h"

#include "pso/boss/volopt/TBoss3Volopt.h"

#include "pso/enemy/lappy/TObjEneLappy.h"

#include "pso/enemy/panarms/TObjEnePanarms.h"

#include "pso/network/TLobby.h"

#include "pso/ui/hud/TNowLoading.h"

#include <ginja/TextureState.h>

#include "pso/enemy/gyaranzo/TObjGyaranzoMissile.h"

#include "pso/render/psoLoadTexture.h"

#include "pso/enemy/saver/SaverLifecycle.h"

#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"

#include "pso/render/MaterialColorFade.h"

#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/effect/enemy/TeneFakeTecThunderEff.h"
#include "pso/object/TObjControl.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/render/GinjaUvScroll.h"
#include <ginja/MatrixOps.h>
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/player/PlayerCommands.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/object/base/ActorCollision.h"
#include <ginja/DebugFont.h>
#include <ginja/MatrixVector.h>
#include <ginja/MatrixStack.h>
#include "pso/render/model_render_state.h"
#include "pso/system/task/TMainTask.h"
#include "pso/object/TDeadSpot.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/enemy/saver/TObjEneSaver.h"
#include "AngleUnits.h"
#include "ArrayCount.h"

extern "C" {
player_stats *dark_gunner_base_params_by_variant[1];

AttackParams *dark_gunner_attack_params_by_variant[1];

ActorParamBlock *dark_gunner_resistance_params_by_variant[1];

const char *bm_ene_darkgunner_model_names[5] = {
    "re5_b_cly_cy_line.nj", "re5_b_gunner_body.nj", "re5_b_rcly_cy_line.nj", "shockwave.nj", NULL,
};

const char *bm_ene_darkgunner_motion_names[15] = {
    "attack_re5_b_body.njm",   "await_re5_b_body.njm",   "damage2_re5_b_body.njm",
    "damage_re5_b_body.njm",   "die_re5_b_body.njm",     "drop_re5_b_body.njm",
    "duckdame_re5_b_body.njm", "duckdie_re5_b_body.njm", "duckroop_re5_b_body.njm",
    "duckwake_re5_b_body.njm", "duck_re5_b_body.njm",    "move_re5_b_body.njm",
    "pullback_re5_b_body.njm", "wait_re5_b_body.njm",    NULL,
};

BmlResourceDescriptor bm_ene_darkgunner_resource_descriptor = {
    "bm_ene_darkgunner.bml", bm_ene_darkgunner_model_names, bm_ene_darkgunner_motion_names, 4, 14,
};

// By action: 0 wait, 1 move, 2 drop, 3 attack, 4 await, 5 damage, 6 damage2, 7 die,
// 8 duck, 9 duckdame, 10 duckdie, 11 duckroop, 12 duckwake, 13 pullback.
TObjMotionAction dark_gunner_action_table[14] = {
    { MOTION_MODE_LOOP, 0, 13, 1.0f, 0 },    { MOTION_MODE_CHAIN, 0, 11, 0.8f, 0x1 },
    { MOTION_MODE_CHAIN, 0, 5, 0.6f, 0x1 },  { MOTION_MODE_CHAIN, 4, 0, 0.8f, 0x4 },
    { MOTION_MODE_LOOP, 4, 1, 1.0f, 0x4 },   { MOTION_MODE_CHAIN, 0, 3, 0.7f, 0x8 },
    { MOTION_MODE_CHAIN, 0, 2, 0.7f, 0x8 },  { MOTION_MODE_ONCE, 7, 4, 0.7f, 0x10 },
    { MOTION_MODE_CHAIN, 11, 10, 0.7f, 0 },  { MOTION_MODE_CHAIN, 12, 6, 0.6f, 0x8 },
    { MOTION_MODE_ONCE, 10, 7, 0.5f, 0x10 }, { MOTION_MODE_LOOP, 11, 8, 0.7f, 0 },
    { MOTION_MODE_CHAIN, 0, 9, 0.6f, 0 },    { MOTION_MODE_CHAIN, 0, 12, 0.7f, 0x4 },
};

const char *dark_gunner_class_name = "TObjEneDarkGunner";

const NpcAnimationBinding dark_gunner_attack_binding_desc = { NULL, dark_gunner_action_table, 0, 1, 14 };

const NJS_ARGB dark_gunner_pulse_color = { 0.0f, 0.0f, 0.0f, 0.0f };

const Vec dark_gunner_shadow_scale = { 1.5f, 1.5f, 1.5f };

const HamonOffsets hamon_effect_offset_table = {
    { { -7.0f, -7.0f }, { -7.0f, 7.0f }, { 7.0f, -7.0f }, { 7.0f, 7.0f } }
};

const Vec dark_gunner_shadow_origin = { 0.0f, 0.0f, 0.0f };

EnemyMoveParams dark_gunner_movement_params[2] = {
    { 80.0f, 0.27777776f, 0x400, { 0x1E0000, 0, 1, 0 } },
    { 80.0f, 0.27777776f, 0x400, { 0x1E0000, 0, 1, 0 } },
};

// clang-format off
CollisionBody dark_gunner_collision_bodies[1] = {
    { { 0.0f, 3.5f, 0.0f }, 10.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on

__declspec(section ".data") NJS_ARGB dark_gunner_constant_material = { 0.0f, 0.0f, 0.0f, 0.0f };

Vec dark_gunner_child_local_offsets[4] = {
    { 0.0f, 10.0f, 2.0f },
    { 0.0f, 10.0f, -2.0f },
    { 2.0f, 10.0f, 0.0f },
    { -2.0f, 10.0f, 0.0f },
};

TObjEneDarkGunnerBehaviorParams *dark_gunner_behavior_params;

extern NJS_TEXLIST *dark_gunner_effect_resource;

extern NJS_TEXLIST *dark_gunner_cly_line_texlist;

extern NJS_TEXLIST *dark_gunner_rcly_line_texlist;

extern NJS_OBJECT *dark_gunner_shadow_chunk_object;

extern s32 dark_gunner_polygon_update_tick;

extern s16 *dark_gunner_body_child_polygons;

extern s16 *dark_gunner_cly_line_polygons;
}

#pragma push
#pragma dont_inline off
#pragma inline_depth(4)
extern "C" {
inline f32 max_f32(f32 a, f32 b) {
    if (a > b) {
        return a;
    }
    return b;
}

inline f32 min_f32(f32 a, f32 b) {
    if (a < b) {
        return a;
    }
    return b;
}

inline f32 max_f32_b(f32 a, f32 b) {
    if (a > b) {
        return a;
    }
    return b;
}
}

#pragma pop
f32 dark_gunner_shot_speed;

BmlResource *TObjEneDarkGunner::bml_resource; // bm_ene_darkgunner.bml

extern "C" {

NJS_TEXLIST *dark_gunner_effect_resource;

NJS_TEXLIST *dark_gunner_cly_line_texlist;

NJS_TEXLIST *dark_gunner_rcly_line_texlist;

NJS_OBJECT *dark_gunner_shadow_chunk_object;

s32 dark_gunner_polygon_update_tick;

s16 *dark_gunner_body_child_polygons;

s16 *dark_gunner_cly_line_polygons;

void TeneFakeTecThunderEff::set_cancel_flag() {
    active = 1;
}

void TeneFakeTecThunderEff::clear_counter() {
    active = 0;
}

void TObjEneDarkGunner::load_model_and_texlist(s32 index) {
    this->model = get_bml_model(TObjEneDarkGunner::bml_resource, index);
    this->texlist = get_bml_texlist(TObjEneDarkGunner::bml_resource, index);
}

int TObjEneDarkGunner::is_death_gunner() {
    return (behavior_flags >> 26) & 0x1;
}

s32 TObjEneDarkGunner::get_int_parameter(s32 index) {
    return dark_gunner_behavior_params->int_params[index];
}

f32 TObjEneDarkGunner::get_float_parameter(s32 index) {
    return dark_gunner_behavior_params->float_params[index];
}

void TObjEneDarkGunner::run_move_action() {}

void TObjEneDarkGunner::run_idle_action() {}

void TObjEneDarkGunner::refresh_target() {}

TObjEneDarkGunner::TObjEneDarkGunner(TObject *parent, EnemyPlacement *set_data) : TObjEnemyCustom(parent) {
    s32 i;

    m_name = dark_gunner_class_name;
    apply_set_data(set_data);
    initialize_enemy_photon_effect(this);
    variant = 0;
    set_param(RT_INDEX_DARK_GUNNER);
    add_target_attributes(TARGET_ATTRIBUTE_DARK);
    state36C = set_data->state;
    resetTimer = 15;
    timer = resetTimer;
    VecCopy(&prev_position, &position);
    VecCopy(&home_position, &position);
    VecCopy(&move_origin, &position);
    VecCopy(&move_destination, &position);
    load_model_and_texlist(1);
    motion_list = TObjEneDarkGunner::bml_resource->motions;
    action_table = dark_gunner_action_table;
    set_action_table(action_table);
    requested_action = 0;
    set_animation(requested_action);
    set_requested_action(requested_action);
    init_collision_body_parts(this, dark_gunner_collision_bodies, 1);
    movementParameters = dark_gunner_movement_params;
    bind_enemy_combat_stats(dark_gunner_base_params_by_variant[variant], dark_gunner_attack_params_by_variant[variant],
                            dark_gunner_resistance_params_by_variant[variant]);
    load_params();
    hp = hpmax;
    tp = tpmax;
    referenceHp = hp;
    update_prev_position();
    behavior_flags = 0x550000;
    set_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
    rotation.z = ANGLE_DEGREES(180);
    render_y_offset = 0.0f;
    hover_speed = 0.0f;
    hover_height = 0.0f;
    trail_emitter = NULL;
    glow_emitter = NULL;
    bodies->flags |= COLLISION_BODY_HIGH;
    bodies->flags &= ~COLLISION_BODY_LOW;
    pad_39e = 0;
    for (i = 0; i < ARRAY_COUNT(children); i++) {
        children[i] = NULL;
    }
    {
        NpcAnimationBinding atk = dark_gunner_attack_binding_desc;
        atk.motions = TObjEneDarkGunner::bml_resource->motions;
        TObjNpcEnemy::register_animated_chunk(0x19, TObjEneDarkGunner::bml_resource->models[1].model,
                                              TObjEneDarkGunner::bml_resource->models[1].texlist, &atk, 10.0f, 0.0f);
    }
}
}

TObjEneDarkGunner::~TObjEneDarkGunner() {
    s32 i;
    free_collision_body_parts(this);
    for (i = 0; i < ARRAY_COUNT(children); i++) {
        if (children[i] != NULL) {
            children[i]->queue_destruction();
        }
    }
    if (trail_emitter != NULL) {
        ((TObject *)trail_emitter)->queue_destruction();
    }
    if (glow_emitter != NULL) {
        ((TObject *)glow_emitter)->queue_destruction();
    }
}

void load_darkgunner_effect_resources() {
    s32 i;
    BmlResource *res = new BmlResource(1, &bm_ene_darkgunner_resource_descriptor, 0, 0, NULL);
    TObjEneDarkGunner::bml_resource = res;
    dark_gunner_shadow_chunk_object = get_bml_model(TObjEneDarkGunner::bml_resource, 0);
    dark_gunner_cly_line_texlist = get_bml_texlist(TObjEneDarkGunner::bml_resource, 0);
    dark_gunner_rcly_line_texlist = get_bml_texlist(TObjEneDarkGunner::bml_resource, 2);
    dark_gunner_body_child_polygons =
        get_bml_model(TObjEneDarkGunner::bml_resource, 1)->child->chunk_model->polygon_list;
    dark_gunner_cly_line_polygons = get_bml_model(TObjEneDarkGunner::bml_resource, 0)->chunk_model->polygon_list;
    init_fake_tec_texlist();
    TEneEffHamon::init_fish_effects();
    dark_gunner_effect_resource = LoadPvmFileTls("re5_b_gunner_body_pika.gvm");
    for (i = 0; i < 1; i++) {
        dark_gunner_base_params_by_variant[i] = register_boss(30 + i);
        dark_gunner_attack_params_by_variant[i] = dispatch_shared_handler_b(30 + i);
        dark_gunner_resistance_params_by_variant[i] = register_object(30 + i);
    }
    dark_gunner_behavior_params = (TObjEneDarkGunnerBehaviorParams *)dispatch_shared_handler_a(30);
}

void TObjEneDarkGunner::cleanup_effects() {
    if (TObjEneDarkGunner::bml_resource != NULL) {
        delete TObjEneDarkGunner::bml_resource;
        TObjEneDarkGunner::bml_resource = NULL;
    }
    if (dark_gunner_effect_resource != NULL) {
        free_if_valid(dark_gunner_effect_resource);
        dark_gunner_effect_resource = NULL;
    }
    reset_effect_count();
    TEneEffHamon::free_fish_effects();
}

void *TObjEneDarkGunner::create(EnemyPlacement *set_data) {
    return new TObjEneDarkGunner(tl_04, set_data);
}

#pragma push
#pragma dont_inline off
#pragma inline_depth(4)
extern "C" {

void TObjEneDarkGunner::run_task() {
    if (dark_gunner_polygon_update_tick != actor_frame_tick) {
        dark_gunner_polygon_update_tick = actor_frame_tick;
        scroll_chunk_plist_uvs(dark_gunner_body_child_polygons, 8, 0, 1);
        scroll_chunk_plist_uvs(dark_gunner_cly_line_polygons, 8, 0, 0);
    }
    if (check_demo_mode() == 1) {
        load_params();
        run_demo_task();
        return;
    }
    update_flag30_timer();
    if (is_actor_dead()) {
        run_death_reaction();
    } else if (was_hit()) {
        run_hit_reaction();
    } else if (test_actor_flags(ACTOR_FLAG_ATTACK_MISSED)) {
        run_miss_reaction();
    }
    update_attack_stat_status();
    update_defense_stat_status();
    if ((behavior_flags & 0x400000) && !test_actor_flags(ACTOR_STATUS_PARALYSIS | ACTOR_STATUS_FREEZE)) {
        s32 phase = material_phase;
        material_phase = phase + 2048;
        bodies->defense = get_int_parameter(2);
    } else {
        bodies->defense = 0.0f;
    }
    if ((behavior_flags & 0x800000) && !test_actor_flags(ACTOR_STATUS_PARALYSIS | ACTOR_STATUS_FREEZE)) {
        if (glow_emitter == NULL) {
            glow_emitter = create_particle_emitter(&body_center, 219);
        } else {
            glow_emitter->set_position(&body_center);
        }
    } else if (glow_emitter != NULL) {
        ((TObject *)glow_emitter)->queue_destruction();
        glow_emitter = NULL;
    }
    if ((behavior_flags & 0x200000) && !test_actor_flags(ACTOR_STATUS_PARALYSIS | ACTOR_STATUS_FREEZE)) {
        if (trail_emitter == NULL) {
            if (is_death_gunner()) {
                trail_emitter = create_particle_emitter(&shadow_pos, 217);
            } else {
                trail_emitter = create_particle_emitter(&shadow_pos, 212);
            }
        } else {
            trail_emitter->set_position(&shadow_pos);
        }
    } else if (trail_emitter != NULL) {
        ((TObject *)trail_emitter)->queue_destruction();
        trail_emitter = NULL;
    }
    if (update_action_hold_status() != 0 || update_shock_clock() != 0 || update_movement_status() != 0) {
        submit_cursor_candidate(this, -1);
        minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
        return;
    }
    if (mode != next_action) {
        if ((s32)state != ENEMY_CUSTOM_STATE_LEAVE) {
            state = ENEMY_CUSTOM_STATE_LEAVE;
            update_state();
        }
        mode = next_action;
        state = ENEMY_CUSTOM_STATE_ENTER;
    }
    update_state();
    update_prev_position();
    body_center.y += render_y_offset;
    VecCopy(&center, &shadow_pos);
    if (behavior_flags & 0x80000) {
        render_y_offset = min_f32(0.5f + render_y_offset, 10.0f);
    } else {
        render_y_offset = max_f32_b(render_y_offset - 0.5f, 0.0f);
    }
    update_hover();
    bodies->offset.y = 4.0f + render_y_offset;
    if ((actor_frame_tick & 3) == 0 && (behavior_flags & 0x400000) &&
        !test_actor_flags(ACTOR_STATUS_PARALYSIS | ACTOR_STATUS_FREEZE) &&
        classify_actor_view_detail(150.0f, 400.0f, 15.0f) != 0) {
        Vec p = position;
        p.y += render_y_offset;
        spawn_particle_effect(&p, 214);
    }
}

void TObjEneDarkGunner::return_home_or_wait() {
    s32 next_mode;
    if (xz_distance_squared(&position, &home_position) > 100.0f) {
        next_mode = DARK_GUNNER_MODE_RETURN_HOME;
    } else {
        next_mode = DARK_GUNNER_MODE_WAIT;
    }
    update_if_active(next_mode);
}
}

#pragma pop
extern "C" {

void TObjEneDarkGunner::update_wait() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        if (behavior_flags & 0x10000) {
            actorFlags |= ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE;
            rotation.z = ANGLE_DEGREES(180);
            state = DARK_GUNNER_WAIT_STEP_CEILING;
        } else {
            requested_action = 0;
            state = DARK_GUNNER_WAIT_STEP_GROUND;
        }
        behavior_flags |= 0x400000;
        advance_animation();
        break;
    case DARK_GUNNER_WAIT_STEP_CEILING:
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    }
}

void TObjEneDarkGunner::start_move() {
    if (!(actorFlags & ACTOR_FLAG_DEAD)) {
        update_if_active(DARK_GUNNER_MODE_MOVE);
        behavior_flags |= 0x20000;
    }
}
}

#pragma push
#pragma dont_inline off
#pragma inline_depth(4)
extern "C" {

void TObjEneDarkGunner::update_move() {
    clear_actor_flags(ACTOR_FLAG_UNTARGETABLE);
    switch ((s32)state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        behavior_flags &= ~0x00200000;
        behavior_flags |= 0x400000;
        if (behavior_flags & 0x10000) {
            behavior_flags &= ~0x30000;
            velocity.z = 0.0f;
            velocity.y = 0.0f;
            velocity.x = 0.0f;
            state = DARK_GUNNER_MOVE_STEP_DROP;
        } else {
            actorFlags &= ~(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
            state = DARK_GUNNER_MOVE_STEP_IDLE;
        }
        break;
    case DARK_GUNNER_MOVE_STEP_DROP:
        apply_actor_gravity(this, NULL, 0.0f);
        rotation.z -= 0x1000;
        if (rotation.z < 0) {
            rotation.z = 0;
        }
        if (actorFlags & ACTOR_FLAG_ON_GROUND) {
            rotation.z = 0;
            requested_action = 2;
            state = DARK_GUNNER_MOVE_STEP_LAND;
            actorFlags &= ~(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
            bodies->flags &= ~COLLISION_BODY_HIGH;
            bodies->flags |= COLLISION_BODY_LOW;
            spawn_hamon_effects(15, 0, 2.2f);
            spawn_hamon_effects(15, 3, 2.0f);
            spawn_hamon_effects(15, 6, 1.8f);
        }
        break;
    case DARK_GUNNER_MOVE_STEP_LAND:
        apply_actor_gravity(this, NULL, 0.0f);
        if (requested_action == 0) {
            state = DARK_GUNNER_MOVE_STEP_IDLE;
        }
        break;
    case DARK_GUNNER_MOVE_STEP_IDLE:
        rotation.z = 0;
        bodies->flags &= ~COLLISION_BODY_HIGH;
        bodies->flags |= COLLISION_BODY_LOW;
        advance_animation();
        if (behavior_flags & 0x20000) {
            behavior_flags &= ~0x20000;
            behavior_flags |= 0x80000;
            if (behavior_flags & 0x40000) {
                behavior_flags &= ~0x40000;
                state = DARK_GUNNER_MOVE_STEP_START_SLIDE;
            } else {
                spin_count = 0;
                state = DARK_GUNNER_MOVE_STEP_SPIN;
            }
        } else {
            behavior_flags &= ~0x80000;
        }
        break;
    case DARK_GUNNER_MOVE_STEP_SPIN:
        rotation.y += 0x555;
        spin_count++;
        if (spin_count >= 4) {
            state = DARK_GUNNER_MOVE_STEP_START_SLIDE;
        }
        break;
    case DARK_GUNNER_MOVE_STEP_START_SLIDE:
        move_heading = rotation.y;
        move_speed = get_float_parameter(0);
        move_distance = 0.0f;
        turn_delay = 0;
        pad_39e = 0;
        requested_action = 1;
        state = DARK_GUNNER_MOVE_STEP_SLIDE;
        rotation.z = 0;
        bodies->flags &= ~COLLISION_BODY_HIGH;
        bodies->flags |= COLLISION_BODY_LOW;
    case DARK_GUNNER_MOVE_STEP_SLIDE:
        advance_animation();
        enemy_set_heading_velocity(move_speed, this, move_heading);
        step_along_ground();
        move_distance += move_speed;
        move_speed = max_f32(-0.2f + move_speed, 0.5f);
        if (move_distance >= get_float_parameter(1)) {
            behavior_flags &= ~0x80000;
            state = DARK_GUNNER_MOVE_STEP_IDLE;
        }
        play_persistent_sound(0x4003AD28, this, &position, 0, 0);
        if (turn_delay > 0) {
            turn_delay--;
            if (bodies->flags & (COLLISION_BODY_TOUCHES_ENEMY | COLLISION_BODY_TOUCHES_OBJECT)) {
                move_heading += ANGLE_DEGREES(90);
                turn_delay = 5;
            }
        }
        if (!(actor_frame_tick & 2)) {
            spawn_hamon_effects(15, 0, 1.5f);
        }
        apply_actor_gravity(this, NULL, 0.0f);
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    }
    update_collisions();
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
    submit_cursor_candidate(this, -1);
}
}

#pragma pop
#pragma push
#pragma opt_loop_invariants off
extern "C" {

void TObjEneDarkGunner::update_attack() {
    switch ((s32)state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        actorFlags |= 0x200000;
        behavior_flags &= 0xFFB7FFFF;
        attack_count = 0;
        requested_action = 3;
        play_sound_effect(0x4003B52F, &position, 0, 0);
        play_sound_effect(0x4003AD29, &position, 0, 0);
        state = DARK_GUNNER_ATTACK_STEP_OPEN;
        break;
    case DARK_GUNNER_ATTACK_STEP_OPEN:
        if (frame >= 5.0f) {
            hover_speed = 1.6088889f;
        }
        if (requested_action != 4)
            break;
        behavior_flags |= 0x200000;
        attack_timer = get_int_parameter(0);
        state = DARK_GUNNER_ATTACK_STEP_CHARGE;
        play_sound_effect(0x4003B52A, &position, 0, 0);
        {
            s32 i;
            for (i = 0; i < ARRAY_COUNT(child_offsets); i++) {
                children[i] = new TeneFakeTecThunderEff(this, &shadow_pos, &child_offsets[i], 2);
            }
        }
        break;
    case DARK_GUNNER_ATTACK_STEP_CHARGE:
        hover_speed = 1.6088889f;
        if (--attack_timer > 0)
            break;
        attack_timer = 4;
        behavior_flags &= ~0x200000;
        {
            s32 i;
            for (i = 0; i < ARRAY_COUNT(children); i++) {
                TeneFakeTecThunderEff *q = children[i];
                if (q != NULL) {
                    q->queue_destruction();
                    children[i] = NULL;
                }
            }
        }
        state = DARK_GUNNER_ATTACK_STEP_FLASH;
        if (is_death_gunner()) {
            spawn_particle_effect(&shadow_pos, 216);
        } else {
            spawn_particle_effect(&shadow_pos, 210);
        }
        break;
    case DARK_GUNNER_ATTACK_STEP_FLASH:
        hover_speed = 1.6088889f;
        if (--attack_timer > 0)
            break;
        attack_count++;
        attack_timer = 15;
        state = DARK_GUNNER_ATTACK_STEP_RECOIL;
        find_target_in_range(200.0f);
        if (targetId == NO_ENTITY_ID)
            break;
        new TObjEneDarkGunnerShot(this, &shadow_pos, &target->body_center);
        play_sound_effect(0x40039E2B, &position, 0, 0);
        break;
    case DARK_GUNNER_ATTACK_STEP_RECOIL:
        hover_speed = 1.6088889f;
        if (--attack_timer > 0)
            break;
        state = DARK_GUNNER_ATTACK_STEP_CLOSE;
        requested_action = 13;
        hover_speed = 0.0f;
        break;
    case DARK_GUNNER_ATTACK_STEP_CLOSE:
        if (requested_action != 0)
            break;
        if (attack_count < 2) {
            state = DARK_GUNNER_ATTACK_STEP_OPEN;
            requested_action = 3;
            break;
        }
        update_if_active(DARK_GUNNER_MODE_MOVE);
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        behavior_flags &= ~0x200000;
        actorFlags &= ~0x200000;
        {
            s32 i;
            for (i = 0; i < ARRAY_COUNT(children); i++) {
                TeneFakeTecThunderEff *q = children[i];
                if (q != NULL) {
                    q->queue_destruction();
                    children[i] = NULL;
                }
            }
        }
        break;
    }
    clear_actor_flags(ACTOR_FLAG_UNTARGETABLE);
    advance_animation();
    apply_actor_gravity(this, NULL, 0.0f);
    update_collisions();
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
    submit_cursor_candidate(this, -1);
}
}

#pragma pop
extern "C" {

void TObjEneDarkGunner::run_hit_reaction() {
    s16 cur_mode;
    TObjEneDarkGunCenter *center;
    cur_mode = this->mode;
    if (cur_mode != DARK_GUNNER_MODE_DAMAGE) {
        if ((cur_mode == DARK_GUNNER_MODE_ATTACK) && is_death_gunner() &&
            (center = (TObjEneDarkGunCenter *)get_enemy_entity(center_id)) != NULL) {
            center->hide_gunners();
            return;
        }
        this->set_state(DARK_GUNNER_MODE_DAMAGE);
    }
}

void TObjEneDarkGunner::update_damage() {
    f32 limit;
    f32 speed;
    switch ((s32)state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        actorFlags = actorFlags & 0xFFDFFFFF;
        if (behavior_flags & 0x800000) {
            requested_action = 9;
        } else {
            requested_action = 5;
        }
        speed = vector_length(&velocity);
        limit = get_float_parameter(2);
        if (speed > limit) {
            velocity.x = (velocity.x * limit) / speed;
            velocity.z = (velocity.z * limit) / speed;
        }
        if (behavior_flags & 0x400000) {
            spawn_particle_effect(&body_center, 215);
        }
        pad_39e = 0;
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        velocity.x *= 0.95;
        velocity.z *= 0.95;
        advance_animation();
        {
            Vec v = body_center;
            v.x = v.x + velocity.x;
            v.z = v.z + velocity.z;
            if (check_path_obstructed(this, &v) == 0) {
                move_with_wall_slide(this);
            } else {
                velocity.z = 0.0f;
                velocity.x = 0.0f;
            }
        }
        apply_actor_gravity(this, NULL, 0.0f);
        update_collisions();
        if (action_flags != 8U) {
            clear_actor_flags(ACTOR_FLAG_ATTACK_MISSED | ACTOR_FLAG_HIT | ACTOR_FLAG_UNTARGETABLE);
            behavior_flags = behavior_flags & 0xFF7FFFFE;
            referenceHp = hp;
            start_move();
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        behavior_flags = behavior_flags & 0xFFFFFFFE;
        break;
    }
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
    submit_cursor_candidate(this, -1);
}

void TObjEneDarkGunner::update_dying() {
    behavior_flags &= 0xFF07FFFF;
    switch ((s32)state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        requested_action = 7;
        refresh_lobby_state();
        send_entity_set_flags();
        render_control.start_fade_out();
        create_particle_emitter_pair(&body_center);
        behavior_flags |= 4;
        play_sound_effect(0x4003AD37, &position, 0, 0);
        state = ENEMY_CUSTOM_STATE_RUN;
        break;
    case ENEMY_CUSTOM_STATE_RUN:
        advance_animation();
        apply_actor_gravity(this, NULL, 0.0f);
        if (render_control.decay_value_toward_floor() == 1) {
            spawn_dead_spot_kind0_scale7_5(&position, 0);
            queue_destruction();
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    }
}

void TObjEneDarkGunner::render() {
    s32 view;
    s32 drawn;
    s32 visible;
    BOOL cancel;
    s32 i;

    if (!test_actor_flags(ACTOR_FLAG_HIDDEN)) {
        view = classify_actor_view_detail(150.0f, 400.0f, 15.0f);
        if (view != 0) {
            select_actor_lighting(this);
            toggle_particle_effect();
            drawn = 1;
            push_matrix();
            saved_model_render_flags = model_render_flags;
            model_render_flags &= ~0x10;
            translate_matrix(0, position.x, position.y + render_y_offset, position.z);
            rotate_matrix_z(0, rotation.z);
            rotate_matrix_y(0, rotation.y);
            if (behavior_flags & 0x400000) {
                f32 s;
                model_render_flags |= 0x820;
                set_chunk_material_override_pair(NJD_FST_MASK, NJD_FST_UA);
                s = -0.25f * fabs_float(sin_table_lookup(material_phase));
                NJS_ARGB color = dark_gunner_pulse_color;
                color.r = s;
                color.g = s;
                color.b = s;
                set_constant_material(&color);
                set_texture_list(dark_gunner_effect_resource);
            } else {
                set_texture_list(texlist);
            }
            if (behavior_flags & 4) {
                if (render_control.has_visible_opacity()) {
                    render_control.set_flags_and_apply_damage_color();
                    visible = 1;
                    if (defer_render() != 0) {
                        visible = 0;
                    }
                    if (visible != 0) {
                        if (view == 1) {
                            draw();
                        } else {
                            draw_motion_model();
                        }
                    }
                    render_control.clear_flag_and_notify();
                } else {
                    drawn = 0;
                }
            } else if (view == 1) {
                draw();
            } else {
                draw_motion_model();
            }
            if (behavior_flags & 0x400000) {
                set_constant_material(&dark_gunner_constant_material);
                set_chunk_material_override_pair(NJD_FST_MASK, 0);
            }
            model_render_flags = saved_model_render_flags;
            pop_matrix();
            render_shadow();
            restore_scene_lighting();
            end_effect_render();
            cancel = view == 1 && (behavior_flags & 0x200000) &&
                     !test_actor_flags(ACTOR_STATUS_PARALYSIS | ACTOR_STATUS_FREEZE);
            for (i = 0; i < ARRAY_COUNT(children); i++) {
                if (children[i] != NULL) {
                    if (cancel) {
                        children[i]->set_cancel_flag();
                    } else {
                        children[i]->clear_counter();
                    }
                }
            }
            if (!test_actor_flags(ACTOR_FLAG_DEAD) && drawn != 0 && test_actor_flags(ACTOR_FLAG_ON_GROUND)) {
                Vec offset = dark_gunner_shadow_scale;
                draw_ground_shadow(&offset, 0);
            }
        }
    }
}

void TObjEneDarkGunner::run_demo_task() {}

void TObjEneDarkGunner::render_shadow() {
    if (!test_actor_flags(ACTOR_FLAG_DEAD)) {
        if (!is_death_gunner()) {
            set_texture_list(dark_gunner_cly_line_texlist);
        } else {
            set_texture_list(dark_gunner_rcly_line_texlist);
        }
        push_matrix();
        post_translate_matrix(&shadow_pos.x);
        draw_chunk_object(dark_gunner_shadow_chunk_object);
        pop_matrix();
    }
}
}

#pragma push
#pragma opt_loop_invariants off
extern "C" {

void TObjEneDarkGunner::spawn_hamon_effects(s32 type, s32 variant, f32 scale) {
    Vec p;
    HamonOffsets ofs = hamon_effect_offset_table;
    s32 i;
    p.y = 0.01f + (position.y + render_y_offset);
    for (i = 0; i < ARRAY_COUNT(ofs.v); i++) {
        p.x = position.x + ofs.v[i].x;
        p.z = position.z + ofs.v[i].z;
        new TEneEffHamon(&p, type, variant, scale);
    }
}
}

#pragma pop
extern "C" {
int TObjEneDarkGunner::is_on_ground() {
    return (actorFlags >> 23) & 0x1;
}

void TObjEneDarkGunner::run_miss_reaction() {
    this->clear_actor_flags((s32)(0x100U));
    spawn_particle_effect(&body_center, 215);
    play_sound_effect(0x4003B22D, &position, 0, 0);
}

void TObjEneDarkGunner::update_state_machine() {
    s16 left;
    switch ((s32)state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        behavior_flags = behavior_flags | 1;
        clear_actor_flags(ACTOR_FLAG_ATTACK_MISSED);
        timer = resetTimer;
        requested_action = 0;
        actorFlags = actorFlags & 0xFF9FFFFF;
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        advance_animation();
        if (!(actorFlags & ACTOR_FLAG_ON_GROUND)) {
            apply_actor_gravity(this, NULL, 0.0f);
        }
        update_collisions();
        left = timer;
        timer = left - 1;
        if (left < 0) {
            referenceHp = hp;
            behavior_flags = behavior_flags & 0xFFFFFFFE;
            start_move();
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    }
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
}

void TObjEneDarkGunner::update_hover() {
    f32 lo;
    s32 i;
    hover_speed += -0.10888889f;
    hover_height += hover_speed;
    hover_height = (hover_height < 0.0f) ? 0.0f : ((hover_height < 9.0f) ? hover_height : 9.0f);
    push_matrix_from(identity_matrix);
    post_translate_matrix(&position.x);
    rotate_matrix_z(0, rotation.z);
    rotate_matrix_y(0, rotation.y);
    Vec t = dark_gunner_shadow_origin;
    lo = 5.0f + hover_height;
    t.y = lo + render_y_offset;
    matrix_mult_vec(0, &t, &shadow_pos);
    if (mode == DARK_GUNNER_MODE_ATTACK) {
        for (i = 0; i < ARRAY_COUNT(dark_gunner_child_local_offsets); i++) {
            matrix_mult_vec(0, &dark_gunner_child_local_offsets[i], &child_offsets[i]);
        }
    }
    pop_matrix();
}

void TObjEneDarkGunner::update_state() {
    switch (mode) {
    case DARK_GUNNER_MODE_WAIT:
        update_wait();
        return;
    case DARK_GUNNER_MODE_MOVE:
        update_move();
        return;
    case DARK_GUNNER_MODE_ATTACK:
        update_attack();
        return;
    case DARK_GUNNER_MODE_DAMAGE:
        update_damage();
        return;
    case DARK_GUNNER_MODE_MISS:
        update_state_machine();
        return;
    case DARK_GUNNER_MODE_DYING:
        update_dying();
        return;
    case DARK_GUNNER_MODE_HIDE:
        update_hide_sequence();
        return;
    case DARK_GUNNER_MODE_RETURN_HOME:
        update_return_home();
        break;
    }
}

void TObjEneDarkGunner::start_hide() {
    if (!(actorFlags & ACTOR_FLAG_DEAD) && !(behavior_flags & 0x800000)) {
        update_if_active(DARK_GUNNER_MODE_HIDE);
    }
}

void TObjEneDarkGunner::update_hide_sequence() {
    s32 left;

    switch ((s32)state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        clear_actor_flags(0x240300);
        behavior_flags |= 0x800000;
        behavior_flags &= ~0x480000;
        this->requested_action = 8;
        hide_timer = get_int_parameter(1);
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        advance_animation();
        if (!(this->actorFlags & ACTOR_FLAG_ON_GROUND)) {
            apply_actor_gravity(this, (s32 *)(0), 0.0f);
        }
        update_collisions();
        left = hide_timer - 1;
        hide_timer = (s16)left;
        if ((s16)left <= 0) {
            start_move();
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        behavior_flags &= 0xFF7FFFFF;
        break;
    }
    minimap_render_dot(&this->position, RADAR_ENEMY_COLOR, 1, 0);
    submit_cursor_candidate(this, -1);
}

void TObjEneDarkGunner::update_return_home() {
    switch ((s32)state) {
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    case ENEMY_CUSTOM_STATE_ENTER:
        behavior_flags &= ~0x200000;
        behavior_flags |= 0x480000;
        requested_action = 0;
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN: {
        advance_animation();
        if (!(actorFlags & ACTOR_FLAG_ON_GROUND)) {
            apply_actor_gravity(this, (s32 *)(0), 0.0f);
        }
        calc_velocity_toward_destination(this, position, home_position, get_float_parameter(0));
        move_with_wall_slide(this);
        if (xz_distance_squared(&position, &home_position) <= 100.0f) {
            behavior_flags &= ~0x80000;
            return_home_or_wait();
        }
        break;
    }
    }
}

void TObjEneDarkGunner::load_params() {
    dark_gunner_shot_speed = get_float_parameter(3);
}
}

#pragma push
#pragma inline_depth(1)
#pragma auto_inline on
#pragma dont_inline off
extern "C" {

void TObjEneDarkGunner::step_along_ground() {
    Vec pos;
    s32 ang;
    s32 sign;
    s32 b;
    s32 a;
    s32 i;
    CsnHit *hit;
    CsnContact *q;

    VecCopy(&prev_position, &position);
    VecCopy(&pos, &body_center);
    Vec vel = velocity;
    vec_set_length(&vel, 10.0f + get_float_parameter(0));
    vec3_add_to(&pos, &vel);
    hit = csnVector(&body_center, &pos, -1);
    if (hit != NULL) {
        a = RADIANS_TO_ANGLE * atan2_float(velocity.x, velocity.z);
        q = hit->contact;
        b = RADIANS_TO_ANGLE * atan2_float(q->normal.x, q->normal.z);
        move_heading = b - (ANGLE_DEGREES(180) - angle_diff_s16(a, b));
    }
    if ((1.0f / 32768.0f) * (f32)rand() < 0.5f) {
        sign = -1;
    } else {
        sign = 1;
    }
    Vec dir;
    Vec v;
    for (i = 0, ang = 0; i < 15; i++, ang += 0x1000) {
        if (i == 0) {
            VecCopy(&dir, &velocity);
        } else {
            push_matrix_from(identity_matrix);
            rotate_matrix_y(0, sign * ang);
            rotate_vector_by_matrix(0, &velocity, &dir);
            pop_matrix();
        }
        VecCopy(&v, &position);
        vec3_add_to(&v, &dir);
        if (project_actor_to_ground(this, &v, 0) == 1) {
            VecCopy(&position, &v);
            VecCopy(&velocity, &position);
            subtract_vector(&velocity, &prev_position);
            return;
        }
    }
}
}

#pragma pop
extern "C" {

s32 TObjEneDarkGunner::update_action_hold_status() {
    if (TObjChara::update_action_hold_status() != 0) {
        clear_state7_flag();
        return 1;
    }
    return 0;
}

s32 TObjEneDarkGunner::update_movement_status() {
    if (TObjChara::update_movement_status() != 0) {
        clear_state7_flag();
        return 1;
    }
    return 0;
}

void TObjEneDarkGunner::clear_state7_flag() {}

void TObjEneDarkGunner::become_death_gunner() {
    behavior_flags |= 0x04000000;
    set_param(RT_INDEX_DEATH_GUNNER);
}

void TObjEneDarkGunner::become_dark_gunner() {
    behavior_flags &= ~0x04000000;
    set_param(RT_INDEX_DARK_GUNNER);
}
}
