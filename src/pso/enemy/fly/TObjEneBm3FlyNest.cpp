#include "pso/enemy/EnemyPlacement.h"
#include "pso/system/SoundEffect.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/system/EnemyBmlResource.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/npc/NpcAnimationBinding.h"
#include <ginja/ChunkModelNodeCallback.h>
#include <ginja/ChunkModelDraw.h>
#include "pso/system/vector.h"
#include "types.h"
#include "pso/enemy/fly/TObjEneBm3FlyNest_CarryFly.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjChara.h"
#include "pso/enemy/fly/TObjEneBm3Fly.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/system/GameModeQueries.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/enemy/fly/TObjEneBm3FlyNest.h"
#include <ginja/MatrixReflect.h>
#include "pso/object/base/TObjCharaHelpers.h"
#include <ginja/MatrixTransforms.h>
#include <ginja/DebugFont.h>
#include <ginja/ProjectedStripDraw.h>
#include <ginja/MatrixStack.h>

#include "pso/enemy/dd/TObjEneDD_ST.h"
#include <stddef.h>
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/boss/goldragon/TBoss8Dragon.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/boss/derolle/TObjBoss2Tunnel_Snapshot.h"
#include "pso/enemy/panarms/TObjEnePanarms.h"
#include "pso/enemy/berura/TObjEneRe7Berura.h"
#include "pso/render/RenderFadeState.h"
#include "pso/network/TLobby.h"
#include <ginja/TextureState.h>
#include "pso/camera/TCameraCtrl.h"

#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/SoundEffect.h"
#include <ginja/AngleLookup.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include "pso/render/model_render_state.h"
#include "pso/object/TDeadSpot.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/audio/SoundRequests.h"
#include "AngleUnits.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "fused.h"
#include "pso/enemy/EnemyStateEvent.h"
#include "pso/enemy/EnemyRtIndex.h"

extern "C" {

EnemyMoveParams bm3_fly_nest_params = { 225.0f, 0.0f, 0x600, { 0, 0, 0, 0 } };
// clang-format off
CollisionBody bm3_flynest_collider_params[1] = {
    { { 0.0f, 0.0f, 0.0f }, 10.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY },
};
// clang-format on
const char *bm_ene_bm3_fly_model_names[3] = { "bm3_fly_body.nj", "bm3_s_nest.nj", NULL };
const char *bm_ene_bm3_fly_motion_names[16] = {
    "atack_bm3_fly_body.njm", "damage_bm3_fly_body.njm", "dam_bm3_s_nest.njm",    "dead_bm3_fly_body.njm",
    "dead_bm3_s_nest.njm",    "down_bm3_s_nest.njm",     "dwndam_bm3_s_nest.njm", "dwnexit_bm3_s_nest.njm",
    "dwnwait_bm3_s_nest.njm", "exit_bm3_s_nest.njm",     "fly_bm3_fly_body.njm",  "land_bm3_s_nest.njm",
    "move_bm3_fly_body.njm",  "trance_bm3_s_nest.njm",   "wait_bm3_s_nest.njm",   NULL
};
BmlResourceDescriptor bm3_fly_nest_resource_desc = { "bm_ene_bm3_fly.bml", bm_ene_bm3_fly_model_names,
                                                     bm_ene_bm3_fly_motion_names, 2, 15 };
TObjMotionAction bm3_flynest_hit_action_table[10] = {
    { MOTION_MODE_LOOP, 0, 14, 0.3f, 0 }, { MOTION_MODE_ONCE, 0, 9, 0.7f, 0 }, { MOTION_MODE_ONCE, 0, 2, 1.0f, 0 },
    { MOTION_MODE_ONCE, 0, 5, 0.5f, 0 },  { MOTION_MODE_LOOP, 0, 8, 0.3f, 0 }, { MOTION_MODE_ONCE, 0, 7, 0.7f, 0 },
    { MOTION_MODE_ONCE, 0, 6, 1.0f, 0 },  { MOTION_MODE_ONCE, 0, 4, 0.3f, 0 }, { MOTION_MODE_LOOP, 0, 13, 0.3f, 0 },
    { MOTION_MODE_ONCE, 0, 11, 0.2f, 0 },
};
static const s32 bm3_fly_nest_attachment_sample_table[8] = { 2, 4, 9, 11, 16, 18, 24, 26 };
const char *bm3_fly_nest_class_name = "TObjEneBm3FlyNest";
}
const char *TObjEneBm3FlyNest_CarryFly::name = "TObjEneBm3FlyNest_CarryFly";
extern "C" {
Vec bm3_fly_nest_attachment_sample_origin;
f32 fly_nest_vertex_table[6];
__declspec(section ".data") s32 fly_nest_vertex_indices[2];
Bm3FlyNestVertexList fly_nest_vertex_list;
player_stats *bm3_fly_nest_base_stats;
AttackParams *bm3_fly_nest_attack_stats;
ActorParamBlock *bm3_fly_nest_resist_stats;
void *bm3_fly_nest_lobby_params;
BmlResource *bm3_fly_nest_bml;
s32 bm3_fly_nest_node_index;
Vec *TObjEneBm3FlyNest_attachment_point_ptr;
Vec *bm3_fly_nest_sample_cursor;
s32 bm3_fly_nest_attachment_index;
}

