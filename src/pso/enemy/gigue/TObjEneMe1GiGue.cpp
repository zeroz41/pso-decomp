#include "pso/enemy/EnemyPlacement.h"
#include "pso/enemy/EnemyMovement.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/enemy/EnemyTargeting.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "pso/system/AreaSound.h"
#include "pso/player/PlayerAttackParams.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/npc/NpcAnimationBinding.h"
#include "pso/technique/TTecZarua.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include <ginja/ChunkModelDraw.h>
#include <dolphin/mtx.h>
#include "pso/player/TObjPlayer.h"
#include "pso/player/PlayerCommands.h"
#include "pso/object/base/TObjChara.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/enemy/gigue/TObjEneMe1GiGue.h"
#include "pso/enemy/deldepth/DelDepthData.h"
#include "pso/map/FloorArea.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixReflect.h>
#include <ginja/AngleLookup.h>
#include "pso/render/render_util.h"
#include <ginja/ProjectedStripDraw.h>
#include <ginja/MatrixStack.h>
#include "pso/system/vector.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "pso/boss/darkfalz/TBoss4Type2.h"
#include "pso/enemy/gigue/TObjEneMe1GiGueBarrier.h"
#include "pso/enemy/gigue/TObjEneMe1GiGueMissile.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/technique/TTecJelin.h"
#include "pso/enemy/TObjEnemyColorFade.h"
#include <stddef.h>
#include "pso/enemy/gigue/TObjEneMe1GiGueHomingShot.h"
#include "pso/render/NinjaUtil.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixTransforms.h>
#include <ginja/DebugFont.h>
#include "pso/map/CsnQuery.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/effect/TBreakUpMdl.h"
#include "pso/network/TLobby.h"
#include <ginja/TextureState.h>
#include "pso/system/task/TObject.h"
#include "pso/system/SoundEffect.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/task/TMainTask.h"
#include "pso/object/TObjControl.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/render/model_render_state.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/npc/TargetPlayerLookup.h"
#include "pso/object/base/TObjBase.h"
#include "pso/player/PlayerSlots.h"
#include "pso/enemy/BattleParamTables.h"
#include "AngleUnits.h"
#include "pso/object/base/EntityId.h"
#include "fused.h"
#include "pso/enemy/EnemyRtIndex.h"

player_stats *ene_me1_gigue_boss_id;
AttackParams *gigue_attack_params;
ActorParamBlock *gigue_resistance_params;
GiGueParameters *me1_gi_gue_param_table;
BmlResource *gigue_resource;
TBreakUpMdlData *gigue_breakup_model;
f32 gigue_missile_speed;
f32 gigue_shot_speed;
f32 gigue_shot_homing;
f32 gigue_shot_homing_step;
s32 gigue_missile_power;
s32 gigue_shot_power;

const char *me1_gi_gue_model_filename_table[4] = {
    "gi_gue_all.nj",
    "gi_gue_missile.nj",
    "gi_gue_barrier.nj",
    NULL,
};

const char *me1_gi_gue_motion_filename_table[10] = {
    "damage_gi_gue_all.njm",  "fire_gi_gue_all.njm",
    "missile_gi_gue_all.njm", "move_gi_gue_all.njm",
    "wait_gi_gue_all.njm",    "rot_gi_gue_missile.njm",
    "exp_exp_barrier.njm",    "on_on_barrier.njm",
    "redu_redu_barrier.njm",  NULL,
};

BmlResourceDescriptor gigue_bml_descriptor = {
    "bm_ene_gi_gue.bml", me1_gi_gue_model_filename_table, me1_gi_gue_motion_filename_table, 3, 9,
};

const char *gigue_low_model_names[4] = {
    "lo_gi_gue_all.nj",
    "gi_gue_missile.nj",
    "gi_gue_barrier.nj",
    NULL,
};

const char *gi_gue_njm_name_table[10] = {
    "damage_gi_gue_all.njm",  "fire_gi_gue_all.njm",
    "missile_gi_gue_all.njm", "move_gi_gue_all.njm",
    "wait_gi_gue_all.njm",    "rot_gi_gue_missile.njm",
    "exp_exp_barrier.njm",    "on_on_barrier.njm",
    "redu_redu_barrier.njm",  NULL,
};

BmlResourceDescriptor gigue_low_bml_descriptor = {
    "bm_ene_gi_gue_low.bml", gigue_low_model_names, gi_gue_njm_name_table, 3, 9,
};

TObjMotionAction gigue_enemy_param_table[9] = {
    { MOTION_MODE_CHAIN, 0, 4, 0.7f, 0 },   { MOTION_MODE_LOOP, 1, 3, 0.7f, 0x1 },
    { MOTION_MODE_CHAIN, 0, 2, 0.6f, 0x4 }, { MOTION_MODE_CHAIN, 7, 1, 0.6f, 0x4 },
    { MOTION_MODE_CHAIN, 0, 0, 0.5f, 0x8 }, { MOTION_MODE_CHAIN, 7, 0, 0.5f, 0x8 },
    { MOTION_MODE_CHAIN, 7, 3, 0.7f, 0x1 }, { MOTION_MODE_LOOP, 7, 3, 0.7f, 0x1 },
    { MOTION_MODE_CHAIN, 0, 3, 0.7f, 0x1 },
};

EnemyMoveParams gigue_move_params = {
    150.0f,
    0.46296296f,
    0x300,
    { 0x1E0000, 0, 1, 0 },
};

