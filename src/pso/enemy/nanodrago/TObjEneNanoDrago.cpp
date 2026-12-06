#define TOBJECT_OUT_OF_LINE_HELPERS
#include "pso/enemy/EnemyPlacement.h"
#include "pso/object/base/ActorFlags.h"
#include "pso/enemy/EnemyMovement.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/enemy/EnemyTargeting.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/npc/NpcAnimationBinding.h"
#include "pso/system/AreaSound.h"
#include "pso/enemy/nanodrago/TObjNanoDragoSingleBeam.h"
#include "pso/object/TObjControl.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/map/CsnQuery.h"
#include "pso/render/NinjaUtil.h"
#include "pso/object/base/TObjChara.h"
#include "pso/player/TObjPlayer.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/enemy/nanodrago/TObjEneNanoDrago.h"
#include "pso/system/vector.h"
#include "pso/camera/TCameraCtrl.h"

#include "pso/enemy/TObjEnemyColorFade.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixReflect.h>
#include "pso/system/SoundEffect.h"
#include <ginja/AngleLookup.h>
#include <ginja/DebugFont.h>
#include "pso/render/render_util.h"
#include "pso/enemy/nanodrago/TObjNanoDragoTargetedBeam.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixVector.h>
#include "AngleUnits.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixTransforms.h>
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include <ginja/ChunkModelDraw.h>
#include "pso/render/model_render_state.h"
#include "pso/npc/TargetPlayerLookup.h"
#include "pso/player/PlayerCommands.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/system/task/TMainTask.h"

#include <stddef.h>
#include "pso/system/task/TObject.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/object/base/TObjBase.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "pso/enemy/EnemyRtIndex.h"
LAYOUT_ASSERT(NanoGrow_scale, offsetof(TObjEneNanoDrago, scale.x) == 0x68);
LAYOUT_ASSERT(NanoGrow_target_scale, offsetof(TObjEneNanoDrago, scale.y) == 0x6c);
LAYOUT_ASSERT(NanoGrow_base_atp, offsetof(TObjEneNanoDrago, base_atp) == 0x2c0);
LAYOUT_ASSERT(NanoGrow_atp, offsetof(TObjEneNanoDrago, atp) == 0x2c8);
LAYOUT_ASSERT(NanoGrow_body_center, offsetof(TObjEneNanoDrago, body_center) == 0x2fc);
LAYOUT_ASSERT(NanoGrow_params, offsetof(TObjEneNanoDrago, movementParameters) == 0x350);
LAYOUT_ASSERT(NanoGrow_next_action, offsetof(TObjEneNanoDrago, next_action) == 0x374);
LAYOUT_ASSERT(NanoGrow_state, offsetof(TObjEneNanoDrago, state) == 0x37c);
LAYOUT_ASSERT(NanoGrow_growth_count, offsetof(TObjEneNanoDrago, growth_count) == 0x38c);
LAYOUT_ASSERT(NanoGrow_speed, offsetof(TObjEneNanoDrago, speed) == 0x3d8);
LAYOUT_ASSERT(NanoDrago_flags30_offset, offsetof(TObjEneNanoDrago, actorFlags) == 0x30);
LAYOUT_ASSERT(NanoDrago_pos_offset, offsetof(TObjEneNanoDrago, position) == 0x38);
LAYOUT_ASSERT(NanoDrago_angle_offset, offsetof(TObjEneNanoDrago, rotation) == 0x5c);
LAYOUT_ASSERT(NanoDrago_fb8_offset, offsetof(TObjEneNanoDrago, requested_action) == 0xb8);
LAYOUT_ASSERT(NanoDrago_home_offset, offsetof(TObjEneNanoDrago, move_destination) == 0x29c);
LAYOUT_ASSERT(NanoDrago_target_offset, offsetof(TObjEneNanoDrago, target) == 0x2a8);
LAYOUT_ASSERT(NanoDrago_hpmax_offset, offsetof(TObjEneNanoDrago, hpmax) == 0x2b8);
LAYOUT_ASSERT(NanoDrago_hp_offset, offsetof(TObjEneNanoDrago, hp) == 0x32c);
LAYOUT_ASSERT(NanoDrago_params_offset, offsetof(TObjEneNanoDrago, movementParameters) == 0x350);
LAYOUT_ASSERT(NanoDrago_state_offset, offsetof(TObjEneNanoDrago, state) == 0x37c);
LAYOUT_ASSERT(NanoDrago_flags388_offset, offsetof(TObjEneNanoDrago, behavior_flags) == 0x388);
LAYOUT_ASSERT(NanoDrago_accum_offset, offsetof(TObjEneNanoDrago, circlingAngle) == 0x3d0);
LAYOUT_ASSERT(NanoDrago_t_offset, offsetof(TObjEneNanoDrago, wanderDistance) == 0x3d4);
LAYOUT_ASSERT(NanoDrago_speed_offset, offsetof(TObjEneNanoDrago, speed) == 0x3d8);
LAYOUT_ASSERT(NanoDrago_toggle_offset, offsetof(TObjEneNanoDrago, alternateBeam) == 0x3e0);

#pragma push
#pragma dont_inline off
#pragma inline_depth(4)

inline f32 max_float(f32 a, f32 b) {
    if (a > b) {
        return a;
    }
    return b;
}

inline f32 xz_length_squared(Vec *v) {
    return v->x * v->x + v->z * v->z;
}

#pragma pop

#include "pso/network/TLobby.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/boss/volopt/TBoss3VoloptMonitor.h"
#include "pso/enemy/lappy/TObjEneLappy.h"
#include "pso/enemy/sinowzoa/TObjEneMe3SinowZoa.h"
#include "pso/enemy/panarms/TObjEnePanarms.h"
#include "pso/enemy/berura/TObjEneRe7Berura.h"
#include "pso/render/RenderFadeState.h"
#include <ginja/TextureState.h>
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "pso/player/PlayerSlots.h"
#include "pso/object/TDeadSpot.h"
#include "pso/enemy/BattleParamTables.h"
#include "fused.h"

