#include "pso/system/memory.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "pso/boss/galgryphon/TBoss5Gryphon.h"
#include "pso/map/CsnGroundQuery.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/npc/NpcAnimationBinding.h"
#include "pso/animation/SampledMotionPoints.h"
#include "pso/enemy/dolmolm/TObjEneDolmOlm.h"
#include "pso/render/reflection.h"
#include <ginja/ChunkModelNodeCallback.h>
#include <ginja/ChunkModelDraw.h>
#include <ginja/DebugFont.h>
#include "IntLimits.h"
#include "pso/object/base/EntityId.h"
#include "pso/enemy/EnemyRtIndex.h"

#include "types.h"
#include "pso/system/AreaSound.h"
#include "pso/enemy/beast/TObjEneBeastBase.h"
#include "pso/object/base/TObjChara.h"
#include "pso/player/TObjPlayer.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/object/base/TObjMotion.h"

#include <ginja/MatrixReflect.h>
#include <ginja/ProjectedStripDraw.h>
#include <ginja/MatrixStack.h>

#include "pso/system/vector.h"
#include "pso/enemy/recon/TObjEneRecon.h"
#include "pso/system/task/TObject.h"
#include "pso/effect/particle/TParticleCtrl.h"

#include "pso/enemy/TObjEnemyColorFade.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"

#include <stddef.h>
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/enemy/beast/TObjEneBeast.h"
#include "pso/enemy/lappy/TObjEneLappy.h"
#include "pso/enemy/sinowzoa/TObjEneMe3SinowZoa.h"
#include "pso/enemy/panarms/TObjEnePanarms.h"
#include "pso/enemy/berura/TObjEneRe7Berura.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/network/TLobby.h"
#include <ginja/TextureState.h>
#include "pso/effect/TAttackTrace.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/SoundEffect.h"
#include "pso/effect/GroundContactSound.h"
#include "pso/object/TObjControl.h"
#include <ginja/MatrixTransforms.h>
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/boss/volopt/EnemyEffectHelpers.h"

#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include <ginja/MatrixVector.h>
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/enemy/EnemyMovement.h"
#include "pso/player/PlayerCommands.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/player/PlayerSlots.h"
#include "pso/render/render_util.h"
#include "pso/render/model_render_state.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/player/TPlyDispData.h"
#include "pso/object/base/TObjBase.h"
#include "pso/object/TDeadSpot.h"
#include "pso/ui/frontend/TAdMultiChgGameModeGC.h"
#include "pso/enemy/BattleParamTables.h"
#include "AngleUnits.h"

extern const f64 dolmolm_radians_to_angle[];

__declspec(section ".rodata") extern const char dolmolm_model_name_abgc01_wola_body_nj[20] ATTRIBUTE_ALIGN(4) =
    "abgc01_wola_body.nj";
__declspec(section ".rodata") extern const char dolmolm_model_name_abgc01l_wola_body_nj[21] ATTRIBUTE_ALIGN(4) =
    "abgc01l_wola_body.nj";
__declspec(section ".rodata") extern const char dolmolm_motion_name_atack_l_abgc01_wola_body_njm[29]
    ATTRIBUTE_ALIGN(4) = "atack_l_abgc01_wola_body.njm";
__declspec(section ".rodata") extern const char dolmolm_motion_name_atack_r_abgc01_wola_body_njm[29]
    ATTRIBUTE_ALIGN(4) = "atack_r_abgc01_wola_body.njm";
__declspec(section ".rodata") extern const char dolmolm_motion_name_damage_abgc01_wola_body_njm[28] ATTRIBUTE_ALIGN(4) =
    "damage_abgc01_wola_body.njm";
__declspec(section ".rodata") extern const char dolmolm_motion_name_dead_abgc01_wola_body_njm[26] ATTRIBUTE_ALIGN(4) =
    "dead_abgc01_wola_body.njm";
__declspec(section ".rodata") extern const char dolmolm_motion_name_odori_abgc01_wola_body_njm[27] ATTRIBUTE_ALIGN(4) =
    "odori_abgc01_wola_body.njm";
__declspec(section ".rodata") extern const char dolmolm_motion_name_wait_abgc01_wola_body_njm[26] ATTRIBUTE_ALIGN(4) =
    "wait_abgc01_wola_body.njm";
__declspec(section ".rodata") extern const char dolmolm_motion_name_wait2_abgc01_wola_body_njm[27] ATTRIBUTE_ALIGN(4) =
    "wait2_abgc01_wola_body.njm";
__declspec(section ".rodata") extern const char dolmolm_motion_name_wake_abgc01_wola_body_njm[26] ATTRIBUTE_ALIGN(4) =
    "wake_abgc01_wola_body.njm";
__declspec(section ".rodata") extern const char dolmolm_motion_name_walk_abgc01_wola_body_njm[26] ATTRIBUTE_ALIGN(4) =
    "walk_abgc01_wola_body.njm";
__declspec(section ".rodata") extern const char bm_ene_abgc01_wola_body_bml_filename[28] ATTRIBUTE_ALIGN(4) =
    "bm_ene_abgc01_wola_body.bml";
__declspec(section ".rodata") extern const char dolmolm_model_name_lo_abgc01_wola_body_nj[23] ATTRIBUTE_ALIGN(4) =
    "lo_abgc01_wola_body.nj";
