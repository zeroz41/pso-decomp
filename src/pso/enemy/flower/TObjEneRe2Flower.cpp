#include "pso/enemy/flower/TObjEneRe2FlowerShared.h"
#include "pso/system/EnemyBmlResource.h"
#include "pso/player/PlayerAttackParams.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/npc/NpcAnimationBinding.h"
#include "types.h"
#include "pso/system/AreaSound.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/system/vector.h"
#include "pso/render/render_util.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include "AngleUnits.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/enemy/flower/TObjEneRe2Flower.h"
#include "pso/ui/hud/TNowLoading.h"
#include "pso/technique/TTecMegid.h"
#include "pso/player/TObjPlayer.h"
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include <stddef.h>
#include "pso/system/task/TObject.h"
#include "pso/enemy/TAppearAlpha.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/enemy/flower/TObjEneRe2Flower_Bomb.h"
#include "pso/object/base/TObjAction.h"
#include "pso/map/FloorArea.h"
#include "pso/enemy/dd/TObjEneDD_Damage.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/boss/goldragon/TBoss8Dragon.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/network/TLobby.h"
#include "pso/enemy/flower/TObjEneRe2Flower_EffCurse3.h"
#include "pso/render/AltModel.h"
#include "pso/boss/goldragon/AreaAttackHistory.h"
#include "pso/system/task/TMainTask.h"

#include "pso/enemy/epsilon/TObjEneEpsilon.h"
#include "pso/system/SoundEffect.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/enemy/BattleParameters.h"
#include "pso/audio/SoundRequests.h"
#include "pso/object/base/EntityId.h"
#include "pso/enemy/EnemyStateEvent.h"
#include "pso/enemy/EnemyRtIndex.h"
#include "pso/enemy/sinowzoa/TObjEneMe3SinowZoa.h"
#include "pso/enemy/shinowa/TObjEneMe3ShinowaReal.h"
#include <ginja/AngleLookup.h>
#include <ginja/MatrixOps.h>
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "pso/object/TDeadSpot.h"
#include "pso/object/base/TObjBase.h"
#include "pso/player/PlayerCommands.h"
#include "pso/object/base/AttackKind.h"
#include "pso/effect/particle/ParticleFactory.h"
#include <ginja/GinjaMaterialState.h>
#include "pso/system/GameModeQueries.h"
#include <ginja/TextureState.h>
#include "pso/render/NinjaUtil.h"
#include "pso/render/model_render_state.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixReflect.h>
#include <ginja/ChunkModelDraw.h>
#include <ginja/ChunkModelNodeCallback.h>
#include <ginja/DebugFont.h>
#include "pso/boss/DragonAttackParams.h"

const char *re2_flower_class_name = re2_flower_class_name_string;
// The variant's movement block (get_battle_movement_params of re2_flower_movement_param_ids), set by the constructor.
BattleMovementParams *re2_flower_movement_params;
BmlResource *re2_flower_bml_resource;
// State of the chunk node callback TObjPlayer::update_effect_sequence: the node counter, the head yaw
// applied at node 1 and the two points transformed at node 14.
s32 re2_flower_node_index;
s32 re2_flower_node_yaw;
Vec *re2_flower_node_points;