// inferred: the per-variant tables load_resources fetches from TLobby (register_boss,
// dispatch_shared_handler_b, register_object; boss5_gryphon_base/attack/resistance_params twins)
player_stats *nano_drago_base_params;
AttackParams *nano_drago_attack_params;
ActorParamBlock *nano_drago_resistance_params;
NanoDragoBehaviorParams *nano_drago_behavior_params;
BmlResource *nano_drago_entry_params_resource;
// Filled by update_attack_parameters, read by the NanoDrago projectiles.
f32 nano_drago_single_beam_speed;
f32 nano_drago_beam_speed;
f32 nano_drago_beam_homing;
f32 nano_drago_beam_homing_gain;
s32 nano_drago_single_beam_power;
s32 nano_drago_beam_power;

__declspec(section ".data") const char *bm_ene_nanodrago_model_names[2] = {
    "bm6_s_drc_body.nj",
    NULL,
};
const char *bm_ene_nanodrago_motion_names[13] = {
    "beam_bm6_s_drc_body.njm",
    "damfly_bm6_s_drc_body.njm",
    "damgrd_bm6_s_drc_body.njm",
    "deadg_bm6_s_drc_body.njm",
    "deads_bm6_s_drc_body.njm",
    "fly_bm6_s_drc_body.njm",
    "joy_bm6_s_drc_body.njm",
    "land_bm6_s_drc_body.njm",
    "lasfly_bm6_s_drc_body.njm",
    "lift_bm6_s_drc_body.njm",
    "wait_bm6_s_drc_body.njm",
    "walk_bm6_s_drc_body.njm",
    NULL,
};
BmlResourceDescriptor bm_ene_nanodrago_resource_descriptor = { "bm_ene_nanodrago.bml", bm_ene_nanodrago_model_names,
                                                               bm_ene_nanodrago_motion_names, 1, 12 };
