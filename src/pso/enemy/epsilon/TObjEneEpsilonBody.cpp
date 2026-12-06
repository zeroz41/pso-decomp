#include "pso/system/BmlAccessors.h"
#include "pso/object/base/EntityId.h"
#include "pso/enemy/EnemyStateEvent.h"
#include "pso/enemy/EnemyRtIndex.h"
#include "pso/object/base/AttackKind.h"
#include "pso/object/base/ActorStatusFlags.h"
#include "pso/weapon/WeaponSpecialKind.h"
#define TOBJECT_OUT_OF_LINE_HELPERS
#include "pso/effect/TBreakUpMdl.h"
#include "pso/technique/TFireExplosion.h"
#include <ginja/ChunkModelNodeCallback.h>
#include "AngleUnits.h"
#include "ArrayCount.h"

struct NJS_OBJECT;
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/system/GameModeQueries.h"
#include <ginja/ChunkModelDraw.h>
#include "pso/object/base/ActorCollision.h"
#include "pso/enemy/epsilon/TObjEneEpsilonGuard.h"
#include "pso/enemy/epsilon/TObjEneEpsilon.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TMainTask.h"
#include "pso/enemy/epsilon/TObjEneEpsilonBody.h"
#include "pso/render/render_util.h"
#include "pso/render/ScreenSpriteDraw.h"
#include "pso/system/BmlResource.h"
#include <ginja/MatrixReflect.h>
#include "pso/system/SoundEffect.h"
#include "pso/player/PlayerCommands.h"
#include <ginja/AngleLookup.h>
#include <ginja/MatrixStack.h>
#include "pso/map/CsnQuery.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/volopt/TBoss3VoloptP01.h"
#include "pso/enemy/EnemyTargetCandidate.h"
#include <ginja/TextureState.h>
#include "pso/boss/volopt/TBoss3VoloptSweepLine.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixTransforms.h>
#include "pso/render/model_render_state.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include <ginja/DebugFont.h>
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "pso/object/base/TObjBase.h"
#include "pso/player/PlayerSlots.h"

#pragma inline_depth(1)
// Joint index per guard slot and the joint-local point the guard angle is measured from (update_guard_anchor).
// 20 rows of per-guard attack flags (update_attack_pattern).
// Guard slot visiting order {2, 0, 1, 3} (select_slot_target).
// Per-colour attack kind of the guards: fire, ice, thunder, dark (get_table_value_by_index).
// Per-colour weapon special kind the body is immune to (get_immune_special_kind).

player_stats *epsilon_body_boss_stat_handle;
AttackParams *epsilon_body_shared_handler_b;
ActorParamBlock *epsilon_body_registered_object_handle;
EpsilonBodySharedParams *epsilon_body_shared_params;
s32 epsilon_guard_camera_sample_phase;
s32 *epsilon_guard_angle_sample_write_ptr;
Vec *epsilon_guard_camera_sample_read_ptr;
Vec *epsilon_guard_camera_sample_end_ptr;

Vec epsilon_body_node_origin;
Vec epsilon_body_debug_line_points[2];

// The body's action table, movement parameters and collision bodies.
TObjMotionAction epsilon_body_action_table[2] = {
    { MOTION_MODE_LOOP, 0, 0, 0.3f, 0 },
    { MOTION_MODE_LOOP, 1, 1, 0.6f, 0 },
};
EnemyMoveParams epsilon_body_movement_params = {
    150.0f,
    0.5555555f,
    0x400,
    { 0x1E0000, 0, 1, 0 },
};
// clang-format off
CollisionBody epsilon_body_collision_bodies[2] = {
    { { 0.0f, 12.0f, 0.0f }, 12.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 12.0f, 0.0f }, 20.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on
NJS_COLOR epsilon_body_debug_line_colors[2] = { { 0x80FF4040 }, { 0x80FF4040 } };
NJS_POINT3COL epsilon_guard_debug_line_list = { epsilon_body_debug_line_points,
                                                &epsilon_body_debug_line_colors[0].color, NULL, 4 };

const BreakUpParamRow epsilon_guard_destroy_breakup_params = { 20, 0.05f, 1.2f, 0.9f, 0.12f, 0.55f, 0.5f };
// Body colour per color_index, copied into the guard parts.
const NJS_ARGB epsilon_body_colors[4] = {
    { 255.0f, 255.0f, 0.0f, 0.0f },
    { 255.0f, 0.0f, 0.0f, 255.0f },
    { 255.0f, 255.0f, 255.0f, 0.0f },
    { 255.0f, 255.0f, 0.0f, 255.0f },
};
const char *epsilon_body_class_name = "TObjEneEpsilonBody";

// Writes the body's colour into the material colour bytes of the nine guard parts.
void TObjEneEpsilonBody::set_guard_part_colors(NJS_ARGB *color) {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(epsilon_guard_part_color_table); i++) {
        epsilon_guard_part_color_table[i][7] = color->r;
        epsilon_guard_part_color_table[i][4] = color->g;
        epsilon_guard_part_color_table[i][5] = color->b;
    }
}

TObjEneEpsilonBody::TObjEneEpsilonBody(TObject *parent, EnemyPlacement *set_data) : TObjEneEpsilon(parent) {
    s32 i;
    m_name = epsilon_body_class_name;
    invoke_initialization_hook(set_data);
    init_params();
    set_param(RT_INDEX_EPSILON);
    init_position_vectors();
    init_model(epsilon_body_collision_bodies, 2);
    flags = 0;
    flags |= 2;
    set_guard_state();
    texlist = get_bml_texlist(epsilon_bml_resource, 0);
    set_action_table(epsilon_body_action_table);
    set_motion_list(epsilon_bml_resource->motions);
    set_animation(requested_action);
    set_requested_action(requested_action);
    reset_hp(epsilon_body_boss_stat_handle, epsilon_body_shared_handler_b, epsilon_body_registered_object_handle);
    add_machine_attribute();
    movementParameters = &epsilon_body_movement_params;
    wall_reach = 10.0f;
    enemy_init_acquire_period(30);
    enemy_init_validate_period(30);
    color_index = (s32)((f32)ARRAY_COUNT(epsilon_body_colors) * random_ratio()) % ARRAY_COUNT(epsilon_body_colors);
    copy_argb(&color, (NJS_ARGB *)&epsilon_body_colors[color_index]);
    fire_phase_timer = fire_phase_frames;
    guard_phase_timer = guard_phase_frames;
    attack_pattern_timer = epsilon_body_shared_params->attack_pattern_frames;
    action_step = 0;
    action_timer = 0;
    fire_timer = 0;
    target_player = 0;
    target_slot = 0;
    effect_scale = 0.0f;
    fire_position.x = 0.0f;
    fire_position.y = 0.0f;
    fire_position.z = 0.0f;
    target_position.x = 0.0f;
    target_position.y = 0.0f;
    target_position.z = 0.0f;
    for (i = 0; i < ARRAY_COUNT(guard_ids); i++) {
        TObjEneEpsilonGuard *guard =
            TObjEneEpsilonGuard::create(this, (u16)(entity_id + 1 + i), set_index + 1 + i, &position, rotation.y);
        if (guard != NULL) {
            guard_ids[i] = guard->get_entity_id();
        }
        VecCopy(&guard_position[i], &position);
        guard_rotation_y[i] = rotation.y;
    }
    mode = EPSILON_BODY_STATE_WAIT;
    dispatch_action(mode, ENEMY_STATE_ENTER);
    for (s32 j = 0; j < ARRAY_COUNT(fades); j++) {
        fades[j].activate_and_dispatch();
    }
    warp_emitter = NULL;
    emitter = NULL;
    add_immunity_flags(ACTOR_STATUS_AILMENT_MASK);
}

