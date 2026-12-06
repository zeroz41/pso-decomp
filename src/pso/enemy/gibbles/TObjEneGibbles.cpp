#include "pso/system/memory.h"
#include "pso/system/BmlResource.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "pso/boss/galgryphon/TBoss5Gryphon.h"
#include "pso/map/CsnQuery.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/npc/NpcAnimationBinding.h"
#include "pso/effect/GroundContactSound.h"
#include "pso/player/PlayerAttackParams.h"
#include "AngleUnits.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "pso/enemy/EnemyRtIndex.h"
#include "pso/object/base/AttackKind.h"
#include "pso/object/base/ActorStatusFlags.h"
struct NJS_OBJECT;
#include "pso/camera/TCameraCtrl.h"
#include "pso/render/RenderFadeState.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/object/TObjControl.h"
#include <ginja/ChunkModelNodeCallback.h>
#include <ginja/ChunkModelDraw.h>
#include "pso/effect/particle/TParticleCtrl.h"
#include "types.h"
#include "pso/object/base/TObjChara.h"
#include "pso/player/TObjPlayer.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/enemy/gibbles/TObjEneGibbles.h"
#include "pso/map/FloorArea.h"
#include <ginja/MatrixReflect.h>
#include "pso/system/SoundEffect.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixVector.h>
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/system/vector.h"
#include "pso/enemy/TObjEnemyColorFade.h"
#include <stddef.h>
#include "pso/boss/darkfalz/TBoss4DarkFalz.h"
#include "pso/enemy/lappy/TObjEneLappy.h"
#include "pso/enemy/sinowzoa/TObjEneMe3SinowZoa.h"
#include "pso/enemy/panarms/TObjEnePanarms.h"
#include "pso/enemy/berura/TObjEneRe7Berura.h"
#include "pso/network/TLobby.h"
#include <ginja/TextureState.h>
#include "pso/player/PlayerSlots.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/player/PlayerCommands.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/enemy/dimedian/TObjEneDimedian.h"
#include "pso/render/render_util.h"
#include "pso/render/model_render_state.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/enemy/EnemyMovement.h"
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include <ginja/DebugFont.h>
#include "pso/network/client_id.h"

#include "pso/boss/derolle/TObjBoss2Tunnel_Snapshot.h"
#include "pso/object/base/TObjBase.h"
#include "pso/object/TDeadSpot.h"
#include "pso/enemy/BattleParamTables.h"

static const char gibbles_model_name[] = "gibb_body.nj";
static const char gibbles_attack_motion_name[] = "attack_gibb_body.njm";
static const char gibbles_damage_motion_name[] = "damage_gibb_body.njm";
static const char gibbles_dead_motion_name[] = "dead_gibb_body.njm";
static const char gibbles_guard_motion_name[] = "guard_gibb_body.njm";
static const char gibbles_jump_motion_name[] = "jump_gibb_body.njm";
static const char gibbles_ready_motion_name[] = "kamae_gibb_body.njm";
static const char gibbles_landing_motion_name[] = "landing_gibb_body.njm";
static const char gibbles_punch_motion_name[] = "punch_gibb_body.njm";
static const char gibbles_wait_motion_name[] = "wait_gibb_body.njm";
static const char gibbles_walk_motion_name[] = "walk_gibb_body.njm";
static const char gibbles_archive_name[] = "bm_ene_gibbles.bml";
static const char gibbles_low_detail_model_name[] = "lo_gibb_body.nj";
static const char gibbles_low_detail_archive_name[] = "bm_ene_gibbles_low.bml";
static const char gibbles_class_name_string[] = "TObjEneGibbles";

