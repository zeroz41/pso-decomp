#include "pso/effect/particle/ParticleFactory.h"
#include "pso/boss/derolle/TBoss2Mine.h"
#include "pso/system/vector.h"
#include "pso/system/BmlResource.h"
#include <ginja/ChunkMaterialState.h>
#include "pso/boss/derolle/TBoss2FloorMine.h"
#include "pso/boss/derolle/TBoss2TargetMine.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/render/AltModel.h"
#include "pso/boss/DragonAttackParams.h"
#include "pso/boss/derolle/TBoss2DeRolLe.h"
#include "pso/network/TLobby.h"
#include <ginja/MatrixReflect.h>
#include "pso/system/SoundEffect.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include <ginja/MatrixTransforms.h>
#include <ginja/AngleLookup.h>
#include "pso/render/model_render_state.h"
#include <ginja/ProjectedStripDraw.h>
#include "pso/object/base/ActorCollision.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/enemy/BattleParamTables.h"
#include "AngleUnits.h"
#include "pso/enemy/EnemyStateEvent.h"

// The mine's attack template: state_explode copies it, sets the power from the boss and
// hands it to setup_attack_at_owner, whose setup_instance installs the collision radius.
static const DragonAttackParams boss2_mine_collision_desc = { 1, 2.0f, 50.0f, { 5.0f, 1 } };

const char *TBoss2Mine::name = "TBoss2Mine";

const Vec boss2_mine_shadow_scale = { 2.0f, 1.0f, 2.0f };

const NJS_ARGB boss2_mine_render_color = { 0.0f, 0.0f, 0.0f, 0.0f };

extern "C" {

__declspec(section ".data") s32 boss2_mine_params[2] = { 17, 17 };

__declspec(section ".data") s32 boss2_mine_attack_params[2] = { 15, 15 };

__declspec(section ".data") s32 boss2_mine_resist_params[2] = { 17, 17 };

EnemyMoveParams boss2_mine_movement[2] = {
    { 225.0f, 0.0f, 0x600, { 0, 0, 0, 0 } },
    { 225.0f, 0.0f, 0x600, { 0, 0, 0, 0 } },
};

CollisionBody boss2_mine_collision_body = {
    { 0.0f, 0.0f, 0.0f },
    5.0f,
    0.0f,
    COLLISION_SHAPE_SPHERE,
    COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY,
    { 0.0f, 0.0f, 0.0f },
    0.0f,
};
}

#pragma inline_depth(1)

void TBoss2Mine::apply_defense_stat_status(StatStatusReceipt *) {}

void TBoss2Mine::apply_attack_stat_status(StatStatusReceipt *) {}

void TBoss2Mine::clear_harmful_statuses() {}

void TBoss2Mine::apply_shock_status() {}

void TBoss2Mine::apply_movement_ailment(CollisionBody *) {}

void TBoss2Mine::apply_confusion_status() {}

void TBoss2Mine::apply_slow_status() {}

void TBoss2Mine::apply_paralysis() {}

void TBoss2Mine::apply_poison_status() {}

void TBoss2Mine::load_resources() {
    init_alt_model();
}

void TBoss2Mine::free_resources() {}

TBoss2Mine::TBoss2Mine(TObject *parent, u16 entity_id, s32 set_index, s32 variant) : TObjEneDD(parent) {
    TBoss2DeRolLe *boss;
    m_name = TBoss2Mine::name;
    boss = TBoss2DeRolLe::get_instance();
    if (boss != 0) {
        init_common_from(boss);
    }
    this->entity_id = entity_id;
    this->set_index = set_index;
    init(variant);
}