EnemyMoveParams re2_flower_setup_data = { 225.0f, 0.0f, 0x200, { 0, 0, 0, 0 } };
// The two collision part lists the constructor chooses between: the common
// kinds, then the one is_tower_variant() selects.
// clang-format off
CollisionBody re2_flower_collision_bodies[2] = {
    { { 0.0f, 0.0f, 0.0f }, 5.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 5.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on

CollisionBody re2_flower_tower_collision_bodies[2] = {
    { { 0.0f, 0.0f, 0.0f }, 10.0f, 0.0f, 0, 0x8003, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 20.0f, 0.0f, 0, 0x8003, { 0.0f, 0.0f, 0.0f }, 0.0f }
};

const char *bm_ene_re2_flower_model_names[2] = { re2_flower_model_name_re2_b_flower_root_nj, NULL };
const char *bm_ene_re2_flower_motion_names[8] = {
    re2_flower_motion_name_attack_re2_b_root_njm, re2_flower_motion_name_damege_re2_b_root_njm,
    re2_flower_motion_name_die_re2_b_root_njm,    re2_flower_motion_name_laugh_re2_b_root_njm,
    re2_flower_motion_name_waitc_re2_b_root_njm,  re2_flower_motion_name_waito_re2_b_root_njm,
    re2_flower_motion_name_wake_re2_b_root_njm,   NULL
};

BmlResourceDescriptor re2_flower_resource_descriptor = { re2_flower_bml_name_bm_ene_re2_flower_bml,
                                                         bm_ene_re2_flower_model_names, bm_ene_re2_flower_motion_names,
                                                         1, 7 };

TObjMotionAction re2_flower_animation_descriptors[8] = {
    { MOTION_MODE_ONCE, 0, 0, 0.6f, 0 },  { MOTION_MODE_LOOP, 0, 4, 0.3f, 0 }, { MOTION_MODE_LOOP, 0, 5, 0.5f, 0 },
    { MOTION_MODE_CHAIN, 2, 6, 0.6f, 0 }, { MOTION_MODE_ONCE, 0, 1, 0.5f, 0 }, { MOTION_MODE_ONCE, 0, 2, 0.5f, 0 },
    { MOTION_MODE_LOOP, 0, 3, 0.6f, 0 },  { MOTION_MODE_LOOP, 0, 0, 2.0f, 0 }
};

void load_re2_flower_resources(void) {
    NpcAnimationBinding binding;
    BmlModelEntry *models;

    if (get_current_floor_area() == AREA_TOWER) {
        re2_flower_bml_resource = load_enemy_bml_resource_named(&re2_flower_resource_descriptor, "bm_ene_dkflower.bml");
    } else if (TObjEneDD::check_v2_mode()) {
        re2_flower_bml_resource =
            load_enemy_bml_resource_named(&re2_flower_resource_descriptor, "bm_ene_re2_flower_a.bml");
    } else {
        re2_flower_bml_resource = load_enemy_bml_resource(&re2_flower_resource_descriptor);
    }
    re2_flower_node_index = 0;
    re2_flower_node_yaw = 0;
    re2_flower_node_points = 0;
    create_render_texture();
    init_alt_model();
    __memcpy(&binding, &re2_flower_animation_binding, sizeof(binding));
    binding.motions = re2_flower_bml_resource->motions;
    models = re2_flower_bml_resource->models;
    TObjNpcEnemy::register_animated_chunk(0x37, models->model, models->texlist, &binding, 5.0f, 0.0f);
}

TObjEnemy *TObjEneRe2Flower::create(EnemyPlacement *set_data) {
    return new TObjEneRe2Flower(tl_04, set_data);
}

void TObjEneRe2Flower::destroy_instance() {
    free_curse_resources();
    if (re2_flower_bml_resource != NULL) {
        delete re2_flower_bml_resource;
        re2_flower_bml_resource = NULL;
    }
}

TObjEneRe2Flower::TObjEneRe2Flower(TObject *parent, EnemyPlacement *set_data) : TObjEneDD_ST(parent) {
    s32 variant;

    m_name = re2_flower_class_name;
    invoke_initialization_hook(set_data);
    init_stub();
    flags = 0;
    if (get_current_floor_area() == AREA_TOWER) {
        flags |= 0x800;
    } else if (random_ratio() <= 0.002f) {
        flags |= 0x400;
    }
    init_position_vectors();
    model = re2_flower_bml_resource->models->model;
    texlist = re2_flower_bml_resource->models->texlist;
    if (is_tower_variant()) {
        init_model(re2_flower_tower_collision_bodies, 2);
    } else {
        init_model(re2_flower_collision_bodies, 2);
    }
    set_action_table(re2_flower_animation_descriptors);
    set_motion_list(re2_flower_bml_resource->motions);
    requested_action = 1;
    set_animation(requested_action);
    set_requested_action(requested_action);
    enable_motion_blend();
    if (is_tower_variant()) {
        variant = 2;
    } else if (is_rare_variant()) {
        variant = 1;
    } else {
        variant = 0;
    }
    reset_hp(get_battle_stats_params(re2_flower_stats_param_ids[variant]),
             get_battle_attack_params(re2_flower_attack_param_ids[variant]),
             get_battle_resistance_params(re2_flower_resistance_param_ids[variant]));
    re2_flower_movement_params = get_battle_movement_params(re2_flower_movement_param_ids[variant]);
    if (is_tower_variant()) {
        add_dark_attribute();
    } else {
        add_altered_beast_attribute();
    }
    movementParameters = &re2_flower_setup_data;
    if (is_tower_variant()) {
        initialize_enemy_state(RT_INDEX_DEL_LILY);
    } else if (is_rare_variant()) {
        initialize_enemy_state(RT_INDEX_NAR_LILY);
    } else {
        initialize_enemy_state(RT_INDEX_POISON_LILY);
    }
    wall_reach = 5.0f;
    enemy_init_acquire_period(30);
    enemy_init_validate_period(30);
    base_yaw = rotation.y;
    draw_offset_y = 0.0f;
    pad_3cc = 0;
    retarget_counter = 0;
    hit_cooldown = 0;
    blink_level = 0;
    for (s32 i = 0; i < 2; i++) {
        VecCopy(&node_points[i], &position);
        node_points[i].y += 15.0f;
    }
    appear_fade.reset_obstruction_fade();
    state_step = 0;
    state_timer = 0;
    swing_count = 0;
    pad_41c = 0;
    target_angle = 0;
    sink_depth = 0.0f;
    charge_effect = NULL;
    sync_center_offset();
    update_body_colliders();
    transform_part_positions();
    mode = STATE_HIDDEN;
    dispatch_action(mode, ENEMY_STATE_ENTER);
}

TObjEneRe2Flower::~TObjEneRe2Flower() {
    if (charge_effect != NULL) {
        charge_effect->queue_destruction();
        charge_effect = NULL;
    }
    free_collision_body_parts();
}

void TObjEneRe2Flower::run_task() {
    s16 mode;
    if (check_demo_mode()) {
        this->run_demo_task();
        return;
    }
    if (this->update_status_effects() != 4) {
        this->update_action_state();
    } else {
        mode = this->mode;
        if ((mode == STATE_HIDDEN) || (mode == STATE_FADE_IN)) {
            appear_fade.reset_color();
            transition_enemy_state(STATE_WAIT);
        }
    }
    this->sync_center_offset();
    submit_default_cursor_candidate();
    this->render_minimap_dot();
}

void TObjEneRe2Flower::dispatch_action(u32 state, s32 reason) {
    switch (state) {
    case STATE_HIDDEN:
        state_hidden(reason);
        return;
    case STATE_FADE_IN:
        state_fade_in(reason);
        return;
    case STATE_WAIT:
        state_wait(reason);
        return;
    case STATE_CHASE_TARGET:
        state_chase_target(reason);
        return;
    case STATE_SHOOT:
        state_shoot(reason);
        return;
    case STATE_ATTACK:
        state_attack(reason);
        return;
    case STATE_DAMAGED:
        state_damaged(reason);
        return;
    case STATE_DIE:
        state_die(reason);
        return;
    case STATE_CURSE:
        state_curse(reason);
        return;
    case STATE_LAUGH:
        state_laugh(reason);
        return;
    case STATE_SELF_DESTRUCT:
        state_self_destruct(reason);
        return;
    case STATE_DESTROY:
        state_destroy(reason);
    default:
        return;
    }
}

void TObjEneRe2Flower::refresh_target() {}

void TObjEneRe2Flower::run_death_reaction() {
    s16 mode;

    mode = this->mode;
    if ((mode != STATE_DIE) && (mode != STATE_DESTROY)) {
        transition_enemy_state(STATE_DIE);
    }
}

void TObjEneRe2Flower::run_hit_reaction() {
    s16 mode;

    mode = this->mode;
    if (mode != STATE_DAMAGED) {
        if (mode == STATE_SELF_DESTRUCT) {
            start_hit_cooldown();
            clear_attack_receipts();
            return;
        }
        transition_enemy_state(STATE_DAMAGED);
    }
}

void TObjEneRe2Flower::run_miss_reaction() {}

void TObjEneRe2Flower::sync_center_offset() {
    VecCopy(&this->body_center, &this->position);
    this->body_center.y += 8.0f;
    VecCopy(&this->center, &this->body_center);
}

void TObjEneRe2Flower::update_body_colliders() {
    bodies[1].offset.y = body_center.y - position.y;
    set_part_local_pos(node_points, 0);
}

void TObjEneRe2Flower::enable_collision_body() {
    if (is_tower_variant()) {
        bodies[0].flags |= COLLISION_BODY_ENABLED;
        return;
    }
    bodies[1].flags |= COLLISION_BODY_ENABLED;
}

void TObjEneRe2Flower::disable_collision_body() {
    if (is_tower_variant()) {
        bodies[0].flags &= ~COLLISION_BODY_ENABLED;
        return;
    }
    bodies[1].flags &= ~COLLISION_BODY_ENABLED;
}

s32 TObjEneRe2Flower::check_hit_flag() {
    if (flags & 2) {
        transition_enemy_state(STATE_LAUGH);
        return 1;
    }
    return 0;
}

void TObjEneRe2Flower::start_hit_cooldown() {
    if (hit_cooldown == 0) {
        debug_effect_hook(242);
        hit_cooldown = 20;
    }
}

TObjPlayer *TObjEneRe2Flower::find_target_in_range() {
    s32 n;
    TObjPlayer *result = NULL;
    TObjPlayer *p;
    s32 i;
    n = get_registered_player_count();
    for (i = 0; i < n; i++) {
        p = TObjPlayer::get_player_data(i);
        if (is_valid_target(p) && !p->is_remotely_controlled()) {
            result = p;
            break;
        }
    }
    if (is_valid_target(result) && horizontal_distance_squared(&position, &result->position) < 10000.0f) {
        return result;
    }
    return NULL;
}

void TObjEneRe2Flower::init_stub() {}

s32 TObjEneRe2Flower::is_rare_variant() {
    u32 variant = flags;
    if (variant & 0x800) {
        return 0;
    }
    return (variant & 0x400) != 0;
}

int TObjEneRe2Flower::is_tower_variant() {
    return (flags & 0x800) != 0;
}

s32 TObjEneRe2Flower::remap_sound_for_variant(s32 sound_id) {
    if (is_tower_variant()) {
        switch (sound_id) {
        case 0x4003A10E:
            return 0x4003A339;
        case 0x4003A50F:
            return 0x4003A53A;
        case 0x4003AD10:
            return 0x4003A33B;
        case 0x4003A311:
            return 0x4003A63C;
        case 0x4003A812:
            return 0x4003A83D;
        case 0x4003AB13:
            return 0x4003A83E;
        case 0x4003A814:
            return 0x4003A13F;
        case 0x4003A315:
            return 0x4003A341;
        case 0x4003B216:
            return 0x40039942;
        }
    }
    return remap_sound_for_area(sound_id);
}

void TObjEneRe2Flower::noop() {}

void TObjEneRe2Flower::state_hidden(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->set_intangible();
        return;
    case ENEMY_STATE_DECIDE:
        transition_enemy_state(STATE_FADE_IN);
    case ENEMY_STATE_LEAVE:
    case ENEMY_STATE_UPDATE:
        return;
    }
}

void TObjEneRe2Flower::state_fade_in(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 1;
        set_intangible();
        disable_collision_body();
        flags |= 8;
        set_next_mode(STATE_WAIT);
        enemy_clear_target();
        appear_fade.start_fade_in();
        if (is_tower_variant()) {
            play_area_se_with_particle(&position);
            return;
        }
        play_area_sound_effect(&position);
        return;
    case ENEMY_STATE_DECIDE:
        if (appear_fade.advance_toward_max() != 0) {
            transition_enemy_state(STATE_WAIT);
        }
    case 1:
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        update_ground_contact();
        update_body_colliders();
        return;
    case ENEMY_STATE_LEAVE:
        flags &= ~8;
        break;
    }
}