TObjEneEpsilonBody::~TObjEneEpsilonBody() {
    s32 i;
    free_collision_body_parts(this);
    if (warp_emitter != NULL) {
        warp_emitter->queue_destruction();
        warp_emitter = NULL;
    }
    if (emitter != NULL) {
        emitter->queue_destruction();
        emitter = NULL;
    }
    for (i = 0; i < ARRAY_COUNT(guard_ids); i++) {
        if (guard_ids[i] != 0) {
            TObjCollidable *guard = (TObjCollidable *)find_entity_by_id(guard_ids[i]);
            if (guard != NULL) {
                guard->queue_destruction();
            }
        }
    }
}

void *create_TObjEneEpsilonBody(EnemyPlacement *set_data) {
    return new TObjEneEpsilonBody(tl_04, set_data);
}

void TObjEneEpsilonBody::run_task() {
    if (check_demo_mode()) {
        run_demo_task();
        return;
    }
    if (update_status_effects() != 4) {
        update_guard_flag();
        update_action_state();
    } else if (mode == EPSILON_BODY_STATE_FADE_IN) {
        transition_enemy_state(EPSILON_BODY_STATE_WAIT);
    }
    if (mode != EPSILON_BODY_STATE_DESTROY) {
        play_persistent_sound(0x4003AD43, this, &position, 0, 0);
    }
    update_body_colliders();
    update_position();
    submit_default_cursor_candidate();
    render_minimap_dot();
}

void TObjEneEpsilonBody::dispatch_action(u32 state, s32 reason) {
    switch (state) {
    case EPSILON_BODY_STATE_WAIT:
        handle_wait_state(reason);
        return;
    case EPSILON_BODY_STATE_FADE_IN:
        handle_fade_in_state(reason);
        return;
    case EPSILON_BODY_STATE_FIRE:
        handle_fire_state(reason);
        return;
    case EPSILON_BODY_STATE_GUARD_ACTION:
        handle_guard_action_state(reason);
        return;
    case EPSILON_BODY_STATE_REST:
        action(reason);
        return;
    case EPSILON_BODY_STATE_PRE_WARP:
        handle_pre_warp_state(reason);
        return;
    case EPSILON_BODY_STATE_WARP:
        handle_warp_state(reason);
        return;
    case EPSILON_BODY_STATE_RETURN_HOME:
        handle_return_home_state(reason);
        return;
    case EPSILON_BODY_STATE_FADE:
        update_fade(reason);
        return;
    case EPSILON_BODY_STATE_DESTROY:
        action_destroy(reason);
    default:
        return;
    }
}

void TObjEneEpsilonBody::refresh_target() {}

void TObjEneEpsilonBody::run_death_reaction() {
    if (this->mode != EPSILON_BODY_STATE_DESTROY) {
        transition_enemy_state(EPSILON_BODY_STATE_DESTROY);
    }
}

void TObjEneEpsilonBody::run_hit_reaction() {
    if ((s16)this->mode != EPSILON_BODY_STATE_FADE) {
        if (!(flags & 2) && !(flags & 0x40)) {
            transition_enemy_state(EPSILON_BODY_STATE_FADE);
        }
    }
}

void TObjEneEpsilonBody::run_miss_reaction() {}

void TObjEneEpsilonBody::update_position() {
    body_center.x = position.x;
    body_center.y = 24.0f + position.y;
    body_center.z = position.z;
    VecCopy(&center, &body_center);
}

void TObjEneEpsilonBody::update_body_colliders() {}

void TObjEneEpsilonBody::check_collisions() {
    TObjEneDD::check_collisions();
    update_position();
}

#pragma push
#pragma opt_common_subs off

void TObjEneEpsilonBody::init_params() {
    move_speed = 0.5f + parameters[0];
    if (move_speed < 0.0f) {
        move_speed = 0.0f;
    }
    turn_step = 512.0f + parameters[1];
    if (move_speed <= 0.0f) {
        move_speed = 0.0f;
    }
    fire_phase_frames = 20.0f + parameters[2];
    if (fire_phase_frames < 5) {
        fire_phase_frames = 5;
    }
    fire_phase_frames *= 30.0f;
    guard_phase_frames = 20.0f + parameters[3];
    if (guard_phase_frames < 5) {
        guard_phase_frames = 5;
    }
    guard_phase_frames *= 30.0f;
}

#pragma pop

void TObjEneEpsilonBody::update_guard_flag() {
    if (update_linked_position(400.0f) == 1) {
        this->flags = (s32)(this->flags & 0xFFFFFF7F);
        return;
    }
    this->flags = (s32)(this->flags | 0x80);
}

void TObjEneEpsilonBody::run_demo_task() {}

void TObjEneEpsilonBody::handle_wait_state(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        set_next_mode(EPSILON_BODY_STATE_WAIT);
        set_intangible();
        flags |= 0x43;
        flags &= ~0x200;
        set_guard_state();
        VecCopy(&position, &home_position);
        VecCopy(&prev_position, &home_position);
        VecCopy(&body_center, &home_position);
        fire_phase_timer = fire_phase_frames;
        guard_phase_timer = guard_phase_frames;
        return;
    case ENEMY_STATE_DECIDE:
        if (!(flags & 0x80)) {
            transition_enemy_state(EPSILON_BODY_STATE_FADE_IN);
        }
    case ENEMY_STATE_LEAVE:
    case ENEMY_STATE_UPDATE:
        return;
    }
}