void TBoss2Mine::init(s32 variant) {
    this->init_position_vectors();
    this->model = boss2_derolle_resource->models[3].model;
    this->texlist = boss2_derolle_resource->models[2].texlist;
    this->init_model(&boss2_mine_collision_body, 1);
    this->reset_hp(register_boss(boss2_mine_params[variant]),
                   dispatch_shared_handler_b(boss2_mine_attack_params[variant]),
                   register_object(boss2_mine_resist_params[variant]));
    this->add_altered_beast_attribute();
    this->movementParameters = &boss2_mine_movement[variant];
    this->wall_reach = 3.0f;
    this->set_intangible();
    this->mine_flags = 0;
    this->target_pos.x = 0.0f;
    this->target_pos.y = 0.0f;
    this->target_pos.z = 0.0f;
    this->throw_dir.x = 0.0f;
    this->throw_dir.y = 0.0f;
    this->throw_dir.z = 0.0f;
    this->spike_angle = 0;
    this->blast_scale = 0.0f;
    this->flash_level = 0;
    this->pulse = 0.0f;
    this->pulse_step = 0.0f;
    this->pulse_wait = 0;
    this->pulse_interval = 0;
    this->pulse_phase = DE_ROL_LE_MINE_PULSE_WAITING;
    this->step = 0;
    this->timer = 0;
    this->pad_3d0 = 0;
    this->tilt = 0;
    this->throw_distance = 0.0f;
    this->throw_distance_left = 0.0f;
    this->drop_distance = 0.0f;
    this->fall_speed = 0.0f;
    this->throw_speed = 0.0f;
    this->mode = DE_ROL_LE_MINE_STATE_HIDDEN;
    this->dispatch_action(this->mode, ENEMY_STATE_ENTER);
}

TBoss2Mine::~TBoss2Mine() {
    free_collision_body_parts(this);
}

void TBoss2Mine::run_task() {
    if (check_demo_mode()) {
        run_demo_task();
        return;
    }
    update_status_effects();
    if (!has_action_state_changed()) {
        dispatch_action(mode, ENEMY_STATE_DECIDE);
    }
    dispatch_action(mode, ENEMY_STATE_UPDATE);
    save_mode();
    if (!(mine_flags & DE_ROL_LE_MINE_FLAG_HIDDEN)) {
        save_position();
        update_body_colliders();
        submit_default_cursor_candidate();
        render_minimap_dot();
    }
    refresh_collision_body_centers();
}

void TBoss2Mine::refresh_target() {}

void TBoss2Mine::run_death_reaction() {
    if (mode != DE_ROL_LE_MINE_STATE_DESTROYED) {
        transition_enemy_state(DE_ROL_LE_MINE_STATE_DESTROYED);
    }
}

void TBoss2Mine::run_hit_reaction() {
    clear_attack_receipts();
}

void TBoss2Mine::run_miss_reaction() {}

void TBoss2Mine::save_position() {
    VecCopy(&center, &body_center);
}

void TBoss2Mine::update_move_flag() {
    position.x = body_center.x;
    position.z = body_center.z;
    if (update_ground_contact() == 0) {
        mine_flags &= ~DE_ROL_LE_MINE_FLAG_ON_GROUND;
        return;
    }
    mine_flags |= DE_ROL_LE_MINE_FLAG_ON_GROUND;
}

void TBoss2Mine::set_node_offsets() {
    NJS_OBJECT *node = model->child;
    s32 i;
    s32 angle = -spike_angle;
    for (i = 0; i < 4; i++) {
        node->ang[0] = angle;
        node = node->sibling;
    }
    angle = spike_angle;
    for (i = 0; i < 4; i++) {
        node->ang[0] = angle;
        node = node->sibling;
    }
}

void TBoss2Mine::init_params(s32 interval, f32 rate) {
    pulse_step = rate;
    pulse_interval = interval;
    pulse_phase = DE_ROL_LE_MINE_PULSE_BRIGHTENING;
    pulse = 0.0f;
    pulse_wait = 0;
}

void TBoss2Mine::set_state_by_distance(s32 time_left) {
    if (time_left < 90) {
        f32 speed = 0.5f;
        pulse_interval = 3;
        pulse_step = speed;
        return;
    }
    if (time_left < 150) {
        pulse_interval = 5;
        return;
    }
    if (time_left < 300) {
        pulse_interval = 10;
        return;
    }
    pulse_interval = 30;
}

