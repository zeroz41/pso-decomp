#include "pso/system/BmlAccessors.h"
#include "pso/object/base/ActorFlags.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/npc/NpcAnimationBinding.h"
#include "pso/system/task/TObject.h"
#include <ginja/MatrixReflect.h>
#include <ginja/AngleLookup.h>
#include <ginja/MatrixTransforms.h>
#include <ginja/DebugFont.h>
#include <ginja/MatrixStack.h>
#include <ginja/ProjectedStripDraw.h>
#include "pso/enemy/recon/TObjEneRecon.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/render/render_util.h"
#include <ginja/TextureState.h>
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/system/GameModeQueries.h"
#include "pso/player/TObjPlayer.h"
#include "pso/render/reflection.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/enemy/berura/TObjEneRe7Berura.h"
#include <ginja/ChunkModelNodeCallback.h>
#include "pso/enemy/TObjEnemy.h"
#include "pso/map/CsnQuery.h"
#include "pso/system/vector.h"
#include "pso/player/PlayerAttackParams.h"
#include "pso/enemy/epsilon/TObjEneEpsilon.h"
#include "pso/enemy/gibbles/TObjEneGibbles.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/enemy/recon/TObjEneRecobox.h"
#include "pso/enemy/recon/TObjEneReconBomb.h"
#include "pso/enemy/shinowa/TObjEneMe3ShinowaReal.h"
#include "pso/object/base/TObjChara.h"
#include "pso/boss/goldragon/TBoss8Dragon.h"
#include "pso/enemy/panarms/TObjEnePanarms.h"
#include "pso/enemy/TObjEnemyColorFade.h"
#include "pso/enemy/sinowzoa/TObjEneMe3SinowZoa.h"
#include "pso/network/TLobby.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/system/SoundEffect.h"
#include <ginja/MatrixOps.h>
#include "pso/enemy/deldepth/DelDepthData.h"
#include "pso/boss/volopt/TBoss3VoloptP01.h"
#include "pso/effect/TBreakUpMdl.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/system/task/TMainTask.h"
#include "pso/object/base/TObjBase.h"
#include <ginja/MatrixStack.h>
#include "pso/render/model_render_state.h"
#include "pso/player/LocalClientId.h"
#include "pso/enemy/BattleParamTables.h"
#include "AngleUnits.h"
#include "pso/object/base/EntityId.h"
#include "fused.h"
#include "pso/enemy/EnemyStateEvent.h"
#include "pso/enemy/EnemyRtIndex.h"
#include "pso/object/base/AttackKind.h"

extern "C" {
extern TObjMotionAction recon_animation_entries[6];

// Breakup-model parameters TObjEneRecon::state_death hands to create_breakup_mdl.
extern const BreakUpParamRow recon_breakup_params = { 20, 0.05f, 1.2f, 0.9f, 0.12f, 0.55f, 0.5f };
const char *TObjEneRecon_name_ref = "TObjEneRecon";
extern const NpcAnimationBinding recon_anim_binding = { NULL, recon_animation_entries, 1, 1, 6 };
// Scale of the ground shadow render draws under the Recon.
extern const Vec recon_shadow_scale = { 0.8f, 1.0f, 0.8f };

player_stats *recon_base_params;
AttackParams *recon_attack_params;
ActorParamBlock *recon_resistance_params;
ReconParams *recon_behavior_params;
BmlResource *recon_recobox_static_instance;
TBreakUpMdlData *boss3_volopt_instance;
s32 recon_intro_stage;
Vec *recon_model_matrix_ptr;

EnemyMoveParams recon_ai_parameters = { 225.0f, 0.9259259f, 0x600, { 0, 0, 0, 0 } };
CollisionBody recon_collision_body_template = { { 0.0f, 0.0f, 0.0f },
                                                5.0f,
                                                0.0f,
                                                COLLISION_SHAPE_SPHERE,
                                                COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY,
                                                { 0.0f, 0.0f, 0.0f },
                                                0.0f };
TObjMotionAction recon_animation_entries[6] = {
    { MOTION_MODE_LOOP, 0, 8, 0.7f, 0 }, { MOTION_MODE_LOOP, 1, 9, 0.7f, 0 }, { MOTION_MODE_ONCE, 2, 4, 0.8f, 0 },
    { MOTION_MODE_ONCE, 3, 5, 0.7f, 0 }, { MOTION_MODE_ONCE, 4, 6, 0.6f, 0 }, { MOTION_MODE_LOOP, 5, 7, 0.7f, 0 },
};
}

f32 TObjEneRecobox::get_recon_offset_max() {
    return recon_offset_max;
}

f32 TObjEneRecobox::get_recon_rotate_rad() {
    return recon_rotate_rad;
}

extern "C" {

void TObjEneRecon::load_resources() {
    recon_recobox_static_instance = TObjEneRecobox::get_bml_resource();
    boss3_volopt_instance = new TBreakUpMdlData(recon_recobox_static_instance->models->model);
    recon_intro_stage = 0;
    recon_model_matrix_ptr = 0;
    recon_base_params = register_boss(66);
    recon_attack_params = dispatch_shared_handler_b(66);
    recon_resistance_params = register_object(66);
    recon_behavior_params = (ReconParams *)dispatch_shared_handler_a(66);
    TObjEneReconBomb::load_resources();
    NpcAnimationBinding binding = recon_anim_binding;
    binding.motions = recon_recobox_static_instance->motions;
    TObjNpcEnemy::register_animated_chunk(0xC, recon_recobox_static_instance->models[0].model,
                                          recon_recobox_static_instance->models[0].texlist, &binding,
                                          recon_collision_body_template.radius, 15.0f);
}

TObjEneRecon *TObjEneRecon::create(TObjEneRecobox *owner, u16 id, s32 index, Vec *pos, Vec *dir) {
    return new TObjEneRecon(tl_04, owner, id, index, pos, dir);
}
}

