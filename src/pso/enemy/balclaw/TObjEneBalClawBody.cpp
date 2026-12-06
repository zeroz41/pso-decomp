#include "pso/enemy/EnemyPlacement.h"
#include "pso/system/SoundEffect.h"
#include "pso/enemy/EnemyMovement.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/npc/NpcAnimationBinding.h"
#include "pso/system/AreaSound.h"
#include "pso/object/base/TObjChara.h"
#include "pso/enemy/balclaw/TObjEneBalClawBody.h"
#include "pso/enemy/balclaw/TObjEneBalClawClaw.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/network/TLobby.h"
#include <ginja/TextureState.h>
#include "pso/player/PlayerAttackParams.h"
#include "pso/player/TObjPlayer.h"
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/BmlResource.h"
#include "pso/system/vector.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/render/NinjaUtil.h"
#include "pso/object/TObjControl.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include <ginja/MatrixReflect.h>
#include "pso/system/SoundEffect.h"
#include <ginja/MatrixTransforms.h>
#include <ginja/DebugFont.h>
#include <ginja/ProjectedStripDraw.h>
#include <ginja/MatrixStack.h>
#include <ginja/MatrixVector.h>
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include <ginja/MatrixOps.h>
#include "pso/npc/TargetPlayerLookup.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include <ginja/MatrixStack.h>
#include "pso/render/model_render_state.h"
#include "pso/player/PlayerCommands.h"
#include "pso/object/base/TObjBase.h"
#include "pso/object/TDeadSpot.h"
#include "AngleUnits.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "pso/enemy/EnemyRtIndex.h"
#include "pso/object/base/AttackKind.h"

static const char balclaw_body_class_name_text[] = "TObjEneBalClawBody";

// The body's actions (TObjMotion::action_table, installed by the ctor).
TObjMotionAction balclaw_body_actions[12] = {
    { MOTION_MODE_LOOP, 0, 9, 0.8f, 0 },    { MOTION_MODE_LOOP, 1, 9, 0.8f, 0x1 },
    { MOTION_MODE_CHAIN, 0, 6, 0.5f, 0x4 }, { MOTION_MODE_CHAIN, 0, 7, 0.6f, 0x8 },
    { MOTION_MODE_ONCE, 4, 8, 0.5f, 0x10 }, { MOTION_MODE_LOOP, 5, 5, 0.8f, 0 },
    { MOTION_MODE_LOOP, 5, 5, 0.8f, 0x1 },  { MOTION_MODE_CHAIN, 5, 0, 0.6f, 0x4 },
    { MOTION_MODE_CHAIN, 5, 2, 0.7f, 0x8 }, { MOTION_MODE_ONCE, 5, 3, 0.6f, 0x10 },
    { MOTION_MODE_CHAIN, 5, 4, 0.5f, 0x1 }, { MOTION_MODE_CHAIN, 5, 1, 0.6f, 0x1 },
};

// Movement rows; TObjEnemy::movementParameters points at one.
EnemyMoveParams balclaw_body_movement[2] = {
    { 150.0f, 0.5555555f, 0x400, { 0x1E0000, 0, 1, 0 } },
    { 150.0f, 0.5555555f, 0x400, { 0x1E0000, 0, 1, 0 } },
};

// The body's one collision sphere (init_collision_body_parts in the ctor).
CollisionBody balclaw_body_collision = { { 0.0f, 18.0f, 0.0f },
                                         5.0f,
                                         0.0f,
                                         COLLISION_SHAPE_SPHERE,
                                         COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY,
                                         { 0.0f, 0.0f, 0.0f },
                                         0.0f };

player_stats *balclaw_body_base_params[2];
AttackParams *balclaw_body_attack_params[2];
ActorParamBlock *balclaw_body_resistance_params[2];
BalClawBehaviorParams *balclaw_body_behavior_params[2];
const char *balclaw_body_class_name = balclaw_body_class_name_text;

// int_params[0] is the hp percent at which the body turns on its target (update_damage).
s32 TObjEneBalClawBody::get_int_parameter(s32 i) {
    return balclaw_body_behavior_params[variant]->int_params[i];
}

int TObjEneBalClawBody::is_form_1() {
    return (behavior_flags >> 24) & 0x1;
}

void TObjEneBalClaw::set_attack_distance_flag() {
    this->behavior_flags |= 0x10000;
}

// Picks this part's model and texture list (index into the Bal Claw BML models).
void TObjEneBalClaw::set_model(s32 i) {
    model = balclaw_bml_resource->models[i].model;
    texlist = balclaw_bml_resource->models[i].texlist;
}