void TObjEneRe2Flower::state_wait(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 1;
        clear_intangible();
        disable_collision_body();
        flags &= ~8;
        set_next_mode(STATE_WAIT);
        enemy_clear_target();
        return;
    case ENEMY_STATE_DECIDE:
        if (check_hit_flag() == 0 && update_target_acquisition(250.0f) != 0) {
            transition_enemy_state(STATE_CHASE_TARGET);
        }
    case ENEMY_STATE_LEAVE:
    case 1:
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        update_ground_contact();
        update_body_colliders();
        break;
    }
}

void TObjEneRe2Flower::state_chase_target(s32 reason) {
    f32 d;
    s32 t;
    u16 idx;

    switch (reason) {
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_ENTER:
        if (mode == STATE_WAIT) {
            requested_action = 3;
        } else {
            requested_action = 2;
        }
        clear_intangible();
        enable_collision_body();
        flags &= ~8;
        set_next_mode(STATE_CHASE_TARGET);
        state_timer = 0;
        target_angle = 0;
        if (is_tower_variant()) {
            play_sound_effect(0x4003A840, &position, 0, 0);
        }
        break;
    case ENEMY_STATE_DECIDE:
        if (check_hit_flag() == 0) {
            d = destination_distance;
            if (d > 300.0f || current_target == NULL) {
                transition_enemy_state(STATE_WAIT);
            } else if (d < 50.0f) {
                t = angle_difference_abs(rotation.y, target_angle);
                if (t < attack_params->get_attack_angle()) {
                    transition_enemy_state(STATE_ATTACK);
                }
            } else if ((f32)state_timer > 100.0f) {
                transition_enemy_state(STATE_SHOOT);
            }
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        idx = NO_ENTITY_ID;
        if (tick_period_counter(&retarget_counter, 20) != 0) {
            if (destination_distance > 30.0f) {
                if (is_confused()) {
                    idx = enemy_nearest_visible_enemy(destination_distance - 30.0f);
                }
                if (idx == NO_ENTITY_ID) {
                    idx = enemy_find_nearest_player_in_range(destination_distance - 30.0f);
                }
                if (idx != NO_ENTITY_ID) {
                    enemy_set_target_id(idx);
                }
            }
        } else if (validate_target() == 0) {
            break;
        }
        enemy_copy_target_destination();
        update_velocity();
        state_timer++;
        target_angle = (s32)(RADIANS_TO_ANGLE * atan2_float(destination_direction.x, destination_direction.z));
        rotation.y = approach_angle_limited(rotation.y, target_angle, movementParameters->turn_speed);
        rotation.y = (s16)rotation.y;
        update_ground_contact();
        update_body_colliders();
        noop();
        break;
    }
}

void TObjEneRe2Flower::state_shoot(s32 reason) {
    Vec pos;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 0;
        clear_intangible();
        enable_collision_body();
        flags &= ~8;
        set_next_mode(STATE_CHASE_TARGET);
        charge_effect = NULL;
        break;
    case ENEMY_STATE_DECIDE:
        if (check_hit_flag() == 0 && test_motion_held()) {
            transition_enemy_state(STATE_CHASE_TARGET);
            break;
        }
    case 1:
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (charge_effect == NULL) {
            charge_effect = create_particle_emitter(&node_points[1], 209);
            if (charge_effect != NULL) {
                charge_effect->skip_next_run();
            }
        }
        if (charge_effect != NULL) {
            if (frame < 15.0f) {
                charge_effect->set_position(&node_points[1]);
            } else {
                charge_effect->skip_next_run();
            }
        }
        if (is_passing_frame(12.0f)) {
            VecCopy(&pos, &node_points[0]);
            pos.y = 12.0f + position.y;
            if (is_tower_variant() || check_v2_mode()) {
                TTecMegid::create_ex(this, &pos, rotation.y,
                                     clamp_frame_index(re2_flower_movement_params->values.integers[0]));
            } else {
                new TObjEneRe2Flower_Bomb(this, &pos, rotation.y);
            }
            play_sound_effect(remap_sound_for_variant(0x4003A10E), &node_points[0], 0, 0);
        }
        update_ground_contact();
        update_body_colliders();
        noop();
        break;
    case ENEMY_STATE_LEAVE:
        if (charge_effect != NULL) {
            charge_effect->queue_destruction();
            charge_effect = NULL;
        }
        break;
    }
}