TObjMotionAction nanodrago_action_table[12] = {
    { MOTION_MODE_CHAIN, 0, 10, 0.8f, 0 },  { MOTION_MODE_LOOP, 1, 11, 0.8f, 0x1 },
    { MOTION_MODE_CHAIN, 0, 0, 0.7f, 0x4 }, { MOTION_MODE_CHAIN, 0, 2, 0.8f, 0x8 },
    { MOTION_MODE_ONCE, 4, 3, 0.5f, 0x10 }, { MOTION_MODE_CHAIN, 0, 6, 0.8f, 0x1 },
    { MOTION_MODE_CHAIN, 7, 9, 0.9f, 0x1 }, { MOTION_MODE_LOOP, 7, 5, 1.4f, 0x1 },
    { MOTION_MODE_CHAIN, 0, 7, 1.4f, 0x1 }, { MOTION_MODE_CHAIN, 7, 8, 0.7f, 0x4 },
    { MOTION_MODE_CHAIN, 7, 1, 0.8f, 0x8 }, { MOTION_MODE_ONCE, 11, 4, 0.5f, 0x10 },
};
EnemyMoveParams nano_drago_movement = { 150.0f, 0.46296296f, 0x300, { 0x1E0000, 0, 1, 0 } };
// clang-format off
CollisionBody nano_drago_bodies[2] = {
    { { 0.0f, 15.0f, 0.0f }, 15.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 15.0f, 0.0f }, 12.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_LOW | COLLISION_BODY_INVULNERABLE | COLLISION_BODY_NO_LOCK_ON, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on

const char *nano_drago_name = "TObjEneNanoDrago";

void TObjEneNanoDrago::run_miss_reaction() {}

void TObjEneNanoDrago::run_move_action() {}

void TObjEneNanoDrago::run_attack_action() {}

void TObjEneNanoDrago::run_idle_action() {}

TObjEneNanoDrago::TObjEneNanoDrago(TObject *parent, EnemyPlacement *setData) : TObjEnemyCustom(parent) {
    s32 i;
    m_name = nano_drago_name;
    apply_set_data(setData);
    VecCopy(&move_origin, (const Vec *)(VecCopy(&move_destination, (const Vec *)(&position))));
    motion_list = nano_drago_entry_params_resource->motions;
    variant = 0;
    add_target_attributes(TARGET_ATTRIBUTE_A_BEAST);
    state36C = setData->state;
    load_entry_params_nanodrago(variant);
    action_table = nanodrago_action_table;
    set_action_table(action_table);
    init_collision_body_parts(this, nano_drago_bodies, 2);
    bodies[1].flags &= ~COLLISION_BODY_ENABLED;
    movementParameters = &nano_drago_movement;
    bind_enemy_combat_stats(nano_drago_base_params, nano_drago_attack_params, nano_drago_resistance_params);
    update_attack_parameters();
    requested_action = 0;
    set_animation(requested_action);
    set_requested_action(requested_action);
    hp = hpmax;
    tp = tpmax;
    referenceHp = hp;
    update_prev_position();
    initialize_enemy_photon_effect(this);
    growth_count = 0;
    scale.x = 0.6f;
    speed = movementParameters->move_speed * scale.x;
    VecCopy((Vec *)(&home_position), (const Vec *)(&position));
    VecCopy((Vec *)(&moveDestination), (const Vec *)(&position));
    if ((s32)parameters[0] == 1) {
        behavior_flags |= 0x40000;
        if (parameters[1] < 1.0f) {
            parameters[1] = 50.0f;
        }
        set_flags_30();
    }
    cameraShakeCooldown = 0;
    alternateBeam = 0;
    set_param(RT_INDEX_NANO_DRAGON);
    sinkingOffset = 0.0f;
    if (setData->wave != 0 && !(behavior_flags & 0x40000)) {
        start_appear();
    }
    flightHeight = 0.0f;
    for (i = 0; i < ARRAY_COUNT(cameraFades); i++) {
        cameraFades[i].activate_and_dispatch();
    }
    set_actor_flags(0x1000000);
    VecCopy((Vec *)(&prev_position), (const Vec *)(&position));
    clear_lobby_object_state();
}

TObjEneNanoDrago::~TObjEneNanoDrago() {
    free_collision_body_parts(this);
}

void TObjEneNanoDrago::load_resources() {
    BmlModelEntry *modelEntries;
    u8 *resource;

    resource = (u8 *)new BmlResource(1, &bm_ene_nanodrago_resource_descriptor, 0, 0, NULL);
    nano_drago_entry_params_resource = (BmlResource *)resource;
    nano_drago_base_params = register_boss(26);
    nano_drago_attack_params = dispatch_shared_handler_b(26);
    nano_drago_resistance_params = register_object(26);
    nano_drago_behavior_params = (NanoDragoBehaviorParams *)dispatch_shared_handler_a(26);
    NpcAnimationBinding binding = { nano_drago_entry_params_resource->motions, nanodrago_action_table, 0, 1, 12 };
    modelEntries = nano_drago_entry_params_resource->models;
    TObjNpcEnemy::register_animated_chunk((s16)(0x22), modelEntries[0].model, modelEntries[0].texlist, &binding, 15.0f,
                                          0.0f);
}

void TObjEneNanoDrago::free_resources() {
    if (nano_drago_entry_params_resource != 0U) {
        delete nano_drago_entry_params_resource;
        nano_drago_entry_params_resource = NULL;
    }
}

void *TObjEneNanoDrago::create(EnemyPlacement *setData) {
    TObjControl *control = new TObjControl(tl_04);
    return new TObjEneNanoDrago(control, setData);
}

void TObjEneNanoDrago::run_task() {
    s32 cooldown;

    if (check_demo_mode() == 1) {
        update_attack_parameters();
        run_demo_task();
        return;
    }
    target = static_cast<TObjChara *>(find_active_entity_by_id(targetId));
    release_destroyed_target();
    update_proximity_state();
    if ((s16)mode != next_action) {
        if ((s32)state != ENEMY_CUSTOM_STATE_LEAVE) {
            state = ENEMY_CUSTOM_STATE_LEAVE;
            dispatch_action_state();
        }
        mode = (s16)next_action;
        state = ENEMY_CUSTOM_STATE_ENTER;
    }
    dispatch_action_state();
    if ((s32)state == ENEMY_CUSTOM_STATE_LEAVE) {
        state = ENEMY_CUSTOM_STATE_LEAVE;
        dispatch_action_state();
        mode = (s16)next_action;
        state = ENEMY_CUSTOM_STATE_ENTER;
    }
    VecCopy((Vec *)(&body_center), (const Vec *)(&position));
    body_center.y = (f32)(body_center.y + (15.0f + flightHeight));
    bodies[0].offset.y = (f32)(15.0f + flightHeight);
    if (!(behavior_flags & 0x40000)) {
        submit_cursor_candidate(this, -1);
        minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
    }
    cooldown = cameraShakeCooldown;
    if (cooldown > 0) {
        cameraShakeCooldown = (cooldown - 1);
    }
    bodies[0].flags &= ~(COLLISION_BODY_LOW | COLLISION_BODY_HIGH);
    if (flightHeight > 5.0f) {
        bodies[0].flags |= COLLISION_BODY_HIGH;
    } else {
        bodies[0].flags |= COLLISION_BODY_LOW;
    }
    if (xz_distance_squared(&position, &prev_position) > 2500.0f) {
        VecCopy((Vec *)(&position), (const Vec *)(&prev_position));
    }
    VecCopy((Vec *)(&prev_position), (const Vec *)(&position));
}

void TObjEneNanoDrago::dispatch_action_state() {
    s16 action;
    action = mode;
    {
        switch (action) {
        case NANO_DRAGO_MODE_IDLE:
            update_idle_state();
            return;
        case NANO_DRAGO_MODE_CIRCLING:
            update_circling_state();
            return;
        case NANO_DRAGO_MODE_ATTACK_UNUSED:
            update_attack();
            return;
        case NANO_DRAGO_MODE_MISS:
            update_state_machine();
            return;
        case NANO_DRAGO_MODE_KNOCKBACK:
            update_knockback_state();
            return;
        case NANO_DRAGO_MODE_DYING:
            update_dying_state();
            return;
        case NANO_DRAGO_MODE_MULTI_BEAM:
            update_multi_beam_state();
            return;
        case NANO_DRAGO_MODE_SINGLE_BEAM:
            update_single_beam_state();
            return;
        case NANO_DRAGO_MODE_FLIGHT:
            update_flight_state();
            return;
        case NANO_DRAGO_MODE_GROWTH:
            update_growth_state();
            return;
        case NANO_DRAGO_MODE_FADE_IN:
            update_fade_in_state();
            break;
        }
    }
}

#pragma fp_contract on

void TObjEneNanoDrago::render() {
    Vec shadowScale;
    f32 shadowRadius;
    f32 modelScale;
    s32 cameraIndex;
    RenderFadeState *fade;
    s32 viewDetail;
    s32 rendered;
    cameraIndex = 0;
    if (is_split_screen()) {
        cameraIndex = TCameraCtrl::get_camera_mode();
    }
    if (!(actorFlags & ACTOR_FLAG_HIDDEN) &&
        (viewDetail = classify_actor_view_detail(150.0f, 400.0f, 20.0f), viewDetail != 0) &&
        ((check_demo_mode() == 1) || !(behavior_flags & 0x40000))) {
        saved_model_render_flags = model_render_flags;
        fade = &cameraFades[cameraIndex];
        fade->update();
        if (fade->updateFromCamera(&body_center) != 0) {
            fade->set_flags_and_apply_damage_color();
            if (defer_render() != 0) {
                model_render_flags = saved_model_render_flags;
                return;
            }
        }
        set_texture_list(texlist);
        select_actor_lighting(this);
        toggle_particle_effect();
        rendered = 1;
        push_matrix();
        translate_matrix(0, position.x, (f32)(flightHeight + (position.y + sinkingOffset)), position.z);
        rotate_matrix_y(0, rotation.y);
        modelScale = scale.x;
        scale_matrix(0, modelScale, modelScale, modelScale);
        model_render_flags &= 0xFFFFFBFF;
        if (check_demo_mode() == 1) {
            draw_chunk_object(model);
        } else if (behavior_flags & 4) {
            if (appearFade.has_visible_opacity()) {
                appearFade.set_flags_and_apply_damage_color();
                if (viewDetail == 1) {
                    draw();
                } else {
                    draw_motion_model();
                }
                appearFade.clear_flag_and_notify();
            } else {
                rendered = 0;
            }
        } else if (viewDetail == 1) {
            draw();
        } else {
            draw_motion_model();
        }
        pop_matrix();
        restore_scene_lighting();
        end_effect_render();
        if (!(actorFlags & ACTOR_FLAG_DEAD) && (rendered != 0)) {
            shadowRadius = -FUSED_MUL_SUB(0.01f, flightHeight, 1.0f) * (5.0f * scale.x);
            shadowScale.z = shadowRadius;
            shadowScale.y = shadowRadius;
            shadowScale.x = shadowRadius;
            TObjEnemy::draw_ground_shadow(&shadowScale, 0);
        }
        fade->clear_flag_and_notify();
        model_render_flags = saved_model_render_flags;
    }
}

#pragma fp_contract reset

void TObjEneNanoDrago::run_demo_task() {}

void TObjEneNanoDrago::update_idle_state() {
    if ((behavior_flags) & 0x40000) {
        return;
    }
    switch ((state)) {
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    case ENEMY_CUSTOM_STATE_ENTER:
        requested_action = 1;
        (state) = NANO_DRAGO_IDLE_STEP_WANDER;
        state_timer = 150;
        clear_flags_30();
    case NANO_DRAGO_IDLE_STEP_WANDER:
        advance_animation();
        wander_around(&home_position, parameters[1]);
        if (is_passing_frame(4.0f) || is_passing_frame(20.0f)) {
            play_sound_effect(0x4003AD23, &position, 0, 0);
        }
        state_timer = state_timer - 1;
        if (state_timer <= 0) {
            requested_action = 0;
            (state) = NANO_DRAGO_IDLE_STEP_REST;
            state_timer = 90;
        }
        check_object_collisions();
        apply_actor_gravity(this, 0, 0.0f);
        break;
    case NANO_DRAGO_IDLE_STEP_REST:
        advance_animation();
        check_object_collisions();
        state_timer = state_timer - 1;
        if (state_timer <= 0) {
            (state) = ENEMY_CUSTOM_STATE_ENTER;
        }
        break;
    }
}

void TObjEneNanoDrago::run_hit_reaction() {
    this->set_state(NANO_DRAGO_MODE_KNOCKBACK);
    previous_action = (s32)resume_action;
    resume_action = NANO_DRAGO_MODE_KNOCKBACK;
    behavior_flags = (s32)(behavior_flags | 0x10000 | 1);
}

void TObjEneNanoDrago::run_death_reaction() {
    this->set_state(NANO_DRAGO_MODE_DYING);
    previous_action = (s32)resume_action;
    resume_action = NANO_DRAGO_MODE_DYING;
    behavior_flags = (s32)(behavior_flags | 1);
}

#pragma push
#pragma dont_inline off
#pragma inline_depth(4)

void TObjEneNanoDrago::update_circling_state() {
    (actorFlags) &= ~0x01000000;
    switch (state) {
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    case ENEMY_CUSTOM_STATE_ENTER:
        (behavior_flags) &= ~0x00040000;
        clear_flags_30();
        requested_action = 1;
        circlingAngle = 0;
        if (target != NULL) {
            VecCopy(&move_destination, &target->body_center);
        }
        state = NANO_DRAGO_CIRCLING_STEP_CIRCLE;
    case NANO_DRAGO_CIRCLING_STEP_CIRCLE:
        advance_animation();
        apply_actor_gravity(this, 0, 0.0f);
        if (is_passing_frame(4.0f) || is_passing_frame(20.0f)) {
            play_sound_effect(0x4003AD23, (Vec *)&position, 0, 0);
        }
        if (target != NULL) {
            Vec d = ((TObjBase *)target)->position;
            subtract_vector(&d, (Vec *)&position);
            if (xz_length_squared(&d) <= 160000.0f &&
                angle_difference_abs(-(s32)(RADIANS_TO_ANGLE * atan2_float(d.z, d.x)) + ANGLE_DEGREES(90), rotation.y) <
                    ANGLE_DEGREES(15)) {
                s32 next;
                if (hp <= hpmax / 4) {
                    next = NANO_DRAGO_MODE_SINGLE_BEAM;
                } else {
                    s32 n = NANO_DRAGO_MODE_MULTI_BEAM;
                    if (alternateBeam != 0) {
                        n = NANO_DRAGO_MODE_SINGLE_BEAM;
                    }
                    next = n;
                    alternateBeam ^= 1;
                }
                this->update_if_active(next);
                break;
            }
        }
        rotation.y += movementParameters->turn_speed / 2;
        enemy_set_heading_velocity(speed, this, rotation.y);
        move_with_wall_slide(this);
        circlingAngle += movementParameters->turn_speed / 2;
        if (circlingAngle > ANGLE_DEGREES(360)) {
            wanderDistance = 0.0f;
            state = NANO_DRAGO_CIRCLING_STEP_WANDER;
        }
        check_object_collisions();
        check_enemy_body_collisions(this);
        break;
    case NANO_DRAGO_CIRCLING_STEP_WANDER:
        enemy_wander_home(speed, 100.0f, 50.0f, movementParameters->turn_speed);
        advance_animation();
        apply_actor_gravity(this, 0, 0.0f);
        if (is_passing_frame(4.0f) || is_passing_frame(20.0f)) {
            play_sound_effect(0x4003AD23, (Vec *)&position, 0, 0);
        }
        wanderDistance += speed;
        if (wanderDistance > 100.0f) {
            if (select_nearest_target(movementParameters->search_range) != 0) {
                circlingAngle = 0;
                state = NANO_DRAGO_CIRCLING_STEP_CIRCLE;
            } else {
                this->update_if_active(NANO_DRAGO_MODE_IDLE);
            }
        }
        check_object_collisions();
        check_enemy_body_collisions(this);
        break;
    }
}

#pragma pop

void TObjEneNanoDrago::update_single_beam_state() {
    s32 remainingFrames;
    s32 phase;
    phase = state;
    switch (phase) {
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    case ENEMY_CUSTOM_STATE_ENTER:
        clear_flags_30();
        state_timer = 90;
        if (!(actorFlags & 0x01000000)) {
            requested_action = 2;
        } else {
            requested_action = 9;
        }
        state = NANO_DRAGO_SINGLE_BEAM_STEP_WIND_UP;
        advance_animation();
        behavior_flags = (s32)(behavior_flags & 0xFFFBFFFF);
        break;
    case NANO_DRAGO_SINGLE_BEAM_STEP_HOLD:
    case NANO_DRAGO_SINGLE_BEAM_STEP_CHARGE:
    case NANO_DRAGO_SINGLE_BEAM_STEP_WIND_UP:
        if (target == NULL) {
            state = NANO_DRAGO_SINGLE_BEAM_STEP_DONE;
            return;
        }
        switch (phase) {
        case NANO_DRAGO_SINGLE_BEAM_STEP_WIND_UP:
            if (frame >= 5.0f) {
                capture_beam_origins();
                spawn_particle_effect((&beamOrigins[0]), 247);
                state = NANO_DRAGO_SINGLE_BEAM_STEP_CHARGE;
            }
            break;
        case NANO_DRAGO_SINGLE_BEAM_STEP_CHARGE:
            play_persistent_sound(0x4003AD1E, this, &position, 0, 0);
            if (frame >= 20.0f) {
                capture_beam_origins();
                new TObjNanoDragoSingleBeam(&beamOrigins[0], &target->body_center, !(actorFlags & 0x01000000), this);
                spawn_beam_particle(0);
                play_sound_effect(0x4003A527, &position, 0, 0);
                state = NANO_DRAGO_SINGLE_BEAM_STEP_HOLD;
            }
            break;
        }
        VecCopy(&move_destination, &target->body_center);
        enemy_turn_half_toward_dest(this);
        advance_animation();
        if (!(actorFlags & 0x01000000)) {
            apply_actor_gravity(this, 0, 0.0f);
        }
        update_collisions();
        remainingFrames = state_timer - 1;
        state_timer = remainingFrames;
        if (remainingFrames <= 0) {
            state = NANO_DRAGO_SINGLE_BEAM_STEP_DONE;
        }
        break;
    case NANO_DRAGO_SINGLE_BEAM_STEP_DONE:
        if (actorFlags & 0x01000000) {
            resume_action = NANO_DRAGO_MODE_IDLE;
            this->update_if_active(NANO_DRAGO_MODE_FLIGHT);
            return;
        }
        this->update_if_active(NANO_DRAGO_MODE_IDLE);
        break;
    }
}

void TObjEneNanoDrago::update_multi_beam_state() {
    s32 r;
    s32 i;
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        clear_flags_30();
        r = 0;
        if (!(actorFlags & 0x01000000)) {
            r = collect_beam_targets();
        }
        if (r > 0) {
            requested_action = 2;
            state_timer = 90;
            state = NANO_DRAGO_MULTI_BEAM_STEP_WIND_UP;
        } else if (actorFlags & 0x01000000) {
            this->update_if_active(NANO_DRAGO_MODE_FLIGHT);
        } else {
            this->update_if_active(NANO_DRAGO_MODE_IDLE);
        }
        behavior_flags &= ~0x40000;
        break;
    case NANO_DRAGO_MULTI_BEAM_STEP_WIND_UP:
    case NANO_DRAGO_MULTI_BEAM_STEP_CHARGE:
    case NANO_DRAGO_MULTI_BEAM_STEP_HOLD:
        switch (state) {
        case NANO_DRAGO_MULTI_BEAM_STEP_WIND_UP:
            if (frame >= 5.0f) {
                capture_beam_origins();
                spawn_particle_effect(&beamOrigins[0], 247);
                spawn_particle_effect(&beamOrigins[1], 247);
                state = NANO_DRAGO_MULTI_BEAM_STEP_CHARGE;
            }
            break;
        case NANO_DRAGO_MULTI_BEAM_STEP_CHARGE:
            play_persistent_sound(0x4003AD1E, this, &position, 0, 0);
            if (frame >= 20.0f) {
                capture_beam_origins();
                for (i = 0; i < beamTargetCount; i++) {
                    spawn_targeted_beam(i);
                }
                state = NANO_DRAGO_MULTI_BEAM_STEP_HOLD;
            }
            break;
        }
        advance_animation();
        apply_actor_gravity(this, 0, 0.0f);
        update_collisions();
        state_timer--;
        if (state_timer <= 0) {
            state_timer = 45;
            requested_action = 1;
            state = NANO_DRAGO_MULTI_BEAM_STEP_WANDER;
        }
        break;
    case NANO_DRAGO_MULTI_BEAM_STEP_WANDER:
        enemy_wander_home(speed, 100.0f, 100.0f, movementParameters->turn_speed);
        advance_animation();
        apply_actor_gravity(this, 0, 0.0f);
        update_collisions();
        if (is_passing_frame(4.0f) || is_passing_frame(20.0f)) {
            play_sound_effect(0x4003AD23, &position, 0, 0);
        }
        if (find_nearest_visible_player(this, NULL, 50.0f) != NO_ENTITY_ID) {
            this->update_if_active(NANO_DRAGO_MODE_FLIGHT);
        } else {
            state_timer--;
            if (state_timer <= 0) {
                this->update_if_active(NANO_DRAGO_MODE_IDLE);
            }
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    }
}

void TObjEneNanoDrago::update_flight_state() {
    Vec v;
    actorFlags &= ~ACTOR_FLAG_ON_GROUND;
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        state = NANO_DRAGO_FLIGHT_STEP_FLY;
        if (actorFlags & 0x01000000) {
            if (behavior_flags & 0x40000) {
                VecCopy((Vec *)(&moveDestination), (const Vec *)(&home_position));
                calc_velocity_toward_destination(this, position, moveDestination, speed);
                behavior_flags &= ~0x40000;
                clear_flags_30();
                flightHeight = 50.0f;
            } else {
                find_target_in_range(movementParameters->search_range);
                calc_velocity_toward_destination(this, position, moveDestination, speed);
            }
            requested_action = 7;
        } else {
            actorFlags |= 0x01000000;
            requested_action = 6;
            flightHeight = 0.0f;
            find_target_in_range(movementParameters->search_range);
            if (target != 0) {
                VecCopy(&v, (const Vec *)(&position));
                subtract_vector(&v, &target->position);
                find_open_direction(&v);
                calc_velocity_toward_destination(this, position, moveDestination, speed);
            } else {
                VecCopy((Vec *)(&moveDestination), (const Vec *)(&home_position));
                calc_velocity_toward_destination(this, position, moveDestination, speed);
            }
        }
        break;
    case NANO_DRAGO_FLIGHT_STEP_FLY:
        advance_animation();
        calc_velocity_toward_destination(this, position, moveDestination, get_float_parameter(0));
        if (flightHeight < 50.0f) {
            s32 ok = 1;
            if (requested_action == 6 && frame < 22.0f) {
                ok = 0;
            }
            if (ok != 0) {
                flightHeight += 2.2f;
            }
            update_collisions();
            if (is_action_passing_frame(6, 22.0f)) {
                spawn_particle_effect(&position, 240);
                play_sound_effect(0x4003AD20, &position, 0, 0);
            }
        } else {
            velocity.y = 0.0f;
            VecCopy((Vec *)(&prev_position), (const Vec *)(&position));
            vec3_add_to(&position, &velocity);
            if (xz_distance_squared((Vec *)(&position), (Vec *)(&moveDestination)) <=
                (10.0f + speed) * (10.0f + speed)) {
                state = NANO_DRAGO_FLIGHT_STEP_LAND;
                velocity.z = 0.0f;
                velocity.x = 0.0f;
            }
            if (is_passing_frame(10.0f)) {
                spawn_particle_effect(&position, 240);
                play_sound_effect(0x4003AD20, &position, 0, 0);
            }
            refresh_collision_body_centers();
        }
        if (flightHeight > 15.0f) {
            turn_toward_direction(movementParameters->turn_speed * 2, &velocity);
        }
        project_actor_to_ground(this, &position, 0);
        break;
    case NANO_DRAGO_FLIGHT_STEP_LAND:
        bodies[1].flags |= COLLISION_BODY_ENABLED;
        advance_animation();
        flightHeight += -2.3f;
        if (flightHeight <= 0.0f) {
            flightHeight = 0.0f;
            actorFlags |= ACTOR_FLAG_ON_GROUND;
            actorFlags &= ~0x01000000;
            velocity.y = 0.0f;
            if (requested_action != 8) {
                this->update_if_active(NANO_DRAGO_MODE_IDLE);
            }
        } else if (requested_action == 7) {
            if (flightHeight <= 2.3f * (40.0f + 1.0f / blend_speed)) {
                requested_action = 8;
            }
        } else {
            s32 t = (s32)frame;
            if (t == 20 || t == 40) {
                spawn_particle_effect(&position, 240);
            }
        }
        if (is_action_passing_frame(8, 42.0f)) {
            play_sound_effect(0x4003AD23, &position, 0, 0);
        }
        check_object_collisions();
        apply_actor_gravity(this, 0, 0.0f);
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        if (next_action != NANO_DRAGO_MODE_KNOCKBACK && next_action != NANO_DRAGO_MODE_DYING) {
            flightHeight = 0.0f;
        }
        bodies[1].flags &= ~COLLISION_BODY_ENABLED;
        behavior_flags &= ~0x40000;
        break;
    }
}