void TObjEneBm3FlyNest::init_vertex_table() {
    f32 *v = fly_nest_vertex_table;
    v[3] = v[2] = v[1] = v[0] = 0.0f;
    v[5] = v[4] = 6.0f;
    fly_nest_vertex_indices[0] = -1;
    fly_nest_vertex_indices[1] = -1;
    fly_nest_vertex_list.vertices = fly_nest_vertex_table;
    fly_nest_vertex_list.indices = fly_nest_vertex_indices;
    fly_nest_vertex_list.pad_08 = 0;
    fly_nest_vertex_list.count = 2;
}

TObjEneBm3FlyNest_CarryFly::TObjEneBm3FlyNest_CarryFly(TObject *parent, Vec *origin, Vec *target, Vec *unused,
                                                       s32 *arrived, s32 index)
    : TObject(parent) {
    Vec v;
    m_name = TObjEneBm3FlyNest_CarryFly::name;
    this->origin = origin;
    this->target = target;
    this->arrived = arrived;
    this->index = index;
    VecCopy(&v, this->origin);
    subtract_vector(&v, this->target);
    normalize_vector_safe(&v);
    angle = (s32)(RADIANS_TO_ANGLE * atan2_float(v.x, v.z));
    offset.x = 6.0f * v.x;
    offset.y = 6.0f;
    offset.z = 6.0f * v.z;
    motion = bm3_fly_nest_bml->motions[10].motion;
    frame = (f32)(this->index * 2);
    pad_3c = 1.0f;
    pad_44 = 0;
    velocity.x = 0.0f;
    velocity.y = 0.0f;
    velocity.z = 0.0f;
    distance = 0.0f;
    height = 0.0f;
    arc = 0.0f;
    state = BM3_FLY_NEST_CARRY_FLY_STATE_WAIT;
}

TObjEneBm3FlyNest_CarryFly::~TObjEneBm3FlyNest_CarryFly() {}

#pragma fp_contract on

void TObjEneBm3FlyNest_CarryFly::run_task() {
    f32 lim;
    f32 v;
    f32 spd;

    lim = (motion->nbFrame - 1);
    frame += 0.8f;
    if (frame > lim) {
        frame -= lim;
    }
    switch (state) {
    case BM3_FLY_NEST_CARRY_FLY_STATE_WAIT:
        if (*arrived == index) {
            Vec tmp;
            state = BM3_FLY_NEST_CARRY_FLY_STATE_RISE;
            VecCopy(&tmp, &offset);
            vec3_add_to(&tmp, origin);
            VecCopy(&velocity, &tmp);
            subtract_vector(&velocity, target);
            velocity.y -= 5.0f;
            VecCopy(&offset, &velocity);
            distance = normalize_vector_xz(&velocity);
            if (distance <= 0.01f) {
                queue_destruction();
                break;
            }
            arc = -120.0f / (distance * distance);
            height = 30.0f;
        }
        play_persistent_sound(((TObjEneBm3FlyNest *)m_up)->copy_target_state(0x4003A828), this, origin, 0, 0);
        play_effect_if_v2(-0x400);
        break;
    case BM3_FLY_NEST_CARRY_FLY_STATE_RISE:
        offset.y += 1.0f;
        if (offset.y > 0.0f) {
            state = BM3_FLY_NEST_CARRY_FLY_STATE_FLY_OFF;
            velocity.y = 0.5f * distance;
        }
        play_persistent_sound(((TObjEneBm3FlyNest *)m_up)->copy_target_state(0x4003A828), this, origin, 0, 0);
        play_effect_if_v2(-0x400);
        break;
    case BM3_FLY_NEST_CARRY_FLY_STATE_FLY_OFF:
        spd = distance;
        v = velocity.y;
        v = FUSED_SUB_MUL(v, 0.05f, spd);
        if (v < 0.5f * -spd) {
            spawn_particle_effect(target, 200);
            play_sound_effect(((TObjEneBm3FlyNest *)m_up)->copy_target_state(0x4003AB27), target, 0, 0);
            play_effect_if_v2(-0x400);
            queue_destruction();
            break;
        }
        offset.y = __fmadds(arc, v * v, height);
        velocity.y = v;
        FUSED_ADD_TO(v, 0.5f, distance);
        offset.x = velocity.x * v;
        offset.z = velocity.z * v;
        play_persistent_sound(((TObjEneBm3FlyNest *)m_up)->copy_target_state(0x4003A828), this, target, 0, 0);
        play_effect_if_v2(-0x400);
        break;
    }
}

#pragma fp_contract reset

