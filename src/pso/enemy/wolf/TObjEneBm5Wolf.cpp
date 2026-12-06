#define TOBJENEBM5WOLF_CPP
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/system/EnemyBmlResource.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "pso/math/FloatRounding.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/npc/NpcAnimationBinding.h"
#include "pso/enemy/TObjEnemy.h"
#include <ginja/ChunkModelNodeCallback.h>
#include <ginja/ChunkModelDraw.h>
#include "types.h"
#include "pso/network/TLobby.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/system/GameModeQueries.h"
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjChara.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/enemy/wolf/TObjEneBm5Wolf.h"
#include "pso/enemy/wolf/TObjEneBm5WolfHelpers.h"
#include <ginja/MatrixReflect.h>
#include <ginja/MatrixTransforms.h>
#include <ginja/AngleLookup.h>
#include "AngleUnits.h"
#include <ginja/DebugFont.h>
#include <ginja/MatrixStack.h>

#include "pso/system/vector.h"
#include "pso/map/CsnQuery.h"
#include "pso/system/SoundEffect.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/system/NinjaTypes.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/boss/goldragon/TBoss8Dragon.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/boss/derolle/TObjBoss2Tunnel_Snapshot.h"
#include "pso/enemy/epsilon/TObjEneEpsilon.h"
#include "pso/enemy/berura/TObjEneRe7Berura.h"
#include <ginja/TextureState.h>
#include "pso/enemy/fly/TObjEneBm3FlyNest.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/object/ambient/TObjCGrass.h"
#include "pso/render/BlobShadow.h"
#include "pso/render/render_util.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include "pso/object/base/ActorCollision.h"
#include "pso/system/task/TMainTask.h"
#include "pso/object/base/TObjBase.h"
#include "pso/object/base/EntityId.h"
#include "pso/enemy/EnemyStateEvent.h"
#include "pso/enemy/EnemyRtIndex.h"
#include "pso/object/base/AttackKind.h"
extern "C" {
BmlResource *bm5_wolf_bml_resource;

EnemyMoveParams bm5_wolf_decision_row = { 225.0f, 0.0f, 0x600, { 0, 0, 0, 0 } };

// clang-format off
CollisionBody bm5_wolf_collider_params[3] = {
    { { 0.0f, 0.0f, 0.0f }, 6.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY },
    { { 0.0f, 0.0f, 0.0f }, 6.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_NO_RESPONSE_PLAYER | COLLISION_BODY_NO_RESPONSE_ENEMY | COLLISION_BODY_NO_RESPONSE_OBJECT | COLLISION_BODY_NO_RESPONSE_ATTACK | COLLISION_BODY_ENEMY },
    { { 0.0f, 0.0f, 0.0f }, 6.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_NO_RESPONSE_PLAYER | COLLISION_BODY_NO_RESPONSE_ENEMY | COLLISION_BODY_NO_RESPONSE_OBJECT | COLLISION_BODY_NO_RESPONSE_ATTACK | COLLISION_BODY_ENEMY },
};
// clang-format on

const char *bm_ene_bm5_wolf_model_names[3] = {
    "bm5_s_kem_body.nj",
    "bm5_s_keml_body.nj",
    NULL,
};

const char *bm_ene_bm5_wolf_motion_names[15] = {
    "dams_bm5_s_kem_body.njm", "deadl_bm5_s_kem_body.njm", "deadr_bm5_s_kem_body.njm",
    "eat_bm5_s_kem_body.njm",  "hoe_bm5_s_kem_body.njm",   "hunt_bm5_s_kem_body.njm",
    "okil_bm5_s_kem_body.njm", "okir_bm5_s_kem_body.njm",  "runb_bm5_s_kem_body.njm",
    "run_bm5_s_kem_body.njm",  "sleep_bm5_s_kem_body.njm", "stdup_bm5_s_kem_body.njm",
    "wait_bm5_s_kem_body.njm", "walk_bm5_s_kem_body.njm",  NULL,
};

BmlResourceDescriptor bm_ene_bm5_wolf_resource_descriptor = {
    "bm_ene_bm5_wolf.bml", bm_ene_bm5_wolf_model_names, bm_ene_bm5_wolf_motion_names, 2, 14,
};

TObjMotionAction wolf_action_table[19] = {
    { MOTION_MODE_LOOP, 0, 12, 0.8f, 0 },  { MOTION_MODE_LOOP, 0, 13, 1.0f, 0 },   { MOTION_MODE_LOOP, 0, 9, 1.0f, 0 },
    { MOTION_MODE_LOOP, 0, 9, 1.0f, 0 },   { MOTION_MODE_ONCE, 0, 10, 0.5f, 0 },   { MOTION_MODE_ONCE, 0, 11, 0.5f, 0 },
    { MOTION_MODE_ONCE, 0, 0, 1.0f, 0 },   { MOTION_MODE_CHAIN, 8, 1, 1.5f, 0 },   { MOTION_MODE_ONCE, 0, 6, 0.5f, 0 },
    { MOTION_MODE_CHAIN, 10, 2, 1.5f, 0 }, { MOTION_MODE_ONCE, 0, 7, 0.5f, 0 },    { MOTION_MODE_ONCE, 0, 4, 0.4f, 0 },
    { MOTION_MODE_ONCE, 0, 5, 1.5f, 0 },   { MOTION_MODE_ONCE, 0, 3, 0.8f, 0 },    { MOTION_MODE_ONCE, 0, 1, 1.0f, 0 },
    { MOTION_MODE_ONCE, 0, 2, 1.0f, 0 },   { MOTION_MODE_CHAIN, 11, 11, 0.5f, 0 }, { MOTION_MODE_ONCE, 0, 5, 1.0f, 0 },
    { MOTION_MODE_ONCE, 0, 9, 1.0f, 0 },
};

const char *bm5_wolf_class_name = "TObjEneBm5Wolf";

static const NpcAnimationBinding bm5_wolf_spawn_descriptor = { NULL, wolf_action_table, 0, 1, 19 };

__declspec(section ".data") player_stats *bm5_wolf_stat_params[2];
__declspec(section ".data") AttackParams *wolf_stat_handle_a_table[2];
__declspec(section ".data") ActorParamBlock *wolf_stat_handle_b_table[2];
__declspec(section ".data") BattleMovementParams *wolf_param_table[2];
s32 bm5_wolf_render_node_index;
s32 bm5_wolf_render_joint_y_rotation;
}
#include <stddef.h>
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "pso/object/TDeadSpot.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/audio/SoundRequests.h"
#include "fused.h"

extern "C" {
Vec bm5_wolf_zero_vector; // zeroed by the resource loader, never read
}

__declspec(section ".data") TObjEneBm5WolfList bm5_wolf_pack_member_list;
__declspec(section ".data") TObjEneBm5WolfList bm5_wolf_instance_list;

TObjEneBm5WolfNode::TObjEneBm5WolfNode() {
    prev = NULL;
    next = NULL;
    entity_id = NO_ENTITY_ID;
}

TObjEneBm5WolfNode::~TObjEneBm5WolfNode() {}

void TObjEneBm5WolfNode::unlink_from(TObjEneBm5WolfNode **head, TObjEneBm5WolfNode **tail) {
    if (prev != NULL) {
        prev->next = next;
    } else {
        *head = next;
    }
    if (next != NULL) {
        next->prev = prev;
        return;
    }
    *tail = prev;
}

void TObjEneBm5WolfNode::append_to(TObjEneBm5WolfNode **head, TObjEneBm5WolfNode **tail) {
    if (*tail != NULL) {
        prev = *tail;
        (*tail)->next = this;
    } else {
        prev = NULL;
        *head = this;
    }
    *tail = this;
    next = NULL;
}

void TObjEneBm5WolfNode::set_owner(TObjEneBm5Wolf *owner) {
    entity_id = owner->get_entity_id();
}

TObjEneBm5Wolf *TObjEneBm5WolfNode::get_owner() {
    return (TObjEneBm5Wolf *)find_entity_by_id(entity_id);
}

TObjEneBm5WolfList::TObjEneBm5WolfList() {
    clear();
}

TObjEneBm5WolfList::~TObjEneBm5WolfList() {}

void TObjEneBm5WolfList::clear() {
    head = NULL;
    tail = NULL;
}

void TObjEneBm5WolfList::append(TObjEneBm5WolfNode *node) {
    node->append_to(&head, &tail);
}

void TObjEneBm5WolfList::remove(TObjEneBm5WolfNode *node) {
    node->unlink_from(&head, &tail);
}