void TObjEneEpsilonBody::handle_fade_in_state(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        set_next_mode(EPSILON_BODY_STATE_WAIT);
        clear_intangible();
        flags |= 0x42;
        flags &= ~0x201;
        set_guard_state();
        fade.start_fade_in();
        break;
    case ENEMY_STATE_DECIDE:
        if (fade.advance_toward_max() != 0) {
            transition_enemy_state(EPSILON_BODY_STATE_FIRE);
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

void TObjEneEpsilonBody::handle_fire_state(s32 reason) {
    Vec *d;
    Vec *tgt;
    d = &fire_position;
    tgt = &target_position;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        set_next_mode(EPSILON_BODY_STATE_FIRE);
        clear_intangible();
        flags |= 0x42;
        flags &= ~0x309;
        set_guard_state();
        action_step = EPSILON_BODY_FIRE_STEP_FIRE;
        action_timer = EPSILON_BODY_FIRE_SHOT_STEP_PICK_TARGET;
        fire_timer = 0;
        target_player = NO_ENTITY_ID;
        target_slot = 0;
        break;
    case ENEMY_STATE_DECIDE:
        if (flags & 0x80) {
            transition_enemy_state(EPSILON_BODY_STATE_RETURN_HOME);
        } else if (action_step == EPSILON_BODY_FIRE_STEP_DONE) {
            fire_phase_timer = fire_phase_frames;
            transition_enemy_state(EPSILON_BODY_STATE_GUARD_ACTION);
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        tick_timer_set_flag();
        if (!(flags & 0x80)) {
            enemy_copy_target_destination();
            update_velocity();
            effect_scale = __fmadds(destination_direction.x, sin_table_lookup(rotation.y),
                                    destination_direction.z * cos_table_lookup(rotation.y));
            if (effect_scale < cos_table_lookup(0x1000)) {
                turn_toward_target_direction(turn_step);
                update_ground_contact();
            } else {
                enemy_turn_and_move_on_ground(turn_step, move_speed);
            }
            if (target_player != NO_ENTITY_ID) {
                TObjPlayer *player = TObjPlayer::get_player_data(target_player);
                if (TObjCollidable::is_valid_and_active(player)) {
                    if (check_path_obstructed(this, &player->body_center) == 1) {
                        action_timer = EPSILON_BODY_FIRE_SHOT_STEP_PICK_TARGET;
                        target_player = NO_ENTITY_ID;
                    } else {
                        VecCopy(tgt, &player->position);
                    }
                } else {
                    action_timer = EPSILON_BODY_FIRE_SHOT_STEP_PICK_TARGET;
                    target_player = NO_ENTITY_ID;
                }
            } else {
                action_timer = EPSILON_BODY_FIRE_SHOT_STEP_PICK_TARGET;
            }
        } else {
            action_timer = EPSILON_BODY_FIRE_SHOT_STEP_PICK_TARGET;
        }
        switch (action_timer) {
        case EPSILON_BODY_FIRE_SHOT_STEP_PICK_TARGET:
            flags &= ~0x100;
            if (flags & 8) {
                action_step = EPSILON_BODY_FIRE_STEP_DONE;
            } else {
                target_slot++;
                target_player = select_slot_target(target_slot);
                if (target_player != NO_ENTITY_ID) {
                    if (TObjCollidable::is_valid_and_active(TObjPlayer::get_player_data(target_player))) {
                        VecCopy(d, &position);
                        d->y += 10.0f;
                        if (project_actor_to_ground(this, d, 0) != 0) {
                            action_timer = EPSILON_BODY_FIRE_SHOT_STEP_TRAVEL;
                            fire_timer = epsilon_body_shared_params->fire_travel_frames;
                        }
                    }
                }
            }
            break;
        case EPSILON_BODY_FIRE_SHOT_STEP_TRAVEL: {
            Vec b;
            Vec a;
            f32 s;
            flags |= 0x100;
            VecCopy(&a, tgt);
            VecCopy(&b, d);
            subtract_vector(&a, d);
            normalize_vector_xz(&a);
            s = epsilon_body_shared_params->fire_step;
            b.x = __fmadds(a.x, s, b.x);
            b.y += 10.0f;
            b.z = __fmadds(a.z, s, b.z);
            if (project_actor_to_ground(this, &b, 0) != 0 && csnVector(d, &b, 0x88E0) == 0) {
                VecCopy(d, &b);
            }
            fire_timer--;
            if (fire_timer <= 0) {
                action_timer = EPSILON_BODY_FIRE_SHOT_STEP_FUSE;
                fire_timer = epsilon_body_shared_params->fire_fuse_frames;
            }
            play_persistent_sound(0x4003BC47, this, &position, 0, 0);
            break;
        }
        case EPSILON_BODY_FIRE_SHOT_STEP_FUSE:
            flags |= 0x100;
            fire_timer--;
            if (fire_timer <= 0) {
                TObjPlayer *player;
                s32 i;
                new TFireExplosion(40.0f, d, 0, (TObject *)tl_07);
                play_sound_effect(0x4003A348, &position, 0, 0);
                for (i = 0; i < 4; i++) {
                    player = get_player_by_client_id(i);
                    if (player != 0 && horizontal_distance_squared(&player->position, d) <= 1600.0f) {
                        DirectAttackPayload t;
                        t.kind = ATTACK_KIND_FIRE;
                        t.power = epsilon_body_shared_params->fire_power;
                        if (player->receive_direct_attack(this, t, 0, -1, -1) > 0.0f) {
                            player->set_actor_flags(ACTOR_FLAG_HIT | ACTOR_FLAG_HEAVY_DAMAGE);
                        }
                        play_sound_effect(0x4002A828, &player->position, 0, 0);
                    }
                }
                fire_timer = 30;
                action_timer = EPSILON_BODY_FIRE_SHOT_STEP_COOL_DOWN;
            }
            break;
        case EPSILON_BODY_FIRE_SHOT_STEP_COOL_DOWN:
            flags &= ~0x100;
            fire_timer--;
            if (fire_timer <= 0) {
                action_timer = EPSILON_BODY_FIRE_SHOT_STEP_PICK_TARGET;
                target_player = NO_ENTITY_ID;
            }
            break;
        default:
            flags &= ~0x100;
            action_timer = EPSILON_BODY_FIRE_SHOT_STEP_PICK_TARGET;
            target_player = NO_ENTITY_ID;
            break;
        }
        check_collisions();
        break;
    }
}

void TObjEneEpsilonBody::handle_guard_action_state(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        set_next_mode(EPSILON_BODY_STATE_GUARD_ACTION);
        clear_intangible();
        flags |= 0x42;
        flags &= ~0x201;
        set_guard_state();
        action_step = EPSILON_BODY_GUARD_ACTION_STEP_ASSIGN_TARGETS;
        action_timer = 15;
        play_sound_effect(0x4003A64B, &position, 0, 0);
        break;
    case ENEMY_STATE_DECIDE:
        if (action_step == EPSILON_BODY_GUARD_ACTION_STEP_DONE) {
            set_guards_flag_2();
            flags &= ~0x10;
            transition_enemy_state(EPSILON_BODY_STATE_REST);
        } else if (action_step == EPSILON_BODY_GUARD_ACTION_STEP_NO_TARGETS) {
            transition_enemy_state(EPSILON_BODY_STATE_FIRE);
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        switch (action_step) {
        case EPSILON_BODY_GUARD_ACTION_STEP_ASSIGN_TARGETS:
            action_timer--;
            if (assign_guard_targets() == 1) {
                flags &= ~2;
                set_guard_state();
                action_step = EPSILON_BODY_GUARD_ACTION_STEP_WAIT_GUARDS;
                action_timer = 60;
            } else if (action_timer <= 0) {
                action_step = EPSILON_BODY_GUARD_ACTION_STEP_NO_TARGETS;
            }
            break;
        case EPSILON_BODY_GUARD_ACTION_STEP_WAIT_GUARDS:
            action_timer--;
            if (action_timer == 15) {
                play_sound_effect(0x4003A345, &position, 0, 0);
            }
            if (all_guards_active() || action_timer <= 0) {
                action_step = EPSILON_BODY_GUARD_ACTION_STEP_DONE;
            }
            break;
        }
        check_collisions();
        break;
    case ENEMY_STATE_LEAVE:
        return;
    }
}

void TObjEneEpsilonBody::action(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        set_next_mode(EPSILON_BODY_STATE_REST);
        clear_intangible();
        flags |= 0x400;
        flags &= ~0x247;
        set_guard_state();
        action_step = EPSILON_BODY_REST_STEP_WAIT;
        return;
    case ENEMY_STATE_DECIDE:
        if (action_step == EPSILON_BODY_REST_STEP_DONE) {
            transition_enemy_state(EPSILON_BODY_STATE_PRE_WARP);
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        tick_stun_timer();
        switch (action_step) {
        case EPSILON_BODY_REST_STEP_WAIT:
            if (((flags & 4) || (flags & 0x80)) && all_guards_ready()) {
                action_step = EPSILON_BODY_REST_STEP_DONE;
                guard_phase_timer = guard_phase_frames;
            } else {
                update_flag_20();
                update_attack_pattern();
                if (flags & 0x10) {
                    action_step = EPSILON_BODY_REST_STEP_PAUSE;
                    action_timer = epsilon_body_shared_params->rest_frames;
                }
            }
            break;
        case EPSILON_BODY_REST_STEP_PAUSE:
            action_timer--;
            if (action_timer <= 0) {
                flags &= ~0x10;
                action_step = EPSILON_BODY_REST_STEP_WAIT;
            }
            break;
        }
        check_collisions();
        break;
    }
}

void TObjEneEpsilonBody::handle_pre_warp_state(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        set_next_mode(EPSILON_BODY_STATE_REST);
        clear_intangible();
        flags &= ~0x253;
        set_guard_state();
        action_step = EPSILON_BODY_PRE_WARP_STEP_CALL_GUARDS;
        action_timer = 15;
        emitter = create_particle_emitter(&position, 549);
        if (emitter != 0) {
            emitter->enable();
        }
        play_sound_effect(0x4003A64B, &position, 0, 0);
        break;
    case ENEMY_STATE_DECIDE:
        if (action_step == EPSILON_BODY_PRE_WARP_STEP_DONE) {
            transition_enemy_state(EPSILON_BODY_STATE_WARP);
        } else if (action_step == EPSILON_BODY_PRE_WARP_STEP_CANCEL) {
            transition_enemy_state(EPSILON_BODY_STATE_REST);
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        switch (action_step) {
        case EPSILON_BODY_PRE_WARP_STEP_CALL_GUARDS:
            action_timer--;
            if (notify_guards_if_ready() == 1) {
                set_next_mode(EPSILON_BODY_STATE_PRE_WARP);
                flags |= 0x40;
                action_step = EPSILON_BODY_PRE_WARP_STEP_WAIT_GUARDS;
                action_timer = 60;
            } else if (action_timer <= 0) {
                action_step = EPSILON_BODY_PRE_WARP_STEP_CANCEL;
            }
            if (emitter != 0) {
                emitter->enable();
            }
            break;
        case EPSILON_BODY_PRE_WARP_STEP_WAIT_GUARDS:
            action_timer--;
            if (all_guards_ready() || action_timer <= 0) {
                action_step = EPSILON_BODY_PRE_WARP_STEP_DELAY;
                action_timer = 8;
            }
            if (emitter != 0) {
                emitter->enable();
            }
            break;
        case EPSILON_BODY_PRE_WARP_STEP_DELAY:
            action_timer--;
            if (action_timer <= 0) {
                flags |= 2;
                set_guard_state();
                action_step = EPSILON_BODY_PRE_WARP_STEP_CLOSE;
                action_timer = 8;
                play_sound_effect(0x4003A344, &position, 0, 0);
            }
            if (emitter != 0) {
                emitter->set_position(&position);
            }
            break;
        case EPSILON_BODY_PRE_WARP_STEP_CLOSE:
            action_timer--;
            if (action_timer <= 0) {
                action_step = EPSILON_BODY_PRE_WARP_STEP_DONE;
            }
            if (emitter != 0) {
                emitter->set_position(&position);
            }
            break;
        }
        check_collisions();
        break;
    case ENEMY_STATE_LEAVE:
        if (emitter != 0) {
            emitter->queue_destruction();
            emitter = 0;
        }
        break;
    }
}

void TObjEneEpsilonBody::handle_warp_state(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        set_next_mode(EPSILON_BODY_STATE_REST);
        clear_intangible();
        flags |= 0x242;
        flags &= ~1;
        set_guard_state();
        action_step = EPSILON_BODY_WARP_STEP_GROW;
        action_timer = 0;
        effect_scale = 0.0f;
        warp_emitter = create_particle_emitter(&body_center, 544);
        break;
    case ENEMY_STATE_DECIDE:
        if (action_step == EPSILON_BODY_WARP_STEP_DONE) {
            transition_enemy_state(EPSILON_BODY_STATE_FIRE);
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (warp_emitter != 0) {
            warp_emitter->set_position(&body_center);
        }
        switch (action_step) {
        case EPSILON_BODY_WARP_STEP_GROW:
            effect_scale += 0.033333335f;
            if (effect_scale >= 1.0f) {
                effect_scale = 1.0f;
                action_step = EPSILON_BODY_WARP_STEP_CHANGE_COLOR;
                action_timer = 30;
                copy_argb(&color, (NJS_ARGB *)&epsilon_body_colors[color_index]);
                color_index = (color_index + 1) % ARRAY_COUNT(epsilon_body_colors);
                color_step.r = (epsilon_body_colors[color_index].r - color.r) / 30.0f;
                color_step.g = (epsilon_body_colors[color_index].g - color.g) / 30.0f;
                color_step.b = (epsilon_body_colors[color_index].b - color.b) / 30.0f;
            }
            play_persistent_sound(0x4003A349, this, &position, 0, 0);
            break;
        case EPSILON_BODY_WARP_STEP_CHANGE_COLOR:
            action_timer--;
            color.r += color_step.r;
            color.g += color_step.g;
            color.b += color_step.b;
            if (action_timer <= 0) {
                copy_argb(&color, (NJS_ARGB *)&epsilon_body_colors[color_index]);
                effect_scale = 1.0f;
                action_step = EPSILON_BODY_WARP_STEP_SHRINK;
            }
            play_persistent_sound(0x4003A349, this, &position, 0, 0);
            break;
        case EPSILON_BODY_WARP_STEP_SHRINK:
            effect_scale = effect_scale - 0.033333335f;
            if (effect_scale <= 0.0f) {
                effect_scale = 0.0f;
                action_step = EPSILON_BODY_WARP_STEP_DONE;
                play_sound_effect(0x40039F4A, &position, 0, 0);
            } else {
                play_persistent_sound(0x4003A349, this, &position, 0, 0);
            }
            break;
        }
        check_collisions();
        break;
    case ENEMY_STATE_LEAVE:
        if (warp_emitter != 0) {
            warp_emitter->queue_destruction();
            warp_emitter = 0;
        }
        break;
    }
}

void TObjEneEpsilonBody::handle_return_home_state(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        set_next_mode(EPSILON_BODY_STATE_REST);
        clear_intangible();
        flags |= 0x42;
        flags &= ~0x201;
        set_guard_state();
        action_step = EPSILON_BODY_RETURN_HOME_STEP_WAIT;
        action_timer = 60;
        return;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_DECIDE:
        if (action_step == EPSILON_BODY_RETURN_HOME_STEP_DONE) {
            transition_enemy_state(EPSILON_BODY_STATE_WAIT);
            set_intangible();
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        switch (action_step) {
        case EPSILON_BODY_RETURN_HOME_STEP_WAIT:
            if (!(flags & 0x80)) {
                action_step = EPSILON_BODY_RETURN_HOME_STEP_STAY;
            } else {
                action_timer--;
                if (action_step <= 0) {
                    flags |= 0x40;
                    set_next_mode(EPSILON_BODY_STATE_REST);
                    action_step = EPSILON_BODY_RETURN_HOME_STEP_FADE_OUT;
                    fade.reset_color();
                }
            }
            break;
        case EPSILON_BODY_RETURN_HOME_STEP_FADE_OUT:
            if (fade.decay_value_toward_floor() != 0) {
                VecCopy(&position, &home_position);
                flags |= 1;
                action_step = EPSILON_BODY_RETURN_HOME_STEP_DONE;
            }
            break;
        }
        check_collisions();
        break;
    }
}

void TObjEneEpsilonBody::update_fade(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        set_next_mode(EPSILON_BODY_STATE_FIRE);
        clear_intangible();
        flags |= 0x10;
        flags &= ~0x243;
        set_guard_state();
        action_step = EPSILON_BODY_FADE_STEP_FLASH_UP;
        flash_level = -34U;
        return;
    case ENEMY_STATE_DECIDE:
        if (action_step == EPSILON_BODY_FADE_STEP_DONE) {
            transition_enemy_state(EPSILON_BODY_STATE_REST);
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        switch (action_step) {
        case EPSILON_BODY_FADE_STEP_FLASH_UP:
            flash_level += 34;
            if (flash_level > 0xFFU) {
                flash_level = 0xFFU;
                action_step = EPSILON_BODY_FADE_STEP_FLASH_DOWN;
            }
            break;
        case EPSILON_BODY_FADE_STEP_FLASH_DOWN:
            flash_level -= 34;
            if (flash_level <= 34U) {
                flash_level = 0U;
                action_step = EPSILON_BODY_FADE_STEP_DONE;
            }
            break;
        default:
            flash_level = 0U;
            action_step = EPSILON_BODY_FADE_STEP_DONE;
            break;
        }
        check_collisions();
        return;
    case ENEMY_STATE_LEAVE:
        clear_attack_receipts();
        break;
    }
}

void TObjEneEpsilonBody::action_destroy(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        set_next_mode(EPSILON_BODY_STATE_DESTROY);
        clear_intangible();
        flags |= 0x800;
        flags &= ~0x243;
        set_guard_state();
        refresh_and_send_entity_flags();
        action_step = EPSILON_BODY_DESTROY_STEP_DELAY;
        action_timer = 0;
        break;
    case ENEMY_STATE_DECIDE:
        if (action_step == EPSILON_BODY_DESTROY_STEP_BROKEN_UP && all_children_gone()) {
            queue_destruction();
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        if (action_step == EPSILON_BODY_DESTROY_STEP_DELAY) {
            advance_animation();
            action_timer++;
            if (action_timer >= 20) {
                set_intangible();
                create_breakup_mdl(epsilon_body_breakup_model, &epsilon_guard_destroy_breakup_params, texlist,
                                   &body_center, rotation.y);
                play_sound_effect(0x4003AD4C, &body_center, 0, 0);
                trigger_dell_biter_events(&body_center);
                flags |= 1;
                action_step = EPSILON_BODY_DESTROY_STEP_BROKEN_UP;
            }
        }
        break;
    }
}

#pragma push

void TObjEneEpsilonBody::render() {
    s32 detail;
    s32 i;
    if (check_demo_mode()) {
        this->render_demo();
        return;
    }
    if (!(this->actorFlags & ACTOR_FLAG_HIDDEN)) {
        if (is_split_screen()) {
            TCameraCtrl::get_camera_mode();
        }
        if (this->flags & 1) {
            detail = 0;
        } else if (is_online()) {
            detail = classify_actor_view_detail(650.0f, 650.0f, 30.0f);
        } else if (update_object_view_visibility(600.0f, 30.0f) != 0) {
            detail = 1;
        } else {
            detail = 0;
        }
        if (detail != 0) {
            TObjEneDD::draw_ground_shadow(0, 0);
            this->defer_render();
            draw_with_fade(detail);
            if ((s16)this->mode == EPSILON_BODY_STATE_WARP) {
                if (this->flags & 0x200) {
                    this->render_body_effect();
                }
            }
        } else {
            i = 0;
            do {
                update_guard_anchor(i);
                i += 1;
            } while (i < 4);
        }
        if ((s16)this->mode == EPSILON_BODY_STATE_FIRE) {
            if (this->flags & 0x100) {
                draw_debug_line();
            }
        }
    }
}

#pragma pop

#pragma pool_data off

void TObjEneEpsilonBody::update_guard_anchor(s32 i) {
    // Joint index per guard slot.
    EpsilonGuardSlotValues t = { { 28, 38, 48, 58 } };

    if (i < 0) {
        i = 0;
    } else if (i > ARRAY_COUNT(t.v) - 1) {
        i = ARRAY_COUNT(t.v) - 1;
    }
    push_matrix_from(identity_matrix);
    post_translate_matrix(&position.x);
    rotate_matrix_y(0, rotation.y);
    set_motion_packed_rotation();
    calc_joint_matrices(frame);
    clear_motion_packed_rotation();
    pop_matrix();
    push_matrix_from(anim_model_matrix_array[t.v[i]]);
    {
        Vec v = { 0.0f, 0.0f, 0.0f };
        matrix_mult_vec(0, &v, &guard_position[i]);
    }
    pop_matrix();
    guard_rotation_y[i] =
        (s32)(RADIANS_TO_ANGLE * atan2_float(guard_position[i].x - position.x, guard_position[i].z - position.z));
}

#pragma pool_data reset

void TObjEneEpsilonBody::draw_debug_line() {
    VecCopy(&epsilon_body_debug_line_points[0], &body_center);
    VecCopy(&epsilon_body_debug_line_points[1], &fire_position);
    set_additive_blend();
    draw_line_list(&epsilon_guard_debug_line_list, 1, 5);
    set_default_alpha_blend();
}

void TObjEneEpsilonBody::draw_with_fade(s32 detail) {
    s32 i;
    RenderFadeState *r;
    i = 0;
    if (is_split_screen()) {
        i = TCameraCtrl::get_camera_mode();
    }
    saved_model_render_flags = model_render_flags;
    saved_chunk_polygon_flags_and_mask = chunk_polygon_flags_and_mask;
    saved_chunk_polygon_flags_or_mask = chunk_polygon_flags_or_mask;
    set_guard_part_colors(&color);
    r = &fades[i];
    r->update();
    if (r->updateFromCamera(&body_center) != 0) {
        r->set_flags_and_apply_damage_color();
        if (!((s32)main_task.get_task_flags() & 0x200)) {
            model_render_flags = saved_model_render_flags;
            chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
            chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
            return;
        }
    } else if (fade.has_visible_opacity()) {
        if (fade.has_partial_opacity()) {
            fade.set_flags_and_apply_damage_color();
            if (!((s32)main_task.get_task_flags() & 0x200)) {
                model_render_flags = saved_model_render_flags;
                chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
                chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
                return;
            }
        } else if ((s32)main_task.get_task_flags() & 0x200) {
            model_render_flags = saved_model_render_flags;
            chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
            chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
            return;
        }
    } else {
        model_render_flags = saved_model_render_flags;
        chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
        chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
        return;
    }
    update_secondary_light();
    set_texture_list(texlist);
    push_matrix();
    post_translate_matrix(&position.x);
    translate_matrix(0, 0.0f, 24.0f, 0.0f);
    rotate_matrix_y(0, rotation.y);
    TObjEneDD::enable_model_depth_write();
    if (flags & 2) {
        set_chunk_model_node_callback(TObjEneEpsilonBody::record_camera_angle_samples);
    }
    toggle_particle_effect();
    epsilon_guard_camera_sample_read_ptr = guard_position;
    epsilon_guard_angle_sample_write_ptr = guard_rotation_y;
    epsilon_guard_camera_sample_end_ptr = &position;
    if (mode == EPSILON_BODY_STATE_FADE) {
        s32 c = (flash_level & 0xFF) << 16;
        epsilon_guard_camera_sample_phase = -1;
        draw_with_alt_model(c | 0xFF000000);
    } else {
        epsilon_guard_camera_sample_phase = 0;
        if (detail == 1) {
            draw();
        } else {
            draw_motion_model();
        }
    }
    end_effect_render();
    if (flags & 2) {
        set_chunk_model_node_callback(NULL);
    }
    pop_matrix();
    update_primary_light();
    if (r->updateFromCamera(&body_center) != 0) {
        r->clear_flag_and_notify();
    } else if (fade.has_visible_opacity() && fade.has_partial_opacity()) {
        fade.clear_flag_and_notify();
    }
    model_render_flags = saved_model_render_flags;
    chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
    chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
}

void TObjEneEpsilonBody::render_body_effect() {
    if ((s32)main_task.get_task_flags() & 0x200) {
        push_matrix();
        post_translate_matrix(&position.x);
        translate_matrix(0, 0.0f, 24.0f, 0.0f);
        rotate_matrix_y(0, rotation.y);
        scale_matrix(0, effect_scale, 1.0f, effect_scale);
        set_texture_list(texlist);
        toggle_particle_effect();
        draw_chunk_object(get_bml_model(epsilon_bml_resource, 4));
        end_effect_render();
        pop_matrix();
    }
}

void TObjEneEpsilonBody::record_camera_angle_samples(NJS_OBJECT *) {
    switch (epsilon_guard_camera_sample_phase) {
    case 28:
    case 38:
    case 48:
    case 58:
        forward_transform_to_view(&epsilon_body_node_origin, epsilon_guard_camera_sample_read_ptr);
        *epsilon_guard_angle_sample_write_ptr =
            (s32)(RADIANS_TO_ANGLE *
                  atan2_float(epsilon_guard_camera_sample_read_ptr->x - epsilon_guard_camera_sample_end_ptr->x,
                              epsilon_guard_camera_sample_read_ptr->z - epsilon_guard_camera_sample_end_ptr->z));
        epsilon_guard_camera_sample_read_ptr++;
        epsilon_guard_angle_sample_write_ptr++;
        break;
    }
    epsilon_guard_camera_sample_phase++;
}

void TObjEneEpsilonBody::render_demo() {}

void TObjEneEpsilonBody::set_guard_state() {
    if (flags & 2) {
        guarded = 1;
        model = get_bml_model(epsilon_bml_resource, 0);
        requested_action = 0;
        set_indexed_flags(1, COLLISION_BODY_ENABLED);
        clear_player_status_flag(0, COLLISION_BODY_ENABLED);
    } else {
        guarded = 0;
        model = get_bml_model(epsilon_bml_resource, 1);
        requested_action = 1;
        set_indexed_flags(0, COLLISION_BODY_ENABLED);
        clear_player_status_flag(1, COLLISION_BODY_ENABLED);
    }
    advance_animation();
}

void TObjEneEpsilonBody::tick_timer_set_flag() {
    fire_phase_timer--;
    if (fire_phase_timer <= 0) {
        flags |= 8;
    }
}

void TObjEneEpsilonBody::tick_stun_timer() {
    guard_phase_timer--;
    if (guard_phase_timer <= 0) {
        flags |= 4;
    }
}

void TObjEneEpsilonBody::update_attack_pattern() {
    // 20 rows of per-guard attack flags.
    EpsilonGuardAttackPatterns t = { {
        { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 1, 0, 0, 0 }, { 0, 1, 0, 0 },
        { 0, 0, 1, 0 }, { 0, 0, 0, 1 }, { 1, 1, 0, 0 }, { 1, 0, 1, 0 }, { 1, 0, 0, 1 }, { 0, 1, 1, 0 }, { 0, 1, 0, 1 },
        { 0, 0, 1, 1 }, { 1, 1, 1, 0 }, { 1, 1, 0, 1 }, { 1, 0, 1, 1 }, { 0, 1, 1, 1 }, { 1, 1, 1, 1 },
    } };
    s32 *row;
    s32 i;
    if (flags & 0x400) {
        attack_pattern_timer--;
        if (attack_pattern_timer <= 0) {
            row = t.v[(s32)((f32)ARRAY_COUNT(t.v) * random_ratio()) % ARRAY_COUNT(t.v)];
            for (i = 0; i < 4; i++) {
                if (row[i] == 1) {
                    clear_guard_state_flag(i);
                }
            }
            flags &= ~0x400;
        }
    } else if (all_guard_state_flags_set()) {
        flags |= 0x400;
        attack_pattern_timer = epsilon_body_shared_params->attack_pattern_frames;
    }
}

// Picks the player for guard slot `slot`: the up to four nearest players in
// range with a clear path, sorted by distance and repeated to fill four slots.
u32 TObjEneEpsilonBody::select_slot_target(s32 slot) {
    EpsilonGuardSlotValues order = { { 2, 0, 1, 3 } };
    EnemyTargetCandidate list[4];
    Vec d;
    EnemyTargetCandidate tmp;
    s32 n;
    s32 id;
    s32 extra;
    s32 count;
    s32 i;
    s32 j;
    s32 k;
    TObjPlayer *player;
    f32 dist;

    list[0].id = NO_ENTITY_ID;
    list[0].distance_squared = 0.0f;
    n = 0;
    extra = is_confused();
    count = registered_player_count;
    if (extra != 0) {
        count += registered_enemy_count;
    }
    for (id = 0; id < count; id++) {
        player = TObjPlayer::get_player_data(id);
        if (!TObjCollidable::is_valid_and_active(player))
            continue;
        if (player->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN))
            continue;
        VecCopy(&d, &player->body_center);
        subtract_vector(&d, &body_center);
        dist = d.x * d.x + d.z * d.z;
        if (!(dist < 160000.0f))
            continue;
        if (check_path_obstructed(this, &player->body_center) == 1)
            continue;
        list[n].distance_squared = dist;
        list[n].id = id;
        n++;
        if (n >= ARRAY_COUNT(list))
            break;
    }
    if (n <= 0) {
        return NO_ENTITY_ID;
    }
    if (n >= 2) {
        for (i = 0; i < n - 1; i++) {
            for (j = i + 1; j < n; j++) {
                if (list[i].distance_squared > list[j].distance_squared) {
                    tmp.copy_from(&list[i]);
                    list[i].copy_from(&list[j]);
                    list[j].copy_from(&tmp);
                }
            }
        }
    }
    for (k = n; k < ARRAY_COUNT(list); k++) {
        list[k].copy_from(&list[k % n]);
    }
    return list[order.v[slot % ARRAY_COUNT(order.v)]].id;
}

s32 TObjEneEpsilonBody::all_guards_ready() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(guard_ids); i++) {
        if (!((TObjEneEpsilonGuard *)find_entity_by_id(guard_ids[i]))->is_guard_ready()) {
            return 0;
        }
    }
    return 1;
}

