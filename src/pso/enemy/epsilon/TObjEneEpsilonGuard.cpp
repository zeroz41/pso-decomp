#include "pso/system/BmlAccessors.h"
#include "pso/effect/TBreakUpMdl.h"
#include <ginja/ChunkModelNodeCallback.h>
#include "AngleUnits.h"
#include "ArrayCount.h"
#include "pso/enemy/EnemyStateEvent.h"
#include "pso/enemy/EnemyRtIndex.h"
#include "pso/object/base/AttackKind.h"
#include "pso/object/base/ActorStatusFlags.h"
#include "pso/system/scene/OfflineGameScene.h"

struct NJS_OBJECT;
#include "pso/enemy/TObjEnemy.h"
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/enemy/epsilon/TObjEneEpsilon.h"
#include "pso/object/base/TObjAction.h"
#include "pso/object/base/TObjMotion.h"
#include <ginja/ChunkModelDraw.h>
#include "pso/enemy/epsilon/TObjEneEpsilonGuard.h"
#include "pso/player/TObjPlayer.h"
#include "pso/enemy/epsilon/TObjEneEpsilonBody.h"
#include "pso/object/base/ActorCollision.h"
#include <ginja/MatrixReflect.h>
#include "pso/system/SoundEffect.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixTransforms.h>
#include <ginja/AngleLookup.h>
#include "pso/camera/TCameraCtrl.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/system/GameModeQueries.h"
#include "pso/render/TCloseUpAlpha.h"
#include "pso/system/task/TObject.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/volopt/TBoss3VoloptP01.h"

#include <ginja/TextureState.h>
#include "pso/render/model_render_state.h"
#include <ginja/MatrixStack.h>

#include "pso/system/task/TMainTask.h"
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "pso/object/base/TObjBase.h"

player_stats *epsilon_guard_stats_params;
AttackParams *epsilon_guard_attack_params;
ActorParamBlock *epsilon_guard_resistance_params;
TObjEneEpsilonGuardParams *epsilon_guard_movement_params;
Vec epsilon_guard_node_origin;
s32 epsilon_guard_camera_step;
Vec *epsilon_guard_camera_ctrl_ptr;
extern const BreakUpParamRow epsilon_guard_breakup_params = { 20, 0.05f, 1.2f, 0.9f, 0.12f, 0.55f, 0.5f };
const char *epsilon_guard_class_name = "TObjEneEpsilonGuard";