__declspec(section ".data") const char *gibbles_model_filenames[2] = {
    gibbles_model_name,
    NULL,
};
const char *gibbles_motion_names_and_resource_descriptor[11] = {
    gibbles_attack_motion_name,
    gibbles_damage_motion_name,
    gibbles_dead_motion_name,
    gibbles_guard_motion_name,
    gibbles_jump_motion_name,
    gibbles_ready_motion_name,
    gibbles_landing_motion_name,
    gibbles_punch_motion_name,
    gibbles_wait_motion_name,
    gibbles_walk_motion_name,
    NULL,
};
BmlResourceDescriptor bm_ene_gibbles_resource_descriptor = {
    gibbles_archive_name, gibbles_model_filenames, gibbles_motion_names_and_resource_descriptor, 1, 10,
};
__declspec(section ".data") const char *bm_ene_gibbles_low_model_names[2] = {
    gibbles_low_detail_model_name,
    NULL,
};
const char *gibbles_motion_name_table[11] = {
    gibbles_attack_motion_name,
    gibbles_damage_motion_name,
    gibbles_dead_motion_name,
    gibbles_guard_motion_name,
    gibbles_jump_motion_name,
    gibbles_ready_motion_name,
    gibbles_landing_motion_name,
    gibbles_punch_motion_name,
    gibbles_wait_motion_name,
    gibbles_walk_motion_name,
    NULL,
};
BmlResourceDescriptor bm_ene_gibbles_low_resource_descriptor = {
    gibbles_low_detail_archive_name, bm_ene_gibbles_low_model_names, gibbles_motion_name_table, 1, 10,
};
// actions/action_count hold gibbles_action_table and its 10 entries (same layout as GeeAnimationBinding)
TObjMotionAction gibbles_action_table[10] = {
    { MOTION_MODE_LOOP, 0, 8, 0.3f, 0x1 },  { MOTION_MODE_LOOP, 0, 9, 0.5f, 0x1 },
    { MOTION_MODE_CHAIN, 0, 0, 0.7f, 0x4 }, { MOTION_MODE_CHAIN, 0, 7, 0.6f, 0x4 },
    { MOTION_MODE_LOOP, 0, 5, 0.3f, 0x4 },  { MOTION_MODE_CHAIN, 6, 4, 0.7f, 0x4 },
    { MOTION_MODE_LOOP, 0, 6, 0.7f, 0x4 },  { MOTION_MODE_LOOP, 0, 3, 0.8f, 0x20 },
    { MOTION_MODE_CHAIN, 0, 1, 0.8f, 0x8 }, { MOTION_MODE_ONCE, 0, 2, 0.7f, 0x10 },
};
const char *gibbles_class_name = gibbles_class_name_string;
const NpcAnimationBinding gibbles_resource_binding_desc = { NULL, gibbles_action_table, 0, 1, 10 };
const Vec gibbles_target_zero_vec = { 0.0f, 0.0f, 0.0f };
const Vec gibbles_target_pair_zero_vec = { 0.0f, 0.0f, 0.0f };
const Vec gibbles_joint_zero_vec = { 0.0f, 0.0f, 0.0f };
EnemyMoveParams gibbles_move_params = {
    250.0f,
    1.25f,
    0x400,
    { 0, 0x64, 0, 0 },
};
// clang-format off
CollisionBody gibbles_collision_bodies[3] = {
    { { 0.0f, 15.0f, 0.0f }, 15.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 15.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 30.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on
player_stats *gibbles_boss_stat_handle;
AttackParams **gibbles_combat_stat_entries;
ActorParamBlock *gibbles_combat_stats_handle;
GibblesAiParams *gibbles_ai_parameters;
BmlResource *gibbles_resource_bundle;
s32 gibbles_render_node_index;
s32 gibbles_render_rotation_x;

void TObjEneGibbles::select_model_record(s32 i) {
    model = gibbles_resource_bundle->models[i].model;
    texlist = gibbles_resource_bundle->models[i].texlist;
}

Vec *TObjEneGibbles::get_center() {
    return &body_center;
}

TObjEneGibbles::TObjEneGibbles(TObject *parent, EnemyPlacement *setData) : TObjEnemy(parent) {
    s32 i;
    m_name = gibbles_class_name;
    apply_set_data(setData);
    init_position_vectors();
    scale.x = scale.y = scale.z = 1.0f;
    init_params();
    mode = GIBBLES_MODE_INIT;
    phase = 0;
    variant = 0;
    set_param(RT_INDEX_GIBBLES);
    subtype = 0;
    select_model_record(variant);
    action_table = gibbles_action_table;
    set_action_table(action_table);
    motion_list = gibbles_resource_bundle->motions;
    requested_action = 0;
    set_animation(requested_action);
    set_requested_action(requested_action);
    init_collision_body_parts(this, gibbles_collision_bodies, 1);
    attack_kind = GIBBLES_COMBAT_ATTACK;
    combo_count = 0;
    movementParameters = &gibbles_move_params;
    bind_enemy_combat_stats(gibbles_boss_stat_handle, gibbles_combat_stat_entries[attack_kind],
                            gibbles_combat_stats_handle);
    referenceHp = hp;
    update_position();
    update_shadow_height();
    copy_position();
    initialize_enemy_photon_effect(this);
    status_flags = 1;
    guarded_player = NULL;
    head_angle = 0;
    add_target_attributes(0x11);
    actorFlags |= ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE;
    armor_state = 0x101;
    reported_armor_state = 0x101;
    attack_colliders[0] = new TObjCollidable(NULL);
    init_collision_body_parts(attack_colliders[0], &gibbles_collision_bodies[1], 1);
    attack_colliders[1] = new TObjCollidable(NULL);
    init_collision_body_parts(attack_colliders[1], &gibbles_collision_bodies[2], 1);
    fade.reset_obstruction_fade();
    for (i = 0; i < ARRAY_COUNT(fades); i++) {
        fades[i].activate_and_dispatch();
    }
    clear_lobby_object_state();
}

TObjEneGibbles::~TObjEneGibbles() {
    if (attack_colliders[0] != NULL) {
        free_collision_body_parts(attack_colliders[0]);
        delete attack_colliders[0];
        attack_colliders[0] = NULL;
    }
    if (attack_colliders[1] != NULL) {
        free_collision_body_parts(attack_colliders[1]);
        delete attack_colliders[1];
        attack_colliders[1] = NULL;
    }
    free_collision_body_parts(this);
}

void TObjEneGibbles::load_resources() {
    BmlResource *p;
    if (is_split_screen()) {
        p = new BmlResource(1, &bm_ene_gibbles_low_resource_descriptor, 0, 0, NULL);
        gibbles_resource_bundle = p;
    } else {
        p = new BmlResource(1, &bm_ene_gibbles_resource_descriptor, 0, 0, NULL);
        gibbles_resource_bundle = p;
    }
    gibbles_render_node_index = 0;
    gibbles_render_rotation_x = 0;
    gibbles_combat_stat_entries = new AttackParams *[3];
    gibbles_boss_stat_handle = register_boss(61);
    gibbles_combat_stat_entries[GIBBLES_COMBAT_ATTACK] = dispatch_shared_handler_b(61);
    gibbles_combat_stat_entries[GIBBLES_COMBAT_PUNCH] = dispatch_shared_handler_b(62);
    gibbles_combat_stat_entries[GIBBLES_COMBAT_JUMP_ATTACK] = dispatch_shared_handler_b(63);
    gibbles_combat_stats_handle = register_object(61);
    gibbles_ai_parameters = (GibblesAiParams *)dispatch_shared_handler_a(61);
    NpcAnimationBinding s = gibbles_resource_binding_desc;
    s.motions = gibbles_resource_bundle->motions;
    TObjNpcEnemy::register_animated_chunk(0x44, gibbles_resource_bundle->models->model,
                                          gibbles_resource_bundle->models->texlist, &s,
                                          gibbles_collision_bodies[0].radius, 0.0f);
}

void TObjEneGibbles::free_static() {
    if (gibbles_combat_stat_entries != NULL) {
        delete[] gibbles_combat_stat_entries;
        gibbles_combat_stat_entries = NULL;
    }
    if (gibbles_resource_bundle != NULL) {
        delete gibbles_resource_bundle;
        gibbles_resource_bundle = NULL;
    }
}

void *TObjEneGibbles::create(EnemyPlacement *setData) {
    TObjControl *parent = new TObjControl(tl_04);
    return new TObjEneGibbles(parent, setData);
}

void TObjEneGibbles::init_params() {
    s16 armor_points;

    armor_points = (s16)(100.0f + parameters[0]);
    armor = armor_points;
    armor_max = armor_points;
    preferred_class = (s32)parameters[1];
    if (preferred_class < 0) {
        preferred_class = 0;
    } else if (preferred_class > 8) {
        preferred_class = 8;
    }
    target_class_mask = 0;
    target_class_mask |= 1 << preferred_class;
    jump_attack_chance = parameters[2];
    hit_jump_chance = parameters[3];
}

void TObjEneGibbles::run_task() {
    TObjChara *chased;
    if (check_demo_mode() == 1) {
        run_task_stub();
        return;
    }
    {
        switch (this->mode) {
        case GIBBLES_MODE_INIT:
            this->init_state();
            break;
        case GIBBLES_MODE_WAIT_HIDDEN:
            this->update_spawn_state();
            break;
        case GIBBLES_MODE_DROP_IN:
            this->update_death_sequence();
            break;
        case GIBBLES_MODE_CHASE_TARGET:
            this->state_chase_target();
            break;
        case GIBBLES_MODE_ATTACK:
            state_attack();
            break;
        case GIBBLES_MODE_PUNCH:
            state_punch();
            break;
        case GIBBLES_MODE_JUMP_ATTACK:
            this->state_jump_attack();
            break;
        case GIBBLES_MODE_GUARD:
            state_guard();
            break;
        case GIBBLES_MODE_HIT_REACTION:
            this->update_action_state();
            break;
        case GIBBLES_MODE_DEAD:
            this->state_dead();
            break;
        case GIBBLES_MODE_LEAP_AWAY:
            this->state_appear();
            break;
        case GIBBLES_MODE_WANDER:
            this->update_wander();
            break;
        }
    }
    chased = target;
    if (chased != NULL && (chased->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN))) {
        combo_count = 0;
        actorFlags &= 0xFFDFFFFF;
        status_flags &= 0xFFFF0000;
        target = NULL;
    }
    this->update_position();
    this->update_shadow_height();
    copy_position();
    this->sync_state();
    this->frame_timer += 1.0f;
}

void TObjEneGibbles::render() {
    Vec v;
    s32 fade;
    s32 vis;
    s32 cam;
    cam = 0;
    if (is_split_screen()) {
        cam = TCameraCtrl::get_camera_mode();
    }
    if (get_current_floor_area() == AREA_TOWER) {
        vis = this->classify_actor_view_detail(600.0f, 600.0f, 30.0f);
    } else {
        vis = this->classify_actor_view_detail(300.0f, 600.0f, 30.0f);
    }
    if (vis != 0) {
        this->fades[cam].update();
        fade = this->fades[cam].updateFromCamera(&body_center);
        select_actor_lighting(this);
        set_texture_list(this->texlist);
        push_matrix_from(NULL);
        VecCopy(&v, &position);
        switch (this->mode) {
        case GIBBLES_MODE_DROP_IN:
        case GIBBLES_MODE_JUMP_ATTACK:
        case GIBBLES_MODE_LEAP_AWAY:
            v.y += this->jump_height;
            break;
        }
        translate_matrix_vec3(NULL, (u8 *)&v);
        rotate_matrix_y(NULL, this->rotation.y);
        scale_matrix_vec3(NULL, (u8 *)&scale);
        gibbles_render_node_index = 0;
        gibbles_render_rotation_x = this->head_angle;
        set_chunk_model_node_callback(gibbles_render_node_callback);
        toggle_particle_effect();
        switch (this->mode) {
        case GIBBLES_MODE_INIT:
            break;
        case GIBBLES_MODE_WAIT_HIDDEN:
        case GIBBLES_MODE_DROP_IN:
        case GIBBLES_MODE_LEAP_AWAY:
            if (this->fade.has_visible_opacity()) {
                saved_model_render_flags = model_render_flags;
                saved_chunk_polygon_flags_and_mask = chunk_polygon_flags_and_mask;
                saved_chunk_polygon_flags_or_mask = chunk_polygon_flags_or_mask;
                model_render_flags |= 1;
                this->fade.set_flags_and_apply_damage_color();
                if (defer_render() == 0) {
                    draw();
                }
                this->fade.clear_flag_and_notify();
                chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
                chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
                model_render_flags = saved_model_render_flags;
            }
            break;
        default:
            if (fade != 0) {
                saved_model_render_flags = model_render_flags;
                saved_chunk_polygon_flags_and_mask = chunk_polygon_flags_and_mask;
                saved_chunk_polygon_flags_or_mask = chunk_polygon_flags_or_mask;
                this->fades[cam].set_flags_and_apply_damage_color();
                if (defer_render() == 0) {
                    if (vis == 1) {
                        draw();
                    } else {
                        draw_motion_model();
                    }
                }
                this->fades[cam].clear_flag_and_notify();
                chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
                chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
                model_render_flags = saved_model_render_flags;
            } else if (vis == 1) {
                draw();
            } else {
                draw_motion_model();
            }
            break;
        }
        end_effect_render();
        set_chunk_model_node_callback(NULL);
        pop_matrix();
        restore_scene_lighting();
        if (!(this->status_flags & 1)) {
            draw_ground_shadow(0, 0);
        }
    } else {
        this->update_position();
    }
}

void gibbles_render_node_callback(NJS_OBJECT *) {
    if (gibbles_render_node_index == 24) {
        rotate_matrix_x(NULL, gibbles_render_rotation_x);
    }
    gibbles_render_node_index += 1;
}

void TObjEneGibbles::clamp_angle(s32 angle) {
    if (angle < -ANGLE_DEGREES(50)) {
        angle = -ANGLE_DEGREES(50);
    } else if (angle > ANGLE_DEGREES(50)) {
        angle = ANGLE_DEGREES(50);
    }
    this->head_angle = lerp_angle_half(this->head_angle, angle);
}

void TObjEneGibbles::turn_toward_target() {
    Vec d;
    VecCopy(&d, &target->body_center);
    subtract_vector(&d, &body_center);
    clamp_angle(angle_diff_s16(rotation.y, (s32)(RADIANS_TO_ANGLE * atan2_float(d.x, d.z))));
}

void TObjEneGibbles::refresh_target() {
    if (status_flags & 0x40) {
        targetId = NO_ENTITY_ID;
        target = NULL;
        return;
    }
    if (!is_actor_cadence_frame(30)) {
        return;
    }
    if (test_actor_flags(ACTOR_STATUS_CONFUSE)) {
        u16 best_id;
        s32 i;
        TObjPlayer *p;
        u16 id;
        f32 best;
        f32 d;
        u16 tid;
        i = 0;
        best_id = NO_ENTITY_ID;
        Vec v = gibbles_target_zero_vec;
        best = movementParameters->search_range * movementParameters->search_range;
        for (; i < registered_player_count + registered_enemy_count; i++) {
            p = TObjPlayer::get_player_data(i);
            if (TObjCollidable::is_valid_and_active(p) && p != (TObjChara *)this) {
                id = p->get_entity_id();
                if (id < FIRST_OBJECT_ID && id != entity_id &&
                    !(p->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN))) {
                    VecCopy(&v, &p->body_center);
                    subtract_vector(&v, &body_center);
                    d = v.x * v.x + v.z * v.z;
                    if (d < best && check_path_obstructed(this, &p->body_center) != 1) {
                        best_id = id;
                        best = d;
                    }
                }
            }
        }
        targetId = best_id;
        tid = targetId;
        if (tid < 0x1000U) {
            TObjPlayer *q = get_player_by_client_id(tid);
            if (q != NULL) {
                if (q->get_floor() == get_current_floor()) {
                    target = q;
                    return;
                }
            }
            target = NULL;
            return;
        }
        if (tid < 0x4000U) {
            target = get_enemy_entity(tid);
        }
        return;
    }
    {
        u16 best_id2;
        u16 best_id;
        TObjPlayer *p;
        TObjPlayer *best_p2;
        TObjPlayer *best_p;
        s32 i;
        f32 best2;
        f32 best;
        f32 d;
        Vec v = gibbles_target_pair_zero_vec;
        best_id = NO_ENTITY_ID;
        best_p2 = NULL;
        best_id2 = best_id;
        best_p = NULL;
        i = 0;
        best = movementParameters->search_range * movementParameters->search_range;
        best2 = best;
        for (; i < registered_player_count; i++) {
            p = TObjPlayer::get_player_data(i);
            if (p == NULL)
                continue;
            if (p->get_entity_id() >= FIRST_ENEMY_ID)
                continue;
            if (p->get_floor() != get_current_floor())
                continue;
            if (p->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN))
                continue;
            VecCopy(&v, &p->body_center);
            subtract_vector(&v, &body_center);
            d = v.x * v.x + v.z * v.z;
            if ((p->appearance.classFlags & target_class_mask) && d < best &&
                check_path_obstructed(this, &p->body_center) != 1) {
                best_id = p->get_entity_id();
                best = d;
                best_p = p;
            }
            if (d < best2 && check_path_obstructed(this, &p->body_center) != 1) {
                best_id2 = p->get_entity_id();
                best2 = d;
                best_p2 = p;
            }
        }
        if (best2 < 900.0f && best_p2 != NULL) {
            targetId = best_id2;
            target = best_p2;
            return;
        }
        if (best_p != NULL) {
            targetId = best_id;
            target = best_p;
            return;
        }
        if (best_p2 != NULL) {
            targetId = best_id2;
            target = best_p2;
            return;
        }
        targetId = NO_ENTITY_ID;
        target = NULL;
    }
}