void TObjEneRe2Flower::state_attack(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 7;
        clear_intangible();
        enable_collision_body();
        flags &= ~8;
        set_next_mode(STATE_CHASE_TARGET);
        state_step = 0;
        state_timer = 0;
        swing_count = 0;
        return;
    case ENEMY_STATE_DECIDE:
        if (state_step >= 20) {
            transition_enemy_state(STATE_CHASE_TARGET);
        }
    case 1:
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        enemy_validate_retained_target();
        switch (state_timer) {
        case 0:
            if (is_passing_frame((frame_count - 1.0f) - play_speed)) {
                swing_count++;
                if ((f32)swing_count >= 3.0f) {
                    state_timer = 1;
                    play_speed = 0.0f;
                }
            } else if (is_passing_frame(10.0f)) {
                if (enemy_check_target_valid() != 0) {
                    if (current_target->select_melee_contact_body(this, 1.0f) != 0) {
                        current_target->receive_physical_attack(this, 1.0f);
                        current_target->apply_knockback_from_attacker(this, 3.0f);
                    }
                }
                play_sound_effect(remap_sound_for_variant(0x4003A814), &position, 0, 0);
                play_effect_if_v2(-0x200);
            }
            break;
        case 1:
            state_step++;
            break;
        }
        update_ground_contact();
        update_body_colliders();
        noop();
        return;
    case ENEMY_STATE_LEAVE:
        flags &= ~2;
        break;
    }
}