void TObjEneNanoDrago::update_growth_state() {
    f32 t;
    f32 v;

    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        if (!((actorFlags) & 0x01000000) && growth_count < 4) {
            growth_count++;
            requested_action = 5;
            state = ENEMY_CUSTOM_STATE_RUN;
            scale.y = 0.1f + scale.x;
            spawn_particle_effect(&body_center, 250);
            speed = movementParameters->move_speed * scale.x;
            play_sound_effect(0x4003A824, (Vec *)&position, 0, 0);
            atp += 8;
            base_atp += 8;
        } else {
            scale.y = scale.x;
            state = ENEMY_CUSTOM_STATE_LEAVE;
        }
    case ENEMY_CUSTOM_STATE_RUN:
        advance_animation();
        apply_actor_gravity(this, 0, 0.0f);
        update_collisions();
        t = scale.y;
        v = 0.0016000001f + scale.x;
        scale.x = (v < t) ? v : t;
        if (requested_action != 5) {
            (state) = ENEMY_CUSTOM_STATE_LEAVE;
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        scale.x = scale.y;
        (behavior_flags) &= 0xFFFDFFFE;
        (next_action) = NANO_DRAGO_MODE_CIRCLING;
        break;
    }
}

void TObjEneNanoDrago::update_knockback_state() {
    s16 previousHp;
    s16 animation;
    TObjBase *entity;
    s32 retaliate;
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        animation = 3;
        actorFlags = (s32)(actorFlags & 0xFFDFFFFF);
        if (actorFlags & 0x01000000) {
            animation = 10;
        }
        requested_action = animation;
        spawn_particle_effect(&body_center, 242);
        play_sound_effect(0x40039E22, &position, 0, 0);
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        advance_animation();
        if (!(actorFlags & 0x01000000)) {
            Vec v = body_center;
            v.x += velocity.x;
            v.z += velocity.z;
            if (check_path_obstructed(this, &v) == 0) {
                move_with_wall_slide(this);
            } else {
                velocity.x = velocity.z = 0.0f;
            }
            velocity.x *= 0.5f;
            velocity.z *= 0.5f;
        }
        apply_actor_gravity(this, 0, 0.0f);
        update_collisions();
        if ((u32)action_flags != 8U) {
            state = ENEMY_CUSTOM_STATE_LEAVE;
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        retaliate = 0;
        actorFlags = (s32)(actorFlags & ~ACTOR_FLAG_HIT);
        behavior_flags = (s32)(behavior_flags & 0xFFFFFFFE);
        resume_action = NANO_DRAGO_MODE_CIRCLING;
        previousHp = referenceHp;
        if (((s32)(previousHp - hp) > (s32)(previousHp / 4)) && !(actorFlags & 2)) {
            entity = find_entity_by_id(attacker_id);
            if (entity != 0) {
                retaliate = 1;
                if ((actorFlags & 0x01000000) &&
                    (xz_distance_squared((Vec *)(&position), &entity->position) > 400.0f)) {
                    retaliate = 0;
                }
            }
        }
        if (retaliate == 1) {
            targetId = (u16)attacker_id;
            next_action = NANO_DRAGO_MODE_SINGLE_BEAM;
        } else if (actorFlags & 0x01000000) {
            this->update_if_active(NANO_DRAGO_MODE_FLIGHT);
            resume_action = (s32)previous_action;
        } else {
            this->update_if_active(NANO_DRAGO_MODE_IDLE);
        }
        referenceHp = (s16)hp;
        break;
    }
}