__declspec(section ".rodata") extern const char dolmolm_model_name_lo_abgc01l_wola_body_nj[24] ATTRIBUTE_ALIGN(4) =
    "lo_abgc01l_wola_body.nj";
__declspec(section ".rodata") extern const char bm_ene_abgc01_wola_body_low_bml_filename[32] ATTRIBUTE_ALIGN(4) =
    "bm_ene_abgc01_wola_body_low.bml";
__declspec(section ".rodata") extern const char dolm_olm_class_name_string[15] ATTRIBUTE_ALIGN(4) = "TObjEneDolmOlm";

const char *dolmolm_model_names[3] = {
    dolmolm_model_name_abgc01_wola_body_nj,
    dolmolm_model_name_abgc01l_wola_body_nj,
    NULL,
};
const char *dolmolm_motion_names[10] = {
    dolmolm_motion_name_atack_l_abgc01_wola_body_njm, dolmolm_motion_name_atack_r_abgc01_wola_body_njm,
    dolmolm_motion_name_damage_abgc01_wola_body_njm,  dolmolm_motion_name_dead_abgc01_wola_body_njm,
    dolmolm_motion_name_odori_abgc01_wola_body_njm,   dolmolm_motion_name_wait_abgc01_wola_body_njm,
    dolmolm_motion_name_wait2_abgc01_wola_body_njm,   dolmolm_motion_name_wake_abgc01_wola_body_njm,
    dolmolm_motion_name_walk_abgc01_wola_body_njm,    NULL,
};
BmlResourceDescriptor dolmolm_resource_descriptor = { bm_ene_abgc01_wola_body_bml_filename, dolmolm_model_names,
                                                      dolmolm_motion_names, 2, 9 };
const char *dolmolm_low_model_names[3] = {
    dolmolm_model_name_lo_abgc01_wola_body_nj,
    dolmolm_model_name_lo_abgc01l_wola_body_nj,
    NULL,
};
const char *dolmolm_low_motion_names[10] = {
    dolmolm_motion_name_atack_l_abgc01_wola_body_njm, dolmolm_motion_name_atack_r_abgc01_wola_body_njm,
    dolmolm_motion_name_damage_abgc01_wola_body_njm,  dolmolm_motion_name_dead_abgc01_wola_body_njm,
    dolmolm_motion_name_odori_abgc01_wola_body_njm,   dolmolm_motion_name_wait_abgc01_wola_body_njm,
    dolmolm_motion_name_wait2_abgc01_wola_body_njm,   dolmolm_motion_name_wake_abgc01_wola_body_njm,
    dolmolm_motion_name_walk_abgc01_wola_body_njm,    NULL,
};
BmlResourceDescriptor dolmolm_low_resource_descriptor = { bm_ene_abgc01_wola_body_low_bml_filename,
                                                          dolmolm_low_model_names, dolmolm_low_motion_names, 2, 9 };
TObjMotionAction dolm_olm_param_table[13] = {
    { MOTION_MODE_LOOP, 0, 5, 0.8f, 0x1 },   { MOTION_MODE_LOOP, 0, 6, 0.6f, 0x20 },
    { MOTION_MODE_LOOP, 2, 8, 0.8f, 0x1 },   { MOTION_MODE_CHAIN, 0, 0, 0.8f, 0x4 },
    { MOTION_MODE_CHAIN, 0, 1, 0.8f, 0x4 },  { MOTION_MODE_LOOP, 0, 8, 0.8f, 0x1 },
    { MOTION_MODE_CHAIN, 0, 2, 0.8f, 0x8 },  { MOTION_MODE_CHAIN, 0, 7, 0.8f, 0x20 },
    { MOTION_MODE_ONCE, 0, 3, 0.7f, 0x10 },  { MOTION_MODE_ONCE, 0, 3, 0.7f, 0x10 },
    { MOTION_MODE_CHAIN, 0, 5, 0.8f, 0x20 }, { MOTION_MODE_LOOP, 0, 5, 0.8f, 0x20 },
    { MOTION_MODE_CHAIN, 0, 4, 0.8f, 0x4 },
};
EnemyMoveParams dolmolm_movement_params[2] = {
    { 225.0f, 0.75f, 0x400, { 0, 0x1E0000, 1, 0 } },
    { 300.0f, 1.0f, 0x400, { 0, 0x1E0000, 1, 0 } },
};
// clang-format off
CollisionBody dolmolm_collision_bodies[2] = {
    { { 0.0f, 12.5f, 0.0f }, 8.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 12.5f, 0.0f }, 8.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on

void TObjEneDolmOlm::load_params_from_table(s32 i) {
    model = dolm_olm_resource_bundle->models[i].model;
    texlist = dolm_olm_resource_bundle->models[i].texlist;
}

TObjEneDolmOlm::TObjEneDolmOlm(TObject *parent, EnemyPlacement *set_data) : TObjEneBeastBase(parent) {
    u32 col;
    m_name = obj_ene_dolm_olm_class_name;
    apply_set_data(set_data);
    init_position_vectors();
    apply_variant();
    action_table = dolm_olm_param_table;
    set_action_table(action_table);
    motion_list = dolm_olm_resource_bundle->motions;
    requested_action = 0;
    set_animation(requested_action);
    set_requested_action(requested_action);
    init_collision_body_parts(this, &dolmolm_collision_bodies[variant], 1);
    bind_enemy_combat_stats(dolm_olm_combat_stat_id_pair[variant], dolm_olm_shared_handler_ids[variant],
                            dolm_olm_registered_object_ids[variant]);
    movementParameters = &dolmolm_movement_params[variant];
    referenceHp = hp;
    advance_position();
    copy_position();
    initialize_enemy_photon_effect(this);
    // Random start phase in 0..65535, written as a random angle.
    move_timer = (s32)(DEGREES_TO_ANGLE * (360.0f * random_ratio()));
    resetTimer = 15;
    timer = resetTimer;
    phase = DOLM_OLM_APPEAR_PHASE_START;
    retreat_timer = 0;
    pad_376 = 0;
    floor_flags = 0;
    VecCopy(&floor_point, &position);
    in_group = 0;
    child_count = 0;
    add_target_attributes(TARGET_ATTRIBUTE_A_BEAST);
    actorFlags |= ACTOR_FLAG_UNTARGETABLE;
    switch (variant) {
    default:
        col = 0xFFDE20BD;
        break;
    case 1:
        col = 0xFFCDDE62;
        break;
    }
    fade.reset_obstruction_fade();
    appearing = 1;
    attack_traces[0] = TAttackTraceStrip::create(0xA0303030, col);
    attack_traces[1] = TAttackTraceStrip::create(0xA0303030, col);
    far_move_speed = dolm_olm_behavior_params_by_variant[variant]->params[0];
    far_anim_speed = dolm_olm_behavior_params_by_variant[variant]->params[1];
    near_move_speed = dolm_olm_behavior_params_by_variant[variant]->params[2];
    near_anim_speed = dolm_olm_behavior_params_by_variant[variant]->params[3];
    requested_action = 1;
    retreat_distance = 0.0f;
    enable_motion_blend();
    clear_lobby_object_state();
}

TObjEneDolmOlm::~TObjEneDolmOlm() {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (attack_traces[i] != NULL) {
            attack_traces[i]->queue_destruction();
            attack_traces[i] = NULL;
        }
    }
    unlink_enemy_group_relations();
    free_collision_body_parts(this);
}

