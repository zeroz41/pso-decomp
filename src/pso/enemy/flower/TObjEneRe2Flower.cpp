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
#include "pso/enemy/TObjEnemyColorFade.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/enemy/flower/TObjEneRe2Flower_Bomb.h"
#include "pso/object/base/TObjChara.h"
#include "pso/map/FloorArea.h"
#include "pso/object/base/TAttackCollider.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/boss/goldragon/TBoss8Dragon.h"
#include "pso/object/base/TObjCharaHelpers.h"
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

const char *re2_flower_class_name = re2_flower_class_name_string;
// The variant's movement block (dispatch_shared_handler_a of re2_flower_param_ids), set by the constructor.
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

__declspec(section ".data")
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
    TObjNpcEnemy::register_animated_chunk(0x37, models->model, models->texlist, &binding, re2_flower_five,
                                          re2_flower_zero);
}

void *TObjEneRe2Flower::create(EnemyPlacement *setData) {
    return new TObjEneRe2Flower(tl_04, setData);
}

void TObjEneRe2Flower::destroy_instance() {
    free_curse_resources();
    if (re2_flower_bml_resource != NULL) {
        delete re2_flower_bml_resource;
        re2_flower_bml_resource = NULL;
    }
}

TObjEneRe2Flower::TObjEneRe2Flower(TObject *parent, EnemyPlacement *setData) : TObjEneDD_ST(parent) {
    s32 variant;

    m_name = re2_flower_class_name;
    invoke_initialization_hook(setData);
    init_stub();
    flags = 0;
    if (get_current_floor_area() == AREA_TOWER) {
        flags |= 0x800;
    } else if (random_ratio() <= re2_flower_rare_chance) {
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
    reset_hp(register_boss(re2_flower_base_stat_ids[variant]),
             dispatch_shared_handler_b(re2_flower_attack_stat_ids[variant]),
             register_object(re2_flower_resist_stat_ids[variant]));
    re2_flower_movement_params = dispatch_shared_handler_a(re2_flower_param_ids[variant]);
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
    wall_reach = re2_flower_five;
    enemy_init_acquire_period(30);
    enemy_init_validate_period(30);
    base_yaw = rotation.y;
    draw_offset_y = re2_flower_zero;
    pad_3cc = 0;
    retarget_counter = 0;
    hit_cooldown = 0;
    blink_level = 0;
    for (s32 i = 0; i < 2; i++) {
        VecCopy(&node_points[i], &position);
        node_points[i].y += re2_flower_fifteen;
    }
    appear_fade.reset_obstruction_fade();
    state_step = 0;
    state_timer = 0;
    swing_count = 0;
    pad_41c = 0;
    target_angle = 0;
    sink_depth = re2_flower_zero;
    charge_effect = NULL;
    sync_center_offset();
    update_body_colliders();
    transform_part_positions();
    mode = FLOWER_STATE_HIDDEN;
    dispatch_action(mode, ENEMY_STATE_ENTER);
}

TObjEneRe2Flower::~TObjEneRe2Flower() {
    if (charge_effect != NULL) {
        charge_effect->queue_destruction();
        charge_effect = NULL;
    }
    free_collision_body_parts(this);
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
        if ((mode == FLOWER_STATE_HIDDEN) || (mode == FLOWER_STATE_FADE_IN)) {
            appear_fade.reset_color();
            transition_enemy_state(FLOWER_STATE_WAIT);
        }
    }
    this->sync_center_offset();
    submit_default_cursor_candidate();
    this->render_minimap_dot();
}

void TObjEneRe2Flower::dispatch_action(u32 state, s32 reason) {
    switch (state) {
    case FLOWER_STATE_HIDDEN:
        state_hidden(reason);
        return;
    case FLOWER_STATE_FADE_IN:
        state_fade_in(reason);
        return;
    case FLOWER_STATE_WAIT:
        state_wait(reason);
        return;
    case FLOWER_STATE_CHASE_TARGET:
        state_chase_target(reason);
        return;
    case FLOWER_STATE_SHOOT:
        state_shoot(reason);
        return;
    case FLOWER_STATE_ATTACK:
        state_attack(reason);
        return;
    case FLOWER_STATE_DAMAGED:
        state_damaged(reason);
        return;
    case FLOWER_STATE_DIE:
        state_die(reason);
        return;
    case FLOWER_STATE_CURSE:
        state_curse(reason);
        return;
    case FLOWER_STATE_LAUGH:
        state_laugh(reason);
        return;
    case FLOWER_STATE_SELF_DESTRUCT:
        state_self_destruct(reason);
        return;
    case FLOWER_STATE_DESTROY:
        state_destroy(reason);
    default:
        return;
    }
}

void TObjEneRe2Flower::refresh_target() {}

void TObjEneRe2Flower::run_death_reaction() {
    s16 mode;

    mode = this->mode;
    if ((mode != FLOWER_STATE_DIE) && (mode != FLOWER_STATE_DESTROY)) {
        transition_enemy_state(FLOWER_STATE_DIE);
    }
}

void TObjEneRe2Flower::run_hit_reaction() {
    s16 mode;

    mode = this->mode;
    if (mode != FLOWER_STATE_DAMAGED) {
        if (mode == FLOWER_STATE_SELF_DESTRUCT) {
            start_hit_cooldown();
            clear_attack_receipts();
            return;
        }
        transition_enemy_state(FLOWER_STATE_DAMAGED);
    }
}

void TObjEneRe2Flower::run_miss_reaction() {}

void TObjEneRe2Flower::sync_center_offset() {
    VecCopy(&this->body_center, &this->position);
    this->body_center.y = this->body_center.y + re2_flower_body_center_height;
    VecCopy(&this->center, &this->body_center);
}