#pragma push
#pragma dont_inline off
#pragma inline_depth(4)

void TObjEneNanoDrago::update_dying_state() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        refresh_lobby_state();
        send_entity_set_flags();
        timer = 30;
        play_sound_effect(0x4003A825, &position, 0, 0);
        if (actorFlags & 0x01000000) {
            descentSpeed = (f32)(0.015384615f * -flightHeight);
            requested_action = 11;
            state = NANO_DRAGO_DYING_STEP_FALL_FROM_FLIGHT;
            return;
        }
        requested_action = 4;
        state = NANO_DRAGO_DYING_STEP_FALL_DOWN;
        return;
    case NANO_DRAGO_DYING_STEP_FALL_DOWN:
        advance_animation();
        apply_actor_gravity(this, 0, 0.0f);
        if (frame >= 30.0f) {
            spawn_particle_effect((&position), 240);
            state = NANO_DRAGO_DYING_STEP_DELAY;
            return;
        }
        break;
    case NANO_DRAGO_DYING_STEP_FALL_FROM_FLIGHT:
        advance_animation();
        apply_actor_gravity(this, 0, 0.0f);
        {
            f32 lim = 0.0f;
            flightHeight = max_float(flightHeight + descentSpeed, lim);
        }
        if (frame >= 30.0f) {
            spawn_particle_effect((&position), 240);
            play_sound_effect(0x40039E22, &position, 0, 0);
            state = NANO_DRAGO_DYING_STEP_DELAY;
            return;
        }
        break;
    case NANO_DRAGO_DYING_STEP_DELAY:
        timer = (timer - 1);
        if (timer <= 0) {
            spawn_ground_effect(&position, 30);
            spawn_dead_spot_kind1_scale7_5(&position, 15);
            state = NANO_DRAGO_DYING_STEP_SINK;
            return;
        }
        break;
    case NANO_DRAGO_DYING_STEP_SINK:
        sinkingOffset = (f32)(sinkingOffset - 0.3f);
        if (sinkingOffset < (-15.0f)) {
            queue_destruction();
        }
        break;
    }
}

