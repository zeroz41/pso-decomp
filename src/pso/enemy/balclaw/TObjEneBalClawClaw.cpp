#include "pso/enemy/EnemyPlacement.h"
#include "pso/system/SoundEffect.h"
#include "pso/enemy/EnemyMovement.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "types.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/npc/NpcAnimationBinding.h"
#include "pso/system/AreaSound.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/enemy/balclaw/TObjEneBalClaw.h"
#include "pso/enemy/balclaw/TObjEneBalClawClaw.h"
#include "pso/enemy/balclaw/TObjEneBalClawBody.h"
#include <ginja/MatrixTransforms.h>
#include <ginja/TextureState.h>
#include "pso/object/TObjControl.h"
#include "pso/player/PlayerAttackParams.h"
#include "pso/player/TObjPlayer.h"
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "pso/system/BmlResource.h"
#include <ginja/MatrixOps.h>
#include "pso/system/SoundEffect.h"
#include "pso/system/vector.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/render/NinjaUtil.h"
#include "pso/network/TLobby.h"
#include <ginja/MatrixReflect.h>
#include <ginja/MatrixStack.h>
#include "pso/system/task/TObject.h"
#include <ginja/ChunkModelDraw.h>
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include <ginja/MatrixStack.h>
#include "pso/render/model_render_state.h"
#include "pso/npc/TargetPlayerLookup.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/player/PlayerCommands.h"
#include "pso/system/task/TMainTask.h"
#include "pso/object/base/TObjBase.h"
#include "pso/object/TDeadSpot.h"
#include "pso/object/base/EntityId.h"
#include "pso/enemy/EnemyRtIndex.h"

TObjMotionAction balclaw_claw_actions[7] = {
    { MOTION_MODE_LOOP, 0, 15, 1.0f, 0 },    { MOTION_MODE_LOOP, 0, 15, 1.0f, 0x1 },
    { MOTION_MODE_CHAIN, 0, 10, 0.8f, 0x4 }, { MOTION_MODE_CHAIN, 0, 11, 0.7f, 0x8 },
    { MOTION_MODE_ONCE, 0, 12, 0.5f, 0x10 }, { MOTION_MODE_LOOP, 0, 13, 0.7f, 0x1 },
    { MOTION_MODE_LOOP, 0, 14, 0.7f, 0x1 },
};
EnemyMoveParams balclaw_claw_movement = { 150.0f, 0.5555555f, 0x400, { 0x1E0000, 0, 1, 0 } };
CollisionBody bal_claw_claw_collision_body_template = { { 0.0f, 18.0f, 0.0f },
                                                        5.0f,
                                                        0.0f,
                                                        COLLISION_SHAPE_SPHERE,
                                                        COLLISION_BODY_ENABLED | COLLISION_BODY_LOW |
                                                            COLLISION_BODY_ENEMY,
                                                        { 0.0f, 0.0f, 0.0f },
                                                        0.0f };

player_stats *balclaw_claw_base_params[1];
AttackParams *balclaw_claw_attack_params[1];
ActorParamBlock *balclaw_claw_resistance_params[1];
BalClawBehaviorParams *balclaw_claw_behavior_params[1];

const char *balclaw_claw_class_name = "TObjEneBalClawClaw";

TObjEneBalClawClaw::TObjEneBalClawClaw(TObject *parent, EnemyPlacement *set_data) : TObjEneBalClaw(parent) {
    apply_set_data(set_data);
    init();
    if (set_data->wave != 0) {
        start_appear();
    }
}

// Spawned by the body (TObjEneBalClawClaw::create_from_body): takes the body's room, group, home and wobble state.
TObjEneBalClawClaw::TObjEneBalClawClaw(TObject *parent, TObjEneBalClawBody *body, u16 id, s32 index, const Vec *pos,
                                       s32 rot_y, s32)
    : TObjEneBalClaw(parent) {
    entity_id = id;
    set_index = index;
    room = body->room;
    set_group = body->set_group;
    VecCopy(&position, pos);
    VecCopy(&home_position, &body->home_position);
    rotation.z = 0;
    rotation.x = 0;
    rotation.y = rot_y;
    init();
    set_entry = NULL;
    wobble_angle = body->wobble_angle;
    wobble_offset = body->wobble_offset;
    hover_height = body->hover_height;
    detach();
}