// clang-format off
CollisionBody gigue_collision_bodies[2] = {
    { { 0.0f, 15.0f, 0.0f }, 15.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 15.0f, 0.0f }, 12.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_LOW | COLLISION_BODY_INVULNERABLE | COLLISION_BODY_NO_LOCK_ON, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on

const char *me1_gi_gue_name = "TObjEneMe1GiGue";

void TObjEneMe1GiGue::load_params_from_table(s32 i) {
    model = gigue_resource->models[i].model;
    texlist = gigue_resource->models[i].texlist;
}

void TObjEneMe1GiGue::update_attack() {}

f32 TObjEneMe1GiGue::get_gigue_float_parameter(s32 i) {
    return me1_gi_gue_param_table->floats[i];
}

s32 TObjEneMe1GiGue::get_gigue_int_parameter(s32 i) {
    return me1_gi_gue_param_table->ints[i];
}

void TObjEneMe1GiGue::run_miss_reaction() {}

void TObjEneMe1GiGue::run_move_action() {}

void TObjEneMe1GiGue::run_attack_action() {}

void TObjEneMe1GiGue::run_idle_action() {}

TObjEneMe1GiGue::TObjEneMe1GiGue(TObject *parent, EnemyPlacement *set_data) : TObjEnemyCustom(parent) {
    m_name = me1_gi_gue_name;
    apply_set_data(set_data);
    VecCopy(&move_origin, VecCopy(&move_destination, &position));
    motion_list = gigue_resource->motions;
    variant = 0;
    add_target_attributes(0x11);
    state36C = set_data->state;
    load_params_from_table(variant);
    action_table = gigue_enemy_param_table;
    set_action_table(action_table);
    init_collision_body_parts(this, gigue_collision_bodies, 2);
    bodies[1].flags &= ~COLLISION_BODY_ENABLED;
    movementParameters = &gigue_move_params;
    bind_enemy_combat_stats(ene_me1_gigue_boss_id, gigue_attack_params, gigue_resistance_params);
    update_direction();
    load_params();
    requested_action = 0;
    set_animation(requested_action);
    set_requested_action(requested_action);
    hp = hpmax;
    tp = tpmax;
    referenceHp = hp;
    update_prev_position();
    initialize_enemy_photon_effect(this);
    pad_38c = 0;
    scale.x = 1.0f;
    moveSpeed = movementParameters->move_speed * scale.x;
    VecCopy(&home_position, &position);
    VecCopy(&moveDestination, &position);
    barrierChance = 0.5f + parameters[3];
    techniqueChance = 0.5f + parameters[4];
    entryHeight = 150.0f + parameters[2];
    if (entryHeight < 0.0f) {
        entryHeight = 0.0f;
    }
    if ((s32)parameters[0] >= 1) {
        behavior_flags |= 0x40000;
        if (parameters[1] < 1.0f) {
            parameters[1] = 50.0f;
        }
        set_flags_30();
    }
    cameraShakeCooldown = 0;
    approachCount = 0;
    set_param(RT_INDEX_GI_GUE);
    sinkingOffset = 0.0f;
    volleyCount = 0;
    if (behavior_flags & 0x40000) {
        init_move();
    } else {
        start_appear();
    }
    project_actor_to_ground(this, &position, 0);
    flightHeight = 0.0f;
    cameraFade.activate_and_dispatch();
    set_actor_flags(0x01000000);
    VecCopy(&prev_position, &position);
    clear_lobby_object_state();
}

TObjEneMe1GiGue::~TObjEneMe1GiGue() {
    free_collision_body_parts(this);
}

void TObjEneMe1GiGue::load_resources() {
    if (is_split_screen()) {
        gigue_resource = new BmlResource(1, &gigue_low_bml_descriptor, 0, 0, NULL);
    } else {
        gigue_resource = new BmlResource(1, &gigue_bml_descriptor, 0, 0, NULL);
    }
    ene_me1_gigue_boss_id = register_boss(26);
    gigue_attack_params = dispatch_shared_handler_b(26);
    gigue_resistance_params = register_object(26);
    me1_gi_gue_param_table = (GiGueParameters *)dispatch_shared_handler_a(26);
    gigue_breakup_model = new TBreakUpMdlData(gigue_resource->models->model);
    TObjEneMe1GiGueMissile::init_global();
    TObjEneMe1GiGueBarrier::init_global();
    {
        NpcAnimationBinding binding = { gigue_resource->motions, gigue_enemy_param_table, 0, 1, 9 };
        TObjNpcEnemy::register_animated_chunk(0x41, gigue_resource->models->model, gigue_resource->models->texlist,
                                              &binding, gigue_collision_bodies[0].radius, 15.0f);
    }
}

void TObjEneMe1GiGue::delete_barrier() {
    TObjEneMe1GiGueBarrier::free_global();
    TObjEneMe1GiGueMissile::free_global();
    if (gigue_breakup_model != NULL) {
        delete gigue_breakup_model;
        gigue_breakup_model = NULL;
    }
    if (gigue_resource != NULL) {
        delete gigue_resource;
        gigue_resource = NULL;
    }
}

void *TObjEneMe1GiGue::create(EnemyPlacement *set_data) {
    TObjControl *parent = new TObjControl(tl_04);
    return new TObjEneMe1GiGue(parent, set_data);
}

void TObjEneMe1GiGue::run_task() {
    if (check_demo_mode() == 1) {
        load_params();
        run_demo_task();
        return;
    }
    target = static_cast<TObjChara *>(find_active_entity_by_id(targetId));
    release_destroyed_target();
    update_proximity_state();
    if (mode != next_action) {
        if ((s32)state != ENEMY_CUSTOM_STATE_LEAVE) {
            state = ENEMY_CUSTOM_STATE_LEAVE;
            dispatch_state();
        }
        mode = next_action;
        state = ENEMY_CUSTOM_STATE_ENTER;
    }
    dispatch_state();
    if ((s32)state == ENEMY_CUSTOM_STATE_LEAVE) {
        state = ENEMY_CUSTOM_STATE_LEAVE;
        dispatch_state();
        mode = next_action;
        state = ENEMY_CUSTOM_STATE_ENTER;
    }
    VecCopy(&body_center, &position);
    body_center.y += 15.0f + flightHeight;
    bodies[0].offset.y = 25.0f + flightHeight;
    if (!(behavior_flags & 0x40000)) {
        submit_cursor_candidate(this, -1);
        minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
    }
    if (cameraShakeCooldown > 0) {
        cameraShakeCooldown--;
    }
    bodies[0].flags &= ~(COLLISION_BODY_LOW | COLLISION_BODY_HIGH);
    if (flightHeight > 5.0f) {
        bodies[0].flags |= COLLISION_BODY_HIGH;
    } else {
        bodies[0].flags |= COLLISION_BODY_LOW;
    }
    cameraFade.update();
    if (xz_distance_squared(&position, &prev_position) > 2500.0f) {
        VecCopy(&position, &prev_position);
    }
    VecCopy(&prev_position, &position);
}

void TObjEneMe1GiGue::dispatch_state() {
    switch (mode) {
    case GIGUE_MODE_IDLE:
        update_idle_state();
        return;
    case GIGUE_MODE_CIRCLE:
        update_circling_state();
        return;
    case GIGUE_MODE_ATTACK:
        update_attack();
        return;
    case GIGUE_MODE_MISS:
        update_state_machine();
        return;
    case GIGUE_MODE_HIT:
        update_hit_reaction();
        return;
    case GIGUE_MODE_BREAK_APART:
        break_apart();
        return;
    case GIGUE_MODE_MULTI_SHOT:
        update_multi_shot_state();
        return;
    case GIGUE_MODE_MISSILE:
        update_missile_state();
        return;
    case GIGUE_MODE_TECHNIQUE:
        update_technique_state();
        return;
    case GIGUE_MODE_BARRIER:
        action();
        return;
    case GIGUE_MODE_RUSH_ATTACK:
        update_rush_attack();
        return;
    case GIGUE_MODE_APPEAR:
        init();
        return;
    case GIGUE_MODE_LANDING:
        update_landing_state();
        break;
    }
}

#pragma fp_contract on

void TObjEneMe1GiGue::render() {
    s32 vis;
    s32 ok;

    if (actorFlags & ACTOR_FLAG_HIDDEN) {
        return;
    }
    if (get_current_floor_area() == AREA_TOWER) {
        vis = classify_actor_view_detail(600.0f, 600.0f, 20.0f);
    } else {
        vis = classify_actor_view_detail(150.0f, 400.0f, 20.0f);
    }
    if (vis == 0) {
        return;
    }
    if (check_demo_mode() != 1 && (behavior_flags & 0x40000)) {
        return;
    }
    saved_model_render_flags = model_render_flags;
    if (cameraFade.updateFromCamera(&body_center) != 0) {
        cameraFade.set_flags_and_apply_damage_color();
        if (defer_render() != 0) {
            model_render_flags = saved_model_render_flags;
            return;
        }
    }
    set_texture_list(texlist);
    select_actor_lighting(this);
    toggle_particle_effect();
    ok = 1;
    push_matrix();
    translate_matrix(0, position.x, flightHeight + (position.y + sinkingOffset), position.z);
    rotate_matrix_y(NULL, rotation.y);
    model_render_flags &= ~0x400;
    if (check_demo_mode() == 1) {
        draw_chunk_object(model);
    } else if (behavior_flags & 4) {
        if (appearFade.has_visible_opacity()) {
            appearFade.set_flags_and_apply_damage_color();
            if (vis == 1) {
                set_motion_packed_rotation();
                draw();
                clear_motion_packed_rotation();
            } else {
                set_motion_packed_rotation();
                draw_motion_model();
                clear_motion_packed_rotation();
            }
            appearFade.clear_flag_and_notify();
        } else {
            ok = 0;
        }
    } else {
        if (vis == 1) {
            set_motion_packed_rotation();
            draw();
            clear_motion_packed_rotation();
        } else {
            set_motion_packed_rotation();
            draw_motion_model();
            clear_motion_packed_rotation();
        }
    }
    pop_matrix();
    restore_scene_lighting();
    end_effect_render();
    if (!(actorFlags & ACTOR_FLAG_DEAD) && ok != 0) {
        Vec v;
        v.x = v.y = v.z = FUSED_SUB_MUL(1.0f, 0.01f, flightHeight) * (5.0f * scale.x);
        draw_ground_shadow(&v, 0);
    }
    cameraFade.clear_flag_and_notify();
    model_render_flags = saved_model_render_flags;
}

#pragma fp_contract reset

void TObjEneMe1GiGue::run_demo_task() {}

void TObjEneMe1GiGue::update_idle_state() {
    if (behavior_flags & 0x40000) {
        return;
    }
    switch (state) {
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    case ENEMY_CUSTOM_STATE_ENTER:
        requested_action = 1;
        state = GIGUE_IDLE_STEP_WANDER;
        state_timer = 150;
        clear_flags_30();
    case GIGUE_IDLE_STEP_WANDER:
        advance_animation();
        move_around_center(&home_position, parameters[1]);
        state_timer -= 1;
        if (state_timer <= 0) {
            requested_action = 0;
            state = GIGUE_IDLE_STEP_REST;
            state_timer = 90;
        }
        check_object_collisions();
        check_enemy_body_collisions(this);
        update_enemy_collision_flags();
        apply_actor_gravity(this, 0, 0.0f);
        break;
    case GIGUE_IDLE_STEP_REST:
        advance_animation();
        check_object_collisions();
        check_enemy_body_collisions(this);
        update_enemy_collision_flags();
        state_timer -= 1;
        if (state_timer <= 0) {
            state = ENEMY_CUSTOM_STATE_ENTER;
        }
        break;
    }
}

void TObjEneMe1GiGue::run_hit_reaction() {
    switch (mode) {
    case GIGUE_MODE_MISSILE:
    case GIGUE_MODE_TECHNIQUE:
    case GIGUE_MODE_RUSH_ATTACK:
        referenceHp = hp;
        actorFlags &= ~ACTOR_FLAG_HIT;
        return;
    }
    set_state(GIGUE_MODE_HIT);
    previous_action = resume_action;
    resume_action = GIGUE_MODE_HIT;
    behavior_flags |= 0x10000 | 1;
}

void TObjEneMe1GiGue::run_death_reaction() {
    set_state(GIGUE_MODE_BREAK_APART);
    previous_action = resume_action;
    resume_action = GIGUE_MODE_BREAK_APART;
    behavior_flags |= 1;
}

void TObjEneMe1GiGue::update_circling_state() {
    actorFlags &= ~0x01000000;
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        behavior_flags &= ~0x00040000;
        clear_flags_30();
        requested_action = 1;
        circlingAngle = 0;
        if (target != NULL) {
            VecCopy(&move_destination, &target->body_center);
        }
        state = GIGUE_CIRCLING_STEP_CIRCLE;
    case GIGUE_CIRCLING_STEP_CIRCLE:
        advance_animation();
        apply_actor_gravity(this, 0, 0.0f);
        if (target != NULL) {
            Vec d = ((TObjBase *)target)->position;
            subtract_vector(&d, &position);
            if (d.x * d.x + d.z * d.z <= attackRange * attackRange &&
                angle_difference_abs(-(s32)(RADIANS_TO_ANGLE * atan2_float(d.z, d.x)) + ANGLE_DEGREES(90), rotation.y) <
                    attackAngle / 2) {
                s32 next;
                approachCount++;
                if (approachCount > 2) {
                    approachCount = 0;
                    next = 13;
                } else {
                    volleyCount = 0;
                    next = 9;
                }
                update_if_active(next);
                break;
            }
        }
        rotation.y += movementParameters->turn_speed / 2;
        enemy_set_heading_velocity(moveSpeed, this, rotation.y);
        move_with_wall_slide(this);
        circlingAngle += movementParameters->turn_speed / 2;
        if (circlingAngle > ANGLE_DEGREES(360)) {
            wanderDistance = 0.0f;
            state = GIGUE_CIRCLING_STEP_WANDER;
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    case GIGUE_CIRCLING_STEP_WANDER:
        enemy_wander_home(moveSpeed, 100.0f, 50.0f, movementParameters->turn_speed);
        advance_animation();
        apply_actor_gravity(this, 0, 0.0f);
        wanderDistance += moveSpeed;
        if (wanderDistance > 100.0f) {
            if (find_target_in_range(movementParameters->search_range) != 0) {
                circlingAngle = 0;
                state = GIGUE_CIRCLING_STEP_CIRCLE;
            } else {
                update_if_active(GIGUE_MODE_IDLE);
            }
        }
        check_object_collisions();
        check_enemy_body_collisions(this);
        update_enemy_collision_flags();
        break;
    }
}

void TObjEneMe1GiGue::update_missile_state() {
    TParticleCtrl *particle;

    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        clear_flags_30();
        state_timer = attackDuration;
        if (state_timer <= 40) {
            state_timer = 40;
        }
        if (!(actorFlags & 0x01000000)) {
            requested_action = 2;
            goto start;
        }
        update_if_active(GIGUE_MODE_RUSH_ATTACK);
        behavior_flags &= ~0x40000;
        break;
    start:
        state = GIGUE_MISSILE_STEP_WIND_UP;
        advance_animation();
        behavior_flags &= ~0x40000;
        break;
    case GIGUE_MISSILE_STEP_WIND_UP:
    case GIGUE_MISSILE_STEP_CHARGE:
    case GIGUE_MISSILE_STEP_HOLD:
        if (target == NULL) {
            state = GIGUE_MISSILE_STEP_DONE;
            break;
        }
        switch (state) {
        case GIGUE_MISSILE_STEP_WIND_UP:
            if (frame >= 5.0f) {
                capture_shot_origins();
                state = GIGUE_MISSILE_STEP_CHARGE;
            }
            break;
        case GIGUE_MISSILE_STEP_CHARGE:
            play_persistent_sound((s32)(remap_sound_id(0x3A81D)), this, &position, (s32)(0), (s32)(0));
            if (frame >= 20.0f) {
                capture_shot_origins();
                if ((particle = spawn_particle_effect(&missileOrigin, 515)) != NULL) {
                    Angle3 dir = { ANGLE_DEGREES(90), 0, 0 };
                    particle->set_direction(&dir);
                }
                TObjEneMe1GiGueMissile::create(this, &missileOrigin, &target->body_center, gigue_missile_speed,
                                               (f32)gigue_missile_power);
                play_sound_effect(remap_sound_id(0x3A31E), &position, 0, 0);
                state = GIGUE_MISSILE_STEP_HOLD;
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
        if (--state_timer <= 0) {
            state = GIGUE_MISSILE_STEP_DONE;
        }
        break;
    case GIGUE_MISSILE_STEP_DONE:
        if (actorFlags & 0x01000000) {
            resume_action = GIGUE_MODE_IDLE;
            update_if_active(GIGUE_MODE_RUSH_ATTACK);
        } else if (!(behavior_flags & 0x80000) && random_ratio() <= barrierChance) {
            update_if_active(GIGUE_MODE_BARRIER);
        } else {
            update_if_active(GIGUE_MODE_IDLE);
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    }
}

void TObjEneMe1GiGue::update_multi_shot_state() {
    s32 n;
    s32 count;

    switch (state) {
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    case ENEMY_CUSTOM_STATE_ENTER:
        clear_flags_30();
        count = 0;
        if (!(actorFlags & 0x01000000)) {
            count = collect_shot_targets();
        }
        if (count > 0) {
            requested_action = 3;
            state_timer = attackDuration;
            if (state_timer <= 20) {
                state_timer = 20;
            }
            state = GIGUE_MULTI_SHOT_STEP_WIND_UP;
        } else if (actorFlags & 0x01000000) {
            update_if_active(GIGUE_MODE_RUSH_ATTACK);
        } else if (!(behavior_flags & 0x80000) && random_ratio() <= barrierChance) {
            update_if_active(GIGUE_MODE_BARRIER);
        } else {
            update_if_active(GIGUE_MODE_IDLE);
        }
        behavior_flags &= ~0x40000;
        break;
    case GIGUE_MULTI_SHOT_STEP_WIND_UP:
    case GIGUE_MULTI_SHOT_STEP_CHARGE:
    case GIGUE_MULTI_SHOT_STEP_HOLD:
        switch (state) {
        case GIGUE_MULTI_SHOT_STEP_WIND_UP:
            if (frame >= 5.0f) {
                capture_shot_origins();
                state = GIGUE_MULTI_SHOT_STEP_CHARGE;
            }
            break;
        case GIGUE_MULTI_SHOT_STEP_CHARGE:
            play_persistent_sound((s32)(remap_sound_id(0x3A820)), this, &position, (s32)(0), (s32)(0));
            if (frame >= 10.0f) {
                capture_shot_origins();
                n = targetCount;
                spawn_targeted_shot((s32)((f32)n * random_ratio()) % n);
                state = GIGUE_MULTI_SHOT_STEP_HOLD;
            }
            break;
        }
        advance_animation();
        apply_actor_gravity(this, 0, 0.0f);
        update_collisions();
        state_timer--;
        if (state_timer <= 0) {
            volleyCount++;
            if (volleyCount >= 3) {
                state_timer = 45;
                requested_action = 1;
                state = GIGUE_MULTI_SHOT_STEP_WANDER;
            } else {
                state = ENEMY_CUSTOM_STATE_ENTER;
                frame = 0.0f;
            }
        }
        break;
    case GIGUE_MULTI_SHOT_STEP_WANDER:
        enemy_wander_home(moveSpeed, 100.0f, 100.0f, movementParameters->turn_speed);
        advance_animation();
        apply_actor_gravity(this, 0, 0.0f);
        update_collisions();
        state_timer--;
        if (state_timer <= 0) {
            if (!(behavior_flags & 0x80000) && random_ratio() <= barrierChance) {
                update_if_active(GIGUE_MODE_BARRIER);
            } else {
                update_if_active(GIGUE_MODE_IDLE);
            }
        }
        break;
    }
}

void TObjEneMe1GiGue::update_technique_state() {
    s32 count;
    switch (state) {
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    case ENEMY_CUSTOM_STATE_ENTER:
        clear_flags_30();
        count = 0;
        if (!(actorFlags & 0x01000000)) {
            count = collect_shot_targets();
        }
        if (count > 0) {
            state = GIGUE_TECHNIQUE_STEP_WIND_UP;
            requested_action = 3;
        } else if (actorFlags & 0x01000000) {
            update_if_active(GIGUE_MODE_RUSH_ATTACK);
        } else {
            update_if_active(GIGUE_MODE_IDLE);
        }
        behavior_flags &= ~0x40000;
        break;
    case GIGUE_TECHNIQUE_STEP_WIND_UP:
    case GIGUE_TECHNIQUE_STEP_CHARGE:
    case GIGUE_TECHNIQUE_STEP_HOLD:
        switch (state) {
        case GIGUE_TECHNIQUE_STEP_WIND_UP:
            if (frame >= 5.0f) {
                capture_shot_origins();
                spawn_particle_effect(&shotOrigin, 516);
                state = GIGUE_TECHNIQUE_STEP_CHARGE;
            }
            break;
        case GIGUE_TECHNIQUE_STEP_CHARGE:
            play_sound_effect(remap_sound_id(0x3A344), &position, 0, 0);
            if (frame >= 10.0f) {
                capture_shot_origins();
                state = GIGUE_TECHNIQUE_STEP_HOLD;
                TTecZarua::create_instance(this, &body_center, &body_center, get_gigue_int_parameter(2));
                TTecJelin::create(this, &body_center, &body_center, get_gigue_int_parameter(2));
            }
            break;
        }
        advance_animation();
        apply_actor_gravity(this, 0, 0.0f);
        update_collisions();
        if (requested_action != 3) {
            update_if_active(GIGUE_MODE_RUSH_ATTACK);
        }
        break;
    }
}

void TObjEneMe1GiGue::action() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        clear_flags_30();
        behavior_flags &= ~0x40000;
        requested_action = 1;
        state = GIGUE_CREATE_BARRIER_STEP_CREATE;
        return;
    case GIGUE_CREATE_BARRIER_STEP_CREATE:
        TObjEneMe1GiGueBarrier::create(this, this);
        state = GIGUE_CREATE_BARRIER_STEP_WANDER;
        state_timer = 45;
        advance_animation();
        apply_actor_gravity(this, 0, 0.0f);
        update_collisions();
        return;
    case GIGUE_CREATE_BARRIER_STEP_WANDER:
        enemy_wander_home(moveSpeed, 100.0f, 100.0f, movementParameters->turn_speed);
        advance_animation();
        apply_actor_gravity(this, 0, 0.0f);
        update_collisions();
        state_timer = state_timer - 1;
        if (state_timer <= 0) {
            update_if_active(GIGUE_MODE_IDLE);
        }
    case ENEMY_CUSTOM_STATE_LEAVE:
        return;
    }
}

void TObjEneMe1GiGue::update_rush_attack() {
    switch (this->state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        this->actorFlags |= ACTOR_FLAG_ON_GROUND;
        this->actorFlags &= ~0x1000000;
        this->requested_action = this->state = 1;
        this->flightHeight = 0.0f;
        this->rushDelay = 60;
        this->clear_flags_30();
        break;
    case GIGUE_RUSH_ATTACK_STEP_WAIT:
        this->actorFlags &= ~0x1000000;
        this->enemy_wander_home(this->moveSpeed, 100.0f, 50.0f, this->movementParameters->turn_speed);
        this->advance_animation();
        apply_actor_gravity(this, 0, 0.0f);
        this->rushDelay--;
        if (this->rushDelay <= 0) {
            this->state = GIGUE_RUSH_ATTACK_STEP_TAKE_OFF;
            play_sound_effect(remap_sound_id(0x3A818), &this->position, 0, 0);
            this->actorFlags |= 0x1000000;
            this->actorFlags &= ~ACTOR_FLAG_ON_GROUND;
            this->find_target_in_range(this->movementParameters->search_range);
            if (this->target != NULL) {
                Vec d;
                VecCopy(&d, &this->position);
                subtract_vector(&d, &((TObjBase *)this->target)->position);
                find_open_direction(&d);
                calc_velocity_toward_destination(this, this->position, this->moveDestination, this->moveSpeed);
            } else {
                VecCopy(&this->moveDestination, &this->home_position);
                calc_velocity_toward_destination(this, this->position, this->moveDestination, this->moveSpeed);
            }
        }
        this->check_object_collisions();
        check_enemy_body_collisions(this);
        this->update_enemy_collision_flags();
        break;
    case GIGUE_RUSH_ATTACK_STEP_TAKE_OFF: {
        s32 rising;
        this->actorFlags &= ~ACTOR_FLAG_ON_GROUND;
        this->advance_animation();
        calc_velocity_toward_destination(this, this->position, this->moveDestination, get_gigue_float_parameter(0));
        rising = 1;
        if (this->requested_action == 6 && this->frame < 22.0f) {
            rising = 0;
        }
        if (rising) {
            this->flightHeight += 2.2f;
        }
        update_collisions();
        if (is_action_passing_frame(1, 22.0f) && this->check_vector_bit(&this->position) != 0) {
            spawn_particle_effect(&this->position, 240);
        }
        if (this->flightHeight >= 50.0f) {
            this->state = GIGUE_RUSH_ATTACK_STEP_FLY;
        }
        play_persistent_sound((s32)(remap_sound_id(0x3A819)), this, &this->position, (s32)(0), (s32)(0));
        break;
    }
    case GIGUE_RUSH_ATTACK_STEP_FLY:
        this->advance_animation();
        calc_velocity_toward_destination(this, this->position, this->moveDestination, get_gigue_float_parameter(0));
        this->velocity.y = 0.0f;
        VecCopy(&this->prev_position, &this->position);
        vec3_add_to(&this->position, &this->velocity);
        if (csnVector(&this->prev_position, &this->position, 0x88E0) != 0) {
            VecCopy(&this->position, &this->prev_position);
            this->state = GIGUE_RUSH_ATTACK_STEP_LAND;
            this->velocity.x = this->velocity.z = 0.0f;
        } else {
            if (xz_distance_squared(&this->position, &this->moveDestination) <=
                (10.0f + this->moveSpeed) * (10.0f + this->moveSpeed)) {
                this->state = GIGUE_RUSH_ATTACK_STEP_LAND;
                this->velocity.x = this->velocity.z = 0.0f;
            }
        }
        if (this->is_passing_frame(10.0f) && this->check_vector_bit(&this->position) != 0) {
            spawn_particle_effect(&this->position, 240);
        }
        this->refresh_collision_body_centers();
        if (this->flightHeight > 15.0f) {
            this->turn_toward_direction(this->movementParameters->turn_speed * 2, &this->velocity);
        }
        play_persistent_sound((s32)(remap_sound_id(0x3A819)), this, &this->position, (s32)(0), (s32)(0));
        project_actor_to_ground(this, &this->position, 0);
        break;
    case GIGUE_RUSH_ATTACK_STEP_LAND:
        this->actorFlags &= ~ACTOR_FLAG_ON_GROUND;
        this->bodies[1].flags |= COLLISION_BODY_ENABLED;
        this->advance_animation();
        this->flightHeight += -2.3f;
        if (this->flightHeight <= 0.0f) {
            this->flightHeight = 0.0f;
            this->actorFlags |= ACTOR_FLAG_ON_GROUND;
            this->actorFlags &= ~0x1000000;
            this->velocity.y = 0.0f;
            if (this->requested_action != 8) {
                if (!(this->behavior_flags & 0x80000) && this->random_ratio() <= this->barrierChance) {
                    this->update_if_active(GIGUE_MODE_BARRIER);
                } else {
                    this->update_if_active(GIGUE_MODE_IDLE);
                }
            }
        } else if (this->requested_action == 7) {
            if (this->flightHeight <= 2.3f * (40.0f + 1.0f / this->blend_speed)) {
                this->requested_action = 8;
            }
        } else {
            s32 frame = (s32)this->frame;
            if ((frame == 20 || frame == 40) && this->check_vector_bit(&this->position) != 0) {
                spawn_particle_effect(&this->position, 240);
            }
        }
        play_persistent_sound((s32)(remap_sound_id(0x3A819)), this, &this->position, (s32)(0), (s32)(0));
        this->check_object_collisions();
        check_enemy_body_collisions(this);
        this->update_enemy_collision_flags();
        apply_actor_gravity(this, 0, 0.0f);
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        if (this->next_action != GIGUE_MODE_HIT && this->next_action != GIGUE_MODE_BREAK_APART) {
            this->flightHeight = 0.0f;
        }
        this->bodies[1].flags &= ~COLLISION_BODY_ENABLED;
        this->behavior_flags &= ~0x40000;
        this->approachCount = 0;
        break;
    }
}

void TObjEneMe1GiGue::update_hit_reaction() {
    s16 action;
    s16 ref_hp;
    TObjBase *entity;
    s32 retaliate;
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        action = 4;
        actorFlags &= ~0x200000;
        if (actorFlags & 0x01000000) {
            action = 5;
        }
        requested_action = action;
        spawn_particle_effect(&body_center, 242);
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
        if (action_flags != 8) {
            state = ENEMY_CUSTOM_STATE_LEAVE;
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        retaliate = 0;
        actorFlags &= ~ACTOR_FLAG_HIT;
        behavior_flags &= ~1;
        resume_action = GIGUE_MODE_CIRCLE;
        ref_hp = referenceHp;
        if (ref_hp - hp > ref_hp / 4 && !(actorFlags & 2)) {
            entity = find_entity_by_id(attacker_id);
            if (entity != 0) {
                retaliate = 1;
                if ((actorFlags & 0x01000000) && xz_distance_squared(&position, &entity->position) > 400.0f) {
                    retaliate = 0;
                }
            }
        }
        if (retaliate == 1) {
            targetId = attacker_id;
            next_action = GIGUE_MODE_MULTI_SHOT;
        } else if (actorFlags & 0x01000000) {
            update_if_active(GIGUE_MODE_RUSH_ATTACK);
            resume_action = previous_action;
        } else {
            update_if_active(GIGUE_MODE_IDLE);
        }
        referenceHp = hp;
        break;
    }
}

void TObjEneMe1GiGue::break_apart() {
    Vec pos;
    VecCopy(&pos, &position);
    pos.y += 40.0f + flightHeight;
    create_breakup_mdl(gigue_breakup_model, NULL, texlist, &pos, rotation.y);
    refresh_lobby_state();
    send_entity_set_flags();
    spawn_particle_effect(&pos, 517);
    spawn_particle_effect(&pos, 518);
    play_sound_effect(remap_sound_id(0x3AF1C), &pos, 0, 0);
    queue_destruction();
}

void TObjEneMe1GiGue::move_around_center(const Vec *center, f32 radius) {
    if (xz_distance_squared(&this->position, &this->moveDestination) < 400.0f) {
        s32 angle = (s32)(DEGREES_TO_ANGLE * (360.0f * this->random_ratio()));
        f32 d = 0.4f * (radius * (1.0f + this->random_ratio()));
        this->moveDestination.x = __fmadds(d, cos_table_lookup(angle), center->x);
        this->moveDestination.z = __fmadds(d, sin_table_lookup(angle), center->z);
    }
    VecCopy(&this->move_destination, &this->moveDestination);
    enemy_turn_toward_dest(this->movementParameters->turn_speed);
    enemy_set_heading_velocity(this->moveSpeed, this, this->rotation.y);
    move_with_wall_slide(this);
}

void TObjEneMe1GiGue::spawn_targeted_shot(s32 index) {
    if (find_entity_by_id(targetIds[index]) != 0) {
        Angle3 angles;
        angles.x = 0;
        angles.y = rotation.y + ((index & 1) ? -ANGLE_DEGREES(45) : ANGLE_DEGREES(45));
        angles.z = 0;
        new TObjEneMe1GiGueHomingShot(&shotOrigin, targetIds[index], &angles, index * 3,
                                      random_ratio() <= get_gigue_float_parameter(5), entity_id);
    }
}

void TObjEneMe1GiGue::update_proximity_state() {
    switch (mode) {
    case GIGUE_MODE_IDLE:
        if (is_actor_cadence_frame(30)) {
            if (find_nearest_visible_player(this, NULL, movementParameters->search_range) != NO_ENTITY_ID) {
                find_target_in_range(movementParameters->search_range);
                if (behavior_flags & 0x40000) {
                    init_move();
                } else {
                    update_if_active(GIGUE_MODE_CIRCLE);
                }
            }
        }
        break;
    case GIGUE_MODE_CIRCLE:
        if (find_nearest_visible_player(this, NULL, 50.0f) != NO_ENTITY_ID) {
            if (random_ratio() <= techniqueChance) {
                update_if_active(GIGUE_MODE_TECHNIQUE);
            } else {
                update_if_active(GIGUE_MODE_RUSH_ATTACK);
                resume_action = GIGUE_MODE_CIRCLE;
            }
        } else if (find_nearest_visible_player(this, NULL, 50.0f + movementParameters->search_range) == NO_ENTITY_ID) {
            update_if_active(GIGUE_MODE_IDLE);
        }
        break;
    case GIGUE_MODE_RUSH_ATTACK:
        break;
    }
}

void TObjEneMe1GiGue::init_move() {
    VecCopy(&prev_position, &position);
    actorFlags |= 0x01000000;
    update_if_active(GIGUE_MODE_LANDING);
    resume_action = GIGUE_MODE_CIRCLE;
    refresh_collision_body_centers();
}

void TObjEneMe1GiGue::apply_hit_shake(TObjChara *player) {
    if (player == get_player_by_client_id(0) && cameraShakeCooldown <= 0) {
        cameraShakeCooldown = 30;
        TCameraCtrl::set_shake_preset(CAMERA_SHAKE_HEAVY);
    }
}

s32 TObjEneMe1GiGue::remap_sound_id(s32 id) {
    s32 area = get_current_floor_area();
    if (id == 0x3A344)
        return area == AREA_TOWER ? 0x40039E14 : id;
    if (id == 0x3A345)
        return area == AREA_TOWER ? 0x40039415 : id;
    return remap_sound_for_area(id);
}

void TObjEneMe1GiGue::update_landing_state() {
    f32 height;
    s32 whole_frame;
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        VecCopy(&moveDestination, &home_position);
        calc_velocity_toward_destination(this, position, moveDestination, moveSpeed);
        behavior_flags &= ~0x40000;
        clear_flags_30();
        flightHeight = entryHeight;
        requested_action = 7;
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        advance_animation();
        bodies[1].flags |= COLLISION_BODY_ENABLED;
        flightHeight += -2.3f;
        height = flightHeight;
        if (height <= 0.0f) {
            flightHeight = 0.0f;
            actorFlags |= ACTOR_FLAG_ON_GROUND;
            actorFlags &= ~0x1000000;
            velocity.y = 0.0f;
            if (requested_action != 8) {
                state = ENEMY_CUSTOM_STATE_LEAVE;
                play_sound_effect(remap_sound_id(0x3A345), &position, 0, 0);
            }
        } else if (requested_action == 7) {
            if (height <= 2.3f * (40.0f + 1.0f / blend_speed)) {
                requested_action = 8;
            }
        } else {
            whole_frame = (s32)frame;
            if ((whole_frame == 20 || whole_frame == 40) && check_vector_bit(&position) != 0) {
                spawn_particle_effect(&position, 240);
            }
        }
        play_persistent_sound((s32)(remap_sound_id(0x3A819)), this, &position, (s32)(0), (s32)(0));
        update_collisions();
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        update_if_active(GIGUE_MODE_CIRCLE);
        break;
    }
    apply_actor_gravity(this, 0, 0.0f);
}