void TObjEneDolmOlm::load_shared_resources() {
    BmlResource *p;
    s32 i;
    if (is_split_screen()) {
        p = new BmlResource(1, &dolmolm_low_resource_descriptor, 0, 0, NULL);
        dolm_olm_resource_bundle = p;
    } else {
        p = new BmlResource(1, &dolmolm_resource_descriptor, 0, 0, NULL);
        dolm_olm_resource_bundle = p;
    }
    dolm_olm_left_attack_samples = new SampledMotionPoints(2, 0.0f, 20.0f, 0.8f);
    dolm_olm_right_attack_samples = new SampledMotionPoints(2, 0.0f, 20.0f, 0.8f);
    set_motion_packed_rotation();
    dolm_olm_left_attack_samples->sample_two_nodes(
        dolm_olm_resource_bundle->models->model,
        (NJS_MOTION *)dolm_olm_resource_bundle->motions[dolm_olm_param_table[3].motion].motion, 28, 29);
    dolm_olm_right_attack_samples->sample_two_nodes(
        dolm_olm_resource_bundle->models->model,
        (NJS_MOTION *)dolm_olm_resource_bundle->motions[dolm_olm_param_table[4].motion].motion, 20, 21);
    clear_motion_packed_rotation();
    dolm_olm_combat_stat_id_pair = new player_stats *[2];
    dolm_olm_shared_handler_ids = new AttackParams *[2];
    dolm_olm_registered_object_ids = new ActorParamBlock *[2];
    dolm_olm_behavior_params_by_variant = new DolmOlmBehaviorParams *[2];
    dolm_olm_combat_stat_id_pair[0] = register_boss(79);
    dolm_olm_combat_stat_id_pair[1] = register_boss(80);
    dolm_olm_shared_handler_ids[0] = dispatch_shared_handler_b(84);
    dolm_olm_shared_handler_ids[1] = dispatch_shared_handler_b(85);
    dolm_olm_registered_object_ids[0] = register_object(78);
    dolm_olm_registered_object_ids[1] = register_object(79);
    dolm_olm_behavior_params_by_variant[0] = (DolmOlmBehaviorParams *)dispatch_shared_handler_a(78);
    dolm_olm_behavior_params_by_variant[1] = (DolmOlmBehaviorParams *)dispatch_shared_handler_a(79);
    dolm_olm_effect_render_state = 0;
    {
        s16 ids[2] = { 69, 79 };
        NpcAnimationBinding d = { dolm_olm_resource_bundle->motions, dolm_olm_param_table, 0, 2, 12 };
        for (i = 0; i < 2; i++) {
            BmlModelEntry *e = &dolm_olm_resource_bundle->models[i];
            TObjNpcEnemy::register_animated_chunk(ids[i], e->model, e->texlist, &d, dolmolm_collision_bodies[i].radius,
                                                  0.0f);
        }
    }
}