void TObjEneRe2Flower::state_curse(s32 reason) {
    TObjPlayer *t;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 1;
        clear_intangible();
        set_invulnerable();
        disable_collision_body();
        flags &= ~8;
        state_step = 0;
        state_timer = 0;
        break;
    case ENEMY_STATE_DECIDE:
        if (state_step >= 30) {
            transition_enemy_state(STATE_CHASE_TARGET);
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (state_step == 6) {
            t = find_target_in_range();
            if (t != NULL) {
                new TObjEneRe2Flower_EffCurse3(this, (TObjBase *)t);
                current_target = (TObjAction *)t;
                state_timer = 1;
                play_sound_effect(remap_sound_for_variant(0x4003A50F), &position, 0, 0);
                play_effect_if_v2(-0x200);
            }
        } else if (state_step == 25 && state_timer != 0 && is_alive(current_target)) {
            if (is_tower_variant()) {
                if (is_player_entity_id(current_target->get_entity_id())) {
                    send_6x2F_change_player_hp(entity_id, current_target->get_entity_id(), 1);
                }
            } else {
                DirectAttackPayload p = flower_curse_attack[0];
                current_target->receive_direct_attack(this, p, current_target->bodies, -1, -1);
            }
        }
        state_step++;
        update_ground_contact();
        update_body_colliders();
        noop();
        break;
    case ENEMY_STATE_LEAVE:
        actorFlags &= ~0x04000000;
        flags &= ~2;
        break;
    }
}

