#pragma defer_codegen off
#include "pso/player/PlayerStats.h"
#include "pso/system/memory.h"
#include "pso/system/EnemyBmlResource.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/animation/SampledMotionPoints.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/npc/NpcAnimationBinding.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/render/RenderFadeState.h"
#include "pso/render/model_render_state.h"
#include "pso/system/task/TObject.h"
#include "pso/effect/TAttackTrace.h"
#include <ginja/ChunkModelNodeCallback.h>
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "types.h"
#include "pso/enemy/BattleParameters.h"
#include "pso/system/AreaSound.h"
#include "pso/enemy/beast/TObjEneBeastBase.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/object/base/TObjChara.h"
#include "pso/enemy/moja/TObjEneMoja.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/enemy/shark/TObjEneShark.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include <ginja/MatrixVector.h>
#include <ginja/MatrixStack.h>
#include <ginja/MatrixReflect.h>
#include "pso/object/base/TObjCharaHelpers.h"
#include <ginja/MatrixTransforms.h>
#include <ginja/DebugFont.h>
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include <ginja/TextureState.h>
#include <ginja/ChunkModelDraw.h>
#include "pso/system/SoundEffect.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/network/TLobby.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/system/task/TMainTask.h"
#include "pso/object/TObjControl.h"
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "pso/player/TPlyDispData.h"
#include "pso/object/TDeadSpot.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/audio/SoundRequests.h"
#include "AngleUnits.h"
#include "ArrayCount.h"
#include "pso/system/Difficulty.h"
#include "pso/enemy/EnemyRtIndex.h"

extern player_stats **shark_stats_params;
extern AttackParams **shark_attack_params;
extern ActorParamBlock **shark_resistance_params;
extern BattleMovementParams **shark_battle_movement_params;
extern BmlResource *shark_bml_resource;
extern SampledMotionPoints *shark_attack_motion_3_trail;
extern SampledMotionPoints *shark_attack4_trail_buffer;
extern s32 shark_render_node_index;
extern const char *TObjEneShark_name_ref;
extern __declspec(section ".rodata") char bm_ene_bm1_shark_a_bml_filename[];

void TObjEneShark::run_demo_task() {}

void TObjEneShark::play_death_sound() {
    play_sound_effect(remap_sound_for_area(0x4003A60C), &position, 0, 0);
    play_effect_if_v2(-0x300);
}

void TObjEneShark::play_hurt_sound() {
    play_sound_effect(remap_sound_for_area(0x4003A60B), &position, 0, 0);
    play_effect_if_v2(-0x300);
}

void TObjEneShark::play_attack_sound() {
    play_sound_effect(remap_sound_for_area(0x4003A60D), &position, 0, 0);
}

void TObjEneShark::play_alert_sound() {
    play_sound_effect(remap_sound_for_area(0x4003A60B), &position, 0, 0);
    play_effect_if_v2(-0x300);
}

void TObjEneShark::spawn_death_effect() {
    Vec stack;
    stack.x = 0.0f;
    stack.y = 10.0f;
    stack.z = 0.5f * stat_block->proportions;
    push_matrix_from(&identity_matrix);
    rotate_matrix_y(0, rotation.y);
    rotate_vector_by_matrix(0, &stack, &stack);
    pop_matrix();
    vec3_add_to(&stack, &position);
    spawn_ground_effect(&stack, 35);
    spawn_dead_spot_kind1_scale7_5(&stack, 15);
}