#pragma pop

void TObjEneNanoDrago::wander_around(Vec *center, f32 radius) {
    s32 ang;
    f32 r;
    if (xz_distance_squared((Vec *)&this->position, (Vec *)&this->moveDestination) < 400.0f) {
        ang = (s32)(DEGREES_TO_ANGLE * (360.0f * random_ratio()));
        r = 0.4f * (radius * (1.0f + random_ratio()));
        this->moveDestination.x = __fmadds(r, cos_table_lookup(ang), center->x);
        this->moveDestination.z = __fmadds(r, sin_table_lookup(ang), center->z);
    }
    VecCopy(&this->move_destination, (const Vec *)&this->moveDestination);
    this->enemy_turn_toward_dest(this->movementParameters->turn_speed);
    enemy_set_heading_velocity(this->speed, this, this->rotation.y);
    move_with_wall_slide(this);
}

void TObjEneNanoDrago::spawn_beam_particle(s32 i) {
    Angle3 v;
    v.x = rotation.y + ANGLE_DEGREES(90);
    v.y = 0;
    v.z = ANGLE_DEGREES(90);
    spawn_directional_particle(&beamOrigins[i], &v, 253);
}

void TObjEneNanoDrago::spawn_targeted_beam(s32 targetIndex) {
    Angle3 beam_rotation;
    s32 originIndex;
    s32 spreadAngle;
    if (find_entity_by_id(beamTargetIds[targetIndex]) != 0) {
        originIndex = targetIndex & 1;
        beam_rotation.x = 0;
        spreadAngle = ANGLE_DEGREES(45);
        if (originIndex != 0) {
            spreadAngle = -ANGLE_DEGREES(45);
        }
        beam_rotation.y = rotation.y + spreadAngle;
        beam_rotation.z = 0;
        new TObjNanoDragoTargetedBeam(&beamOrigins[originIndex], beamTargetIds[targetIndex], &beam_rotation,
                                      targetIndex * 3, entity_id);
    }
}