void TObjEneBm5Wolf::load_resources() {
    s32 i;

    if (TObjEneDD::check_v2_mode()) {
        bm5_wolf_bml_resource =
            load_enemy_bml_resource_named(&bm_ene_bm5_wolf_resource_descriptor, "bm_ene_bm5_wolf_a.bml");
    } else {
        bm5_wolf_bml_resource = load_enemy_bml_resource(&bm_ene_bm5_wolf_resource_descriptor);
    }
    bm5_wolf_pack_member_list.clear();
    bm5_wolf_instance_list.clear();
    bm5_wolf_render_node_index = 0;
    bm5_wolf_render_joint_y_rotation = 0;
    bm5_wolf_zero_vector.x = 0.0f;
    bm5_wolf_zero_vector.y = 0.0f;
    bm5_wolf_zero_vector.z = 0.0f;
    for (i = 0; i < 2; i++) {
        bm5_wolf_stat_params[i] = register_boss(wolf_base_stat_ids[i]);
        wolf_stat_handle_a_table[i] = dispatch_shared_handler_b(wolf_attack_stat_ids[i]);
        wolf_stat_handle_b_table[i] = register_object(wolf_resist_stat_ids[i]);
        wolf_param_table[i] = dispatch_shared_handler_a(wolf_param_ids[i]);
    }
    {
        NpcAnimationBinding sp = bm5_wolf_spawn_descriptor;
        sp.motions = bm5_wolf_bml_resource->motions;
        TObjNpcEnemy::register_animated_chunk(9, bm5_wolf_bml_resource->models[1].model,
                                              bm5_wolf_bml_resource->models[0].texlist, &sp,
                                              bm5_wolf_collider_params[0].radius, 0.0f);
        TObjNpcEnemy::register_animated_chunk(0xA, bm5_wolf_bml_resource->models[0].model,
                                              bm5_wolf_bml_resource->models[0].texlist, &sp,
                                              bm5_wolf_collider_params[0].radius, 0.0f);
    }
}

// A random float below range. Dead-stripped from the game: only its literal remains.
static f32 actor_rand_float(TObjChara *actor, s32 range) {
    return (f32)range * actor->random_ratio();
}

void *TObjEneBm5Wolf::create(EnemyPlacement *set_data) {
    return new TObjEneBm5Wolf(tl_04, set_data);
}

void TObjEneBm5Wolf::free_resources() {
    if (bm5_wolf_bml_resource != 0) {
        delete bm5_wolf_bml_resource;
        bm5_wolf_bml_resource = 0;
    }
}

void TObjEneBm5Wolf::add_to_pack_member_list() {
    bm5_wolf_pack_member_list.append(&this->pack_node);
}

void TObjEneBm5Wolf::remove_from_pack_member_list() {
    bm5_wolf_pack_member_list.remove(&this->pack_node);
}

void TObjEneBm5Wolf::add_to_instance_list() {
    bm5_wolf_instance_list.append(&this->instance_node);
}

void TObjEneBm5Wolf::remove_from_instance_list() {
    bm5_wolf_instance_list.remove(&this->instance_node);
}

TObjEneBm5Wolf *TObjEneBm5Wolf::find_pack_leader(s32 id) {
    TObjEneBm5WolfNode *n;
    for (n = bm5_wolf_instance_list.head; n != 0; n = n->next) {
        TObjEneBm5Wolf *w = n->get_owner();
        if (w != 0 && w->group_id == id) {
            return w;
        }
    }
    return 0;
}

#pragma push
#pragma bool off

TObjEneBm5Wolf::TObjEneBm5Wolf(TObject *parent, EnemyPlacement *set_data) : TObjEneDD_ST(parent) {
    s32 n;
    m_name = bm5_wolf_class_name;
    invoke_initialization_hook(set_data);
    select_subtype();
    init_position_vectors();
    init_model(bm5_wolf_collider_params, 1);
    set_action_table(wolf_action_table);
    set_motion_list(bm5_wolf_bml_resource->motions);
    requested_action = 0;
    set_animation(requested_action);
    set_requested_action(requested_action);
    n = is_leader;
    reset_hp(bm5_wolf_stat_params[n != 0], wolf_stat_handle_a_table[n != 0], wolf_stat_handle_b_table[n != 0]);
    add_native_attribute();
    movementParameters = &bm5_wolf_decision_row;
    if (is_leader != 0) {
        initialize_enemy_state(RT_INDEX_BARBAROUS_WOLF);
    } else {
        initialize_enemy_state(RT_INDEX_SAVAGE_WOLF);
    }
    wall_reach = 15.0f;
    enemy_init_acquire_period(20);
    enemy_init_validate_period(20);
    pack_node.set_owner(this);
    add_to_pack_member_list();
    if (is_leader != 0) {
        instance_node.set_owner(this);
        add_to_instance_list();
    }
    leader_id = NO_ENTITY_ID;
    turn_offset = 0;
    VecCopy(&spawn_position, &position);
    VecCopy(&group_anchor, &position);
    desired_speed = 0.0f;
    current_speed = 0.0f;
    status_flags = 0;
    jump_height = 0.0f;
    attack_collider = new TObjCollidable(NULL);
    init_collision_body_parts(attack_collider, &bm5_wolf_collider_params[1], 1);
    reaction_delay = 0;
    reaction_attacker_id = NO_ENTITY_ID;
    set_colliders_contact_low();
    substate = 0;
    state_timer = 0;
    random_phase = 0;
    circle_shift_timer = 0;
    target_heading = 0;
    base_heading = 0;
    stopping_distance = 0.0f;
    circle_radius = 0.0f;
    sink_depth = 0.0f;
    pad_440 = 0.0f;
    work_point.x = 0.0f;
    work_point.y = 0.0f;
    work_point.z = 0.0f;
    work_vector.x = 0.0f;
    work_vector.y = 0.0f;
    work_vector.z = 0.0f;
    pad_45c = 0.0f;
    pad_460 = 0.0f;
    pad_464 = 0.0f;
    near_target = 0;
    update_collision_center();
    update_body_colliders();
    transform_part_positions();
    mode = WOLF_MODE_ANCHOR;
    dispatch_action(mode, ENEMY_STATE_ENTER);
}

#pragma pop

TObjEneBm5Wolf::~TObjEneBm5Wolf() {
    if (attack_collider != NULL) {
        free_collision_body_parts(attack_collider);
        delete attack_collider;
        attack_collider = NULL;
    }
    remove_from_pack_member_list();
    if (is_leader != 0) {
        remove_from_instance_list();
    }
    free_collision_body_parts(this);
}

void TObjEneBm5Wolf::run_task() {
    s16 cur_mode;
    s16 idle_mode;
    s32 delay;
    if (check_demo_mode()) {
        this->update_state();
        return;
    }
    TObject *entity = (TObject *)find_entity_by_id((this->leader_id));
    if (entity != NULL) {
        entity->all_parents_unqueued_for_destruction();
    }
    if (this->update_status_effects() != 4) {
        delay = this->reaction_delay;
        if (delay != 0) {
            this->reaction_delay = (delay - 1);
            if (this->reaction_delay == 0) {
                cur_mode = this->mode;
                if ((cur_mode != WOLF_MODE_DYING) && (cur_mode != WOLF_MODE_DESPAWN)) {
                    this->transition_enemy_state(WOLF_MODE_PACK_REACTION);
                }
            }
        }
        this->update_action_state();
    } else {
        idle_mode = this->mode;
        if (idle_mode == WOLF_MODE_ANCHOR) {
            this->update_action_state();
        } else if (idle_mode == WOLF_MODE_APPEARING) {
            VecCopy(&this->position, &this->home_position);
            this->transition_enemy_state(WOLF_MODE_ROAMING);
            this->update_action_state();
        }
    }
    this->update_collision_center();
    this->submit_default_cursor_candidate();
    this->render_minimap_dot();
}

void TObjEneBm5Wolf::refresh_target() {}

void TObjEneBm5Wolf::run_death_reaction() {
    s16 cur_mode;

    cur_mode = this->mode;
    if ((cur_mode != WOLF_MODE_DYING) && (cur_mode != WOLF_MODE_DESPAWN)) {
        this->transition_enemy_state(WOLF_MODE_DYING);
    }
}

void TObjEneBm5Wolf::run_hit_reaction() {
    if (this->mode != WOLF_MODE_HURT) {
        this->transition_enemy_state(WOLF_MODE_HURT);
    }
}

void TObjEneBm5Wolf::run_miss_reaction() {}

void TObjEneBm5Wolf::update_collision_center() {
    this->body_center.x = (f32)this->position.x;
    this->body_center.y = (f32)((this->jump_height) + (10.0f + this->position.y));
    this->body_center.z = (f32)this->position.z;
    VecCopy(&this->center, &this->body_center);
}

void TObjEneBm5Wolf::update_body_colliders() {
    this->bodies->offset.y = 10.0f + this->jump_height;
}

void TObjEneBm5Wolf::select_subtype() {
    this->group_id = (s32)floor_to_float(this->parameters[0]);
    if (this->parameters[1] >= 1.0f) {
        this->is_leader = 1;
        this->model = bm5_wolf_bml_resource->models[1].model;
        this->texlist = bm5_wolf_bml_resource->models[0].texlist;
        return;
    }
    this->is_leader = 0;
    this->model = bm5_wolf_bml_resource->models[0].model;
    this->texlist = bm5_wolf_bml_resource->models[0].texlist;
}