void TObjEneShark::update_attack_trail() {
    Vec edge[2];
    Vec *e;
    s32 idx;
    TAttackTraceStrip *trail;
    if (!(frame < 12.0f)) {
        return;
    }
    switch (requested_action) {
    case 3:
        e = shark_attack_motion_3_trail->lookup(frame);
        idx = 0;
        break;
    case 4:
        e = shark_attack4_trail_buffer->lookup(frame);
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
    set_matrix_identity(NULL);
    post_translate_matrix(&position.x);
    rotate_matrix_y(0, rotation.y);
    matrix_mult_vec_array(NULL, e, edge, 2);
    pop_matrix();
    trail = attack_trails[idx];
    if (trail != NULL) {
        trail->add_segment(&edge[0], &edge[1]);
    }
}

void TObjEneShark::apply_clamped_mode_param() {
    s32 raw_subtype = subtype;
    if (raw_subtype < 0) {
        subtype = SUBTYPE_EVIL_SHARK;
    } else if (raw_subtype > SUBTYPE_GUIL_SHARK) {
        subtype = SUBTYPE_GUIL_SHARK;
    }
    switch ((s32)subtype) {
    case SUBTYPE_GUIL_SHARK:
        variant = 1;
        set_param(RT_INDEX_GUIL_SHARK);
        return;
    case SUBTYPE_PAL_SHARK:
        variant = 0;
        set_param(RT_INDEX_PAL_SHARK);
        return;
    default:
        variant = 2;
        set_param(RT_INDEX_EVIL_SHARK);
        return;
    }
}

void TObjEneShark::beast_update_appear() {
    advance_animation();
    switch (phase) {
    case APPEAR_PHASE_START:
    default:
        if (appearing != 0) {
            fade.start_fade_in();
            play_area_sound_effect(&position);
            phase = APPEAR_PHASE_FADE_IN;
        } else {
            phase = APPEAR_PHASE_DONE;
        }
        break;
    case APPEAR_PHASE_FADE_IN:
        if (fade.advance_toward_max() == 1) {
            phase = APPEAR_PHASE_DONE;
            appearing = 0;
        }
        break;
    case APPEAR_PHASE_DONE:
        mode = MODE_IDLE;
        phase = 0;
        break;
    }
}

void update_particle_by_phase(NJS_OBJECT *) {
    switch (shark_render_node_index) {
    case 16:
    case 26:
    case 32:
        begin_effect_render();
        break;
    default:
        end_effect_render();
        break;
    }
    shark_render_node_index += 1;
}

void TObjEneShark::render() {
    s32 res;
    s32 camera;
    s32 fade;
    s32 v28;
    s16 v27;
    s16 v26;
    if (actorFlags & ACTOR_FLAG_HIDDEN) {
        return;
    }
    camera = 0;
    if (is_split_screen()) {
        camera = TCameraCtrl::get_camera_mode();
    }
    res = classify_actor_view_detail(200.0f, 400.0f, 30.0f);
    if (res == 0) {
        return;
    }
    fade = 0;
    if (TObjEneDD::check_v2_mode()) {
        RenderFadeState *f = &camera_fades[camera];
        f->update();
        fade = f->updateFromCamera(&body_center);
    }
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
        switch (this->mode) {
        case MODE_APPEAR:
        case MODE_IDLE:
        case MODE_DEAD:
        case MODE_RETIRE_CORPSE: {
            s16 *p = model->child->sibling->chunk_model->polygon_list;
            s16 t = p[3];
            model->child->sibling->chunk_model->polygon_list[3] = (u8)p[3];
            v28 = t;
        } break;
        }
        if (in_group == 0) {
            s16 a;
            s16 b;
            s16 *p = model->child->sibling->sibling->chunk_model->polygon_list;
            a = p[2];
            b = p[3];
            p[2] = -180;
            v26 = a;
            v27 = b;
            model->child->sibling->sibling->chunk_model->polygon_list[3] = -1;
        }
        toggle_particle_effect();
        shark_render_node_index = 0;
        set_chunk_model_node_callback(update_particle_by_phase);
        if (appearing == 1) {
            if (this->fade.has_visible_opacity()) {
                saved_model_render_flags = model_render_flags;
                saved_chunk_polygon_flags_and_mask = chunk_polygon_flags_and_mask;
                saved_chunk_polygon_flags_or_mask = chunk_polygon_flags_or_mask;
                this->fade.set_flags_and_apply_damage_color();
                if (defer_render() == 0) {
                    model_render_flags |= 1;
                    draw();
                    model_render_flags &= ~1;
                }
                this->fade.clear_flag_and_notify();
                chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
                chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
                model_render_flags = saved_model_render_flags;
            }
        } else {
            if (fade != 0) {
                camera_fades[camera].set_flags_and_apply_damage_color();
            }
            if (fade != 0) {
                if (defer_render() == 0) {
                    if (res == 1) {
                        draw();
                    } else {
                        draw_motion_model();
                    }
                }
            } else if (res == 1) {
                draw();
            } else {
                draw_motion_model();
            }
            if (fade != 0) {
                camera_fades[camera].clear_flag_and_notify();
            }
        }
        set_chunk_model_node_callback(0);
        end_effect_render();
        if (in_group == 0) {
            model->child->sibling->sibling->chunk_model->polygon_list[2] = v26;
            model->child->sibling->sibling->chunk_model->polygon_list[3] = v27;
        }
        switch (this->mode) {
        case MODE_APPEAR:
        case MODE_IDLE:
        case MODE_DEAD:
        case MODE_RETIRE_CORPSE:
            model->child->sibling->chunk_model->polygon_list[3] = v28;
            break;
        }
    }
    pop_matrix();
    model_render_flags &= ~1;
    restore_scene_lighting();
    switch (this->mode) {
    case MODE_APPEAR:
    case MODE_IDLE:
    case MODE_DEAD:
    case MODE_RETIRE_CORPSE:
        return;
    default: {
        Vec v;
        v.x = 1.5f;
        v.y = 1.0f;
        v.z = 2.0f;
        draw_ground_shadow(&v, 0);
    }
    }
}