void TBoss2Mine::update_pulse_state() {
    pulse_wait++;
    switch (pulse_phase) {
    case DE_ROL_LE_MINE_PULSE_WAITING:
        if (pulse_wait >= pulse_interval) {
            pulse_wait = 0;
            pulse = 0.0f;
            pulse_phase = DE_ROL_LE_MINE_PULSE_BRIGHTENING;
        } else {
            mine_flags &= ~DE_ROL_LE_MINE_FLAG_FLASHING;
            break;
        }
    case DE_ROL_LE_MINE_PULSE_BRIGHTENING:
        pulse += pulse_step;
        if (pulse >= 1.0f) {
            pulse = 1.0f;
            pulse_phase = DE_ROL_LE_MINE_PULSE_FADING;
        }
        flash_level = (s32)(255.0f * pulse) << 16;
        mine_flags |= DE_ROL_LE_MINE_FLAG_FLASHING;
        break;
    case DE_ROL_LE_MINE_PULSE_FADING:
        pulse -= pulse_step;
        if (pulse <= 0.0f) {
            pulse = 0.0f;
            pulse_wait = 0;
            pulse_phase = DE_ROL_LE_MINE_PULSE_WAITING;
        }
        flash_level = (s32)(255.0f * pulse) << 16;
        mine_flags |= DE_ROL_LE_MINE_FLAG_FLASHING;
        break;
    case DE_ROL_LE_MINE_PULSE_OFF:
        break;
    }
}

void TBoss2Mine::dispatch_action(u32 state, s32 reason) {
    switch (state) {
    case DE_ROL_LE_MINE_STATE_HIDDEN:
        state_hidden(reason);
        return;
    case DE_ROL_LE_MINE_STATE_LAUNCH:
        state_launch(reason);
        return;
    case DE_ROL_LE_MINE_STATE_ARMED:
        state_armed(reason);
        return;
    case DE_ROL_LE_MINE_STATE_EXPLODE:
        state_explode(reason);
        return;
    case DE_ROL_LE_MINE_STATE_DESTROYED:
        state_destroyed(reason);
        return;
    }
}

void TBoss2Mine::state_hidden(s32 reason) {
    u32 flags;

    switch (reason) {
    case ENEMY_STATE_ENTER:
        set_intangible();
        mine_flags |= DE_ROL_LE_MINE_FLAG_HIDDEN;
        mine_flags &= ~(DE_ROL_LE_MINE_FLAG_ON_GROUND | DE_ROL_LE_MINE_FLAG_FLASHING);
        return;
    case ENEMY_STATE_DECIDE:
        flags = mine_flags;
        if (flags & DE_ROL_LE_MINE_FLAG_LAUNCH_REQUESTED) {
            mine_flags = flags & ~DE_ROL_LE_MINE_FLAG_LAUNCH_REQUESTED;
            transition_enemy_state(DE_ROL_LE_MINE_STATE_LAUNCH);
        }
    case ENEMY_STATE_LEAVE:
    case ENEMY_STATE_UPDATE:
        return;
    }
}

void TBoss2Mine::state_launch(s32) {}

void TBoss2Mine::state_armed(s32) {}

void TBoss2Mine::state_explode(s32 reason) {
    DragonAttackParams hit;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        clear_intangible();
        mine_flags &= ~(DE_ROL_LE_MINE_FLAG_HIDDEN | DE_ROL_LE_MINE_FLAG_ON_GROUND | DE_ROL_LE_MINE_FLAG_FLASHING);
        flash_level = 0;
        step = 0;
        timer = 0;
        create_timed_particle_emitter(&bodies->center, 362, 0, 6);
        return;
    case ENEMY_STATE_DECIDE:
        if (timer == 2) {
            transition_enemy_state(DE_ROL_LE_MINE_STATE_HIDDEN);
        }
    case ENEMY_STATE_LEAVE:
        return;
    case ENEMY_STATE_UPDATE:
        step++;
        if (step > 30) {
            __memcpy(&hit, &boss2_mine_collision_desc, sizeof(hit));
            hit.attack.power = TBoss2DeRolLe::get_mine_power();
            setup_attack_at_owner(this, &hit);
            spawn_particle_effect_with_flags(&bodies->center, 363, PARTICLE_FLAG_ANY_DISTANCE);
            timer = 2;
            play_sound_effect(0x4003AD05, &body_center, 0, 0);
        }
        break;
    }
}