void TObjEneBm3FlyNest_CarryFly::render() {
    set_texture_list(bm3_fly_nest_bml->models[0].texlist);
    push_matrix();
    if (state == BM3_FLY_NEST_CARRY_FLY_STATE_WAIT) {
        post_translate_matrix(&origin->x);
    } else {
        post_translate_matrix(&target->x);
    }
    post_translate_matrix(&offset.x);
    rotate_matrix_y(0, angle);
    set_motion_packed_rotation();
    draw_model_motion(bm3_fly_nest_bml->models[0].model, motion, frame);
    clear_motion_packed_rotation();
    pop_matrix();
}

void TObjEneBm3FlyNest::load_resources() {
    BmlModelEntry *models;
    bm3_fly_nest_attachment_sample_origin.x = 0.0f;
    bm3_fly_nest_attachment_sample_origin.y = 0.0f;
    bm3_fly_nest_attachment_sample_origin.z = 0.0f;
    bm3_fly_nest_node_index = 0;
    TObjEneBm3FlyNest_attachment_point_ptr = NULL;
    bm3_fly_nest_sample_cursor = NULL;
    bm3_fly_nest_attachment_index = 0;
    if (TObjEneDD::check_v2_mode()) {
        bm3_fly_nest_bml = load_enemy_bml_resource_named(&bm3_fly_nest_resource_desc, "bm_ene_bm3_fly_a.bml");
    } else {
        bm3_fly_nest_bml = load_enemy_bml_resource(&bm3_fly_nest_resource_desc);
    }
    bm3_fly_nest_base_stats = register_boss(1);
    bm3_fly_nest_attack_stats = dispatch_shared_handler_b(1);
    bm3_fly_nest_resist_stats = register_object(1);
    bm3_fly_nest_lobby_params = dispatch_shared_handler_a(1);
    TObjEneBm3Fly::load_resources();
    TObjEneBm3FlyNest::init_vertex_table();
    {
        NpcAnimationBinding anim = { NULL, bm3_flynest_hit_action_table, 0, 8, 10 };
        anim.motions = bm3_fly_nest_bml->motions;
        models = bm3_fly_nest_bml->models;
        TObjNpcEnemy::register_animated_chunk(8, models[1].model, models[0].texlist, &anim,
                                              bm3_flynest_collider_params[0].radius, 0.0f);
    }
}

void *TObjEneBm3FlyNest::create(EnemyPlacement *set_data) {
    return new TObjEneBm3FlyNest((TObject *)tl_04, set_data);
}

void TObjEneBm3FlyNest::free_fly() {
    TObjEneBm3Fly::release_shared_data();
    if (bm3_fly_nest_bml != NULL) {
        delete bm3_fly_nest_bml;
        bm3_fly_nest_bml = NULL;
    }
}

BmlResource *TObjEneBm3FlyNest::get_bml_resource() {
    return bm3_fly_nest_bml;
}

#pragma push
#pragma opt_loop_invariants off

TObjEneBm3FlyNest::TObjEneBm3FlyNest(TObject *parent, EnemyPlacement *set_data) : TObjEneDD(parent) {
    s32 i;

    m_name = bm3_fly_nest_class_name;
    invoke_initialization_hook(set_data);
    init_position_vectors();
    model = bm3_fly_nest_bml->models[1].model;
    texlist = bm3_fly_nest_bml->models[0].texlist;
    init_model(bm3_flynest_collider_params, 1);
    body_center.y = 20.0f + position.y;
    update_body_colliders();
    set_action_table(bm3_flynest_hit_action_table);
    set_motion_list(bm3_fly_nest_bml->motions);
    requested_action = 0;
    set_animation(requested_action);
    set_requested_action(requested_action);
    reset_hp(bm3_fly_nest_base_stats, bm3_fly_nest_attack_stats, bm3_fly_nest_resist_stats);
    add_native_attribute();
    movementParameters = &bm3_fly_nest_params;
    initialize_enemy_state(RT_INDEX_MONEST);
    wall_reach = 10.0f;
    init_params();
    if (total_num > set_data->child_count) {
        total_num = set_data->child_count;
    }
    for (i = 0; i < ARRAY_COUNT(pad_398); i++) {
        pad_398[i] = 0;
    }
    fallen = 0;
    drawn = 0;
    child_count = 0;
    spawned_count = 0;
    next_child_id = entity_id + 1;
    for (i = 0; i < ARRAY_COUNT(child_ids); i++) {
        child_ids[i] = NO_ENTITY_ID;
    }
    for (i = 0; i < 2; i++) {
        VecCopy(&attachment_points[i], &position);
    }
    attachment_points[1].y += 25.0f;
    for (i = 0; i < ARRAY_COUNT(carry_origins); i++) {
        VecCopy(&carry_origins[i], &position);
    }
    for (i = 0; i < ARRAY_COUNT(fades); i++) {
        fades[i].activate_and_dispatch();
    }
    height_offset = 0.0f;
    replenish_state = 0;
    pending_spawns = 0;
    replenish_timer = 0;
    replenish_count = 0;
    replenish_interval = 0;
    counter = 0;
    carry_release = 0;
    step = 0;
    descent_wave = 0;
    sink_depth = 0.0f;
    mode = BM3_FLY_NEST_STATE_APPEAR;
    dispatch_action(mode, ENEMY_STATE_ENTER);
}