s32 TObjEneEpsilonBody::all_children_gone() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(guard_ids); i++) {
        if (find_entity_by_id(guard_ids[i]) != 0) {
            return 0;
        }
    }
    return 1;
}

s32 TObjEneEpsilonBody::all_guard_state_flags_set() {
    s32 i;
    TObjEneEpsilonGuard *guard;
    for (i = 0; i < ARRAY_COUNT(guard_ids); i++) {
        if ((guard = (TObjEneEpsilonGuard *)find_entity_by_id(guard_ids[i])) != 0 && !guard->is_state_flag_set()) {
            return 0;
        }
    }
    return 1;
}

s32 TObjEneEpsilonBody::all_guards_active() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(guard_ids); i++) {
        if (!((TObjEneEpsilonGuard *)find_entity_by_id(guard_ids[i]))->is_guard_active()) {
            return 0;
        }
    }
    return 1;
}

void TObjEneEpsilonBody::update_flag_20() {
    s32 i;
    TObjCollidable *guard;
    flags &= ~0x20;
    for (i = 0; i < ARRAY_COUNT(guard_ids); i++) {
        if ((guard = find_entity_by_id(guard_ids[i])) != 0 && ((TObjEneEpsilonGuard *)guard)->test_flag_80() == 1) {
            flags |= 0x20;
        }
    }
}