void TObjEneMe1GiGue::init() {
    u32 flags;

    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        behavior_flags |= 4;
        flags = actorFlags | ACTOR_FLAG_INVULNERABLE;
        actorFlags = flags;
        requested_action = 0;
        play_area_sound_effect(&body_center);
        appearFade.start_fade_in();
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        advance_animation();
        if (appearFade.advance_toward_max() == 1) {
            state = ENEMY_CUSTOM_STATE_LEAVE;
            play_sound_effect(remap_sound_id(0x3A345), &position, 0, 0);
        }
        update_collisions();
        return;
    case ENEMY_CUSTOM_STATE_LEAVE:
        flags = behavior_flags;
        behavior_flags = flags & ~5;
        actorFlags &= ~ACTOR_FLAG_INVULNERABLE;
        update_if_active(GIGUE_MODE_IDLE);
        return;
    }
}

void TObjEneMe1GiGue::add_target_in_cone(TObjChara *target) {
    int angle;
    if (this->targetCount < 12 && target != NULL && target != this &&
        !(target->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE))) {
        Vec v = target->position;
        subtract_vector(&v, &this->position);
        if (!(v.x * v.x + v.z * v.z > this->attackRange * this->attackRange)) {
            angle = -(s32)(RADIANS_TO_ANGLE * atan2_float(v.z, v.x)) + ANGLE_DEGREES(90);
            if (angle_difference_abs(angle, this->rotation.y) <= this->attackAngle / 2) {
                this->targetIds[this->targetCount++] = target->get_entity_id();
            }
        }
    }
}