void TBoss2Mine::state_destroyed(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        clear_intangible();
        mine_flags &= ~(DE_ROL_LE_MINE_FLAG_HIDDEN | DE_ROL_LE_MINE_FLAG_ON_GROUND | DE_ROL_LE_MINE_FLAG_FLASHING);
        return;
    case ENEMY_STATE_DECIDE:
        transition_enemy_state(DE_ROL_LE_MINE_STATE_HIDDEN);
        return;
    case ENEMY_STATE_LEAVE:
        actorFlags &= ~ACTOR_FLAG_DEAD;
        hp = hpmax;
    case ENEMY_STATE_UPDATE:
        return;
    }
}

void TBoss2Mine::render() {
    if (check_demo_mode()) {
        render_demo();
        return;
    }
    if (mine_flags & DE_ROL_LE_MINE_FLAG_HIDDEN) {
        return;
    }
    if (update_object_view_visibility(400.0f, 20.0f) == 0) {
        return;
    }
    if (mine_flags & DE_ROL_LE_MINE_FLAG_ON_GROUND) {
        Vec shadow_scale = boss2_mine_shadow_scale;
        TObjEnemy::draw_ground_shadow(&shadow_scale, 0);
    }
    set_texture_list(texlist);
    saved_model_render_flags = model_render_flags;
    TObjEneDD::enable_model_depth_write();
    toggle_particle_effect();
    set_node_offsets();
    push_matrix();
    post_translate_matrix(&position.x);
    translate_matrix(0, 0.0f, body_center.y - position.y, 0.0f);
    rotate_matrix_y(NULL, rotation.y);
    rotate_matrix_x(NULL, rotation.x);
    rotate_matrix_y(NULL, rotation.z);
    translate_matrix(0, 0.0f, -10.0f, 0.0f);
    if (mine_flags & DE_ROL_LE_MINE_FLAG_FLASHING) {
        model_render_flags |= 0x20;
        NJS_ARGB color = boss2_mine_render_color;
        f32 f = -(f32)(flash_level >> 16) / 255.0f;
        color.b = f;
        color.g = f;
        color.r = -f;
        set_constant_material(&color);
        draw_chunk_object(model);
    } else {
        draw_chunk_object(model);
    }
    pop_matrix();
    if (mode == DE_ROL_LE_MINE_STATE_EXPLODE) {
        push_matrix();
        f32 s = 0.5f * blast_scale;
        post_translate_matrix(&position.x);
        scale_matrix(NULL, s, 3.0f, s);
        draw_chunk_object(debug_cylinder_object);
        pop_matrix();
    }
    model_render_flags = saved_model_render_flags;
    end_effect_render();
}

void TBoss2Mine::run_demo_task() {}

void TBoss2Mine::render_demo() {}

TBoss2FloorMine::TBoss2FloorMine(TObject *parent, u16 entity_id, s32 set_index)
    : TBoss2Mine(parent, entity_id, set_index, 0) {}

TBoss2FloorMine::~TBoss2FloorMine() {}

void TBoss2FloorMine::update_body_colliders() {
    bodies->offset.y = 5.0f + (body_center.y - position.y);
}

void TBoss2Mine::set_launch_position_velocity(const Vec *start, const Vec *target) {
    mine_flags |= DE_ROL_LE_MINE_FLAG_LAUNCH_REQUESTED;
    VecCopy(&body_center, start);
    VecCopy(&target_pos, target);
    target_pos.y += 1.0f;
    VecCopy(&position, &body_center);
    spike_angle = 0;
    hp = hpmax;
    actorFlags &= ~(ACTOR_FLAG_HIT | ACTOR_FLAG_DEAD);
}

