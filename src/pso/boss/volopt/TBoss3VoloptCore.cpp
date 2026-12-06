#define TOBJECT_OUT_OF_LINE_HELPERS
#include "types.h"
#include "pso/render/NinjaUtil.h"
#include "pso/boss/volopt/TBoss3VoloptCore.h"
#include "pso/boss/volopt/TBoss3VoloptMonitor.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/volopt/TBoss3VoloptParticleSpray.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include <ginja/TextureState.h>
#include "pso/enemy/gyaranzo/TObjGyaranzoMissile.h"
#include "pso/network/TLobby.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/BmlResource.h"
#include "pso/system/vector.h"
#include "pso/system/task/TMainTask.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixReflect.h>
#include "pso/system/SoundEffect.h"
#include "pso/player/PlayerCommands.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixVector.h>
#include <ginja/AngleLookup.h>
#include "pso/render/render_util.h"
#include <ginja/ProjectedStripDraw.h>
#include "pso/camera/TCameraCtrl.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/network/client_id.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/render/model_render_state.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/object/base/TObjBase.h"
#include "pso/player/PlayerSlots.h"
#include "pso/enemy/BattleParamTables.h"
#include "AngleUnits.h"
#include "pso/object/base/EntityId.h"
#include "pso/enemy/EnemyRtIndex.h"

static const char *TBoss3VoloptCore_name = "TBoss3VoloptCore";
static player_stats *core_combat_stats_a;
static AttackParams *core_combat_stats_b;
static ActorParamBlock *core_combat_stats_c;
static TBoss3VoloptOrbitSpeeds *core_orbit_speeds;
static BmlResource *core_resources;
s32 boss3_volopt_core_active_flag;
static s32 core_turn_angle_limit;