void TObjEneBalClawClaw::init() {
    this->m_name = balclaw_claw_class_name;
    this->motion_list = balclaw_bml_resource->motions;
    this->action_table = balclaw_claw_actions;
    this->set_action_table(this->action_table);
    init_collision_body_parts(this, &bal_claw_claw_collision_body_template, 1);
    this->variant = 0;
    this->movementParameters = &balclaw_claw_movement;
    this->bind_enemy_combat_stats(balclaw_claw_base_params[0], balclaw_claw_attack_params[0],
                                  balclaw_claw_resistance_params[0]);
    this->load_params();
    this->requested_action = 0;
    this->set_animation(this->requested_action);
    this->set_requested_action(this->requested_action);
    this->hp = this->hpmax;
    this->tp = this->tpmax;
    this->referenceHp = this->hp;
    this->set_param(RT_INDEX_CLAW);
    VecCopy(&this->body_center, &this->position);
    this->body_center.y += 5.0f;
    register_by_id();
    this->set_model(2);
    this->wobble_angle = 0;
    this->wobble_offset = 0.0f;
    this->hover_height_min = 15.0f;
    this->hover_height_max = 40.0f;
    this->hover_height = this->hover_height_min;
    this->clear_attack_flag();
    VecCopy(&this->move_origin, (const Vec *)VecCopy(&this->move_destination, &this->position));
    this->clear_lobby_object_state();
}

TObjEneBalClawClaw::~TObjEneBalClawClaw() {
    free_collision_body_parts(this);
}

void *TObjEneBalClawClaw::create(EnemyPlacement *set_data) {
    TObjControl *control = new TObjControl(tl_04);
    return new TObjEneBalClawClaw(control, set_data);
}

TObjEneBalClawClaw *TObjEneBalClawClaw::create_from_body(TObjEneBalClawBody *body, u16 id, s32 index, const Vec *pos,
                                                         s32 rot_y, s32 hp) {
    TObjControl *control = new TObjControl(tl_04);
    return new TObjEneBalClawClaw(control, body, id, index, pos, rot_y, hp);
}

void TObjEneBalClawClaw::run_task() {
    u32 flags;
    TObjBase *parent;
    scroll_part_uvs();
    if (check_demo_mode() == 1) {
        load_params();
        run_demo_task();
        return;
    }
    flags = behavior_flags;
    if (flags & 0x20000000) {
        update_if_active(BALCLAW_CLAW_MODE_FOLLOW_BODY);
    } else if (flags & 0x10000000) {
        update_if_active(BALCLAW_CLAW_MODE_ATTACHED);
    } else {
        update_attack_distance_state();
    }
    if (mode != next_action) {
        if ((s32)state != ENEMY_CUSTOM_STATE_LEAVE) {
            state = ENEMY_CUSTOM_STATE_LEAVE;
            update_state();
        }
        mode = next_action;
        state = ENEMY_CUSTOM_STATE_ENTER;
    }
    target = static_cast<TObjChara *>(find_active_entity_by_id(targetId));
    release_destroyed_target();
    update_state();
    flags = behavior_flags;
    if (!(flags & 0x10000000)) {
        if (flags & 0x20000000) {
            wobble_offset = (0.2f + wobble_offset < 10.0f) ? 0.2f + wobble_offset : 10.0f;
        } else {
            update_wobble();
        }
        update_claw_angle();
        VecCopy(&body_center, &position);
        body_center.y += hover_height + wobble_offset;
        bodies->offset.y = hover_height + wobble_offset;
        submit_cursor_candidate(this, -1);
        minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
        return;
    }
    parent = (TObjBase *)find_entity_by_id(body_id);
    if (parent != NULL) {
        VecCopy(&position, &parent->position);
    }
}