void TObjEneRecon::release_static_instance() {
    TObjEneReconBomb::release_resources();
    if (boss3_volopt_instance != 0) {
        delete boss3_volopt_instance;
        boss3_volopt_instance = 0;
    }
}

TObjEneRecon::TObjEneRecon(TObject *parent, TObjEneRecobox *owner, u16 id, s32 index, Vec *pos, Vec *dir)
    : TObjEneDD_ST(parent) {
    m_name = TObjEneRecon_name_ref;
    owner_id = owner->get_entity_id();
    init_common_from(owner);
    entity_id = id;
    set_index = index;
    VecCopy(&position, pos);
    VecCopy(&owner_position, &owner->position);
    VecCopy(&spawn_direction, dir);
    init_state();
    offset_max += owner->get_recon_offset_max();
    rotate_rad += owner->get_recon_rotate_rad();
    set_entry = 0;
}

extern "C" {

#pragma push
#pragma fp_contract on

void TObjEneRecon::init_state() {
    init_position_vectors();
    model = recon_recobox_static_instance->models->model;
    texlist = recon_recobox_static_instance->models->texlist;
    init_model(&recon_collision_body_template, 1);
    set_action_table(recon_animation_entries);
    set_motion_list(recon_recobox_static_instance->motions);
    this->requested_action = 0;
    set_animation((this->requested_action));
    set_requested_action((int)(this->requested_action));
    reset_hp(recon_base_params, recon_attack_params, recon_resistance_params);
    add_machine_attribute();
    movementParameters = &recon_ai_parameters;
    initialize_enemy_state(RT_INDEX_RECON);
    wall_reach = 5.0f;
    enemy_init_acquire_period(10);
    enemy_init_validate_period(10);
    set_active();
    actorFlags = (actorFlags | 0x01000000);
    recon_flags = 2;
    hover_height = (position.y);
    velocity.x = 0.0f;
    velocity.y = 0.0f;
    velocity.z = 0.0f;
    pad_458 = 0.0f;
    pad_45C = 0;
    offset_max = (f32)FUSED_MUL_ADD(2.0f, calc_elapsed_scaled(), 45.0f);
    strike_height = (f32)__fmadds(2.0f, calc_elapsed_scaled(), 15.0f);
    rotate_rad = (f32)__fmadds(5.0f, calc_elapsed_scaled(), 50.0f);
    attacking = 0;
    emitter = NULL;
    emitter_side = 0;
    floor_flags = 0;
    VecCopy(&floor_point, &position);
    fade.reset_color();
    orbit_since_strike = 0;
    orbit_since_bomb = 0;
    VecCopy(&root_node_position, &position);
    state_step = 0;
    state_timer = 0;
    hit_window = 0;
    pad_3CC = 0;
    orbit_angle = 0;
    orbit_step = 0;
    bob_phase = 0;
    pad_3DC = 0;
    rise_speed = 0.0f;
    move_speed = 0.0f;
    pad_3E8[0] = 0.0f;
    pad_3E8[1] = 0.0f;
    pad_3E8[2] = 0.0f;
    pad_3E8[3] = 0.0f;
    pad_3E8[4] = 0.0f;
    pad_3E8[5] = 0.0f;
    pad_3E8[6] = 0.0f;
    pad_3E8[7] = 0.0f;
    pad_3E8[8] = 0.0f;
    this->mode = RECON_MODE_LAUNCH;
    this->dispatch_action(this->mode, ENEMY_STATE_ENTER);
}

#pragma pop
}

TObjEneRecon::~TObjEneRecon() {
    this->send_entity_set_flags();
    free_collision_body_parts(this);
    if (emitter != NULL) {
        emitter->queue_destruction();
        emitter = NULL;
    }
}

void TObjEneRecon::run_task() {
    f32 dz;
    f32 dx;
    f32 side;
    s16 m;
    TObjEneRecobox *owner;
    TParticleCtrl *e;
    if (check_demo_mode()) {
        run_demo_task();
        return;
    }
    owner = (TObjEneRecobox *)find_entity_by_id(owner_id);
    if (owner == NULL || !owner->all_parents_unqueued_for_destruction()) {
        queue_destruction();
        return;
    }
    m = mode;
    if (m != RECON_MODE_DESTROY && m != RECON_MODE_DEATH && owner->is_anim_6() == 1) {
        hit_flags = (s32)(hit_flags | 4);
        set_hp_clamped(0);
        set_actor_flags((u32)(ACTOR_FLAG_HIT | ACTOR_FLAG_DEAD));
        sync_enemy_state(0);
    }
    if (update_status_effects() != 4) {
        update_action_state();
        e = emitter;
        if (e == NULL) {
            emitter = create_particle_emitter(&body_center, 535);
            if (emitter != NULL) {
                emitter->enable();
            }
        } else {
            m = mode;
            if (m == RECON_MODE_DESTROY || m == RECON_MODE_DEATH) {
                e->enable();
            } else {
                if (emitter_side == 0) {
                    side = 3.0f;
                    emitter_side = 1;
                } else {
                    side = -3.0f;
                    emitter_side = 0;
                }
                if (TObjEneDD::check_v2_mode()) {
                    side *= 3.0f;
                }
                dx = side * cos_table_lookup(rotation.y);
                dz = side * -sin_table_lookup(rotation.y);
                emitter->position.x = body_center.x + dx;
                emitter->position.y = -1.5f + body_center.y;
                emitter->position.z = body_center.z + dz;
            }
        }
    } else {
        e = emitter;
        if (e != NULL) {
            e->enable();
        }
    }
    update_position_from_offsets();
    submit_default_cursor_candidate();
    render_minimap_dot();
    update_ground_probe();
}