void TBoss2FloorMine::state_launch(s32 reason) {
    f32 fall_time;
    f32 y;
    s32 angle;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        set_intangible();
        mine_flags &= ~(DE_ROL_LE_MINE_FLAG_HIDDEN | DE_ROL_LE_MINE_FLAG_ON_GROUND | DE_ROL_LE_MINE_FLAG_FLASHING);
        VecCopy(&throw_dir, &target_pos);
        subtract_vector(&throw_dir, &body_center);
        throw_distance = normalize_vector_xz(&throw_dir);
        angle = (s32)(RADIANS_TO_ANGLE * atan2_float(throw_dir.x, throw_dir.z));
        rotation.y = angle;
        rotation.x = ANGLE_DEGREES(90);
        y = body_center.y;
        fall_time = newton_sqrtf((2.0f * (y - target_pos.y)) / 0.2f);
        drop_distance = 10.0f * fall_time;
        throw_speed = 10.0f;
        fall_speed = 0.0f;
        tilt = 0;
        throw_distance_left = throw_distance;
        break;
    case ENEMY_STATE_DECIDE:
        if (body_center.y < target_pos.y) {
            body_center.y = target_pos.y;
            transition_enemy_state(DE_ROL_LE_MINE_STATE_ARMED);
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        body_center.x = __fmadds(throw_dir.x, throw_speed, body_center.x);
        body_center.z = __fmadds(throw_dir.z, throw_speed, body_center.z);
        throw_distance_left = throw_distance_left - throw_speed;
        if (throw_distance_left < drop_distance) {
            fall_speed = fall_speed - 0.2f;
            body_center.y = body_center.y + fall_speed;
            if (rotation.x >= ANGLE_DEGREES(180)) {
                rotation.x = ANGLE_DEGREES(180);
            } else {
                tilt = tilt + 768;
                rotation.x = tilt + ANGLE_DEGREES(90);
            }
        } else {
            rotation.x = ANGLE_DEGREES(90);
        }
        update_move_flag();
        break;
    }
}

void TBoss2FloorMine::state_armed(s32 reason) {
    u32 flags;
    s32 extra;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        clear_intangible();
        mine_flags &= ~(DE_ROL_LE_MINE_FLAG_HIDDEN | DE_ROL_LE_MINE_FLAG_FLASHING);
        mine_flags |= DE_ROL_LE_MINE_FLAG_ON_GROUND;
        rotation.x = ANGLE_DEGREES(180);
        flash_level = 0;
        step = DE_ROL_LE_FLOOR_MINE_ARMED_STEP_OPEN_SPIKES;
        extra = (s32)(30.0f * calc_elapsed_scaled());
        timer = extra + 180;
        play_sound_effect(0x4003A804, &body_center, 0, 0);
        init_params(30, 0.25f);
        return;
    case ENEMY_STATE_DECIDE:
        flags = mine_flags;
        if (flags & DE_ROL_LE_MINE_FLAG_LAUNCH_REQUESTED) {
            mine_flags = flags & ~DE_ROL_LE_MINE_FLAG_LAUNCH_REQUESTED;
            transition_enemy_state(DE_ROL_LE_MINE_STATE_LAUNCH);
        }
        if (step == DE_ROL_LE_FLOOR_MINE_ARMED_STEP_DONE) {
            transition_enemy_state(DE_ROL_LE_MINE_STATE_EXPLODE);
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        switch (step) {
        case DE_ROL_LE_FLOOR_MINE_ARMED_STEP_OPEN_SPIKES:
            spike_angle = spike_angle + 0x280;
            if (spike_angle >= ANGLE_DEGREES(80)) {
                spike_angle = ANGLE_DEGREES(80);
                step = DE_ROL_LE_FLOOR_MINE_ARMED_STEP_COUNTDOWN;
                return;
            }
            break;
        case DE_ROL_LE_FLOOR_MINE_ARMED_STEP_COUNTDOWN:
            timer = timer - 1;
            if (timer <= 0) {
                step = DE_ROL_LE_FLOOR_MINE_ARMED_STEP_DONE;
            }
            set_state_by_distance(timer);
            update_pulse_state();
            break;
        }
        break;
    }
}

