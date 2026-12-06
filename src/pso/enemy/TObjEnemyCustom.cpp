#include "pso/npc/TargetPlayerLookup.h"
#include "pso/enemy/EnemyMovement.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/enemy/balclaw/TObjEneBalClawBody.h"
#include "pso/enemy/dubchik/TObjEneDubchik.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include "pso/map/CsnQuery.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixVector.h>
#include <ginja/TextureState.h>
#include "pso/object/base/TObjMotion.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/math/InverseTrig.h"
#include "pso/render/render_util.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/player/PlayerCommands.h"
#include <ginja/GinjaTextureMatrices.h>
#include "pso/render/NinjaUtil.h"
#include "pso/system/vector.h"
#include <ginja/MatrixReflect.h>
#include <ginja/MatrixStack.h>
#include <ginja/ProjectedStripDraw.h>
#include <ginja/MatrixStack.h>
#include <ginja/MatrixOps.h>
#include <stdlib.h>
#include <ginja/DebugFont.h>
#include "pso/network/client_id.h"
#include "pso/object/base/TObjBase.h"
#include "pso/player/PlayerSlots.h"
#include "pso/npc/TargetPlayerLookup.h"
#include "AngleUnits.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "pso/object/base/ActorStatusFlags.h"

static const char *TObjEnemyCustom_name = "TObjEnemyCustom";

static NJS_OBJECT **visible_node_cursor;
static s32 visible_node_count;

static void collect_visible_subtree(NJS_OBJECT *node);

TObjEnemyCustom::TObjEnemyCustom(TObject *parent) : TObjEnemy(parent) {
    m_name = TObjEnemyCustom_name;
    next_action = ENEMY_CUSTOM_MODE_IDLE;
    resume_action = ENEMY_CUSTOM_MODE_IDLE;
    state = ENEMY_CUSTOM_STATE_ENTER;
    previous_action = ENEMY_CUSTOM_MODE_IDLE;
    resetTimer = 15;
    timer = resetTimer;
    behavior_flags = 0;
}

TObjEnemyCustom::~TObjEnemyCustom() {}

void TObjEnemyCustom::run_task() {
    if (check_demo_mode() == 1) {
        run_demo_task();
        return;
    }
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
    update_prev_position();
    VecCopy(&center, &body_center);
}

void TObjEnemyCustom::dispatch_state() {
    switch (mode) {
    case ENEMY_CUSTOM_MODE_IDLE:
        update_state();
        return;
    case ENEMY_CUSTOM_MODE_MOVE:
        update_wander_state();
        return;
    case ENEMY_CUSTOM_MODE_ATTACK:
        update();
        return;
    case ENEMY_CUSTOM_MODE_MISS:
        update_state_machine();
        return;
    case ENEMY_CUSTOM_MODE_HIT:
        update_knockback_state();
        return;
    case ENEMY_CUSTOM_MODE_DEATH:
        update_dying_state();
        return;
    case 6:
        break;
    }
}

void TObjEnemyCustom::refresh_target() {}

void TObjEnemyCustom::run_idle_action() {
    this->update_if_active(ENEMY_CUSTOM_MODE_IDLE);
}

void TObjEnemyCustom::update_state() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        this->requested_action = 0;
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        advance_animation();
        if (!(actorFlags & ACTOR_FLAG_ON_GROUND)) {
            apply_actor_gravity(this, NULL, 0.0f);
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        actorFlags &= ~ACTOR_FLAG_UNTARGETABLE;
        break;
    }
}

void TObjEnemyCustom::run_move_action() {
    this->update_if_active(ENEMY_CUSTOM_MODE_MOVE);
}

void TObjEnemyCustom::update_wander_state() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    case ENEMY_CUSTOM_STATE_ENTER:
        this->requested_action = 1;
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        advance_animation();
        if (target != NULL) {
            f32 distance = update_enemy_wander_move(this, target->body_center, 1, movementParameters->move_speed);
            EnemyMoveParams *params = movementParameters;
            if (params->search_range < distance || distance < params->move_speed) {
                target = NULL;
            }
            turn_toward_direction(movementParameters->turn_speed, &velocity);
        }
        apply_actor_gravity(this, NULL, 0.0f);
        update_collisions();
        return;
    }
}