void TObjEneDolmOlm::free_shared_resources() {
    if (dolm_olm_combat_stat_id_pair != NULL) {
        delete[] dolm_olm_combat_stat_id_pair;
        dolm_olm_combat_stat_id_pair = NULL;
    }
    if (dolm_olm_shared_handler_ids != NULL) {
        delete[] dolm_olm_shared_handler_ids;
        dolm_olm_shared_handler_ids = NULL;
    }
    if (dolm_olm_registered_object_ids != NULL) {
        delete[] dolm_olm_registered_object_ids;
        dolm_olm_registered_object_ids = NULL;
    }
    if (dolm_olm_behavior_params_by_variant != NULL) {
        delete[] dolm_olm_behavior_params_by_variant;
        dolm_olm_behavior_params_by_variant = NULL;
    }
    if (dolm_olm_right_attack_samples != NULL) {
        delete dolm_olm_right_attack_samples;
        dolm_olm_right_attack_samples = NULL;
    }
    if (dolm_olm_left_attack_samples != NULL) {
        delete dolm_olm_left_attack_samples;
        dolm_olm_left_attack_samples = NULL;
    }
    if (dolm_olm_resource_bundle != NULL) {
        delete dolm_olm_resource_bundle;
        dolm_olm_resource_bundle = NULL;
    }
}

void *TObjEneDolmOlm::create(EnemyPlacement *set_data) {
    TObjControl *control = new TObjControl((TObject *)tl_04);
    return new TObjEneDolmOlm(control, set_data);
}

void TObjEneDolmOlm::run_task() {
    if (check_demo_mode() == 1) {
        run_demo_task();
        return;
    }
    switch (mode) {
    case BEAST_MODE_APPEAR:
        beast_update_appear();
        break;
    case BEAST_MODE_IDLE:
        beast_idle_update();
        break;
    case BEAST_MODE_TURN_TOWARD_TARGET:
        update_turn_toward_target();
        break;
    case BEAST_MODE_APPROACH:
        beast_update_approach();
        init_body_sub();
        break;
    case BEAST_MODE_GROUP_CHASE:
        beast_update_group_chase();
        init_body_sub();
        break;
    case BEAST_MODE_ATTACK:
        beast_update_attack();
        break;
    case BEAST_MODE_EMPTY_UNUSED:
        vfunc_89();
        break;
    case BEAST_MODE_HURT:
        beast_update_hurt();
        break;
    case BEAST_MODE_DEAD:
        beast_update_dead();
        break;
    case BEAST_MODE_RETIRE_CORPSE:
        beast_retire_corpse();
        break;
    case DOLM_OLM_MODE_RETREAT:
        update_retreat();
        init_body_sub();
        break;
    case DOLM_OLM_MODE_SPECIAL_ATTACK:
        update_special_attack();
        init_body_sub();
        break;
    }
    advance_position();
    copy_position();
    submit_cursor_candidate(this, -1);
    if (floor_flags & 0x4000) {
        request_reflection_render();
    }
    frame_timer += 1.0f;
}

void TObjEneDolmOlm::render() {
    s32 vis;
    s16 saved;
    if (actorFlags & ACTOR_FLAG_HIDDEN) {
        return;
    }
    if (is_split_screen()) {
        TCameraCtrl::get_camera_mode();
    }
    vis = classify_actor_view_detail(200.0f, 400.0f, 30.0f);
    if (vis != 0 && render_model_if_visible() == 0) {
        select_actor_lighting(this);
        model_render_flags |= 1;
        set_texture_list(texlist);
        push_matrix();
        translate_matrix(0, 0.0f, corpse_offset_y, 0.0f);
        post_translate_matrix(&position.x);
        rotate_matrix_y(0, rotation.y);
        if (check_demo_mode() == 1) {
            draw_chunk_object(model);
        } else {
            switch (mode) {
            case BEAST_MODE_APPEAR:
            case BEAST_MODE_IDLE:
            case BEAST_MODE_DEAD:
            case BEAST_MODE_RETIRE_CORPSE: {
                s16 t;
                s16 *chunk = model->child->sibling->chunk_model->polygon_list;
                t = chunk[3];
                saved = t;
                chunk[3] = (u8)t;
                break;
            }
            }
            toggle_particle_effect();
            dolm_olm_effect_render_state = 0;
            set_chunk_model_node_callback(TObjEneDolmOlm::toggle_effect_render);
            if (appearing == 1) {
                if (fade.has_visible_opacity()) {
                    saved_model_render_flags = model_render_flags;
                    saved_chunk_polygon_flags_and_mask = chunk_polygon_flags_and_mask;
                    saved_chunk_polygon_flags_or_mask = chunk_polygon_flags_or_mask;
                    fade.set_flags_and_apply_damage_color();
                    if (defer_render() == 0) {
                        model_render_flags |= 1;
                        draw();
                        model_render_flags &= ~1;
                    }
                    fade.clear_flag_and_notify();
                    chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
                    chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
                    model_render_flags = saved_model_render_flags;
                }
            } else if (vis == 1) {
                draw();
            } else {
                draw_motion_model();
            }
            set_chunk_model_node_callback(NULL);
            end_effect_render();
            switch (mode) {
            case BEAST_MODE_APPEAR:
            case BEAST_MODE_IDLE:
            case BEAST_MODE_DEAD:
            case BEAST_MODE_RETIRE_CORPSE:
                model->child->sibling->chunk_model->polygon_list[3] = saved;
                break;
            }
        }
        pop_matrix();
        model_render_flags &= ~1;
        restore_scene_lighting();
        switch (mode) {
        case BEAST_MODE_APPEAR:
        case BEAST_MODE_IDLE:
        case BEAST_MODE_DEAD:
        case BEAST_MODE_RETIRE_CORPSE:
            break;
        default:
            if (!(floor_flags & 0x4000)) {
                Vec v;
                v.x = 1.5f;
                v.y = 1.0f;
                v.z = 2.0f;
                draw_ground_shadow(&v, 0);
            }
            break;
        }
    }
}