void TObjEneRecon::dispatch_action(u32 state, s32 reason) {
    switch (state) {
    case RECON_MODE_LAUNCH:
        state_launch(reason);
        return;
    case RECON_MODE_SEARCH:
        state_search(reason);
        return;
    case RECON_MODE_ATTACK:
        state_attack(reason);
        return;
    case RECON_MODE_BOMB_ATTACK:
        state_bomb_attack(reason);
        return;
    case RECON_MODE_ORBIT:
        state_orbit(reason);
        return;
    case RECON_MODE_DAMAGE:
        state_damage(reason);
        return;
    case RECON_MODE_DEATH:
        state_death(reason);
        return;
    case RECON_MODE_FADE_OUT:
        state_fade_out(reason);
        return;
    case RECON_MODE_DESTROY:
        handle_message(reason);
    default:
        return;
    }
}

extern "C" {

void TObjEneRecon::refresh_target() {}

void TObjEneRecon::run_death_reaction() {
    if (mode != RECON_MODE_DEATH && mode != RECON_MODE_DESTROY) {
        transition_enemy_state(RECON_MODE_DEATH);
    }
}

void TObjEneRecon::run_hit_reaction() {
    if (this->mode != RECON_MODE_DAMAGE) {
        transition_enemy_state(RECON_MODE_DAMAGE);
    }
}

void TObjEneRecon::run_miss_reaction() {}

void TObjEneRecon::sync_height() {
    enemy_copy_target_destination();
    destination.y = offset_max;
}

void TObjEneRecon::aim_above_target() {
    enemy_copy_target_destination();
    destination.y = destination.y + strike_height;
}

void TObjEneRecon::set_orbit_destination(s32 angle) {
    enemy_copy_target_destination();
    destination.x = __fmadds(rotate_rad, sin_table_lookup(angle), destination.x);
    destination.y = offset_max;
    destination.z = __fmadds(rotate_rad, cos_table_lookup(angle), destination.z);
}

void TObjEneRecon::update_flag2_from_ground_contact() {
    if (update_ground_contact() != 0U) {
        recon_flags |= 2;
        return;
    }
    recon_flags &= ~2;
}

void TObjEneRecon::set_flag2(f32 x, f32 z, f32 r) {
    if (this->move_with_wall_slide_commit(x, z, r) != 0U) {
        recon_flags |= 2;
        return;
    }
    recon_flags &= ~2;
}

void TObjEneRecon::update_collide_flag() {
    if (enemy_turn_and_move_xz_slide(movementParameters->turn_speed, recon_behavior_params->collide_distance) != 0) {
        recon_flags |= 2;
        return;
    }
    recon_flags &= ~2;
}

void TObjEneRecon::update_position_from_offsets() {
    body_center.x = position.x;
    body_center.z = position.z;
    VecCopy(&center, &body_center);
}
}

#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_dead_assignments off

void TObjEneRecon::clamp_min_height() {
    f32 height = hover_height;
    f32 ground = position.y;
    if (height - ground < 5.0f) {
        hover_height = 5.0f + ground;
    }
    body_center.y = hover_height;
}

#pragma pop

void TObjEneRecon::check_collisions() {
    update_body_colliders();
    TObjEneDD::check_collisions();
    this->clamp_min_height();
}

void TObjEneRecon::update_body_colliders() {
    f32 d;
    TObjChara *t = current_target;
    if (t != NULL && this->mode == RECON_MODE_ATTACK) {
        position.y = t->position.y;
    } else {
        Vec v = position;
        v.y += hover_height;
        if (project_actor_to_ground(this, &v, &ground_normal) != 0) {
            position.y = v.y;
        }
    }
    d = hover_height - position.y;
    if (d >= 30.0f) {
        this->set_colliders_contact_high();
    } else {
        this->set_colliders_contact_low();
    }
    bodies->offset.y = d;
}