s32 TObjEneGibbles::update_action_hold_status() {
    if (TObjChara::update_action_hold_status() != 0) {
        switch (this->mode) {
        case GIBBLES_MODE_INIT:
        case GIBBLES_MODE_WAIT_HIDDEN:
        case GIBBLES_MODE_DROP_IN:
        case GIBBLES_MODE_LEAP_AWAY:
            if (fade.advance_toward_max() == 1) {
                this->status_flags &= ~0x143;
                this->status_flags |= 4;
                this->mode = GIBBLES_MODE_CHASE_TARGET;
                this->phase = GIBBLES_CHASE_TARGET_PHASE_PICK_DESTINATION;
                this->requested_action = 1;
                clear_actor_flags(0x06240000);
            }
            break;
        }
        return 1;
    }
    return 0;
}

s32 TObjEneGibbles::update_movement_status() {
    if (TObjChara::update_movement_status() != 0) {
        switch (this->mode) {
        case GIBBLES_MODE_INIT:
        case GIBBLES_MODE_WAIT_HIDDEN:
        case GIBBLES_MODE_DROP_IN:
        case GIBBLES_MODE_LEAP_AWAY:
            if (fade.advance_toward_max() == 1) {
                this->status_flags &= ~0x143;
                this->status_flags |= 4;
                this->mode = GIBBLES_MODE_CHASE_TARGET;
                this->phase = GIBBLES_CHASE_TARGET_PHASE_PICK_DESTINATION;
                this->requested_action = 1;
                clear_actor_flags(0x06240000);
            }
            break;
        }
        return 1;
    }
    return 0;
}

void TObjEneGibbles::run_idle_action() {
    switch (this->mode) {
    case GIBBLES_MODE_INIT:
        if (fade.has_visible_opacity()) {
            this->mode = GIBBLES_MODE_LEAP_AWAY;
            this->phase = GIBBLES_LEAP_AWAY_PHASE_START;
            this->requested_action = 0;
            clear_actor_flags(0x200000);
            set_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE);
            this->status_flags &= 0xFFFF0000;
            this->bodies->flags &= ~COLLISION_BODY_ENABLED;
        }
    case GIBBLES_MODE_JUMP_ATTACK:
    case GIBBLES_MODE_WANDER:
        return;
    case GIBBLES_MODE_LEAP_AWAY:
        if (!(this->status_flags & 0x40)) {
            this->mode = GIBBLES_MODE_INIT;
            return;
        }
        break;
    default:
        this->phase = 0;
        this->mode = GIBBLES_MODE_WANDER;
        this->requested_action = 1;
        this->actorFlags &= 0xF99BFFFF;
        break;
    }
}

void TObjEneGibbles::init_state() {
    set_position_from(&home_position);
    refresh_collision_body_centers();
    this->actorFlags &= 0xFFDFFFFF;
    this->actorFlags |= ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE;
    this->bodies->flags &= ~COLLISION_BODY_ENABLED;
}

void TObjEneGibbles::update_wander() {
    advance_animation();
    if (target != NULL) {
        mode = GIBBLES_MODE_CHASE_TARGET;
        phase = GIBBLES_CHASE_TARGET_PHASE_PICK_DESTINATION;
        clear_actor_flags(0x06240000);
        status_flags &= 0xFFFF0000;
        status_flags |= 4;
        bodies->flags |= COLLISION_BODY_ENABLED;
    } else {
        status_flags &= 0xFFFFFFFB;
    }
    enemy_wander_home(movementParameters->move_speed, 100.0f, 100.0f, movementParameters->turn_speed);
    refresh_collision_body_centers();
    check_object_collisions();
    check_enemy_body_collisions(this);
    update_enemy_collision_flags();
    clear_actor_flags(0x200000);
    play_ground_contact_sound();
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
    submit_cursor_candidate(this, -1);
}