s32 TObjEneMe1GiGue::collect_shot_targets() {
    s32 i;
    targetCount = 0;
    for (i = 0; i < registered_player_count; i++) {
        TObjChara *player = (TObjChara *)TObjPlayer::get_player_data(i);
        add_target_in_cone(player);
    }
    return targetCount;
}

void TObjEneMe1GiGue::capture_shot_origins() {
    push_matrix_from(&identity_matrix);
    translate_matrix(0, position.x, flightHeight + (position.y + sinkingOffset), position.z);
    rotate_matrix_y(0, rotation.y);
    set_motion_packed_rotation();
    calc_joint_matrices(frame);
    clear_motion_packed_rotation();
    pop_matrix();
    get_anim_node_position(0, &rootPosition);
    get_anim_node_position(42, &missileOrigin);
    get_anim_node_position(22, &shotOrigin);
}

void TObjEneMe1GiGue::update_direction() {
    attackRange = attack_params->get_attack_range();
    attackAngle = attack_params->get_attack_angle();
}

void TObjEneMe1GiGue::load_params() {
    gigue_missile_speed = get_gigue_float_parameter(1);
    gigue_shot_speed = get_gigue_float_parameter(2);
    gigue_shot_homing = get_gigue_float_parameter(3);
    gigue_shot_homing_step = get_gigue_float_parameter(4);
    gigue_missile_power = get_gigue_int_parameter(0);
    gigue_shot_power = get_gigue_int_parameter(1);
    barrierDuration = (s32)(30.0f * (f32)get_gigue_int_parameter(3));
    attackDuration = get_gigue_int_parameter(4);
}