extern "C" {

f32 TObjEneRecon::approach_value(f32 current, f32 target) {
    f32 diff;
    f32 step;

    diff = target - current;
    if (fabs_float(diff) < 0.2f) {
        return target;
    }
    step = 0.1f;
    step = diff * step;
    if (step > 1.5f) {
        step = 1.5f;
    } else if (step < -1.5f) {
        step = -1.5f;
    }
    return current + step;
}

s32 TObjEneRecon::is_in_strike_range() {
    f32 facing;
    if ((destination_distance < (5.0f + recon_attack_params->get_attack_range())) &&
        (fabs_float((f32)(hover_height - destination.y)) < 1.0f)) {
        facing = vec3_dot(&velocity, &destination_direction);
        if (facing >= cos_table_lookup(attack_params->get_attack_angle())) {
            return 1;
        }
    }
    return 0;
}

void TObjEneRecon::select_next_target() {
    TargetCandidate hits[5];
    TObjEneRecobox *p;
    s32 n;
    u16 id;
    s32 i;
    p = (TObjEneRecobox *)find_entity_by_id(owner_id);
    if (p == 0) {
        queue_destruction();
        return;
    }
    if (p->is_below_child_limit(target_id)) {
        orbit_since_strike = 0;
        transition_enemy_state(RECON_MODE_ATTACK);
        return;
    }
    n = collect_enemy_target_candidates(hits, 10000.0f);
    for (i = 0; i < n; i++) {
        id = hits[i].id;
        if (id != target_id && p->is_below_child_limit(id)) {
            orbit_since_strike = 0;
            enemy_set_target_id(id);
            transition_enemy_state(RECON_MODE_ATTACK);
            return;
        }
    }
    transition_enemy_state(RECON_MODE_ORBIT);
    attacking = 0;
}

void TObjEneRecon::retarget() {
    TargetCandidate hits[5];
    TObjEneRecobox *p;
    s32 n;
    u16 id;
    s32 i;
    p = (TObjEneRecobox *)find_entity_by_id(owner_id);
    if (p == 0) {
        queue_destruction();
        return;
    }
    if (p->is_below_child_limit(target_id)) {
        orbit_since_bomb = 0;
        transition_enemy_state(RECON_MODE_BOMB_ATTACK);
        return;
    }
    n = collect_enemy_target_candidates(hits, 10000.0f);
    for (i = 0; i < n; i++) {
        id = hits[i].id;
        if (id != target_id && p->is_below_child_limit(id)) {
            orbit_since_bomb = 0;
            enemy_set_target_id(id);
            transition_enemy_state(RECON_MODE_BOMB_ATTACK);
            return;
        }
    }
    transition_enemy_state(RECON_MODE_ORBIT);
    attacking = 0;
}

u16 TObjEneRecon::get_attack_target_id() {
    if (attacking != 0) {
        return target_id;
    }
    return NO_ENTITY_ID;
}

void TObjEneRecon::spawn_trap_b() {
    play_persistent_sound(TObjEneRecobox::remap_area_sound_id(0x4003B206), this, &position, 0, 0);
}

void TObjEneRecon::spawn_trap_a() {
    play_persistent_sound(TObjEneRecobox::remap_area_sound_id(0x4003AD07), this, &position, 0, 0);
}

s32 TObjEneRecon::acquire_target(f32 range) {
    if (this->is_confused()) {
        return select_and_apply_target(range);
    }
    return select_nearest_target(range);
}

void TObjEneRecon::state_launch(s32 reason) {
    f32 dx;
    f32 dz;
    f32 speed_sq;
    f32 dy;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = 1;
        this->set_intangible();
        recon_flags &= ~1;
        recon_flags |= 2;
        actorFlags |= 0x01000000;
        state_step = RECON_LAUNCH_STEP_RISE;
        this->rotation.y = RADIANS_TO_ANGLE * atan2_float(spawn_direction.x, spawn_direction.z);
        enemy_clear_target();
        break;
    case ENEMY_STATE_DECIDE:
        if (state_step == RECON_LAUNCH_STEP_DONE) {
            transition_enemy_state(RECON_MODE_SEARCH);
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        dx = spawn_direction.x;
        dz = spawn_direction.z;
        speed_sq = dx * dx + dz * dz;
        move_with_wall_slide_on_ground(dx, dz, speed_sq);
        switch (state_step) {
        case RECON_LAUNCH_STEP_RISE:
            hover_height += spawn_direction.y;
            if (hover_height == offset_max) {
                state_step = RECON_LAUNCH_STEP_SLOW_DOWN;
            } else {
                spawn_direction.x *= 0.95f;
                spawn_direction.z *= 0.95f;
                if (hover_height > offset_max) {
                    dy = spawn_direction.y;
                    if (dy > -0.3f) {
                        spawn_direction.y = dy - 0.1f;
                        if (spawn_direction.y < -0.3f) {
                            spawn_direction.y = -0.3f;
                        }
                    } else {
                        spawn_direction.y *= 0.9f;
                        if (spawn_direction.y > -0.3f) {
                            spawn_direction.y = -0.3f;
                        }
                    }
                    if (hover_height + spawn_direction.y < offset_max) {
                        spawn_direction.y = offset_max - hover_height;
                    }
                } else {
                    if (spawn_direction.y < 0.3f) {
                        spawn_direction.y += 0.1f;
                        if (spawn_direction.y > 0.3f) {
                            spawn_direction.y = 0.3f;
                        }
                    } else {
                        spawn_direction.y *= 0.9f;
                        if (spawn_direction.y < 0.3f) {
                            spawn_direction.y = 0.3f;
                        }
                    }
                    if (hover_height + spawn_direction.y > offset_max) {
                        spawn_direction.y = offset_max - hover_height;
                    }
                }
            }
            break;
        case RECON_LAUNCH_STEP_SLOW_DOWN:
            if (speed_sq <= 0.010000001f) {
                state_step = RECON_LAUNCH_STEP_DONE;
            } else {
                spawn_direction.x *= 0.95f;
                spawn_direction.z *= 0.95f;
            }
            break;
        }
        update_flag2_from_ground_contact();
        prev_position.x = body_center.x;
        prev_position.z = body_center.z;
        clamp_min_height();
        this->update_body_colliders();
        break;
    }
}

void TObjEneRecon::state_search(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 1;
        clear_intangible();
        recon_flags &= ~1;
        recon_flags |= 2;
        actorFlags |= 0x01000000;
        return;
    case ENEMY_STATE_DECIDE:
        if (acquire_counter >= 150) {
            transition_enemy_state(RECON_MODE_FADE_OUT);
        }
    case ENEMY_STATE_LEAVE:
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (validate_target() != 0 || acquire_target(200.0f) != 0) {
            transition_enemy_state(RECON_MODE_ORBIT);
        } else {
            acquire_counter++;
        }
        sync_height();
        update_velocity();
        rotation.y = (u16)(rotation.y + 0x400);
        check_collisions();
        spawn_trap_b();
        break;
    }
}