void TObjEneGibbles::state_appear() {
    this->actorFlags &= 0xFFDFFFFF;
    this->actorFlags |= ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE;
    this->status_flags &= ~0x107;
    this->bodies->flags &= ~COLLISION_BODY_ENABLED;
    advance_animation();
    switch (this->phase) {
    default:
    case GIBBLES_LEAP_AWAY_PHASE_START:
        this->phase = GIBBLES_LEAP_AWAY_PHASE_TAKE_OFF;
        this->requested_action = 5;
        this->jump_height = 0.0f;
        this->jump_speed = 16.483517f;
        apply_actor_gravity(this, NULL, 0.0f);
        break;
    case GIBBLES_LEAP_AWAY_PHASE_TAKE_OFF:
        if (is_passing_frame(8.0f)) {
            this->phase = GIBBLES_LEAP_AWAY_PHASE_FADE_OUT;
            spawn_ground_contact_effect();
            play_sound_effect(this->resolve_sound_id(0x3A82F), &position, 0, 0);
            this->fade.reset_color();
        }
        apply_actor_gravity(this, NULL, 0.0f);
        break;
    case GIBBLES_LEAP_AWAY_PHASE_FADE_OUT:
        if (this->fade.decay_value_toward_floor() == 1) {
            this->phase = GIBBLES_LEAP_AWAY_PHASE_DONE;
        } else {
            this->jump_height = this->jump_height + this->jump_speed;
            this->jump_speed = this->jump_speed - 1.0989012f;
        }
        break;
    case GIBBLES_LEAP_AWAY_PHASE_DONE:
        this->set_position_from(&home_position);
        this->update_prev_position();
        this->scale.z = 1.0f;
        this->scale.y = 1.0f;
        this->scale.x = 1.0f;
        this->status_flags &= 0xFFFF0000;
        this->status_flags |= 1;
        break;
    }
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
}

void TObjEneGibbles::run_move_action() {
    switch (this->mode) {
    default:
        if (this->status_flags & 4) {
            this->mode = GIBBLES_MODE_CHASE_TARGET;
            this->phase = GIBBLES_CHASE_TARGET_PHASE_PICK_DESTINATION;
            this->requested_action = 1;
            this->actorFlags &= ~(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE);
        } else if (this->status_flags & 1) {
            this->mode = GIBBLES_MODE_WAIT_HIDDEN;
            this->phase = GIBBLES_WAIT_HIDDEN_PHASE_START;
            this->actorFlags |= ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE;
        }
        this->bodies->flags |= COLLISION_BODY_ENABLED;
        return;
    case GIBBLES_MODE_WAIT_HIDDEN:
        if (this->status_flags & 2) {
            this->mode = GIBBLES_MODE_DROP_IN;
            this->phase = GIBBLES_DROP_IN_PHASE_START;
            this->actorFlags |= ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE;
        }
        return;
    case GIBBLES_MODE_DROP_IN:
        if (this->status_flags & 4) {
            this->mode = GIBBLES_MODE_CHASE_TARGET;
            this->phase = GIBBLES_CHASE_TARGET_PHASE_PICK_DESTINATION;
            this->requested_action = 1;
            this->actorFlags &= ~(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE);
            return;
        }
        break;
    case GIBBLES_MODE_CHASE_TARGET:
        if (this->status_flags & 3) {
            this->mode = GIBBLES_MODE_WAIT_HIDDEN;
            this->phase = GIBBLES_WAIT_HIDDEN_PHASE_START;
            this->actorFlags |= ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE;
            this->status_flags &= 0xFFFF0000;
            this->status_flags |= 1;
            this->bodies->flags |= COLLISION_BODY_ENABLED;
            return;
        }
        break;
    }
}

void TObjEneGibbles::update_spawn_state() {
    this->actorFlags &= 0xFFDFFFFF;
    this->actorFlags |= ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE;
    this->bodies->flags &= ~COLLISION_BODY_ENABLED;
    switch (this->phase) {
    case GIBBLES_WAIT_HIDDEN_PHASE_START:
        this->phase = GIBBLES_WAIT_HIDDEN_PHASE_WAIT_FOR_TARGET;
        apply_actor_gravity(this, NULL, 0.0f);
        return;
    case GIBBLES_WAIT_HIDDEN_PHASE_WAIT_FOR_TARGET:
        if (horizontal_distance_squared(&target->body_center, &body_center) < 40000.0f) {
            this->phase = GIBBLES_WAIT_HIDDEN_PHASE_DONE;
        }
    case 2:
        return;
    case GIBBLES_WAIT_HIDDEN_PHASE_DONE:
        this->status_flags &= 0xFFFF0000;
        this->status_flags |= 2;
        break;
    }
}

void TObjEneGibbles::update_death_sequence() {
    this->actorFlags &= 0xFFDFFFFF;
    this->actorFlags |= ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE;
    this->bodies->flags &= ~COLLISION_BODY_ENABLED;
    advance_animation();
    switch (this->phase) {
    case 2:
        break;
    case GIBBLES_DROP_IN_PHASE_START:
        this->phase = GIBBLES_DROP_IN_PHASE_FALL;
        this->requested_action = 5;
        fade.start_fade_in();
        this->jump_height = 100.00001f;
        this->jump_speed = 1.0989012f;
        apply_actor_gravity(this, NULL, 0.0f);
        break;
    case GIBBLES_DROP_IN_PHASE_FALL:
        if (fade.advance_toward_max() != 0) {
            this->jump_height = this->jump_height - this->jump_speed;
            this->jump_speed += 1.0989012f;
        } else {
            this->frame = 22.0f;
        }
        if (is_passing_frame((this->frame_count - 1.0f) - this->play_speed)) {
            this->jump_height = 0.0f;
            this->jump_speed = 0.0f;
            switch (landing_damage_players()) {
            case 0:
                ::play_ground_contact_sound(&position);
                break;
            default:
            case 1:
                play_sound_effect(resolve_sound_id(0x3AD32), &position, 0, 0);
                break;
            }
            shake_camera_in_room();
            this->phase = GIBBLES_DROP_IN_PHASE_LAND;
        }
        break;
    case GIBBLES_DROP_IN_PHASE_LAND:
        if (is_passing_frame((this->frame_count - 1.0f) - this->play_speed)) {
            this->status_flags &= 0xFFFF0000;
            this->status_flags |= 4;
        }
        break;
    }
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
}

void TObjEneGibbles::state_chase_target() {
    f32 d;
    s32 ok;
    this->bodies->flags |= COLLISION_BODY_ENABLED;
    this->actorFlags &= 0xF9DBFFFF;
    if (this->target == NULL) {
        return;
    }
    switch (this->phase) {
    case 2:
        break;
    case GIBBLES_CHASE_TARGET_PHASE_PICK_DESTINATION:
        if (select_enemy_destination(this, target->body_center, 7) != 0) {
            this->phase = GIBBLES_CHASE_TARGET_PHASE_APPROACH;
            copy_position_if_valid(this, body_center);
            apply_actor_gravity(this, NULL, 0.0f);
            this->state_timer = 0.0f;
        } else {
            this->phase = 0;
            this->mode = GIBBLES_MODE_WANDER;
            this->requested_action = 1;
            this->actorFlags &= 0xF99BFFFF;
        }
        break;
    case GIBBLES_CHASE_TARGET_PHASE_APPROACH: {
        f32 speed = gibbles_ai_parameters->walk_speed;
        this->state_timer += speed;
        enemy_move_toward(this, movementParameters->turn_speed, target->body_center, 0, speed);
    }
        d = horizontal_distance_squared(&move_destination, &position);
        ok = select_enemy_destination(this, target->body_center, 1);
        if (d >= 22500.0f && ok != 0) {
            this->status_flags |= 0x10;
        } else if (this->state_timer >= 50.0f) {
            this->state_timer = 0.0f;
            if (random_ratio() < this->jump_attack_chance && ok != 0) {
                this->status_flags |= 0x10;
            } else {
                this->status_flags &= ~0x10;
            }
        } else {
            this->status_flags &= ~0x10;
        }
        {
            f32 r = movementParameters->move_speed + this->bodies->radius;
            if (d < r * r) {
                this->phase = GIBBLES_CHASE_TARGET_PHASE_ARRIVE;
            }
        }
        break;
    case GIBBLES_CHASE_TARGET_PHASE_ARRIVE:
        this->status_flags &= ~0x10;
        this->phase = GIBBLES_CHASE_TARGET_PHASE_PICK_DESTINATION;
        break;
    }
    play_ground_contact_sound();
    advance_animation();
    turn_toward_target();
    this->check_object_collisions();
    check_enemy_body_collisions(this);
    this->update_enemy_collision_flags();
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
    submit_cursor_candidate(this, -1);
}

