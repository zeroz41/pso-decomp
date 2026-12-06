#include "pso/system/memory.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "pso/animation/SampledMotionPoints.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/npc/NpcAnimationBinding.h"
#include "pso/enemy/saver/SaverLifecycle.h"
#include "pso/effect/enemy/TEneParticleCtrl.h"
#include "pso/system/task/TObject.h"
#include "pso/player/PlayerAttackParams.h"
#include "pso/camera/TCameraCtrl.h"
#include <ginja/ChunkModelNodeCallback.h>
#include <ginja/ChunkModelDraw.h>
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "types.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/technique/TTecCtrl.h"
#include "pso/effect/enemy/TeneFakeTecThunderEff.h"
#include "pso/system/AreaSound.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjChara.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/enemy/saver/TObjEneSaver.h"
#include <ginja/MatrixReflect.h>
#include "pso/system/SoundEffect.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixVector.h>
#include "pso/render/render_util.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"

#include "pso/system/vector.h"
#include "pso/enemy/dimedian/TObjEneDimedian.h"

#include "pso/render/MaterialShadeFade.h"

#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/darkfalz/TBoss4DarkFalz.h"
#include "pso/boss/derolle/TObjBoss2Tunnel_Snapshot.h"
#include "pso/enemy/lappy/TObjEneLappy.h"
#include "pso/enemy/panarms/TObjEnePanarms.h"
#include "pso/enemy/berura/TObjEneRe7Berura.h"

#include "pso/network/TLobby.h"
#include "pso/effect/TAttackTrace.h"
#include <ginja/TextureState.h>
#include "pso/object/TObjControl.h"
#include "pso/render/GinjaUvScroll.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/system/task/TMainTask.h"
#include "pso/player/PlayerSlots.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/player/PlayerCommands.h"
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include <ginja/DebugFont.h>
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/render/model_render_state.h"
#include "pso/object/base/TObjBase.h"
#include "pso/technique/TechniqueRingwaveList.h"
#include <ginja/GinjaMaterialState.h>
#include "pso/object/TDeadSpot.h"
#include "pso/enemy/BattleParamTables.h"
#include "AngleUnits.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "pso/enemy/EnemyRtIndex.h"
#include "pso/object/base/ActorStatusFlags.h"

void calc_velocity_toward_destination(TObjChara *chara, Vec from, Vec to, f32 speed);
extern "C" {
s32 select_enemy_destination(TObjChara *chara, Vec dest, s32 flags);
f32 enemy_move_toward(TObjEnemy *enemy, s32 turn_speed, Vec dest, s32 flags, f32 *params, f32 speed);
s32 copy_position_if_valid(TObjChara *chara, Vec pos);

extern const char *bm_ene_df1_saver_model_names[2];
extern const char *bm_ene_df1_saver_motion_names[12];
}
SaverNodePoint saver_particle_node_position;
extern "C" {
player_stats *saver_boss_stat_handle;
AttackParams **player_object_ptr_array;
ActorParamBlock *saver_object_stat_handle;
f32 *saver_ai_params; // [0] attack motion speed, [1] attack recovery frames, [2] walk speed, [3] walk motion speed
BmlResource *saver_bml_resource;
s16 *saver_scroll_polygons; // polygon list whose uvs run_task scrolls once a frame
s32 saver_scroll_tick;
s32 saver_render_node_index;
s32 saver_render_rotation_x;
SampledMotionPoints *saver_attack_trail_points;
SampledMotionPoints *saver_jump_trail_points;
SampledMotionPoints *saver_nail_trail_points;

__declspec(section ".data") const char *bm_ene_df1_saver_model_names[2] = {
    "df1_s_kil_body.nj",
    NULL,
};
const char *bm_ene_df1_saver_motion_names[12] = {
    "aseri_df1_s_kil_body.njm", "atack_df1_s_kil_body.njm",  "damage_df1_s_kil_body.njm",  "deadb_df1_s_kil_body.njm",
    "dead_df1_s_kil_body.njm",  "defdam_df1_s_kil_body.njm", "defence_df1_s_kil_body.njm", "jump_df1_s_kil_body.njm",
    "nail_df1_s_kil_body.njm",  "wait_df1_s_kil_body.njm",   "walk_df1_s_kil_body.njm",    NULL,
};
BmlResourceDescriptor bm_ene_df1_saver_resource_descriptor = {
    "bm_ene_df1_saver.bml", bm_ene_df1_saver_model_names, bm_ene_df1_saver_motion_names, 1, 11,
};
TObjMotionAction saver_action_table[11] = {
    { MOTION_MODE_LOOP, 0, 9, 1.0f, 0x1 },  { MOTION_MODE_LOOP, 0, 10, 1.0f, 0x1 },
    { MOTION_MODE_CHAIN, 0, 1, 1.0f, 0x4 }, { MOTION_MODE_CHAIN, 0, 8, 1.0f, 0x4 },
    { MOTION_MODE_CHAIN, 0, 7, 0.7f, 0x4 }, { MOTION_MODE_LOOP, 0, 6, 0.8f, 0x20 },
    { MOTION_MODE_CHAIN, 7, 5, 1.0f, 0x8 }, { MOTION_MODE_CHAIN, 0, 0, 0.8f, 0x20 },
    { MOTION_MODE_CHAIN, 0, 2, 1.0f, 0x8 }, { MOTION_MODE_ONCE, 0, 4, 1.0f, 0x10 },
    { MOTION_MODE_ONCE, 0, 3, 1.0f, 0x10 },
};

const char *saver_class_name = "TObjEneSaver";
const NpcAnimationBinding saver_init_binding_desc = { NULL, saver_action_table, 0, 1, 11 };
const Vec saver_joint_zero_vec = { 0.0f, 0.0f, 0.0f };
const Vec saver_target_zero_vec = { 0.0f, 0.0f, 0.0f };
const Vec saver_target_pair_zero_vec = { 0.0f, 0.0f, 0.0f };
EnemyMoveParams saver_move_params = {
    250.0f,
    1.25f,
    0x400,
    { 0, 0x64, 0, 0 },
};
// clang-format off
CollisionBody saver_collision_body_part_table[1] = {
    { { 0.0f, 12.5f, 0.0f }, 6.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on
}

void TObjEneSaver::select_model_record(s32 i) {
    model = saver_bml_resource->models[i].model;
    texlist = saver_bml_resource->models[i].texlist;
}

Vec *TObjEneSaver::get_center() {
    return &body_center;
}

TObjEneSaver::TObjEneSaver(TObject *parent, EnemyPlacement *set_data) : TObjEnemy(parent) {
    s16 guard;
    m_name = saver_class_name;
    apply_set_data(set_data);
    init_position_vectors();
    scale.z = 1.0f;
    scale.y = 1.0f;
    scale.x = 1.0f;
    guard = (s16)(100.0f + parameters[0]);
    guard_hp = guard;
    guard_hp_max = guard;
    if (parameters[1] < 0.0f) {
        parameters[1] = 0.0f;
    } else if (8.0f < parameters[1]) {
        parameters[1] = 8.0f;
    }
    parameter_mask = 0;
    parameter_mask |= 1 << (s32)parameters[1];
    mode = SAVER_MODE_HIDDEN;
    phase = 0;
    variant = 0;
    set_param(RT_INDEX_DELSABER);
    subtype = 0;
    select_model_record(variant);
    action_table = saver_action_table;
    set_action_table(action_table);
    motion_list = saver_bml_resource->motions;
    requested_action = 0;
    set_animation(requested_action);
    set_requested_action(requested_action);
    init_collision_body_parts(this, saver_collision_body_part_table, 1);
    attack_index = SAVER_ATTACK_INDEX_SLASH;
    step_counter = 0;
    bind_enemy_combat_stats(saver_boss_stat_handle, player_object_ptr_array[attack_index], saver_object_stat_handle);
    movementParameters = &saver_move_params;
    referenceHp = hp;
    update_prev_position();
    copy_position();
    initialize_enemy_photon_effect(this);
    state_flags = 1;
    last_attacker = NULL;
    VecCopy(&particle_position, &body_center);
    facing_angle = 0;
    add_target_attributes(TARGET_ATTRIBUTE_DARK);
    actorFlags |= ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE;
    particle_type = 0x101;
    particle_type_b = 0x101;
    particle_ctrl = new TEneParticleCtrl(this, particle_type);
    attack_traces[0] = TAttackTraceStrip::create(0xA0303030, 0xFFFF0088);
    attack_traces[1] = TAttackTraceStrip::create(0xA0303030, 0xFFFF0088);
    attack_traces[2] = TAttackTraceStrip::create(0xA0303030, 0xFF303030);
    clear_lobby_object_state();
}

TObjEneSaver::~TObjEneSaver() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(attack_traces); i++) {
        if (attack_traces[i] != NULL) {
            attack_traces[i]->queue_destruction();
            attack_traces[i] = NULL;
        }
    }
    free_collision_body_parts(this);
}