#pragma pool_data off

void TObjEneMe1GiGue::find_open_direction(Vec *dir) {
    f32 best;
    s32 ang;
    s32 best_ang;
    s32 i;
    CsnHit *hit;
    f32 d;
    ang = (s32)(RADIANS_TO_ANGLE * atan2_float(dir->x, dir->z));
    best = 0.0f;
    best_ang = ang;
    push_matrix_from(&identity_matrix);
    Vec v = { 200.0f, 0.0f, 0.0f };
    rotate_matrix_y(0, ang);
    for (i = 0; i < 3; i++) {
        matrix_mult_vec(0, &v, &moveDestination);
        vec3_add_to(&moveDestination, &body_center);
        hit = csnVector(&body_center, &moveDestination, -1);
        if (hit == NULL) {
            pop_matrix();
            return;
        }
        d = vec_xz_distance(&position, &hit->contact->point) - 20.0f;
        if (best < d) {
            best = d;
            best_ang = ang;
        }
        rotate_matrix_y(0, ANGLE_DEGREES(120));
        ang += ANGLE_DEGREES(120);
    }
    pop_matrix();
    push_matrix_from(&identity_matrix);
    Vec w = { 0.0f, 0.0f, 0.0f };
    w.x = best;
    rotate_matrix_y(0, best_ang);
    matrix_mult_vec(0, &w, &moveDestination);
    vec3_add_to(&moveDestination, &body_center);
    pop_matrix();
}