static TObjMotionAction core_motions[5] = {
    { MOTION_MODE_LOOP, 0, 14, 0.7f, 0 },    { MOTION_MODE_LOOP, 0, 14, 0.7f, 0x1 },
    { MOTION_MODE_CHAIN, 0, 14, 0.7f, 0x4 }, { MOTION_MODE_CHAIN, 0, 2, 0.8f, 0x8 },
    { MOTION_MODE_LOOP, 0, 2, 0.8f, 0x10 },
};
static EnemyMoveParams core_movement = {
    150.0f,
    0.55555552f,
    0x400,
    { 0x1E0000, 0, 1, 0 },
};
// clang-format off
static CollisionBody core_body_parts[1] = {
    { { 0.0f, 0.0f, 0.0f }, 0.001f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on

void TObjEnemyCustom::set_state(s32 action) {
    s16 current = mode;
    if (current != action) {
        previous_action = current;
        next_action = action;
    }
}

void TObjEnemyCustom::update_if_active(s32 action) {
    if (!(behavior_flags & 1)) {
        set_state(action);
    }
}

TObjChara *TObjPlayer::get_battle_param(int index) {
    return (TObjChara *)player_battle_param_table[index];
}

void TBoss3VoloptCore::load_entry_params_volopt(s32 index) {
    model = core_resources->models[index].model;
    texlist = core_resources->models[index].texlist;
}

s32 TBoss3VoloptCore::get_orbit_speed(s32 index) {
    return core_orbit_speeds->speeds[index];
}

s32 TBoss3VoloptCore::is_target_in_attack_range() {
    return 0;
}

TBoss3VoloptCore::TBoss3VoloptCore(TObject *parent, EnemyPlacement *set_data) : TObjEnemyCustom(parent) {
    apply_set_data(set_data);
    init_params();
}

TBoss3VoloptCore::TBoss3VoloptCore(TBoss3Volopt *parent, u16 id, s32 param) : TObjEnemyCustom(parent) {
    entity_id = id;
    this->set_index = param;
    set_entry = 0;
    room = parent->room;
    set_group = parent->set_group;
    init_params();
}

void TBoss3VoloptCore::init_params() {
    m_name = TBoss3VoloptCore_name;
    motion_list = core_resources->motions;
    action_table = core_motions;
    set_action_table(action_table);
    init_collision_body_parts(this, core_body_parts, 1);
    variant = 0;
    movementParameters = &core_movement;
    recalc_combat_stats(core_combat_stats_a, core_combat_stats_b, core_combat_stats_c, 1.0f, 1.0f);
    this->requested_action = 0;
    set_animation(this->requested_action);
    set_requested_action(this->requested_action);
    hp = hpmax;
    tp = tpmax;
    referenceHp = hp;
    set_param(RT_INDEX_VOL_OPT);
    update_prev_position();
    register_by_id();
    load_entry_params_volopt(24);
    behavior_flags |= 0x10000;
    orbit_angle = 0;
    bodies->flags |= COLLISION_BODY_NO_RESPONSE_ENEMY | COLLISION_BODY_NO_RESPONSE_OBJECT;
    run_idle_action();
    add_target_attributes(TARGET_ATTRIBUTE_MACHINE);
    hit_cooldown = 0;
    set_actor_flags(0x8000);
    if (TBoss3Volopt::is_v2_mode()) {
        core_turn_angle_limit = 0xA00;
    } else {
        core_turn_angle_limit = 0x200;
    }
    clear_lobby_object_state();
}

TBoss3VoloptCore::~TBoss3VoloptCore() {
    free_collision_body_parts(this);
    TBoss3Volopt::set_camera_focus(NULL);
}

void *TBoss3VoloptCore::create(EnemyPlacement *set_data) {
    return new TBoss3VoloptCore(tl_04, set_data);
}

void TBoss3VoloptCore::load_resources() {
    core_resources = boss3_volopt_resources;
    core_combat_stats_a = register_boss(33);
    core_combat_stats_b = dispatch_shared_handler_b(33);
    core_combat_stats_c = register_object(33);
    core_orbit_speeds = (TBoss3VoloptOrbitSpeeds *)dispatch_shared_handler_a(33);
}

void TBoss3VoloptCore::release() {}

void TBoss3VoloptCore::run_task() {
    vol_opt_active_hit_zone = calc_hit_zone_index();
    if (check_demo_mode() == 1) {
        run_demo_task();
        return;
    }
    VecCopy(&prev_position, &position);
    if (hit_cooldown > 0) {
        hit_cooldown--;
    }
    if (is_actor_dead()) {
        run_death_reaction();
    } else if (was_hit()) {
        if (hit_cooldown > 0) {
            clear_actor_flags(ACTOR_FLAG_HIT);
        } else {
            run_hit_reaction();
        }
    }
    if (test_actor_flags(ACTOR_FLAG_ACTION_HOLD)) {
        if (this->add_status_effect_timer(STATUS_SLOT_ACTION_HOLD, -1) <= 0) {
            status_effects[STATUS_SLOT_ACTION_HOLD].clear();
            clear_actor_flags(ACTOR_FLAG_ACTION_HOLD);
        }
    } else {
        if (mode != next_action) {
            if ((s32)state != ENEMY_CUSTOM_STATE_LEAVE) {
                state = ENEMY_CUSTOM_STATE_LEAVE;
                dispatch_reaction_state();
            }
            mode = next_action;
            state = ENEMY_CUSTOM_STATE_ENTER;
        }
        dispatch_reaction_state();
        position.y = (position.y > 7.0f) ? position.y : 7.0f;
        update_prev_position();
        TBoss3Volopt::set_camera_focus(&body_center);
        clear_all_status_effects();
    }
}

void TBoss3VoloptCore::dispatch_reaction_state() {
    switch (mode) {
    case VOLOPT_CORE_MODE_FREEZE:
        run_freeze_state();
        return;
    case VOLOPT_CORE_MODE_ORBIT:
        update_orbit_state();
        return;
    case VOLOPT_CORE_MODE_CHARGE:
        update_charge_state();
        return;
    case VOLOPT_CORE_MODE_GRABBED:
        update_grabbed_state();
        return;
    case VOLOPT_CORE_MODE_DEATH:
        update_reaction_animation();
        return;
    case VOLOPT_CORE_MODE_SPIN:
        update_state_spin();
        return;
    case VOLOPT_CORE_MODE_ORBIT_END:
        update_orbit_end_state();
        return;
    case VOLOPT_CORE_MODE_TOPPLE:
        update_topple_state();
        break;
    }
}

void TBoss3VoloptCore::run_demo_task() {}

void TBoss3VoloptCore::render() {
    if (!(actorFlags & ACTOR_FLAG_HIDDEN) && update_object_view_visibility(400.0f, 40.0f) != 0) {
        set_texture_list(texlist);
        push_matrix();
        model_render_flags &= ~0x400;
        post_translate_matrix(&position.x);
        rotate_matrix_x(0, rotation.x);
        if (behavior_flags & 0x10000) {
            rotate_matrix_y(0, facing_angle);
            scale_matrix(0, 1.0f, 1.0f, 0.05f);
            rotate_matrix_y(0, rotation.y - facing_angle);
        } else {
            rotate_matrix_y(0, rotation.y);
        }
        if (check_demo_mode() == 1) {
            draw_chunk_object(model);
        } else {
            draw();
        }
        pop_matrix();
    }
}

void TBoss3VoloptCore::update_charge_state() {
    s32 angles[3];
    f32 distance;
    TObjPlayer *player;
    target = get_player_by_client_id(targetId);
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        behavior_flags &= ~0x10000;
        this->requested_action = 0;
        rotation.x = 0;
        if ((s32)previous_action == VOLOPT_CORE_MODE_GRABBED) {
            state = charge_step;
        } else {
            VecCopy(&home_pos, &position);
            charge_step = VOLOPT_CORE_CHARGE_STEP_AIM;
            state = VOLOPT_CORE_CHARGE_STEP_AIM;
            charge_timer = 30;
        }
        break;
    case VOLOPT_CORE_CHARGE_STEP_AIM:
        VecCopy(&velocity, &target->position);
        subtract_vector(&velocity, &position);
        turn_toward_direction(0x800, &velocity);
        if (--charge_timer <= 0) {
            charge_timer = 150;
            charge_step = VOLOPT_CORE_CHARGE_STEP_CHASE;
            state = VOLOPT_CORE_CHARGE_STEP_CHASE;
            angles[1] = facing_angle;
            angles[0] = 0;
            angles[2] = ANGLE_DEGREES(90);
            new TBoss3VoloptParticleSpray(&volopt_slot_positions[slot_index], 283, 8, angles, 0.5f, 0.0f);
        }
        break;
    case VOLOPT_CORE_CHARGE_STEP_CHASE:
        player = (TObjPlayer *)target;
        if (player == NULL) {
            charge_step = VOLOPT_CORE_CHARGE_STEP_RETURN;
            state = VOLOPT_CORE_CHARGE_STEP_RETURN;
            return;
        }
        VecCopy(&velocity, &player->body_center);
        subtract_vector(&velocity, &position);
        vec_set_length(&velocity, 5.0f);
        turn_toward_direction(0x800, &velocity);
        vec3_add_to(&position, &velocity);
        if (check_target_collision() != 0) {
            charge_step = VOLOPT_CORE_CHARGE_STEP_RETURN;
            state = VOLOPT_CORE_CHARGE_STEP_RETURN;
        }
        if (--charge_timer <= 0) {
            charge_step = VOLOPT_CORE_CHARGE_STEP_RETURN;
            state = VOLOPT_CORE_CHARGE_STEP_RETURN;
        }
        break;
    case VOLOPT_CORE_CHARGE_STEP_RETURN:
        VecCopy(&velocity, &home_pos);
        subtract_vector(&velocity, &position);
        distance = vec_set_length(&velocity, 5.0f);
        turn_toward_direction(0x800, &velocity);
        vec3_add_to(&position, &velocity);
        check_target_collision();
        if (distance < 10.0f) {
            targetId = NO_ENTITY_ID;
            run_move_action();
        }
        break;
    }
    advance_animation();
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
}

void TBoss3VoloptCore::update_grabbed_state() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        if (test_actor_flags(ACTOR_FLAG_HIDDEN)) {
            behavior_flags |= 0x40000;
        }
        clear_actor_flags(0x02200200);
        referenceHp = hp;
        this->requested_action = 3;
        play_sound_effect(0x4003A81F, NULL, 0, 0);
        play_sound_effect(0x4003BC20, NULL, 0, 0);
        if (local_client_id == attacker_id) {
            start_camera_shake(30, 0.08f);
        }
        hit_cooldown = 20;
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        advance_animation();
        if (this->action_flags != 8) {
            behavior_flags &= ~1;
            if (behavior_flags & 0x40000) {
                set_grabbed_state(15);
            } else {
                this->update_if_active(previous_action);
            }
        }
        return;
    case ENEMY_CUSTOM_STATE_LEAVE:
        behavior_flags &= ~0x40000;
        break;
    }
}