void initialize_saver_resources(void) {
    Vec pos;
    Vec dir;
    BmlResource *r;
    r = new BmlResource(1, &bm_ene_df1_saver_resource_descriptor, 0, 0, NULL);
    saver_bml_resource = r;
    NJS_OBJECT *scroll_node = r->models[0].model->child->sibling;
    saver_scroll_polygons = scroll_node->chunk_model->polygon_list;
    saver_scroll_tick = 0;
    saver_render_node_index = 0;
    saver_render_rotation_x = 0;
    saver_particle_node_position.pos.z = 0.0f;
    saver_particle_node_position.pos.y = 0.0f;
    saver_particle_node_position.pos.x = 0.0f;
    saver_attack_trail_points = new SampledMotionPoints(2, 15.0f, 60.0f, 1.0f);
    saver_jump_trail_points = new SampledMotionPoints(2, 11.0f, 27.0f, 1.0f);
    saver_nail_trail_points = new SampledMotionPoints(2, 0.0f, 7.0f, 1.0f);
    saver_attack_trail_points->sample_two_nodes(
        saver_bml_resource->models[0].model,
        (NJS_MOTION *)(saver_bml_resource->motions[saver_action_table[2].motion].motion), 32, 33);
    saver_jump_trail_points->sample_two_nodes(
        saver_bml_resource->models[0].model,
        (NJS_MOTION *)(saver_bml_resource->motions[saver_action_table[4].motion].motion), 32, 33);
    pos.x = pos.y = pos.z = 0.0f;
    dir.x = -10.0f;
    dir.y = dir.z = 0.0f;
    saver_nail_trail_points->sample_node_offsets(
        saver_bml_resource->models[0].model,
        (NJS_MOTION *)(saver_bml_resource->motions[saver_action_table[3].motion].motion), 25, &pos, &dir);
    player_object_ptr_array = new AttackParams *[3];
    saver_boss_stat_handle = register_boss(82);
    player_object_ptr_array[0] = dispatch_shared_handler_b(87);
    player_object_ptr_array[2] = dispatch_shared_handler_b(88);
    player_object_ptr_array[1] = dispatch_shared_handler_b(89);
    saver_object_stat_handle = register_object(81);
    saver_ai_params = (f32 *)dispatch_shared_handler_a(81);
    NpcAnimationBinding init = saver_init_binding_desc;
    init.motions = saver_bml_resource->motions;
    TObjNpcEnemy::register_animated_chunk((s16)0x1A, saver_bml_resource->models[0].model,
                                          saver_bml_resource->models[0].texlist, &init,
                                          saver_collision_body_part_table[0].radius, 0.0f);
}

void TObjEneSaver::free_resources() {
    if (player_object_ptr_array != NULL) {
        delete[] player_object_ptr_array;
        player_object_ptr_array = NULL;
    }
    if (saver_attack_trail_points != NULL) {
        delete saver_attack_trail_points;
        saver_attack_trail_points = NULL;
    }
    if (saver_jump_trail_points != NULL) {
        delete saver_jump_trail_points;
        saver_jump_trail_points = NULL;
    }
    if (saver_nail_trail_points != NULL) {
        delete saver_nail_trail_points;
        saver_nail_trail_points = NULL;
    }
    if (saver_bml_resource != NULL) {
        delete saver_bml_resource;
        saver_bml_resource = NULL;
    }
}

void *create_ene_saver(EnemyPlacement *set_data) {
    TObjControl *control = new TObjControl(tl_04);
    return new TObjEneSaver(control, set_data);
}