void TObjEneBalClawClaw::update_state() {
    switch (mode) {
    case BALCLAW_MODE_WAIT:
        update_wait();
        return;
    case BALCLAW_MODE_CHASE:
        update_chase();
        return;
    case BALCLAW_MODE_ATTACK:
        update_attack();
        return;
    case BALCLAW_MODE_DAMAGE:
        update_damage();
        return;
    case BALCLAW_MODE_DEATH:
        run_death_sequence();
        return;
    case BALCLAW_MODE_APPEAR:
        update_appear();
        return;
    case BALCLAW_CLAW_MODE_ATTACHED:
        update_drop();
        return;
    case BALCLAW_CLAW_MODE_FOLLOW_BODY:
        update_follow_parent();
        return;
    case BALCLAW_CLAW_MODE_DETACHED:
        run_active_state();
        return;
    case BALCLAW_MODE_RETURN_HOME:
        update_return_home();
        return;
    case BALCLAW_MODE_RETREAT:
        update_retreat();
        break;
    }
}

void TObjEneBalClawClaw::update_attack_distance_state() {
    f32 dist;
    s32 next;
    s32 prev;
    TObjChara *chased;

    if (is_actor_cadence_frame(30)) {
        find_target_in_range(250.0f);
    }
    switch (mode) {
    case BALCLAW_MODE_RETURN_HOME:
    case BALCLAW_MODE_WAIT:
        if (is_actor_cadence_frame(30)) {
            if (target != NULL) {
                update_if_active(BALCLAW_MODE_CHASE);
                range_band = BALCLAW_RANGE_FAR;
                return;
            }
            if (xz_distance_squared(&position, &home_position) > 100.0f) {
                update_if_active(BALCLAW_MODE_RETURN_HOME);
                return;
            }
            reset_active_state();
        }
        return;
    case BALCLAW_MODE_CHASE:
        chased = target;
        if (chased != NULL) {
            dist = xz_distance_squared(&chased->position, &position);
            prev = range_band;
            switch (prev) {
            case BALCLAW_RANGE_NEAR:
                if (dist > 1600.0f) {
                    range_band = BALCLAW_RANGE_MID;
                }
                break;
            case BALCLAW_RANGE_MID:
                if (dist < 400.0f) {
                    clear_attack_flag();
                    range_band = BALCLAW_RANGE_NEAR;
                } else if (dist > 10000.0f) {
                    range_band = BALCLAW_RANGE_FAR;
                }
                break;
            case BALCLAW_RANGE_FAR:
                if (dist < 6400.0f) {
                    set_attack_distance_flag();
                    range_band = BALCLAW_RANGE_MID;
                }
                break;
            }
            next = range_band;
            if (prev != next) {
                switch (next) {
                case BALCLAW_RANGE_NEAR:
                    update_if_active(BALCLAW_MODE_ATTACK);
                    return;
                case BALCLAW_RANGE_MID:
                    clear_attack_flag();
                    return;
                case BALCLAW_RANGE_FAR:
                    set_attack_distance_flag();
                    return;
                }
            }
        } else {
            update_if_active(BALCLAW_MODE_RETURN_HOME);
        }
        break;
    }
}

void TObjEneBalClawClaw::run_demo_task() {}

void TObjEneBalClawClaw::update_chase() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        find_target_in_range(250.0f);
        if (targetId != NO_ENTITY_ID) {
            actorFlags &= ~(ACTOR_FLAG_ATTACK_MISSED | ACTOR_FLAG_INVULNERABLE);
            clear_flags_30();
            state = requested_action = 1;
        } else {
            reset_active_state();
        }
        target = static_cast<TObjChara *>(find_active_entity_by_id(targetId));
        if (target != NULL) {
            VecCopy(&move_destination, &target->body_center);
        }
        break;
    case ENEMY_CUSTOM_STATE_RUN: {
        if (target == NULL) {
            reset_active_state();
            break;
        }
        play_persistent_sound(0x4003B235, this, &position, 0, 0);
        update_enemy_wander_move(this, target->body_center, 1, movementParameters->move_speed);
        turn_toward_direction(movementParameters->turn_speed, &velocity);
        advance_animation();
        apply_actor_gravity(this, NULL, 0.0f);
        update_collisions();
        break;
    }
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    }
}