void TBoss3VoloptCore::update_reaction_animation() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        this->requested_action = 4;
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        advance_animation();
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        return;
    }
}

void TBoss3VoloptCore::run_freeze_state() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        boss3_volopt_core_active_flag = 1;
        actorFlags |= ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN;
        state = ENEMY_CUSTOM_STATE_RUN;
        break;
    case ENEMY_CUSTOM_STATE_RUN:
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        actorFlags &= ~(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN);
        break;
    }
}

s32 TBoss3VoloptCore::check_target_collision() {
    s32 found;
    s32 i;
    TObjChara *object;
    if (target == NULL) {
        return 0;
    }
    found = 0;
    clear_battle_param_slots();
    this->check_object_collisions();
    if (bodies->flags & COLLISION_BODY_TOUCHES_PLAYER) {
        for (i = 0; i < 16; i++) {
            object = TObjPlayer::get_battle_param(i);
            if (object == NULL) {
                break;
            }
            if (obj_is_hit_receivable(object)) {
                if (object->select_melee_contact_body(this, 1.0f) != 0) {
                    object->apply_knockback_from_attacker(this, 3.0f);
                    object->receive_physical_attack(this, 1.0f);
                }
                if (object == target) {
                    found = 1;
                }
            }
        }
    }
    return found;
}