void TObjEnemyCustom::run_attack_action() {
    this->update_if_active(ENEMY_CUSTOM_MODE_ATTACK);
}

void TObjEnemyCustom::update() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        this->requested_action = 2;
        actorFlags |= 0x200000;
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        enemy_turn_toward_dest(movementParameters->turn_speed);
        advance_animation();
        if (is_passing_frame(10.0f)) {
            if (target->select_melee_contact_body(this, 1.0f) != 0) {
                target->receive_physical_attack(this, 1.0f);
                target->apply_knockback_from_attacker(this, 3.0f);
            }
        }
        update_collisions();
        if (this->action_flags != 4) {
            state = ENEMY_CUSTOM_STATE_LEAVE;
        }
        return;
    case ENEMY_CUSTOM_STATE_LEAVE:
        next_action = ENEMY_CUSTOM_MODE_MOVE;
        actorFlags &= ~0x200000;
        break;
    }
}

void TObjEnemyCustom::run_miss_reaction() {}

void TObjEnemyCustom::update_state_machine() {
    s16 remaining;
    switch ((s32)state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        this->requested_action = 0;
        actorFlags &= ~0x600000;
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        advance_animation();
        if (!(actorFlags & ACTOR_FLAG_ON_GROUND)) {
            apply_actor_gravity(this, NULL, 0.0f);
        }
        update_collisions();
        remaining = timer;
        timer = remaining - 1;
        if (remaining < 0) {
            state = ENEMY_CUSTOM_STATE_LEAVE;
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        actorFlags &= ~ACTOR_FLAG_ATTACK_MISSED;
        timer = resetTimer;
        referenceHp = hp;
        next_action = ENEMY_CUSTOM_MODE_MOVE;
        break;
    }
}

void TObjEnemyCustom::run_hit_reaction() {
    this->set_state(ENEMY_CUSTOM_MODE_HIT);
    behavior_flags |= 1;
}

void TObjEnemyCustom::update_knockback_state() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        actorFlags &= ~0x200000;
        this->requested_action = 3;
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        advance_animation();
        move_with_wall_slide(this);
        velocity.x *= 0.5f;
        velocity.z *= 0.5f;
        apply_actor_gravity(this, NULL, 0.0f);
        update_collisions();
        if (this->action_flags != 8) {
            state = ENEMY_CUSTOM_STATE_LEAVE;
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        actorFlags &= ~ACTOR_FLAG_HIT;
        behavior_flags &= ~1;
        referenceHp = hp;
        next_action = ENEMY_CUSTOM_MODE_MOVE;
        break;
    }
}

void TObjEnemyCustom::run_death_reaction() {
    this->set_state(ENEMY_CUSTOM_MODE_DEATH);
    behavior_flags |= 1;
}

void TObjEnemyCustom::start_appear() {
    this->set_state(ENEMY_CUSTOM_MODE_APPEAR);
    behavior_flags |= 1;
}

void TObjEnemyCustom::update_dying_state() {
    switch ((s32)state) {
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    case ENEMY_CUSTOM_STATE_ENTER:
        this->requested_action = 4;
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        advance_animation();
        apply_actor_gravity(this, NULL, 0.0f);
        update_collisions();
        if (this->frame < 0.5f * (30.0f * this->play_speed)) {
            move_with_wall_slide(this);
            velocity.x *= 0.5f;
            velocity.z *= 0.5f;
        }
        break;
    default:
        break;
    }
}