TObjEneBm3FlyNest::~TObjEneBm3FlyNest() {
    free_collision_body_parts(this);
}

void TObjEneBm3FlyNest::run_task() {
    if (check_demo_mode()) {
        init();
        return;
    }
    if (this->update_status_effects() != 4) {
        this->update_action_state();
    } else if (this->mode == BM3_FLY_NEST_STATE_APPEAR) {
        transition_enemy_state(BM3_FLY_NEST_STATE_INITIAL_EMIT);
    }
    this->update_body_colliders();
    this->copy_pos();
    this->submit_default_cursor_candidate();
    this->render_minimap_dot();
}

void TObjEneBm3FlyNest::dispatch_action(u32 state, s32 reason) {
    switch (state) {
    case BM3_FLY_NEST_STATE_INITIAL_EMIT:
        state_initial_emit(reason);
        return;
    case BM3_FLY_NEST_STATE_APPEAR:
        handle_appear(reason);
        return;
    case BM3_FLY_NEST_STATE_NORMAL:
        state_wait(reason);
        return;
    case BM3_FLY_NEST_STATE_SPAWN:
        handle_event(reason);
        return;
    case BM3_FLY_NEST_STATE_FALL:
        update_down_state(reason);
        return;
    case BM3_FLY_NEST_STATE_FALLEN:
        update_state(reason);
        return;
    case BM3_FLY_NEST_STATE_FALLEN_SPAWN:
        state_spawn(reason);
        return;
    case BM3_FLY_NEST_STATE_DAMAGE:
        handle_motion_event(reason);
        return;
    case BM3_FLY_NEST_STATE_DYING:
        state_dying(reason);
        return;
    case BM3_FLY_NEST_STATE_DEAD:
        handle_state(reason);
    default:
        return;
    }
}

void TObjEneBm3FlyNest::refresh_target() {}

void TObjEneBm3FlyNest::run_death_reaction() {
    s16 m;

    m = mode;
    if ((m != BM3_FLY_NEST_STATE_DEAD) && (m != BM3_FLY_NEST_STATE_DYING) && (m != BM3_FLY_NEST_STATE_FALL)) {
        if (fallen == 0) {
            transition_enemy_state(BM3_FLY_NEST_STATE_FALL);
            return;
        }
        transition_enemy_state(BM3_FLY_NEST_STATE_DYING);
    }
}

void TObjEneBm3FlyNest::run_hit_reaction() {
    s16 m;

    if ((mode == BM3_FLY_NEST_STATE_SPAWN) && TObjEneDD::check_v2_mode()) {
        clear_attack_receipts();
        return;
    }
    m = mode;
    if (m == BM3_FLY_NEST_STATE_FALL) {
        clear_attack_receipts();
        return;
    }
    if (m != BM3_FLY_NEST_STATE_DAMAGE) {
        transition_enemy_state(BM3_FLY_NEST_STATE_DAMAGE);
    }
}

void TObjEneBm3FlyNest::run_miss_reaction() {}

void TObjEneBm3FlyNest::copy_pos() {
    VecCopy(&center, &body_center);
}

void TObjEneBm3FlyNest::update_body_colliders() {
    set_part_local_pos(&body_center, 0);
}

void TObjEneBm3FlyNest::update_replenish() {
    s32 room_left;
    s32 total_left;
    s32 n;
    switch (replenish_state) {
    case 0:
        if ((child_count <= start_num / 2) || (fallen != 0)) {
            replenish_state = 1;
            replenish_timer = 0;
        }
        return;
    case 1:
        if (replenish_count > 0) {
            replenish_timer = replenish_timer + 1;
            if (replenish_timer > replenish_interval) {
                replenish_timer = 0;
                n = replenish_count;
                room_left = 6 - child_count;
                if (room_left < n) {
                    n = room_left;
                }
                total_left = total_num - spawned_count;
                if (total_left < n) {
                    n = total_left;
                }
                pending_spawns = n;
                return;
            }
        }
        break;
    }
}

s32 TObjEneBm3FlyNest::has_pending_spawns() {
    return pending_spawns > 0;
}

void TObjEneBm3FlyNest::spawn_child() {
    Vec velocity = { 0.0f, 3.0f, 0.0f };
    Vec pos;
    s32 n;
    if (child_count <= 6) {
        n = (set_index + 1) + spawned_count;
        VecCopy(&pos, get_spawn_point());
        if (TObjEneBm3Fly::create(this, next_child_id, n, &pos, &velocity) != 0) {
            child_ids[child_count++] = next_child_id;
            next_child_id++;
            spawned_count++;
            spawn_particle_effect(&attachment_points[1], 200);
            play_sound_effect(remap_sound_for_area(0x4003AB27), &position, 0, 0);
            play_effect_if_v2(-0x400);
        }
    }
}