void TObjEneRe2Flower::state_damaged(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 4;
        clear_intangible();
        disable_collision_body();
        flags &= ~8;
        debug_effect_hook(242);
        play_sound_effect(remap_sound_for_variant(0x4003AB13), &position, 0, 0);
        play_effect_if_v2(-0x200);
        break;
    case ENEMY_STATE_DECIDE:
        if (test_motion_held()) {
            if (next_mode == STATE_SELF_DESTRUCT) {
                transition_enemy_state(next_mode);
            } else if (hp < hpmax / 4) {
                transition_enemy_state(STATE_SELF_DESTRUCT);
            } else if (random_ratio() < 0.3f) {
                transition_enemy_state(STATE_CURSE);
            } else {
                transition_enemy_state(next_mode);
            }
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        update_ground_contact();
        update_body_colliders();
        noop();
        break;
    case ENEMY_STATE_LEAVE:
        actorFlags &= ~ACTOR_FLAG_HIT;
        flags &= ~2;
        clear_attack_receipts();
        break;
    }
}

void TObjEneRe2Flower::state_die(s32 reason) {
    Vec effect_pos;
    f32 x;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 5;
        clear_intangible();
        disable_collision_body();
        flags &= ~8;
        refresh_and_send_entity_flags();
        debug_effect_hook(242);
        state_step = 0;
        sink_depth = 0.0f;
        play_sound_effect(remap_sound_for_variant(0x4003A812), &position, 0, 0);
        play_effect_if_v2(-0x200);
        return;
    case ENEMY_STATE_DECIDE:
        if (state_step == 2) {
            transition_enemy_state(STATE_DESTROY);
        }
    case ENEMY_STATE_LEAVE:
        return;
    case ENEMY_STATE_UPDATE:
        switch (state_step) {
        case 0:
            advance_animation();
            if (test_motion_held()) {
                state_step = 1;
                x = 10.0f * sin_table_lookup(rotation.y);
                effect_pos.y = 0.0f;
                effect_pos.x = x;
                effect_pos.z = 10.0f * cos_table_lookup(rotation.y);
                vec3_add_to(&effect_pos, &position);
                if (is_tower_variant()) {
                    spawn_dead_spot_kind0_scale7_5(&effect_pos, 50);
                    create_particle_emitter_pair(&effect_pos);
                    appear_fade.init_death_params();
                } else {
                    spawn_dead_spot_kind1_scale2_5(&effect_pos, 50);
                    spawn_ground_effect(&effect_pos, 70);
                }
            }
            update_ground_contact();
            return;
        case 1:
            if (is_tower_variant()) {
                if (appear_fade.decay_value_toward_floor() != 0) {
                    state_step = 2;
                    return;
                }
            } else {
                position.y -= 0.1f;
                sink_depth += 0.1f;
                if (sink_depth > 20.0f) {
                    state_step = 2;
                }
            }
            break;
        }
        break;
    }
}