void TObjEneBm5Wolf::advance_pose_turn(s32 target) {
    s32 d;
    d = angle_diff_s16(this->rotation.y, target);
    if (d > ANGLE_DEGREES(90)) {
        d = ANGLE_DEGREES(90);
    } else if (d < -ANGLE_DEGREES(90)) {
        d = -ANGLE_DEGREES(90);
    }
    if (this->turn_offset * d >= 0) {
        this->turn_offset = approach_angle_limited(this->turn_offset, d, 0x800);
    } else if (this->turn_offset * angle_diff_s16(this->turn_offset, d) >= 0) {
        if (this->turn_offset >= 0) {
            this->turn_offset -= 0x800;
        } else {
            this->turn_offset += 0x800;
        }
    } else {
        this->turn_offset = approach_angle_limited(this->turn_offset, d, 0x800);
    }
    this->turn_offset = (s16)this->turn_offset;
}

void TObjEneBm5Wolf::turn_pose_to_target() {
    f32 x;
    f32 z;
    x = this->position.x + 0.0f * sin_table_lookup(this->rotation.y);
    z = this->position.z + 0.0f * cos_table_lookup(this->rotation.y);
    f32 dx = this->current_target->position.x - x;
    f32 dz = this->current_target->position.z - z;
    z = atan2_float((0, dx), dz);
    advance_pose_turn((s32)(RADIANS_TO_ANGLE * z));
}

void TObjEneBm5Wolf::choose_roaming_destination() {
    Vec dir;
    f32 radius;
    f32 wall_distance;
    CsnHit *hit;
    dir.x = this->position.x - this->group_anchor.x;
    dir.y = 0.0f;
    dir.z = this->position.z - this->group_anchor.z;
    normalize_vector_xz(&dir);
    rotate_xz_pair_by_angle(&dir.x, &dir.z, (s32)(32768.0f * this->random_ratio()) + ANGLE_DEGREES(90));
    radius = 120.0f * this->rand_range(0.3f, 1.0f);
    this->destination.x = (f32)__fmadds(dir.x, radius, this->group_anchor.x);
    this->destination.z = (f32)__fmadds(dir.z, radius, this->group_anchor.z);
    hit = csnVector(&this->body_center, &this->destination, 0x88E0U);
    if (hit != NULL) {
        dir.x = hit->contact->point.x - this->position.x;
        dir.z = hit->contact->point.z - this->position.z;
        wall_distance = normalize_vector_xz(&dir) - 25.0f;
        this->destination.x = (f32)__fmadds(dir.x, wall_distance, this->position.x);
        this->destination.z = (f32)__fmadds(dir.z, wall_distance, this->position.z);
    }
}

void TObjEneBm5Wolf::approach_target(f32 step) {
    f32 desired;
    f32 current;

    current = this->current_speed;
    desired = this->desired_speed;
    if (current != desired) {
        if (current > desired) {
            this->current_speed = (f32)(current - step);
            if (this->current_speed < this->desired_speed) {
                this->current_speed = this->desired_speed;
            }
        } else {
            this->current_speed = (f32)(current + step);
            if (this->current_speed > this->desired_speed) {
                this->current_speed = this->desired_speed;
            }
        }
    }
}

void TObjEneBm5Wolf::calc_rotated_vector(s32 angle, Vec *out, s32 *heading) {
    f32 c;
    f32 s;

    s = sin_table_lookup(angle);
    c = cos_table_lookup(angle);
    out->z = (f32)__fmsubs(c, destination_direction.z, s * destination_direction.x);
    out->x = (f32)__fmadds(s, destination_direction.z, c * destination_direction.x);
    *heading = (s32)(RADIANS_TO_ANGLE * atan2_float(out->x, out->z));
}

void TObjEneBm5Wolf::set_state_by_timer() {
    if (this->random_ratio() < 0.5f) {
        this->transition_enemy_state(WOLF_MODE_CHASING);
        return;
    }
    this->transition_enemy_state(WOLF_MODE_FLANKING);
}

void TObjEneBm5Wolf::set_anim_state() {
    if (this->is_leader != 0) {
        this->transition_enemy_state(WOLF_MODE_HOWLING);
        return;
    }
    this->transition_enemy_state(WOLF_MODE_STANDING);
}

f32 TObjEneBm5Wolf::calc_circle_offset(Vec *target, Vec *out) {
    f32 dx;
    f32 dz;
    dx = position.x - target->x;
    dz = position.z - target->z;
    f32 distSq = __fmadds(dx, dx, dz * dz);
    f32 inv = 1.0f / newton_sqrtf(distSq);
    out->x = dx * inv;
    out->y = 0.0f;
    out->z = dz * inv;
    return distSq * inv;
}

s32 TObjEneBm5Wolf::select_death_direction(s32 *heading) {
    Vec v;
    Vec side;
    s32 ret;
    VecCopy(&v, (const Vec *)&this->velocity.x);
    v.y = 0.0f;
    if (0.0f != normalize_vector_xz(&v)) {
        *heading = (s32)(RADIANS_TO_ANGLE * atan2_float(v.x, v.z));
        side.x = sin_table_lookup(this->rotation.y);
        side.z = cos_table_lookup(this->rotation.y);
        if (is_vec_xz_cross_negative(&side, &v)) {
            ret = 0;
            *heading += ANGLE_DEGREES(90);
        } else {
            ret = 1;
            *heading -= ANGLE_DEGREES(90);
        }
    } else {
        ret = 0;
        *heading = this->rotation.y;
    }
    *heading = (s16)*heading;
    return ret;
}

void TObjEneBm5Wolf::set_attack_flag() {
    this->status_flags |= 0x1;
}

s32 TObjEneBm5Wolf::select_target() {
    if (this->is_leader != 0) {
        return this->select_and_apply_target(350.0f);
    }
    return this->select_and_apply_target(250.0f);
}

s32 TObjEneBm5Wolf::play_variant_sound() {
    if (this->is_leader != 0) {
        return this->update_linked_position(350.0f);
    }
    return this->update_linked_position(250.0f);
}

void TObjEneBm5Wolf::spawn_recoil_dust(Vec *dir) {
    Vec pos;
    VecCopy(&pos, &position);
    pos.x = __fmadds(5.0f, dir->x, pos.x);
    pos.z = __fmadds(5.0f, dir->z, pos.z);
    spawn_particle_effect(&pos, 243);
}

void TObjEneBm5Wolf::play_footsteps() {
    if (this->is_passing_frame(7.0f) || this->is_passing_frame(24.0f)) {
        play_sound_effect(this->remap_sound_for_area(0x3C618), &this->position, 0, 0);

        play_effect_if_v2(-0x1000);
    }
}

void TObjEneBm5Wolf::play_proximity_effect() {
    if (this->is_passing_frame(18.0f)) {
        play_sound_effect(this->remap_sound_for_area(0x3C618), &this->position, 0, 0);
        play_effect_if_v2(-0x1000);
    }
}

f32 TObjEneBm5Wolf::calc_death_slide_speed(f32 speed) {
    return 28.0f / ((this->motion_list[this->action_table[9].motion].motion->nbFrame - 1) / speed);
}

int TObjEneBm5Wolf::get_flag_bit0() {
    return this->entity_id & 0x1;
}

s32 TObjEneBm5Wolf::calc_lunge_aim() {
    f32 dir_x;
    f32 dir_z;
    f32 side_offset;
    if (is_target_unobstructed_from(this->current_target) != 0) {
        this->enemy_copy_target_destination();
        this->update_velocity();
        if (((s32)get_flag_bit0()) != 0) {
            side_offset = 7.0f;
        } else {
            side_offset = -7.0f;
        }
        dir_z = this->destination_direction.z;
        dir_x = this->destination_direction.x;
        this->destination.x = (f32)(this->destination.x + __fmadds(2.0f, dir_x, dir_z * side_offset));
        this->destination.z = (f32)(this->destination.z + __fmsubs(2.0f, dir_z, dir_x * side_offset));
        this->update_velocity();
        return (s32)(RADIANS_TO_ANGLE *
                     atan2_float((f64)this->destination_direction.x, (f64)this->destination_direction.z));
    }
    this->destination_direction.x = sin_table_lookup(this->rotation.y);
    this->destination_direction.y = 0.0f;
    this->destination_direction.z = cos_table_lookup(this->rotation.y);
    VecCopy(&this->destination, &this->position);
    this->destination.x = (f32)__fmadds(30.0f, this->destination_direction.x, this->destination.x);
    this->destination.z = (f32)__fmadds(30.0f, this->destination_direction.z, this->destination.z);
    this->destination_distance = 30.0f;
    return this->rotation.y;
}

void TObjEneBm5Wolf::schedule_pack_reaction(s32 delay, u16 attacker_id) {
    this->reaction_delay = delay;
    this->reaction_attacker_id = attacker_id;
}

void TObjEneBm5Wolf::apply_mourning_zalure() {
    TObjEneBm5Wolf *target = (TObjEneBm5Wolf *)find_entity_by_id(this->leader_id);
    if (target != 0) {
        DirectAttackPayload attack;
        attack.kind = ATTACK_KIND_ZALURE;
        attack.power = 1.0f;
        this->receive_direct_attack(target, attack, 0, -1, -1);
    }
}