void TObjEneRe2Flower::update_body_colliders() {
    bodies[1].offset.y = body_center.y - position.y;
    set_part_local_pos(node_points, 0);
}

void TObjEneRe2Flower::set_child_flags() {
    if (is_tower_variant()) {
        bodies[0].flags |= COLLISION_BODY_ENABLED;
        return;
    }
    bodies[1].flags |= COLLISION_BODY_ENABLED;
}

void TObjEneRe2Flower::clear_child_flags() {
    if (is_tower_variant()) {
        bodies[0].flags &= ~COLLISION_BODY_ENABLED;
        return;
    }
    bodies[1].flags &= ~COLLISION_BODY_ENABLED;
}

s32 TObjEneRe2Flower::check_hit_flag() {
    if (flags & 2) {
        transition_enemy_state(FLOWER_STATE_LAUGH);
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
    TObjPlayer *result;
    TObjPlayer *p;
    s32 i;
    result = NULL;
    n = TLobby::get_game_mode();
    for (i = 0; i < n; i++) {
        p = TObjPlayer::get_player_data(i);
        if (p->is_valid_target() && !p->obj_isState2_324()) {
            result = p;
            break;
        }
    }
    if (result->is_valid_target() &&
        horizontal_distance_squared(&position, &result->position) < re2_flower_player_range_sq) {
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
    return (flags >> 11) & 0x1;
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
        transition_enemy_state(FLOWER_STATE_FADE_IN);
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
        clear_child_flags();
        flags |= 8;
        set_next_mode(FLOWER_STATE_WAIT);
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
            transition_enemy_state(FLOWER_STATE_WAIT);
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
        clear_child_flags();
        flags &= ~8;
        set_next_mode(FLOWER_STATE_WAIT);
        enemy_clear_target();
        return;
    case ENEMY_STATE_DECIDE:
        if (check_hit_flag() == 0 && update_linked_position(re2_flower_acquire_range) != 0) {
            transition_enemy_state(FLOWER_STATE_CHASE_TARGET);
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
        if (mode == FLOWER_STATE_WAIT) {
            requested_action = 3;
        } else {
            requested_action = 2;
        }
        clear_intangible();
        set_child_flags();
        flags &= ~8;
        set_next_mode(FLOWER_STATE_CHASE_TARGET);
        state_timer = 0;
        target_angle = 0;
        if (is_tower_variant()) {
            play_sound_effect(0x4003A840, &position, 0, 0);
        }
        break;
    case ENEMY_STATE_DECIDE:
        if (check_hit_flag() == 0) {
            d = destination_distance;
            if (d > re2_flower_lose_target_distance || current_target == NULL) {
                transition_enemy_state(FLOWER_STATE_WAIT);
            } else if (d < re2_flower_attack_distance) {
                t = angle_difference_abs(rotation.y, target_angle);
                if (t < attack_params->get_attack_angle()) {
                    transition_enemy_state(FLOWER_STATE_ATTACK);
                }
            } else if ((f32)state_timer > re2_flower_track_timeout) {
                transition_enemy_state(FLOWER_STATE_SHOOT);
            }
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        idx = NO_ENTITY_ID;
        if (tick_period_counter(this, &retarget_counter, 20) != 0) {
            if (destination_distance > re2_flower_retarget_margin) {
                if (is_confused()) {
                    idx = enemy_nearest_visible_enemy(destination_distance - re2_flower_retarget_margin);
                }
                if (idx == NO_ENTITY_ID) {
                    idx = enemy_find_nearest_player_in_range(destination_distance - re2_flower_retarget_margin);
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
        set_child_flags();
        flags &= ~8;
        set_next_mode(FLOWER_STATE_CHASE_TARGET);
        charge_effect = NULL;
        break;
    case ENEMY_STATE_DECIDE:
        if (check_hit_flag() == 0 && test_motion_held()) {
            transition_enemy_state(FLOWER_STATE_CHASE_TARGET);
            break;
        }
    case 1:
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (charge_effect == NULL) {
            charge_effect = create_particle_emitter(&node_points[1], 209);
            if (charge_effect != NULL) {
                charge_effect->enable();
            }
        }
        if (charge_effect != NULL) {
            if (frame < re2_flower_fifteen) {
                charge_effect->set_position(&node_points[1]);
            } else {
                charge_effect->enable();
            }
        }
        if (is_passing_frame(re2_flower_twelve)) {
            VecCopy(&pos, &node_points[0]);
            pos.y = re2_flower_twelve + position.y;
            if (is_tower_variant() || TObjEneDD::check_v2_mode()) {
                TTecMegid::create_ex(this, &pos, rotation.y,
                                     TObjEneDD::clamp_frame_index(re2_flower_movement_params->values.integers[0]));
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
        set_child_flags();
        flags &= ~8;
        set_next_mode(FLOWER_STATE_CHASE_TARGET);
        state_step = 0;
        state_timer = 0;
        swing_count = 0;
        return;
    case ENEMY_STATE_DECIDE:
        if (state_step >= 20) {
            transition_enemy_state(FLOWER_STATE_CHASE_TARGET);
        }
    case 1:
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        enemy_validate_retained_target();
        switch (state_timer) {
        case 0:
            if (is_passing_frame((frame_count - re2_flower_one) - play_speed)) {
                swing_count++;
                if ((f32)swing_count >= re2_flower_three) {
                    state_timer = 1;
                    play_speed = re2_flower_zero;
                }
            } else if (is_passing_frame(re2_flower_ten)) {
                if (enemy_check_target_valid() != 0) {
                    if (current_target->select_melee_contact_body(this, re2_flower_one) != 0) {
                        current_target->receive_physical_attack(this, re2_flower_one);
                        current_target->apply_knockback_from_attacker(this, re2_flower_three);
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