void TObjEneRe2Flower::state_destroy(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_UPDATE:
        return;
    case ENEMY_STATE_DECIDE:
        queue_destruction();
        return;
    }
}

void TObjEneRe2Flower::state_laugh(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 6;
        clear_intangible();
        disable_collision_body();
        flags &= ~8;
        set_next_mode(STATE_CHASE_TARGET);
        state_step = 0;
        play_sound_effect(remap_sound_for_variant(0x4003A315), &position, 0, 0);
        play_effect_if_v2(-0x200);
        return;
    case ENEMY_STATE_DECIDE:
        if (is_passing_frame(frame_count - 1.0f)) {
            transition_enemy_state(STATE_CHASE_TARGET);
        }
        update_ground_contact();
        update_body_colliders();
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        state_step++;
        noop();
        return;
    case ENEMY_STATE_LEAVE:
        flags &= ~2;
    case 1:
        return;
    }
}

void TObjEneRe2Flower::state_self_destruct(s32 reason) {
    s32 step;
    Vec v;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 1;
        clear_intangible();
        disable_collision_body();
        flags &= ~8;
        set_next_mode(STATE_SELF_DESTRUCT);
        if (!(flags & 4)) {
            flags |= 4;
            state_step = 0;
            target_angle = 0;
            state_timer = 1;
            blink_level = 0;
            hit_cooldown = 0;
        }
        break;
    case 1:
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_DECIDE:
        if (state_step > 450) {
            actorFlags |= ACTOR_FLAG_DEAD;
            transition_enemy_state(STATE_DIE);
            VecCopy(&v, &position);
            v.y += 5.0f;
            spawn_particle_effect_with_flags(&v, 211, PARTICLE_FLAG_ANY_DISTANCE);
            {
                DragonAttackParams prm = re2_flower_tower_attack_params;
                prm.contact.recoil = prm.attack.power = re2_flower_movement_params->values.floats[0];
                if (is_tower_variant()) {
                    setup_attack_at_owner(&prm);
                } else {
                    setup_attack_at_owner(&enemy_dd_attack_param_block);
                }
            }
            play_sound_effect(remap_sound_for_variant(0x4003A311), &position, 0, 0);
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (hit_cooldown > 0) {
            hit_cooldown--;
            if (hit_cooldown == 0) {
                clear_attack_receipts();
            }
        }
        if (check_v2_mode()) {
            state_step += 20;
        } else {
            state_step += 1;
        }
        if (state_step < 300) {
            step = 17;
            rotation.y += 0x400;
        } else if (state_step < 360) {
            step = 34;
            rotation.y += 0x800;
        } else if (state_step < 435) {
            step = 68;
            rotation.y += 0x1000;
        } else {
            step = 68;
        }
        if (state_step < 435) {
            if (state_timer == 0) {
                blink_level += step;
                if (blink_level > 0xFF) {
                    blink_level = 0xFF - (blink_level - 0xFF);
                    state_timer = 1;
                    play_sound_effect(remap_sound_for_variant(0x4003AD10), &position, 0, 0);
                }
            } else {
                blink_level -= step;
                if (blink_level < 0) {
                    blink_level = -blink_level;
                    state_timer = 0;
                }
            }
        } else {
            blink_level = 0xFF;
        }
        update_ground_contact();
        update_body_colliders();
        noop();
        break;
    }
}

void TObjEneRe2Flower::notify_bomb_hit() {
    flags |= 0x2;
}

void TObjEneRe2Flower::run_demo_task() {}

void update_effect_sequence(NJS_OBJECT *) {
    switch (re2_flower_node_index) {
    case 1:
        rotate_matrix_y(0, re2_flower_node_yaw);
        break;
    case 14:
        push_matrix();
        forward_split_screen_view_matrix();
        matrix_mult_vec_array(NULL, re2_flower_node_points, re2_flower_node_points, 2);
        pop_matrix();
        break;
    }
    re2_flower_node_index += 1;
}