TBoss2TargetMine::TBoss2TargetMine(TObject *parent, u16 entity_id, s32 set_index)
    : TBoss2Mine(parent, entity_id, set_index, 1) {
    owner = NULL;
    slot = 0;
    owner_offset.x = 0.0f;
    owner_offset.y = 0.0f;
    owner_offset.z = 0.0f;
    direction.x = 0.0f;
    direction.y = 0.0f;
    direction.z = 0.0f;
}

TBoss2TargetMine::~TBoss2TargetMine() {}

void TBoss2TargetMine::update_body_colliders() {
    bodies->offset.y = 1.0f + (body_center.y - position.y);
}

void TBoss2TargetMine::move_mine() {
    if (owner->is_alive()) {
        VecCopy(&target_pos, &owner->position);
        vec3_add_to(&target_pos, &owner_offset);
        target_pos.y += 17.0f;
    }
}

void TBoss2TargetMine::init_launch(Vec *pos, TObjBase *owner, s32 slot) {
    s32 angle;
    s32 heading;
    this->mine_flags |= DE_ROL_LE_MINE_FLAG_LAUNCH_REQUESTED;
    VecCopy(&this->body_center, pos);
    this->owner = owner;
    angle = slot * ANGLE_DEGREES(120);
    this->slot = slot;
    this->owner_offset.x = 20.0f * sin_table_lookup(angle);
    this->owner_offset.y = 0.0f;
    this->owner_offset.z = 20.0f * cos_table_lookup(angle);
    if (slot == 0) {
        heading = ANGLE_DEGREES(180);
    } else if (slot == 1) {
        heading = 0x6800;
    } else {
        heading = 0x9800;
    }
    this->direction.x = sin_table_lookup(heading);
    this->direction.y = 0.0f;
    this->direction.z = cos_table_lookup(heading);
    this->rotation.y = heading;
    this->target_pos.x = 0.0f;
    this->target_pos.y = 0.0f;
    this->target_pos.z = 0.0f;
    this->move_mine();
    this->rotation.x = ANGLE_DEGREES(90);
    VecCopy(&this->position, &this->body_center);
    this->spike_angle = 0;
    this->hp = this->hpmax;
    this->actorFlags &= ~(ACTOR_FLAG_HIT | ACTOR_FLAG_DEAD);
}