void TObjEneBalClawClaw::update_damage() {
    switch (state) {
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
        velocity.x *= 0.9f;
        velocity.z *= 0.9f;
        apply_actor_gravity(this, NULL, 0.0f);
        update_collisions();
        play_persistent_sound(0x4003B235, this, &position, 0, 0);
        if (action_flags != 8) {
            actorFlags &= ~ACTOR_FLAG_HIT;
            behavior_flags &= ~1;
            referenceHp = hp;
            reset_active_state();
        }
        break;
    }
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    }
}

void TObjEneBalClawClaw::run_death_sequence() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        refresh_lobby_state();
        requested_action = 4;
        fade.start_fade_out();
        create_particle_emitter_pair(&body_center);
        play_sound_effect(0x4003AD37, &position, 0, 0);
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        advance_animation();
        if (fade.decay_value_toward_floor() == 1) {
            spawn_dead_spot_kind0_scale7_5(&position, 0);
            send_entity_set_flags();
            queue_destruction();
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        return;
    }
}

void TObjEneBalClawClaw::update_attack() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    case ENEMY_CUSTOM_STATE_ENTER:
        if (target == NULL) {
            reset_active_state();
            return;
        }
        clear_attack_flag();
        behavior_flags &= ~8;
        state = requested_action = 1;
        break;
    case 1: {
        if (target == NULL) {
            reset_active_state();
            return;
        }
        update_enemy_wander_move(this, target->body_center, 1, 0.7f);
        turn_toward_direction(movementParameters->turn_speed, &velocity);
        if (target_distance_sq <= attack_params->get_attack_range() * attack_params->get_attack_range()) {
            state = requested_action = 2;
        }
        break;
    }
    case 2: {
        if (target == NULL) {
            reset_active_state();
            return;
        }
        update_enemy_wander_move(this, target->body_center, 1, 0.7f);
        turn_toward_direction(movementParameters->turn_speed, &velocity);
        if (is_passing_frame(8.0f)) {
            play_sound_effect(0x4003B032, &position, 0, 0);
            if (target->select_melee_contact_body(this, 1.0f) != 0) {
                target->apply_knockback_from_attacker(this, 3.0f);
                target->receive_physical_attack(this, 1.0f);
                behavior_flags |= 8;
            }
        }
        if (action_flags != 4) {
            timer = 90;
            update_if_active(BALCLAW_MODE_RETREAT);
        }
        break;
    }
    case 3:
        timer = timer - 1;
        if (timer <= 0) {
            reset_active_state();
        }
        break;
    }
    advance_animation();
    apply_actor_gravity(this, NULL, 0.0f);
    update_collisions();
}

void TObjEneBalClawClaw::update_appear() {
    s32 flags;
    s32 cleared;
    s32 old;

    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        behavior_flags |= 4;
        flags = actorFlags | ACTOR_FLAG_INVULNERABLE;
        actorFlags = flags;
        requested_action = 0;
        play_area_se_with_particle(&position);
        fade.start_fade_in();
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        advance_animation();
        apply_actor_gravity(this, NULL, 0.0f);
        if (fade.advance_toward_max() == 1) {
            old = behavior_flags;
            cleared = old & ~5;
            behavior_flags = cleared;
            state = ENEMY_CUSTOM_STATE_LEAVE;
            reset_active_state();
        }
        return;
    case ENEMY_CUSTOM_STATE_LEAVE:
        behavior_flags &= ~5;
        actorFlags &= ~ACTOR_FLAG_INVULNERABLE;
        break;
    }
}