void TObjEneBm5Wolf::apply_mourning_jellen() {
    TObjEneBm5Wolf *target = (TObjEneBm5Wolf *)find_entity_by_id(this->leader_id);
    if (target != 0) {
        DirectAttackPayload attack;
        attack.kind = ATTACK_KIND_JELLEN;
        attack.power = 1.0f;
        this->receive_direct_attack(target, attack, 0, -1, -1);
    }
}

void TObjEneBm5Wolf::dispatch_action(u32 state, s32 event) {
    switch (state) {
    case WOLF_MODE_ANCHOR:
        this->anchor_state(event);
        break;
    case WOLF_MODE_APPEARING:
        appearing_state(event);
        break;
    case WOLF_MODE_SLEEPING:
        this->sleeping_state(event);
        break;
    case WOLF_MODE_EMPTY_UNUSED:
        this->empty_state(event);
        break;
    case WOLF_MODE_ALERTED:
        this->alerted_state(event);
        break;
    case WOLF_MODE_STANDING:
        this->standing_state(event);
        break;
    case WOLF_MODE_HOWLING:
        this->howling_state(event);
        break;
    case WOLF_MODE_ROAMING:
        this->roaming_state(event);
        break;
    case WOLF_MODE_CHASING:
        this->chasing_state(event);
        break;
    case WOLF_MODE_FLANKING:
        this->flanking_state(event);
        break;
    case WOLF_MODE_CIRCLING:
        this->circling_state(event);
        break;
    case WOLF_MODE_LUNGE:
        this->update_lunge(event);
        break;
    case WOLF_MODE_RETURNING:
        returning_state(event);
        break;
    case WOLF_MODE_REPOSITIONING:
        this->repositioning_state(event);
        break;
    case WOLF_MODE_PACK_REACTION:
        this->action(event);
        break;
    case WOLF_MODE_HURT:
        this->hurt_state(event);
        break;
    case WOLF_MODE_DYING:
        this->update_dying_state(event);
        break;
    case WOLF_MODE_DESPAWN:
        this->despawn_state(event);
        break;
    }
}

void TObjEneBm5Wolf::anchor_state(s32 event) {
    TObjEneBm5Wolf *leader;

    switch (event) {
    case ENEMY_STATE_ENTER:
        this->state_timer = 0;
        this->set_next_mode(WOLF_MODE_ANCHOR);
        this->set_intangible();
        this->status_flags = (s32)(this->status_flags | 2);
        return;
    case ENEMY_STATE_DECIDE:
        if (this->state_timer > 0) {
            this->transition_enemy_state(WOLF_MODE_APPEARING);
        }
    case ENEMY_STATE_LEAVE:
        return;
    case ENEMY_STATE_UPDATE:
        leader = TObjEneBm5Wolf::find_pack_leader(this->group_id);
        if (leader != 0) {
            this->leader_id = leader->get_entity_id();
        }
        if ((this->is_leader != 0) || (leader == 0)) {
            VecCopy(&this->group_anchor, (const Vec *)&this->spawn_position);
        } else {
            VecCopy(&this->group_anchor, leader->get_spawn_position());
        }
        this->state_timer = (this->state_timer + 1);
        break;
    }
}

void TObjEneBm5Wolf::appearing_state(s32 event) {
    Vec *home = &this->work_point;
    f32 t;

    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 17;
        this->set_next_mode(WOLF_MODE_ROAMING);
        this->set_intangible();
        this->status_flags &= ~3;
        this->status_flags |= 4;
        this->enemy_clear_target();
        this->turn_offset = 0;
        VecCopy(home, &this->position);
        this->position.x = __fnmsubs(100.0f, sin_table_lookup(this->rotation.y), this->position.x);
        this->position.z = __fnmsubs(100.0f, cos_table_lookup(this->rotation.y), this->position.z);
        this->stopping_distance = 3.3333333f;
        this->jump_height = 0.0f;
        this->circle_radius = this->position.y;
        break;
    case ENEMY_STATE_DECIDE:
        if (this->test_motion_held()) {
            if (select_target() != 0) {
                this->transition_enemy_state(WOLF_MODE_ROAMING);
            } else {
                this->transition_enemy_state(WOLF_MODE_SLEEPING);
            }
        }
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        if (!(this->motion_flags & MOTION_BLENDING)) {
            if (this->is_passing_frame(5.0f) || this->is_passing_frame(30.0f)) {
                spawn_particle_effect(&this->position, 243);
            }
            if (this->is_passing_frame(6.0f)) {
                play_sound_effect(this->remap_sound_for_area(0x3E420), &this->position, 0, 0);
            }
            if (this->is_passing_frame(24.0f)) {
                play_sound_effect(this->remap_sound_for_area(0x4003A821), &this->position, 0, 0);
                play_effect_if_v2(-0x500);
            }
            if (this->frame <= 30.0f) {
                t = this->frame - 15.0f;
                this->jump_height = (this->circle_radius + __fmadds(-0.08888889f, t * t, 20.0f)) - this->position.y;
            } else {
                this->stopping_distance *= 0.8f;
            }
            this->position.x = __fmadds(this->stopping_distance, sin_table_lookup(this->rotation.y), this->position.x);
            this->position.z = __fmadds(this->stopping_distance, cos_table_lookup(this->rotation.y), this->position.z);
        }
        this->update_ground_contact();
        this->update_body_colliders();
        break;
    case ENEMY_STATE_LEAVE:
        this->jump_height = 0.0f;
        break;
    }
}

void TObjEneBm5Wolf::sleeping_state(s32 event) {
    TObjEneBm5Wolf *entity;
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 4;
        this->set_next_mode(WOLF_MODE_SLEEPING);
        (this->set_intangible());
        this->enemy_clear_target();
        this->turn_offset = 0;
        this->status_flags = (s32)((this->status_flags) & 0xFFFFFFFE);
        return;
    case ENEMY_STATE_DECIDE:
        if ((this->status_flags) & 1) {
            this->transition_enemy_state(WOLF_MODE_ALERTED);
            return;
            return;
        }
        if (this->current_target != 0) {
            this->enemy_copy_target_destination();
            set_anim_state();
            entity = (TObjEneBm5Wolf *)find_entity_by_id(this->leader_id);
            if (entity != 0) {
                entity->set_attack_flag();
            }
        }
        return;
    case ENEMY_STATE_UPDATE:
        play_variant_sound();
        this->advance_animation();
        (this->update_ground_contact());
        (this->update_body_colliders());
        return;
    case ENEMY_STATE_LEAVE:
        this->status_flags = (s32)((this->status_flags) & 0xFFFFFFFE);
        break;
    }
}

void TObjEneBm5Wolf::alerted_state(s32 event) {
    s32 wait_frames;
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 4;
        this->set_next_mode(WOLF_MODE_ALERTED);
        (this->set_intangible());
        wait_frames = (s32)(((s32)(60.0f * this->random_ratio())) + 10);
        this->substate = wait_frames;
        return;
    case ENEMY_STATE_DECIDE:
        if ((this->substate) <= 0) {
            set_anim_state();
        }
    case ENEMY_STATE_LEAVE:
        return;
        return;
    case ENEMY_STATE_UPDATE:
        this->substate = (s32)((this->substate) - 1);
        play_variant_sound();
        this->advance_animation();
        (this->update_ground_contact());
        (this->update_body_colliders());
        break;
    }
}

void TObjEneBm5Wolf::standing_state(s32 event) {
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 5;
        this->set_next_mode(WOLF_MODE_ROAMING);
        (this->set_intangible());
        this->substate = 0;
        return;
    case ENEMY_STATE_DECIDE:
        if ((this->substate) > 60) {
            this->transition_enemy_state(WOLF_MODE_ROAMING);
        }
    case ENEMY_STATE_LEAVE:
        return;
    case ENEMY_STATE_UPDATE:
        this->substate = (s32)((this->substate) + 1);
        this->advance_animation();
        this->is_passing_frame(7.0f);
        if (enemy_validate_retained_target() != 0) {
            this->enemy_copy_target_destination();
            this->update_velocity();
            turn_pose_to_target();
        } else {
            play_variant_sound();
        }
        (this->update_ground_contact());
        (this->update_body_colliders());
        break;
    }
    return;
}

void TObjEneBm5Wolf::howling_state(s32 event) {
    TObjEneBm5WolfNode *p;
    TObjEneBm5Wolf *r;
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 16;
        set_next_mode(WOLF_MODE_ROAMING);
        this->set_intangible();
        this->substate = 0;
        break;
    case ENEMY_STATE_DECIDE:
        if (this->test_motion_held()) {
            this->transition_enemy_state(WOLF_MODE_ROAMING);
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        (this->substate)++;
        advance_animation();
        if (this->requested_action == 16) {
            is_passing_frame(7.0f);
        } else if (this->requested_action == 11 && is_passing_frame(9.0f)) {
            play_sound_effect(this->remap_sound_for_area(0x3A819), &this->position, 0, 0);
            play_effect_if_v2(-0x200);
        }
        if (this->substate == 60) {
            for (p = bm5_wolf_instance_list.head; p != NULL; p = p->next) {
                r = p->get_owner();
                if (this->group_id == r->get_group_id()) {
                    r->set_attack_flag();
                }
            }
        }
        if (enemy_validate_retained_target() != 0) {
            if (this->requested_action == 16) {
                this->turn_pose_to_target();
            } else {
                this->turn_offset = 0;
            }
        } else {
            play_variant_sound();
        }
        this->update_ground_contact();
        this->update_body_colliders();
        break;
    }
}