s32 TObjEneEpsilonBody::notify_guards_if_ready() {
    s32 i;
    TObjEneEpsilonGuard *guard;
    for (i = 0; i < ARRAY_COUNT(guard_ids); i++) {
        if ((guard = (TObjEneEpsilonGuard *)find_entity_by_id(guard_ids[i])) != 0 && !guard->is_guard_ready()) {
            return 0;
        }
    }
    for (i = 0; i < ARRAY_COUNT(guard_ids); i++) {
        if ((guard = (TObjEneEpsilonGuard *)find_entity_by_id(guard_ids[i])) != 0) {
            guard->set_flag_8_and_notify();
        }
    }
    return 1;
}

void TObjEneEpsilonBody::set_guards_flag_2() {
    s32 i;
    TObjCollidable *guard;
    for (i = 0; i < ARRAY_COUNT(guard_ids); i++) {
        if ((guard = find_entity_by_id(guard_ids[i])) != 0) {
            ((TObjEneEpsilonGuard *)guard)->set_flag_2_and_clear_status();
        }
    }
}

s32 TObjEneEpsilonBody::assign_guard_targets() {
    s32 i;
    s32 reverse;
    TObjEneEpsilonGuard *guard;
    for (i = 0; i < ARRAY_COUNT(guard_ids); i++) {
        guard = (TObjEneEpsilonGuard *)find_entity_by_id(guard_ids[i]);
        if (guard != 0 && !guard->is_following_body()) {
            return 0;
        }
    }
    reverse = random_ratio() < 0.5;
    for (i = 0; i < ARRAY_COUNT(guard_ids); i++) {
        guard = (TObjEneEpsilonGuard *)find_entity_by_id(guard_ids[i]);
        if (guard != 0) {
            guard->set_target(&guard_position[i], guard_rotation_y[i], reverse);
        }
    }
    return 1;
}