void TObjEneRe2Flower::render() {
    s32 visible;
    GinjaTextureState *save8;
    GinjaTextureState *save14;
    if (check_demo_mode()) {
        render_demo();
        return;
    }
    if (mode == STATE_DESTROY) {
        return;
    }
    if (is_online()) {
        if (is_tower_variant()) {
            visible = classify_actor_view_detail(600.0f, 600.0f, 25.0f);
        } else {
            visible = classify_actor_view_detail(view_detail_near_depth, view_detail_far_depth, 25.0f);
        }
    } else if (update_object_view_visibility(400.0f, 25.0f) != 0) {
        visible = 1;
    } else {
        visible = 0;
    }
    if (visible != 0) {
        if (mode != STATE_DIE) {
            Vec v = re2_flower_shadow_scale[0];
            draw_ground_shadow(&v, 0);
        }
        update_secondary_light();
        if (!is_tower_variant() && is_rare_variant()) {
            save8 = texlist->textures[0].texture;
            save14 = texlist->textures[1].texture;
            texlist->textures[0].texture = texlist->textures[2].texture;
            texlist->textures[1].texture = texlist->textures[3].texture;
        }
        set_texture_list(texlist);
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(0, base_yaw);
        saved_model_render_flags = model_render_flags;
        set_alpha_ref_override(0);
        enable_model_depth_write();
        translate_matrix(0, 0.0f, draw_offset_y, 0.0f);
        re2_flower_node_yaw = rotation.y - base_yaw;
        re2_flower_node_points = &node_points[0];
        node_points[0].x = 0.0f;
        node_points[0].y = 2.0f;
        node_points[0].z = 0.0f;
        node_points[1].x = 0.0f;
        node_points[1].y = 7.0f;
        node_points[1].z = 0.0f;
        scale_matrix(0, 1.3f, 1.3f, 1.3f);
        set_chunk_model_node_callback(update_effect_sequence);
        if (mode == STATE_SELF_DESTRUCT) {
            s32 c = (blink_level & 0xFF) << 16;
            re2_flower_node_index = -1;
            toggle_particle_effect();
            draw_with_alt_model(c);
            end_effect_render();
        } else {
            re2_flower_node_index = 0;
            toggle_particle_effect();
            if (flags & 8) {
                if (appear_fade.has_visible_opacity()) {
                    appear_fade.begin_fade_render();
                    if (defer_render() == 0) {
                        draw();
                    }
                    appear_fade.end_fade_render();
                }
            } else if (visible == 1) {
                draw();
            } else {
                draw_motion_model();
            }
            end_effect_render();
        }
        set_chunk_model_node_callback(0);
        restore_alpha_ref();
        model_render_flags = saved_model_render_flags;
        pop_matrix();
        update_primary_light();
        if (!is_tower_variant() && is_rare_variant()) {
            texlist->textures[0].texture = save8;
            texlist->textures[1].texture = save14;
        }
        return;
    }
    node_points[0].x = position.x;
    node_points[0].y = 2.0f + position.y;
    node_points[0].z = position.z;
    node_points[1].x = position.x;
    node_points[1].y = 7.0f + position.y;
    node_points[1].z = position.z;
}

void TObjEneRe2Flower::render_demo() {
    GinjaTextureState *save8;
    GinjaTextureState *save14;
    if (update_object_view_visibility(400.0f, 25.0f) == 0) {
        return;
    }
    Vec v = re2_flower_demo_shadow_scale[0];
    draw_ground_shadow(&v, 0);
    if (!is_tower_variant() && is_rare_variant()) {
        save8 = texlist->textures[0].texture;
        save14 = texlist->textures[1].texture;
        texlist->textures[0].texture = texlist->textures[2].texture;
        texlist->textures[1].texture = texlist->textures[3].texture;
    }
    set_texture_list(texlist);
    push_matrix();
    post_translate_matrix(&position.x);
    rotate_matrix_y(0, rotation.y);
    enable_model_depth_write();
    toggle_particle_effect();
    set_alpha_ref_override(0);
    draw_chunk_object(model);
    restore_alpha_ref();
    end_effect_render();
    pop_matrix();
    if (!is_tower_variant() && is_rare_variant()) {
        texlist->textures[0].texture = save8;
        texlist->textures[1].texture = save14;
    }
}