void TObjEneSaver::run_task() {
    if (saver_scroll_tick != actor_frame_tick) {
        saver_scroll_tick = actor_frame_tick;
        scroll_chunk_plist_uvs(saver_scroll_polygons, 14, 0, 0);
    }
    if (check_demo_mode() == 1) {
        run_demo_task();
        return;
    }
    {
        switch (mode) {
        case SAVER_MODE_HIDDEN:
            init_render_flags();
            break;
        case SAVER_MODE_WAIT_FOR_TARGET:
            advance_motion_state();
            break;
        case SAVER_MODE_APPEAR:
            state_appear();
            break;
        case SAVER_MODE_MOVE_TOWARD_TARGET:
            update_move_toward_target();
            break;
        case SAVER_MODE_ATTACK:
            state_attack();
            break;
        case SAVER_MODE_NAIL:
            state_nail();
            break;
        case SAVER_MODE_JUMP_ATTACK:
            state_jump_attack();
            break;
        case SAVER_MODE_DEFENCE:
            state_defence();
            break;
        case SAVER_MODE_KNOCKBACK:
            update_knockback_state();
            break;
        case SAVER_MODE_ENTRY_MOTION:
            update_entry_motion();
            break;
        case SAVER_MODE_COLLAPSE:
            update_collapse_and_destroy();
            break;
        case SAVER_MODE_DISAPPEAR:
            state_disappear();
            break;
        }
    }
    if (target != NULL && (target->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN))) {
        step_counter = 0;
        actorFlags &= ~0x200000;
        state_flags &= 0xFFFF0000;
        state_flags |= 0x40;
        target = NULL;
    }
    update_prev_position();
    copy_position();
    update_particle_effect();
    frame_timer += 1.0f;
}

void TObjEneSaver::render() {
    s32 v;
    v = classify_actor_view_detail(300.0f, 600.0f, 30.0f);
    if (v != 0) {
        select_actor_lighting(this);
        set_texture_list(texlist);
        push_matrix_from(NULL);
        translate_matrix_vec3(0, (u8 *)&position);
        rotate_matrix_y(0, rotation.y);
        saver_render_node_index = 0;
        saver_render_rotation_x = facing_angle;
        set_chunk_model_node_callback(step_cutscene_frame);
        toggle_particle_effect();
        switch (mode) {
        case SAVER_MODE_DISAPPEAR:
            if (phase == SAVER_DISAPPEAR_PHASE_FADE_OUT) {
                scale_matrix_vec3(0, (u8 *)&scale);
            }
        case SAVER_MODE_WAIT_FOR_TARGET:
        case SAVER_MODE_APPEAR:
            if (body_fade.has_visible_opacity()) {
                saved_model_render_flags = model_render_flags;
                saved_chunk_polygon_flags_and_mask = chunk_polygon_flags_and_mask;
                saved_chunk_polygon_flags_or_mask = chunk_polygon_flags_or_mask;
                body_fade.set_flags_and_apply_damage_color();
                v = 1;
                model_render_flags |= 1;
                if (defer_render() != 0) {
                    v = 0;
                }
                if (v != 0) {
                    draw();
                }
                model_render_flags &= ~1;
                body_fade.clear_flag_and_notify();
                chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
                chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
                model_render_flags = saved_model_render_flags;
            }
            break;
        case SAVER_MODE_HIDDEN:
            break;
        default:
            if (v == 1) {
                draw();
            } else {
                draw_motion_model();
            }
            break;
        }
        end_effect_render();
        set_chunk_model_node_callback(NULL);
        VecCopy(&particle_position, &saver_particle_node_position.pos);
        pop_matrix();
        restore_scene_lighting();
        if (!(state_flags & 1)) {
            draw_ground_shadow(0, 0);
        }
    } else {
        push_matrix_from(identity_matrix);
        post_translate_matrix(&position.x);
        rotate_matrix_y(0, rotation.y);
        set_motion_packed_rotation();
        calc_joint_matrices(frame);
        clear_motion_packed_rotation();
        pop_matrix();
        push_matrix_from(anim_model_matrix_array[26]);
        {
            Vec t = saver_joint_zero_vec;
            matrix_mult_vec(NULL, &t, &particle_position);
        }
        pop_matrix();
    }
}

void step_cutscene_frame(NJS_OBJECT *) {
    if (saver_render_node_index == 21) {
        rotate_matrix_x(NULL, saver_render_rotation_x);
    }
    if (saver_render_node_index == 26) {
        saver_particle_node_position.pos.x = 0.0f;
        saver_particle_node_position.pos.y = 0.0f;
        saver_particle_node_position.pos.z = 0.0f;
        transform_vec_by_camera(&ninja_camera, &saver_particle_node_position.pos, &saver_particle_node_position.pos);
    }
    saver_render_node_index += 1;
}

void TObjEneSaver::step_angle_clamped(s32 angle) {
    s32 target_rot;

    target_rot = angle;
    if (target_rot < -ANGLE_DEGREES(50)) {
        target_rot = -ANGLE_DEGREES(50);
    } else if (target_rot > ANGLE_DEGREES(50)) {
        target_rot = ANGLE_DEGREES(50);
    }
    facing_angle = lerp_angle_half(facing_angle, target_rot);
}

void TObjEneSaver::turn_toward_target() {
    Vec d;
    VecCopy(&d, &target->body_center);
    subtract_vector(&d, &body_center);
    step_angle_clamped(angle_diff_s16(rotation.y, (s32)(RADIANS_TO_ANGLE * atan2_float(d.x, d.z))));
}