__declspec(section ".rodata") char shark_model_name_bm1f_s_wala_body_nj[] = "bm1f_s_wala_body.nj";
__declspec(section ".rodata") char shark_model_name_bm1tl_s_wala_body_nj[] = "bm1tl_s_wala_body.nj";
__declspec(section ".rodata") char shark_model_name_bm1_s_wala_body_nj[] = "bm1_s_wala_body.nj";
__declspec(section ".rodata") char shark_motion_name_appear_bm1_s_wala_body_njm[] = "appear_bm1_s_wala_body.njm";
__declspec(section ".rodata") char shark_motion_name_atackl_bm1_s_wala_body_njm[] = "atackl_bm1_s_wala_body.njm";
__declspec(section ".rodata") char shark_motion_name_atackr_bm1_s_wala_body_njm[] = "atackr_bm1_s_wala_body.njm";
__declspec(section ".rodata") char shark_motion_name_damage_bm1_s_wala_body_njm[] = "damage_bm1_s_wala_body.njm";
__declspec(section ".rodata") char shark_motion_name_deadb_bm1_s_wala_body_njm[] = "deadb_bm1_s_wala_body.njm";
__declspec(section ".rodata") char shark_motion_name_dead_bm1_s_wala_body_njm[] = "dead_bm1_s_wala_body.njm";
__declspec(section ".rodata") char shark_motion_name_leader_bm1_s_wala_body_njm[] = "leader_bm1_s_wala_body.njm";
__declspec(section ".rodata") char shark_motion_name_mihari_bm1_s_wala_body_njm[] = "mihari_bm1_s_wala_body.njm";
__declspec(section ".rodata") char shark_motion_name_run_bm1_s_wala_body_njm[] = "run_bm1_s_wala_body.njm";
__declspec(section ".rodata") char shark_motion_name_stund_bm1_s_wala_body_njm[] = "stund_bm1_s_wala_body.njm";
__declspec(section ".rodata") char shark_motion_name_wakeup_bm1_s_wala_body_njm[] = "wakeup_bm1_s_wala_body.njm";
__declspec(section ".rodata") char shark_motion_name_walk_bm1_s_wala_body_njm[] = "walk_bm1_s_wala_body.njm";
__declspec(section ".rodata") char bm_ene_bm1_shark_bml_filename[] = "bm_ene_bm1_shark.bml";
__declspec(section ".rodata") char shark_class_name_string[] = "TObjEneShark";