void TObjEneNanoDrago::request_growth() {
    if (!(behavior_flags & 0x20000)) {
        this->update_if_active(NANO_DRAGO_MODE_GROWTH);
        behavior_flags = (s32)(behavior_flags | 0x20000 | 1);
    }
}

void TObjEneNanoDrago::update_proximity_state() {
    switch (mode) {
    case NANO_DRAGO_MODE_IDLE:
        if (is_actor_cadence_frame(30)) {
            if (find_nearest_visible_player(this, NULL, movementParameters->search_range) != NO_ENTITY_ID) {
                select_nearest_target(movementParameters->search_range);
                if (behavior_flags & 0x40000) {
                    begin_hidden_flight();
                } else {
                    this->update_if_active(NANO_DRAGO_MODE_CIRCLING);
                }
            }
        }
        break;
    case NANO_DRAGO_MODE_FLIGHT:
        break;
    case NANO_DRAGO_MODE_CIRCLING:
        if (find_nearest_visible_player(this, NULL, 50.0f) != NO_ENTITY_ID) {
            this->update_if_active(NANO_DRAGO_MODE_FLIGHT);
            resume_action = NANO_DRAGO_MODE_CIRCLING;
        } else if (find_nearest_visible_player(this, NULL, 50.0f + movementParameters->search_range) == NO_ENTITY_ID) {
            this->update_if_active(NANO_DRAGO_MODE_IDLE);
        }
        break;
    }
}

void TObjEneNanoDrago::begin_hidden_flight() {
    Vec v;
    v.y = 0.0f;
    v.x = 0.0f;
    v.z = -150.0f;
    push_matrix_from(&identity_matrix);
    rotate_matrix_y(0, rotation.y);
    rotate_vector_by_matrix(0, &v, &v);
    pop_matrix();
    vec3_add_to(&position, &v);
    VecCopy((Vec *)&prev_position, (const Vec *)&position);
    actorFlags |= 0x01000000;
    this->update_if_active(NANO_DRAGO_MODE_FLIGHT);
    resume_action = NANO_DRAGO_MODE_CIRCLING;
    refresh_collision_body_centers();
}