void TBoss3VoloptCore::update_state_spin() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        actorFlags |= ACTOR_FLAG_UNTARGETABLE;
        behavior_flags |= 0x20000;
        orbit_angle = ANGLE_DEGREES(90);
        sweep_angle = -ANGLE_DEGREES(30);
        targetId = NO_ENTITY_ID;
        behavior_flags |= 0x10000;
        this->requested_action = 0;
        rotation.x = 0;
        update_orbit_position();
        facing_angle = calc_spin_value();
        rotation.y = facing_angle;
        timer = 90;
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        advance_animation();
        if (--timer <= 0) {
            actorFlags &= ~ACTOR_FLAG_UNTARGETABLE;
            behavior_flags &= ~1;
            run_idle_action();
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    }
}

s32 TBoss3VoloptCore::calc_spin_value() {
    return (s32)(DEGREES_TO_ANGLE * (f32)((((s32)(u16)orbit_angle / ANGLE_DEGREES(60)) * 60) + 120));
}

void TBoss3VoloptCore::update_orbit_position() {
    f32 radius;
    s32 offset = ((u16)orbit_angle % ANGLE_DEGREES(60)) - ANGLE_DEGREES(30);
    if (behavior_flags & 0x20000) {
        orbit_radius = 134.0f / cos_table_lookup(offset);
        position.y = 50.0f;
    } else {
        orbit_radius = 128.0f / cos_table_lookup(offset);
        position.y = 15.0f;
    }
    push_matrix();
    radius = orbit_radius;
    position.x = radius;
    position.z = 0.0f;
    set_matrix_identity(0);
    rotate_matrix_y(0, orbit_angle);
    rotate_vector_by_matrix(0, &position, &position);
    pop_matrix();
}

