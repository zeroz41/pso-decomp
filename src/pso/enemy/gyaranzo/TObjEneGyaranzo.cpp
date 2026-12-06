#define TOBJECT_OUT_OF_LINE_HELPERS
#include "pso/enemy/EnemyPlacement.h"
#include <stddef.h>
#include "types.h"
#include "dolphin/mtx.h"
#include "pso/enemy/EnemyTargeting.h"
#include "pso/enemy/EnemyMovement.h"
#include "pso/system/BmlAccessors.h"
#include "pso/system/EnemyBmlResource.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "pso/enemy/EnemyTargetCandidate.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/npc/NpcAnimationBinding.h"
#include "pso/npc/TargetPlayerLookup.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/effect/TBreakUpMdl.h"
#include "pso/render/RenderFadeState.h"
#include "pso/render/NinjaUtil.h"
#include "pso/render/model_render_state.h"
#include "pso/enemy/TObjEnemyColorFade.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/enemy/gibon/TObjEneBm5GibonU.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/player/PlayerCommands.h"
#include "pso/object/base/TObjChara.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/enemy/gyaranzo/TObjEneGyaranzo.h"
#include "pso/enemy/gyaranzo/TObjGyaranzoMissile.h"
#include <ginja/MatrixReflect.h>
#include <ginja/MatrixStack.h>
#include <ginja/ChunkModelDraw.h>
#include "pso/system/SoundEffect.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixTransforms.h>
#include "pso/system/vector.h"
#include "pso/enemy/gyaranzo/TObjEneGyaranzoMine.h"
#include "pso/object/TObjChip.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/object/TObjControl.h"
#include "pso/network/TLobby.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/volopt/TBoss3VoloptP01.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/enemy/sinowzoa/TObjEneMe3SinowZoa.h"
#include "pso/enemy/panarms/TObjEnePanarms.h"
#include "pso/enemy/berura/TObjEneRe7Berura.h"
#include <ginja/TextureState.h>
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/object/base/TObjBase.h"
#include "pso/enemy/BattleParamTables.h"
#include "AngleUnits.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "pso/enemy/EnemyRtIndex.h"
#include "pso/object/base/ActorStatusFlags.h"

LAYOUT_ASSERT(GyaranzoPositionOffset, offsetof(TObjEneGyaranzo, position) == 0x38);

LAYOUT_ASSERT(GyaranzoYawOffset, offsetof(TObjEneGyaranzo, rotation) == 0x5c);

#pragma inline_depth(1)

#pragma auto_inline off

#pragma dont_inline off

NJS_OBJECT *gyaranzo_model_resources[22];

NJS_OBJECT *gyaranzo_resource_ptrs[13];

EnemyTargetCandidate TObjGyaranzoMissile_target_slots[4];

const char *bm_ene_gyaranzo_model_names[8] = {
    "me4_y_hahen01.nj", "me4_y_hahen02.nj", "me4_y_hahen03.nj", "me4_y_me4.nj",
    "me4_y_me4p.nj",    "me4_y_mine.nj",    "me4_y_missile.nj", NULL,
};

const char *bm_ene_gyaranzo_motion_names[9] = {
    "attack_me4_y_me4.njm", "damage01_me4_y_me4.njm", "damage02_me4_y_me4.njm",
    "deth_me4_y_me4.njm",   "wait_me4_y_me4.njm",     "walk01_me4_y_me4.njm",
    "walk02_me4_y_me4.njm", "walk03_me4_y_me4.njm",   NULL,
};

BmlResourceDescriptor bm_ene_gyaranzo_resource_descriptor = {
    "bm_ene_gyaranzo.bml", bm_ene_gyaranzo_model_names, bm_ene_gyaranzo_motion_names, 7, 8,
};

const char *gyaranzo_class_name = "TObjEneGyaranzo";

TObjMotionAction gyaranzo_action_table[8] = {
    { MOTION_MODE_CHAIN, 0, 4, 0.7f, 0 },   { MOTION_MODE_CHAIN, 5, 5, 0.7f, 0x1 },
    { MOTION_MODE_CHAIN, 0, 0, 1.0f, 0x4 }, { MOTION_MODE_CHAIN, 0, 2, 0.8f, 0x8 },
    { MOTION_MODE_ONCE, 4, 3, 1.0f, 0x10 }, { MOTION_MODE_LOOP, 5, 6, 0.7f, 0x1 },
    { MOTION_MODE_CHAIN, 0, 7, 0.8f, 0x1 }, { MOTION_MODE_CHAIN, 0, 1, 1.0f, 0x8 },
};

EnemyMoveParams gyaranzo_move_params = {
    150.0f,
    0.5555555f,
    0x400,
    { 0x1E0000, 0, 1, 0 },
};