void TObjEneBm5Wolf::empty_state(s32 event) {}

#pragma fp_contract on

void TObjEneBm5Wolf::roaming_state(int event) {
    f32 dz;
    f32 walk_speed;
    f32 stop_speed;
    f32 radius;
    f32 dx;
    f32 square;
    s32 angle;
    TObjChara *target;
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 1;
        set_next_mode(WOLF_MODE_ROAMING);
        this->clear_intangible();
        this->state_timer = 0;
        this->substate = WOLF_ROAMING_SUBSTATE_WALK;
        this->random_phase = actor_rand_int(this, 20);
        this->near_target = 0;
        angle = (s32)(65536.0f * this->random_ratio());
        radius = 120.0f * this->random_ratio();
        this->destination.x = (f32)__fmadds(radius, sin_table_lookup(angle), this->group_anchor.x);
        this->destination.z = (f32)__fmadds(radius, cos_table_lookup(angle), this->group_anchor.z);
        this->desired_speed = (f32)__fmadds(0.7f, this->random_ratio(), 0.3f);
        this->current_speed = 0.0f;
        this->stopping_distance = (f32)(2.0f + TObjBoss2Tunnel::calc_scaled_value(512, this->desired_speed));
        this->update_velocity();
        return;
    case ENEMY_STATE_DECIDE:
        if (this->near_target != 0) {
            set_state_by_timer();
        }
    case ENEMY_STATE_LEAVE:
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (play_variant_sound() != 0) {
            target = this->current_target;
            dx = target->position.x - this->position.x;
            dz = target->position.z - this->position.z;
            square = dx * dx;
            square = FUSED_MUL_ADD(dz, dz, square);
            if (square < 22500.0f) {
                this->near_target = 1;
            }
            turn_pose_to_target();
        } else {
            advance_pose_turn(this->rotation.y);
        }
        switch (this->substate) {
        case WOLF_ROAMING_SUBSTATE_WALK:
            play_footsteps();
            this->update_velocity();
            approach_target(0.05f);
            this->state_timer = (this->state_timer + 1);
            if ((this->destination_distance < this->stopping_distance) || (this->state_timer > 100)) {
                this->substate = WOLF_ROAMING_SUBSTATE_SLOW_DOWN;
                this->desired_speed = 0.0f;
            } else if (has_move_failures(20)) {
                this->state_timer = 0;
                choose_roaming_destination();
                this->desired_speed = this->rand_range(0.3f, 1.0f);
                this->stopping_distance = (f32)(2.0f + TObjBoss2Tunnel::calc_scaled_value(512, this->desired_speed));
            }
            this->play_speed = (f32)(1.1f * this->current_speed);
            walk_speed = this->current_speed;
            enemy_turn_and_move_on_ground((s32)(512.0f * walk_speed), walk_speed);
            break;
        case WOLF_ROAMING_SUBSTATE_SLOW_DOWN:
            play_footsteps();
            this->update_velocity();
            approach_target(0.020000001f);
            if (this->current_speed <= 0.1f) {
                this->substate = WOLF_ROAMING_SUBSTATE_REST;
                this->state_timer = (s32)this->rand_range(240.0f, 360.0f);
                this->requested_action = 0;
            }
            this->play_speed = (f32)(1.1f * this->current_speed);
            stop_speed = this->current_speed;
            enemy_turn_and_move_on_ground((s32)(512.0f * stop_speed), stop_speed);
            break;
        case WOLF_ROAMING_SUBSTATE_REST:
            this->requested_action = 0;
            this->state_timer = (this->state_timer - 1);
            if (this->state_timer <= 0) {
                choose_roaming_destination();
                this->desired_speed = this->rand_range(0.3f, 1.0f);
                this->current_speed = 0.0f;
                this->stopping_distance = (f32)(2.0f + TObjBoss2Tunnel::calc_scaled_value(512, this->desired_speed));
                this->substate = WOLF_ROAMING_SUBSTATE_WALK;
                this->requested_action = 1;
            }
            this->update_ground_contact();
            break;
        }
        this->check_collisions();
        break;
    }
}

#pragma fp_contract reset

void TObjEneBm5Wolf::chasing_state(s32 event) {
    f32 slowed_speed;
    f32 speed;
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 2;
        this->set_next_mode(WOLF_MODE_CHASING);
        this->clear_intangible();
        this->desired_speed = 1.6f;
        this->substate = 0;
        break;
    case ENEMY_STATE_DECIDE:
        if (this->current_target == NULL) {
            this->transition_enemy_state(WOLF_MODE_ROAMING);
            break;
        }
        if (this->has_move_failures(10)) {
            this->transition_enemy_state(WOLF_MODE_FLANKING);
            break;
        }
        if ((this->substate == 0) && this->is_passing_frame(this->frame_count - 1.0f) &&
            (this->destination_distance < 90.0f)) {
            this->transition_enemy_state(WOLF_MODE_CIRCLING);
            break;
        }
    case ENEMY_STATE_LEAVE:
    case 1:
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        if (this->is_passing_frame(5.0f)) {
            spawn_particle_effect(&this->position, 243);
        }
        if ((s16)this->requested_action == 2) {
            play_proximity_effect();
        }
        if (validate_target() != 0) {
            this->enemy_copy_target_destination();
            this->update_velocity();
            if (this->frame >= 15.0f) {
                this->current_speed *= 0.9f;
                this->play_speed = (f32)(0.8f * this->current_speed);
                slowed_speed = this->current_speed;
                enemy_turn_and_move_on_ground((768.0f * slowed_speed), slowed_speed);
            } else {
                approach_target(0.1f);
                this->play_speed = (f32)(0.8f * this->current_speed);
                speed = this->current_speed;
                enemy_turn_and_move_on_ground((768.0f * speed), speed);
            }
            turn_pose_to_target();
            this->check_collisions();
        }
        break;
    }
}

void TObjEneBm5Wolf::flanking_state(s32 event) {
    s32 *ang = &this->target_heading;
    Vec *dst = &this->work_point;
    Vec *src = &this->work_vector;
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 3;
        set_next_mode(WOLF_MODE_FLANKING);
        this->clear_intangible();
        this->desired_speed = 2.0f;
        this->substate = 0;
        this->state_timer = 0;
        calc_rotated_vector(ANGLE_DEGREES(40), src, ang);
        VecCopy(dst, src);
        this->base_heading = *ang;
        break;
    case ENEMY_STATE_DECIDE:
        if (this->current_target == 0U) {
            this->transition_enemy_state(WOLF_MODE_ROAMING);
        } else if (is_passing_frame(this->frame_count - 1.0f) && this->destination_distance < 90.0f) {
            this->transition_enemy_state(WOLF_MODE_CIRCLING);
        }
        break;
    case ENEMY_STATE_LEAVE:
    case 1:
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (validate_target() != 0) {
            if (is_passing_frame(5.0f)) {
                spawn_particle_effect(&this->position, 243);
            }
            this->play_proximity_effect();
            if (is_passing_frame(15.0f)) {
                this->enemy_copy_target_destination();
                this->update_velocity();
                if (this->state_timer == 0) {
                    this->state_timer = 1;
                    calc_rotated_vector(-ANGLE_DEGREES(40), src, ang);
                } else {
                    this->state_timer = 0;
                    calc_rotated_vector(ANGLE_DEGREES(40), src, ang);
                }
            }
            if (is_passing_frame(this->frame_count - 1.0f)) {
                VecCopy(dst, src);
                this->base_heading = *ang;
            }
            this->rotation.y = approach_angle_limited(this->rotation.y, this->base_heading, 0x800);
            this->rotation.y = (s16)this->rotation.y;
            if (this->frame >= 15.0f) {
                this->current_speed *= 0.9f;
                this->play_speed = 0.5f * this->current_speed;
                this->move_with_wall_slide_on_ground(dst->x, dst->z, this->current_speed);
            } else {
                approach_target(1.0f);
                this->play_speed = 0.5f * this->current_speed;
                this->move_with_wall_slide_on_ground(dst->x, dst->z, this->current_speed);
            }
            this->turn_pose_to_target();
            this->check_collisions();
        }
        break;
    }
}