s32 TBoss3VoloptCore::calc_hit_zone_index() {
    s32 zone;
    s32 offset;
    s32 angle;
    TObjEnemyCustom *monitor;
    if (mode == VOLOPT_CORE_MODE_FREEZE) {
        return -1;
    }
    angle = orbit_angle;
    zone = -1;
    offset = (u16)angle % ANGLE_DEGREES(60) - ANGLE_DEGREES(30);
    if (position.y >= 25.0f) {
        if (__abs(offset) <= 2268) {
            zone = 0;
        }
    } else if (offset <= 3506) {
        if (offset >= 1296) {
            zone = 1;
        } else if (offset >= -1296) {
            zone = 2;
        } else if (offset >= -3506) {
            zone = 3;
        }
    }
    if (zone >= 0) {
        zone += ((u16)(angle - ANGLE_DEGREES(60)) / ANGLE_DEGREES(60)) * VOLOPT_WALL_MONITOR_COUNT;
        monitor = (TObjEnemyCustom *)find_entity_by_id(boss3_volopt_monitor_base_actor_id + zone);
        if (monitor == NULL || (monitor->actorFlags & ACTOR_FLAG_DEAD)) {
            zone = -1;
        }
    }
    return zone;
}

void TBoss3VoloptCore::set_boss_target_pos(s32 slot, s32 moves, s32 delay_frames) {
    if (!test_actor_flags(ACTOR_FLAG_DEAD)) {
        behavior_flags |= 0x20000;
        target_slot = slot;
        moves_left = moves;
        delay = delay_frames;
        boss3_volopt_core_active_flag = 0;
        alloc_boss_target_slot();
        behavior_flags &= ~1;
        run_move_action();
    }
}

void TBoss3VoloptCore::update_orbit_state() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        behavior_flags |= 0x10000;
        this->requested_action = 0;
        rotation.x = 0;
        state = ENEMY_CUSTOM_STATE_RUN;
        break;
    case ENEMY_CUSTOM_STATE_RUN:
        advance_animation();
        orbit_angle -= get_orbit_speed(0);
        sweep_angle -= get_orbit_speed(0);
        update_orbit_position();
        facing_angle = calc_spin_value();
        rotation.y = facing_angle - ANGLE_DEGREES(90);
        if (moves_left > 1) {
            if (sweep_angle <= -ANGLE_DEGREES(50)) {
                moves_left--;
                if (--target_slot < 0) {
                    target_slot = VOLOPT_WALL_COUNT - 1;
                }
                if (alloc_boss_target_slot() == 1) {
                    state = ENEMY_CUSTOM_STATE_ENTER;
                }
                break;
            }
        } else if (sweep_angle < -ANGLE_DEGREES(30)) {
            drop_angle = orbit_angle;
            this->update_if_active(VOLOPT_CORE_MODE_ORBIT_END);
        }
        play_persistent_sound(0x4003BC05, this, &position, 0, 0);
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    }
    if (vol_opt_active_hit_zone >= 0) {
        minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
    }
}

void TBoss3VoloptCore::update_orbit_end_state() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        behavior_flags |= 0x10000;
        this->requested_action = 0;
        timer = 5;
        effect = NULL;
        state = VOLOPT_CORE_ORBIT_END_STEP_TURN;
    case VOLOPT_CORE_ORBIT_END_STEP_TURN:
        rotation.y = approach_angle_limited(rotation.y, facing_angle - ANGLE_DEGREES(180), core_turn_angle_limit);
        if (angle_difference_abs(rotation.y, facing_angle - ANGLE_DEGREES(180)) <= core_turn_angle_limit) {
            timer = TBoss3Volopt::is_v2_mode() ? 5 : 0x1E;
            state = VOLOPT_CORE_ORBIT_END_STEP_WAIT;
        }
        break;
    case VOLOPT_CORE_ORBIT_END_STEP_WAIT:
        if (--timer <= 0) {
            Vec pos = *&position;
            pos.y -= 20.0f;
            effect = create_particle_emitter(&pos, 49);
            play_sound_effect(0x4003AD1E, reinterpret_cast<const Vec *>(&position.x), 0, 0);
            state = VOLOPT_CORE_ORBIT_END_STEP_DONE;
        }
        break;
    case VOLOPT_CORE_ORBIT_END_STEP_DONE:
        if (--timer < 0) {
            boss3_volopt_core_active_flag = 1;
            run_idle_action();
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        if (effect != NULL) {
            effect->queue_destruction();
            effect = NULL;
        }
        break;
    }
    advance_animation();
    if (vol_opt_active_hit_zone >= 0) {
        minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
    }
}