void TObjEneBalClawClaw::update_wait() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        actorFlags |= ACTOR_FLAG_UNTARGETABLE;
        requested_action = 0;
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        advance_animation();
        apply_actor_gravity(this, NULL, 0.0f);
        return;
    case ENEMY_CUSTOM_STATE_LEAVE:
        actorFlags &= ~ACTOR_FLAG_UNTARGETABLE;
        return;
    }
}

void TObjEneBalClawClaw::render() {
    s32 shadow;
    s32 detail;
    s32 visible;

    if (!(actorFlags & ACTOR_FLAG_HIDDEN)) {
        detail = classify_actor_view_detail(120.0f, 400.0f, 10.0f);
        if (detail != 0) {
            shadow = 1;
            set_texture_list(texlist);
            select_actor_lighting(this);
            toggle_particle_effect();
            push_matrix();
            model_render_flags &= 0xFFFFFBFF;
            if (check_demo_mode() == 1) {
                post_translate_matrix(&position.x);
                rotate_matrix_x(0, rotation.x);
                rotate_matrix_y(0, rotation.y);
                draw_chunk_object(model);
            } else {
                translate_matrix(0, 0.0f, hover_height + wobble_offset, 0.0f);
                post_translate_matrix(&position.x);
                rotate_matrix_x(0, rotation.x);
                rotate_matrix_y(0, rotation.y);
                if (behavior_flags & 4) {
                    if (fade.has_visible_opacity()) {
                        fade.set_flags_and_apply_damage_color();
                        visible = 1;
                        if (defer_render() != 0) {
                            visible = 0;
                        }
                        if (visible != 0) {
                            if (detail == 1) {
                                draw();
                            } else {
                                draw_motion_model();
                            }
                        }
                        fade.clear_flag_and_notify();
                    } else {
                        shadow = 0;
                    }
                } else if (detail == 1) {
                    draw();
                } else {
                    draw_motion_model();
                }
            }
            pop_matrix();
            restore_scene_lighting();
            end_effect_render();
            render_scaled(shadow);
        }
    }
}

void TObjEneBalClawClaw::update_follow_parent() {
    TObjBase *parent = (TObjBase *)get_enemy_entity(body_id);
    if (parent == NULL || (parent->actorFlags & ACTOR_FLAG_DEAD)) {
        clear_flag();
        return;
    }
    switch (state) {
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    case ENEMY_CUSTOM_STATE_ENTER:
        requested_action = 1;
        clear_attack_flag();
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN: {
        select_enemy_destination(this, parent->position, 1);
        target_distance_sq = update_enemy_wander_move(this, parent->position, 1, movementParameters->move_speed);
        enemy_turn_half_toward_dest(this);
        advance_animation();
        apply_actor_gravity(this, NULL, 0.0f);
        check_object_collisions();
        break;
    }
    }
}

void TObjEneBalClawClaw::detach_at(Vec *pos, s32 rot_y, s16 hp) {
    VecCopy(&position, pos);
    rotation.y = rot_y;
    referenceHp = hp;
    this->hp = hp;
    detach();
    clear_all_status_effects();
}

s32 TObjEneBalClawClaw::check_active() {
    if (actorFlags & (ACTOR_FLAG_HIT | ACTOR_FLAG_DEAD)) {
        return 0;
    }
    return (u32)__cntlzw(behavior_flags & 0x10000000) >> 5;
}

void TObjEneBalClawClaw::join_body(u16 body_id) {
    this->body_id = body_id;
    targetId = body_id;
    behavior_flags |= 0x20000000;
    actorFlags &= ~ACTOR_FLAG_UNTARGETABLE;
    target_distance_sq = 100000.0f;
    update_if_active(BALCLAW_CLAW_MODE_FOLLOW_BODY);
    clear_all_status_effects();
}