#pragma pool_data reset

s32 TObjEneMe1GiGue::update_action_hold_status() {
    if (TObjChara::update_action_hold_status() != 0) {
        clear_state7_flag();
        return 1;
    }
    return 0;
}

void TObjEneMe1GiGue::clear_state7_flag() {
    s32 flags = behavior_flags;
    if (flags & 0x40000) {
        behavior_flags = flags & ~0x40000;
        VecCopy(&position, &home_position);
        project_actor_to_ground(this, &position, 0);
        return;
    }
    if (next_action == GIGUE_MODE_APPEAR) {
        behavior_flags = flags & ~1;
        update_if_active(GIGUE_MODE_IDLE);
    }
}

s32 TObjEneMe1GiGue::check_vector_bit(Vec *pos) {
    CsnHit *hit = csnVectorUnder(pos, ground_candidates.groups, 5);
    if (hit == NULL) {
        return 0;
    }
    return (u32)__cntlzw(hit->hit_mask & 4) >> 5;
}

BmlResource *TObjEneMe1GiGue::get_resource() {
    return gigue_resource;
}

Vec *TObjEneMe1GiGue::update_and_get_pos() {
    capture_shot_origins();
    return &rootPosition;
}

s32 TObjEneMe1GiGue::get_rotation_y() {
    return rotation.y;
}