void TBoss2TargetMine::state_launch(s32 reason) {
    Vec to_target;
    f32 t;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        set_intangible();
        mine_flags &= ~(DE_ROL_LE_MINE_FLAG_HIDDEN | DE_ROL_LE_MINE_FLAG_ON_GROUND | DE_ROL_LE_MINE_FLAG_FLASHING);
        spike_angle = 0;
        rotation.x = ANGLE_DEGREES(90);
        rotation.z = 0;
        step = DE_ROL_LE_TARGET_MINE_LAUNCH_STEP_OPEN_SPIKES;
        timer = 0;
        launch_speed = 8.0f;
        homing_weight = 0.0f;
        break;
    case ENEMY_STATE_DECIDE:
        if (step == DE_ROL_LE_TARGET_MINE_LAUNCH_STEP_DONE) {
            transition_enemy_state(DE_ROL_LE_MINE_STATE_ARMED);
        }
        break;
    case ENEMY_STATE_UPDATE:
        switch (step) {
        case DE_ROL_LE_TARGET_MINE_LAUNCH_STEP_FLY_UNUSED:
            timer++;
            if (timer >= 15) {
                step = DE_ROL_LE_TARGET_MINE_LAUNCH_STEP_OPEN_SPIKES;
                play_sound_effect(0x4003A804, &body_center, 0, 0);
            }
            body_center.x = __fmadds(direction.x, launch_speed, body_center.x);
            body_center.z = __fmadds(direction.z, launch_speed, body_center.z);
            break;
        case DE_ROL_LE_TARGET_MINE_LAUNCH_STEP_OPEN_SPIKES:
            spike_angle += 0x400;
            if (spike_angle >= ANGLE_DEGREES(80)) {
                spike_angle = ANGLE_DEGREES(80);
                step = DE_ROL_LE_TARGET_MINE_LAUNCH_STEP_HOME_IN;
            }
            body_center.x = __fmadds(direction.x, launch_speed, body_center.x);
            body_center.z = __fmadds(direction.z, launch_speed, body_center.z);
            break;
        case DE_ROL_LE_TARGET_MINE_LAUNCH_STEP_HOME_IN:
            rotation.x -= 0x600;
            if (rotation.x < 0) {
                rotation.x = 0;
            }
            rotation.z += 2560.0f;
            launch_speed -= 0.2f;
            if (launch_speed <= 3.0f) {
                launch_speed = 3.0f;
            }
            move_mine();
            VecCopy(&to_target, &target_pos);
            subtract_vector(&to_target, &body_center);
            if (normalize_vector_safe(&to_target) <= 4.5f) {
                step = DE_ROL_LE_TARGET_MINE_LAUNCH_STEP_DONE;
            }
            homing_weight += 0.05f;
            if (homing_weight > 3.0f) {
                homing_weight = 3.0f;
            }
            t = homing_weight / launch_speed;
            direction.x = __fmadds(to_target.x, t, direction.x);
            direction.y = __fmadds(to_target.y, t, direction.y);
            direction.z = __fmadds(to_target.z, t, direction.z);
            normalize_vector_safe(&direction);
            body_center.x = __fmadds(direction.x, launch_speed, body_center.x);
            body_center.y = __fmadds(direction.y, launch_speed, body_center.y);
            body_center.z = __fmadds(direction.z, launch_speed, body_center.z);
            break;
        }
        update_move_flag();
        break;
    case ENEMY_STATE_LEAVE:
        break;
    }
}

void TBoss2TargetMine::state_armed(s32 reason) {
    Vec to_target;
    f32 s;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        clear_intangible();
        mine_flags &= ~(DE_ROL_LE_MINE_FLAG_HIDDEN | DE_ROL_LE_MINE_FLAG_FLASHING);
        mine_flags |= DE_ROL_LE_MINE_FLAG_ON_GROUND;
        rotation.x = 0;
        flash_level = 0;
        step = DE_ROL_LE_TARGET_MINE_ARMED_STEP_COUNTDOWN;
        timer = (s32)(60.0f * calc_elapsed_scaled()) + 240;
        init_params(30, 0.25f);
        break;
    case ENEMY_STATE_DECIDE:
        if (mine_flags & DE_ROL_LE_MINE_FLAG_LAUNCH_REQUESTED) {
            mine_flags &= ~DE_ROL_LE_MINE_FLAG_LAUNCH_REQUESTED;
            transition_enemy_state(DE_ROL_LE_MINE_STATE_LAUNCH);
        }
        if (step == DE_ROL_LE_TARGET_MINE_ARMED_STEP_DONE) {
            transition_enemy_state(DE_ROL_LE_MINE_STATE_EXPLODE);
        }
        break;
    case ENEMY_STATE_UPDATE:
        timer--;
        if (timer <= 0) {
            step = DE_ROL_LE_TARGET_MINE_ARMED_STEP_DONE;
        }
        rotation.z += 2560.0f;
        move_mine();
        VecCopy(&to_target, &target_pos);
        subtract_vector(&to_target, &body_center);
        s = normalize_vector_xz(&to_target);
        s *= 0.75f;
        if (s < 0.2f) {
            VecCopy(&body_center, &target_pos);
        } else {
            if (s > 4.0f) {
                s = 4.0f;
            }
            body_center.x = __fmadds(to_target.x, s, body_center.x);
            body_center.y = target_pos.y;
            body_center.z = __fmadds(to_target.z, s, body_center.z);
        }
        set_state_by_distance(timer);
        update_pulse_state();
        position.x = body_center.x;
        position.z = body_center.z;
        check_collisions();
        body_center.x = position.x;
        body_center.z = position.z;
        update_move_flag();
        break;
    case ENEMY_STATE_LEAVE:
        break;
    }
}