s32 TObjEneDolmOlm::render_model_if_visible() {
    if ((s32)main_task.get_task_flags() & 0x20) {
        if (push_reflection_matrix(&floor_point) != 0) {
            set_texture_list(texlist);
            push_matrix();
            post_translate_matrix(&position.x);
            rotate_matrix_y(0, rotation.y);
            draw();
            pop_matrix();
            restore_render_scissor(1);
        }
        return 1;
    }
    return 0;
}

void TObjEneDolmOlm::toggle_effect_render(NJS_OBJECT *) {
    switch (dolm_olm_effect_render_state) {
    case 21:
    case 29:
    case 73:
        begin_effect_render();
        break;
    default:
        end_effect_render();
        break;
    }
    dolm_olm_effect_render_state += 1;
}

void TObjEneDolmOlm::beast_update_appear() {
    advance_animation();
    switch (phase) {
    case DOLM_OLM_APPEAR_PHASE_START:
    default:
        if (appearing != 0) {
            fade.start_fade_in();
            play_area_sound_effect(&position);
            phase = DOLM_OLM_APPEAR_PHASE_FADE_IN;
            return;
        }
        phase = DOLM_OLM_APPEAR_PHASE_DONE;
        return;
    case DOLM_OLM_APPEAR_PHASE_FADE_IN:
        if (fade.advance_toward_max() == 1) {
            phase = DOLM_OLM_APPEAR_PHASE_DONE;
            appearing = 0;
        }
        break;
    case DOLM_OLM_APPEAR_PHASE_DONE:
        mode = BEAST_MODE_IDLE;
        phase = 0;
        break;
    }
}

void TObjEneDolmOlm::select_post_attack_mode() {
    if (random_ratio() < retreat_chance) {
        mode = DOLM_OLM_MODE_RETREAT;
        phase = DOLM_OLM_RETREAT_PHASE_START;
    }
}

#pragma push
#pragma opt_common_subs off

// DOLM_OLM_MODE_RETREAT: backs away from the target (heading turned 180 degrees) at four times its speed until it has
// gone 50 units or is out of the target's reach, then goes back to BEAST_MODE_APPROACH.
void TObjEneDolmOlm::update_retreat() {
    Vec v;
    f32 f;

    switch (phase) {
    case DOLM_OLM_RETREAT_PHASE_START:
        apply_actor_gravity(this, NULL, 0.0f);
        advance_animation();
        phase = DOLM_OLM_RETREAT_PHASE_RETREAT;
        requested_action = 2;
        retreat_distance = 0.0f;
        play_speed *= 2.0f;
        break;
    default:
    case DOLM_OLM_RETREAT_PHASE_RETREAT:
        if (target != NULL) {
            if (test_elt_flag(0, COLLISION_BODY_TOUCHES_ENEMY | COLLISION_BODY_TOUCHES_OBJECT)) {
                if ((f32)home_chase_frames++ < 60.0f) {
                    VecCopy(&v, &home_position);
                } else {
                    VecCopy(&v, &target->body_center);
                }
            } else {
                home_chase_frames = 0;
                VecCopy(&v, &target->body_center);
            }
            advance_animation();
            play_sound_effect(remap_sound_for_area(0x4003B205), &position, 0, 0);
            if (horizontal_distance_squared(&move_destination, &position) < 0.00001f || is_actor_cadence_frame(30)) {
                if (select_enemy_destination(this, v, 1) != 0) {
                    copy_position_if_valid(this, body_center);
                }
            }
            f = 4.0f * move_speed;
            if (check_path_ahead(rotation.y + ANGLE_DEGREES(180), f) == 0) {
                enemy_turn_toward_dest(movementParameters->turn_speed);
                enemy_set_heading_velocity(f, this, rotation.y + ANGLE_DEGREES(180));
                move_with_wall_slide(this);
                retreat_distance += f;
                if (retreat_distance >= 50.0f) {
                    phase = DOLM_OLM_RETREAT_PHASE_DONE;
                }
                f32 d = horizontal_distance_squared(&target->body_center, &position);
                for (s32 i = 0; i < target->body_count; i++) {
                    if (d > (target->bodies[i].radius + get_attack_range()) *
                                (target->bodies[i].radius + get_attack_range())) {
                        phase = DOLM_OLM_RETREAT_PHASE_DONE;
                        break;
                    }
                }
            } else {
                phase = DOLM_OLM_RETREAT_PHASE_DONE;
            }
        } else {
            phase = DOLM_OLM_RETREAT_PHASE_DONE;
        }
        break;
    case DOLM_OLM_RETREAT_PHASE_DONE:
        mode = BEAST_MODE_APPROACH;
        requested_action = 2;
        clear_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
        clear_player_status_flag(0, COLLISION_BODY_INVULNERABLE | COLLISION_BODY_NO_LOCK_ON);
        update_target_near_flag();
        select_move_speed();
        break;
    }
    update_collisions();
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
    clear_actor_flags(0x200000);
}