void TObjEneNanoDrago::trigger_hit_camera_shake(TObjChara *victim) {
    if ((victim == get_player_by_client_id(0)) && ((s32)cameraShakeCooldown <= 0)) {
        cameraShakeCooldown = 30;
        TCameraCtrl::set_shake_preset(CAMERA_SHAKE_HEAVY);
    }
}

void TObjEneNanoDrago::update_fade_in_state() {
    s32 flags;
    s32 stateFlags;

    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        behavior_flags = (s32)(behavior_flags | 4);
        flags = actorFlags | ACTOR_FLAG_INVULNERABLE;
        actorFlags = flags;
        requested_action = 0;
        play_area_sound_effect(&body_center);
        ((TObjEnemyColorFade *)(&appearFade))->start_fade_in();
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        advance_animation();
        if (appearFade.advance_toward_max() == 1) {
            state = ENEMY_CUSTOM_STATE_LEAVE;
        }
        update_collisions();
        return;
    case ENEMY_CUSTOM_STATE_LEAVE:
        stateFlags = behavior_flags;
        behavior_flags = (s32)(stateFlags & ~5);
        actorFlags = (s32)(actorFlags & ~ACTOR_FLAG_INVULNERABLE);
        this->update_if_active(NANO_DRAGO_MODE_IDLE);
        break;
    }
}

void TObjEneNanoDrago::add_target_in_front_arc(TObjChara *candidate) {
    f32 dx;
    int heading;
    if ((((beamTargetCount < 12) && (candidate != 0)) && (candidate != this)) &&
        (!(candidate->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE)))) {
        Vec v = candidate->position;
        subtract_vector(&v, &position);
        if (!(((v.x * v.x) + (v.z * v.z)) > 160000.0f)) {
            dx = v.x;
            heading = (-((s32)(RADIANS_TO_ANGLE * atan2_float(v.z, dx)))) + ANGLE_DEGREES(90);
            if (angle_difference_abs(heading, rotation.y) <= ANGLE_DEGREES(15)) {
                s16 id = candidate->get_entity_id();
                u16 *ids = beamTargetIds;
                ids[beamTargetCount++] = id;
            }
        }
    }
}

s32 TObjEneNanoDrago::collect_beam_targets() {
    s32 i;
    TObjPlayer *candidate;
    beamTargetCount = 0;
    for (i = 0; i < registered_player_count + registered_enemy_count; i++) {
        candidate = TObjPlayer::get_player_data(i);
        if (TObjCollidable::is_valid_and_active(candidate)) {
            add_target_in_front_arc(candidate);
        }
    }
    return beamTargetCount;
}

void TObjEneNanoDrago::capture_beam_origins() {
    f32 modelScale;
    push_matrix_from(&identity_matrix);
    translate_matrix(0, position.x, (f32)(flightHeight + (position.y + sinkingOffset)), position.z);
    rotate_matrix_y(0, rotation.y);
    modelScale = scale.x;
    scale_matrix(0, modelScale, modelScale, modelScale);
    calc_joint_matrices(frame);
    pop_matrix();
    get_anim_node_position(85, &beamOrigins[0]);
    get_anim_node_position(84, &beamOrigins[1]);
}

void TObjEneNanoDrago::update_attack_parameters() {
    nano_drago_single_beam_speed = get_float_parameter(1);
    nano_drago_beam_speed = get_float_parameter(2);
    nano_drago_beam_homing = get_float_parameter(3);
    nano_drago_beam_homing_gain = get_float_parameter(4);
    nano_drago_single_beam_power = get_int_parameter(0);
    nano_drago_beam_power = get_int_parameter(1);
}

#pragma push
#pragma opt_common_subs off
// pool_data off: find_open_direction reaches its two Vecs and the angle double with a lis/addi each.
#pragma pool_data off
// The probe step and the zeroed offset find_open_direction rotates around the drago.
const Vec find_open_direction_probe_step = { 200.0f, 0.0f, 0.0f };
const Vec find_open_direction_zero_vec = { 0.0f, 0.0f, 0.0f };

void TObjEneNanoDrago::find_open_direction(Vec *direction) {
    s32 ang;
    s32 best;
    s32 i;
    f32 bias;
    f32 bestv;
    f32 d;
    CsnHit *h;
    ang = (s32)(RADIANS_TO_ANGLE * atan2_float(direction->x, direction->z));
    bestv = 0.0f;
    best = ang;
    push_matrix_from(&identity_matrix);
    {
        Vec v = find_open_direction_probe_step;
        rotate_matrix_y(0, ang);
        i = 0;
        bias = 20.0f;
        for (; i < 3; i++) {
            matrix_mult_vec(0, &v, &moveDestination);
            vec3_add_to(&moveDestination, &body_center);
            h = csnVector(&body_center, &moveDestination, -1);
            if (h == NULL) {
                pop_matrix();
                return;
            }
            d = vec_xz_distance((Vec *)(&position), &h->contact->point) - bias;
            if (bestv < d) {
                bestv = d;
                best = ang;
            }
            rotate_matrix_y(0, ANGLE_DEGREES(120));
            ang += ANGLE_DEGREES(120);
        }
    }
    pop_matrix();
    push_matrix_from(&identity_matrix);
    {
        Vec v2 = find_open_direction_zero_vec;
        v2.x = bestv;
        rotate_matrix_y(0, best);
        matrix_mult_vec(0, &v2, &moveDestination);
        vec3_add_to(&moveDestination, &body_center);
        pop_matrix();
    }
}

#pragma pop

s32 TObjEneNanoDrago::update_action_hold_status() {
    if (TObjChara::update_action_hold_status() != 0) {
        clear_state7_flag();
        return 1;
    }
    return 0;
}

// The hook update_action_hold_status calls: a drago still hidden in flight (behavior_flags bit 18)
// lands back home; otherwise a pending appear (next_action NANO_DRAGO_MODE_FADE_IN) is dropped, as in
// TObjEneDubchik::clear_state7_flag.
void TObjEneNanoDrago::clear_state7_flag() {
    if (behavior_flags & 0x40000) {
        behavior_flags &= ~0x40000;
        VecCopy(&position, &home_position);
        project_actor_to_ground(this, &position, NULL);
        return;
    }
    if (next_action == NANO_DRAGO_MODE_FADE_IN) {
        behavior_flags &= ~1;
        update_if_active(NANO_DRAGO_MODE_IDLE);
    }
}