void TObjEneBm3FlyNest::init_params() {
    s32 n;
    s32 total;

    state = BM3_FLY_NEST_STATE_NORMAL;
    start_num = (s32)parameters[1];
    n = start_num;
    if (n < 0) {
        start_num = 0;
    } else if (n > 6) {
        start_num = 6;
    }
    total_num = (s32)parameters[2];
    total = total_num;
    if (total < 0) {
        total_num = 0;
        return;
    }
    if (total > 30) {
        total_num = 30;
    }
}

#pragma fp_contract on

void TObjEneBm3FlyNest::handle_appear(s32 reason) {
    s32 *cnt = &carry_release;
    s32 i;

    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 8;
        set_intangible();
        set_next_mode(BM3_FLY_NEST_STATE_NORMAL);
        height_offset = 100.0f;
        counter = 0;
        step = BM3_FLY_NEST_APPEAR_STEP_DESCEND;
        descent_wave = 0;
        break;
    case ENEMY_STATE_DECIDE:
        if (step == BM3_FLY_NEST_APPEAR_STEP_DONE && test_motion_held()) {
            transition_enemy_state(BM3_FLY_NEST_STATE_INITIAL_EMIT);
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        switch (step) {
        case BM3_FLY_NEST_APPEAR_STEP_DESCEND:
            counter += 1;
            if (counter == 1) {
                *cnt = 0;
                for (i = 0; i < 6; i++) {
                    new TObjEneBm3FlyNest_CarryFly(this, &carry_origins[i], &attachment_points[1], &position, cnt,
                                                   i + 1);
                }
            }
            height_offset = height_offset - FUSED_MUL_ADD(0.3f, (1.0f + sin_table_lookup(descent_wave)), 0.2f);
            descent_wave += 1792;
            if (height_offset < 18.0f && requested_action != 9) {
                requested_action = 9;
            }
            if (height_offset < -5.0f) {
                height_offset = -5.0f;
                step = BM3_FLY_NEST_APPEAR_STEP_RELEASE;
                counter = 0;
                spawn_particle_effect(&position, 240);
                play_sound_effect(remap_sound_for_area(0x4003B72A), &position, 0, 0);
            }
            break;
        case BM3_FLY_NEST_APPEAR_STEP_RELEASE:
            counter += 1;
            if (counter > 3) {
                counter = 0;
                *cnt += 1;
                if (*cnt >= 6) {
                    step = BM3_FLY_NEST_APPEAR_STEP_DONE;
                }
            }
            break;
        }
        update_ground_contact();
        break;
    case ENEMY_STATE_LEAVE:
        *cnt = 6;
        break;
    }
}

#pragma fp_contract reset

void TObjEneBm3FlyNest::state_initial_emit(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 0;
        set_intangible();
        set_next_mode(BM3_FLY_NEST_STATE_NORMAL);
        height_offset = -5.0f;
        counter = 0;
        emitted = 0;
        step = BM3_FLY_NEST_INITIAL_EMIT_STEP_WAIT;
        break;
    case ENEMY_STATE_DECIDE:
        advance_animation();
        if (step == BM3_FLY_NEST_INITIAL_EMIT_STEP_DONE) {
            switch (state) {
            case BM3_FLY_NEST_STATE_NORMAL:
                transition_enemy_state(state);
                break;
            case BM3_FLY_NEST_STATE_FALLEN:
                transition_enemy_state(state);
                break;
            case BM3_FLY_NEST_STATE_DEAD:
                requested_action = 7;
                advance_animation();
                frame = 2.0f;
                advance_animation();
                frame = frame_count - 1.0f;
                actorFlags |= ACTOR_FLAG_DEAD;
                fallen = 1;
                transition_enemy_state(state);
                break;
            }
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        counter += 1;
        switch (step) {
        case BM3_FLY_NEST_INITIAL_EMIT_STEP_WAIT:
            if (counter > 60) {
                step = BM3_FLY_NEST_INITIAL_EMIT_STEP_EMIT;
                requested_action = 1;
            }
            break;
        case BM3_FLY_NEST_INITIAL_EMIT_STEP_PLAY_MOTION_UNUSED:
            if (is_passing_frame(15.0f)) {
                step = BM3_FLY_NEST_INITIAL_EMIT_STEP_EMIT;
            }
            break;
        case BM3_FLY_NEST_INITIAL_EMIT_STEP_EMIT:
            if (test_motion_held()) {
                requested_action = 0;
            }
            if ((counter % 10) == 0) {
                if (emitted < start_num) {
                    spawn_child();
                    emitted += 1;
                } else {
                    step = BM3_FLY_NEST_INITIAL_EMIT_STEP_DONE;
                }
            }
            break;
        }
        break;
    }
}