#pragma pop
#pragma push
#pragma opt_common_subs off

// DOLM_OLM_MODE_SPECIAL_ATTACK: turns to the player, plays action 12 (the odori motion) and hits a player in front of
// it and in range with TObjPlayer::play_effect(kind 2).
void TObjEneDolmOlm::update_special_attack() {
    if (targetId < FIRST_ENEMY_ID) {
        TObjPlayer *tgt = get_player_by_client_id(targetId);
        f32 d = horizontal_distance_squared(&tgt->position, &position);
        if (tgt != 0 && tgt->get_floor() == get_current_floor() &&
            d < dolm_olm_behavior_params_by_variant[variant]->special_range *
                    dolm_olm_behavior_params_by_variant[variant]->special_range) {
            target = tgt;
        } else {
            target = 0;
        }
    } else {
        targetId = NO_ENTITY_ID;
        target = 0;
    }
    clear_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
    advance_animation();
    switch (phase) {
    case 0:
        if (target == 0 || target->get_entity_id() >= FIRST_ENEMY_ID) {
            actorFlags &= ~0x200000;
            phase = 2;
            requested_action = 2;
        } else {
            TObjPlayer *p = (TObjPlayer *)target;
            if (p->check_player_flag1()) {
                if (fabs_float(p->position.y - position.y) < 20.0f) {
                    mode = BEAST_MODE_ATTACK;
                    phase = BEAST_ATTACK_PHASE_STRIKE;
                    if (0.5f < random_ratio()) {
                        requested_action = 3;
                    } else {
                        requested_action = 4;
                    }
                } else {
                    mode = BEAST_MODE_APPROACH;
                    phase = 1;
                    requested_action = 2;
                    actorFlags &= ~0x200000;
                    clear_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
                    clear_player_status_flag(0, COLLISION_BODY_INVULNERABLE | COLLISION_BODY_NO_LOCK_ON);
                }
            } else {
                phase = 1;
            }
        }
        apply_actor_gravity(this, NULL, 0.0f);
        break;
    case 1:
        if (target != 0) {
            Vec v;
            VecCopy(&v, &target->body_center);
            subtract_vector(&v, &body_center);
            if (turn_toward_direction(movementParameters->turn_speed, &v) <
                dolm_olm_behavior_params_by_variant[variant]->special_angle) {
                phase = 3;
                requested_action = 12;
                play_sound_effect(remap_sound_for_area(0x4003A804), &position, 0, 0);
                spawn_particle_effect(&position, 526);
            }
        } else {
            requested_action = phase = 2;
        }
        apply_actor_gravity(this, NULL, 0.0f);
        break;
    case 3:
        apply_actor_gravity(this, NULL, 0.0f);
        if (target != 0) {
            Vec v;
            s32 a;
            f32 d;
            DolmOlmBehaviorParams *t;
            VecCopy(&v, &target->body_center);
            subtract_vector(&v, &body_center);
            a = angle_difference_abs(rotation.y, (s32)(dolmolm_radians_to_angle[0] * atan2_float(v.x, v.z)));
            d = horizontal_distance_squared(&target->position, &position);
            t = dolm_olm_behavior_params_by_variant[variant];
            if (a < t->special_angle && d < t->special_range * t->special_range) {
                u16 id = target->get_entity_id();
                if (!((TObjCollidable *)target)->test_actor_flags(ACTOR_FLAG_INVULNERABLE)) {
                    TObjPlayer *pl = get_player_by_client_id(id);
                    if (pl != 0 && pl->is_locally_controlled() && pl->all_parents_unqueued_for_destruction() &&
                        !pl->test_actor_flags(ACTOR_FLAG_DEAD) && !pl->check_player_flag1()) {
                        TObjPlayer::play_effect(
                            pl, (s32)(30.0f * (f32)dolm_olm_behavior_params_by_variant[variant]->special_power), 2);
                    }
                }
            }
        }
        if (is_passing_frame((f32)(frame_count - 1.0f - play_speed))) {
            requested_action = phase = 2;
        }
        break;
    case 2:
        apply_actor_gravity(this, NULL, 0.0f);
        actorFlags &= ~0x200000;
        mode = BEAST_MODE_APPROACH;
        phase = 1;
        requested_action = 2;
        clear_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
        clear_player_status_flag(0, COLLISION_BODY_INVULNERABLE | COLLISION_BODY_NO_LOCK_ON);
        break;
    }
    update_collisions();
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
}

#pragma pop

void TObjEneDolmOlm::run_idle_action() {
    switch (this->mode) {
    case BEAST_MODE_IDLE:
        if ((s32)this->appearing != 0) {
            this->mode = BEAST_MODE_APPEAR;
            this->phase = DOLM_OLM_APPEAR_PHASE_START;
        }
        break;
    case DOLM_OLM_MODE_RETREAT:
        break;
    case BEAST_MODE_APPEAR:
        switch ((s16)this->phase) {
        case DOLM_OLM_APPEAR_PHASE_DONE:
            if ((s32)this->appearing != 0) {
                this->phase = DOLM_OLM_APPEAR_PHASE_START;
            }
            break;
        }
        break;
    default:
        if ((s32)this->appearing != 0) {
            this->mode = BEAST_MODE_APPEAR;
        } else {
            this->mode = BEAST_MODE_IDLE;
        }
        this->phase = 0;
        request_stand_action();
        set_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
        set_indexed_flags(0, COLLISION_BODY_INVULNERABLE | COLLISION_BODY_NO_LOCK_ON);
        break;
    }
}