void TObjEnemyCustom::render() {
    if (update_object_view_visibility(400.0f, 20.0f) != 0) {
        set_texture_list(texlist);
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(0, rotation.y);
        model_render_flags &= ~0x400;
        if (check_demo_mode() == 1) {
            draw_chunk_object(model);
        } else {
            draw();
        }
        if (!(actorFlags & ACTOR_FLAG_DEAD)) {
            model_render_flags |= 0x400;
        }
        pop_matrix();
    }
}

void TObjEnemyCustom::run_demo_task() {}

void TObjEnemyCustom::render_anim_model_at_pos() {
    push_matrix_from(identity_matrix);
    post_translate_matrix(&position.x);
    rotate_matrix_y(0, rotation.y);
    calc_joint_matrices(frame);
    pop_matrix();
}

void TObjEnemyCustom::get_anim_node_position(s32 node, Vec *out) {
    Vec origin = { 0.0f, 0.0f, 0.0f };
    push_matrix_from(&anim_model_matrix_array[node]);
    matrix_mult_vec(0, &origin, out);
    pop_matrix();
}

s32 collect_visible_nodes(NJS_OBJECT *root, NJS_OBJECT **out) {
    NJS_OBJECT *sibling;
    if (root == NULL) {
        return 0;
    }
    if (out == NULL) {
        return 0;
    }
    sibling = root->sibling;
    root->sibling = NULL;
    visible_node_cursor = out;
    visible_node_count = 0;
    collect_visible_subtree(root);
    root->sibling = sibling;
    *visible_node_cursor = NULL;
    return visible_node_count;
}

static void collect_visible_subtree(NJS_OBJECT *node) {
    do {
        if (!(node->evalflags & NJD_EVAL_HIDE) && node->model != NULL) {
            *visible_node_cursor++ = node;
            visible_node_count++;
        }
        if (node->child != NULL) {
            collect_visible_subtree(node->child);
        }
        node = node->sibling;
    } while (node != NULL);
}

void hide_model_nodes(NJS_OBJECT **nodes) {
    while (*nodes != NULL) {
        NJS_OBJECT *node = *nodes++;
        node->evalflags |= NJD_EVAL_HIDE;
    }
}

void show_model_nodes(NJS_OBJECT **nodes) {
    while (*nodes != NULL) {
        NJS_OBJECT *node = *nodes++;
        node->evalflags &= ~NJD_EVAL_HIDE;
    }
}

s32 TObjEnemyCustom::turn_toward_point(Vec *point, s32 max_step, s32 angle_offset) {
    Vec delta = *point;
    subtract_vector(&delta, &position);
    angle_offset += (s32)(RADIANS_TO_ANGLE * atan2_float(delta.x, delta.z));
    rotation.y = approach_angle_limited(rotation.y, angle_offset, max_step);
    return angle_difference_abs(rotation.y, angle_offset);
}

void TObjEneBalClawBody::return_home_or_idle() {
    if (xz_distance_squared(&position, &home_position) > 100.0f) {
        this->update_if_active(BALCLAW_MODE_RETURN_HOME);
        return;
    }
    run_idle_action();
}

void TObjEnemyCustom::move_along_ground_avoiding_walls(Vec dest, f32 speed, f32 probe) {
    Vec probe_end;
    CsnHit *hit;
    s32 angle;
    s32 i;
    calc_velocity_toward_destination(this, *&position, dest, speed);
    VecCopy(&prev_position, &position);
    VecCopy(&probe_end, &body_center);
    Vec step = velocity;
    Vec up;
    Vec cross;
    Vec dir;
    Vec next;
    vec_set_length(&step, speed + probe);
    vec3_add_to(&probe_end, &step);
    hit = csnVector(&body_center, &probe_end, -1);
    if (hit != NULL) {
        angle = (s32)(RADIANS_TO_ANGLE * acosf(vec3_dot(&velocity, &hit->contact->normal)));
        up.x = up.z = 0.0f;
        up.y = 1.0f;
        vec3_cross(&velocity, &hit->contact->normal, &cross);
        if (0.0f > vec3_dot(&up, &cross)) {
            angle = ANGLE_DEGREES(360) - angle;
        }
        push_matrix_from(identity_matrix);
        rotate_matrix_y(0, angle);
        rotate_vector_by_matrix(0, &velocity, &velocity);
        pop_matrices(1);
    }
    if ((1.0f / 32768.0f) * (f32)rand() < 0.5f) {
        angle = -1;
    } else {
        angle = 1;
    }
    for (i = 0; i < 15; i++) {
        if (i == 0) {
            VecCopy(&dir, &velocity);
        } else {
            push_matrix_from(identity_matrix);
            rotate_matrix_y(0, angle * (i * 0x1000));
            rotate_vector_by_matrix(0, &velocity, &dir);
            pop_matrices(1);
        }
        VecCopy(&next, &position);
        vec3_add_to(&next, &dir);
        if (project_actor_to_ground(this, &next, 0) == 1) {
            VecCopy(&position, &next);
            VecCopy(&velocity, &position);
            subtract_vector(&velocity, &prev_position);
            return;
        }
    }
}