void TObjEneBm3FlyNest::state_wait(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 0;
        clear_intangible();
        set_next_mode(BM3_FLY_NEST_STATE_NORMAL);
        height_offset = -5.0f;
        replenish_count = 1;
        replenish_interval = 150;
        return;
    case ENEMY_STATE_DECIDE:
        if (has_pending_spawns()) {
            transition_enemy_state(BM3_FLY_NEST_STATE_SPAWN);
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        update_replenish();
        update_ground_contact();
        break;
    }
}

void TObjEneBm3FlyNest::handle_event(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 1;
        clear_intangible();
        set_next_mode(BM3_FLY_NEST_STATE_NORMAL);
        height_offset = -5.0f;
        return;
    case ENEMY_STATE_DECIDE:
        if (motion_flags & MOTION_HELD) {
            transition_enemy_state(BM3_FLY_NEST_STATE_NORMAL);
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (is_passing_frame(15.0f)) {
            spawn_child();
            pending_spawns = pending_spawns - 1;
        }
        update_ground_contact();
        break;
    }
}

#pragma push
#pragma opt_common_subs off

void TObjEneBm3FlyNest::update_down_state(s32 reason) {
    Vec pos;
    s32 angle;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        set_invulnerable();
        requested_action = 3;
        clear_intangible();
        set_next_mode(BM3_FLY_NEST_STATE_FALLEN);
        height_offset = -5.0f;
        break;
    case ENEMY_STATE_DECIDE:
        if (motion_flags & MOTION_HELD) {
            transition_enemy_state(BM3_FLY_NEST_STATE_FALLEN);
            break;
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (is_passing_frame(10.0f) || is_passing_frame(28.0f)) {
            play_sound_effect(remap_sound_for_area(0x4003B72A), &position, 0, 0);
        }
        if (is_passing_frame(9.0f)) {
            spawn_particle_effect(&position, 240);
        } else if (is_passing_frame(27.0f)) {
            angle = rotation.y - ANGLE_DEGREES(90);
            VecCopy(&pos, &position);
            pos.x = __fmadds(16.0f, sin_table_lookup(angle), pos.x);
            pos.z = __fmadds(16.0f, cos_table_lookup(angle), pos.z);
            spawn_particle_effect(&pos, 240);
        }
        height_offset += 0.1f;
        if (height_offset > 0.0f) {
            height_offset = 0.0f;
        }
        update_ground_contact();
        break;
    case ENEMY_STATE_LEAVE:
        clear_invulnerable();
        break;
    }
}

#pragma pop

void TObjEneBm3FlyNest::update_state(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 4;
        clear_intangible();
        set_next_mode(BM3_FLY_NEST_STATE_FALLEN);
        height_offset = 0.0f;
        if (fallen == 0) {
            fallen = 1;
            replenish_count = 2;
            replenish_interval = 120;
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_DECIDE:
        if (has_pending_spawns()) {
            transition_enemy_state(BM3_FLY_NEST_STATE_FALLEN_SPAWN);
            return;
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        update_replenish();
        update_ground_contact();
        break;
    }
}

void TObjEneBm3FlyNest::state_spawn(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 5;
        clear_intangible();
        set_next_mode(BM3_FLY_NEST_STATE_FALLEN);
        height_offset = 0.0f;
        return;
    case ENEMY_STATE_DECIDE:
        if (motion_flags & MOTION_HELD) {
            transition_enemy_state(BM3_FLY_NEST_STATE_FALLEN);
        }
        break;
    case ENEMY_STATE_LEAVE:
    case 1:
        break;
    case ENEMY_STATE_UPDATE:
        if (is_passing_frame(15.0f)) {
            spawn_child();
            pending_spawns = pending_spawns - 1;
        }
        advance_animation();
        update_ground_contact();
        break;
    }
}

void TObjEneBm3FlyNest::handle_motion_event(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        clear_intangible();
        this->noop();
        debug_effect_hook(241);
        play_sound_effect(remap_sound_for_area(0x4003A829), &position, 0, 0);
        if (fallen != 0) {
            requested_action = 6;
            height_offset = 0.0f;
            return;
        }
        requested_action = 2;
        height_offset = -5.0f;
        return;
    case ENEMY_STATE_DECIDE:
        if (test_motion_held()) {
            if (fallen != 0) {
                transition_enemy_state(BM3_FLY_NEST_STATE_FALLEN);
                return;
            }
            if (hp <= hpmax / 2) {
                transition_enemy_state(BM3_FLY_NEST_STATE_FALL);
                return;
            }
            transition_enemy_state(next_mode);
            return;
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        update_ground_contact();
        return;
    case ENEMY_STATE_LEAVE:
        clear_attack_receipts();
        break;
    }
}