void TObjEneDolmOlm::run_move_action() {
    if (test_actor_flags(0x1000U)) {
        mode = BEAST_MODE_GROUP_CHASE;
    }
    switch (mode) {
    case BEAST_MODE_IDLE:
        phase = 0;
        if (children == NULL) {
            mode = BEAST_MODE_APPROACH;
            requested_action = 7;
        } else {
            mode = BEAST_MODE_TURN_TOWARD_TARGET;
            requested_action = 10;
        }
        clear_actor_flags((u32)(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE));
        clear_player_status_flag(0, (u32)(COLLISION_BODY_INVULNERABLE | COLLISION_BODY_NO_LOCK_ON));
        return;
    case BEAST_MODE_GROUP_CHASE:
        requested_action = 5;
        return;
    default:
        mode = BEAST_MODE_APPROACH;
        phase = 1;
        requested_action = 2;
        clear_actor_flags((u32)(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE));
        clear_player_status_flag(0, (u32)(COLLISION_BODY_INVULNERABLE | COLLISION_BODY_NO_LOCK_ON));
        return;
    case BEAST_MODE_TURN_TOWARD_TARGET:
    case BEAST_MODE_APPROACH:
    case DOLM_OLM_MODE_RETREAT:
        return;
    }
}

void TObjEneDolmOlm::run_attack_action() {
    f32 dist_sq;
    f32 height_diff;
    u16 id;
    s32 start_special;
    TObjPlayer *player;
    TObjBase *enemy;
    switch (mode) {
    case BEAST_MODE_APPEAR:
    case BEAST_MODE_TURN_TOWARD_TARGET:
    case DOLM_OLM_MODE_RETREAT:
    case DOLM_OLM_MODE_SPECIAL_ATTACK:
        break;
    case BEAST_MODE_IDLE:
        phase = 0;
        if (children == NULL) {
            mode = BEAST_MODE_APPROACH;
            requested_action = 7;
        } else {
            mode = BEAST_MODE_TURN_TOWARD_TARGET;
            requested_action = 10;
        }
        clear_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
        clear_player_status_flag(0, COLLISION_BODY_INVULNERABLE | COLLISION_BODY_NO_LOCK_ON);
        break;
    default:
        id = targetId;
        start_special = 0;
        height_diff = 20.0f;
        if (id < 0x1000U) {
            player = get_player_by_client_id(id);
            if (player != NULL) {
                dist_sq = horizontal_distance_squared(&player->position, &position);
                height_diff = fabs_float(player->position.y - position.y);
                if (player->get_floor() == get_current_floor()) {
                    if (dist_sq < dolm_olm_behavior_params_by_variant[variant]->special_range *
                                      dolm_olm_behavior_params_by_variant[variant]->special_range &&
                        random_ratio() < special_attack_chance) {
                        start_special = 1;
                    }
                }
            }
        } else if (id < 0x4000U) {
            enemy = (TObjBase *)get_enemy_entity(id);
            if (enemy != NULL) {
                height_diff = fabs_float(enemy->position.y - position.y);
            }
        }
        if (start_special == 1) {
            mode = DOLM_OLM_MODE_SPECIAL_ATTACK;
            phase = 0;
            set_actor_flags(0x200000);
            clear_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
            clear_player_status_flag(0, COLLISION_BODY_INVULNERABLE | COLLISION_BODY_NO_LOCK_ON);
            return;
        }
        if (height_diff < 20.0f) {
            mode = BEAST_MODE_ATTACK;
            phase = BEAST_ATTACK_PHASE_STRIKE;
            if (0.5f < random_ratio()) {
                requested_action = 3;
            } else {
                requested_action = 4;
            }
            set_actor_flags(0x200000);
            clear_actor_flags(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
            clear_player_status_flag(0, COLLISION_BODY_INVULNERABLE | COLLISION_BODY_NO_LOCK_ON);
        }
        break;
    }
}

void TObjEneDolmOlm::advance_position() {
    VecCopy(&body_center, &position);
    body_center.y += 20.0f;
}

void TObjEneDolmOlm::request_stand_action() {
    this->requested_action = 1;
}

s32 TObjEneDolmOlm::check_path_ahead(s32 angle, f32 speed) {
    Vec stack;
    stack.y = 0.0f;
    stack.x = 0.0f;
    stack.z = __fmadds(2.0f, speed, bodies->radius);
    push_matrix_from(&identity_matrix);
    rotate_matrix_y(0, angle);
    rotate_vector_by_matrix(0, &stack, &stack);

    pop_matrices(1);
    vec3_add_to(&stack, &body_center);
    return check_path_obstructed(this, &stack);
}

void TObjEneDolmOlm::apply_variant() {
    if (variant < 1) {
        subtype = DOLM_OLM_SUBTYPE_DOLMOLM;
        variant = 0;
        set_param(RT_INDEX_DOLMOLM);
    } else {
        subtype = DOLM_OLM_SUBTYPE_DOLMDARL;
        variant = 1;
        set_param(RT_INDEX_DOLMDARL);
    }
    load_params_from_table(variant);
    set_motion_packed_rotation();
    dolm_olm_left_attack_samples->sample_two_nodes(
        dolm_olm_resource_bundle->models[variant].model,
        (NJS_MOTION *)dolm_olm_resource_bundle->motions[dolm_olm_param_table[3].motion].motion, 28, 29);
    dolm_olm_right_attack_samples->sample_two_nodes(
        dolm_olm_resource_bundle->models[variant].model,
        (NJS_MOTION *)dolm_olm_resource_bundle->motions[dolm_olm_param_table[4].motion].motion, 20, 21);
    clear_motion_packed_rotation();
    retreat_chance = 0.3f + parameters[2];
    special_attack_chance = 0.3f + parameters[3];
}

void TObjEneDolmOlm::update_attack_trail() {
    Vec trail[2];
    Vec *e;
    s32 idx;
    TAttackTraceStrip *eff;
    if (!(this->frame < 12.0f)) {
        return;
    }
    switch (this->requested_action) {
    case 3:
        e = dolm_olm_left_attack_samples->lookup(frame);
        idx = 0;
        break;
    case 4:
        e = dolm_olm_right_attack_samples->lookup(frame);
        idx = 1;
        break;
    default:
        e = 0;
        break;
    }
    if (e == 0) {
        return;
    }
    push_matrix();
    set_matrix_identity(0);
    post_translate_matrix(&position.x);
    rotate_matrix_y(0, this->rotation.y);
    matrix_mult_vec_array(NULL, e, trail, 2);
    pop_matrix();
    eff = attack_traces[idx];
    if (eff != NULL) {
        eff->add_segment(&trail[0], &trail[1]);
    }
}

void TObjEneDolmOlm::spawn_death_effect() {
    Vec stack;
    stack.x = 0.0f;
    stack.y = 10.0f;
    stack.z = 0.5f * this->stat_block->proportions;
    push_matrix_from(&identity_matrix);
    rotate_matrix_y(0, rotation.y);
    rotate_vector_by_matrix(0, &stack, &stack);
    pop_matrix();
    vec3_add_to(&stack, &position);
    spawn_ground_effect(&stack, 35);
    spawn_dead_spot_kind1_scale7_5(&stack, 15);
}

void TObjEneDolmOlm::play_alert_sound() {
    play_sound_effect(remap_sound_for_area(0x4003AD00), &position, 0, 0);
}

void TObjEneDolmOlm::play_attack_sound() {
    play_sound_effect(remap_sound_for_area(0x4003B203), &position, 0, 0);
}

void TObjEneDolmOlm::play_hurt_sound() {
    play_sound_effect(remap_sound_for_area(0x4003A802), &position, 0, 0);
}

void TObjEneDolmOlm::play_death_sound() {
    play_sound_effect(remap_sound_for_area(0x4003A801), &position, 0, 0);
}

void TObjEneDolmOlm::init_body_sub() {
    spawn_ground_effects(&position);
}

void TObjEneDolmOlm::spawn_ground_effects(Vec *pos) {
    Vec v;
    CsnHit *hit;
    TParticleCtrl *e;
    VecCopy(&v, pos);
    v.y += 15.0f;
    hit = csnVectorUnder(&v, ground_candidates.groups, 0x4007);
    if (hit != NULL) {
        if (hit->hit_mask & 4) {
            if (actor_frame_tick % 5 == 0) {
                play_ground_landing_sound(&position);
            }
            e = spawn_particle_effect(&hit->contact[2].point, 73);
            if (e != NULL) {
                attach_particle_model(e, TParticleCtrl::get_particle_model(2), TParticleCtrl::get_instance(), 0, 1,
                                      1.0f);
            }
            spawn_particle_effect(&hit->contact[2].point, 164);
        } else if (hit->hit_mask & 2) {
            if (actor_frame_tick % 10 == 0) {
                play_ground_landing_sound(&position);
            }
            e = spawn_particle_effect(&hit->contact[3].point, 73);
            if (e != NULL) {
                attach_particle_model(e, TParticleCtrl::get_particle_model(2), TParticleCtrl::get_instance(), 0, 1,
                                      1.0f);
            }
            spawn_particle_effect(&hit->contact[3].point, 164);
        }
        floor_flags = hit->contact->flags;
        if (floor_flags & 0x4000) {
            VecCopy(&floor_point, &hit->contact->point);
        } else {
            VecCopy(&floor_point, &position);
        }
    }
}

void TObjEneDolmOlm::run_demo_task() {}

s32 max_difficulty_level_stub(void) {
    return S32_MAX;
}

void TObjEneDolmOlm::reset_count() {
    multi_chr_select_state = 0;
}

__declspec(section ".rodata") const f64 dolmolm_radians_to_angle[] = { RADIANS_TO_ANGLE };
const char *obj_ene_dolm_olm_class_name = dolm_olm_class_name_string;

player_stats **dolm_olm_combat_stat_id_pair;
AttackParams **dolm_olm_shared_handler_ids;
ActorParamBlock **dolm_olm_registered_object_ids;
DolmOlmBehaviorParams **dolm_olm_behavior_params_by_variant;
BmlResource *dolm_olm_resource_bundle;
SampledMotionPoints *dolm_olm_left_attack_samples;
SampledMotionPoints *dolm_olm_right_attack_samples;
s32 dolm_olm_effect_render_state;