void TObjEneRecon::state_attack(s32 reason) {
    s32 i;
    TObjPlayer *p;
    f32 d;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 1;
        clear_intangible();
        recon_flags &= ~1;
        recon_flags |= 2;
        actorFlags &= ~0x01000000;
        state_timer = 0;
        state_step = RECON_ATTACK_STEP_APPROACH;
        hit_window = 0;
        attacking = 1;
        break;
    case ENEMY_STATE_DECIDE:
        if (destination_distance > 450.0f) {
            transition_enemy_state(RECON_MODE_SEARCH);
            break;
        }
        switch (state_step) {
        case RECON_ATTACK_STEP_APPROACH:
        case RECON_ATTACK_STEP_HOVER:
            if (current_target == 0) {
                transition_enemy_state(RECON_MODE_SEARCH);
            }
            break;
        case RECON_ATTACK_STEP_STRIKE:
            break;
        case RECON_ATTACK_STEP_DONE:
            transition_enemy_state(RECON_MODE_ORBIT);
            break;
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (validate_target() == 0) {
            enemy_clear_target();
        }
        switch (state_step) {
        case RECON_ATTACK_STEP_APPROACH:
            if (current_target != 0) {
                aim_above_target();
            }
            update_velocity();
            velocity.x = sin_table_lookup(rotation.y);
            velocity.z = cos_table_lookup(rotation.y);
            update_collide_flag();
            hover_height = approach_value(hover_height, destination.y);
            clamp_min_height();
            if (is_in_strike_range()) {
                requested_action = 1;
                state_step = RECON_ATTACK_STEP_HOVER;
            }
            break;
        case RECON_ATTACK_STEP_HOVER:
            state_timer++;
            if (state_timer >= recon_behavior_params->strike_delay) {
                state_timer = 0;
                state_step = RECON_ATTACK_STEP_STRIKE;
                requested_action = 2;
                play_sound_effect(TObjEneRecobox::remap_area_sound_id(0x4003A808), &position, 0, 0);
            }
            update_flag2_from_ground_contact();
            break;
        case RECON_ATTACK_STEP_STRIKE:
            if (is_passing_frame(3.0f) || is_passing_frame(4.0f)) {
                spawn_particle_effect(&body_center, 536);
            }
            if (is_passing_frame(7.0f)) {
                hit_window = 1;
                play_sound_effect(TObjEneRecobox::remap_area_sound_id(0x4003A809), &position, 0, 0);
            } else if (is_passing_frame(31.0f)) {
                hit_window = 0;
            }
            if (hit_window == 1) {
                for (i = 0; i < entity_table_count; i++) {
                    p = TObjPlayer::get_player_data(i);
                    if (TObjCollidable::is_valid_and_active(p) && p != NULL && p->get_entity_id() < FIRST_ENEMY_ID &&
                        !p->is_actor_dead()) {
                        d = horizontal_distance_squared(&p->body_center, &root_node_position);
                        if (d <= attack_params->get_damage_radius() * attack_params->get_damage_radius()) {
                            DirectAttackPayload attack;
                            attack.kind = ATTACK_KIND_PHYSICAL;
                            attack.power = (f32)attack_params->get_atp_min();
                            p->receive_direct_attack(this, attack, NULL, -1, -1);
                            p->apply_knockback_from_attacker(this, 7.0f);
                        }
                    }
                }
            }
            if (test_motion_held()) {
                state_step = RECON_ATTACK_STEP_DONE;
            }
            update_flag2_from_ground_contact();
            break;
        }
        check_collisions();
        spawn_trap_a();
        break;
    case ENEMY_STATE_LEAVE:
        attacking = 0;
        break;
    }
}