s32 TObjEneEpsilonBody::is_orbit_paused() {
    return 0;
}

s32 TObjEneEpsilonBody::test_flag_20() {
    return ((u32)flags >> 5) & 1;
}

s32 TObjEneEpsilonBody::is_being_destroyed() {
    return ((u32)flags >> 11) & 1;
}

s16 TObjEneEpsilonBody::get_table_value_by_index() {
    s16 i = this->color_index;
    EpsilonGuardSlotValues t = { { ATTACK_KIND_FIRE, ATTACK_KIND_ICE, ATTACK_KIND_THUNDER, ATTACK_KIND_DARK } };
    if (i < 0 || i > ARRAY_COUNT(t.v) - 1) {
        return 0;
    }
    return t.v[i];
}

s16 TObjEneEpsilonBody::get_immune_special_kind() {
    s16 i = this->color_index;
    EpsilonGuardSlotValues16 t = { { WEAPON_SPECIAL_FIRE, WEAPON_SPECIAL_FREEZE, WEAPON_SPECIAL_THUNDER,
                                     WEAPON_SPECIAL_INSTANT_DEATH } };
    if (i < 0 || i > ARRAY_COUNT(t.v) - 1) {
        return 0;
    }
    return t.v[i];
}

void TObjEneEpsilonBody::clear_guard_state_flag(s32 slot) {
    TObjEneEpsilonGuard *guard;
    if (slot < 0 || slot >= ARRAY_COUNT(guard_ids)) {
        return;
    }
    guard = (TObjEneEpsilonGuard *)find_entity_by_id(guard_ids[slot]);
    if (guard != 0 && guard->is_state_flag_set() == 1) {
        guard->clear_and_flag_state();
    }
}