void TObjEneBm3FlyNest::state_dying(s32 reason) {
    Vec v;
    Vec p;
    f32 r;
    s32 a;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 7;
        clear_intangible();
        height_offset = 0.0f;
        refresh_lobby_state();
        counter = 4;
        sound_timer = 20;
        step = BM3_FLY_NEST_DYING_STEP_COLLAPSE;
        sink_depth = 0.0f;
        break;
    case ENEMY_STATE_DECIDE:
        if (sink_depth >= 20.0f) {
            transition_enemy_state(BM3_FLY_NEST_STATE_DEAD);
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        switch (step) {
        case BM3_FLY_NEST_DYING_STEP_COLLAPSE:
            advance_animation();
            if (test_motion_held()) {
                step = BM3_FLY_NEST_DYING_STEP_SINK;
                v.x = -10.0f;
                v.y = 0.0f;
                v.z = -8.0f;
                rotate_xz_pair_by_angle(&v.x, &v.z, rotation.y);
                vec3_add_to(&v, &position);
                spawn_dead_spot_kind2_scale15(&v, 50);
                create_dead_spot_e4(&v, 70, 10.0f);
            }
            if (frame < 25.0f) {
                counter += 1;
                if (counter >= 4) {
                    r = rand_range(5.0f, 10.0f);
                    a = get_random_scaled();
                    VecCopy(&p, &body_center);
                    p.x = __fmadds(r, sin_table_lookup(a), p.x);
                    p.y += 5.0f;
                    p.z = __fmadds(r, cos_table_lookup(a), p.z);
                    spawn_particle_effect(&p, 241);
                    counter = 0;
                }
                sound_timer += 1;
                if (sound_timer >= 20) {
                    play_sound_effect(remap_sound_for_area(0x4003AD2B), &position, 0, 0);
                    sound_timer = 0;
                }
            }
            update_ground_contact();
            break;
        case BM3_FLY_NEST_DYING_STEP_SINK:
            sink_depth += 0.1f;
            position.y -= 0.1f;
            break;
        }
        break;
    }
}

void TObjEneBm3FlyNest::handle_state(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        set_intangible();
        return;
    case ENEMY_STATE_DECIDE:
        if (child_count == 0) {
            send_entity_set_flags();
            queue_destruction();
        }
    case ENEMY_STATE_LEAVE:
    case ENEMY_STATE_UPDATE:
        return;
    }
}

s32 TObjEneBm3FlyNest::has_free_attack_slot(u16 id) {
    s32 n = 0;
    s32 i;
    for (i = 0; i < child_count; i++) {
        TObjEneBm3Fly *fly = (TObjEneBm3Fly *)find_entity_by_id(child_ids[i]);
        if (fly != NULL && id == fly->get_active_id()) {
            n++;
        }
    }
    if (TObjEneDD::check_v2_mode()) {
        return n < 4;
    }
    return n < 2;
}

void TObjEneBm3FlyNest::remove_child(TObjEneBm3Fly *child) {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(child_ids); i++) {
        if (find_entity_by_id(child_ids[i]) == child) {
            child_count--;
            child_ids[i] = child_ids[child_count];
            child_ids[child_count] = NO_ENTITY_ID;
            return;
        }
    }
}

Vec *TObjEneBm3FlyNest::get_spawn_point() {
    return &attachment_points[1];
}

s32 TObjEneBm3FlyNest::copy_target_state(s32 sound_id) {
    return remap_sound_for_area(sound_id);
}

void TObjEneBm3FlyNest::init() {
    init_params();
}

void TObjEneBm3FlyNest::capture_attachment(NJS_OBJECT *object) {
    switch (bm3_fly_nest_node_index) {
    case 36:
    case 45:
        forward_transform_to_view(&bm3_fly_nest_attachment_sample_origin, TObjEneBm3FlyNest_attachment_point_ptr++);
        break;
    }
    ++bm3_fly_nest_node_index;
}

void TObjEneBm3FlyNest::handle_attachment_sample(NJS_OBJECT *object) {
    Vec *pos;
    if (bm3_fly_nest_node_index == bm3_fly_nest_attachment_sample_table[bm3_fly_nest_attachment_index]) {
        pos = bm3_fly_nest_sample_cursor;
        bm3_fly_nest_attachment_index += 1;
        bm3_fly_nest_sample_cursor = pos + 1;
        forward_transform_to_view(&bm3_fly_nest_attachment_sample_origin, pos);
    }
    TObjEneBm3FlyNest::capture_attachment(object);
}