TObjEneBalClawBody::TObjEneBalClawBody(TObject *parent, EnemyPlacement *set_data) : TObjEneBalClaw(parent) {
    s32 i;
    m_name = balclaw_body_class_name;
    apply_set_data(set_data);
    VecCopy(&move_origin, (const Vec *)(VecCopy(&move_destination, (const Vec *)(&position))));
    motion_list = balclaw_bml_resource->motions;
    action_table = balclaw_body_actions;
    set_action_table(action_table);
    init_collision_body_parts(this, &balclaw_body_collision, 1);
    requested_action = 0;
    set_animation(requested_action);
    set_requested_action(requested_action);
    hp = hpmax;
    tp = tpmax;
    referenceHp = hp;
    update_prev_position();
    initialize_enemy_photon_effect(this);
    wobble_angle = 0;
    wobble_offset = 0.0f;
    clear_attack_flag();
    if (set_data->wave != 0) {
        start_appear();
    }
    hover_height_min = 25.0f;
    hover_height_max = 40.0f;
    hover_height = hover_height_min;
    child_count = 4;
    for (i = 0; i < ARRAY_COUNT(child_ids); i++) {
        child_ids[i] = NO_ENTITY_ID;
    }
    this->set_form(1);
    bind_enemy_combat_stats(balclaw_body_base_params[0], balclaw_body_attack_params[0],
                            balclaw_body_resistance_params[0]);
    effects[0] = NULL;
    effects[1] = NULL;
    effects[2] = NULL;
    effects[3] = NULL;
    clear_lobby_object_state();
}

TObjEneBalClawBody::~TObjEneBalClawBody() {
    s32 i;
    TObject *child;
    free_collision_body_parts(this);
    if (effects[0] != NULL) {
        effects[0]->queue_destruction();
    }
    if (effects[1] != NULL) {
        effects[1]->queue_destruction();
    }
    if (effects[2] != NULL) {
        effects[2]->queue_destruction();
    }
    if (effects[3] != NULL) {
        effects[3]->queue_destruction();
    }
    if (is_form_1()) {
        for (i = 0; i < child_count; i++) {
            child = find_entity_by_id(child_ids[i]);
            if (child != NULL) {
                child->queue_destruction();
            }
        }
    }
}

void *TObjEneBalClawBody::create(EnemyPlacement *set_data) {
    TObjControl *control = new TObjControl(tl_04);
    return new TObjEneBalClawBody(control, set_data);
}