f32 TObjEneEpsilonBody::receive_direct_attack(TObjBase *attacker, DirectAttackPayload payload, CollisionBody *source,
                                              s32 tech, s32 attack_flags) {
    s32 flags = this->flags;
    if (!(flags & 2) && !(flags & 0x40)) {
        if (payload.kind != get_table_value_by_index()) {
            return TObjChara::receive_direct_attack(attacker, payload, source, tech, attack_flags);
        }
    } else if (payload.kind == ATTACK_KIND_ACTION_HOLD) {
        return TObjChara::receive_direct_attack(attacker, payload, source, tech, attack_flags);
    }
    try_apply_damage(&body_center, 0);
    return 0.0f;
}

f32 TObjEneEpsilonBody::receive_physical_attack(TObjChara *attacker, f32 scale) {
    if (!(flags & 2) && !(flags & 0x40)) {
        return TObjChara::receive_physical_attack(attacker, scale);
    }
    try_apply_damage(&body_center, 0);
    return 0.0f;
}

f32 TObjEneEpsilonBody::receive_weapon_special_attack(TObjChara *src, CollisionBody *hit) {
    if (!(flags & 2) && !(flags & 0x40)) {
        s16 kind = src->get_special_kind();
        s32 strong;
        src->get_special_power();
        strong = 0;
        if (src == NULL || src->get_entity_id() == NO_ENTITY_ID) {
            show_miss_popup(&position);
            return 0.0f;
        }
        if (test_actor_flags(ACTOR_FLAG_INVULNERABLE)) {
            strong = 1;
        }
        if (hit != NULL && (hit->flags & COLLISION_BODY_INVULNERABLE)) {
            strong = 1;
        }
        if (strong != 0) {
            switch (kind) {
            case WEAPON_SPECIAL_NONE:
                break;
            case WEAPON_SPECIAL_HP_DRAIN:
            case WEAPON_SPECIAL_TP_DRAIN:
            case WEAPON_SPECIAL_SPIRIT:
            case WEAPON_SPECIAL_BERSERK:
            case WEAPON_SPECIAL_FREEZE:
            case WEAPON_SPECIAL_FIRE:
            case WEAPON_SPECIAL_THUNDER:
                try_apply_damage(&body_center, 0);
                break;
            case WEAPON_SPECIAL_EXP_DRAIN:
            case WEAPON_SPECIAL_CHARGE:
            case WEAPON_SPECIAL_PARALYSIS:
            case WEAPON_SPECIAL_INSTANT_DEATH:
            case WEAPON_SPECIAL_CONFUSE:
            case WEAPON_SPECIAL_HP_CUT:
                show_miss_popup(&body_center);
                break;
            }
            return 0.0f;
        }
        if (src->get_special_kind() != get_immune_special_kind()) {
            return TObjChara::receive_weapon_special_attack(src, hit);
        }
    }
    try_apply_damage(&body_center, 0);
    return 0.0f;
}