void TObjEneBm5Wolf::circling_state(s32 event) {
    Vec *b;
    Vec *a;
    f32 vx;
    f32 vz;
    a = &this->work_point;
    b = &this->work_vector;
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 1;
        this->set_next_mode(WOLF_MODE_CIRCLING);
        this->clear_intangible();
        this->desired_speed = 0.7f;
        this->substate = 0;
        this->state_timer = 0;
        this->random_phase = WOLF_CIRCLING_RANDOM_PHASE_START;
        this->circle_shift_timer = 0;
        this->target_heading = 0;
        this->stopping_distance = 0.0f;
        this->circle_radius = 0.0f;
        a->x = 0.0f;
        a->y = 0.0f;
        a->z = 0.0f;
        b->x = 0.0f;
        b->y = 0.0f;
        b->z = 0.0f;
        this->set_active();
        break;
    case ENEMY_STATE_DECIDE:
        if (this->current_target == NULL) {
            this->transition_enemy_state(WOLF_MODE_ROAMING);
            break;
        }
        if (this->substate > 450) {
            this->substate = 0;
            if (this->random_ratio() < 0.5f) {
                this->transition_enemy_state(WOLF_MODE_LUNGE);
            }
        } else if (this->substate > 45) {
            f32 dz = this->position.z - this->current_target->position.z;
            f32 dx = this->position.x - this->current_target->position.x;
            f32 d = __fmadds(dx, dx, dz * dz);
            if (d >= 10000.0f) {
                set_state_by_timer();
            } else if (d < 900.0f) {
                this->transition_enemy_state(WOLF_MODE_LUNGE);
            } else {
                f32 c;
                vx = sin_table_lookup(this->current_target->rotation.y);
                c = cos_table_lookup(this->current_target->rotation.y);
                vz = __fmadds(vx, b->x, c * b->z);
                if (vz < cos_table_lookup(ANGLE_DEGREES(150))) {
                    this->transition_enemy_state(WOLF_MODE_LUNGE);
                }
            }
        }
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        if (validate_target() != 0) {
            if (this->random_phase == WOLF_CIRCLING_RANDOM_PHASE_START) {
                Vec fwd;
                Vec to;
                this->random_phase = WOLF_CIRCLING_RANDOM_PHASE_CIRCLE;
                VecCopy(a, &this->current_target->position);
                this->stopping_distance = calc_circle_offset(a, b);
                this->circle_radius = this->rand_range(50.0f, 80.0f);
                fwd.x = sin_table_lookup(this->rotation.y);
                fwd.y = 0.0f;
                fwd.z = cos_table_lookup(this->rotation.y);
                to.x = this->current_target->position.x - this->position.x;
                to.y = 0.0f;
                to.z = this->current_target->position.z - this->position.z;
                if (is_vec_xz_cross_negative(&fwd, &to)) {
                    this->target_heading = -1;
                } else {
                    this->target_heading = 1;
                }
            }
            this->substate++;
            play_footsteps();
            if (this->circle_shift_timer > 0) {
                this->circle_shift_timer--;
                if (this->target_heading > 0) {
                    this->stopping_distance -= 0.5f;
                } else {
                    this->stopping_distance += 0.5f;
                }
            } else {
                f32 cur = this->stopping_distance;
                f32 tgt = this->circle_radius;
                f32 diff = cur - tgt;
                if (diff > 0.2f) {
                    this->stopping_distance = cur - 0.2f;
                } else if (diff < -0.2f) {
                    this->stopping_distance += 0.2f;
                } else {
                    this->stopping_distance = tgt;
                }
            }
            switch (this->random_phase) {
            case WOLF_CIRCLING_RANDOM_PHASE_CIRCLE: {
                this->desired_speed = 0.7f;
                approach_target(0.12f);
                calc_circle_offset(a, b);
                if (this->target_heading >= 0) {
                    vx = b->z;
                    vz = -b->x;
                } else {
                    vz = b->x;
                    vx = -b->z;
                }
                if (this->has_move_failures(1)) {
                    this->set_active();
                } else {
                    this->clear_active_flags();
                }
                this->move_with_wall_slide_on_ground(vx, vz, this->current_speed);
                if (this->has_move_failures(10)) {
                    this->state_timer = 0;
                    this->random_phase = WOLF_CIRCLING_RANDOM_PHASE_BLOCKED;
                }
                break;
            }
            case WOLF_CIRCLING_RANDOM_PHASE_BLOCKED: {
                s32 ang;
                f32 sx;
                f32 cz;
                this->desired_speed = 0.5f;
                approach_target(0.12f);
                this->state_timer++;
                if (this->state_timer >= 40) {
                    ang = this->rotation.y;
                } else {
                    ang = this->rotation.y + (this->target_heading << 11);
                }
                sx = sin_table_lookup(ang);
                cz = cos_table_lookup(ang);
                if (this->has_move_failures(2)) {
                    this->state_timer = 0;
                    this->set_active();
                } else {
                    this->clear_active_flags();
                }
                this->move_with_wall_slide_on_ground(sx, cz, this->current_speed);
                if (this->state_timer >= 80) {
                    this->random_phase = WOLF_CIRCLING_RANDOM_PHASE_START;
                }
                break;
            }
            }
            this->rotation.y =
                approach_angle_limited(this->rotation.y,
                                       (s32)(RADIANS_TO_ANGLE * atan2_float(this->position.x - this->prev_position.x,
                                                                            this->position.z - this->prev_position.z)),
                                       0x200);
            this->rotation.y = (s16)this->rotation.y;
            this->play_speed = 1.1f * this->current_speed;
            this->turn_pose_to_target();
            this->check_collisions();
            if (this->bodies->flags &
                (COLLISION_BODY_TOUCHES_PLAYER | COLLISION_BODY_TOUCHES_ENEMY | COLLISION_BODY_TOUCHES_OBJECT)) {
                this->circle_shift_timer = 20;
            }
        }
        break;
    case ENEMY_STATE_LEAVE:
        this->clear_active_flags();
        break;
    }
}

void TObjEneBm5Wolf::update_lunge(s32 event) {
    f32 t;
    f32 lunge_speed;
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 12;
        this->set_next_mode(WOLF_MODE_REPOSITIONING);
        this->clear_intangible();
        this->status_flags = (s32)(this->status_flags & 0xFFFFFFFD);
        this->status_flags = (this->status_flags | 4);
        this->substate = WOLF_LUNGE_SUBSTATE_LEAP;
        this->state_timer = 0;
        this->target_heading = calc_lunge_aim();
        this->base_heading = 0;
        if (this->destination_distance > 40.0f) {
            this->destination_distance = 40.0f;
        }
        lunge_speed = this->destination_distance / 13.333333f;
        this->desired_speed = lunge_speed;
        this->current_speed = lunge_speed;
        this->near_target = 0;
        this->jump_height = 0.0f;
        this->stopping_distance = (f32)this->position.y;
        this->sink_depth = 20.0f;
        this->circle_radius = -0.08888889f;
        return;
    case ENEMY_STATE_DECIDE:
        if (this->substate == WOLF_LUNGE_SUBSTATE_DONE) {
            this->transition_enemy_state(WOLF_MODE_REPOSITIONING);
        }
        break;
    case ENEMY_STATE_UPDATE:
        switch (this->substate) {
        case WOLF_LUNGE_SUBSTATE_LEAP:
            this->advance_animation();
            if (this->test_motion_held()) {
                if (this->near_target != 0) {
                    this->substate = WOLF_LUNGE_SUBSTATE_DONE;
                } else {
                    this->substate = WOLF_LUNGE_SUBSTATE_RECOVER;
                    this->state_timer = 0;
                }
            }
            if (this->is_passing_frame(5.0f)) {
                spawn_particle_effect(&this->position, 243);
            }
            if (this->is_passing_frame(6.0f)) {
                play_sound_effect(this->remap_sound_for_area(0x3E420), &this->position, 0, 0);
            }
            if (this->is_passing_frame(24.0f)) {
                play_sound_effect(this->remap_sound_for_area(0x4003A821), &this->position, 0, 0);
                play_effect_if_v2(-0x500);
            }
            if (this->is_passing_frame(20.0f)) {
                this->near_target = 0;
                if (enemy_validate_retained_target() != 0) {
                    if (this->current_target->select_melee_contact_body(this, 1.0f) != 0) {
                        this->current_target->receive_physical_attack(this, 1.0f);
                        this->current_target->apply_knockback_from_attacker(this, 7.0f);
                        this->near_target = 1;
                        if (TObjEneDD::check_v2_mode() && (this->random_ratio() <= 0.1f)) {
                            if (this->is_leader != 0) {
                                TObjEneDD::inflict_paralysis(this, this->current_target);
                            } else {
                                TObjEneDD::inflict_slow(this, this->current_target);
                            }
                        }
                    }
                }
            }
            approach_target(0.1f);
            this->rotation.y = approach_angle_limited(this->rotation.y, this->target_heading, 0x1000);
            this->rotation.y = (s32)(s16)this->rotation.y;
            advance_pose_turn(this->rotation.y);
            if (this->frame <= 30.0f) {
                this->move_with_wall_slide_on_ground(this->destination_direction.x, this->destination_direction.z,
                                                     this->current_speed);
                t = this->frame - 15.0f;
                this->jump_height =
                    (f32)((this->stopping_distance + __fmadds(this->circle_radius, t * t, 20.0f)) - this->position.y);
            } else {
                if (this->near_target == 0) {
                    this->current_speed *= 0.8f;
                    this->move_with_wall_slide_on_ground(this->destination_direction.x, this->destination_direction.z,
                                                         this->current_speed);
                }
                this->jump_height = 0.0f;
            }
            break;
        case WOLF_LUNGE_SUBSTATE_RECOVER:
            this->advance_animation();
            this->state_timer = (this->state_timer + 1);
            if (this->state_timer >= 10) {
                this->substate = WOLF_LUNGE_SUBSTATE_DONE;
            }
            advance_pose_turn(this->rotation.y);
            if (this->near_target == 0) {
                this->current_speed *= 0.8f;
                this->move_with_wall_slide_on_ground(this->destination_direction.x, this->destination_direction.z,
                                                     this->current_speed);
            }
            break;
        }
        this->check_collisions();
        return;
    case ENEMY_STATE_LEAVE:
        this->jump_height = 0.0f;
        break;
    }
}