void TObjEneBalClawClaw::clear_flag() {
    behavior_flags &= 0xDFFFFFFF;
    reset_active_state();
}

void TObjEneBalClawClaw::update_return_home() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    case ENEMY_CUSTOM_STATE_ENTER:
        actorFlags &= ~ACTOR_FLAG_ATTACK_MISSED;
        requested_action = 1;
        VecCopy(&move_destination, &home_position);
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        velocity.y = 0.0f;
        VecCopy(&move_origin, &body_center);
        calc_velocity_toward_destination(this, move_origin, move_destination, movementParameters->move_speed);
        turn_toward_direction(movementParameters->turn_speed, &velocity);
        move_with_wall_slide(this);
        advance_animation();
        apply_actor_gravity(this, NULL, 0.0f);
        break;
    }
}

void TObjEneBalClawClaw::reset_active_state() {
    update_if_active(BALCLAW_MODE_WAIT);
}

void TObjEneBalClawClaw::run_idle_action() {}

void TObjEneBalClawClaw::load_params() {}

void TObjEneBalClawClaw::attach() {
    set_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
    behavior_flags &= 0xDFFFFFFF;
    behavior_flags |= 0x10000000;
}

void TObjEneBalClawClaw::detach() {
    behavior_flags &= 0xEFFFFFFF;
    clear_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE);
    next_action = BALCLAW_CLAW_MODE_DETACHED;
}

void TObjEneBalClawClaw::update_drop() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    case ENEMY_CUSTOM_STATE_ENTER:
        requested_action = 0;
        fade.reset_color();
        behavior_flags |= 4;
        state = BALCLAW_CLAW_DROP_STEP_FADE_OUT;
    case BALCLAW_CLAW_DROP_STEP_FADE_OUT:
        advance_animation();
        apply_actor_gravity(this, NULL, 0.0f);
        if (fade.decay_value_toward_floor() == 1) {
            behavior_flags &= ~4;
            set_actor_flags(ACTOR_FLAG_HIDDEN);
            state = BALCLAW_CLAW_DROP_STEP_HIDDEN;
        }
        break;
    case BALCLAW_CLAW_DROP_STEP_HIDDEN:
        break;
    }
}

void TObjEneBalClawClaw::run_active_state() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        fade.reset_obstruction_fade();
        behavior_flags |= 5;
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        if (fade.advance_toward_max() == 1) {
            behavior_flags &= ~5;
            reset_active_state();
        }
        return;
    case ENEMY_CUSTOM_STATE_LEAVE:
        behavior_flags &= ~4;
        break;
    }
}

void TObjEneBalClawClaw::update_retreat() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    case ENEMY_CUSTOM_STATE_ENTER:
        actorFlags &= ~ACTOR_FLAG_ATTACK_MISSED;
        requested_action = 1;
        state = ENEMY_CUSTOM_STATE_RUN;
        retreat_timer = 120;
        break;
    case ENEMY_CUSTOM_STATE_RUN:
        if (target == NULL || --retreat_timer <= 0) {
            update_if_active(BALCLAW_MODE_WAIT);
            break;
        }
        velocity.y = 0.0f;
        move_along_ground_avoiding_walls(target->body_center, -0.6f, bodies->radius);
        turn_toward_direction(movementParameters->turn_speed, &velocity);
        advance_animation();
        apply_actor_gravity(this, NULL, 0.0f);
        update_collisions();
        break;
    }
}

// Registers the claw model (claw_body) and action table with the NPC model registry.
void TObjEneBalClawClaw::load_resources() {
    NpcAnimationBinding binding = { balclaw_bml_resource->motions, balclaw_claw_actions, 0, 1, 7 };
    BmlModelEntry *models;
    models = balclaw_bml_resource->models;
    TObjNpcEnemy::register_animated_chunk(0x14, models[2].model, models[2].texlist, &binding,
                                          bal_claw_claw_collision_body_template.radius, 15.0f);
}

void TObjEneBalClawClaw::free_resources() {}