s32 TObjEneGibbles::is_target_in_attack_range() {
    Vec v;
    f32 rad;
    f32 dist;
    s32 ang;
    TObjChara *obj;
    CollisionBody *body;
    if (this->mode >= GIBBLES_MODE_CHASE_TARGET) {
        obj = this->target;
        if (obj != NULL && this->attack_params != NULL && !(obj->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN))) {
            dist = calc_xz_distance_sq(this, obj, &v);
            ang = angle_difference_abs(this->rotation.y, (s32)(RADIANS_TO_ANGLE * atan2_float(v.x, v.z)));
            body = this->target->bodies;
            if (body != NULL) {
                rad = body->radius;
            } else {
                rad = 10.0f;
            }
            if (this->status_flags & 8) {
                this->attack_kind = GIBBLES_COMBAT_PUNCH;
                if (dist <= (rad + gibbles_combat_stat_entries[attack_kind]->get_attack_range()) *
                                (rad + gibbles_combat_stat_entries[attack_kind]->get_attack_range()) &&
                    ang <= gibbles_combat_stat_entries[attack_kind]->get_attack_angle()) {
                    return 1;
                }
            } else if (this->status_flags & 0x10) {
                this->attack_kind = GIBBLES_COMBAT_JUMP_ATTACK;
                if (dist <= (150.0f + rad) * (150.0f + rad) && ang <= ANGLE_DEGREES(15)) {
                    return 1;
                }
            } else {
                this->attack_kind = GIBBLES_COMBAT_ATTACK;
                if (dist <= (rad + gibbles_combat_stat_entries[attack_kind]->get_attack_range()) *
                                (rad + gibbles_combat_stat_entries[attack_kind]->get_attack_range()) &&
                    ang <= gibbles_combat_stat_entries[attack_kind]->get_attack_angle()) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

void TObjEneGibbles::run_attack_action() {
    Vec v;
    switch (this->attack_kind) {
    case GIBBLES_COMBAT_ATTACK:
    default: {
        VecCopy(&v, &this->target->body_center);
        subtract_vector(&v, &this->body_center);
        f64 t = atan2_float(v.x, v.z);
        this->mode = GIBBLES_MODE_ATTACK;
        if ((s32)(RADIANS_TO_ANGLE * t) < 16) {
            this->phase = GIBBLES_ATTACK_PHASE_WIND_UP;
            this->requested_action = 2;
        } else {
            this->phase = GIBBLES_ATTACK_PHASE_TURN;
            this->requested_action = 1;
        }
        break;
    }
    case GIBBLES_COMBAT_PUNCH:
        this->mode = GIBBLES_MODE_PUNCH;
        this->phase = GIBBLES_PUNCH_PHASE_START;
        this->requested_action = 3;
        break;
    case GIBBLES_COMBAT_JUMP_ATTACK:
        this->mode = GIBBLES_MODE_JUMP_ATTACK;
        this->phase = GIBBLES_JUMP_ATTACK_PHASE_START;
        this->requested_action = 4;
        this->status_flags &= 0xFFFFFF7F;
        break;
    }
    bind_enemy_combat_stats(NULL, gibbles_combat_stat_entries[this->attack_kind], NULL);
    this->bodies->flags |= COLLISION_BODY_ENABLED;
    this->actorFlags &= ~(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE);
    this->actorFlags |= 0x200000;
}

void TObjEneGibbles::slam_damage_players(s32 node) {
    Vec v;
    DirectAttackPayload a;
    f32 d;
    s32 i;
    TObjPlayer *p;

    if (node == 53) {
        render_and_get_joint_pos(&v, 53);
    } else if (node == 31) {
        render_and_get_joint_pos(&v, 31);
    } else {
        return;
    }
    v.y += 20.0f;
    if (csnVecterUnder(&v, 0x16EF) != 0) {
        if (spawn_ground_impact_effects(&v, 2.0f) == 0) {
            v.y += 5.0f;
            spawn_particle_effect(&v, 100);
        }
        for (i = 0; i < entity_table_count; i++) {
            p = TObjPlayer::get_player_data(i);
            if (TObjCollidable::is_valid_and_active(p) && p->get_entity_id() < FIRST_ENEMY_ID) {
                d = horizontal_distance_squared(&p->body_center, &v);
                if (d <= gibbles_combat_stat_entries[0]->get_damage_radius() *
                             gibbles_combat_stat_entries[0]->get_damage_radius()) {
                    a.kind = ATTACK_KIND_PHYSICAL;
                    a.power = gibbles_combat_stat_entries[0]->get_atp_min();
                    p->apply_knockback_from_attacker(this, p->receive_direct_attack(this, a, NULL, -1, -1));
                }
            }
        }
    }
}

#pragma push
#pragma opt_loop_invariants off

s32 TObjEneGibbles::landing_damage_players() {
    s32 i;
    TObjPlayer *pl;

    for (i = 0; i < entity_table_count; i++) {
        pl = TObjPlayer::get_player_data(i);
        if (TObjCollidable::is_valid_and_active(pl) && pl->get_entity_id() < 0x1000U) {
            f32 dist = horizontal_distance_squared(&pl->body_center, &position);
            if (dist <= gibbles_combat_stat_entries[1]->get_damage_radius() *
                            gibbles_combat_stat_entries[1]->get_damage_radius()) {
                DirectAttackPayload attack;
                attack.kind = ATTACK_KIND_PHYSICAL;
                attack.power = gibbles_combat_stat_entries[1]->get_atp_min();
                f32 res = pl->receive_direct_attack(this, attack, NULL, -1, -1);
                pl->apply_knockback_from_attacker(this, res);
                if (res > 0.0f) {
                    pl->set_actor_flags(ACTOR_FLAG_HIT | ACTOR_FLAG_HEAVY_DAMAGE);
                }
            }
        }
    }
    return spawn_ground_contact_effect();
}

#pragma push
#pragma opt_loop_invariants off

bool TObjEneGibbles::attack_from_joint_53(s32 trigger_hit_reaction, f32 power) {
    bool hit = false;
    s32 i;
    TObjCollidable *candidate;
    DirectAttackPayload attack;
    if (actor_frame_tick % 5 != 0) {
        return false;
    }
    render_and_get_joint_pos(&attack_colliders[0]->position, 53);
    clear_battle_param_slots();
    this->attack_colliders[0]->check_object_collisions();
    if (this->attack_colliders[0]->bodies->flags & COLLISION_BODY_TOUCHES_PLAYER) {
        for (i = 0; i < 16; i++) {
            candidate = TObjPlayer::get_battle_param(i);
            if (candidate == NULL) {
                break;
            }
            if (!obj_is_hit_receivable(candidate)) {
                continue;
            }
            TObjChara *target = (TObjChara *)candidate;
            if (!target->select_melee_contact_body(this, 1.0f)) {
                continue;
            }
            if (power <= 0.0f) {
                power = target->receive_physical_attack(this, 1.0f);
            } else {
                attack.kind = ATTACK_KIND_PHYSICAL;
                attack.power = power;
                power = target->receive_direct_attack(this, attack, NULL, -1, -1);
            }
            target->apply_knockback_from_attacker(this, power);
            if (trigger_hit_reaction == 1 && power > 0.0f) {
                target->set_actor_flags(ACTOR_FLAG_HIT | ACTOR_FLAG_HEAVY_DAMAGE);
                armor = (s16)(armor + power);
                armor_state = 0x10E;
            }
            hit = true;
        }
    }
    return hit;
}

#pragma pop

#pragma push
#pragma opt_loop_invariants off

bool TObjEneGibbles::attack_from_joint_31(s32 trigger_hit_reaction, f32 power) {
    bool hit = false;
    s32 i;
    TObjCollidable *candidate;
    DirectAttackPayload attack;
    if (actor_frame_tick % 5 != 0) {
        return false;
    }
    render_and_get_joint_pos(&attack_colliders[0]->position, 31);
    clear_battle_param_slots();
    this->attack_colliders[0]->check_object_collisions();
    if (this->attack_colliders[0]->bodies->flags & COLLISION_BODY_TOUCHES_PLAYER) {
        for (i = 0; i < 16; i++) {
            candidate = TObjPlayer::get_battle_param(i);
            if (candidate == NULL) {
                break;
            }
            if (!obj_is_hit_receivable(candidate)) {
                continue;
            }
            TObjChara *target = (TObjChara *)candidate;
            if (!target->select_melee_contact_body(this, 1.0f)) {
                continue;
            }
            if (power <= 0.0f) {
                power = target->receive_physical_attack(this, 1.0f);
            } else {
                attack.kind = ATTACK_KIND_PHYSICAL;
                attack.power = power;
                power = target->receive_direct_attack(this, attack, NULL, -1, -1);
            }
            target->apply_knockback_from_attacker(this, power);
            if (trigger_hit_reaction == 1 && power > 0.0f) {
                target->set_actor_flags(ACTOR_FLAG_HIT | ACTOR_FLAG_HEAVY_DAMAGE);
                armor = (s16)(armor + power);
                armor_state = 0x10E;
            }
            hit = true;
        }
    }
    return hit;
}

#pragma pop

void TObjEneGibbles::state_attack() {
    bodies->flags |= COLLISION_BODY_ENABLED;
    actorFlags &= ~(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE);
    u16 id = targetId;
    if (id < FIRST_ENEMY_ID) {
        TObjPlayer *p = get_player_by_client_id(id);
        if (p != NULL && p->get_floor() == get_current_floor()) {
            target = p;
        } else {
            target = NULL;
        }
    } else if (id < FIRST_OBJECT_ID) {
        target = get_enemy_entity(id);
    } else {
        targetId = NO_ENTITY_ID;
        target = NULL;
    }
    switch (phase) {
    case GIBBLES_ATTACK_PHASE_TURN:
        if (target == NULL) {
            phase = GIBBLES_ATTACK_PHASE_TURN;
            actorFlags &= 0xFFDFFFFF;
            resetTimer = 0;
        } else {
            Vec d;
            s32 diff;
            VecCopy(&d, &target->body_center);
            subtract_vector(&d, &body_center);
            diff = turn_toward_direction(movementParameters->turn_speed, &d);
            if (!(actorFlags & ACTOR_FLAG_ON_GROUND)) {
                apply_actor_gravity(this, NULL, 0.0f);
            }
            if (diff < 16) {
                status_flags |= 0x100;
                phase = GIBBLES_ATTACK_PHASE_WIND_UP;
                requested_action = 2;
                if (check_path_obstructed(this, &target->body_center) == 1) {
                    velocity.x = velocity.y = velocity.z = 0.0f;
                } else {
                    calc_velocity_toward_destination(this, body_center, target->body_center,
                                                     movementParameters->move_speed);
                }
            }
        }
        break;
    case GIBBLES_ATTACK_PHASE_WIND_UP:
        requested_action = 2;
        if (is_passing_frame(5.0f)) {
            phase = GIBBLES_ATTACK_PHASE_SLAM_1;
            play_sound_effect(resolve_sound_id(0x3AD34), &position, 0, 0);
        }
        break;
    case GIBBLES_ATTACK_PHASE_SLAM_1:
        requested_action = 2;
        if (is_passing_frame(8.0f)) {
            slam_damage_players(0x1F);
        } else {
            attack_from_joint_31(0, 0.0f);
        }
        if (13.0f <= frame && frame <= 19.0f) {
            attack_stub();
        }
        if (is_passing_frame(15.0f)) {
            phase = GIBBLES_ATTACK_PHASE_ADVANCE_2;
        }
        break;
    case GIBBLES_ATTACK_PHASE_ADVANCE_2:
        requested_action = 2;
        move_with_wall_slide(this);
        if (is_passing_frame(19.0f)) {
            phase = GIBBLES_ATTACK_PHASE_SLAM_2;
            play_sound_effect(resolve_sound_id(0x3AD34), &position, 0, 0);
        }
        break;
    case GIBBLES_ATTACK_PHASE_SLAM_2:
        requested_action = 2;
        if (is_passing_frame(23.0f)) {
            slam_damage_players(0x35);
        } else {
            attack_from_joint_53(0, 0.0f);
        }
        if (24.0f <= frame && frame <= 34.0f) {
            attack_stub();
        }
        if (is_passing_frame(31.0f)) {
            phase = GIBBLES_ATTACK_PHASE_ADVANCE_3;
        }
        break;
    case GIBBLES_ATTACK_PHASE_ADVANCE_3:
        requested_action = 2;
        move_with_wall_slide(this);
        if (is_passing_frame(38.0f)) {
            phase = GIBBLES_ATTACK_PHASE_SLAM_3;
            play_sound_effect(resolve_sound_id(0x3AD34), &position, 0, 0);
        }
        break;
    case GIBBLES_ATTACK_PHASE_SLAM_3:
        requested_action = 2;
        if (is_passing_frame(40.0f)) {
            slam_damage_players(0x1F);
        } else {
            attack_from_joint_31(0, 0.0f);
        }
        if (43.0f <= frame && frame <= 54.0f) {
            attack_stub();
        }
        if (is_passing_frame((frame_count - 1.0f) - play_speed)) {
            requested_action = 0;
            phase = GIBBLES_ATTACK_PHASE_REST;
            resetTimer = (s16)gibbles_ai_parameters->attack_recovery;
        }
        break;
    case GIBBLES_ATTACK_PHASE_REST:
        if (--resetTimer < 0) {
            requested_action = 1;
            phase = GIBBLES_ATTACK_PHASE_TURN;
            actorFlags &= 0xFFDFFFFF;
            resetTimer = 0;
            status_flags &= ~0x100;
        }
        break;
    }
    play_distance_sound();
    advance_animation();
    clamp_angle(0);
    check_object_collisions();
    check_enemy_body_collisions(this);
    update_enemy_collision_flags();
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
    submit_cursor_candidate(this, -1);
}

void TObjEneGibbles::state_punch() {
    TObjPlayer *p;
    u16 id;
    id = targetId;
    if (id < FIRST_ENEMY_ID) {
        p = get_player_by_client_id(id);
        if (p != NULL && p->get_floor() == get_current_floor()) {
            target = p;
        } else {
            target = NULL;
        }
    } else if (id < FIRST_OBJECT_ID) {
        target = get_enemy_entity(id);
    } else {
        targetId = NO_ENTITY_ID;
        target = NULL;
    }
    bodies->flags |= COLLISION_BODY_ENABLED;
    actorFlags &= ~(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE);
    play_ground_contact_sound();
    advance_animation();
    clamp_angle(0);
    switch (phase) {
    case GIBBLES_PUNCH_PHASE_START:
        phase = GIBBLES_PUNCH_PHASE_STRIKE;
        apply_actor_gravity(this, NULL, 0.0f);
        status_flags |= 0x100;
        play_sound_effect(resolve_sound_id(0x3AD2E), &position, 0, 0);
        break;
    case GIBBLES_PUNCH_PHASE_STRIKE:
    case GIBBLES_PUNCH_PHASE_FOLLOW_THROUGH:
        if (!(actorFlags & ACTOR_FLAG_ON_GROUND)) {
            apply_actor_gravity(this, NULL, 0.0f);
        }
        if (is_passing_frame(10.0f)) {
            play_sound_effect(resolve_sound_id(0x3A82D), &body_center, 0, 0);
        }
        if (is_passing_frame(24.0f)) {
            phase = GIBBLES_PUNCH_PHASE_FOLLOW_THROUGH;
        }
        if (phase == GIBBLES_PUNCH_PHASE_STRIKE) {
            attack_from_joint_31(1, gibbles_combat_stat_entries[2]->get_atp_min());
        }
        if (action_flags != 4) {
            phase = GIBBLES_PUNCH_PHASE_DONE;
            combo_count++;
        }
        break;
    case GIBBLES_PUNCH_PHASE_DONE:
        update_move_state();
        if (combo_count >= 2) {
            combo_count = 0;
            status_flags &= ~0x108;
        }
        actorFlags &= 0xFFDFFFFF;
        break;
    }
    check_object_collisions();
    check_enemy_body_collisions(this);
    update_enemy_collision_flags();
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
    submit_cursor_candidate(this, -1);
}

void TObjEneGibbles::state_jump_attack() {
    if (targetId < FIRST_ENEMY_ID) {
        TObjPlayer *p = get_player_by_client_id(targetId);
        if (p != NULL && p->get_floor() == get_current_floor()) {
            target = p;
        } else {
            target = NULL;
        }
    } else if (targetId < FIRST_OBJECT_ID) {
        target = get_enemy_entity(targetId);
    } else {
        targetId = NO_ENTITY_ID;
        target = NULL;
    }
    advance_animation();
    clamp_angle(0);
    switch (phase) {
    case 2:
        break;
    case GIBBLES_JUMP_ATTACK_PHASE_START:
        jump_height = 0.0f;
        if (!(actorFlags & ACTOR_FLAG_ON_GROUND)) {
            apply_actor_gravity(this, NULL, 0.0f);
        }
        wait_timer = 0;
        if (status_flags & 0x80) {
            wait_frames = gibbles_ai_parameters->wait_frames;
            set_min_clamped_entry_value(6, gibbles_ai_parameters->landing_speed);
        } else {
            wait_frames = gibbles_ai_parameters->wait_frames;
            set_min_clamped_entry_value(6, gibbles_ai_parameters->landing_speed);
        }
        phase = GIBBLES_JUMP_ATTACK_PHASE_WAIT;
        actorFlags &= ~(ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE);
        status_flags &= ~0x80;
        status_flags |= 0x100;
        break;
    case GIBBLES_JUMP_ATTACK_PHASE_WAIT:
        wait_timer++;
        if (wait_timer >= wait_frames) {
            if (target != NULL) {
                Vec v;
                if (select_enemy_destination(this, target->body_center, 1) != 0) {
                    f32 dist;
                    phase = GIBBLES_JUMP_ATTACK_PHASE_LEAP;
                    copy_position_if_valid(this, body_center);
                    VecCopy(&v, &move_destination);
                    subtract_vector(&v, &body_center);
                    dist = newton_sqrtf(v.x * v.x + v.z * v.z);
                    dist -= 15.0f;
                    calc_velocity_toward_destination(this, move_origin, move_destination, 0.026923077f * dist);
                    play_sound_effect(resolve_sound_id(0x3A82F), &position, 0, 0);
                    jump_speed = 12.5f;
                    requested_action = 5;
                    actorFlags |= ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE;
                    bodies->flags &= ~COLLISION_BODY_ENABLED;
                    goto done;
                }
            }
            enemy_set_heading_velocity(0.0f, this, rotation.y);
            status_flags &= ~0x100;
            mode = GIBBLES_MODE_CHASE_TARGET;
            phase = GIBBLES_CHASE_TARGET_PHASE_PICK_DESTINATION;
            requested_action = 1;
            actorFlags &= ~(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE);
        done:
            spawn_ground_contact_effect();
        }
        submit_cursor_candidate(this, -1);
        break;
    case GIBBLES_JUMP_ATTACK_PHASE_LEAP:
        if (frame >= 8.0f) {
            move_with_wall_slide(this);
            jump_height += jump_speed;
            if (frame >= 25.0f) {
                jump_speed -= 1.0989012f;
            } else {
                jump_speed -= 0.5f;
            }
        }
        if (is_passing_frame(frame_count - 1.0f - play_speed)) {
            phase = GIBBLES_JUMP_ATTACK_PHASE_LAND;
            jump_height = 0.0f;
            switch (landing_damage_players()) {
            case 0:
                ::play_ground_contact_sound(&position);
                break;
            case 1:
            default:
                play_sound_effect(resolve_sound_id(0x3AD32), &position, 0, 0);
                break;
            }
            actorFlags &= ~(ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE);
            bodies->flags |= COLLISION_BODY_ENABLED;
            status_flags &= ~0x10;
            requested_action = 6;
            shake_camera_in_room();
        }
        break;
    case GIBBLES_JUMP_ATTACK_PHASE_LAND:
        if (!(actorFlags & ACTOR_FLAG_ON_GROUND)) {
            apply_actor_gravity(this, NULL, 0.0f);
        }
        if (is_passing_frame(frame_count - 1.0f - play_speed)) {
            actorFlags &= ~0x200000;
            enemy_set_heading_velocity(0.0f, this, rotation.y);
            status_flags &= ~0x100;
            mode = GIBBLES_MODE_CHASE_TARGET;
            phase = GIBBLES_CHASE_TARGET_PHASE_PICK_DESTINATION;
            requested_action = 1;
            actorFlags &= ~(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE);
        }
        submit_cursor_candidate(this, -1);
        break;
    }
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
}

#pragma pop

int TObjEneGibbles::test_flag_256() {
    Vec v;
    TObjPlayer *pl;
    s32 i;
    s32 flags;
    flags = this->status_flags;
    if (flags & 0x20) {
        return 1;
    }
    if ((flags & 4) && this->mode != GIBBLES_MODE_JUMP_ATTACK && this->armor > 0) {
        for (i = 0; i < registered_player_count; i++) {
            pl = TObjPlayer::get_player_data(i);
            if (pl != NULL && !(pl->actorFlags & ACTOR_FLAG_DEAD) &&
                TObjPlayer::calc_distance_to_client(this, i, &v) < 900.0f &&
                angle_difference_abs(this->rotation.y, (s32)(RADIANS_TO_ANGLE * atan2_float(v.x, v.z))) <
                    ANGLE_DEGREES(60) &&
                pl->test_action_mask(PLAYER_ACTION_MASK_ATTACK)) {
                VecCopy(&v, &body_center);
                subtract_vector(&v, &pl->body_center);
                if (angle_difference_abs(pl->rotation.y, (s32)(RADIANS_TO_ANGLE * atan2_float(v.x, v.z))) <
                    ANGLE_DEGREES(60)) {
                    this->guarded_player = pl;
                    this->status_flags |= 0x20;
                    return 1;
                }
            }
        }
    }
    return 0;
}

void TObjEneGibbles::run_miss_reaction() {
    if (this->mode != GIBBLES_MODE_GUARD && this->mode != GIBBLES_MODE_JUMP_ATTACK) {
        this->mode = GIBBLES_MODE_GUARD;
        this->phase = GIBBLES_GUARD_PHASE_START;
        this->requested_action = 7;
    }
    this->bodies->flags |= COLLISION_BODY_ENABLED;
    this->actorFlags &= 0xF99BFFFF;
}

void TObjEneGibbles::state_guard() {
    this->advance_animation();
    this->clamp_angle(0);
    if (!(this->actorFlags & ACTOR_FLAG_ON_GROUND)) {
        apply_actor_gravity(this, NULL, 0.0f);
    }
    switch (this->phase) {
    case GIBBLES_GUARD_PHASE_START:
        this->phase = GIBBLES_GUARD_PHASE_GUARD;
        apply_actor_gravity(this, NULL, 0.0f);
        if (this->guarded_player != NULL) {
            this->armor = (s16)__fnmsubs(0.2f,
                                         (f32)(this->guarded_player->get_atp() +
                                               this->guarded_player->get_actor_attack_params_atp_min() +
                                               this->guarded_player->get_atp_range() - this->dfp),
                                         (f32)this->armor);
            if (this->armor <= 0) {
                this->armor = 0;
                this->status_flags |= 8;
            }
        }
        this->actorFlags |= ACTOR_FLAG_INVULNERABLE;
        play_sound_effect(this->resolve_sound_id(0x3A330), &position, 0, 0);
        break;
    case GIBBLES_GUARD_PHASE_GUARD:
        if (this->is_passing_frame(5.0f)) {
            this->armor_state = 0x107;
        }
        if (this->is_passing_frame(12.0f)) {
            this->actorFlags &= ~(ACTOR_FLAG_ATTACK_MISSED | ACTOR_FLAG_INVULNERABLE);
            this->status_flags &= ~0x20;
            if (this->test_flag_256() != 0) {
                this->phase = GIBBLES_GUARD_PHASE_START;
                this->frame = 0.0f;
            } else {
                this->phase = GIBBLES_GUARD_PHASE_DONE;
            }
            this->update_move_state();
        }
        break;
    case GIBBLES_GUARD_PHASE_DONE:
    default:
        this->actorFlags &= ~(ACTOR_FLAG_ATTACK_MISSED | ACTOR_FLAG_INVULNERABLE);
        this->status_flags &= ~0x20;
        break;
    }
    check_object_collisions();
    check_enemy_body_collisions(this);
    update_enemy_collision_flags();
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
    this->actorFlags &= 0xFFDFFFFF;
}

void TObjEneGibbles::run_hit_reaction() {
    if (this->mode != GIBBLES_MODE_HIT_REACTION) {
        if (this->status_flags & 0x100) {
            s32 i;
            this->referenceHp = this->hp;
            this->actorFlags &= ~ACTOR_FLAG_HIT;
            this->hit_flags = 0;
            for (i = 0; i < this->body_count; i++) {
                bodies[i].flags &= ~COLLISION_BODY_HIT;
            }
        } else {
            Vec v;
            TObjPlayer *pl = get_player_by_client_id(this->attacker_id);
            if (pl != NULL) {
                VecCopy(&v, &pl->body_center);
                subtract_vector(&v, &body_center);
                angle_difference_abs(this->rotation.y, (s32)(RADIANS_TO_ANGLE * atan2_float(v.x, v.z)));
            }
            this->mode = GIBBLES_MODE_HIT_REACTION;
            this->requested_action = 8;
            this->phase = GIBBLES_HIT_REACTION_PHASE_START;
            this->actorFlags &= 0xF9DBFFFF;
        }
    }
    bodies->flags |= COLLISION_BODY_ENABLED;
}

void TObjEneGibbles::update_action_state() {
    advance_animation();
    clamp_angle(0);
    switch (this->phase) {
    case 2:
        break;
    case GIBBLES_HIT_REACTION_PHASE_START:
        this->phase = GIBBLES_HIT_REACTION_PHASE_MOTION;
        apply_actor_gravity(this, NULL, 0.0f);
        play_sound_effect(resolve_sound_id(0x3AD34), &position, 0, 0);
        break;
    case GIBBLES_HIT_REACTION_PHASE_MOTION:
        this->velocity.z = 0.0f;
        this->velocity.x = 0.0f;
        apply_actor_gravity(this, NULL, 0.0f);
        if ((u32)this->action_flags != 8U) {
            this->phase = GIBBLES_HIT_REACTION_PHASE_RECOVER;
        }
        break;
    case GIBBLES_HIT_REACTION_PHASE_RECOVER:
        if (!(this->actorFlags & ACTOR_FLAG_ON_GROUND)) {
            apply_actor_gravity(this, NULL, 0.0f);
        }
        this->actorFlags &= ~(ACTOR_FLAG_HIT | ACTOR_FLAG_HEAVY_DAMAGE);
        this->bodies->flags &= ~COLLISION_BODY_HIT;
        this->referenceHp = (s16)this->hp;
        if (random_ratio() < this->hit_jump_chance) {
            this->mode = GIBBLES_MODE_JUMP_ATTACK;
            this->phase = GIBBLES_JUMP_ATTACK_PHASE_START;
            this->requested_action = 4;
            this->status_flags |= 0x90;
        }
        break;
    }
    check_object_collisions();
    check_enemy_body_collisions(this);
    update_enemy_collision_flags();
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
    submit_cursor_candidate(this, -1);
    this->actorFlags &= 0xFFDFFFFF;
}

void TObjEneGibbles::run_death_reaction() {
    if (this->mode != GIBBLES_MODE_DEAD) {
        this->mode = GIBBLES_MODE_DEAD;
        this->phase = GIBBLES_DEAD_PHASE_START;
        this->requested_action = 9;
        this->bodies->flags &= ~COLLISION_BODY_ENABLED;
        refresh_lobby_state();
        send_entity_set_flags();
    }
}

void TObjEneGibbles::state_dead() {
    Vec point;
    switch (this->phase) {
    case GIBBLES_DEAD_PHASE_START:
        this->phase = GIBBLES_DEAD_PHASE_FALL_DOWN;
        this->state_timer = 0.0f;
        apply_actor_gravity(this, NULL, 0.0f);
        play_sound_effect(this->resolve_sound_id(0x3A333), &position, 0, 0);
        return;
    case GIBBLES_DEAD_PHASE_FALL_DOWN:
        advance_animation();
        if (this->motion_flags & MOTION_HELD) {
            this->phase = GIBBLES_DEAD_PHASE_SINK;
            point.x = 0.0f;
            point.y = 0.0f;
            point.z = -10.0f;
            rotate_xz_pair_by_angle(&point.x, &point.z, this->rotation.y);
            vec3_add_to(&point, &position);
            spawn_dead_spot_kind2_scale25(&point, 10);
            spawn_effect_at_ground(&point, 70);
        }
    case 2:
        return;
    case GIBBLES_DEAD_PHASE_SINK:
        this->position.y -= 0.1f;
        this->state_timer += 0.1f;
        if (this->state_timer > 25.0f) {
            this->phase = GIBBLES_DEAD_PHASE_DESTROY;
            return;
        }
        break;
    case GIBBLES_DEAD_PHASE_DESTROY:
        queue_destruction();
        break;
    }
}

void TObjEneGibbles::update_move_state() {
    if (this->armor_max == this->armor) {
        this->armor_state = 0x101;
        return;
    }
    if ((0.5f * (f32)this->armor_max) < (f32)this->armor) {
        this->armor_state = 0x102;
        return;
    }
    if (this->armor > 0) {
        this->armor_state = 0x103;
        return;
    }
    this->armor_state = 0;
}

void TObjEneGibbles::sync_state() {
    switch (this->armor_state) {
    case 0x0:
        break;
    default:
        update_move_state();
    case 0x107:
    case 0x10E:
        if (this->status_flags & 4) {
            if (this->reported_armor_state != this->armor_state) {
                this->reported_armor_state = this->armor_state;
            }
        }
        break;
    }
}

void TObjEneGibbles::attack_stub() {}

u32 TObjEneGibbles::resolve_sound_id(u32 sound_id) {
    s32 area;
    u32 id;
    area = get_current_floor_area();
    if (sound_id == 0x3A83D) {
        id = 0x4003A321;
        if (area != AREA_TOWER) {
            id = sound_id;
        }
    } else if (sound_id == 0x3A83E) {
        id = 0x4003A322;
        if (area != AREA_TOWER) {
            id = sound_id;
        }
    } else if (sound_id == 0x3A83F) {
        id = 0x4003A323;
        if (area != AREA_TOWER) {
            id = sound_id;
        }
    } else {
        id = this->remap_sound_for_area(sound_id);
    }
    return id;
}

void TObjEneGibbles::render_and_get_joint_pos(Vec *out, s32 node) {
    set_motion_packed_rotation();
    push_matrix_from(identity_matrix);
    post_translate_matrix(&position.x);
    rotate_matrix_y(NULL, rotation.y);
    scale_matrix_vec3(NULL, (u8 *)&scale);
    set_motion_packed_rotation();
    calc_joint_matrices(frame);
    clear_motion_packed_rotation();
    pop_matrix();
    push_matrix_from(anim_model_matrix_array[node]);
    Vec origin = gibbles_joint_zero_vec;
    matrix_mult_vec(NULL, &origin, out);
    pop_matrix();
    clear_motion_packed_rotation();
}

void TObjEneGibbles::update_position() {
    VecCopy(&this->body_center, &this->position);
    this->body_center.y += 15.0f;
    switch (this->mode) {
    case GIBBLES_MODE_DROP_IN:
    case GIBBLES_MODE_JUMP_ATTACK:
    case GIBBLES_MODE_LEAP_AWAY:
        this->body_center.y += this->jump_height;
        break;
    }
}

void TObjEneGibbles::update_shadow_height() {
    this->bodies->offset.y = this->body_center.y - this->position.y;
}

void TObjEneGibbles::run_task_stub() {}

void TObjEneGibbles::play_ground_contact_sound() {
    if (is_passing_frame(7.0f) || is_passing_frame(20.0f)) {
        if (spawn_ground_impact_effects(&position, 3.0f) != 0) {
            ::play_ground_contact_sound(&position);
            return;
        }
        play_sound_effect(resolve_sound_id(0x3A82B), &position, 0, 0);
    }
}

void TObjEneGibbles::play_distance_sound() {
    if (is_passing_frame(8.0f)) {
        if (spawn_ground_impact_effects(&position, 3.0f) != 0) {
            ::play_ground_contact_sound(&position);
            return;
        }
        play_sound_effect(resolve_sound_id(0x3A83D), &position, 0, 0);
        return;
    }
    if (is_passing_frame(23.0f)) {
        if (spawn_ground_impact_effects(&position, 3.0f) != 0) {
            ::play_ground_contact_sound(&position);
            return;
        }
        play_sound_effect(resolve_sound_id(0x3A83E), &position, 0, 0);
        return;
    }
    if (is_passing_frame(40.0f)) {
        if (spawn_ground_impact_effects(&position, 3.0f) != 0) {
            ::play_ground_contact_sound(&position);
            return;
        }
        play_sound_effect(resolve_sound_id(0x3A83F), &position, 0, 0);
    }
}

s32 TObjEneGibbles::spawn_ground_contact_effect() {
    Vec point;
    VecCopy(&point, &position);
    point.y += 15.0f;
    CsnHit *hit = csnVectorUnder(&point, ground_candidates.groups, 0x15);
    if (hit != NULL) {
        if (hit->hit_mask & 4) {
            spawn_ground_impact_effects(&position, 3.0f);
            return 0;
        }
        spawn_particle_effect(&position, 526);
        return 1;
    }
    return 2;
}

s32 TObjEneGibbles::spawn_ground_impact_effects(const Vec *pos, f32 scale) {
    Vec point;
    if (scale <= 0.0f) {
        return 0;
    }
    VecCopy(&point, pos);
    point.y += 15.0f;
    CsnHit *hit = csnVectorUnder(&point, ground_candidates.groups, 5);
    if (hit != NULL && (hit->hit_mask & 4) != 0) {
        TParticleCtrl *spray = (TParticleCtrl *)spawn_particle_effect(&hit->contact[2].point, 73);
        if (spray != NULL) {
            attach_particle_model(spray, TParticleCtrl::get_particle_model(2), TParticleCtrl::get_instance(), 0, 1,
                                  1.0f);
            spray->set_scale(scale, 1.0f);
        }
        TParticleCtrl *ripple = (TParticleCtrl *)spawn_particle_effect(&hit->contact[2].point, 164);
        if (ripple != NULL) {
            ripple->set_scale(scale, 1.5f);
        }
        return 1;
    }
    return 0;
}

void TObjEneGibbles::shake_camera_in_room() {
    s16 t;
    s16 u;
    TObjPlayer *r;
    if ((get_main_phase() == MAIN_PHASE_ONLINE || !is_split_screen()) &&
        (r = get_player_by_client_id(local_client_id)) != 0) {
        t = (s32)((TObjBase *)r)->get_room();
        u = (s32)get_room();
        if (u == t) {
            start_camera_shake(30, 0.1f);
        }
    }
}

void TObjEneGibbles::set_min_clamped_entry_value(s32 action, f32 speed) {
    if (speed < 0.1f) {
        speed = 0.1f;
    }
    gibbles_action_table[action].speed = speed;
}