EnemyMoveParams epsilon_guard_params = {
    150.0f,
    0.5555555f,
    0x400,
    { 0x1E0000, 0, 1, 0 },
};
TObjMotionAction epsilon_guard_action_table[1] = {
    { MOTION_MODE_LOOP, 0, 2, 1.0f, 0 },
};
// clang-format off
CollisionBody epsilon_guard_model_desc[2] = {
    { { 0.0f, 12.0f, 0.0f }, 2.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 12.0f, 0.0f }, 36.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on

s32 TObjEneEpsilon::update_movement_status() {
    return 0;
}

s32 TObjEneEpsilon::is_target_in_attack_range() {
    return 0;
}

TObjEneEpsilonGuard::TObjEneEpsilonGuard(TObject *parent, TObjEneEpsilonBody *body, s32 entity_id, s32 set_index,
                                         const Vec *pos, s32 angle)
    : TObjEneEpsilon(parent) {
    s32 i;
    m_name = epsilon_guard_class_name;
    body_id = body->get_entity_id();
    init_common_from(body);
    this->entity_id = entity_id;
    this->set_index = set_index;
    room = body->room;
    set_group = body->set_group;
    VecCopy(&position, pos);
    VecCopy(&home_position, &body->home_position);
    rotation.z = 0;
    rotation.x = 0;
    rotation.y = angle;
    init_model_and_state();
    set_intangible();
    flags |= FLAG_FOLLOWS_BODY;
    for (i = 0; i < ARRAY_COUNT(fades); i++) {
        fades[i].activate_and_dispatch();
    }
}

void TObjEneEpsilonGuard::init_model_and_state() {
    init_position_vectors();
    model = get_bml_model(epsilon_bml_resource, 2);
    texlist = get_bml_texlist(epsilon_bml_resource, 0);
    init_model(epsilon_guard_model_desc, 1);
    set_action_table(epsilon_guard_action_table);
    set_motion_list(epsilon_bml_resource->motions);
    requested_action = 0;
    set_animation(requested_action);
    set_requested_action(requested_action);
    reset_hp(epsilon_guard_stats_params, epsilon_guard_attack_params, epsilon_guard_resistance_params);
    set_collision_body_flags(0, COLLISION_BODY_IGNORE_ENEMY | COLLISION_BODY_TOUCHES_PLAYER);
    add_machine_attribute();
    movementParameters = &epsilon_guard_params;
    initialize_enemy_state(RT_INDEX_EPSIGARD);
    VecCopy(&effect_anchor, &position);
    flags = 0;
    flags |= FLAG_FOLLOWS_BODY;
    set_intangible();
    effect_model = get_bml_model(epsilon_bml_resource, 3);
    effect_motion = get_bml_motion(epsilon_bml_resource, 3);
    effect_frame = 0.0f;
    effect_timer = 0;
    state_step = 0;
    break_timer = 0;
    orbit_angle = 0;
    orbit_angle_step = 0;
    mode = STATE_FOLLOW_BODY;
    dispatch_action(mode, ENEMY_STATE_ENTER);
    collider = new TObjColli(NULL);
    collider->init_collision_body_parts(&epsilon_guard_model_desc[1], 1);
    emitter = NULL;
    add_immunity_flags(ACTOR_STATUS_AILMENT_MASK);
}

TObjEneEpsilonGuard::~TObjEneEpsilonGuard() {
    if (emitter != NULL) {
        emitter->queue_destruction();
        emitter = NULL;
    }
    if (collider != NULL) {
        collider->free_collision_body_parts();
        delete collider;
        collider = NULL;
    }
    free_collision_body_parts();
}

TObjEneEpsilonGuard *TObjEneEpsilonGuard::create(TObjEneEpsilonBody *body, s32 entity_id, s32 set_index, const Vec *pos,
                                                 s32 angle) {
    TObjEneEpsilonGuard *o;
    o = new TObjEneEpsilonGuard(tl_04, body, entity_id, set_index, pos, angle);
    return o;
}

void TObjEneEpsilonGuard::run_task() {
    TObjColli *body;
    if (update_status_effects() != 4) {
        update_guard_state();
        update_action_state();
        if (!(flags & FLAG_FOLLOWS_BODY)) {
            update_body_colliders();
            update_center_position();
            submit_default_cursor_candidate();
            render_minimap_dot();
            return;
        }
        body = find_entity_by_id(body_id);
        if (body != NULL) {
            VecCopy(&position, &body->position);
            update_center_position();
        }
    } else if (mode == STATE_FOLLOW_BODY) {
        transition_enemy_state(STATE_FOLLOW_BODY);
    }
}

void TObjEneEpsilonGuard::dispatch_action(u32 state, s32 msg) {
    switch (state) {
    case STATE_FOLLOW_BODY:
        handle_event(msg);
        return;
    case STATE_MOVE_OUT:
        state_move_out(msg);
        return;
    case STATE_ORBIT:
        state_orbit(msg);
        return;
    case STATE_FADE_OUT:
        state_fade_out(msg);
        return;
    case STATE_BREAK:
        handle_break_state(msg);
        return;
    case STATE_DESTROY:
        handle_message(msg);
        return;
    }
}

void TObjEneEpsilonGuard::refresh_target() {}

void TObjEneEpsilonGuard::run_death_reaction() {}

void TObjEneEpsilonGuard::run_hit_reaction() {}

void TObjEneEpsilonGuard::run_miss_reaction() {}

void TObjEneEpsilonGuard::set_orbit_destination(s32 angle) {
    enemy_copy_target_destination();
    destination.x = __fmadds(epsilon_guard_movement_params->orbit_radius, sin_table_lookup(angle), destination.x);
    destination.z = __fmadds(epsilon_guard_movement_params->orbit_radius, cos_table_lookup(angle), destination.z);
}

s32 TObjEneEpsilonGuard::calc_angle_to_target() {
    f32 x;

    enemy_copy_target_destination();
    x = position.x;
    return (s32)(RADIANS_TO_ANGLE * atan2_float(x - destination.x, position.z - destination.z));
}

void TObjEneEpsilonGuard::update_body_colliders() {
    set_part_local_pos(&body_center, 0);
}

void TObjEneEpsilonGuard::update_center_position() {
    body_center.x = position.x;
    body_center.y = 24.0f + position.y;
    body_center.z = position.z;
    VecCopy(&center, &body_center);
}

void TObjEneEpsilonGuard::check_collisions() {
    TObjEneDD::check_collisions();
    if (bodies->flags & COLLISION_BODY_BLOCKED_BY_PLAYER) {
        flags |= FLAG_BLOCKED_BY_PLAYER;
    } else {
        flags &= ~FLAG_BLOCKED_BY_PLAYER;
    }
    update_center_position();
}

void TObjEneEpsilonGuard::update_guard_state() {
    s16 state;
    TObjColli *body;

    if (!(flags & FLAG_BROKEN)) {
        body = find_entity_by_id(body_id);
        if ((body == NULL) || (((TObjEneEpsilonBody *)body)->is_being_destroyed() == 1)) {
            if (flags & FLAG_FOLLOWS_BODY) {
                transition_enemy_state(STATE_DESTROY);
            } else {
                transition_enemy_state(STATE_BREAK);
            }
        } else {
            current_target = (TObjAction *)body;
            target_id = current_target->get_entity_id();
            enemy_copy_target_destination();
            update_effect_attack();
        }
        if (flags & FLAG_EFFECT_ACTIVE) {
            play_persistent_sound(0x4003A846, this, &position, 0, 0);
            return;
        }
        state = mode;
        if ((state != STATE_BREAK) && (state != STATE_DESTROY)) {
            play_persistent_sound(0x4003AD43, this, &position, 0, 0);
        }
    }
}

void TObjEneEpsilonGuard::update_effect_attack() {
    f32 lim;
    s32 i;
    TObjAction *p;
    TObjEneEpsilonBody *body;
    if (flags & FLAG_EFFECT_ACTIVE) {
        switch (effect_step) {
        case EFFECT_STEP_START:
            effect_scale = 0.0f;
            effect_timer = 0;
            effect_frame = 0.0f;
            effect_step = EFFECT_STEP_GROW;
            emitter = create_particle_emitter(&body_center, 545);
            break;
        case EFFECT_STEP_GROW:
            effect_scale += 0.1f;
            if (emitter != NULL) {
                emitter->set_position(&body_center);
            }
            if (effect_scale >= 1.0f) {
                effect_scale = 1.0f;
                effect_step = EFFECT_STEP_HOLD;
            }
            break;
        case EFFECT_STEP_HOLD:
            effect_timer++;
            if (emitter != NULL) {
                emitter->set_position(&body_center);
            }
            if (effect_timer >= epsilon_guard_movement_params->attack_hold_frames) {
                effect_scale = 1.0f;
                effect_step = EFFECT_STEP_SHRINK;
            }
            break;
        case EFFECT_STEP_SHRINK:
            effect_scale -= 0.1f;
            if (emitter != NULL) {
                emitter->set_position(&body_center);
            }
            if (effect_scale <= 0.0f) {
                effect_scale = 0.0f;
                flags &= ~FLAG_EFFECT_ACTIVE;
                if (emitter != NULL) {
                    emitter->queue_destruction();
                    emitter = NULL;
                }
            }
            break;
        default:
            flags &= ~FLAG_EFFECT_ACTIVE;
            if (emitter != NULL) {
                emitter->queue_destruction();
                emitter = NULL;
            }
            break;
        }
        lim = (f32)effect_motion->nbFrame - 1.0f;
        effect_frame += 0.5f;
        if (lim < effect_frame) {
            effect_frame -= lim;
        }
        epsilon_guard_model_desc[1].radius = 36.0f * effect_scale;
        VecCopy(&collider->position, &position);
        clear_hit_actors();
        collider->check_player_collisions();
        if (collider->bodies->flags & COLLISION_BODY_TOUCHES_PLAYER) {
            for (i = 0; i < 16; i++) {
                p = TObjPlayer::get_hit_actor(i);
                if (p == NULL) {
                    break;
                }
                if (obj_is_hit_receivable(p)) {
                    body = (TObjEneEpsilonBody *)find_entity_by_id(body_id);
                    if (body != 0 && !p->is_actor_dead()) {
                        DirectAttackPayload attack;
                        f32 damage;
                        attack.kind = body->get_table_value_by_index();
                        attack.power = epsilon_guard_movement_params->attack_power;
                        damage = p->receive_direct_attack(this, attack, 0, -1, -1);
                        p->apply_knockback_from_attacker(this, damage);
                    }
                }
            }
        }
    } else if (emitter != NULL) {
        emitter->queue_destruction();
        emitter = NULL;
    }
}

void TObjEneEpsilonGuard::handle_event(s32 msg) {
    switch (msg) {
    case ENEMY_STATE_ENTER:
        requested_action = 0;
        set_next_mode(STATE_FOLLOW_BODY);
        set_intangible();
        flags |= FLAG_FOLLOWS_BODY;
        flags &= ~(FLAG_MOVE_OUT_REQUESTED | FLAG_ORBITING);
        return;
    case ENEMY_STATE_DECIDE:
        if (flags & FLAG_MOVE_OUT_REQUESTED) {
            transition_enemy_state(STATE_MOVE_OUT);
        }
    case ENEMY_STATE_LEAVE:
        return;
    case ENEMY_STATE_UPDATE:
        flags |= FLAG_FOLLOWS_BODY;
        break;
    }
}

void TObjEneEpsilonGuard::state_move_out(s32 msg) {
    switch (msg) {
    case ENEMY_STATE_ENTER:
        requested_action = 0;
        set_next_mode(STATE_MOVE_OUT);
        flags &= ~(FLAG_ORBIT_REQUESTED | FLAG_ORBITING | FLAG_FOLLOWS_BODY | FLAG_AT_ORBIT_RADIUS);
        clear_intangible();
        return;
    case ENEMY_STATE_DECIDE:
        if (flags & FLAG_ORBIT_REQUESTED) {
            transition_enemy_state(STATE_ORBIT);
        }
    case ENEMY_STATE_LEAVE:
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        enemy_copy_target_destination();
        update_velocity();
        if (!(flags & FLAG_AT_ORBIT_RADIUS)) {
            TObjEneEpsilonGuardParams *d = epsilon_guard_movement_params;
            if (destination_distance > d->orbit_radius + d->move_out_speed) {
                flags |= FLAG_AT_ORBIT_RADIUS;
            } else {
                move_with_wall_slide_commit(-destination_direction.x, -destination_direction.z, d->move_out_speed);
            }
        }
        rotation.y = calc_angle_to_target();
        check_collisions();
        break;
    }
}

void TObjEneEpsilonGuard::state_orbit(s32 msg) {
    TObjEneEpsilonBody *body;

    switch (msg) {
    case ENEMY_STATE_ENTER:
        requested_action = 0;
        set_next_mode(STATE_ORBIT);
        flags |= FLAG_ORBITING;
        flags &= ~(FLAG_FADE_OUT_REQUESTED | FLAG_FOLLOWS_BODY);
        clear_intangible();
        state_step = ORBIT_STEP_START;
        orbit_angle = rotation.y;
        orbit_angle_step = 0;
        return;
    case ENEMY_STATE_DECIDE:
        if (flags & FLAG_FADE_OUT_REQUESTED) {
            transition_enemy_state(STATE_FADE_OUT);
        }
    case ENEMY_STATE_LEAVE:
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        switch (state_step) {
        case ORBIT_STEP_START:
            if (flags & FLAG_ORBIT_REVERSED) {
                orbit_angle_step = (s32)((-65536.0f * epsilon_guard_movement_params->orbit_speed) /
                                         (6.283184f * epsilon_guard_movement_params->orbit_radius));
            } else {
                orbit_angle_step = (s32)((65536.0f * epsilon_guard_movement_params->orbit_speed) /
                                         (6.283184f * epsilon_guard_movement_params->orbit_radius));
            }
            state_step = ORBIT_STEP_ORBIT;
            break;
        case ORBIT_STEP_ORBIT:
            body = (TObjEneEpsilonBody *)find_entity_by_id(body_id);
            if (body != NULL) {
                if (TObjEneEpsilonBody::is_orbit_paused() == 1) {
                    flags &= ~FLAG_ORBITING;
                    state_step = ORBIT_STEP_PAUSED;
                    break;
                }
                if (body->is_guard_blocked() == 1) {
                    break;
                }
            }
            orbit_angle += orbit_angle_step;
            set_orbit_destination(orbit_angle);
            update_velocity();
            this->move_with_wall_slide_commit(destination_direction.x, destination_direction.z,
                                              epsilon_guard_movement_params->orbit_speed);
            break;
        case ORBIT_STEP_PAUSED:
            if ((find_entity_by_id(body_id) != NULL) && !TObjEneEpsilonBody::is_orbit_paused()) {
                flags |= FLAG_ORBITING;
                state_step = ORBIT_STEP_ORBIT;
            }
            break;
        }
        rotation.y = calc_angle_to_target();
        check_collisions();
        break;
    }
}

void TObjEneEpsilonGuard::state_fade_out(s32 msg) {
    switch (msg) {
    case ENEMY_STATE_ENTER:
        requested_action = 0;
        set_next_mode(STATE_FADE_OUT);
        fade.set_rate_from_divisor(20);
        fade.reset_color();
        flags &= ~(FLAG_ORBITING | FLAG_FOLLOWS_BODY);
        clear_intangible();
        break;
    case ENEMY_STATE_DECIDE:
        if (fade.decay_value_toward_floor() != 0) {
            transition_enemy_state(STATE_FOLLOW_BODY);
            flags |= FLAG_FOLLOWS_BODY;
            set_intangible();
            break;
        }
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        check_collisions();
        break;
    }
}

void TObjEneEpsilonGuard::handle_break_state(s32 msg) {
    switch (msg) {
    case ENEMY_STATE_ENTER:
        requested_action = 0;
        set_next_mode(STATE_BREAK);
        flags |= FLAG_BROKEN;
        flags &= ~(FLAG_ORBITING | FLAG_FOLLOWS_BODY);
        clear_intangible();
        spawn_effect_f8(&effect_anchor, 20);
        state_step = 0;
        break_timer = 0;
        break;
    case ENEMY_STATE_DECIDE:
        if (state_step == 1) {
            transition_enemy_state(STATE_DESTROY);
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        break_timer++;
        if (break_timer >= 20) {
            clear_intangible();
            create_breakup_mdl(epsilon_guard_breakup_model, &epsilon_guard_breakup_params, texlist, &position,
                               rotation.y);
            play_sound_effect(0x4003AD4C, &body_center, 0, 0);
            trigger_dell_biter_events(&body_center);
            state_step = 1;
        }
        check_collisions();
        break;
    }
}

void TObjEneEpsilonGuard::handle_message(s32 msg) {
    switch (msg) {
    case ENEMY_STATE_ENTER:
        set_intangible();
        flags |= FLAG_ORBITING | FLAG_FOLLOWS_BODY;
        send_entity_set_flags();
        return;
    case ENEMY_STATE_DECIDE:
        queue_destruction();
    case ENEMY_STATE_LEAVE:
    case ENEMY_STATE_UPDATE:
        return;
    }
}

void TObjEneEpsilonGuard::advance_camera_ctrl_step(NJS_OBJECT *) {
    if (epsilon_guard_camera_step == 0) {
        forward_transform_to_view(&epsilon_guard_node_origin, epsilon_guard_camera_ctrl_ptr);
    }
    epsilon_guard_camera_step += 1;
}

void TObjEneEpsilonGuard::render() {
    s32 detail;
    if (!check_demo_mode() && !(actorFlags & ACTOR_FLAG_HIDDEN)) {
        detail = 0;
        if (!(flags & FLAG_FOLLOWS_BODY)) {
            if (is_online()) {
                detail = classify_actor_view_detail(600.0f, 600.0f, 15.0f);
            } else if (update_object_view_visibility(600.0f, 15.0f) != 0) {
                detail = 1;
            } else {
                detail = 0;
            }
        }
        if (detail != 0) {
            draw_ground_shadow(0, 0);
            defer_render();
            render_with_fade(detail);
            render_guard_effect();
            return;
        }
        effect_anchor.x = 0.0f;
        effect_anchor.y = 0.0f;
        effect_anchor.z = 0.0f;
        calc_joint_position(&effect_anchor, 0);
    }
}

void TObjEneEpsilonGuard::render_with_fade(s32 detail) {
    s32 i;
    TCloseUpAlpha *fade;
    i = 0;
    if (is_split_screen()) {
        i = TCameraCtrl::get_camera_mode();
    }
    saved_model_render_flags = model_render_flags;
    saved_chunk_polygon_flags_and_mask = chunk_polygon_flags_and_mask;
    saved_chunk_polygon_flags_or_mask = chunk_polygon_flags_or_mask;
    fade = &this->fades[i];
    fade->update();
    if (fade->updateFromCamera(&this->body_center) != 0) {
        fade->set_flags_and_apply_damage_color();
        if (!(main_task.get_task_flags() & 0x200)) {
            model_render_flags = saved_model_render_flags;
            chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
            chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
            return;
        }
    } else if (this->mode == STATE_FADE_OUT) {
        this->fade.set_flags_and_apply_damage_color();
        if (!(main_task.get_task_flags() & 0x200)) {
            model_render_flags = saved_model_render_flags;
            chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
            chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
            return;
        }
    } else if (main_task.get_task_flags() & 0x200) {
        model_render_flags = saved_model_render_flags;
        chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
        chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
        return;
    }
    this->update_secondary_light();
    set_texture_list(this->texlist);
    push_matrix();
    post_translate_matrix(&this->position.x);
    translate_matrix(0, 0.0f, 24.0f, 0.0f);
    rotate_matrix_y(0, this->rotation.y);
    enable_model_depth_write();
    epsilon_guard_camera_step = 0;
    epsilon_guard_camera_ctrl_ptr = &this->effect_anchor;
    this->effect_anchor.x = 0.0f;
    this->effect_anchor.y = 0.0f;
    this->effect_anchor.z = 0.0f;
    set_chunk_model_node_callback(advance_camera_ctrl_step);
    toggle_particle_effect();
    if (detail == 1) {
        this->TObjMotion::draw();
    } else {
        this->draw_motion_model();
    }
    end_effect_render();
    set_chunk_model_node_callback(NULL);
    pop_matrix();
    this->update_primary_light();
    if (fade->updateFromCamera(&this->body_center) != 0) {
        fade->clear_flag_and_notify();
    } else if (this->mode == STATE_FADE_OUT) {
        this->fade.clear_flag_and_notify();
    }
    model_render_flags = saved_model_render_flags;
    chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
    chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
}

void TObjEneEpsilonGuard::render_guard_effect() {
    f32 scale;

    if ((flags & FLAG_EFFECT_ACTIVE) && (main_task.get_task_flags() & 0x200)) {
        set_texture_list(texlist);
        push_matrix();
        post_translate_matrix(&position.x);
        translate_matrix(0, 0.0f, 24.0f, 0.0f);
        scale = effect_scale;
        scale_matrix(0, scale, scale, scale);
        set_motion_packed_rotation();
        draw_model_motion(effect_model, effect_motion, effect_frame);
        clear_motion_packed_rotation();
        pop_matrix();
    }
}

void TObjEneEpsilonGuard::request_move_out(const Vec *pos, s32 angle, s32 reverse) {
    VecCopy(&position, pos);
    rotation.y = angle;
    if (reverse != 0) {
        flags |= FLAG_ORBIT_REVERSED;
    } else {
        flags &= ~FLAG_ORBIT_REVERSED;
    }
    flags |= FLAG_MOVE_OUT_REQUESTED;
    clear_all_status_effects();
}

void TObjEneEpsilonGuard::request_orbit() {
    flags |= FLAG_ORBIT_REQUESTED;
    clear_all_status_effects();
}

void TObjEneEpsilonGuard::request_fade_out() {
    flags |= FLAG_FADE_OUT_REQUESTED;
    clear_all_status_effects();
}

void TObjEneEpsilonGuard::start_attack_effect() {
    effect_step = EFFECT_STEP_START;
    flags |= FLAG_EFFECT_ACTIVE;
    clear_all_status_effects();
}

s32 TObjEneEpsilonGuard::is_guard_ready() {
    if (actorFlags & (ACTOR_FLAG_HIT | ACTOR_FLAG_DEAD)) {
        return 0;
    }
    if (flags & FLAG_FOLLOWS_BODY) {
        return 0;
    }
    if (flags & FLAG_EFFECT_ACTIVE) {
        return 0;
    }
    return (flags & FLAG_ORBITING) != 0;
}

s32 TObjEneEpsilonGuard::is_state_flag_set() {
    if (actorFlags & (ACTOR_FLAG_HIT | ACTOR_FLAG_DEAD)) {
        return 0;
    }
    if (flags & FLAG_FOLLOWS_BODY) {
        return 0;
    }
    if (flags & FLAG_EFFECT_ACTIVE) {
        return 0;
    }
    return (flags & FLAG_ORBITING) != 0;
}

s32 TObjEneEpsilonGuard::is_guard_active() {
    if (actorFlags & (ACTOR_FLAG_HIT | ACTOR_FLAG_DEAD)) {
        return 0;
    }
    if (mode != STATE_MOVE_OUT) {
        return 0;
    }
    return ((u32)flags >> 9) & 1;
}

s32 TObjEneEpsilonGuard::is_following_body() {
    if (actorFlags & (ACTOR_FLAG_HIT | ACTOR_FLAG_DEAD)) {
        return 0;
    }
    return ((u32)flags >> 4) & 1;
}

s32 TObjEneEpsilonGuard::is_blocked_by_player() {
    return ((u32)flags >> 7) & 0x1;
}

f32 TObjEneEpsilonGuard::receive_direct_attack(TObjBase *attacker, DirectAttackPayload msg, CollisionBody *body,
                                               s32 tech, s32 flags) {
    if (msg.kind == ATTACK_KIND_ACTION_HOLD) {
        return TObjAction::receive_direct_attack(attacker, msg, body, tech, flags);
    }
    try_apply_damage(&body_center, 0);
    return 0.0f;
}

f32 TObjEneEpsilonGuard::receive_physical_attack(TObjAction *, f32) {
    try_apply_damage(&body_center, 0);
    return 0.0f;
}

f32 TObjEneEpsilonGuard::receive_weapon_special_attack(TObjAction *, CollisionBody *) {
    try_apply_damage(&body_center, 0);
    return 0.0f;
}