void TObjEneBm5Wolf::returning_state(s32 event) {
    Vec *home = &this->work_vector;
    f32 lim = this->stopping_distance;
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 1;
        this->set_next_mode(WOLF_MODE_RETURNING);
        this->clear_intangible();
        this->desired_speed = 1.6f;
        this->substate = 0;
        VecCopy(home, &this->position);
        TObjBoss2Tunnel::calc_scaled_value(512, 1.6f);
        this->base_heading = this->rotation.y;
        if (this->enemy_has_live_target() != 0) {
            Vec a;
            Vec d;
            TObjChara *t;
            a.x = sin_table_lookup(this->rotation.y);
            a.z = cos_table_lookup(this->rotation.y);
            t = this->current_target;
            d.x = t->position.x - this->position.x;
            d.z = t->position.z - this->position.z;
            if (is_vec_xz_cross_negative(&a, &d)) {
                this->target_heading = 0x5000;
            } else {
                this->target_heading = -0x5000;
            }
        } else if (this->random_ratio() < 0.5f) {
            this->target_heading = 0x5000;
        } else {
            this->target_heading = -0x5000;
        }
        this->target_heading = this->target_heading + this->base_heading;
        break;
    case ENEMY_STATE_DECIDE:
        if (this->current_target == NULL || this->substate > 150) {
            this->transition_enemy_state(WOLF_MODE_ROAMING);
        } else if (this->destination_distance < lim) {
            this->transition_enemy_state(WOLF_MODE_CIRCLING);
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        this->substate++;
        this->advance_animation();
        if (validate_target() != 0) {
            play_footsteps();
            this->target_heading = approach_angle_limited(this->target_heading, this->base_heading, 0x100);
            this->destination.x = __fmadds(90.0f, sin_table_lookup(this->target_heading), home->x);
            this->destination.z = __fmadds(90.0f, cos_table_lookup(this->target_heading), home->z);
            this->update_velocity();
            approach_target(0.2f);
            this->play_speed = 1.1f * this->current_speed;
            enemy_turn_and_move_on_ground(0x500, this->current_speed);
            this->turn_pose_to_target();
            this->check_collisions();
        }
        break;
    }
}

void TObjEneBm5Wolf::repositioning_state(s32 event) {
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 0;
        this->set_next_mode(WOLF_MODE_REPOSITIONING);
        this->clear_intangible();
        this->substate = WOLF_REPOSITIONING_SUBSTATE_PICK_DIRECTION;
        this->target_heading = 0;
        this->state_timer = 0;
        return;
    case ENEMY_STATE_DECIDE:
        if (this->substate == WOLF_REPOSITIONING_SUBSTATE_DONE) {
            if (this->current_target != 0U) {
                this->transition_enemy_state(WOLF_MODE_CIRCLING);
            } else {
                this->transition_enemy_state(WOLF_MODE_ROAMING);
            }
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        switch (this->substate) {
        case WOLF_REPOSITIONING_SUBSTATE_PICK_DIRECTION: {
            f32 dx;
            f32 dz;
            this->target_heading = ((this->state_timer >> 1) << 12) + 0x1800;
            if (this->state_timer & 1) {
                this->target_heading = -this->target_heading;
            }
            if (get_flag_bit0() == 0) {
                this->target_heading = -this->target_heading;
            }
            this->target_heading += this->rotation.y;
            (this->state_timer)++;
            if (this->state_timer > 8) {
                this->substate = WOLF_REPOSITIONING_SUBSTATE_DONE;
            }
            dx = 16.0f * sin_table_lookup(this->target_heading);
            dz = 16.0f * cos_table_lookup(this->target_heading);
            this->attack_collider->position.x = this->position.x + dx;
            this->attack_collider->position.y = this->position.y;
            this->attack_collider->position.z = this->position.z + dz;
            this->attack_collider->update_collisions();
            if (!(this->attack_collider->bodies->flags &
                  (COLLISION_BODY_TOUCHES_PLAYER | COLLISION_BODY_TOUCHES_ENEMY | COLLISION_BODY_TOUCHES_OBJECT))) {
                dx *= 2.0f;
                dz *= 2.0f;
                if (this->enemy_probe_wall_ahead(dx, dz, 1.0f) == NULL) {
                    Vec v;
                    VecCopy(&v, &this->body_center);
                    v.x += dx;
                    v.z += dz;
                    if (csnVectorUnder(&v, this->ground_candidates.groups, 0x15) != NULL) {
                        this->substate = WOLF_REPOSITIONING_SUBSTATE_HOP;
                        this->requested_action = 18;
                        this->destination_direction.x = sin_table_lookup(this->target_heading);
                        this->destination_direction.y = 0.0f;
                        this->destination_direction.z = cos_table_lookup(this->target_heading);
                    }
                }
            }
            break;
        }
        case WOLF_REPOSITIONING_SUBSTATE_HOP:
            if (this->test_motion_held()) {
                select_target();
                this->substate = WOLF_REPOSITIONING_SUBSTATE_DONE;
            }
            play_proximity_effect();
            this->move_with_wall_slide_on_ground(this->destination_direction.x, this->destination_direction.z, 1.8f);
            this->rotation.y = approach_angle_limited(this->rotation.y, this->target_heading, 0xF00);
            advance_pose_turn(this->target_heading);
            this->check_collisions();
            break;
        }
        break;
    }
}

void TObjEneBm5Wolf::action(s32 event) {
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->clear_intangible();
        this->set_next_mode(WOLF_MODE_ROAMING);
        this->requested_action = 11;
        this->substate = 0;
        TObjEneBm5Wolf::find_pack_leader(this->group_id);
        return;
    case ENEMY_STATE_DECIDE:
        if (this->test_motion_held()) {
            this->transition_enemy_state(WOLF_MODE_ROAMING);
        }
    case ENEMY_STATE_LEAVE:
        return;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        advance_pose_turn(this->rotation.y);
        if (this->is_passing_frame(10.0f)) {
            play_sound_effect(this->remap_sound_for_area(0x3AA1A), &this->position, 0, 0);
            play_effect_if_v2(-0x100);
        }
        this->substate = (this->substate + 1);
        if (this->substate == 30) {
            apply_mourning_zalure();
        } else if (this->substate == 40) {
            apply_mourning_jellen();
        }
        this->check_collisions();
        break;
    }
}

void TObjEneBm5Wolf::hurt_state(s32 event) {
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->clear_intangible();
        debug_effect_hook(241);
        this->state_timer = 0;
        this->target_heading = 0;
        this->requested_action = 6;
        this->substate = 0;
        if (this->referenceHp - this->hp < 20) {
            play_sound_effect(this->remap_sound_for_area(0x3AB1B), &this->position, 0, 0);
            play_effect_if_v2(-0x500);
        }
        this->set_active();
        break;
    case ENEMY_STATE_DECIDE:
        if ((this->motion_flags) & MOTION_HELD) {
            switch (this->next_mode) {
            case WOLF_MODE_LUNGE:
                this->transition_enemy_state(WOLF_MODE_REPOSITIONING);
                break;
            case WOLF_MODE_SLEEPING:
                this->transition_enemy_state(WOLF_MODE_ROAMING);
                break;
            default:
                this->transition_enemy_state(this->next_mode);
                break;
            }
        }
        break;
    case ENEMY_STATE_UPDATE: {
        Vec v;
        this->advance_animation();
        VecCopy(&v, (const Vec *)&this->velocity.x);
        {
            f32 c = normalize_vector_xz(&v);
            this->move_with_wall_slide_on_ground(v.x, v.z, c);
        }
        if (this->substate == 0) {
            this->velocity.x *= 0.5f;
            this->velocity.z *= 0.5f;
        } else {
            this->velocity.x *= 0.9f;
            this->velocity.z *= 0.9f;
            this->rotation.y = approach_angle_limited(this->rotation.y, this->target_heading, 0x300);
            this->rotation.y = (s16)this->rotation.y;
            if (this->is_passing_frame(22.0f)) {
                spawn_recoil_dust(&v);
            }
        }
        this->check_collisions();
        break;
    }
    case ENEMY_STATE_LEAVE:
        this->clear_attack_receipts();
        this->clear_active_flags();
        break;
    }
}