void TObjEneBalClawBody::run_task() {
    scroll_part_uvs();
    if (check_demo_mode() == 1) {
        load_params();
        run_demo_task();
        return;
    }
    if ((behavior_flags & 0x02000000) && !is_form_1()) {
        update_if_active(BALCLAW_MODE_ATTACK);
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
    update_state();
    update_wobble();
    update_claw_angle();
    VecCopy(&body_center, &position);
    body_center.y += hover_height + wobble_offset;
    bodies->offset.y = hover_height + wobble_offset;
    submit_cursor_candidate(this, -1);
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
}

void TObjEneBalClawBody::update_state() {
    switch (mode) {
    case BALCLAW_MODE_WAIT:
        update_wait();
        return;
    case BALCLAW_MODE_CHASE:
        this->update_chase();
        return;
    case BALCLAW_MODE_ATTACK:
        this->update_attack();
        return;
    case BALCLAW_BODY_MODE_COMBINED_ATTACK:
        this->update_combined_attack();
        return;
    case BALCLAW_MODE_DAMAGE:
        this->update_damage();
        return;
    case BALCLAW_MODE_DEATH:
        this->run_death_sequence();
        return;
    case BALCLAW_MODE_APPEAR:
        this->update_appear();
        return;
    case BALCLAW_BODY_MODE_COMBINE:
        this->update_combine();
        return;
    case BALCLAW_BODY_MODE_SPLIT:
        this->update_split();
        return;
    case BALCLAW_MODE_RETREAT:
        this->update_retreat();
        return;
    case BALCLAW_MODE_RETURN_HOME:
        this->update_return_home();
        break;
    }
}

void TObjEneBalClawBody::update_attack_distance_state() {
    f32 d;
    s32 old;
    if (mode != BALCLAW_MODE_WAIT && mode != BALCLAW_MODE_RETURN_HOME) {
        form_timer++;
    }
    if (is_form_1()) {
        switch (mode) {
        case BALCLAW_MODE_WAIT:
        case BALCLAW_MODE_CHASE:
            if (form_timer > 1800 || melee_hit_count >= 2) {
                update_if_active(BALCLAW_BODY_MODE_SPLIT);
                return;
            }
            break;
        }
        if (is_actor_cadence_frame(30)) {
            find_target_in_range(250.0f);
        }
        switch (mode) {
        case BALCLAW_MODE_WAIT:
        case BALCLAW_MODE_RETURN_HOME:
            if (target != NULL) {
                update_if_active(BALCLAW_MODE_CHASE);
                range_band = BALCLAW_RANGE_FAR;
            } else {
                return_home_or_idle();
            }
            break;
        case BALCLAW_MODE_CHASE:
            if (target != NULL) {
                d = xz_distance_squared(&((TObjChara *)target)->position, &position);
                old = range_band;
                switch (old) {
                case BALCLAW_RANGE_NEAR:
                    if (d > 3600.0f) {
                        range_band = BALCLAW_RANGE_MID;
                    }
                    break;
                case BALCLAW_RANGE_MID:
                    if (d < 1600.0f) {
                        range_band = BALCLAW_RANGE_NEAR;
                    } else if (d > 14400.0f) {
                        range_band = BALCLAW_RANGE_FAR;
                    }
                    break;
                case BALCLAW_RANGE_FAR:
                    if (d < 10000.0f) {
                        range_band = BALCLAW_RANGE_MID;
                    }
                    break;
                }
                if (old != range_band) {
                    switch (range_band) {
                    case BALCLAW_RANGE_NEAR:
                        update_if_active(BALCLAW_BODY_MODE_COMBINED_ATTACK);
                        break;
                    case BALCLAW_RANGE_MID:
                        clear_attack_flag();
                        break;
                    case BALCLAW_RANGE_FAR:
                        set_attack_distance_flag();
                        break;
                    }
                }
            } else {
                update_if_active(BALCLAW_MODE_RETURN_HOME);
            }
            break;
        }
    } else {
        if (is_actor_cadence_frame(30) && mode != BALCLAW_MODE_ATTACK) {
            find_target_in_range(250.0f);
        }
        switch (mode) {
        case BALCLAW_MODE_WAIT:
            if (is_actor_cadence_frame(30) && target == NULL) {
                update_if_active(BALCLAW_BODY_MODE_COMBINE);
                return;
            }
            break;
        case BALCLAW_MODE_CHASE:
        case BALCLAW_MODE_RETREAT:
            if (form_timer > 1800) {
                update_if_active(BALCLAW_BODY_MODE_COMBINE);
                return;
            }
            break;
        }
        switch (mode) {
        case BALCLAW_MODE_WAIT:
        case BALCLAW_MODE_RETURN_HOME:
            if (target != NULL) {
                update_if_active(BALCLAW_MODE_RETREAT);
            } else {
                return_home_or_idle();
            }
            break;
        case BALCLAW_MODE_CHASE:
            if (target == NULL) {
                update_if_active(BALCLAW_MODE_RETURN_HOME);
            }
            break;
        }
    }
}

void TObjEneBalClawBody::run_demo_task() {}

void TObjEneBalClawBody::update_chase() {
    s16 v;
    switch (this->state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        this->actorFlags &= ~(ACTOR_FLAG_ATTACK_MISSED | ACTOR_FLAG_INVULNERABLE);
        this->clear_flags_30();
        v = 6;
        if (this->behavior_flags & 0x01000000) {
            v = 1;
        }
        this->requested_action = v;
        this->state = ENEMY_CUSTOM_STATE_RUN;
        if (this->target != NULL) {
            VecCopy(&this->move_destination, &((TObjChara *)this->target)->body_center);
        }
        break;
    case ENEMY_CUSTOM_STATE_RUN:
        if (this->target == NULL) {
            this->reset_enemy_state();
            break;
        }
        play_persistent_sound(0x4003B235, this, &this->position, 0, 0);
        this->velocity.y = 0.0f;
        {
            update_enemy_wander_move(this, ((TObjChara *)this->target)->body_center, 1,
                                     this->movementParameters->move_speed);
        }
        this->turn_toward_direction(this->movementParameters->turn_speed, &this->velocity);
        this->advance_animation();
        apply_actor_gravity(this, NULL, 0.0f);
        this->update_collisions();
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    }
}

void TObjEneBalClawBody::update_damage() {
    s32 next_mode;
    s32 percent;
    switch (this->state) {
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    case ENEMY_CUSTOM_STATE_ENTER:
        this->actorFlags &= ~0x200000;
        this->requested_action = this->is_form_1() ? 3 : 8;
        this->state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN: {
        this->advance_animation();
        this->velocity.y = 0.0f;
        Vec v = this->body_center;
        v.x += this->velocity.x;
        v.z += this->velocity.z;
        if (check_path_obstructed(this, &v) == 0) {
            move_with_wall_slide(this);
        } else {
            this->velocity.x = this->velocity.z = 0.0f;
        }
        this->velocity.x *= 0.9f;
        this->velocity.z *= 0.9f;
        apply_actor_gravity(this, NULL, 0.0f);
        this->update_collisions();
        if (this->action_flags != 8U) {
            next_mode = BALCLAW_MODE_WAIT;
            this->referenceHp = this->hp;
            this->actorFlags &= ~ACTOR_FLAG_HIT;
            this->behavior_flags &= ~1;
            if (!this->is_form_1()) {
                percent = this->get_int_parameter(0);
                if (percent <= 0) {
                    percent = 10;
                }
                if (this->hp <= (this->hpmax * percent) / 100) {
                    if (!(this->behavior_flags & 0x02000000)) {
                        this->targetId = this->attacker_id;
                        this->behavior_flags |= 0x02000000;
                    }
                    next_mode = BALCLAW_MODE_ATTACK;
                }
            }
            this->update_if_active(next_mode);
        }
        break;
    }
    }
}

void TObjEneBalClawBody::run_death_sequence() {
    s32 i;
    TObjEnemy *claw;
    switch (this->state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        refresh_lobby_state();
        this->behavior_flags &= ~0x20000;
        if (this->is_form_1()) {
            this->requested_action = 4;
            this->state = BALCLAW_DEATH_SEQUENCE_STEP_FALL_DOWN;
            for (i = 0; i < this->child_count; i++) {
                claw = (TObjEnemy *)find_entity_by_id(this->child_ids[i]);
                if (claw != NULL) {
                    claw->send_entity_set_flags();
                    claw->queue_destruction();
                }
            }
        } else {
            this->requested_action = 9;
            this->velocity.y = this->hover_height / 11.666666f;
            this->state = BALCLAW_DEATH_SEQUENCE_STEP_DESCEND;
        }
        play_sound_effect(0x4003AD37, reinterpret_cast<const Vec *>((u8 *)&this->position), 0, 0);
        break;
    case BALCLAW_DEATH_SEQUENCE_STEP_FALL_DOWN:
        this->advance_animation();
        if (this->frame >= 20.0f) {
            this->state = BALCLAW_DEATH_SEQUENCE_STEP_START_FADE;
        }
        break;
    case BALCLAW_DEATH_SEQUENCE_STEP_DESCEND:
        this->advance_animation();
        if (this->frame >= 10.0f) {
            this->hover_height -= this->velocity.y;
            if (this->hover_height <= 0.0f) {
                this->hover_height = 0.0f;
                this->state = BALCLAW_DEATH_SEQUENCE_STEP_START_FADE;
            }
        }
        break;
    case BALCLAW_DEATH_SEQUENCE_STEP_START_FADE:
        this->fade.start_fade_out();
        create_particle_emitter_pair(&this->body_center);
        this->behavior_flags |= 4;
        this->state = BALCLAW_DEATH_SEQUENCE_STEP_FADE_OUT;
    case BALCLAW_DEATH_SEQUENCE_STEP_FADE_OUT:
        this->advance_animation();
        if ((&this->fade)->decay_value_toward_floor() == 1) {
            spawn_dead_spot_kind0_scale7_5(&this->position, 0);
            this->send_entity_set_flags();
            this->queue_destruction();
        }
        break;
    }
}

void TObjEneBalClawBody::update_attack() {
    switch (this->state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        if (this->is_form_1()) {
            this->reset_enemy_state();
            return;
        }
        if (this->attacker_id < FIRST_ENEMY_ID) {
            this->targetId = this->attacker_id;
            this->target = static_cast<TObjChara *>(find_active_entity_by_id(this->targetId));
            if (this->target != NULL &&
                (((TObjChara *)this->target)->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_INVULNERABLE))) {
                this->targetId = NO_ENTITY_ID;
                this->target = NULL;
            }
        } else {
            this->find_target_in_range(250.0f);
        }
        if (this->targetId != NO_ENTITY_ID) {
            this->behavior_flags &= ~0x20000;
            this->requested_action = 6;
            this->state = BALCLAW_ATTACK_STEP_APPROACH;
        } else {
            this->run_idle_action();
        }
        break;
    case BALCLAW_ATTACK_STEP_APPROACH:
        if (this->target == NULL) {
            this->reset_enemy_state();
        } else {
            this->velocity.y = 0.0f;
            calc_velocity_toward_destination(this, this->body_center, ((TObjChara *)this->target)->body_center, 0.7f);
            {
                Vec n1 = this->body_center;
                n1.x += this->velocity.x;
                n1.z += this->velocity.z;
                if (check_path_obstructed(this, &n1) == 0) {
                    move_with_wall_slide(this);
                }
            }
            this->turn_toward_direction(this->movementParameters->turn_speed, &this->velocity);
            this->target_distance_sq =
                xz_distance_squared(&this->body_center, &((TObjChara *)this->target)->body_center);
            if (this->target_distance_sq <=
                this->attack_params->get_attack_range() * this->attack_params->get_attack_range()) {
                this->requested_action = 7;
                this->state = BALCLAW_ATTACK_STEP_STRIKE;
                this->effects[2] = (TParticleCtrl *)spawn_particle_effect_with_rotation(
                    &this->body_center, &this->attack_effect_angle, 299, 2);
                this->effects[2]->enable();
                this->effects[3] = (TParticleCtrl *)spawn_particle_effect_with_rotation(
                    &this->body_center, &this->attack_effect_angle, 300, 2);
                this->effects[3]->enable();
            }
        }
        break;
    case BALCLAW_ATTACK_STEP_STRIKE:
        push_matrix_from(identity_matrix);
        post_translate_matrix(&this->body_center.x);
        rotate_matrix_y(0, this->rotation.y);
        this->calc_joint_matrices(this->frame);
        pop_matrix();
        this->get_anim_node_position(8, &this->attack_effect_position);
        this->attack_effect_angle.x = 0;
        this->attack_effect_angle.y = this->rotation.y + ANGLE_DEGREES(90);
        this->attack_effect_angle.z = -ANGLE_DEGREES(90);
        if (this->frame >= 9.0f && this->frame < 17.0f) {
            this->effects[2]->set_position(&this->attack_effect_position);
            this->effects[2]->set_direction(&this->attack_effect_angle);
        } else {
            this->effects[2]->enable();
        }
        if (this->frame >= 12.0f && this->frame < 17.0f) {
            this->effects[3]->set_position(&this->attack_effect_position);
            this->effects[3]->set_direction(&this->attack_effect_angle);
        } else {
            this->effects[3]->enable();
        }
        this->velocity.y = 0.0f;
        calc_velocity_toward_destination(this, this->body_center, ((TObjChara *)this->target)->body_center, 0.7f);
        {
            Vec n2 = this->body_center;
            n2.x += this->velocity.x;
            n2.z += this->velocity.z;
            if (check_path_obstructed(this, &n2) == 0) {
                move_with_wall_slide(this);
            }
        }
        this->turn_toward_direction(this->movementParameters->turn_speed, &this->velocity);
        if (this->is_passing_frame(10.0f)) {
            play_sound_effect(0x4003B034, &this->position, 0, 0);
            if (((TObjChara *)this->target)->select_melee_contact_body(this, 1.0f) != 0) {
                ((TObjChara *)this->target)->receive_physical_attack(this, 1.0f);
                ((TObjChara *)this->target)->apply_knockback_from_attacker(this, 3.0f);
                if (!(((TObjChara *)this->target)->actorFlags & ACTOR_FLAG_DEAD) &&
                    ((TObjChara *)(this->target))->get_actor_hp() > 0) {
                    send_6x2F_change_player_hp(this->entity_id, this->targetId, 1);
                }
            }
        }
        if (this->action_flags != 4) {
            this->set_actor_flags(ACTOR_FLAG_DEAD);
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        if (this->effects[2] != NULL) {
            this->effects[2]->queue_destruction();
            this->effects[2] = NULL;
        }
        if (this->effects[3] != NULL) {
            this->effects[3]->queue_destruction();
            this->effects[3] = NULL;
        }
        this->behavior_flags |= 0x20000;
        break;
    }
    this->advance_animation();
    apply_actor_gravity(this, NULL, 0.0f);
    this->check_object_collisions();
    check_enemy_body_collisions(this);
}

void TObjEneBalClawBody::update_combined_attack() {
    switch (this->state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        if (!this->is_form_1()) {
            this->reset_enemy_state();
            return;
        }
        this->find_target_in_range(250.0f);
        if (this->targetId != NO_ENTITY_ID) {
            this->requested_action = 1;
            this->state = BALCLAW_COMBINED_ATTACK_STEP_APPROACH;
            if (select_enemy_destination(this, this->body_center, 1) != 0) {
                copy_position_if_valid(this, this->body_center);
            }
        } else {
            this->reset_enemy_state();
        }
        break;
    case BALCLAW_COMBINED_ATTACK_STEP_APPROACH:
        if (this->target == NULL) {
            this->reset_enemy_state();
        } else {
            this->velocity.y = 0.0f;
            calc_velocity_toward_destination(this, this->body_center, ((TObjChara *)this->target)->body_center, 0.7f);
            {
                Vec n1 = this->body_center;
                n1.x += this->velocity.x;
                n1.z += this->velocity.z;
                if (check_path_obstructed(this, &n1) == 0) {
                    move_with_wall_slide(this);
                }
            }
            this->turn_toward_direction(this->movementParameters->turn_speed, &this->velocity);
            this->target_distance_sq =
                xz_distance_squared(&this->body_center, &((TObjChara *)this->target)->body_center);
            if (this->target_distance_sq <=
                this->attack_params->get_attack_range() * this->attack_params->get_attack_range()) {
                this->requested_action = 2;
                this->state = BALCLAW_COMBINED_ATTACK_STEP_STRIKE;
                play_sound_effect(0x4003B033, &this->position, 0, 0);
            }
        }
        break;
    case BALCLAW_COMBINED_ATTACK_STEP_STRIKE:
        if (this->target == NULL) {
            this->reset_enemy_state();
        } else {
            this->velocity.y = 0.0f;
            calc_velocity_toward_destination(this, this->body_center, ((TObjChara *)this->target)->body_center, 0.7f);
            move_with_wall_slide(this);
            {
                Vec n2 = this->body_center;
                n2.x += this->velocity.x;
                n2.z += this->velocity.z;
                if (check_path_obstructed(this, &n2) == 0) {
                    move_with_wall_slide(this);
                }
            }
            if (this->is_passing_frame(10.0f)) {
                if (((TObjChara *)this->target)->select_melee_contact_body(this, 1.0f) != 0) {
                    if (this->random_ratio() <= 0.1f) {
                        DirectAttackPayload q = { ATTACK_KIND_POISON, 0.0f };
                        ((TObjChara *)this->target)->receive_direct_attack(this, q, 0, -1, -1);
                    }
                    ((TObjChara *)this->target)->receive_physical_attack(this, 1.0f);
                    ((TObjChara *)this->target)->apply_knockback_from_attacker(this, 3.0f);
                }
                this->melee_hit_count++;
            }
            if (this->action_flags != 4) {
                this->reset_enemy_state();
            }
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    }
    this->advance_animation();
    apply_actor_gravity(this, NULL, 0.0f);
    this->update_collisions();
}

// Shows the arm models of the first count claw slots and hides the rest.
void TObjEneBalClawBody::show_claw_arms(s32 count) {
    s32 i;
    s32 j;
    NJS_OBJECT *e;
    for (i = 0; i < count; i++) {
        for (j = 0; (e = balclaw_arm_part_models[i][j]) != NULL; j++) {
            e->evalflags &= ~NJD_EVAL_HIDE;
        }
    }
    for (; i < ARRAY_COUNT(balclaw_arm_part_models); i++) {
        for (j = 0; (e = balclaw_arm_part_models[i][j]) != NULL; j++) {
            e->evalflags |= NJD_EVAL_HIDE;
        }
    }
}

void TObjEneBalClawBody::update_appear() {
    s32 cleared;
    s32 flags;
    switch (this->state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        this->behavior_flags |= 4;
        this->actorFlags |= ACTOR_FLAG_INVULNERABLE;
        this->requested_action = (this->behavior_flags & 0x01000000) ? 0 : 5;
        play_area_se_with_particle(&this->position);
        this->fade.start_fade_in();
        this->state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        this->advance_animation();
        apply_actor_gravity(this, NULL, 0.0f);
        if ((&this->fade)->advance_toward_max() == 1) {
            flags = this->behavior_flags;
            cleared = flags & ~5;
            this->behavior_flags = cleared;
            this->state = ENEMY_CUSTOM_STATE_LEAVE;
            this->reset_enemy_state();
        }
        return;
    case ENEMY_CUSTOM_STATE_LEAVE:
        this->behavior_flags &= ~5;
        this->actorFlags &= ~ACTOR_FLAG_INVULNERABLE;
        break;
    }
}

void TObjEneBalClawBody::update_wait() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        actorFlags |= ACTOR_FLAG_UNTARGETABLE;
        requested_action = (behavior_flags & 0x01000000) ? 0 : 5;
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

#pragma push
#pragma opt_propagation off

void TObjEneBalClawBody::set_form(s32 form) {
    Vec a;
    Vec b;
    s32 angA;
    s32 angB;
    s32 i;
    s32 id;
    s32 id2;
    s32 n;
    s32 k;
    TObjChara *ent;
    s32 j;
    if (form == 1) {
        this->behavior_flags |= 0x01000000;
        this->set_param(RT_INDEX_BULCLAW);
        this->requested_action = 0;
        this->set_model(1);
        this->melee_hit_count = 0;
        this->clear_all_status_effects();
    } else {
        this->behavior_flags &= ~0x01000000;
        this->set_param(RT_INDEX_BULK);
        this->requested_action = 5;
        this->set_model(0);
        this->clear_all_status_effects();
        if (!(this->behavior_flags & 0x40000)) {
            this->hp = this->hp / (this->child_count + 1);
            if (this->hp <= 0) {
                this->hp = 1;
            }
            this->referenceHp = this->hp;
            if (this->set_entry != NULL) {
                this->behavior_flags |= 0x40000;
                for (i = 0; i < 4; i++) {
                    id = this->entity_id + i;
                    id2 = this->set_index + i;
                    id++;
                    id2++;
                    this->calc_slot_offset_position(i, &a, &angA);
                    TObjEneBalClawClaw::create_from_body(this, id, id2, &a, angA, this->hp);
                }
            }
        } else {
            n = 0;
            for (k = 0; k < this->child_count; k++) {
                ent = get_enemy_entity(this->child_ids[k]);
                if (ent != NULL) {
                    this->calc_slot_offset_position(k, &b, &angB);
                    ((TObjEneBalClawClaw *)ent)->detach_at(&b, angB, this->hp);
                    n++;
                }
            }
            if (n > 0) {
                this->hp = this->hp / (n + 1);
                for (j = 0; j < this->child_count; j++) {
                    if ((ent = get_enemy_entity(this->child_ids[j])) != NULL) {
                        ent->set_hp_clamped(this->hp);
                    }
                }
            }
        }
        this->child_count = 0;
    }
    this->set_requested_action(this->requested_action);
    this->movementParameters = &balclaw_body_movement[form];
    this->load_params();
    this->variant = form;
    this->form_timer = 0;
}

#pragma pop

void TObjEneBalClawBody::render() {
    s32 shadow;
    s32 detail;
    s32 visible;

    if (!(actorFlags & ACTOR_FLAG_HIDDEN)) {
        saved_model_render_flags = model_render_flags;
        detail = classify_actor_view_detail(150.0f, 400.0f, 30.0f);
        if (detail != 0) {
            shadow = 1;
            set_texture_list(texlist);
            select_actor_lighting(this);
            toggle_particle_effect();
            push_matrix();
            model_render_flags &= 0xFFFFFBFF;
            if (check_demo_mode() == 1) {
                show_claw_arms(4);
                post_translate_matrix(&position.x);
                rotate_matrix_x(0, rotation.x);
                rotate_matrix_y(0, rotation.y);
                draw_chunk_object(model);
            } else {
                show_claw_arms(child_count);
                translate_matrix(0, 0.0f, hover_height + wobble_offset, 0.0f);
                post_translate_matrix(&position.x);
                rotate_matrix_x(0, rotation.x);
                rotate_matrix_y(0, rotation.y);
                if (behavior_flags & 4) {
                    if ((&fade)->has_visible_opacity()) {
                        (&fade)->set_flags_and_apply_damage_color();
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
                        (&fade)->clear_flag_and_notify();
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
            model_render_flags = saved_model_render_flags;
            render_scaled(shadow);
        }
    }
}

void TObjEneBalClawBody::run_attack_action() {
    update_if_active(is_form_1() ? BALCLAW_BODY_MODE_COMBINED_ATTACK : BALCLAW_MODE_ATTACK);
}

void TObjEneBalClawBody::update_combine() {
    s32 all;
    s32 cnt;
    TObjEneBalClawClaw *claw;
    f32 lim;
    switch (this->state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        if (this->is_form_1()) {
            this->reset_enemy_state();
            return;
        }
        this->form_timer = 0;
        if (this->summon_claws() == 0) {
            this->reset_enemy_state();
            return;
        }
        this->behavior_flags |= 1;
        this->behavior_flags &= ~0x04020000;
        this->state_timer = 600;
        this->state = BALCLAW_COMBINE_STEP_GATHER;
        this->requested_action = 5;
        this->effects[0] = create_particle_emitter(&this->body_center, 296);
        break;
    case BALCLAW_COMBINE_STEP_GATHER:
        this->effects[0]->set_position(&this->body_center);
        this->advance_animation();
        apply_actor_gravity(this, NULL, 0.0f);
        all = 1;
        cnt = 0;
        lim = 225.0f;
        for (s32 i = 0; i < this->child_count; i++) {
            claw = (TObjEneBalClawClaw *)find_entity_by_id(this->child_ids[i]);
            if (claw != NULL) {
                cnt++;
                if (claw->target_distance_sq > lim) {
                    all = 0;
                }
            } else {
                this->child_ids[i] = NO_ENTITY_ID;
            }
        }
        if (--this->state_timer <= 0 || cnt == 0) {
            this->behavior_flags &= ~1;
            this->reset_enemy_state();
            return;
        }
        if (all == 1) {
            for (s32 i = 0; i < this->child_count; i++) {
                TObjEneBalClawClaw *claw2 = (TObjEneBalClawClaw *)find_entity_by_id(this->child_ids[i]);
                if (claw2 != NULL) {
                    claw2->attach();
                    this->hp += ((TObjChara *)claw2)->get_actor_hp();
                }
            }
            this->effects[1] = create_particle_emitter(&this->body_center, 298);
            this->effects[1]->enable();
            this->requested_action = 11;
            this->behavior_flags |= 0x04000000;
            this->state = BALCLAW_COMBINE_STEP_MERGE;
        }
        break;
    case BALCLAW_COMBINE_STEP_MERGE:
        this->effects[0]->set_position(&this->body_center);
        this->advance_animation();
        apply_actor_gravity(this, NULL, 0.0f);
        if (this->frame < 9.0f) {
            this->effects[1]->enable();
        } else {
            this->effects[1]->clear_active_flag();
            this->effects[1]->set_position(&this->body_center);
        }
        if (this->requested_action != 11) {
            this->effects[0]->queue_destruction();
            this->effects[0] = NULL;
            spawn_particle_effect(&this->body_center, 297);
            this->set_form(1);
            this->advance_animation();
            this->behavior_flags &= ~0x04000000;
            this->timer = 30;
            this->state = BALCLAW_COMBINE_STEP_REST;
            play_sound_effect(0x4003AD30, &this->position, 0, 0);
        }
        break;
    case BALCLAW_COMBINE_STEP_REST:
        this->effects[1]->set_position(&this->body_center);
        this->advance_animation();
        apply_actor_gravity(this, NULL, 0.0f);
        if (--this->timer <= 0) {
            this->behavior_flags &= ~1;
            this->reset_enemy_state();
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        if (this->behavior_flags & 0x04000000) {
            this->set_form(1);
            this->advance_animation();
        }
        if (!this->is_form_1()) {
            for (s32 i = 0; i < this->child_count; i++) {
                claw = (TObjEneBalClawClaw *)find_entity_by_id(this->child_ids[i]);
                if (claw != NULL) {
                    claw->clear_flag();
                }
            }
        }
        this->behavior_flags |= 0x20000;
        if (this->effects[0] != NULL) {
            this->effects[0]->queue_destruction();
            this->effects[0] = NULL;
        }
        if (this->effects[1] != NULL) {
            this->effects[1]->queue_destruction();
            this->effects[1] = NULL;
        }
        break;
    }
}

void TObjEneBalClawBody::update_split() {
    switch (this->state) {
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    case ENEMY_CUSTOM_STATE_ENTER:
        if (!this->is_form_1()) {
            this->reset_enemy_state();
            return;
        }
        this->form_timer = 0;
        this->set_form(0);
        this->timer = 30;
        this->state = ENEMY_CUSTOM_STATE_RUN;
        return;
    case ENEMY_CUSTOM_STATE_RUN:
        this->advance_animation();
        apply_actor_gravity(this, NULL, 0.0f);
        this->timer--;
        if (this->timer <= 0) {
            this->reset_enemy_state();
        }
        return;
    }
}

void TObjEneBalClawBody::calc_slot_offset_position(s32 slot, Vec *out, s32 *angle_out) {
    s32 angle;
    push_matrix();
    angle = (s32)(DEGREES_TO_ANGLE * (f32)(slot * 90 + 45));
    *angle_out = this->rotation.y + angle;
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 13.0f;
    set_matrix_identity(0);
    rotate_matrix_y(0, angle);
    matrix_mult_vec(0, out, out);
    vec3_add_to(out, &this->position);
    pop_matrix();
}

s32 TObjEneBalClawBody::summon_claws() {
    s32 i;
    TObjEneBalClawClaw *p;
    s32 j;
    this->child_count = 0;
    for (i = registered_player_count; i < registered_player_count + registered_enemy_count; i++) {
        p = (TObjEneBalClawClaw *)TObjPlayer::get_player_data(i);
        if (p != NULL && p->get_rt_index() == RT_INDEX_CLAW && this->room == p->room && p->check_active()) {
            this->child_ids[this->child_count++] = p->get_entity_id();
            if (this->child_count >= 4) {
                break;
            }
        }
    }
    for (j = 0; j < this->child_count; j++) {
        TObjEneBalClawClaw *claw = static_cast<TObjEneBalClawClaw *>(find_entity_by_id(this->child_ids[j]));
        claw->join_body(this->entity_id);
    }
    return this->child_count;
}

void TObjEneBalClawBody::update_retreat() {
    switch (this->state) {
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    case ENEMY_CUSTOM_STATE_ENTER: {
        this->actorFlags &= ~ACTOR_FLAG_ATTACK_MISSED;
        this->requested_action = this->is_form_1() ? 1 : 6;
        Vec d = this->body_center;
        subtract_vector(&d, &((TObjChara *)this->target)->body_center);
        this->pick_open_direction((f32 *)&d, 60.0f, 30.0f);
        this->state = ENEMY_CUSTOM_STATE_RUN;
        break;
    }
    case ENEMY_CUSTOM_STATE_RUN: {
        if (this->target == NULL) {
            reset_enemy_state();
            break;
        }
        if (this->is_actor_cadence_frame(90)) {
            Vec d2 = this->body_center;
            subtract_vector(&d2, &((TObjChara *)this->target)->body_center);
            this->pick_open_direction((f32 *)&d2, 60.0f, 30.0f);
        }
        VecCopy(&this->move_origin, &this->body_center);
        calc_velocity_toward_destination(this, this->move_origin, this->move_destination,
                                         this->movementParameters->move_speed);
        this->turn_toward_direction(this->movementParameters->turn_speed, &this->velocity);
        Vec v = this->body_center;
        v.x += this->velocity.x;
        v.z += this->velocity.z;
        if (check_path_obstructed(this, &v) == 0) {
            move_with_wall_slide(this);
        }
        this->advance_animation();
        apply_actor_gravity(this, NULL, 0.0f);
        this->update_collisions();
        break;
    }
    }
}

void TObjEneBalClawBody::update_return_home() {
    s16 mode;
    switch (this->state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        this->actorFlags &= ~(ACTOR_FLAG_ATTACK_MISSED | ACTOR_FLAG_UNTARGETABLE);
        mode = 6;
        if (this->behavior_flags & 0x01000000) {
            mode = 1;
        }
        this->requested_action = mode;
        this->state = ENEMY_CUSTOM_STATE_RUN;
        VecCopy(&this->move_destination, (const Vec *)&this->home_position);
        break;
    case ENEMY_CUSTOM_STATE_RUN: {
        this->velocity.y = 0.0f;
        VecCopy(&this->move_origin, &this->body_center);
        calc_velocity_toward_destination(this, this->move_origin, this->move_destination,
                                         this->movementParameters->move_speed);
        this->turn_toward_direction(this->movementParameters->turn_speed, &this->velocity);
        Vec v = this->body_center;
        v.x += this->velocity.x;
        v.z += this->velocity.z;
        if (check_path_obstructed(this, &v) == 0) {
            move_with_wall_slide(this);
        }
        if (xz_distance_squared(&this->position, &this->home_position) < 100.0f) {
            this->reset_enemy_state();
        }
        this->advance_animation();
        apply_actor_gravity(this, NULL, 0.0f);
        break;
    }
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    }
}

void TObjEneBalClawBody::reset_enemy_state() {
    update_if_active(BALCLAW_MODE_WAIT);
}

void TObjEneBalClawBody::run_idle_action() {
    if (xz_distance_squared(&position, &home_position) > 100.0f) {
        update_if_active(BALCLAW_MODE_RETURN_HOME);
        return;
    }
    update_if_active(BALCLAW_MODE_WAIT);
}

void TObjEneBalClawBody::load_params() {}

// Registers the combined body's model (bcbody) and action table with the NPC model registry.
void TObjEneBalClawBody::load_resources() {
    NpcAnimationBinding params = { balclaw_bml_resource->motions, balclaw_body_actions, 0, 1, 12 };
    TObjNpcEnemy::register_animated_chunk(0x13, balclaw_bml_resource->models[1].model,
                                          balclaw_bml_resource->models[1].texlist, &params,
                                          balclaw_body_collision.radius, 15.0f);
}

void TObjEneBalClawBody::free_resources() {}