void TObjEneSaver::refresh_target() {
    if (state_flags & 0x40) {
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
        Vec v = saver_target_zero_vec;
        best = movementParameters->search_range * movementParameters->search_range;
        for (; i < registered_player_count + registered_enemy_count; i++) {
            p = TObjPlayer::get_player_data(i);
            if (p != NULL && p != (TObjChara *)this) {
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
        Vec v = saver_target_pair_zero_vec;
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
            if ((p->appearance.classFlags & parameter_mask) && d < best &&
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

s32 TObjEneSaver::update_action_hold_status() {
    if (TObjChara::update_action_hold_status() != 0) {
        switch (mode) {
        case SAVER_MODE_HIDDEN:
        case SAVER_MODE_WAIT_FOR_TARGET:
        case SAVER_MODE_APPEAR:
        case SAVER_MODE_DISAPPEAR:
            if (body_fade.advance_toward_max() == 1) {
                state_flags &= ~0x43;
                state_flags |= 4;
                mode = SAVER_MODE_MOVE_TOWARD_TARGET;
                phase = SAVER_MOVE_TOWARD_TARGET_PHASE_PICK_DESTINATION;
                requested_action = 1;
                clear_actor_flags(0x06240000);
            }
            break;
        }
        return 1;
    }
    return 0;
}

s32 TObjEneSaver::update_movement_status() {
    if (TObjChara::update_movement_status() != 0) {
        switch (mode) {
        case SAVER_MODE_HIDDEN:
        case SAVER_MODE_WAIT_FOR_TARGET:
        case SAVER_MODE_APPEAR:
        case SAVER_MODE_DISAPPEAR:
            if (body_fade.advance_toward_max() == 1) {
                state_flags &= ~0x43;
                state_flags |= 4;
                mode = SAVER_MODE_MOVE_TOWARD_TARGET;
                phase = SAVER_MOVE_TOWARD_TARGET_PHASE_PICK_DESTINATION;
                requested_action = 1;
                clear_actor_flags(0x06240000);
            }
            break;
        }
        return 1;
    }
    return 0;
}

void TObjEneSaver::run_idle_action() {
    switch (mode) {
    case SAVER_MODE_HIDDEN:
        if (body_fade.has_visible_opacity()) {
            mode = SAVER_MODE_DISAPPEAR;
            phase = SAVER_DISAPPEAR_PHASE_WAIT;
            requested_action = 0;
            clear_actor_flags(0x200000);
            set_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE);
            state_flags &= 0xFFFF0000;
            state_flags |= 0x40;
            bodies->flags &= ~COLLISION_BODY_ENABLED;
        }
        return;
    case SAVER_MODE_DISAPPEAR:
        if (!(state_flags & 0x40)) {
            mode = SAVER_MODE_HIDDEN;
            return;
        }
        break;
    default:
        mode = SAVER_MODE_DISAPPEAR;
        phase = SAVER_DISAPPEAR_PHASE_WAIT;
        requested_action = 0;
        clear_actor_flags(0x200000);
        set_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE);
        state_flags &= 0xFFFF0000;
        state_flags |= 0x40;
        break;
    }
}

void TObjEneSaver::init_render_flags() {
    set_position_from(&home_position);
    refresh_collision_body_centers();
    actorFlags &= ~0x200000;
    actorFlags |= ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE;
    bodies->flags &= ~COLLISION_BODY_ENABLED;
}

void TObjEneSaver::state_disappear() {
    actorFlags &= ~0x200000;
    actorFlags |= ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE;
    state_flags &= ~7;
    bodies->flags &= ~COLLISION_BODY_ENABLED;
    advance_animation();
    switch (phase) {
    case SAVER_DISAPPEAR_PHASE_WAIT:
    default:
        if (30.0f < (f32)step_counter++) {
            phase = SAVER_DISAPPEAR_PHASE_FADE_OUT;
            scale.z = 1.0f;
            scale.y = 1.0f;
            scale.x = 1.0f;
            step_counter = 0;
            body_fade.start_fade_out();
            apply_actor_gravity(this, NULL, 0.0f);
            play_area_variant_sound(&position);
        }
        break;
    case SAVER_DISAPPEAR_PHASE_FADE_OUT:
        scale.x -= 0.1f;
        if (scale.x < 1e-5f) {
            scale.x = 0.0f;
        }
        scale.y += 0.1f;
        scale.z = scale.x;
        if (body_fade.decay_value_toward_floor() == 1) {
            phase = SAVER_DISAPPEAR_PHASE_DONE;
        }
        break;
    case SAVER_DISAPPEAR_PHASE_DONE:
        set_position_from(&home_position);
        update_prev_position();
        scale.z = 1.0f;
        scale.y = 1.0f;
        scale.x = 1.0f;
        state_flags &= 0xFFFF0000;
        state_flags |= 1;
        break;
    }
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
}

void TObjEneSaver::run_move_action() {
    switch (mode) {
    default:
        if (state_flags & 4) {
            mode = SAVER_MODE_MOVE_TOWARD_TARGET;
            phase = SAVER_MOVE_TOWARD_TARGET_PHASE_PICK_DESTINATION;
            requested_action = 1;
            actorFlags &= ~(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE);
        } else if (state_flags & 1) {
            mode = SAVER_MODE_WAIT_FOR_TARGET;
            phase = SAVER_ADVANCE_MOTION_STATE_PHASE_START;
            actorFlags |= ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE;
        }
        bodies->flags |= COLLISION_BODY_ENABLED;
        return;
    case SAVER_MODE_WAIT_FOR_TARGET:
        if (state_flags & 2) {
            mode = SAVER_MODE_APPEAR;
            phase = SAVER_APPEAR_PHASE_START;
            actorFlags |= ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE;
        }
        return;
    case SAVER_MODE_APPEAR:
        if (state_flags & 4) {
            mode = SAVER_MODE_MOVE_TOWARD_TARGET;
            phase = SAVER_MOVE_TOWARD_TARGET_PHASE_PICK_DESTINATION;
            requested_action = 1;
            actorFlags &= ~(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE);
            return;
        }
        break;
    case SAVER_MODE_MOVE_TOWARD_TARGET:
        if (state_flags & 3) {
            mode = SAVER_MODE_WAIT_FOR_TARGET;
            phase = SAVER_ADVANCE_MOTION_STATE_PHASE_START;
            actorFlags |= ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE;
            state_flags &= 0xFFFF0000;
            state_flags |= 1;
            bodies->flags |= COLLISION_BODY_ENABLED;
            return;
        }
        break;
    }
}

void TObjEneSaver::advance_motion_state() {
    actorFlags &= ~0x200000;
    actorFlags |= ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE;
    bodies->flags &= ~COLLISION_BODY_ENABLED;
    switch (phase) {
    case SAVER_ADVANCE_MOTION_STATE_PHASE_START:
        phase = SAVER_ADVANCE_MOTION_STATE_PHASE_WAIT_FOR_TARGET;
        apply_actor_gravity(this, NULL, 0.0f);
        return;
    case SAVER_ADVANCE_MOTION_STATE_PHASE_WAIT_FOR_TARGET:
        if (horizontal_distance_squared(&target->body_center, &body_center) < 40000.0f) {
            phase = SAVER_ADVANCE_MOTION_STATE_PHASE_DONE;
        }
        return;
    case SAVER_ADVANCE_MOTION_STATE_PHASE_DONE:
        state_flags &= 0xFFFF0000;
        state_flags |= 2;
        break;
    }
}

void TObjEneSaver::state_appear() {
    actorFlags &= ~0x200000;
    actorFlags |= ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE;
    bodies->flags &= ~COLLISION_BODY_ENABLED;
    advance_animation();
    switch (phase) {
    case SAVER_APPEAR_PHASE_START:
        phase = SAVER_APPEAR_PHASE_FADE_IN;
        play_area_se_with_particle(&position);
        body_fade.start_fade_in();
        apply_actor_gravity(this, NULL, 0.0f);
        play_area_variant_sound(&position);
        break;
    case SAVER_APPEAR_PHASE_FADE_IN:
        if (body_fade.advance_toward_max() == 1) {
            phase = SAVER_APPEAR_PHASE_DONE;
        }
        break;
    case SAVER_APPEAR_PHASE_DONE:
        state_flags &= 0xFFFF0000;
        state_flags |= 4;
        break;
    }
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
}

void TObjEneSaver::update_move_toward_target() {
    f32 reach;
    f32 dist;
    TObjChara *t;
    bodies->flags |= COLLISION_BODY_ENABLED;
    actorFlags &= 0xF9DBFFFF;
    t = target;
    if (t != NULL) {
        switch (phase) {
        case SAVER_MOVE_TOWARD_TARGET_PHASE_PICK_DESTINATION: {
            if (select_enemy_destination(this, t->body_center, 1) != 0) {
                set_override_speed(saver_ai_params[3]);
                phase = SAVER_MOVE_TOWARD_TARGET_PHASE_APPROACH;
                copy_position_if_valid(this, body_center);
                apply_actor_gravity(this, NULL, 0.0f);
            }
            break;
        }
        case SAVER_MOVE_TOWARD_TARGET_PHASE_APPROACH: {
            enemy_move_toward(this, movementParameters->turn_speed, t->body_center, 0, saver_ai_params,
                              saver_ai_params[2]);
            dist = horizontal_distance_squared(&move_destination, &position);
            if (dist < 22500.0f) {
                state_flags &= ~0x10;
            } else {
                state_flags |= 0x10;
            }
            reach = movementParameters->move_speed + bodies->radius;
            if (dist < (reach * reach)) {
                phase = SAVER_MOVE_TOWARD_TARGET_PHASE_ARRIVE;
            }
            break;
        }
        case SAVER_MOVE_TOWARD_TARGET_PHASE_ARRIVE:
            state_flags &= ~0x10;
            phase = SAVER_MOVE_TOWARD_TARGET_PHASE_PICK_DESTINATION;
            break;
        }
        advance_animation();
        turn_toward_target();
        check_object_collisions();
        check_enemy_body_collisions(this);
        minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
        submit_cursor_candidate(this, -1);
    }
}

s32 TObjEneSaver::is_target_in_attack_range() {
    Vec v;
    f32 radius;
    f32 r;
    f32 dist;
    s32 ang;
    s32 flags;
    TObjChara *tgt;
    CollisionBody *body;
    if (mode >= SAVER_MODE_MOVE_TOWARD_TARGET) {
        tgt = target;
        if (tgt != NULL && attack_params != NULL && !(tgt->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN))) {
            dist = calc_xz_distance_sq(this, tgt, &v);
            ang = angle_difference_abs(rotation.y, (s32)(RADIANS_TO_ANGLE * atan2_float(v.x, v.z)));
            body = target->bodies;
            if (body != NULL) {
                radius = body->radius;
            } else {
                radius = 10.0f;
            }
            flags = state_flags;
            if (flags & 8) {
                attack_index = SAVER_ATTACK_INDEX_NAIL;
                if (dist <= (radius + player_object_ptr_array[attack_index]->get_attack_range()) *
                                (radius + player_object_ptr_array[attack_index]->get_attack_range()) &&
                    ang <= player_object_ptr_array[attack_index]->get_attack_angle()) {
                    return 1;
                }
            } else if (flags & 0x10) {
                attack_index = SAVER_ATTACK_INDEX_JUMP_ATTACK;
                r = 150.0f + radius;
                if (dist <= r * r && ang <= ANGLE_DEGREES(15)) {
                    return 1;
                }
            } else {
                attack_index = SAVER_ATTACK_INDEX_SLASH;
                if (dist <= (radius + player_object_ptr_array[attack_index]->get_attack_range()) *
                                (radius + player_object_ptr_array[attack_index]->get_attack_range()) &&
                    ang <= player_object_ptr_array[attack_index]->get_attack_angle()) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

void TObjEneSaver::run_attack_action() {
    Vec v;
    switch (attack_index) {
    case SAVER_ATTACK_INDEX_SLASH:
    default: {
        VecCopy(&v, &target->body_center);
        subtract_vector(&v, &body_center);
        f32 a = atan2_float(v.x, v.z);
        mode = SAVER_MODE_ATTACK;
        if ((s32)(RADIANS_TO_ANGLE * a) < 16) {
            phase = SAVER_ATTACK_PHASE_WIND_UP;
            requested_action = 2;
            set_override_speed(*saver_ai_params);
        } else {
            phase = SAVER_ATTACK_PHASE_TURN;
            requested_action = 1;
        }
        break;
    }
    case SAVER_ATTACK_INDEX_NAIL:
        mode = SAVER_MODE_NAIL;
        phase = SAVER_NAIL_PHASE_START;
        requested_action = 3;
        break;
    case SAVER_ATTACK_INDEX_JUMP_ATTACK:
        mode = SAVER_MODE_JUMP_ATTACK;
        phase = SAVER_JUMP_ATTACK_PHASE_START;
        requested_action = 4;
        break;
    }
    bind_enemy_combat_stats(NULL, player_object_ptr_array[attack_index], NULL);
    bodies->flags |= COLLISION_BODY_ENABLED;
    actorFlags &= ~(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE);
    actorFlags |= 0x200000;
}

// Hits every player (and, when 0x10 is set in actorFlags, every enemy) the blades reach.
void TObjEneSaver::damage_targets_in_reach() {
    s32 n;
    s32 limit;
    s32 i;
    TObjChara *p;
    if (test_actor_flags(ACTOR_STATUS_CONFUSE)) {
        limit = FIRST_OBJECT_ID;
        n = registered_player_count + registered_enemy_count;
    } else {
        n = registered_player_count;
        limit = FIRST_ENEMY_ID;
    }
    for (i = 0; i < n; i++) {
        p = TObjPlayer::get_player_data(i);
        if (TObjCollidable::is_valid_and_active(p) && p != this && p->get_entity_id() < limit &&
            !(p->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN)) && p->select_melee_contact_body(this, 1.0f) != 0) {
            f32 damage = p->receive_physical_attack(this, 1.0f);
            p->apply_knockback_from_attacker(this, damage);
        }
    }
}

// The walk-in slash combo (actions 1/2, motion 1 "atack").
void TObjEneSaver::state_attack() {
    bodies->flags |= COLLISION_BODY_ENABLED;
    actorFlags &= ~(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE);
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
    switch (phase) {
    case SAVER_ATTACK_PHASE_TURN:
        if (target == NULL) {
            phase = SAVER_ATTACK_PHASE_TURN;
            actorFlags &= ~0x200000;
            resetTimer = 0;
        } else {
            Vec d;
            s32 a;
            VecCopy(&d, &target->body_center);
            subtract_vector(&d, &body_center);
            a = turn_toward_direction(movementParameters->turn_speed, &d);
            if (!(actorFlags & ACTOR_FLAG_ON_GROUND)) {
                apply_actor_gravity(this, NULL, 0.0f);
            }
            if (a < 16) {
                phase = SAVER_ATTACK_PHASE_WIND_UP;
                requested_action = 2;
                set_override_speed(saver_ai_params[0]);
                if (check_path_obstructed(this, &target->body_center) == 1) {
                    velocity.x = velocity.y = velocity.z = 0.0f;
                } else {
                    calc_velocity_toward_destination(this, body_center, target->body_center,
                                                     movementParameters->move_speed);
                }
            }
        }
        break;
    case SAVER_ATTACK_PHASE_WIND_UP:
        requested_action = 2;
        if (is_passing_frame(12.0f)) {
            phase = SAVER_ATTACK_PHASE_SLASH_1;
            play_sound_effect(remap_sound_for_area(0x4003A801), &position, 0, 0);
        }
        break;
    case SAVER_ATTACK_PHASE_SLASH_1:
        requested_action = 2;
        if (is_passing_frame(16.0f)) {
            damage_targets_in_reach();
        }
        if (15.0f <= frame && frame <= 20.0f) {
            apply_lookup_entry_effect();
        }
        if (is_passing_frame(21.0f)) {
            phase = SAVER_ATTACK_PHASE_ADVANCE_2;
        }
        break;
    case SAVER_ATTACK_PHASE_ADVANCE_2:
        requested_action = 2;
        move_with_wall_slide(this);
        if (is_passing_frame(32.0f)) {
            phase = SAVER_ATTACK_PHASE_SLASH_2;
            play_sound_effect(remap_sound_for_area(0x4003A801), &position, 0, 0);
        }
        break;
    case SAVER_ATTACK_PHASE_SLASH_2:
        requested_action = 2;
        if (is_passing_frame(37.0f)) {
            damage_targets_in_reach();
        }
        if (32.0f <= frame && frame <= 40.0f) {
            apply_lookup_entry_effect();
        }
        if (is_passing_frame(42.0f)) {
            phase = SAVER_ATTACK_PHASE_ADVANCE_3;
        }
        break;
    case SAVER_ATTACK_PHASE_ADVANCE_3:
        requested_action = 2;
        move_with_wall_slide(this);
        if (is_passing_frame(52.0f)) {
            phase = SAVER_ATTACK_PHASE_SLASH_3;
            play_sound_effect(remap_sound_for_area(0x4003A801), &position, 0, 0);
        }
        break;
    case SAVER_ATTACK_PHASE_SLASH_3:
        requested_action = 2;
        if (is_passing_frame(54.0f)) {
            damage_targets_in_reach();
        }
        if (52.0f <= frame && frame <= 60.0f) {
            apply_lookup_entry_effect();
        }
        if (action_flags != 4) {
            phase = SAVER_ATTACK_PHASE_REST;
            resetTimer = saver_ai_params[1];
        }
        break;
    case SAVER_ATTACK_PHASE_REST:
        if (--resetTimer < 0) {
            phase = SAVER_ATTACK_PHASE_TURN;
            actorFlags &= ~0x200000;
            resetTimer = 0;
        }
        break;
    }
    advance_animation();
    step_angle_clamped(0);
    check_object_collisions();
    check_enemy_body_collisions(this);
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
    submit_cursor_candidate(this, -1);
}

// The "nail" attack (action 3, motion 8); the damage it deals refills guard_hp.
void TObjEneSaver::state_nail() {
    Vec trail[2];
    u16 id;

    id = targetId;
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
    bodies->flags |= COLLISION_BODY_ENABLED;
    actorFlags &= ~(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE);
    advance_animation();
    step_angle_clamped(0);
    switch (phase) {
    case SAVER_NAIL_PHASE_START:
        phase = SAVER_NAIL_PHASE_STRIKE;
        apply_actor_gravity(this, NULL, 0.0f);
        play_sound_effect(remap_sound_for_area(0x4003AD02), &position, 0, 0);
        break;
    case SAVER_NAIL_PHASE_STRIKE:
        if (!(actorFlags & ACTOR_FLAG_ON_GROUND)) {
            apply_actor_gravity(this, NULL, 0.0f);
        }
        if (is_passing_frame(7.0f)) {
            if (target != NULL && target->select_melee_contact_body(this, 1.0f) != 0) {
                f32 damage = target->receive_physical_attack(this, 1.0f);
                target->apply_knockback_from_attacker(this, damage);
                guard_hp = guard_hp + damage;
                particle_type = 0x10E;
                if (guard_hp_max < guard_hp) {
                    guard_hp = guard_hp_max;
                }
                play_sound_effect(remap_sound_for_area(0x4003B241), &body_center, 0, 0);
            }
        }
        if (0.0f <= frame && frame <= 7.0f) {
            Vec *entry = saver_nail_trail_points->lookup(frame);
            if (entry != NULL) {
                push_matrix();
                set_matrix_identity(0);
                post_translate_matrix(&position.x);
                rotate_matrix_y(0, rotation.y);
                matrix_mult_vec_array(NULL, entry, trail, 2);
                pop_matrix();
                if (attack_traces[2] != NULL) {
                    attack_traces[2]->add_segment(&trail[0], &trail[1]);
                }
            }
        }

        if (action_flags != 4) {
            phase = SAVER_NAIL_PHASE_DONE;
            step_counter++;
        }
        break;
    case SAVER_NAIL_PHASE_DONE:
        calc_move_state();
        if (step_counter >= 2) {
            step_counter = 0;
            state_flags &= ~8;
        }
        actorFlags &= ~0x200000;
        break;
    }
    check_object_collisions();
    check_enemy_body_collisions(this);
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
    submit_cursor_candidate(this, -1);
}

void TObjEneSaver::state_jump_attack() {
    Vec edge[2];
    Vec d;
    TObjPlayer *p;
    Vec *e;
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
    actorFlags |= ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE;
    bodies->flags &= ~COLLISION_BODY_ENABLED;
    advance_animation();
    step_angle_clamped(0);
    switch (phase) {
    case SAVER_JUMP_ATTACK_PHASE_START:
        if (!(actorFlags & ACTOR_FLAG_ON_GROUND)) {
            apply_actor_gravity(this, NULL, 0.0f);
        }
        if (is_passing_frame(11.0f)) {
            TObjChara *t = target;
            if (t == NULL) {
                goto fail;
            }
            if (select_enemy_destination(this, t->body_center, 1) == 0) {
                goto fail;
            }
            phase = SAVER_JUMP_ATTACK_PHASE_LEAP;
            copy_position_if_valid(this, body_center);
            VecCopy(&d, &move_destination);
            subtract_vector(&d, &body_center);
            {
                f32 dist = newton_sqrtf(d.x * d.x + d.z * d.z);
                dist -= 15.0f;
                calc_velocity_toward_destination(this, move_origin, move_destination, 0.058333334f * dist);
            }
            play_sound_effect(remap_sound_for_area(0x4003AD03), &position, 0, 0);
            goto done;
        fail:
            phase = SAVER_JUMP_ATTACK_PHASE_LAND;
        done:
            spawn_particle_effect(&position, 243);
        }
        break;
    case SAVER_JUMP_ATTACK_PHASE_LEAP:
        move_with_wall_slide(this);
        if (11.0f <= frame && frame <= 27.0f) {
            if ((e = saver_jump_trail_points->lookup(frame)) != NULL) {
                push_matrix();
                set_matrix_identity(0);
                post_translate_matrix(&position.x);
                rotate_matrix_y(0, rotation.y);
                matrix_mult_vec_array(NULL, e, edge, 2);
                pop_matrix();
                if (attack_traces[1] != NULL) {
                    attack_traces[1]->add_segment(&edge[0], &edge[1]);
                }
            }
        }
        if (is_passing_frame(23.0f)) {
            check_object_collisions();
            check_enemy_body_collisions(this);
            phase = SAVER_JUMP_ATTACK_PHASE_LAND;
            damage_targets_in_reach();
            spawn_particle_effect(&position, 243);
            play_sound_effect(remap_sound_for_area(0x4003AD04), &position, 0, 0);
            state_flags &= ~0x10;
        }
        break;
    case SAVER_JUMP_ATTACK_PHASE_LAND:
        if (!(actorFlags & ACTOR_FLAG_ON_GROUND)) {
            apply_actor_gravity(this, NULL, 0.0f);
        }
        if (action_flags != 4) {
            enemy_set_heading_velocity(0.0f, this, rotation.y);
            actorFlags &= ~0x06200000;
            bodies->flags |= COLLISION_BODY_ENABLED;
        }
        break;
    }
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
}

int TObjEneSaver::test_flag_256() {
    Vec v;
    TObjPlayer *p;
    s32 i;
    if (state_flags & 0x20) {
        return 1;
    }
    if ((state_flags & 4) && guard_hp > 0) {
        for (i = 0; i < registered_player_count; i++) {
            p = TObjPlayer::get_player_data(i);
            if (p == NULL || (p->actorFlags & ACTOR_FLAG_DEAD)) {
                continue;
            }
            if (!(TObjPlayer::calc_distance_to_client(this, i, &v) < 900.0f)) {
                continue;
            }
            if (angle_difference_abs(rotation.y, (s32)(RADIANS_TO_ANGLE * atan2_float(v.x, v.z))) >=
                ANGLE_DEGREES(60)) {
                continue;
            }
            if (!p->test_action_mask(PLAYER_ACTION_MASK_ATTACK)) {
                continue;
            }
            VecCopy(&v, &body_center);
            subtract_vector(&v, &p->body_center);
            if (angle_difference_abs(p->rotation.y, (s32)(RADIANS_TO_ANGLE * atan2_float(v.x, v.z))) <
                ANGLE_DEGREES(60)) {
                last_attacker = p;
                state_flags |= 0x20;
                return 1;
            }
        }
    }
    return 0;
}

void TObjEneSaver::run_miss_reaction() {
    if (mode != SAVER_MODE_DEFENCE) {
        mode = SAVER_MODE_DEFENCE;
        phase = SAVER_DEFENCE_PHASE_START;
        requested_action = 5;
    }
    bodies->flags |= COLLISION_BODY_ENABLED;
    actorFlags &= ~0x06640000;
}

// Guard (action 5, motion 6 "defence").
void TObjEneSaver::state_defence() {
    advance_animation();
    step_angle_clamped(0);
    if (!(actorFlags & ACTOR_FLAG_ON_GROUND)) {
        apply_actor_gravity(this, NULL, 0.0f);
    }
    switch (phase) {
    case SAVER_DEFENCE_PHASE_START:
        phase = SAVER_DEFENCE_PHASE_GUARD;
        apply_actor_gravity(this, NULL, 0.0f);
        if (last_attacker != NULL) {
            s32 bonus;
            s32 atp;
            atp = last_attacker->get_actor_attack_params_atp_min();
            bonus = last_attacker->get_atp();
            guard_hp = __fnmsubs(0.2f, bonus + atp + last_attacker->get_atp_range() - dfp, guard_hp);
            if (guard_hp <= 0) {
                guard_hp = 0;
                state_flags |= 8;
            }
        }
        actorFlags |= ACTOR_FLAG_INVULNERABLE;
        play_sound_effect(remap_sound_for_area(0x4003AD05), &position, 0, 0);
        break;
    case SAVER_DEFENCE_PHASE_GUARD:
        if (is_passing_frame(5.0f)) {
            particle_type = 0x107;
        }
        if (is_passing_frame(28.0f)) {
            actorFlags &= ~(ACTOR_FLAG_ATTACK_MISSED | ACTOR_FLAG_INVULNERABLE);
            state_flags &= ~0x20;
            if (test_flag_256() != 0) {
                phase = SAVER_DEFENCE_PHASE_START;
                frame = 0.0f;
            } else {
                phase = SAVER_DEFENCE_PHASE_DONE;
            }
            calc_move_state();
        }
        break;
    case SAVER_DEFENCE_PHASE_DONE:
    default:
        actorFlags &= ~(ACTOR_FLAG_ATTACK_MISSED | ACTOR_FLAG_INVULNERABLE);
        state_flags &= ~0x20;
        break;
    }
    check_object_collisions();
    check_enemy_body_collisions(this);
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
    actorFlags &= ~0x200000;
}

void TObjEneSaver::run_hit_reaction() {
    Vec v;
    TObjChara *attacker;
    s32 d;
    if (mode >= SAVER_MODE_COLLAPSE || mode < SAVER_MODE_KNOCKBACK) {
        attacker = (TObjChara *)get_player_by_client_id(attacker_id);
        if (attacker != NULL) {
            VecCopy(&v, &attacker->body_center);
            subtract_vector(&v, &body_center);
            d = angle_difference_abs(rotation.y, (s32)(RADIANS_TO_ANGLE * atan2_float(v.x, v.z)));
        } else {
            d = 0;
        }
        if (d < ANGLE_DEGREES(60)) {
            mode = SAVER_MODE_KNOCKBACK;
            requested_action = 6;
        } else {
            mode = SAVER_MODE_ENTRY_MOTION;
            requested_action = 8;
        }
        phase = 0;
    }
    bodies->flags |= COLLISION_BODY_ENABLED;
    actorFlags &= ~0x06240000;
}

void TObjEneSaver::update_knockback_state() {
    advance_animation();
    step_angle_clamped(0);
    switch (phase) {
    case SAVER_KNOCKBACK_PHASE_START:
        phase = SAVER_KNOCKBACK_PHASE_SLIDE;
        apply_actor_gravity(this, NULL, 0.0f);
        break;
    case SAVER_KNOCKBACK_PHASE_SLIDE:
        move_with_wall_slide(this);
        velocity.x *= 0.5f;
        velocity.z *= 0.5f;
        if (action_flags != 8) {
            requested_action = 7;
            phase = SAVER_KNOCKBACK_PHASE_RECOVER;
        }
        break;
    case SAVER_KNOCKBACK_PHASE_RECOVER:
        if (!(actorFlags & ACTOR_FLAG_ON_GROUND)) {
            apply_actor_gravity(this, NULL, 0.0f);
        }
        if (action_flags != 0x20) {
            if (guard_hp <= 0) {
                state_flags |= 8;
            }
            actorFlags &= ~(ACTOR_FLAG_HIT | ACTOR_FLAG_HEAVY_DAMAGE);
            referenceHp = hp;
        }
        break;
    }
    check_object_collisions();
    check_enemy_body_collisions(this);
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
    submit_cursor_candidate(this, -1);
    actorFlags &= ~0x200000;
}

void TObjEneSaver::update_entry_motion() {
    advance_animation();
    step_angle_clamped(0);
    switch (phase) {
    case SAVER_ENTRY_MOTION_PHASE_START:
        phase = SAVER_ENTRY_MOTION_PHASE_MOTION;
        apply_actor_gravity(this, NULL, 0.0f);
        break;
    case SAVER_ENTRY_MOTION_PHASE_MOTION:
        velocity.z = 0.0f;
        velocity.x = 0.0f;
        apply_actor_gravity(this, NULL, 0.0f);
        if (action_flags != 8) {
            phase = SAVER_ENTRY_MOTION_PHASE_RECOVER;
        }
        break;
    case SAVER_ENTRY_MOTION_PHASE_RECOVER:
        if (!(actorFlags & ACTOR_FLAG_ON_GROUND)) {
            apply_actor_gravity(this, NULL, 0.0f);
        }
        actorFlags &= ~(ACTOR_FLAG_HIT | ACTOR_FLAG_HEAVY_DAMAGE);
        bodies->flags &= ~COLLISION_BODY_HIT;
        referenceHp = hp;
        break;
    }
    check_object_collisions();
    check_enemy_body_collisions(this);
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
    submit_cursor_candidate(this, -1);
    actorFlags &= ~0x200000;
}

void TObjEneSaver::run_death_reaction() {
    if (mode != SAVER_MODE_COLLAPSE) {
        mode = SAVER_MODE_COLLAPSE;
        phase = SAVER_COLLAPSE_PHASE_START;
        if (random_ratio() < 0.5f) {
            requested_action = 9;
        } else {
            requested_action = 10;
        }
        bodies->flags &= ~COLLISION_BODY_ENABLED;
        refresh_lobby_state();
        send_entity_set_flags();
    }
}

void TObjEneSaver::update_collapse_and_destroy() {
    advance_animation();
    switch (phase) {
    case SAVER_COLLAPSE_PHASE_START:
        phase = SAVER_COLLAPSE_PHASE_FADE_OUT;
        create_particle_emitter_pair(&position);
        body_fade.start_fade_out();
        apply_actor_gravity(this, NULL, 0.0f);
        play_sound_effect(remap_sound_for_area(0x4003B207), &position, 0, 0);
        return;
    case SAVER_COLLAPSE_PHASE_FADE_OUT:
        step_angle_clamped(0);
        move_with_wall_slide(this);
        velocity.x *= 0.5f;
        velocity.z *= 0.5f;
        if (body_fade.decay_value_toward_floor() == 1) {
            spawn_dead_spot_kind0_scale7_5(&position, 0);
            phase = SAVER_COLLAPSE_PHASE_DESTROY;
        }
        return;
    case SAVER_COLLAPSE_PHASE_DESTROY:
        queue_destruction();
        break;
    }
}

void TObjEneSaver::calc_move_state() {
    if (guard_hp_max == guard_hp) {
        particle_type = 0x101;
        return;
    }
    if (0.5f * guard_hp_max < guard_hp) {
        particle_type = 0x102;
        return;
    }
    if (guard_hp > 0) {
        particle_type = 0x103;
        return;
    }
    particle_type = 0;
}

void TObjEneSaver::update_particle_effect() {
    switch (particle_type) {
    case 0x0:
        if (particle_ctrl != NULL) {
            particle_ctrl->free_particle_ctrl();
        }
        break;
    default:
        calc_move_state();
    case 0x107:
    case 0x10E:
        if (!(state_flags & 4)) {
            if (particle_ctrl != NULL) {
                particle_ctrl->free_particle_ctrl();
            }
        } else if ((s32)particle_type_b != (s32)particle_type) {
            if (particle_ctrl != NULL) {
                particle_ctrl->set_param(particle_type);
            }
            particle_type_b = particle_type;
        }
        break;
    }
    if (particle_ctrl != NULL) {
        set_object_position(particle_ctrl, &particle_position);
    }
}

void TObjEneSaver::apply_lookup_entry_effect() {
    Vec edge[2];
    Vec *entry;

    entry = saver_attack_trail_points->lookup((f32)this->frame);
    if (entry != 0) {
        push_matrix();
        set_matrix_identity(0);
        post_translate_matrix(&position.x);
        rotate_matrix_y(0, this->rotation.y);
        matrix_mult_vec_array(NULL, entry, edge, 2);
        pop_matrix();
        if (attack_traces[0] != NULL) {
            attack_traces[0]->add_segment(&edge[0], &edge[1]);
        }
    }
}

void TObjEneSaver::run_demo_task() {}

void init_fake_tec_texlist() {
    fake_tec_texlist.textures = technique_ringwave_texnames;
    fake_tec_texlist.nbTexture = 16;
    fake_tec_texture = fake_tec_texlist.textures->texture->surface->id;
}

void reset_effect_count() {
    fake_tec_texture = 0;
}