const char *bm_ene_bm1_shark_model_names[4] = {
    shark_model_name_bm1f_s_wala_body_nj,
    shark_model_name_bm1tl_s_wala_body_nj,
    shark_model_name_bm1_s_wala_body_nj,
    NULL,
};
const char *bm_ene_bm1_shark_motion_names[13] = {
    shark_motion_name_appear_bm1_s_wala_body_njm,
    shark_motion_name_atackl_bm1_s_wala_body_njm,
    shark_motion_name_atackr_bm1_s_wala_body_njm,
    shark_motion_name_damage_bm1_s_wala_body_njm,
    shark_motion_name_deadb_bm1_s_wala_body_njm,
    shark_motion_name_dead_bm1_s_wala_body_njm,
    shark_motion_name_leader_bm1_s_wala_body_njm,
    shark_motion_name_mihari_bm1_s_wala_body_njm,
    shark_motion_name_run_bm1_s_wala_body_njm,
    shark_motion_name_stund_bm1_s_wala_body_njm,
    shark_motion_name_wakeup_bm1_s_wala_body_njm,
    shark_motion_name_walk_bm1_s_wala_body_njm,
    NULL,
};
BmlResourceDescriptor bm_ene_bm1_shark_resource_descriptor = {
    bm_ene_bm1_shark_bml_filename, bm_ene_bm1_shark_model_names, bm_ene_bm1_shark_motion_names, 3, 12,
};
TObjMotionAction shark_action_table[11] = {
    { MOTION_MODE_LOOP, 0, 9, 0.6f, 0x1 },   { MOTION_MODE_CHAIN, 0, 7, 0.6f, 0x20 },
    { MOTION_MODE_LOOP, 2, 11, 1.0f, 0x1 },  { MOTION_MODE_CHAIN, 0, 1, 1.0f, 0x4 },
    { MOTION_MODE_CHAIN, 0, 2, 1.0f, 0x4 },  { MOTION_MODE_LOOP, 0, 8, 1.0f, 0x1 },
    { MOTION_MODE_CHAIN, 0, 3, 1.0f, 0x8 },  { MOTION_MODE_CHAIN, 0, 10, 0.8f, 0x20 },
    { MOTION_MODE_ONCE, 0, 5, 0.6f, 0x10 },  { MOTION_MODE_ONCE, 0, 4, 0.6f, 0x10 },
    { MOTION_MODE_CHAIN, 0, 6, 0.6f, 0x20 },
};
// Per-subtype movement parameters the ctor points movementParameters at.
EnemyMoveParams shark_movement_params[3] = {
    { 225.0f, 0.75f, 0x400, { 0, 0x1E0000, 1, 0 } },
    { 250.0f, 0.9f, 0x400, { 0, 0x1E0000, 1, 0 } },
    { 300.0f, 1.0f, 0x400, { 0, 0x1E0000, 1, 0 } },
};
// Per-subtype collision body the ctor hands init_collision_body_parts.
// clang-format off
CollisionBody shark_collision_body_table[3] = {
    { { 0.0f, 12.5f, 0.0f }, 7.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 12.5f, 0.0f }, 7.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 15.0f, 0.0f }, 8.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on

TObjEnemy *TObjEneShark::create(EnemyPlacement *setData) {
    TObjControl *parent = new TObjControl(tl_04);
    return new TObjEneShark(parent, setData);
}