s32 TObjEneMe1GiGue::get_barrier_duration() {
    return barrierDuration;
}

s32 TObjEneMe1GiGue::is_active_state() {
    s32 r = 0;
    s16 v = mode;
    if (v == 9)
        goto yes;
    if (v == 10)
        goto yes;
    if (v == 11)
        goto yes;
    if (v == 4)
        goto yes;
    if (v != 5)
        goto done;
yes:
    r = 1;
done:
    return (u8)r;
}

void TObjEneMe1GiGue::set_barrier_active() {
    behavior_flags |= 0x80000;
}

void TObjEneMe1GiGue::clear_barrier_active() {
    behavior_flags &= ~0x80000;
}

f32 TObjEneMe1GiGue::receive_physical_attack(TObjChara *attacker, f32 power) {
    f32 damage = 0.0f;
    if (behavior_flags & 0x80000) {
        show_miss_popup(&body_center);
        set_state(GIGUE_MODE_MISSILE);
    } else {
        damage = TObjChara::receive_physical_attack(attacker, power);
    }
    return damage;
}

f32 TObjEneMe1GiGue::receive_direct_attack(TObjBase *attacker, DirectAttackPayload hit, CollisionBody *source, s32,
                                           s32) {
    f32 damage = 0.0f;
    if (behavior_flags & 0x80000) {
        show_miss_popup(&body_center);
        set_state(GIGUE_MODE_MISSILE);
    } else {
        damage = TObjChara::receive_direct_attack(attacker, hit, source, -1, -1);
    }
    return damage;
}

f32 TObjEneMe1GiGue::receive_weapon_special_attack(TObjChara *attacker, CollisionBody *weapon) {
    f32 damage = 0.0f;
    if (behavior_flags & 0x80000) {
        show_miss_popup(&body_center);
        set_state(GIGUE_MODE_MISSILE);
    } else {
        damage = TObjChara::receive_weapon_special_attack(attacker, weapon);
    }
    return damage;
}