void TObjEneRecon::state_bomb_attack(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 1;
        clear_intangible();
        recon_flags &= ~1;
        recon_flags |= 2;
        actorFlags |= 0x01000000;
        attacking = 1;
        state_timer = 0;
        state_step = RECON_BOMB_ATTACK_STEP_AIM;
        break;
    case ENEMY_STATE_DECIDE:
        if (destination_distance > 450.0f) {
            transition_enemy_state(RECON_MODE_SEARCH);
            break;
        }
        switch (state_step) {
        case RECON_BOMB_ATTACK_STEP_AIM:
            if (current_target == 0) {
                transition_enemy_state(RECON_MODE_SEARCH);
            }
            break;
        case RECON_BOMB_ATTACK_STEP_DROP:
            break;
        case RECON_BOMB_ATTACK_STEP_DONE:
            transition_enemy_state(RECON_MODE_ORBIT);
            break;
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (validate_target() == 0) {
            enemy_clear_target();
        }
        switch (state_step) {
        case RECON_BOMB_ATTACK_STEP_AIM:
            enemy_copy_target_destination();
            update_velocity();
            rotation.y = approach_angle_limited(
                rotation.y, (s32)(RADIANS_TO_ANGLE * atan2_float(destination_direction.x, destination_direction.z)),
                0x400);
            (state_timer)++;
            if (state_timer > 15) {
                state_step = RECON_BOMB_ATTACK_STEP_DROP;
                requested_action = 3;
                play_sound_effect(TObjEneRecobox::remap_area_sound_id(0x4003A808), &position, 0, 0);
            }
            break;
        case RECON_BOMB_ATTACK_STEP_DROP:
            if (is_passing_frame(10.0f)) {
                play_sound_effect(TObjEneRecobox::remap_area_sound_id(0x4003A80A), &position, 0, 0);
                TObjEneReconBomb::create(this, this, &root_node_position);
            } else if (test_motion_held()) {
                state_step = RECON_BOMB_ATTACK_STEP_DONE;
            }
            break;
        }
        break;
    case ENEMY_STATE_LEAVE:
        attacking = 0;
        break;
    }
}

void TObjEneRecon::state_orbit(s32 reason) {
    f32 r;
    f32 h;
    f32 k;
    TObjChara *t;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 1;
        clear_intangible();
        recon_flags &= ~1;
        recon_flags |= 2;
        actorFlags |= 0x01000000;
        if (mode == RECON_MODE_ORBIT) {
            state_step = RECON_ORBIT_STEP_CIRCLE;
        } else {
            state_step = RECON_ORBIT_STEP_APPROACH;
            orbit_angle = rotation.y + ANGLE_DEGREES(180);
            orbit_step = 0;
            bob_phase = 0;
        }
        break;
    case ENEMY_STATE_DECIDE:
        if (current_target == NULL) {
            transition_enemy_state(RECON_MODE_FADE_OUT);
        } else if (orbit_since_strike > ANGLE_DEGREES(180) || orbit_since_strike < -ANGLE_DEGREES(180)) {
            select_next_target();
        } else if (orbit_since_bomb > 0x5000 || orbit_since_bomb < -0x5000) {
            retarget();
        }
        break;
    case 1:
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (validate_target() != 0 || acquire_target(200.0f) != 0) {
            switch (state_step) {
            case RECON_ORBIT_STEP_APPROACH:
                set_orbit_destination(orbit_angle);
                update_velocity();
                k = 0.2f * rotate_rad;
                r = movementParameters->move_speed;
                h = 0.0f;
                if (destination_distance < k * k) {
                    if (random_ratio() > 0.5f) {
                        orbit_step = (-65536.0f * r) / (6.283184f * rotate_rad);
                    } else {
                        orbit_step = (65536.0f * r) / (6.283184f * rotate_rad);
                    }
                    state_step = RECON_ORBIT_STEP_EASE_IN;
                }
                break;
            case RECON_ORBIT_STEP_EASE_IN:
                orbit_angle += orbit_step / 2;
                orbit_since_strike += orbit_step / 2;
                orbit_since_bomb += orbit_step / 2;
                set_orbit_destination(orbit_angle);
                update_velocity();
                r = movementParameters->move_speed;
                h = 0.0f;
                if (destination_distance < r) {
                    state_step = RECON_ORBIT_STEP_CIRCLE;
                }
                break;
            case RECON_ORBIT_STEP_CIRCLE:
                orbit_angle += orbit_step;
                orbit_since_strike += orbit_step;
                orbit_since_bomb += orbit_step;
                set_orbit_destination(orbit_angle);
                update_velocity();
                r = movementParameters->move_speed;
                h = 10.0f * sin_table_lookup(bob_phase);
                bob_phase += 896;
                break;
            }
            VecCopy(&velocity, &destination_direction);
            set_flag2(velocity.x, velocity.z, r);
            hover_height = approach_value(hover_height, destination.y + h);
            clamp_min_height();
            t = current_target;
            rotation.y = RADIANS_TO_ANGLE * atan2_float(t->position.x - position.x, t->position.z - position.z);
            check_collisions();
            spawn_trap_b();
        }
        break;
    }
}

void TObjEneRecon::state_fade_out(s32 reason) {
    TObjEneRecobox *box;

    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 1;
        clear_intangible();
        recon_flags &= ~1;
        recon_flags |= 2;
        actorFlags |= 0x01000000;
        fade.reset_color();
        create_timed_particle_emitter(&position, 121, 0, 15);
        return;
    case ENEMY_STATE_DECIDE:
        box = (TObjEneRecobox *)find_entity_by_id(owner_id);
        if (box == NULL) {
            queue_destruction();
            return;
        }
        if (box->is_anim_6() == 1) {
            transition_enemy_state(RECON_MODE_DEATH);
            return;
        }
        if (fade.decay_value_toward_floor() != 0) {
            recon_flags |= 1;
            box->remove_tracked_target(this);
            queue_destruction();
        }
    case ENEMY_STATE_LEAVE:
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        update_velocity();
        update_body_colliders();
        clamp_min_height();
        transform_part_positions();
        spawn_trap_b();
        break;
    }
}