void TObjEneShark::free_resources() {
    if (shark_stats_params != NULL) {
        delete[] shark_stats_params;
        shark_stats_params = NULL;
    }
    if (shark_attack_params != NULL) {
        delete[] shark_attack_params;
        shark_attack_params = NULL;
    }
    if (shark_resistance_params != NULL) {
        delete[] shark_resistance_params;
        shark_resistance_params = NULL;
    }
    if (shark_battle_movement_params != NULL) {
        delete[] shark_battle_movement_params;
        shark_battle_movement_params = NULL;
    }
    if (shark_attack4_trail_buffer != NULL) {
        delete shark_attack4_trail_buffer;
        shark_attack4_trail_buffer = NULL;
    }
    if (shark_attack_motion_3_trail != NULL) {
        delete shark_attack_motion_3_trail;
        shark_attack_motion_3_trail = NULL;
    }
    if (shark_bml_resource != NULL) {
        delete shark_bml_resource;
        shark_bml_resource = NULL;
    }
}

void TObjEneShark::load_resources() {
    s32 i;
    if (TObjEneDD::check_v2_mode()) {
        shark_bml_resource =
            load_enemy_bml_resource_named(&bm_ene_bm1_shark_resource_descriptor, bm_ene_bm1_shark_a_bml_filename);
    } else {
        shark_bml_resource = new BmlResource(1, &bm_ene_bm1_shark_resource_descriptor, 0, 0, NULL);
    }
    shark_attack_motion_3_trail = new SampledMotionPoints(2, 7.0f, 12.0f, 1.0f);
    shark_attack4_trail_buffer = new SampledMotionPoints(2, 7.0f, 12.0f, 1.0f);
    shark_attack_motion_3_trail->sample_two_nodes(
        shark_bml_resource->models->model,
        (NJS_MOTION *)shark_bml_resource->motions[shark_action_table[3].motion].motion, 5, 8);
    shark_attack4_trail_buffer->sample_two_nodes(
        shark_bml_resource->models->model,
        (NJS_MOTION *)shark_bml_resource->motions[shark_action_table[4].motion].motion, 10, 13);
    shark_stats_params = new player_stats *[3];
    shark_attack_params = new AttackParams *[3];
    shark_resistance_params = new ActorParamBlock *[3];
    shark_battle_movement_params = new BattleMovementParams *[3];
    shark_stats_params[0] = get_battle_stats_params(79);
    shark_stats_params[1] = get_battle_stats_params(80);
    shark_stats_params[2] = get_battle_stats_params(81);
    shark_attack_params[0] = get_battle_attack_params(84);
    shark_attack_params[1] = get_battle_attack_params(85);
    shark_attack_params[2] = get_battle_attack_params(86);
    shark_resistance_params[0] = get_battle_resistance_params(78);
    shark_resistance_params[1] = get_battle_resistance_params(79);
    shark_resistance_params[2] = get_battle_resistance_params(80);
    shark_battle_movement_params[0] = get_battle_movement_params(78);
    shark_battle_movement_params[1] = get_battle_movement_params(79);
    shark_battle_movement_params[2] = get_battle_movement_params(80);
    shark_render_node_index = 0;
    {
        s16 ids[3] = { 0x2F, 0x30, 0x31 };
        NpcAnimationBinding anim = { shark_bml_resource->motions, shark_action_table, 0, 2, 12 };
        for (i = 0; i < ARRAY_COUNT(ids); i++) {
            TObjNpcEnemy::register_animated_chunk(ids[i], shark_bml_resource->models[i].model,
                                                  shark_bml_resource->models[i].texlist, &anim, 7.5f, 0.0f);
        }
    }
}

__declspec(section ".rodata") char bm_ene_bm1_shark_a_bml_filename[] = "bm_ene_bm1_shark_a.bml";

TObjEneShark::~TObjEneShark() {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (attack_trails[i] != NULL) {
            attack_trails[i]->queue_destruction();
            attack_trails[i] = NULL;
        }
    }
    unlink_enemy_group_relations();
    free_collision_body_parts(this);
}

// Emitted last-first: the constructor follows the destructor in .text and
// takes the vtable from this unit's pooled .data base.
#pragma defer_codegen on