void TObjEneBm5Wolf::update_dying_state(s32 event) {
    s32 *tgt;
    TObjEneBm5WolfNode *n;
    TObjEneBm5Wolf *e;
    f32 k;
    Vec pos;
    Vec vel;
    f32 c;
    tgt = &this->target_heading;
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->clear_intangible();
        this->refresh_and_send_entity_flags();
        play_sound_effect(this->remap_sound_for_area(0x3AD1D), &this->position, 0, 0);
        play_effect_if_v2(-0x300);
        if (select_death_direction(tgt) == 0) {
            this->requested_action = 15;
        } else {
            this->requested_action = 14;
        }
        debug_effect_hook(241);
        this->substate = WOLF_DYING_SUBSTATE_FALL_DOWN;
        this->stopping_distance = calc_death_slide_speed(this->action_table[9].speed);
        this->wall_reach = this->sink_depth = 0.0f;
        if (this->is_leader != 0) {
            k = 50.0f;
            for (n = bm5_wolf_pack_member_list.head; n != NULL; n = n->next) {
                e = n->get_owner();
                if (e != NULL && e->group_id == this->group_id) {
                    e->schedule_pack_reaction((s32)(k * this->random_ratio()) + 20, this->attacker_id);
                }
            }
        }
        this->set_active();
        break;
    case ENEMY_STATE_DECIDE:
        if (this->substate == WOLF_DYING_SUBSTATE_DONE) {
            this->transition_enemy_state(WOLF_MODE_DESPAWN);
        }
        break;
    case 1:
        break;
    case ENEMY_STATE_UPDATE:
        switch (this->substate) {
        case WOLF_DYING_SUBSTATE_FALL_DOWN:
            this->advance_animation();
            if (this->test_motion_held()) {
                this->substate = WOLF_DYING_SUBSTATE_SINK;
                pos.y = 0.0f;
                if (this->requested_action == 14) {
                    pos.x = 12.0f;
                    pos.z = -10.0f;
                } else {
                    pos.x = -12.0f;
                    pos.z = -10.0f;
                }
                rotate_xz_pair_by_angle(&pos.x, &pos.z, this->rotation.y);
                vec3_add_to(&pos, &this->position);
                spawn_dead_spot_kind2_scale7_5(&pos, 50);
                spawn_effect_at_ground(&pos, 70);
            }
            this->rotation.y = approach_angle_limited(this->rotation.y, *tgt, 0x300);
            this->rotation.y = (s16)this->rotation.y;
            if (this->wall_reach < 28.0f) {
                this->wall_reach = this->wall_reach + this->stopping_distance;
            }
            VecCopy(&vel, (const Vec *)&this->velocity.x);
            c = normalize_vector_xz(&vel);
            this->move_clamped_on_ground(vel.x, vel.z, c);
            if (this->is_passing_frame(22.0f)) {
                spawn_recoil_dust(&vel);
            }
            this->velocity.x *= 0.8f;
            this->velocity.z *= 0.8f;
            advance_pose_turn(this->rotation.y);
            this->update_body_colliders();
            break;
        case WOLF_DYING_SUBSTATE_SINK:
            this->position.y -= 0.1f;
            this->sink_depth += 0.1f;
            if (this->sink_depth > 20.0f) {
                this->substate = WOLF_DYING_SUBSTATE_DONE;
            }
            break;
        }
        break;
    case ENEMY_STATE_LEAVE:
        this->clear_active_flags();
        break;
    }
}

void TObjEneBm5Wolf::despawn_state(s32 msg) {
    switch (msg) {
    case ENEMY_STATE_UPDATE:
        return;
    case ENEMY_STATE_DECIDE:
        queue_destruction();
        break;
    }
}

void TObjEneBm5Wolf::advance_spawn_timer(NJS_OBJECT *) {
    if (((s32)bm5_wolf_render_node_index >= 22) && ((s32)bm5_wolf_render_node_index < 24)) {
        rotate_matrix_y(0, bm5_wolf_render_joint_y_rotation);
    }
    bm5_wolf_render_node_index += 1;
}

void TObjEneBm5Wolf::render() {
    s32 rot[3];
    s32 detail;
    if (check_demo_mode()) {
        this->render_debug();
        return;
    }
    if (!(this->status_flags & 2) && ((s16)this->mode != WOLF_MODE_DESPAWN)) {
        if (is_online()) {
            detail = this->classify_actor_view_detail(view_detail_near_depth, view_detail_far_depth, 20.0f);
        } else if (this->update_object_view_visibility(400.0f, 20.0f) != 0) {
            detail = 1;
        } else {
            detail = 0;
        }
        if (detail != 0) {
            if ((s16)this->mode != WOLF_MODE_DYING) {
                direction_to_rotation_xz((u8 *)&this->ground_normal, &rot[0], &rot[2]);
                push_matrix();
                post_translate_matrix(&this->position.x);
                translate_matrix(0, 0.0f, 0.3f, 0.0f);
                rotate_matrix_z(0, rot[2]);
                rotate_matrix_x(0, rot[0]);
                rotate_matrix_y(0, this->rotation.y);
                translate_matrix(0, 0.0f, 0.0f, -10.0f);
                scale_matrix(0, 1.2f, 1.0f, 3.0f);
                rotate_matrix_x(0, -ANGLE_DEGREES(90));
                draw_blob_shadow(0);
                pop_matrix();
            }
            this->update_secondary_light();
            set_texture_list(this->texlist);
            push_matrix();
            post_translate_matrix(&this->position.x);
            rotate_matrix_y(0, this->rotation.y);
            translate_matrix(0, 0.0f, 0.0f, -10.0f);
            if (this->status_flags & 4) {
                translate_matrix(0, 0.0f, this->jump_height, 0.0f);
            }
            bm5_wolf_render_node_index = 0;
            bm5_wolf_render_joint_y_rotation = -(this->turn_offset / 2);
            set_chunk_model_node_callback(TObjEneBm5Wolf::advance_spawn_timer);
            TObjEneDD::enable_model_depth_write();
            toggle_particle_effect();
            if (detail == 1) {
                this->draw();
            } else {
                this->draw_motion_model();
            }
            set_chunk_model_node_callback(NULL);
            pop_matrix();
            this->update_primary_light();
        }
        end_effect_render();
    }
}

void TObjEneBm5Wolf::update_state() {
    s32 old_subtype;

    if (this->get_target_info() != 0) {
        old_subtype = this->is_leader;
        this->select_subtype();
        if (old_subtype != this->is_leader) {
            if (old_subtype != 0) {
                this->remove_from_instance_list();
            } else {
                this->add_to_instance_list();
            }
        }
        this->update_collision_center();
    }
}

#pragma push
#pragma opt_common_subs off
#pragma pool_data off

void TObjEneBm5Wolf::render_debug() {
    f32 frame;
    s32 idx;
    u32 n;
    NJS_MOTION *motion;
    TObjEneBm5Wolf *leader;

    if (this->get_target_info() != 0) {
        debug_printf_at(pack_debug_text_position(0, 0), "GROUP:%2d", this->group_id);
        if (this->is_leader != 0) {
            debug_printf_at(pack_debug_text_position(0, 1), "L/M:LEADER");
        } else {
            debug_printf_at(pack_debug_text_position(0, 1), "L/M:MEMBER");
        }
    }
    if (this->update_object_view_visibility(400.0f, 20.0f) != 0) {
        this->draw_ground_shadow(0, 0);
        set_texture_list(this->texlist);
        push_matrix();
        post_translate_matrix(&this->position.x);
        rotate_matrix_y(0, this->rotation.y);
        idx = (s32)this->parameters[3];
        if (idx < 0) {
            idx = 0;
        } else if (idx >= 19) {
            idx = 18;
        }
        motion = this->motion_list[this->action_table[idx].motion].motion;
        frame = this->parameters[4];
        if (frame < 0.0f) {
            frame = 0.0f;
        } else {
            n = motion->nbFrame;
            if (frame > (n - 1)) {
                frame = (f32)n;
            }
        }
        translate_matrix(0, 0.0f, 0.0f, -10.0f);
        toggle_particle_effect();
        set_motion_packed_rotation();
        draw_model_motion(this->model, motion, frame);
        clear_motion_packed_rotation();
        end_effect_render();
        pop_matrix();
    }
    leader = TObjEneBm5Wolf::find_pack_leader(this->group_id);
    if (leader != 0) {
        debug_draw_line(&this->body_center, &leader->body_center, 0xFFC0C0C0, 0xFF6060FF);
        return;
    }
    {
        Vec v;
        VecCopy(&v, &this->body_center);
        v.y += 50.0f;
        debug_draw_line(&this->body_center, &v, 0xFFC0C0C0, 0xFF6060FF);
    }
}

#pragma pop

void TObjEneBm3FlyNest::render_shadows() {}