// clang-format off
CollisionBody gyaranzo_collision_bodies[1] = {
    { { 0.0f, 18.0f, 0.0f }, 18.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on

// Node indices of the me4 model: the first 13 are the parts that break off.
s16 gyaranzo_resource_index_table[22] = {
    6, 7, 10, 11, 12, 15, 14, 9, 8, 37, 33, 54, 44, 16, 17, 18, 19, 20, 21, 22, 23, 24,
};

// The order in which the parts break off (break_off_parts, hide_broken_parts).
s16 gyaranzo_flagged_resource_index_table[14] = {
    2, 3, 4, 11, 12, 0, 1, 5, 6, 7, 8, 9, 10, 0,
};

BreakUpParamRow gyaranzo_death_breakup_params = {
    20, 0.06f, 1.5f, 0.9f, 0.12f, 0.55f, 0.5f,
};

player_stats *gyaranzo_boss_stats_handle;

AttackParams *gyaranzo_boss_stats_ptr_b;

ActorParamBlock *gyaranzo_object_handle;

GyaranzoParameters *gyaranzo_missile_param_table;

// Missile float parameter 2 (init_params_from_table); nothing reads it.
f32 gyaranzo_missile_float_param2;

f32 gyaranzo_missile_speed_scale;

f32 gyaranzo_missile_max_range;

BmlResource *gyaranzo_bml_resource;

// Nodes 25 and 13 of model 3; hide_broken_parts hides them.
NJS_OBJECT *gyaranzo_broken_node25;

NJS_OBJECT *gyaranzo_broken_node13;

TBreakUpMdlData *gyaranzo_breakup_model_obj;

s32 gyaranzo_missile_volley_end_time;

TObjEneGyaranzo::TObjEneGyaranzo(TObject *parent, EnemyPlacement *set_data) : TObjEnemyCustom(parent) {
    s32 i;

    m_name = gyaranzo_class_name;
    apply_set_data(set_data);
    VecCopy(&move_origin, VecCopy(&move_destination, &position));
    motion_list = gyaranzo_bml_resource->motions;
    action_table = gyaranzo_action_table;
    set_action_table(action_table);
    init_collision_body_parts(this, gyaranzo_collision_bodies, 1);
    variant = 0;
    movementParameters = &gyaranzo_move_params;
    bind_enemy_combat_stats(gyaranzo_boss_stats_handle, gyaranzo_boss_stats_ptr_b, gyaranzo_object_handle);
    init_params_from_table();
    requested_action = 0;
    set_animation(requested_action);
    set_requested_action(requested_action);
    hp = hpmax;
    tp = tpmax;
    referenceHp = hp;
    low_hp_threshold = hp / 3;
    broken_part_count = 0;
    break_stage = 0;
    pad_3AC = 0;
    mine_chase_count = 0;
    fragment_cooldown = 0;
    set_param(RT_INDEX_GARANZ);
    add_target_attributes(TARGET_ATTRIBUTE_MACHINE);
    update_prev_position();
    initialize_enemy_photon_effect(this);
    actorFlags |= ACTOR_FLAG_UNTARGETABLE;
    model = gyaranzo_bml_resource->models[3].model;
    texlist = gyaranzo_bml_resource->models[3].texlist;
    if (set_data->wave != 0) {
        start_appear();
    }
    for (i = 0; i < ARRAY_COUNT(camera_fades); i++) {
        camera_fades[i].activate_and_dispatch();
    }
    clear_lobby_object_state();
}

TObjEneGyaranzo::~TObjEneGyaranzo() {
    free_collision_body_parts(this);
}

#pragma push
#pragma opt_propagation off

void TObjEneGyaranzo::load_resources() {
    s32 i;

    if (TObjEneDD::check_v2_mode()) {
        gyaranzo_bml_resource =
            load_enemy_bml_resource_named(&bm_ene_gyaranzo_resource_descriptor, "bm_ene_gyaranzo_a.bml");
    } else {
        gyaranzo_bml_resource = new BmlResource(5, &bm_ene_gyaranzo_resource_descriptor, 0, 0, NULL);
    }
    for (i = 0; i < ARRAY_COUNT(gyaranzo_model_resources); i++) {
        gyaranzo_model_resources[i] =
            find_model_node(gyaranzo_bml_resource->models[3].model, gyaranzo_resource_index_table[i]);
    }
    for (i = 0; i < ARRAY_COUNT(gyaranzo_resource_ptrs); i++) {
        gyaranzo_resource_ptrs[i] =
            find_model_node(gyaranzo_bml_resource->models[4].model, gyaranzo_resource_index_table[i]);
    }
    for (i = 0; i < ARRAY_COUNT(gyaranzo_resource_ptrs); i++) {
        gyaranzo_resource_ptrs[i]->sibling = NULL;
    }
    gyaranzo_broken_node25 = find_model_node(gyaranzo_bml_resource->models[3].model, 25);
    gyaranzo_broken_node13 = find_model_node(gyaranzo_bml_resource->models[3].model, 13);
    gyaranzo_breakup_model_obj =
        new TBreakUpMdlData(gyaranzo_bml_resource->models[3].model, get_bml_motion(gyaranzo_bml_resource, 3), 54.0f);
    gyaranzo_boss_stats_handle = register_boss(29);
    gyaranzo_boss_stats_ptr_b = dispatch_shared_handler_b(29);
    gyaranzo_object_handle = register_object(29);
    gyaranzo_missile_param_table = (GyaranzoParameters *)dispatch_shared_handler_a(29);
    {
        NpcAnimationBinding pos = { NULL, gyaranzo_action_table, 0, 1, 8 };
        pos.motions = gyaranzo_bml_resource->motions;
        TObjNpcEnemy::register_animated_chunk(0x20, gyaranzo_bml_resource->models[3].model,
                                              gyaranzo_bml_resource->models[3].texlist, &pos, 18.0f, 0.0f);
        TObjNpcEnemy::register_animated_chunk(0x21, gyaranzo_bml_resource->models[4].model,
                                              gyaranzo_bml_resource->models[3].texlist, &pos, 18.0f, 0.0f);
    }
}

#pragma pop

void TObjEneGyaranzo::free_static_instances() {
    if (gyaranzo_bml_resource != NULL) {
        delete gyaranzo_bml_resource;
        gyaranzo_bml_resource = NULL;
    }
    if (gyaranzo_breakup_model_obj != NULL) {
        delete gyaranzo_breakup_model_obj;
        gyaranzo_breakup_model_obj = NULL;
    }
}

void *TObjEneGyaranzo::create(EnemyPlacement *set) {
    TObjControl *control = new TObjControl((TObject *)tl_04);
    return new TObjEneGyaranzo(control, set);
}

void TObjEneGyaranzo::run_task() {
    s32 cooldown;

    if (check_demo_mode() == 1) {
        run_demo_task();
        return;
    }
    update_target_selection();
    cooldown = fragment_cooldown;
    if (cooldown >= 0) {
        fragment_cooldown = cooldown - 1;
    }
    if (mode != next_action) {
        if ((s32)state != ENEMY_CUSTOM_STATE_LEAVE) {
            state = ENEMY_CUSTOM_STATE_LEAVE;
            dispatch_state_update();
        }
        mode = next_action;
        state = ENEMY_CUSTOM_STATE_ENTER;
    }
    dispatch_state_update();
    update_prev_position();
    copy_position();
    submit_cursor_candidate(this, -1);
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
}

void TObjEneGyaranzo::dispatch_state_update() {
    switch (mode) {
    case GYARANZO_MODE_IDLE:
        update_state();
        return;
    case GYARANZO_MODE_CHASE:
        update_chase_target();
        return;
    case GYARANZO_MODE_AIM_AND_FIRE:
        update_aim_and_fire();
        return;
    case GYARANZO_MODE_DAMAGED:
        update_damaged();
        return;
    case GYARANZO_MODE_DEATH_BREAKUP:
        update_death_breakup();
        return;
    case GYARANZO_MODE_FADE_IN:
        update_fade_in();
        return;
    case GYARANZO_MODE_MINE_CHASE:
        update_chase_target();
        return;
    case GYARANZO_MODE_RETURN_HOME:
        update_walk_to_target();
        break;
    }
}

void TObjEneGyaranzo::update_target_selection() {
    s32 next;
    u16 found;
    switch (mode) {
    case GYARANZO_MODE_IDLE:
    case GYARANZO_MODE_RETURN_HOME:
        if (is_actor_cadence_frame(30)) {
            select_targets();
            if (target_count > 0) {
                switch (break_stage) {
                case 0:
                    if (hp <= low_hp_threshold) {
                        targetId = target_ids[3];
                        next = GYARANZO_MODE_MINE_CHASE;
                    } else {
                        targetId = target_ids[1];
                        next = GYARANZO_MODE_CHASE;
                    }
                    if (targetId != NO_ENTITY_ID) {
                        update_if_active(next);
                        resume_action = GYARANZO_MODE_AIM_AND_FIRE;
                    }
                    break;
                case 1:
                    targetId = target_ids[1];
                    if (targetId != NO_ENTITY_ID) {
                        update_if_active(GYARANZO_MODE_MINE_CHASE);
                        resume_action = GYARANZO_MODE_AIM_AND_FIRE;
                    }
                    break;
                case 2:
                    targetId = target_ids[0];
                    if (targetId != NO_ENTITY_ID) {
                        update_if_active(GYARANZO_MODE_MINE_CHASE);
                        resume_action = GYARANZO_MODE_AIM_AND_FIRE;
                    }
                    break;
                }
            } else if (is_actor_cadence_frame(30) && xz_distance_squared(&position, &home_position) > 100.0f) {
                update_if_active(GYARANZO_MODE_RETURN_HOME);
            }
        }
        break;
    case GYARANZO_MODE_CHASE:
        if (is_actor_cadence_frame(30)) {
            found = find_nearest_visible_player(this, NULL, 50.0f + movementParameters->search_range);
            if (targetId == NO_ENTITY_ID) {
                targetId = found;
            }
            if (targetId == NO_ENTITY_ID) {
                update_if_active(GYARANZO_MODE_RETURN_HOME);
            }
        }
        break;
    }
}

#pragma push

void TObjEneGyaranzo::render() {
    s32 detail;
    RenderFadeState *fade;
    s32 draw_shadow;
    if (!(actorFlags & ACTOR_FLAG_HIDDEN)) {
        s32 camera = 0;
        if (is_split_screen()) {
            camera = TCameraCtrl::get_camera_mode();
        }
        draw_shadow = 1;
        detail = classify_actor_view_detail(200.0f, 400.0f, 40.0f);
        if (detail != 0) {
            saved_model_render_flags = model_render_flags;
            fade = &camera_fades[camera];
            fade->update_fast();
            if (fade->updateFromCamera(&body_center) != 0) {
                fade->set_flags_and_apply_damage_color();
                if (defer_render() != 0) {
                    model_render_flags = saved_model_render_flags;
                    return;
                }
            }
            hide_broken_parts();
            set_texture_list(texlist);
            select_actor_lighting(this);
            toggle_particle_effect();
            push_matrix();
            post_translate_matrix(&position.x);
            rotate_matrix_y(0, rotation.y);
            if (check_demo_mode() == 1) {
                draw_chunk_object(model);
            } else if (behavior_flags & 4) {
                if (appear_fade.has_visible_opacity()) {
                    appear_fade.set_flags_and_apply_damage_color();
                    if (detail == 1) {
                        draw();
                    } else {
                        draw_motion_model();
                    }
                    appear_fade.clear_flag_and_notify();
                } else {
                    draw_shadow = 0;
                }
            } else if (detail == 1) {
                draw();
            } else {
                draw_motion_model();
            }
            pop_matrix();
            restore_scene_lighting();
            end_effect_render();
            if (!(actorFlags & ACTOR_FLAG_DEAD) && (draw_shadow != 0)) {
                Vec shadow_scale = { 3.0f, 3.0f, 3.0f };
                TObjEnemy::draw_ground_shadow(&shadow_scale, 0);
            }
            fade->clear_flag_and_notify();
        }
    }
}

#pragma pop

void TObjEneGyaranzo::run_demo_task() {}

void TObjEneGyaranzo::update_chase_target() {
    Vec node;
    target = static_cast<TObjChara *>(find_active_entity_by_id(targetId));
    switch ((s32)state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        bodies->flags &=
            ~(COLLISION_BODY_TOUCHES_PLAYER | COLLISION_BODY_TOUCHES_ENEMY | COLLISION_BODY_TOUCHES_OBJECT);
        actorFlags &= ~ACTOR_FLAG_ATTACK_MISSED;
        clear_flags_30();
        chase_distance = 0.0f;
        mine_drop_distance = 0.0f;
        requested_action = 1;
        if (mode == GYARANZO_MODE_CHASE) {
            chase_distance_limit = get_gyaranzo_missile_float_parameter(0);
        } else {
            chase_distance_limit = 120.0f;
            mine_chase_count++;
        }
        play_sound_effect(remap_sound_for_area(remap_sound_for_area(0x4003B209)), &position, 0, 0);
        if (target != NULL) {
            VecCopy(&move_destination, &target->body_center);
        }
        state = ENEMY_CUSTOM_STATE_RUN;
        break;
    case ENEMY_CUSTOM_STATE_RUN:
        if (target != NULL) {
            VecCopy(&chase_destination, &target->body_center);
            VecCopy(&move_destination, &target->body_center);
        } else {
            run_idle_action();
            return;
        }
        enemy_turn_toward_dest(movementParameters->turn_speed);
        move_along_ground_avoiding_walls(chase_destination, movementParameters->move_speed, bodies->radius);
        chase_distance += movementParameters->move_speed;
        advance_animation();
        apply_actor_gravity(this, NULL, 0.0f);
        if (mode == GYARANZO_MODE_MINE_CHASE) {
            mine_drop_distance += movementParameters->move_speed;
            if (mine_drop_distance >= 20.0f) {
                mine_drop_distance -= 20.0f;
                spawn_missile();
            }
        }
        if (!(actor_frame_tick & 3)) {
            render_anim_model_at_pos();
            get_anim_node_position(31, &node);
            spawn_particle_effect(&node, 243);
            get_anim_node_position(39, &node);
            spawn_particle_effect(&node, 243);
        }
        update_collisions();
        if (bodies->flags &
            (COLLISION_BODY_TOUCHES_PLAYER | COLLISION_BODY_TOUCHES_ENEMY | COLLISION_BODY_TOUCHES_OBJECT)) {
            state = ENEMY_CUSTOM_STATE_LEAVE;
        } else if (chase_distance >= chase_distance_limit) {
            state = ENEMY_CUSTOM_STATE_LEAVE;
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        update_if_active(resume_action);
        break;
    }
}

void TObjEneGyaranzo::run_hit_reaction() {
    unsigned long low_hp;
    if (mode != GYARANZO_MODE_DAMAGED) {
        if (fragment_cooldown <= 0) {
            fragment_cooldown = 60;
            spawn_hit_fragments();
        }
        low_hp = 0;
        switch (break_stage) {
        case 0:
            low_hp = hp <= hpmax / 3;
            break;
        case 1:
            low_hp = hp <= hpmax / 4;
            break;
        }
        if ((s32)low_hp != 0) {
            break_off_parts();
        }
        referenceHp = hp;
        play_sound_effect(remap_sound_for_area(0x4003AD0F), &position, 0, 0);
        if (!(behavior_flags & 0x40000)) {
            set_state(GYARANZO_MODE_DAMAGED);
            behavior_flags |= 1;
            return;
        }
        clear_actor_flags(0x200200);
    }
}

void TObjEneGyaranzo::update_damaged() {
    switch ((s32)state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        actorFlags &= ~0x200000;
        requested_action = 3;
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN: {
        advance_animation();
        Vec next = body_center;
        next.x += velocity.x;
        next.z += velocity.z;
        if (check_path_obstructed(this, &next) == 0) {
            move_with_wall_slide(this);
        } else {
            velocity.x = velocity.z = 0.0f;
        }
        velocity.x *= 0.5f;
        velocity.z *= 0.5f;
        apply_actor_gravity(this, NULL, 0.0f);
        update_collisions();
        if (action_flags != 8) {
            state = ENEMY_CUSTOM_STATE_LEAVE;
        }
        break;
    }
    case ENEMY_CUSTOM_STATE_LEAVE:
        actorFlags &= ~ACTOR_FLAG_HIT;
        behavior_flags &= ~1;
        next_action = GYARANZO_MODE_CHASE;
        break;
    }
}

void TObjEneGyaranzo::run_death_reaction() {
    set_state(GYARANZO_MODE_DEATH_BREAKUP);
    behavior_flags |= 1;
}

void TObjEneGyaranzo::update_death_breakup() {
    switch ((s32)state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        requested_action = 4;
        refresh_lobby_state();
        timer = 90;
        create_dead_spot(&body_center, 90, 20.0f);
        create_dead_spot(&body_center, 90, 20.0f);
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        advance_animation();
        timer--;
        if (timer < 0) {
            create_breakup_mdl(gyaranzo_breakup_model_obj, &gyaranzo_death_breakup_params, texlist, &body_center,
                               rotation.y);
            send_entity_set_flags();
            trigger_dell_biter_events(&body_center);
            play_sound_effect(remap_sound_for_area(0x4003AD10), &position, 0, 0);
            queue_destruction();
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        return;
    }
}

void TObjEneGyaranzo::hide_broken_parts() {
    s32 i;
    for (i = 0; i < broken_part_count; i++) {
        gyaranzo_model_resources[gyaranzo_flagged_resource_index_table[i]]->evalflags |= NJD_EVAL_HIDE;
    }
    for (; i < 13; i++) {
        gyaranzo_model_resources[gyaranzo_flagged_resource_index_table[i]]->evalflags &= ~NJD_EVAL_HIDE;
    }
    if (break_stage >= 1) {
        gyaranzo_broken_node25->evalflags |= NJD_EVAL_HIDE;
        gyaranzo_broken_node13->evalflags |= NJD_EVAL_HIDE;
    } else {
        gyaranzo_broken_node25->evalflags &= ~NJD_EVAL_HIDE;
        gyaranzo_broken_node13->evalflags &= ~NJD_EVAL_HIDE;
    }
}

void TObjEneGyaranzo::update_aim_and_fire() {
    s32 turn;
    s32 aimed;
    switch ((s32)state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        behavior_flags |= 0x40000;
        requested_action = 0;
        state = GYARANZO_AIM_AND_FIRE_STEP_AIM;
    case GYARANZO_AIM_AND_FIRE_STEP_AIM:
        aimed = 0;
        if (is_actor_cadence_frame(30)) {
            find_target_in_range(300.0f);
        }
        if (target != NULL) {
            Vec to_target = target->position;
            subtract_vector(&to_target, &position);
            turn = turn_toward_direction(movementParameters->turn_speed, &to_target);
            if (__abs(turn) < ANGLE_DEGREES(20)) {
                aimed = 1;
            }
        } else {
            aimed = 1;
        }
        if (aimed != 0) {
            timer = get_gyaranzo_missile_int_parameter(0);
            requested_action = 2;
            state = GYARANZO_AIM_AND_FIRE_STEP_FIRE;
        }
        break;
    case GYARANZO_AIM_AND_FIRE_STEP_FIRE:
        if (frame >= 28.0f) {
            spawn_missile_volley();
            state = GYARANZO_AIM_AND_FIRE_STEP_WAIT;
        }
        break;
    case GYARANZO_AIM_AND_FIRE_STEP_WAIT:
        timer--;
        if (timer <= 0) {
            state = ENEMY_CUSTOM_STATE_LEAVE;
            update_if_active(GYARANZO_MODE_IDLE);
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        behavior_flags &= ~0x40000;
        break;
    }
    advance_animation();
    apply_actor_gravity(this, NULL, 0.0f);
    update_collisions();
}

void TObjEneGyaranzo::spawn_missile() {
    Vec launch_position;
    s32 spin;
    render_anim_model_at_pos();
    this->get_anim_node_position(24, &launch_position);
    spin = (s32)(DEGREES_TO_ANGLE * __fmsubs(240.0f, random_ratio(), 120.0f));
    new TObjEneGyaranzoMine(this, &launch_position, rotation.y, spin);
    spawn_particle_effect(&launch_position, 243);
    play_sound_effect(this->remap_sound_for_area(0x4003B20D), &position, 0, 0);
}

// pool_data off: each chip's initializer template is reached with its own lis/addi.
#pragma pool_data off

void TObjEneGyaranzo::spawn_hit_fragments() {
    Vec pos = position;
    pos.y += 25.0f;
    const TObjChipParams first = {
        0.5f,
        0.04f,
        0.28f,
        { pos.x, pos.y, pos.z },
        { 6.0f, 7.0f, 6.0f },
        { 0x400, 0x100, 0x400 },
        5,
        50,
        position.y,
        1.0f,
        gyaranzo_bml_resource->models[0].model,
        gyaranzo_bml_resource->models[0].texlist,
        2,
    };
    const TObjChipParams second = {
        0.5f,
        0.04f,
        0.2f,
        { pos.x, pos.y, pos.z },
        { 5.5f, 6.5f, 5.5f },
        { 0x400, 0x100, 0x400 },
        4,
        50,
        position.y,
        1.0f,
        gyaranzo_bml_resource->models[1].model,
        gyaranzo_bml_resource->models[1].texlist,
        2,
    };
    const TObjChipParams third = {
        0.5f,
        0.04f,
        0.22f,
        { pos.x, pos.y, pos.z },
        { 5.5f, 7.0f, 5.5f },
        { 0x400, 0x100, 0x400 },
        5,
        50,
        position.y,
        1.0f,
        gyaranzo_bml_resource->models[2].model,
        gyaranzo_bml_resource->models[2].texlist,
        2,
    };

    new TObjChip(tl_05, &first);
    new TObjChip(tl_05, &second);
    new TObjChip(tl_05, &third);
}

#pragma pool_data reset

void TObjEneGyaranzo::break_off_parts() {
    s32 start;
    s32 end;
    s32 i;
    s32 part;
    Vec node;
    if (break_stage < 2) {
        break_stage++;
        switch (break_stage) {
        case 1:
            start = 0;
            broken_part_count = 5;
            end = 5;
            break;
        case 2:
            start = 5;
            broken_part_count = 13;
            end = 13;
            break;
        }
        render_anim_model_at_pos();
        for (i = start; i < end; i++) {
            part = gyaranzo_flagged_resource_index_table[i];
            get_anim_node_position(gyaranzo_resource_index_table[part], &node);
            {
                TObjChipParams p = {
                    0.5f,
                    0.03f,
                    0.15f,
                    { 0.0f, 0.0f, 0.0f },
                    { 3.5f, 5.0f, 3.5f },
                    { 0x400, 0x100, 0x400 },
                    3,
                    50,
                    0.0f,
                    1.0f,
                    0,
                    0,
                    2,
                };
                p.pos.x = node.x;
                p.pos.y = node.y;
                p.pos.z = node.z;
                p.floor_y = position.y;
                p.model = gyaranzo_resource_ptrs[part];
                p.textures = gyaranzo_bml_resource->models[3].texlist;
                new TObjChip(tl_05, &p);
            }
        }
    }
}

#pragma pool_data off

void TObjEneGyaranzo::spawn_missile_volley() {
    Vec pos;
    s32 i;
    gyaranzo_missile_volley_end_time = get_gyaranzo_missile_int_parameter(1) + 150;
    render_anim_model_at_pos();
    {
        GyaranzoMissileLaunch high_left = { &pos, -0x1000, rotation.y + 0x800, 1024.0f, 3.0f, 0.0f };
        GyaranzoMissileLaunch low_left = { &pos, -ANGLE_DEGREES(45), rotation.y + 0x800, 2048.0f, 10.0f, 0.4f };
        GyaranzoMissileLaunch high_right = { &pos, -0x1000, rotation.y - 0x800, 1024.0f, 3.0f, 0.0f };
        GyaranzoMissileLaunch low_right = { &pos, -ANGLE_DEGREES(45), rotation.y - 0x800, 2048.0f, 10.0f, 0.4f };
        u16 ids[4] = { NO_ENTITY_ID, NO_ENTITY_ID, NO_ENTITY_ID, NO_ENTITY_ID };
        s32 order[4] = { 0, 3, 1, 2 };
        for (i = 0; i < ARRAY_COUNT(ids); i++) {
            ids[i] = target_ids[order[i]];
        }
        get_anim_node_position(16, &pos);
        new TObjGyaranzoMissile(this, &high_left, ids[0]);
        new TObjGyaranzoMissile(this, &low_left, ids[1]);
        spawn_particle_effect(&pos, 243);
        get_anim_node_position(20, &pos);
        new TObjGyaranzoMissile(this, &high_right, ids[0]);
        new TObjGyaranzoMissile(this, &low_right, ids[1]);
        spawn_particle_effect(&pos, 243);
        if (break_stage >= 1) {
            get_anim_node_position(17, &pos);
            new TObjGyaranzoMissile(this, &high_left, ids[0]);
            new TObjGyaranzoMissile(this, &low_left, ids[1]);
            spawn_particle_effect(&pos, 243);
            get_anim_node_position(21, &pos);
            new TObjGyaranzoMissile(this, &high_right, ids[2]);
            new TObjGyaranzoMissile(this, &low_right, ids[3]);
            spawn_particle_effect(&pos, 243);
        }
        if (break_stage >= 2) {
            get_anim_node_position(18, &pos);
            new TObjGyaranzoMissile(this, &high_left, ids[0]);
            new TObjGyaranzoMissile(this, &low_left, ids[1]);
            spawn_particle_effect(&pos, 243);
            get_anim_node_position(22, &pos);
            new TObjGyaranzoMissile(this, &high_right, ids[2]);
            new TObjGyaranzoMissile(this, &low_right, ids[3]);
            spawn_particle_effect(&pos, 243);
            get_anim_node_position(19, &pos);
            new TObjGyaranzoMissile(this, &high_left, ids[2]);
            new TObjGyaranzoMissile(this, &low_left, ids[3]);
            spawn_particle_effect(&pos, 243);
            get_anim_node_position(23, &pos);
            new TObjGyaranzoMissile(this, &high_right, ids[2]);
            new TObjGyaranzoMissile(this, &low_right, ids[3]);
            spawn_particle_effect(&pos, 243);
        }
    }
    play_sound_effect(remap_sound_for_area(0x4003AD0A), &position, 0, 0);
}

#pragma pool_data reset

#pragma push
#pragma scheduling off

void EnemyTargetCandidate::copy_from(const EnemyTargetCandidate *source) {
    id = source->id;
    distance_squared = source->distance_squared;
}

#pragma pop

void TObjEneGyaranzo::select_targets() {
    s32 count;
    s32 n;
    s32 best;
    s32 i;
    TObjChara *p;
    s32 j;
    s32 k;
    f32 dist;
    Vec d;
    TObjGyaranzoMissile_target_slots[0].id = NO_ENTITY_ID;
    TObjGyaranzoMissile_target_slots[0].distance_squared = 0.0f;
    n = 0;
    best = 0;
    k = test_actor_flags(ACTOR_STATUS_CONFUSE);
    count = registered_player_count;
    if (k != 0) {
        count += registered_enemy_count;
    }
    for (i = 0; i < count; i++) {
        p = TObjPlayer::get_player_data(i);
        if (!TObjCollidable::is_valid_and_active(p))
            continue;
        if (p == this)
            continue;
        if (p->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN))
            continue;
        VecCopy(&d, &p->body_center);
        subtract_vector(&d, &body_center);
        dist = d.x * d.x + d.z * d.z;
        if (!(dist < 90000.0f))
            continue;
        if (check_path_obstructed(this, &p->body_center) == 1)
            continue;
        TObjGyaranzoMissile_target_slots[n].distance_squared = dist;
        TObjGyaranzoMissile_target_slots[n].id = p->get_entity_id();
        if (n > 0 && TObjGyaranzoMissile_target_slots[n].distance_squared >
                         TObjGyaranzoMissile_target_slots[best].distance_squared) {
            best = n;
        }
        n++;
        if (n >= ARRAY_COUNT(TObjGyaranzoMissile_target_slots))
            break;
    }
    {
        EnemyTargetCandidate def = { NO_ENTITY_ID, 0.0f };
        switch (n) {
        case 0:
            for (i = 0; i < ARRAY_COUNT(TObjGyaranzoMissile_target_slots); i++) {
                TObjGyaranzoMissile_target_slots[i].copy_from(&def);
            }
            break;
        case 2:
            for (i = n; i < ARRAY_COUNT(TObjGyaranzoMissile_target_slots); i++) {
                TObjGyaranzoMissile_target_slots[i].copy_from(&TObjGyaranzoMissile_target_slots[i % n]);
            }
            break;
        default:
            for (i = n; i < ARRAY_COUNT(TObjGyaranzoMissile_target_slots); i++) {
                TObjGyaranzoMissile_target_slots[i].copy_from(&TObjGyaranzoMissile_target_slots[best]);
            }
            break;
        }
    }
    target_count = n;
    for (i = 0; i < ARRAY_COUNT(TObjGyaranzoMissile_target_slots) - 1; i++) {
        for (j = i + 1; j < ARRAY_COUNT(TObjGyaranzoMissile_target_slots); j++) {
            if (TObjGyaranzoMissile_target_slots[i].distance_squared >
                TObjGyaranzoMissile_target_slots[j].distance_squared) {
                EnemyTargetCandidate tmp;
                tmp.copy_from(&TObjGyaranzoMissile_target_slots[i]);
                TObjGyaranzoMissile_target_slots[i].copy_from(&TObjGyaranzoMissile_target_slots[j]);
                TObjGyaranzoMissile_target_slots[j].copy_from(&tmp);
            }
        }
    }
    for (i = 0; i < ARRAY_COUNT(target_ids); i++) {
        target_ids[i] = TObjGyaranzoMissile_target_slots[i].id;
    }
}

void TObjEneGyaranzo::update_fade_in() {
    switch ((s32)state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        behavior_flags |= 4;
        actorFlags |= ACTOR_FLAG_INVULNERABLE;
        requested_action = 0;
        play_appear_effects(&body_center);
        appear_fade.start_fade_in();
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        advance_animation();
        if (appear_fade.advance_toward_max() == 1) {
            state = ENEMY_CUSTOM_STATE_LEAVE;
        }
        return;
    case ENEMY_CUSTOM_STATE_LEAVE:
        behavior_flags &= ~5;
        actorFlags &= ~ACTOR_FLAG_INVULNERABLE;
        update_if_active(GYARANZO_MODE_IDLE);
        break;
    }
}

void TObjEneGyaranzo::init_params_from_table() {
    movementParameters->move_speed = get_gyaranzo_missile_float_parameter(1);
    gyaranzo_missile_float_param2 = get_gyaranzo_missile_float_parameter(2);
    gyaranzo_missile_speed_scale = get_gyaranzo_missile_float_parameter(3);
    gyaranzo_missile_max_range = get_gyaranzo_missile_float_parameter(4);
}

// GYARANZO_MODE_RETURN_HOME: walk back to home_position, then resume through update_if_active.
void TObjEneGyaranzo::update_walk_to_target() {
    switch ((s32)state) {
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    case ENEMY_CUSTOM_STATE_ENTER:
        bodies->flags &=
            ~(COLLISION_BODY_TOUCHES_PLAYER | COLLISION_BODY_TOUCHES_ENEMY | COLLISION_BODY_TOUCHES_OBJECT);
        actorFlags &= ~ACTOR_FLAG_ATTACK_MISSED;
        requested_action = 1;
        VecCopy(&move_destination, &home_position);
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        advance_animation();
        apply_actor_gravity(this, NULL, 0.0f);
        VecCopy(&move_origin, &body_center);
        calc_velocity_toward_destination(this, move_origin, move_destination, movementParameters->move_speed);
        turn_toward_direction(movementParameters->turn_speed, &velocity);
        move_with_wall_slide(this);
        update_collisions();
        if (xz_distance_squared(&position, &home_position) <= 100.0f) {
            update_if_active(GYARANZO_MODE_IDLE);
        }
        break;
    }
}

s32 TObjEneGyaranzo::update_shock_clock() {
    if (TObjChara::update_shock_clock() != 0) {
        clear_flag_and_update();
        return 1;
    }
    return 0;
}

s32 TObjEneGyaranzo::update_movement_status() {
    if (TObjChara::update_movement_status() != 0) {
        clear_flag_and_update();
        return 1;
    }
    return 0;
}

void TObjEneGyaranzo::clear_flag_and_update() {
    if (next_action == GYARANZO_MODE_FADE_IN) {
        behavior_flags &= ~1;
        update_if_active(GYARANZO_MODE_IDLE);
    }
}