s32 TBoss3VoloptCore::alloc_boss_target_slot() {
    s32 i;
    s32 slot;
    for (i = 0; i < VOLOPT_WALL_COUNT; i++) {
        slot = (target_slot + VOLOPT_WALL_COUNT - i) % VOLOPT_WALL_COUNT;
        if (volopt_target_slot_used[slot * VOLOPT_WALL_MONITOR_COUNT] == 0) {
            target_slot = slot;
            break;
        }
    }
    if (i == VOLOPT_WALL_COUNT) {
        boss3_volopt_core_active_flag = 1;
        run_idle_action();
        return 0;
    }
    orbit_angle = (s32)(DEGREES_TO_ANGLE * (f32)((target_slot + 2) * 60 - 10));
    sweep_angle = -ANGLE_DEGREES(10);
    return 1;
}

void TBoss3VoloptCore::link_photon(u16 id, s32) {
    TBoss3VoloptCore *core = (TBoss3VoloptCore *)find_entity_by_id(volopt_core_id);
    if (core != NULL && core->hit_cooldown <= 0) {
        TObjChara *source = (TObjChara *)find_entity_by_id(id);
        if (source != NULL) {
            core->bodies->flags |= COLLISION_BODY_HIT;
            core->receive_physical_attack(source, 1.0f);
        }
    }
}

void TBoss3VoloptCore::update_topple_state() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    case ENEMY_CUSTOM_STATE_ENTER:
        behavior_flags |= 0x10000;
        this->requested_action = 0;
        if (angle_difference_abs(rotation.y, facing_angle - ANGLE_DEGREES(90)) <= core_turn_angle_limit) {
            state = VOLOPT_CORE_TOPPLE_STEP_MOVE;
        } else {
            state = VOLOPT_CORE_TOPPLE_STEP_WAIT;
        }
        break;
    case VOLOPT_CORE_TOPPLE_STEP_WAIT:
        if (--delay <= 0) {
            state = VOLOPT_CORE_TOPPLE_STEP_TURN;
        }
        break;
    case VOLOPT_CORE_TOPPLE_STEP_TURN:
        rotation.y = approach_angle_limited(rotation.y, facing_angle - ANGLE_DEGREES(90), core_turn_angle_limit);
        if (angle_difference_abs(rotation.y, facing_angle - ANGLE_DEGREES(90)) <= core_turn_angle_limit) {
            state = VOLOPT_CORE_TOPPLE_STEP_MOVE;
        }
        break;
    case VOLOPT_CORE_TOPPLE_STEP_MOVE:
        play_persistent_sound(0x4003BC05, this, &position, 0, 0);
        advance_animation();
        orbit_angle -= get_orbit_speed(0);
        sweep_angle -= get_orbit_speed(0);
        update_orbit_position();
        facing_angle = calc_spin_value();
        if (sweep_angle <= -ANGLE_DEGREES(50)) {
            run_idle_action();
        }
        break;
    }
    advance_animation();
    if (vol_opt_active_hit_zone >= 0) {
        minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
    }
}

void TBoss3VoloptCore::set_grabbed_state(s32 delay) {
    TBoss3VoloptCore *core = (TBoss3VoloptCore *)find_entity_by_id(volopt_core_id);
    if (core != NULL && core->mode != VOLOPT_CORE_MODE_TOPPLE) {
        core->update_if_active(VOLOPT_CORE_MODE_TOPPLE);
        core->delay = delay;
    }
}