BOOL TObjEnemyCustom::find_target_in_range(f32 radius) {
    if (test_actor_flags(ACTOR_STATUS_CONFUSE)) {
        return select_nearest_target(radius);
    }
    targetId = find_nearest_visible_player(this, NULL, radius);
    target = get_player_by_client_id(targetId);
    return has_target();
}

BOOL TObjEnemyCustom::select_nearest_target(f32 radius) {
    u16 player;
    u16 enemy;
    f32 player_distance;
    player = find_nearest_visible_player(this, NULL, radius);
    enemy = find_nearest_enemy(NULL, radius);
    if (player == NO_ENTITY_ID) {
        targetId = NO_ENTITY_ID;
    } else if (enemy == NO_ENTITY_ID) {
        targetId = player;
    } else {
        player_distance = xz_distance_squared(&position, (Vec *)&find_entity_by_id(player)->position);
        targetId = player_distance < xz_distance_squared(&position, (Vec *)&find_entity_by_id(enemy)->position) ? player
                                                                                                                : enemy;
    }
    target = static_cast<TObjChara *>(find_active_entity_by_id(targetId));
    if (target != NULL) {
        return TRUE;
    }
    return FALSE;
}

u16 TObjEnemyCustom::find_nearest_enemy(Vec *out, f32 radius) {
    Vec offset;
    u16 best;
    s32 i;
    TObjChara *entity;
    f32 best_distance;
    f32 distance;
    u16 id;
    best_distance = radius * radius;
    best = NO_ENTITY_ID;
    for (i = registered_player_count; i < registered_player_count + registered_enemy_count; i++) {
        entity = (TObjChara *)TObjPlayer::get_player_data(i);
        if (entity == NULL) {
            break;
        }
        id = entity->get_entity_id();
        if (id == entity_id) {
            continue;
        }
        if (id < FIRST_ENEMY_ID || id >= FIRST_OBJECT_ID) {
            continue;
        }
        if (entity->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN)) {
            continue;
        }
        distance = calc_xz_distance_sq(this, entity, &offset);
        if (distance < best_distance) {
            best = entity->get_entity_id();
            best_distance = distance;
            if (out != NULL) {
                VecCopy(out, &offset);
            }
        }
    }
    return best;
}

void TObjEneDubchik::target_nearest_player(f32 radius) {
    s32 count;
    u16 best;
    s32 i;
    f32 best_distance;
    f32 distance;
    TObjEnemyCustom *entity;
    best_distance = radius * radius;
    best = NO_ENTITY_ID;
    if (test_actor_flags(ACTOR_STATUS_CONFUSE)) {
        count = registered_player_count + registered_enemy_count;
    } else {
        count = registered_player_count;
    }
    for (i = 0; i < count; i++) {
        entity = (TObjEnemyCustom *)TObjPlayer::get_player_data(i);
        if (entity != this && entity != NULL && target != entity) {
            distance = xz_distance_squared(&entity->body_center, &body_center);
            if (distance < best_distance) {
                best_distance = distance;
                best = i;
            }
        }
    }
    targetId = best;
    target = static_cast<TObjChara *>(find_active_entity_by_id(targetId));
}