#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off

void TObjEneRecon::state_damage(s32 reason) {
    s32 n;
    f32 v;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 4;
        clear_intangible();
        recon_flags &= ~1;
        recon_flags |= 2;
        set_next_mode(mode);
        this->noop();
        play_sound_effect(TObjEneRecobox::remap_area_sound_id(0x4003E425), &position, 0, 0);
        state_step = 0;
        break;
    case ENEMY_STATE_DECIDE:
        if (motion_flags & MOTION_HELD) {
            if (is_confused()) {
                acquire_target(200.0f);
            }
            n = next_mode;
            if (n == RECON_MODE_ATTACK) {
                select_next_target();
            } else {
                transition_enemy_state(n);
            }
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        state_step++;
        velocity.x = TObjChara::velocity.x;
        velocity.z = TObjChara::velocity.z;
        v = normalize_vector_xz(&velocity);
        set_flag2(velocity.x, velocity.z, v);
        clamp_min_height();
        TObjChara::velocity.x *= 0.5f;
        TObjChara::velocity.z *= 0.5f;
        check_collisions();
        break;
    case ENEMY_STATE_LEAVE:
        clear_attack_receipts();
        break;
    }
}

#pragma pop

void TObjEneRecon::state_death(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 5;
        clear_intangible();
        recon_flags &= ~3;
        set_entry = 0;
        refresh_lobby_state();
        enemy_death_stub();
        debug_effect_hook_scaled(241, 1.0f);
        state_step = RECON_DEATH_STEP_FALL;
        rise_speed = 0.0f;
        velocity.x = TObjChara::velocity.x;
        velocity.z = TObjChara::velocity.z;
        move_speed = normalize_vector_xz(&velocity);
        play_sound_effect(TObjEneRecobox::remap_area_sound_id(0x4003A80C), &position, 0, 0);
        break;
    case ENEMY_STATE_DECIDE:
        if (state_step == RECON_DEATH_STEP_DONE) {
            transition_enemy_state(RECON_MODE_DESTROY);
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        switch (state_step) {
        case RECON_DEATH_STEP_FALL:
        case RECON_DEATH_STEP_BOUNCE:
            set_flag2(velocity.x, velocity.z, move_speed);
            {
                Vec v = position;
                v.y += hover_height;
                if (project_actor_to_ground(this, &v, &ground_normal) != 0) {
                    position.y = v.y;
                }
            }
            rise_speed -= 0.1f;
            hover_height += rise_speed;
            if (hover_height < 5.0f + position.y) {
                hover_height = 5.0f + position.y;
                if (state_step == RECON_DEATH_STEP_FALL) {
                    state_step = RECON_DEATH_STEP_BOUNCE;
                    rise_speed = 1.0f;
                    move_speed *= 0.98f;
                    if (velocity.x * velocity.x + velocity.z * velocity.z <= 0.3f) {
                        velocity.x = 0.5f * sin_table_lookup(rotation.y);
                        velocity.z = 0.5f * cos_table_lookup(rotation.y);
                    }
                } else {
                    state_step = RECON_DEATH_STEP_BREAK_UP;
                }
            }
            move_speed *= 0.98f;
            clamp_min_height();
            break;
        case RECON_DEATH_STEP_BREAK_UP:
            recon_flags |= 1;
            state_step = RECON_DEATH_STEP_DONE;
            spawn_particle_effect_with_flags(&position, 69, PARTICLE_FLAG_ANY_DISTANCE);
            spawn_particle_effect_with_flags(&position, 70, PARTICLE_FLAG_ANY_DISTANCE);
            play_sound_effect(TObjEneRecobox::remap_area_sound_id(0x4003A80D), &position, 0, 0);
            create_breakup_mdl(boss3_volopt_instance, &recon_breakup_params, texlist, &body_center, rotation.y);
            break;
        }
        break;
    }
}

void TObjEneRecon::handle_message(s32 message) {
    TObjEneRecobox *box;
    switch (message) {
    case ENEMY_STATE_ENTER:
        recon_flags |= 1;
        recon_flags &= ~2;
        if ((box = (TObjEneRecobox *)find_entity_by_id(owner_id)) != NULL) {
            box->remove_child_entity(this);
        }
        break;
    case ENEMY_STATE_LEAVE:
    case ENEMY_STATE_UPDATE:
        break;
    case ENEMY_STATE_DECIDE:
        queue_destruction();
        break;
    }
}

f32 TObjEneRecon::get_bomb_radius() {
    return recon_behavior_params->bomb_radius;
}

f32 TObjEneRecon::get_bomb_power() {
    return recon_behavior_params->bomb_power;
}

f32 TObjEneRecon::get_bomb_speed() {
    return recon_behavior_params->bomb_speed;
}

s32 TObjEneRecon::calc_scaled_value() {
    return (s32)(30.0f * (f32)recon_behavior_params->bomb_seconds);
}

s32 TObjEneRecon::is_dead() {
    return mode == RECON_MODE_DESTROY || mode == RECON_MODE_DEATH;
}
}

s32 TObjEneRecon::is_anim_5() {
    return (u8)(mode == RECON_MODE_FADE_OUT);
}