s32 TObjEneMoja::calc_technique_level() {
    player_stats *p = this->stat_block;
    s32 v = 0;
    if (p != 0) {
        v = p->level;
        if (v < 0) {
            return 0;
        }
        if (game_difficulty_selection == DIFFICULTY_ULTIMATE) {
            if (v > 29) {
                v = 29;
            }
            return v;
        }
        if (v > 14) {
            v = 14;
        }
    }
    return v;
}

void moja_run_task_stub(void *) {}

void TObjEneShark::set_model_variant(s32 i) {
    model = shark_bml_resource->models[i].model;
    texlist = shark_bml_resource->models[i].texlist;
}

void TObjEneBeastBase::play_group_chase_sound() {}

TObjEneShark::TObjEneShark(TObject *parent, EnemyPlacement *setData) : TObjEneBeastBase(parent) {
    s32 color;
    s32 i;

    m_name = TObjEneShark_name_ref;
    apply_set_data(setData);
    init_position_vectors();
    subtype = variant;
    apply_clamped_mode_param();
    set_model_variant(variant);
    action_table = shark_action_table;
    set_action_table(action_table);
    motion_list = shark_bml_resource->motions;
    requested_action = 0;
    set_animation(requested_action);
    set_requested_action(requested_action);
    init_collision_body_parts(this, &shark_collision_body_table[subtype], 1);
    bind_enemy_combat_stats(shark_stats_params[subtype], shark_attack_params[subtype],
                            shark_resistance_params[subtype]);
    movementParameters = &shark_movement_params[subtype];
    referenceHp = hp;
    update_prev_position();
    copy_position();
    initialize_enemy_photon_effect(this);
    // Random start phase in 0..65535, written as a random angle.
    move_timer = (s32)(DEGREES_TO_ANGLE * (360.0f * random_ratio()));
    resetTimer = 15;
    timer = resetTimer;
    phase = APPEAR_PHASE_START;
    retreat_timer = 0;
    pad_376 = 0;
    in_group = 0;
    child_count = 0;
    add_target_attributes(TARGET_ATTRIBUTE_A_BEAST);
    actorFlags |= ACTOR_FLAG_UNTARGETABLE;
    if (TObjEneDD::check_v2_mode()) {
        switch ((s32)subtype) {
        case SUBTYPE_EVIL_SHARK:
        default:
            color = 0xFF20FF20;
            break;
        case SUBTYPE_PAL_SHARK:
            color = 0xFFFF0040;
            break;
        case SUBTYPE_GUIL_SHARK:
            color = 0xFFFFFF00;
            break;
        }
    } else {
        switch ((s32)subtype) {
        default:
            color = 0xFF0000FF;
            break;
        case SUBTYPE_PAL_SHARK:
            color = 0xFFFF0000;
            break;
        case SUBTYPE_GUIL_SHARK:
            color = 0xFFFFFF00;
            break;
        }
    }
    fade.reset_obstruction_fade();
    appearing = 1;
    attack_trails[0] = TAttackTraceStrip::create((u32)0xA0303030, (u32)color);
    attack_trails[1] = TAttackTraceStrip::create((u32)0xA0303030, (u32)color);
    far_move_speed = shark_battle_movement_params[subtype]->values.floats[0];
    far_anim_speed = shark_battle_movement_params[subtype]->values.floats[1];
    near_move_speed = shark_battle_movement_params[subtype]->values.floats[2];
    near_anim_speed = shark_battle_movement_params[subtype]->values.floats[3];
    for (i = 0; i < ARRAY_COUNT(camera_fades); i++) {
        camera_fades[i].activate_and_dispatch();
    }
    clear_lobby_object_state();
}

const char *TObjEneShark_name_ref = shark_class_name_string;

player_stats **shark_stats_params;
AttackParams **shark_attack_params;
ActorParamBlock **shark_resistance_params;
BattleMovementParams **shark_battle_movement_params;
BmlResource *shark_bml_resource;
SampledMotionPoints *shark_attack_motion_3_trail;
SampledMotionPoints *shark_attack4_trail_buffer;
s32 shark_render_node_index;