u16 TObjEnemyCustom::pick_random_nearby_player(f32 radius) {
    u16 candidates[32];
    s32 found;
    s32 count;
    s32 i;
    f32 radius_sq;
    TObjEnemyCustom *entity;
    radius_sq = radius * radius;
    found = 0;
    if (test_actor_flags(ACTOR_STATUS_CONFUSE)) {
        count = registered_player_count + registered_enemy_count;
    } else {
        count = registered_player_count;
    }
    for (i = 0; i < count; i++) {
        entity = (TObjEnemyCustom *)TObjPlayer::get_player_data(i);
        if (entity == this) {
            continue;
        }
        if (entity == NULL) {
            break;
        }
        if (xz_distance_squared(&entity->body_center, &body_center) < radius_sq) {
            candidates[found++] = i;
            if (found >= ARRAY_COUNT(candidates)) {
                break;
            }
        }
    }
    if (found == 0) {
        return NO_ENTITY_ID;
    }
    return candidates[(s32)((f32)found * random_ratio())];
}

void TObjEnemyCustom::apply_enemy_state(EnemyStateRecord *state) {
    s16 saved_mode = mode;
    TObjEnemy::apply_enemy_state(state);
    mode = saved_mode;
}

s32 is_local_client_floor_leader(void) {
    TObjPlayer *player;
    s32 id;
    s32 i;
    if (get_main_phase() == MAIN_PHASE_ONLINE) {
        player = get_player_by_client_id(designated_client_id);
        if (player != NULL) {
            if (player->get_floor() == get_current_floor()) {
                return local_client_id == designated_client_id;
            }
        }
        for (i = 0; i < 4; i++) {
            id = (designated_client_id + i + 1) % 4;
            player = get_player_by_client_id(id);
            if (player != NULL) {
                if (player->get_floor() == get_current_floor()) {
                    break;
                }
            }
        }
        return local_client_id == id;
    }
    return 1;
}

void TObjEnemyCustom::pick_open_direction(f32 *dir, f32 reach, f32 radius) {
    Vec eye;
    f32 heading;
    f32 best;
    s32 angle;
    s32 best_angle;
    s32 i;
    CsnHit *hit;
    f32 clearance;
    heading = atan2_float(dir[0], dir[2]);
    best = 10.0f;
    angle = (s32)(RADIANS_TO_ANGLE * heading);
    best_angle = angle;
    VecCopy(&eye, &position);
    eye.y += 5.0f;
    push_matrix_from(identity_matrix);
    {
        Vec probe = { reach + radius, 0.0f, 0.0f };
        rotate_matrix_y(0, angle);
        for (i = 0; i < 3; i++) {
            matrix_mult_vec(0, &probe, &move_destination);
            vec3_add_to(&move_destination, &eye);
            hit = csnVector(&eye, &move_destination, -1);
            if (hit == NULL) {
                pop_matrix();
                return;
            }
            clearance = vec_xz_distance(&position, &hit->contact->point) - radius;
            if (best < clearance) {
                best = clearance;
                best_angle = angle;
            }
            rotate_matrix_y(0, ANGLE_DEGREES(120));
            angle += ANGLE_DEGREES(120);
        }
    }
    pop_matrix();
    push_matrix_from(identity_matrix);
    {
        Vec offset = { best, 0.0f, 0.0f };
        rotate_matrix_y(0, best_angle);
        matrix_mult_vec(0, &offset, &move_destination);
    }
    vec3_add_to(&move_destination, &eye);
    pop_matrix();
}

void TObjEnemyCustom::release_destroyed_target() {
    if (target != NULL && (((TObjBase *)target)->actorFlags & ACTOR_FLAG_DEAD)) {
        target = NULL;
        targetId = NO_ENTITY_ID;
    }
}