void TObjEneRecon::update_ground_probe() {
    Vec probe;
    CsnHit *hit;
    if ((actor_frame_tick % 5) == 0) {
        VecCopy(&probe, &position);
        probe.y += 15.0f;
        hit = csnVectorUnder(&probe, ground_candidates.groups, 0x4000);
        if (hit != NULL) {
            floor_flags = hit->contact->flags;
            VecCopy(&floor_point, &hit->contact->point);
        } else {
            VecCopy(&floor_point, &position);
        }
    }
    if (floor_flags & 0x4000) {
        request_reflection_render();
    }
}

void TObjEneRecon::run_demo_task() {}

extern "C" {

void TObjEneRecon::advance_intro_stage(NJS_OBJECT *) {
    switch ((s32)recon_intro_stage) {
    case 0:
        push_matrix();
        forward_split_screen_view_matrix();
        matrix_mult_vec(0, recon_model_matrix_ptr, recon_model_matrix_ptr);
        pop_matrix();
        break;
    case 10:
        begin_effect_render();
        break;
    }
    recon_intro_stage += 1;
}

#pragma push
#pragma opt_common_subs off

void TObjEneRecon::render() {
    s32 draw_now;
    s32 view_detail;
    if (check_demo_mode()) {
        render_demo();
        return;
    }
    if (!(recon_flags & 1)) {
        if (is_online()) {
            view_detail = classify_actor_view_detail(view_detail_near_depth, view_detail_far_depth, 15.0f);
        } else if (update_object_view_visibility(400.0f, 15.0f) != 0) {
            view_detail = 1;
        } else {
            view_detail = 0;
        }
        if (view_detail != 0) {
            draw_now = 1;
            if (render_model_if_visible() == 0) {
                saved_model_render_flags = model_render_flags;
                saved_chunk_polygon_flags_and_mask = chunk_polygon_flags_and_mask;
                saved_chunk_polygon_flags_or_mask = chunk_polygon_flags_or_mask;
                if (((s16)mode == RECON_MODE_FADE_OUT) && fade.has_visible_opacity()) {
                    fade.set_flags_and_apply_damage_color();
                    if (defer_render() != 0) {
                        draw_now = 0;
                    }
                }
                if (draw_now != 0) {
                    if ((recon_flags & 2) && !(floor_flags & 0x4000)) {
                        Vec v = recon_shadow_scale;
                        draw_ground_shadow(&v, 0);
                    }
                    update_secondary_light();
                    set_texture_list(texlist);
                    push_matrix();
                    translate_matrix(0, (f32)(position.x), (f32)(hover_height), (f32)(position.z));
                    rotate_matrix_y(0, (int)(rotation.y));
                    TObjEneDD::enable_model_depth_write();
                    recon_intro_stage = 0;
                    recon_model_matrix_ptr = &root_node_position;
                    root_node_position.x = 0.0f;
                    root_node_position.y = 0.0f;
                    root_node_position.z = 0.0f;
                    set_chunk_model_node_callback(TObjEneRecon::advance_intro_stage);
                    toggle_particle_effect();
                    model_render_flags |= 0x01000000;
                    if (view_detail == 1) {
                        draw();
                    } else {
                        draw_motion_model();
                    }
                    model_render_flags &= 0xFEFFFFFF;
                    end_effect_render();
                    set_chunk_model_node_callback(NULL);
                    pop_matrix();
                    update_primary_light();
                }
                if (((s16)mode == RECON_MODE_FADE_OUT) && fade.has_visible_opacity()) {
                    fade.clear_flag_and_notify();
                }
                model_render_flags = saved_model_render_flags;
                chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
                chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
            }
        }
    }
}

#pragma pop

s32 TObjEneRecon::render_model_if_visible() {
    if ((s32)main_task.get_task_flags() & 0x20) {
        if (push_reflection_matrix(&floor_point) != 0) {
            set_texture_list(this->texlist);
            push_matrix();
            translate_matrix(0, (f32)(position.x), (f32)(hover_height), (f32)(position.z));
            rotate_matrix_y(0, (int)(this->rotation.y));
            this->draw();
            pop_matrix();
            restore_render_scissor(1);
        }
        return 1;
    }
    return 0;
}

void TObjEneRecon::render_demo() {
    if (this->update_object_view_visibility(400.0f, 15.0f) != 0) {
        this->draw_ground_shadow(0, 0);
        set_texture_list(this->texlist);
        push_matrix();
        post_translate_matrix(&this->position.x);
        rotate_matrix_y(0, this->rotation.y);
        TObjEneDD::enable_model_depth_write();
        toggle_particle_effect();
        draw_chunk_object(this->model);
        end_effect_render();
        pop_matrix();
    }
}

void TObjEneRecon::render_shadows() {
    NJS_OBJECT *bml_model;
    if (recon_recobox_static_instance != NULL) {
        NJS_TEXLIST *bml_texlist;
        bml_model = get_bml_model(recon_recobox_static_instance, 2);
        bml_texlist = get_bml_texlist(recon_recobox_static_instance, 2);
        push_matrix();
        translate_matrix(0, position.x, position.y, position.z);
        rotate_matrix_zyx(0, this->rotation.x, this->rotation.y, this->rotation.z);
        scale_matrix(0, 1.5f, 1.5f, 1.5f);
        set_texture_list(bml_texlist);
        draw_chunk_object(bml_model);
        pop_matrix();
    }
}
}