void TObjEneBm3FlyNest::render() {
    RenderFadeState *cm;
    s32 cam;
    s32 res;
    s32 visible;
    f32 t;
    if (check_demo_mode()) {
        render_with_state_debug();
        return;
    }
    cam = 0;
    if (is_split_screen()) {
        cam = TCameraCtrl::get_camera_mode();
    }
    drawn = 0;
    if (mode != BM3_FLY_NEST_STATE_DEAD) {
        if (is_online()) {
            res = classify_actor_view_detail(25.0f + view_detail_near_depth, 50.0f + view_detail_far_depth, 120.0f);
        } else if (update_object_view_visibility(500.0f, 120.0f) != 0) {
            res = 1;
        } else {
            res = 0;
        }
        if (res != 0) {
            visible = 1;
            drawn = 1;
            saved_model_render_flags = model_render_flags;
            saved_chunk_polygon_flags_and_mask = chunk_polygon_flags_and_mask;
            saved_chunk_polygon_flags_or_mask = chunk_polygon_flags_or_mask;
            cm = &fades[cam];
            cm->update();
            if (cm->updateFromCamera(&body_center) != 0) {
                cm->set_flags_and_apply_damage_color();
                if (defer_render() != 0) {
                    visible = 0;
                }
            }
            if (mode != BM3_FLY_NEST_STATE_DEAD) {
                Vec v = { 5.0f, 1.0f, 5.0f };
                if (mode == BM3_FLY_NEST_STATE_APPEAR) {
                    t = 10.0f / (height_offset - 2.0f);
                    if (t < 1.0f && t > 0.0f) {
                        v.x = v.z = 5.0f * t;
                    }
                }
                draw_ground_shadow(&v, 1);
            }
            if (visible != 0) {
                update_secondary_light();
                set_texture_list(texlist);
                push_matrix();
                bm3_fly_nest_node_index = 0;
                TObjEneBm3FlyNest_attachment_point_ptr = &attachment_points[0];
                post_translate_matrix(&position.x);
                translate_matrix(0, 0.0f, height_offset, 0.0f);
                if (mode == BM3_FLY_NEST_STATE_APPEAR) {
                    bm3_fly_nest_attachment_index = 0;
                    bm3_fly_nest_sample_cursor = carry_origins;
                    set_chunk_model_node_callback(TObjEneBm3FlyNest::handle_attachment_sample);
                } else {
                    set_chunk_model_node_callback(TObjEneBm3FlyNest::capture_attachment);
                }
                rotate_matrix_y(0, rotation.y);
                TObjEneDD::enable_model_depth_write();
                toggle_particle_effect();
                if (res == 1) {
                    draw();
                } else {
                    draw_motion_model();
                }
                end_effect_render();
                set_chunk_model_node_callback(NULL);
                pop_matrix();
            }
            update_primary_light();
            if (cm->updateFromCamera(&body_center) != 0) {
                cm->clear_flag_and_notify();
            }
            model_render_flags = saved_model_render_flags;
            chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
            chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
        }
    }
    VecCopy(&body_center, &attachment_points[0]);
}

#pragma pool_data off

void TObjEneBm3FlyNest::render_with_state_debug() {
    f32 motion_frame;
    NJS_MOTION *motion;
    if (get_target_info() != 0) {
        switch (this->state) {
        default:
        case BM3_FLY_NEST_STATE_NORMAL:
            debug_printf_at(pack_debug_text_position(0, 0), "STATE : NORMAL");
            break;
        case BM3_FLY_NEST_STATE_DEAD:
            debug_printf_at(pack_debug_text_position(0, 0), "STATE : DEAD");
            break;
        case BM3_FLY_NEST_STATE_FALLEN:
            debug_printf_at(pack_debug_text_position(0, 0), "STATE : FALLEN");
            break;
        }
        debug_printf_at(pack_debug_text_position(0, 1), "START NUM : %2d", this->start_num);
        debug_printf_at(pack_debug_text_position(0, 2), "TOTAL NUM : %2d", this->total_num);
    }
    switch (this->state) {
    default:
    case BM3_FLY_NEST_STATE_NORMAL:
        motion_frame = 0.0f;
        motion = this->motion_list[this->action_table[0].motion].motion;
        break;
    case BM3_FLY_NEST_STATE_DEAD:
        motion = this->motion_list[this->action_table[7].motion].motion;
        motion_frame = motion->nbFrame - 1;
        break;
    case BM3_FLY_NEST_STATE_FALLEN:
        motion = this->motion_list[this->action_table[3].motion].motion;
        motion_frame = motion->nbFrame - 1;
        break;
    }
    if (this->update_object_view_visibility(500.0f, 120.0f) != 0) {
        Vec v = { 5.0f, 1.0f, 5.0f };
        draw_ground_shadow(&v, 1);
        set_texture_list(this->texlist);
        push_matrix();
        post_translate_matrix(&this->position.x);
        translate_matrix(0, 0.0f, -5.0f, 0.0f);
        rotate_matrix_y(0, this->rotation.y);
        TObjEneDD::enable_model_depth_write();
        toggle_particle_effect();
        set_motion_packed_rotation();
        draw_model_motion(this->model, motion, motion_frame);
        clear_motion_packed_rotation();
        end_effect_render();
        pop_matrix();
    }
    push_matrix();
    post_translate_matrix(&this->position.x);
    rotate_matrix_y(0, this->rotation.y);
    translate_matrix(0, this->parameters[2], this->parameters[3], this->parameters[4]);
    draw_chunk_object(debug_chunk_object);
    pop_matrix();
}

#pragma pool_data reset
