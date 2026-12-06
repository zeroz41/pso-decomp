#include "pso/effect/particle/ParticleFactory.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/object/base/EntityId.h"
#include "pso/enemy/EnemyRtIndex.h"
#define TOBJECT_OUT_OF_LINE_HELPERS
#include "pso/object/base/TObjBase.h"

#include "types.h"
#include "pso/camera/CameraPlayback.h"
#include "pso/render/NinjaUtil.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/volopt/TBoss3VoloptP02.h"
#include "pso/boss/volopt/TBoss3VoloptCageShot.h"
#include "pso/boss/volopt/TBoss3VoloptMissile.h"
#include "pso/boss/volopt/TBoss3VoloptSweepLine.h"
#include "pso/boss/volopt/TBoss3VoloptLine.h"
#include "pso/enemy/gyaranzo/TObjEneGyaranzo.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include <ginja/AngleLookup.h>
#include "pso/effect/TBreakUpMdl.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/network/TLobby.h"
#include "pso/network/TGameProtocol.h"
#include "pso/ui/hud/TNowLoading.h"
#include "pso/ui/window/TWindowCtrl.h"
#include <ginja/TextureState.h>
#include "pso/boss/volopt/TObjVoloptCage.h"
#include "pso/boss/volopt/TObjVoloptPillar.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/object/TObjRoomId.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/BmlResource.h"
#include "pso/system/byteswap.h"
#include "pso/system/vector.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include <ginja/MatrixStack.h>
#include <ginja/ProjectedStripDraw.h>
#include <ginja/MatrixReflect.h>
#include "pso/system/SoundEffect.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include <stdlib.h>
#include <ginja/DebugFont.h>
#include "pso/render/render_util.h"
#include "pso/ui/font/TFontSmallTask.h"
#include "pso/camera/CameraHelpers.h"
#include <ginja/MatrixTransforms.h>
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/player/PlayerSlots.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/render/model_render_state.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "pso/player/PlayerSlots.h"
#include "pso/player/PlayerCommands.h"
#include "pso/enemy/BattleParamTables.h"
#include "AngleUnits.h"
#include "pso/map/FloorArea.h"
#include "ArrayCount.h"
#include "fused.h"

const char *TBoss3VoloptP02_name = "TBoss3VoloptP02";

static s32 chain_node_ids_a[5] = { 5, 8, 11, 14, 17 };
static s32 chain_node_ids_b[5] = { 21, 24, 27, 30, 33 };
static s16 chain_node_ids[10] = { 4, 7, 10, 13, 16, 20, 23, 26, 29, 32 };
static s16 volley_node_ids[4] = { 0x2E, 0x2F, 0x30, 0x31 };
static TObjMotionAction action_entries[9] = {
    { MOTION_MODE_LOOP, 0, 16, 0.7f, 0 },    { MOTION_MODE_LOOP, 0, 16, 0.7f, 0x1 },
    { MOTION_MODE_CHAIN, 0, 10, 0.8f, 0x4 }, { MOTION_MODE_CHAIN, 0, 4, 0.6f, 0x8 },
    { MOTION_MODE_ONCE, 4, 5, 0.5f, 0x10 },  { MOTION_MODE_CHAIN, 0, 11, 0.7f, 0x4 },
    { MOTION_MODE_CHAIN, 0, 9, 0.8f, 0x4 },  { MOTION_MODE_CHAIN, 0, 1, 0.7f, 0x4 },
    { MOTION_MODE_CHAIN, 0, 13, 0.6f, 0x1 },
};
static EnemyMoveParams movement_params = { 150.0f, 0.5555555f, 0x400, { 0x1E0000, 0, 1, 0 } };
// clang-format off
static CollisionBody collision_bodies[5] = {
    { { 0.0f, 23.0f, 29.0f }, 10.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 36.0f, 26.0f, 0.0f }, 15.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { -36.0f, 26.0f, 0.0f }, 15.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 25.0f, -35.0f }, 18.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 26.0f, 0.0f }, 24.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on
static f32 pulse_color_start[3] = { 0.0f, 178.0f, 255.0f };
static f32 pulse_color_end[3] = { 255.0f, 0.0f, 0.0f };
static s32 pulse_speeds[2] = { 0x300, 0x2000 };
static BreakUpParamRow death_breakup_params = { 20, 0.06f, 3.0f, 0.9f, 0.2f, 0.55f, 0.8f };
static BreakUpParamRow part_breakup_params = { 20, 0.06f, 1.5f, 0.9f, 0.12f, 0.55f, 0.5f };
static s16 part_breakup_node_ids[5] = { 2, 0x12, 0x32, 0x22, 0x29 };

static inline f32 max_f32(f32 a, f32 b) {
    return (a > b) ? a : b;
}

static inline f32 min_f32(f32 a, f32 b) {
    return (a < b) ? a : b;
}

static inline s32 max_s32(s32 a, s32 b) {
    return (a > b) ? a : b;
}

static inline s32 min_s32(s32 a, s32 b) {
    return (a < b) ? a : b;
}

static u8 lbl_804FF008[40];
static s16 wave_delays[3];
static TBreakUpMdlData *breakup_models[5];
static NJS_OBJECT *breakup_flags_a[32];
static NJS_OBJECT *breakup_flags_b[16];
static NJS_OBJECT *breakup_flags_c[16];
static NJS_OBJECT *breakup_flags_d[16];
static NJS_OBJECT *chain_nodes_a[5];
static NJS_OBJECT *chain_nodes_b[5];

static player_stats *boss_stat_handle;
static AttackParams *shared_handler_b;
static ActorParamBlock *object_handle;
VoloptP02Params *volopt_p02_params;
static s32 *part_params;
BmlResource *volopt_p02_resources;
static TBreakUpMdlData *breakup_model;
static NJS_OBJECT *model_node_44;
static NJS_OBJECT *model_node_39;
static NJS_OBJECT *model_node_27;
static NJS_OBJECT *model_node_3c;
static NJS_OBJECT *model_node_3f;
static u8 *node_44_color;
static u8 *node_27_color;
static u8 *node_3f_color;

void VoloptPartsMessage::init() {
    header.subcommand = SUBCMD_6x18_VOL_OPT2_BOSS_ACTIONS;
    header.size = 3;
}

void VoloptPartsMessage::send() {
    swap();
    send_subcommand(this);
}

void VoloptPartsMessage::swap() {
    s32 i;
    ((G_ClientIDHeader *)&header)->bswap();
    for (i = 0; i < ARRAY_COUNT(part_hp); i++) {
        bswap_16((u16 *)&part_hp[i]);
    }
}

void VoloptPhase2Message::init() {
    header.subcommand = SUBCMD_6x85_VOL_OPT_PHASE2_BOSS_ACTIONS;
    header.size = 5;
}

void VoloptPhase2Message::send() {
    swap();
    send_subcommand(this);
}

s32 TObjVoloptCage::get_int_param(s32 index) {
    return volopt_cage_params->int_params[index];
}

void TBoss3VoloptP02::load_params_from_table(s32 index) {
    model = volopt_p02_resources->models[index].model;
    texlist = volopt_p02_resources->models[index].texlist;
}

f32 TBoss3VoloptP02::get_float_param(s32 index) {
    return volopt_p02_params->float_params[index];
}

s32 TBoss3VoloptP02::get_int_param(s32 index) {
    return volopt_p02_params->int_params[index];
}

TBoss3VoloptP02::TBoss3VoloptP02(TObject *parent, EnemyPlacement *set_data) : TObjEnemyCustom(parent) {
    apply_set_data(set_data);
    init_params();
}

void TBoss3VoloptP02::init_params() {
    s32 i;
    m_name = TBoss3VoloptP02_name;
    motion_list = volopt_p02_resources->motions;
    action_table = action_entries;
    set_action_table(action_table);
    init_collision_body_parts(this, collision_bodies, 5);
    variant = 0;
    movementParameters = &movement_params;
    recalc_combat_stats(boss_stat_handle, shared_handler_b, object_handle, 1.0f, 1.0f);
    this->requested_action = 0;
    set_animation(this->requested_action);
    set_requested_action(this->requested_action);
    hp = hpmax;
    tp = tpmax;
    referenceHp = hp;
    set_param(RT_INDEX_VOL_OPT);
    update_prev_position();
    register_by_id();
    load_params_from_table(19);
    for (i = 0; i < ARRAY_COUNT(arc_lines); i++) {
        arc_lines[i] = NULL;
    }
    for (s32 j = 0; j < ARRAY_COUNT(ring_lines); j++) {
        ring_lines[j] = NULL;
    }
    this->motion_flags &= ~MOTION_NO_BLEND;
    reset_visual_state();
    volopt_p02_id = entity_id;
    heal_emitter = NULL;
    emitter = NULL;
    add_target_attributes(TARGET_ATTRIBUTE_MACHINE);
    if (part_params[6] > 0) {
        for (i = 0; i < ARRAY_COUNT(part_hp); i++) {
            part_hp[i] = part_params[6 + i];
            part_hp_max[i] = part_hp[i];
        }
        behavior_flags |= VOLOPT_P02_HAS_PART_HP;
    }
    set_actor_flags(0x8000);
    wave_delays[2] = 0;
    wave_delays[1] = 0;
    wave_delays[0] = 0;
    clear_lobby_object_state();
}

TBoss3VoloptP02::~TBoss3VoloptP02() {
    free_collision_body_parts(this);
    if (heal_emitter != NULL) {
        heal_emitter->queue_destruction();
    }
    if (emitter != NULL) {
        emitter->queue_destruction();
    }
    destroy_children();
    destroy_sub_objects();
}

void *TBoss3VoloptP02::create(EnemyPlacement *set_data) {
    return new TBoss3VoloptP02(tl_04, set_data);
}

void TBoss3VoloptP02::load_resources() {
    TBreakUpMdlData *model;
    NJS_OBJECT *nodes[5];
    NJS_OBJECT *parts[5];
    s32 i;
    s32 j;
    s32 n;

    volopt_p02_resources = boss3_volopt_resources;
    model = new TBreakUpMdlData(volopt_p02_resources->models[19].model);
    breakup_model = model;
    NJS_OBJECT *const root = volopt_p02_resources->models[20].model;
    find_model_node(root, 0x44)->evalflags |= NJD_EVAL_HIDE;
    find_model_node(root, 0x39)->evalflags |= NJD_EVAL_HIDE;
    find_model_node(root, 0x27)->evalflags |= NJD_EVAL_HIDE;
    find_model_node(root, 0x3C)->evalflags |= NJD_EVAL_HIDE;
    find_model_node(root, 0x3F)->evalflags |= NJD_EVAL_HIDE;
    for (i = 0; i < ARRAY_COUNT(part_breakup_node_ids); i++) {
        nodes[i] = find_model_node(root, part_breakup_node_ids[i]);
    }
    for (j = 0; j < ARRAY_COUNT(breakup_models); j++) {
        nodes[j]->sibling = NULL;
        model = new TBreakUpMdlData(nodes[j]);
        breakup_models[j] = model;
    }
    NJS_OBJECT *const render_root = volopt_p02_resources->models[19].model;
    for (i = 0; i < ARRAY_COUNT(part_breakup_node_ids); i++) {
        parts[i] = find_model_node(render_root, part_breakup_node_ids[i]);
    }
    n = collect_visible_nodes(parts[0], breakup_flags_a);
    collect_visible_nodes(parts[1], &breakup_flags_a[n]);
    n = collect_visible_nodes(parts[2], breakup_flags_b);
    breakup_flags_b[n] = find_model_node(render_root, 0x3B);
    breakup_flags_b[n + 1] = find_model_node(render_root, 0x3C);
    breakup_flags_b[n + 2] = NULL;
    n = collect_visible_nodes(parts[3], breakup_flags_c);
    breakup_flags_c[n] = find_model_node(render_root, 0x3A);
    breakup_flags_c[n + 1] = NULL;
    collect_visible_nodes(parts[4], breakup_flags_d);
    model_node_44 = find_model_node(render_root, 0x44);
    model_node_39 = find_model_node(render_root, 0x39);
    model_node_27 = find_model_node(render_root, 0x27);
    model_node_3c = find_model_node(render_root, 0x3C);
    model_node_3f = find_model_node(render_root, 0x3F);
    for (j = 0; j < ARRAY_COUNT(chain_nodes_a); j++) {
        chain_nodes_a[j] = find_model_node(render_root, chain_node_ids_a[j]);
    }
    for (j = 0; j < ARRAY_COUNT(chain_nodes_b); j++) {
        chain_nodes_b[j] = find_model_node(render_root, chain_node_ids_b[j]);
    }
    node_44_color = reinterpret_cast<u8 *>(model_node_44->chunk_model->polygon_list);
    node_27_color = reinterpret_cast<u8 *>(model_node_27->chunk_model->polygon_list);
    node_3f_color = reinterpret_cast<u8 *>(model_node_3f->chunk_model->polygon_list);
    boss_stat_handle = register_boss(37);
    shared_handler_b = dispatch_shared_handler_b(37);
    object_handle = register_object(37);
    volopt_p02_params = (VoloptP02Params *)dispatch_shared_handler_a(37);
    part_params = (s32 *)dispatch_shared_handler_a(42);
}

void TBoss3VoloptP02::free_resources() {
    s32 i;
    delete breakup_model;
    breakup_model = NULL;
    for (i = 0; i < ARRAY_COUNT(breakup_models); i++) {
        delete breakup_models[i];
        breakup_models[i] = NULL;
    }
}

void TBoss3VoloptP02::run_task() {
    f32 wave;
    s32 previous;
    wave = sin_table_lookup(pulse_angle);
    node_44_color[6] = (s8)fabs_float(wave * pulse_color[0]);
    node_44_color[5] = (s8)fabs_float(wave * pulse_color[1]);
    node_44_color[4] = (s8)fabs_float(wave * pulse_color[2]);
    pulse_angle += pulse_speed;
    if (check_demo_mode() != 1) {
        if (is_actor_dead()) {
            run_death_reaction();
        } else if (was_hit()) {
            if (TBoss3Volopt::is_v2_mode()) {
                distribute_part_damage();
                actorFlags &= ~ACTOR_FLAG_HIT;
                position.y = 0.0f;
            } else {
                run_hit_reaction();
            }
        }
        if (test_actor_flags(ACTOR_FLAG_ACTION_HOLD)) {
            if (this->add_status_effect_timer(STATUS_SLOT_ACTION_HOLD, -1) <= 0) {
                status_effects[STATUS_SLOT_ACTION_HOLD].clear();
                clear_actor_flags(ACTOR_FLAG_ACTION_HOLD);
            }
        } else {
            if (mode != next_action) {
                previous = state;
                if (previous != ENEMY_CUSTOM_STATE_LEAVE) {
                    saved_state = previous;
                    state = ENEMY_CUSTOM_STATE_LEAVE;
                    run_state();
                }
                previous_action = mode;
                mode = next_action;
                state = ENEMY_CUSTOM_STATE_ENTER;
            }
            run_state();
            update_prev_position();
            copy_position();
            submit_cursor_candidate(this, -1);
            minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
            fade.update();
            clear_all_status_effects();
        }
    }
}

void TBoss3VoloptP02::run_state() {
    switch (mode) {
    case VOLOPT_P02_MODE_IDLE:
        update_idle();
        return;
    case VOLOPT_P02_MODE_MOVE:
        dispatch_state();
        return;
    case VOLOPT_P02_MODE_ATTACK:
        update_attack();
        return;
    case VOLOPT_P02_MODE_HIT:
        update_state();
        return;
    case VOLOPT_P02_MODE_DEATH:
        update_death_sequence();
        return;
    case VOLOPT_P02_MODE_FRONT_ATTACK:
        update_front_attack();
        return;
    case VOLOPT_P02_MODE_BACK_ATTACK:
        update_back_attack();
        return;
    case VOLOPT_P02_MODE_PILLAR_HEAL:
        update_pillar_heal_state();
        return;
    case VOLOPT_P02_MODE_FADE:
        update_fade_state();
        return;
    case VOLOPT_P02_MODE_RING_ATTACK:
        update_ring_attack();
        return;
    case VOLOPT_P02_MODE_MISS:
        return;
    case 6:
        return;
    case 8:
        return;
    }
}

void TBoss3VoloptP02::render() {
    if (!(actorFlags & ACTOR_FLAG_HIDDEN) && (this->update_object_view_visibility(400.0f, 40.0f) != 0)) {
        if (fade.updateFromCamera(&body_center) != 0) {
            fade.set_flags_and_apply_damage_color();
        }
        set_texture_list(texlist);
        select_actor_lighting(this);
        toggle_particle_effect();
        push_matrix();
        model_render_flags &= ~0x400;
        post_translate_matrix(&position.x);
        rotate_matrix_y(0, rotation.y);
        if (check_demo_mode() == 1) {
            draw_chunk_object(model);
        } else {
            draw();
        }
        pop_matrix();
        restore_scene_lighting();
        end_effect_render();
        fade.clear_flag_and_notify();
    }
}

void TBoss3VoloptP02::set_action(u16 target_id) {
    if (!test_actor_flags(ACTOR_FLAG_DEAD) && !(behavior_flags & VOLOPT_P02_PART_B_BROKEN) &&
        (mode != VOLOPT_P02_MODE_ATTACK)) {
        check_and_notify();
        targetId = target_id;
        behavior_flags &= ~1;
        run_attack_action();
    }
}

void TBoss3VoloptP02::check_and_trigger() {
    if (!test_actor_flags(ACTOR_FLAG_DEAD) && !(behavior_flags & VOLOPT_P02_PART_C_BROKEN)) {
        check_and_notify();
        behavior_flags &= ~1;
        this->update_if_active(VOLOPT_P02_MODE_PILLAR_HEAL);
    }
}

void TBoss3VoloptP02::set_motion(u16 target_id) {
    if (!test_actor_flags(ACTOR_FLAG_DEAD) && !(behavior_flags & VOLOPT_P02_PART_A_BROKEN) &&
        (mode != VOLOPT_P02_MODE_FRONT_ATTACK)) {
        targetId = target_id;
        behavior_flags &= ~1;
        this->update_if_active(VOLOPT_P02_MODE_FRONT_ATTACK);
    }
}

void TBoss3VoloptP02::set_action_wait(u16 target_id) {
    if (!test_actor_flags(ACTOR_FLAG_DEAD) && !(behavior_flags & VOLOPT_P02_PART_D_BROKEN) &&
        (mode != VOLOPT_P02_MODE_BACK_ATTACK)) {
        check_and_notify();
        if (target_id != NO_ENTITY_ID) {
            targetId = target_id;
            behavior_flags &= ~1;
            this->update_if_active(VOLOPT_P02_MODE_BACK_ATTACK);
        }
    }
}

void TBoss3VoloptP02::dispatch_state() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        run_idle_action();
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    }
}

void TBoss3VoloptP02::update_state() {
    s32 remaining;
    s32 next;
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        hit_timer = 6;
        distribute_part_damage();
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        position.y = 0.75f * sin_table_lookup(hit_timer * 0x3000);
        remaining = hit_timer - 1;
        hit_timer = remaining;
        if (remaining <= 0) {
            actorFlags &= ~ACTOR_FLAG_HIT;
            behavior_flags &= ~1;
            next = previous_action;
            next_action = next;
            mode = next;
            state = saved_state;
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        position.y = 0.0f;
        break;
    }
}

void TBoss3VoloptP02::update_idle() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        actorFlags &= ~ACTOR_FLAG_UNTARGETABLE;
        this->requested_action = 0;
        reset_visual_state();
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        advance_animation();
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    }
}

#pragma push
#pragma opt_common_subs off

void TBoss3VoloptP02::update_attack() {
    Vec pos;
    Vec out;
    s32 i;
    if (behavior_flags & VOLOPT_P02_PART_B_BROKEN) {
        next_action = VOLOPT_P02_MODE_IDLE;
    }
    target = get_player_by_client_id(targetId);
    switch ((s32)state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        this->requested_action = 0;
        cycle_count = 0;
    case VOLOPT_P02_ATTACK_STEP_START_CYCLE:
        timer = 90;
        state = VOLOPT_P02_ATTACK_STEP_AIM;
        push_players_out_of_radius();
    case VOLOPT_P02_ATTACK_STEP_AIM:
        if (target == 0) {
            run_idle_action();
            break;
        }
        play_persistent_sound(0x4003C616, this, &position, 0, 0);
        turn_toward_point(&target->position, 1382, -ANGLE_DEGREES(90));
        play_persistent_sound(0x4003A60E, this, &position, 0, 0);
        advance_animation();
        render_anim_model_at_pos();
        get_anim_node_position(60, &line_origin);
        if (--timer <= 0) {
            this->requested_action = 2;
            play_sound_effect(0x4003A817, &position, 0, 0);
            state = VOLOPT_P02_ATTACK_STEP_WIND_UP;
        }
        collect_targets_in_arc();
        rebuild_parts();
        break;
    case VOLOPT_P02_ATTACK_STEP_WIND_UP:
        if (target == 0) {
            run_idle_action();
            break;
        }
        play_persistent_sound(0x4003C616, this, &position, 0, 0);
        turn_toward_point(&target->position, 1382, -ANGLE_DEGREES(90));
        play_persistent_sound(0x4003A60E, this, &position, 0, 0);
        advance_animation();
        render_anim_model_at_pos();
        get_anim_node_position(60, &line_origin);
        if (this->frame >= 33.0f) {
            render_anim_model_at_pos();
            get_anim_node_position(57, &pos);
            emitter = (TObject *)create_particle_emitter(&pos, 416);
            timer = 30;
            state = VOLOPT_P02_ATTACK_STEP_CHARGE;
        }
        collect_targets_in_arc();
        rebuild_parts();
        if (is_passing_frame(15.0f)) {
            play_sound_effect(0x4003A818, &position, 0, 0);
        }
        break;
    case VOLOPT_P02_ATTACK_STEP_CHARGE:
        if (target == 0) {
            run_idle_action();
            break;
        }
        turn_toward_point(&target->position, 1382, -ANGLE_DEGREES(90));
        play_persistent_sound(0x4003C616, this, &position, 0, 0);
        render_anim_model_at_pos();
        get_anim_node_position(60, &line_origin);
        push_matrix_from(identity_matrix);
        {
            Vec v = { 38.0f, 31.0f, 0.0f };
            rotate_matrix_y(0, rotation.y);
            matrix_mult_vec(0, &v, &out);
        }
        vec3_add_to(&out, &position);
        pop_matrix();
        if (emitter != NULL) {
            ((TParticleCtrl *)emitter)->set_position(&out);
        }
        play_persistent_sound(0x4003AD1A, this, &position, 0, 0);
        if (--timer <= 0) {
            if (emitter != NULL) {
                emitter->queue_destruction();
                emitter = NULL;
            }
            wave_index = 0;
            state = VOLOPT_P02_ATTACK_STEP_SPAWN_PILLARS;
        }
        collect_targets_in_arc();
        rebuild_parts();
        break;
    case VOLOPT_P02_ATTACK_STEP_SPAWN_PILLARS:
        if (target == 0) {
            run_idle_action();
            break;
        }
        timer = TBoss3VoloptP02::get_int_param(5);
        collect_targets_in_arc();
        for (i = 0; i < arc_target_count; i++) {
            new TObjVoloptPillar(&arc_target_positions[i], this);
        }
        play_sound_effect(0x4003B722, &position, 0, 0);
        state = VOLOPT_P02_ATTACK_STEP_PILLARS;
        push_players_out_of_radius();
    case VOLOPT_P02_ATTACK_STEP_PILLARS:
        play_persistent_sound(0x4003C616, this, &position, 0, 0);
        if (--timer <= 0) {
            destroy_children();
            if (TBoss3Volopt::is_v2_mode()) {
                timer = wave_delays[wave_index];
            } else {
                timer = 20;
            }
            state = VOLOPT_P02_ATTACK_STEP_WAVE_DELAY;
        }
        break;
    case VOLOPT_P02_ATTACK_STEP_WAVE_DELAY:
        if (--timer <= 0) {
            if (TBoss3Volopt::is_v2_mode()) {
                timer = 0;
            } else {
                timer = 5;
            }
            this->requested_action = 0;
            state = VOLOPT_P02_ATTACK_STEP_NEXT_WAVE;
            play_sound_effect(0x4003A817, &position, 0, 0);
        }
        break;
    case VOLOPT_P02_ATTACK_STEP_NEXT_WAVE:
        advance_animation();
        if (--timer <= 0) {
            if (++wave_index < 3) {
                state = VOLOPT_P02_ATTACK_STEP_SPAWN_PILLARS;
            } else if (++cycle_count < 2) {
                state = VOLOPT_P02_ATTACK_STEP_START_CYCLE;
            } else {
                run_idle_action();
            }
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        destroy_children();
        if (emitter != NULL) {
            emitter->queue_destruction();
            emitter = NULL;
        }
        break;
    }
}

#pragma pop

void TBoss3VoloptP02::update_front_attack() {
    s32 duration;
    s32 i;

    if (behavior_flags & VOLOPT_P02_PART_A_BROKEN) {
        next_action = VOLOPT_P02_MODE_IDLE;
    }
    duration = max_s32(TBoss3VoloptP02::get_int_param(4) + 120, 10);
    target = get_player_by_client_id(targetId);
    switch ((s32)state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        this->requested_action = 0;
        behavior_flags &= ~(VOLOPT_P02_CAGE_SHOT_IN_FLIGHT | VOLOPT_P02_CAGE_CREATED);
        for (i = 0; i < ARRAY_COUNT(chain_nodes_a); i++) {
            chain_nodes_a[i]->evalflags |= NJD_EVAL_HIDE;
            chain_nodes_b[i]->evalflags |= NJD_EVAL_HIDE;
        }
        {
            TObject *cage = (TObject *)find_entity_by_id(volopt_cage_id);
            if (cage != NULL) {
                cage->queue_destruction();
            }
        }
        state = VOLOPT_P02_FRONT_ATTACK_STEP_TURN;
    case VOLOPT_P02_FRONT_ATTACK_STEP_TURN:
        if (target != NULL) {
            s32 turn;
            advance_animation();
            push_players_out_of_radius();
            turn = turn_toward_point(&target->position, 1382, 0);
            play_persistent_sound(0x4003A60E, this, &position, 0, 0);
            if ((turn < 0 ? -turn : turn) <= 1382) {
                timer = 45;
                emitter = (TObject *)create_particle_emitter(&position, 287);
                state = VOLOPT_P02_FRONT_ATTACK_STEP_CHARGE_SHOT;
            }
        }
        break;
    case VOLOPT_P02_FRONT_ATTACK_STEP_CHARGE_SHOT: {
        Vec v = { 0.0f, 30.0f, 35.0f };
        push_matrix_from(identity_matrix);
        post_translate_matrix(&position.x);
        rotate_matrix_y(0, rotation.y);
        matrix_mult_vec(0, &v, &v);
        pop_matrix();
        if (emitter != NULL) {
            ((TParticleCtrl *)emitter)->set_position(&v);
        }
        if (--timer <= 0) {
            if (emitter != NULL) {
                emitter->queue_destruction();
                emitter = NULL;
            }
            new TBoss3VoloptCageShot(this, &v, targetId);
            behavior_flags |= VOLOPT_P02_CAGE_SHOT_IN_FLIGHT;
            this->requested_action = 6;
            state = VOLOPT_P02_FRONT_ATTACK_STEP_WAIT_SHOT;
            play_sound_effect(0x4003A81C, &position, 0, 0);
        }
        break;
    }
    case VOLOPT_P02_FRONT_ATTACK_STEP_WAIT_SHOT:
        if (!(behavior_flags & VOLOPT_P02_CAGE_SHOT_IN_FLIGHT)) {
            if (behavior_flags & VOLOPT_P02_CAGE_CREATED) {
                state = VOLOPT_P02_FRONT_ATTACK_STEP_WIND_UP;
                play_sound_effect(0x4003A80B, &position, 0, 0);
            } else {
                run_idle_action();
            }
        }
        break;
    case VOLOPT_P02_FRONT_ATTACK_STEP_WIND_UP:
        advance_animation();
        if (this->frame >= 30.0f) {
            timer = duration;
            state = VOLOPT_P02_FRONT_ATTACK_STEP_SHOW_CHAINS;
        }
        break;
    case VOLOPT_P02_FRONT_ATTACK_STEP_SHOW_CHAINS: {
        f32 blend;
        f32 inverse;
        turn_toward_point(&target->position, 1382, 0);
        play_persistent_sound(0x4003A30C, this, &position, 0, 0);
        for (i = 0; i < ARRAY_COUNT(chain_nodes_a); i++) {
            if (timer < (duration / 6) * (5 - i)) {
                chain_nodes_a[i]->evalflags &= ~NJD_EVAL_HIDE;
                chain_nodes_b[i]->evalflags &= ~NJD_EVAL_HIDE;
            } else {
                chain_nodes_a[i]->evalflags |= NJD_EVAL_HIDE;
                chain_nodes_b[i]->evalflags |= NJD_EVAL_HIDE;
            }
        }
        blend = __fnmsubs((f32)timer, 1.5f / (f32)duration, 1.5f);
        blend = blend < 1.0f ? blend : 1.0f;
        inverse = 1.0f - blend;
        for (i = 0; i < ARRAY_COUNT(pulse_color); i++) {
            pulse_color[i] = __fmadds(inverse, pulse_color_start[i], blend * pulse_color_end[i]);
        }
        pulse_speed = (s32)__fmadds(inverse, (f32)pulse_speeds[0], blend * (f32)pulse_speeds[1]);
        if (--timer <= 0) {
            Vec v = { 0.0f, 30.0f, 35.0f };
            push_matrix_from(identity_matrix);
            post_translate_matrix(&position.x);
            rotate_matrix_y(0, rotation.y);
            matrix_mult_vec(0, &v, &v);
            pop_matrix();
            emitter = (TObject *)create_particle_emitter(&v, 287);
            timer = 15;
            state = VOLOPT_P02_FRONT_ATTACK_STEP_CHARGE_SWEEP;
        }
        break;
    }
    case VOLOPT_P02_FRONT_ATTACK_STEP_CHARGE_SWEEP:
        play_persistent_sound(0x4003A81B, this, &position, 0, 0);
        if (--timer <= 0) {
            TObjEnemy *cage;
            if (emitter != NULL) {
                emitter->queue_destruction();
                emitter = NULL;
            }
            cage = (TObjEnemy *)find_entity_by_id(volopt_cage_id);
            if (cage != NULL) {
                ((TObjVoloptCage *)cage)->damage_caged_player();
                timer = 30;
                state = VOLOPT_P02_FRONT_ATTACK_STEP_SWEEP;
                render_anim_model_at_pos();
                for (i = 0; i < ARRAY_COUNT(chain_node_ids); i++) {
                    s32 dir = i < 5 ? 1 : -1;
                    get_anim_node_position(chain_node_ids[i], &chain_positions[i]);
                    new TBoss3VoloptSweepLine(&chain_positions[i], &cage->body_center, dir, timer);
                }
                play_sound_effect(0x4003B20D, &position, -10, 0);
            } else {
                state = VOLOPT_P02_FRONT_ATTACK_STEP_RECOVER;
            }
        }
        break;
    case VOLOPT_P02_FRONT_ATTACK_STEP_SWEEP:
        render_anim_model_at_pos();
        for (s32 j = 0; j < ARRAY_COUNT(chain_node_ids); j++) {
            get_anim_node_position(chain_node_ids[j], &chain_positions[j]);
        }
        if (--timer <= 0) {
            state = VOLOPT_P02_FRONT_ATTACK_STEP_RECOVER;
        }
        break;
    case VOLOPT_P02_FRONT_ATTACK_STEP_RECOVER:
        advance_animation();
        if (this->action_flags != 4) {
            run_idle_action();
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        if (emitter != NULL) {
            emitter->queue_destruction();
            emitter = NULL;
        }
        break;
    }
}

void TBoss3VoloptP02::check_and_notify() {
    TObjVoloptCage *cage = (TObjVoloptCage *)find_entity_by_id(volopt_cage_id);
    if (cage != NULL) {
        cage->damage_caged_player();
    }
}

#pragma push
#pragma opt_loop_invariants off

void TBoss3VoloptP02::update_back_attack() {
    s32 n;
    s32 i;

    if (behavior_flags & VOLOPT_P02_PART_D_BROKEN) {
        next_action = VOLOPT_P02_MODE_IDLE;
    }
    target = get_player_by_client_id(targetId);
    switch ((s32)state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        timer = 60;
        volley_count = 0;
        state = VOLOPT_P02_BACK_ATTACK_STEP_TURN;
    case VOLOPT_P02_BACK_ATTACK_STEP_TURN:
        if (target != NULL) {
            Vec v = *&target->position;
            subtract_vector(&v, &position);
            rotation.y = approach_angle_limited(
                rotation.y, (s32)(RADIANS_TO_ANGLE * atan2_float(v.x, v.z)) + ANGLE_DEGREES(180), 1382);
        }
        if (--timer <= 0) {
            this->requested_action = 7;
            advance_animation();
            state = VOLOPT_P02_BACK_ATTACK_STEP_WIND_UP;
        }
        push_players_out_of_radius();
        break;
    case VOLOPT_P02_BACK_ATTACK_STEP_WIND_UP:
        advance_animation();
        if (is_passing_frame(15.0f)) {
            play_sound_effect(0x4003A811, &position, 0, 0);
        }
        if (this->frame >= 22.0f) {
            timer = 10;
            state = VOLOPT_P02_BACK_ATTACK_STEP_WAIT_FIRST_VOLLEY;
        }
        break;
    case VOLOPT_P02_BACK_ATTACK_STEP_WAIT_FIRST_VOLLEY:
        if (--timer <= 0) {
            state = VOLOPT_P02_BACK_ATTACK_STEP_FIRE;
        }
        break;
    case VOLOPT_P02_BACK_ATTACK_STEP_FIRE: {
        Vec pos;
        s16 count;
        volley_count++;
        render_anim_model_at_pos();
        collect_targets_in_front();
        for (i = 0; i < (count = front_target_count); i++) {
            get_anim_node_position(volley_node_ids[i], &pos);
            new TBoss3VoloptMissile(this, &pos, rotation.y + ANGLE_DEGREES(180), front_target_ids[i]);
        }
        if (count > 0) {
            play_sound_effect(0x4003AD13, &position, 0, 0);
        }
        timer = 15;
        state = VOLOPT_P02_BACK_ATTACK_STEP_WAIT_NEXT_VOLLEY;
    }
    case VOLOPT_P02_BACK_ATTACK_STEP_WAIT_NEXT_VOLLEY:
        if (--timer <= 0) {
            s32 ph = get_main_phase();
            n = 4;
            if (ph == MAIN_PHASE_ONLINE) {
                n = 2;
            }
            if (volley_count < n) {
                state = VOLOPT_P02_BACK_ATTACK_STEP_FIRE;
            } else {
                state = VOLOPT_P02_BACK_ATTACK_STEP_RECOVER;
                play_sound_effect(0x4003A312, &position, 0, 0);
            }
        }
        break;
    case VOLOPT_P02_BACK_ATTACK_STEP_RECOVER:
        advance_animation();
        if (is_passing_frame(35.0f)) {
            play_sound_effect(0x4003A312, &position, 0, 0);
        }
        if (this->action_flags != 4) {
            run_idle_action();
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    }
}

#pragma pop

void TBoss3VoloptP02::update_pillar_heal_state() {
    if (behavior_flags & VOLOPT_P02_PART_C_BROKEN) {
        next_action = VOLOPT_P02_MODE_IDLE;
    }
    switch ((s32)state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        this->requested_action = 5;
        state = VOLOPT_P02_PILLAR_HEAL_STEP_WIND_UP;
        push_players_out_of_radius();
        play_sound_effect(0x4003A817, &position, 0, 0);
        break;
    case VOLOPT_P02_PILLAR_HEAL_STEP_WIND_UP: {
        f32 f;
        f32 t;
        advance_animation();
        if (is_passing_frame(20.0f)) {
            play_sound_effect(0x4003A80B, &position, 0, 0);
        }
        t = 0.083333336f * (this->frame - 18.0f);
        f = min_f32(max_f32(t, 0.0f), 1.0f);
        node_27_color[7] = (s8)(255.0f * f);
        if (this->frame >= 38.0f) {
            Vec out;
            push_matrix_from(identity_matrix);
            Vec v = { -38.0f, 31.0f, 0.0f };
            rotate_matrix_y(0, rotation.y);
            matrix_mult_vec(0, &v, &out);
            vec3_add_to(&out, &position);
            pop_matrix();
            heal_emitter = (TObject *)create_particle_emitter(&out, 417);
            timer = 30;
            state = VOLOPT_P02_PILLAR_HEAL_STEP_CHARGE;
        }
        break;
    }
    case VOLOPT_P02_PILLAR_HEAL_STEP_CHARGE: {
        play_sound_effect(0x4003A819, &position, 0, 0);
        if (--timer <= 0) {
            s32 n;
            if (heal_emitter != NULL) {
                heal_emitter->queue_destruction();
                heal_emitter = NULL;
            }
            n = TBoss3VoloptP02::get_int_param(3) / 5;
            create_boss_health_font(&body_center, (s32)(0xFF00FF00), 30, "HP", n);
            hp = min_s32(hp + n, hpmax);
            for (s32 i = 0; i < ARRAY_COUNT(part_hp); i++) {
                if (part_hp[i] > 0) {
                    s32 v = part_hp[i] + n;
                    s32 lim = part_hp_max[i];
                    if (v < lim) {
                        lim = v;
                    }
                    part_hp[i] = lim;
                }
            }
            timer = 60;
            hp = min_s32(hp + 10, hpmax);
            heal_emitter = (TObject *)create_particle_emitter(&position, 418);
            state = VOLOPT_P02_PILLAR_HEAL_STEP_HEAL;
            play_sound_effect(0x4002AB0E, &position, 0, 0);
        }
        break;
    }
    case VOLOPT_P02_PILLAR_HEAL_STEP_HEAL: {
        if (--timer <= 0) {
            if (heal_emitter != NULL) {
                heal_emitter->queue_destruction();
                heal_emitter = NULL;
            }
            state = VOLOPT_P02_PILLAR_HEAL_STEP_RECOVER;
            play_sound_effect(0x4003A817, &position, 0, 0);
        }
        break;
    }
    case VOLOPT_P02_PILLAR_HEAL_STEP_RECOVER:
        advance_animation();
        if (this->action_flags != 4U) {
            run_idle_action();
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        if (heal_emitter != NULL) {
            heal_emitter->queue_destruction();
            heal_emitter = NULL;
        }
        break;
    }
}

void TBoss3VoloptP02::update_fade_state() {
    f32 frame;
    s8 alpha;
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        actorFlags |= ACTOR_FLAG_UNTARGETABLE;
        this->requested_action = 8;
        state = 2;
    case 2:
        advance_animation();
        frame = this->frame;
        alpha = 0;
        if (frame >= 20.0f) {
            alpha = (s8)(13.421053f * (frame - 20.0f));
        }
        node_44_color[7] = alpha;
        node_3f_color[7] = alpha;
        pulse_angle = ANGLE_DEGREES(90);
        position.y = 25.0f * __fnmsubs(0.025641026f, this->frame, 1.0f);
        if (this->frame >= 38.0f) {
            position.y = 0.0f;
            behavior_flags &= ~1;
            run_idle_action();
            break;
        }
    case 1:
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        actorFlags &= ~ACTOR_FLAG_UNTARGETABLE;
        break;
    }
}

void TBoss3VoloptP02::update_death_sequence() {
    CameraPlayback cam;
    switch ((s32)state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        destroy_children();
        this->requested_action = 0;
        advance_animation();
        timer = 60;
        start_camera_shake(180, 0.04f);
        state = VOLOPT_P02_DEATH_STEP_START_CAMERA;
        TBoss3Volopt::start_rumble();
        break;
    case VOLOPT_P02_DEATH_STEP_START_CAMERA:
        cam.index = 1;
        cam.bank = 2;
        cam.flags = 0;
        cam.frame = 0.0f;
        cam.frame_step = 1.0f;
        activate_camera_mode(CAMERA_MODE_SCRIPTED);
        cam.play(0x160A);
        rotation.y = 0;
        set_scripted_camera_origin(&boss3_volopt_spawn_pos, &boss3_volopt_spawn_pos, &rotation);
        TObjPlayer::freeze_all_players();
        TWindowCtrl::suppress_all_slots();
        state = VOLOPT_P02_DEATH_STEP_PLAY_CAMERA;
        break;
    case VOLOPT_P02_DEATH_STEP_PLAY_CAMERA:
        timer--;
        if ((get_scripted_camera_playback()->flags & CameraPlayback::FLAG_DONE) || timer < 0) {
            restore_player_cameras();
            TWindowCtrl::unsuppress_all_slots();
            release_players_from_cutscene();
            model_node_3f->evalflags |= NJD_EVAL_HIDE;
            model_node_44->evalflags |= NJD_EVAL_HIDE;
            this->requested_action = 4;
            state = VOLOPT_P02_DEATH_STEP_RISE;
        }
        spawn_ambient_particles();
        break;
    case VOLOPT_P02_DEATH_STEP_RISE:
        advance_animation();
        spawn_ambient_particles();
        position.y = 0.5319149f * this->frame;
        if (this->frame >= 47.0f) {
            create_breakup_mdl(breakup_model, &death_breakup_params, texlist, &body_center, rotation.y);
            trigger_dell_biter_events(&body_center);
            refresh_lobby_state();
            volopt_death_active = 1;
            if (TBoss3Volopt::is_death_active()) {
                send_entity_set_flags();
            }
            TBoss3Volopt::update_phase();
            TBoss3Volopt::stop_rumble();
            state = VOLOPT_P02_DEATH_STEP_DESTROY;
            timer = 16;
        }
        break;
    case VOLOPT_P02_DEATH_STEP_DESTROY:
        if (!(timer & 3)) {
            play_sound_effect(0x4003A80F, &position, 0, 1);
        }
        if (--timer <= 0) {
            release_players_from_cutscene();
            queue_destruction();
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        return;
    }
    play_persistent_sound(0x4003AD21, this, NULL, 0, 0);
}

#pragma fp_contract on

void TBoss3VoloptP02::spawn_ambient_particles() {
    Vec pos;
    f32 radius;
    s32 angle;
    if (actor_frame_tick & 1) {
        radius = FUSED_MUL_ADD(10.0f, (1.0f / 32768.0f) * (f32)rand(), 35.0f);
        angle = (s32)(DEGREES_TO_ANGLE * (360.0f * ((1.0f / 32768.0f) * (f32)rand())));
        pos.x = __fmadds(radius, cos_table_lookup(angle), position.x);
        pos.y = FUSED_MUL_ADD(30.0f, (1.0f / 32768.0f) * (f32)rand(), 20.0f);
        pos.z = __fmadds(radius, sin_table_lookup(angle), position.z);
        spawn_particle_effect(&pos, 251);
    }
    play_persistent_sound(0x4003AD21, this, &position, 0, 0);
}

#pragma fp_contract reset

void TBoss3Volopt::create_cage(u16 target_id) {
    targetId = target_id;
    target = get_player_by_client_id(targetId);
    if (target != 0) {
        new TObjVoloptCage(this, target_id, volopt_cage_id, volopt_cage_group);
        behavior_flags |= VOLOPT_P02_CAGE_CREATED;
    }
}

void TBoss3VoloptP02::reset_visual_state() {
    pulse_speed = pulse_speeds[0];
    pulse_color[0] = pulse_color_start[0];
    pulse_color[1] = pulse_color_start[1];
    pulse_color[2] = pulse_color_start[2];
    model_node_3f->evalflags &= ~NJD_EVAL_HIDE;
    model_node_44->evalflags &= ~NJD_EVAL_HIDE;
    node_44_color[7] = 0xff;
    node_3f_color[7] = 0xff;
}

#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_dead_assignments off

void TBoss3VoloptP02::spawn_breakup_models() {
    Vec pos;
    u32 flags = behavior_flags;
    if (!(flags & VOLOPT_P02_PART_A_BROKEN)) {
        behavior_flags = flags | VOLOPT_P02_PART_A_BROKEN;
        render_anim_model_at_pos();
        get_anim_node_position(2, &pos);
        create_breakup_mdl(breakup_models[0], &part_breakup_params, texlist, &pos, rotation.y);
        get_anim_node_position(18, &pos);
        create_breakup_mdl(breakup_models[1], &part_breakup_params, texlist, &pos, rotation.y);
        hide_model_nodes(breakup_flags_a);
    }
}

#pragma pop

#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_dead_assignments off

void TBoss3VoloptP02::break_off_part_b() {
    Vec pos;
    u32 flags = behavior_flags;
    if (!(flags & VOLOPT_P02_PART_B_BROKEN)) {
        behavior_flags = flags | VOLOPT_P02_PART_B_BROKEN;
        bodies[VOLOPT_P02_PART_B].flags &= ~(COLLISION_BODY_ENABLED | COLLISION_BODY_LOCK_ON_LISTED);
        render_anim_model_at_pos();
        get_anim_node_position(50, &pos);
        create_breakup_mdl(breakup_models[2], &part_breakup_params, texlist, &pos, rotation.y);
        hide_model_nodes(breakup_flags_b);
        play_sound_effect(0x4003A80F, &position, 0, 1);
    }
}

#pragma pop

#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_dead_assignments off

void TBoss3VoloptP02::break_off_part_c() {
    Vec pos;
    u32 flags = behavior_flags;
    if (!(flags & VOLOPT_P02_PART_C_BROKEN)) {
        behavior_flags = flags | VOLOPT_P02_PART_C_BROKEN;
        bodies[VOLOPT_P02_PART_C].flags &= ~(COLLISION_BODY_ENABLED | COLLISION_BODY_LOCK_ON_LISTED);
        render_anim_model_at_pos();
        get_anim_node_position(34, &pos);
        create_breakup_mdl(breakup_models[3], &part_breakup_params, texlist, &pos, rotation.y);
        hide_model_nodes(breakup_flags_c);
        play_sound_effect(0x4003A80F, &position, 0, 1);
    }
}

#pragma pop

void TBoss3VoloptP02::trigger_breakup() {
    Vec pos;
    u32 flags = behavior_flags;
    if (!(flags & VOLOPT_P02_PART_D_BROKEN)) {
        behavior_flags = flags | VOLOPT_P02_PART_D_BROKEN;
        bodies[VOLOPT_P02_PART_D].flags &= ~(COLLISION_BODY_ENABLED | COLLISION_BODY_LOCK_ON_LISTED);
        render_anim_model_at_pos();
        get_anim_node_position(41, &pos);
        create_breakup_mdl(breakup_models[4], &part_breakup_params, texlist, &body_center, rotation.y);
        hide_model_nodes(breakup_flags_d);
        play_sound_effect(0x4003A80F, &position, 0, 1);
    }
}

// Not called anywhere in the game, so the linker drops it. It is the per-part
// form of TObjEneDubchik::apply_broken_part_visibility (same behavior_flags broken-part
// bits, same hide_model_nodes/show_model_nodes pair), and its use of three .bss
// statics is what makes this file's .bss pool before load_resources does.
void TBoss3VoloptP02::apply_broken_part_visibility() {
    if (behavior_flags & VOLOPT_P02_PART_A_BROKEN) {
        hide_model_nodes(breakup_flags_a);
    } else {
        show_model_nodes(breakup_flags_a);
    }
    if (behavior_flags & VOLOPT_P02_PART_B_BROKEN) {
        hide_model_nodes(breakup_flags_b);
    } else {
        show_model_nodes(breakup_flags_b);
    }
    if (behavior_flags & VOLOPT_P02_PART_C_BROKEN) {
        hide_model_nodes(breakup_flags_c);
    } else {
        show_model_nodes(breakup_flags_c);
    }
    if (behavior_flags & VOLOPT_P02_PART_D_BROKEN) {
        hide_model_nodes(breakup_flags_d);
    } else {
        show_model_nodes(breakup_flags_d);
    }
}

s16 TBoss3VoloptP02::collect_targets_in_front() {
    s32 i;
    TObjPlayer *player;
    front_target_count = 0;
    for (i = 0; i < registered_player_count; i++) {
        player = TObjPlayer::get_player_data(i);
        if (player == NULL || player->get_entity_id() >= FIRST_ENEMY_ID) {
            break;
        }
        if (player->get_area() != AREA_VOL_OPT) {
            continue;
        }
        if (player->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN)) {
            continue;
        }
        {
            Vec v = player->body_center;
            subtract_vector(&v, &body_center);
            if (angle_difference_abs(rotation.y + ANGLE_DEGREES(180), (s32)(RADIANS_TO_ANGLE * atan2_float(v.x, v.z))) >
                ANGLE_DEGREES(40)) {
                continue;
            }
        }
        front_target_ids[front_target_count++] = player->get_entity_id();
        if (front_target_count >= 4) {
            break;
        }
    }
    return front_target_count;
}

u16 TBoss3VoloptP02::find_facing_player() {
    s32 best = 0x10000;
    u16 id = NO_ENTITY_ID;
    s32 i;
    TObjPlayer *player;
    s32 d;
    for (i = 0; i < registered_player_count; i++) {
        player = TObjPlayer::get_player_data(i);
        if (player == NULL || player->get_entity_id() >= FIRST_ENEMY_ID) {
            break;
        }
        if (player->get_area() != AREA_VOL_OPT) {
            continue;
        }
        if (player->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN)) {
            continue;
        }
        {
            Vec v = player->body_center;
            subtract_vector(&v, &body_center);
            d = ABS(
                angle_difference_abs(rotation.y + ANGLE_DEGREES(180), (s32)(RADIANS_TO_ANGLE * atan2_float(v.x, v.z))));
            if (d <= best) {
                best = d;
                id = player->get_entity_id();
            }
        }
    }
    return id;
}

void TBoss3VoloptP02::broadcast_values() {
    VoloptPartsMessage message;
    s32 i;
    message.init();
    message.header.entity_id = entity_id;
    for (i = 0; i < ARRAY_COUNT(message.part_hp); i++) {
        message.part_hp[i] = part_hp[i];
    }
    message.send();
}

void handle_6x18_vol_opt2_boss_actions(VoloptPartsMessage *message) {
    TBoss3VoloptP02 *boss;
    s32 i;
    u32 bit;
    s32 j;
    message->swap();
    boss = (TBoss3VoloptP02 *)find_entity_by_id(message->header.entity_id);
    if (boss != NULL) {
        for (i = 0; i < ARRAY_COUNT(boss->part_hp); i++) {
            boss->part_hp[i] = message->part_hp[i];
        }
        bit = VOLOPT_P02_PART_A_BROKEN;
        for (j = 0; j < ARRAY_COUNT(boss->part_hp); j++) {
            if (!(boss->behavior_flags & bit) && boss->part_hp[j] <= 0) {
                switch (j) {
                case VOLOPT_P02_PART_A:
                    boss->spawn_breakup_models();
                    break;
                case VOLOPT_P02_PART_B:
                    boss->break_off_part_b();
                    break;
                case VOLOPT_P02_PART_C:
                    boss->break_off_part_c();
                    break;
                case VOLOPT_P02_PART_D:
                    boss->trigger_breakup();
                    break;
                }
            }
            bit <<= 1;
        }
    }
}

void TBoss3VoloptP02::apply_enemy_state(EnemyStateRecord *) {}

void TBoss3VoloptP02::push_players_out_of_radius() {
    s32 i;
    TObjPlayer *player;
    s32 angle;
    for (i = 0; i < registered_player_count; i++) {
        player = TObjPlayer::get_player_data(i);
        if (player == NULL) {
            continue;
        }
        if (get_entity_id_kind(player->get_entity_id()) != FIRST_PLAYER_ID) {
            continue;
        }
        if (xz_distance_squared(&position, &player->position) <= 1225.0f) {
            Vec v = *&player->position;
            subtract_vector(&v, &position);
            angle = (s32)(RADIANS_TO_ANGLE * atan2_float(v.z, v.x));
            v.x = 50.0f * cos_table_lookup(angle);
            v.z = 50.0f * sin_table_lookup(angle);
            vec3_add_to(&v, &position);
            player->position.x = v.x;
            player->position.z = v.z;
        }
    }
}

void TBoss3VoloptP02::destroy_children() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(arc_lines); i++) {
        if (arc_lines[i] != 0) {
            arc_lines[i]->queue_destruction();
            arc_lines[i] = 0;
        }
    }
}

void TBoss3VoloptP02::rebuild_parts() {
    s32 i;
    for (i = 0; i < arc_target_count; i++) {
        if (arc_lines[i] != 0) {
            arc_lines[i]->queue_destruction();
        }
        arc_lines[i] = new TBoss3VoloptLine(&line_origin, &arc_target_positions[i]);
    }
    for (; i < ARRAY_COUNT(arc_lines); i++) {
        if (arc_lines[i] != 0) {
            arc_lines[i]->queue_destruction();
            arc_lines[i] = 0;
        }
    }
}

void TBoss3VoloptP02::collect_targets_in_arc() {
    s32 phase2;
    s32 limit;
    s32 i;
    TObjPlayer *player;
    phase2 = TBoss3Volopt::is_v2_mode();
    limit = ANGLE_DEGREES(70);
    if (phase2 != 0) {
        limit = ANGLE_DEGREES(100);
    }
    arc_target_count = 0;
    for (i = 0; i < registered_player_count; i++) {
        player = TObjPlayer::get_player_data(i);
        if (player == NULL) {
            continue;
        }
        if (player->get_entity_id() >= FIRST_ENEMY_ID) {
            continue;
        }
        if (player->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN)) {
            continue;
        }
        {
            Vec v = player->body_center;
            subtract_vector(&v, &body_center);
            if (angle_difference_abs(rotation.y + ANGLE_DEGREES(90), (s32)(RADIANS_TO_ANGLE * atan2_float(v.x, v.z))) >
                limit) {
                continue;
            }
        }
        arc_target_ids[arc_target_count] = player->get_entity_id();
        VecCopy(&arc_target_positions[arc_target_count], &player->position);
        arc_target_count++;
        if (arc_target_count >= ARRAY_COUNT(arc_target_ids)) {
            break;
        }
    }
}

s32 TBoss3VoloptP02::count_dead_parts() {
    s32 count = 0;
    s32 i;
    for (i = 0; i < ARRAY_COUNT(part_hp); i++) {
        if (part_hp[i] <= 0) {
            count++;
        }
    }
    return count;
}

f32 TBoss3VoloptP02::receive_physical_attack(TObjChara *source, f32 damage) {
    u32 mask = VOLOPT_P02_PART_A_HIT;
    s32 i;
    for (i = 0; i < VOLOPT_P02_PART_COUNT; i++) {
        if (bodies[i].flags & COLLISION_BODY_HIT) {
            behavior_flags |= mask;
        }
        mask <<= 1;
    }
    return TObjChara::receive_physical_attack(source, damage);
}

f32 TBoss3VoloptP02::receive_direct_attack(TObjBase *source, DirectAttackPayload payload, CollisionBody *collider, s32,
                                           s32) {
    u32 mask = VOLOPT_P02_PART_A_HIT;
    s32 i;
    for (i = 0; i < VOLOPT_P02_PART_COUNT; i++) {
        if (bodies[i].flags & COLLISION_BODY_HIT) {
            behavior_flags |= mask;
        }
        mask <<= 1;
    }
    return TObjChara::receive_direct_attack(source, payload, collider, -1, -1);
}

void TBoss3VoloptP02::send_random_params() {
    VoloptPhase2Message msg;
    s32 i;
    f32 base;
    f32 range;
    msg.init();
    msg.mode = VOLOPT_PHASE2_MESSAGE_WAVE_DELAYS;
    for (i = 0; i < 3; i++) {
        base = TBoss3VoloptP02::get_float_param(4);
        range = TBoss3VoloptP02::get_float_param(5);
        {
            f32 r = (1.0f / 32768.0f) * (f32)rand();
            msg.delays[i] = (s16)__fmadds(r, range, base);
        }
    }
    msg.send();
}

void TBoss3VoloptP02::copy_phase2_positions_to_global(const VoloptPhase2Message *message) {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(wave_delays); i++) {
        wave_delays[i] = message->delays[i];
    }
}

void TBoss3VoloptP02::start_ring_attack(f32 extra_radius) {
    if (!test_actor_flags(ACTOR_FLAG_DEAD) && !(behavior_flags & VOLOPT_P02_PART_B_BROKEN) &&
        (mode != VOLOPT_P02_MODE_RING_ATTACK)) {
        check_and_notify();
        ring_radius = 55.0f + extra_radius;
        behavior_flags &= ~1;
        this->update_if_active(VOLOPT_P02_MODE_RING_ATTACK);
    }
}

#pragma fp_contract on

void TBoss3VoloptP02::update_ring_attack() {
    Vec pos;
    Vec out;
    s32 i;
    s32 j;
    s32 k;

    if (behavior_flags & VOLOPT_P02_PART_B_BROKEN) {
        next_action = VOLOPT_P02_MODE_IDLE;
    }
    switch ((s32)state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        advance_animation();
        this->requested_action = 2;
        cycle_count = 0;
        ring_angle = 0;
        VecCopy(&line_origin, &position);
        line_origin.y = 80.0f;
        ring_phase = 0;
        state = VOLOPT_P02_RING_ATTACK_STEP_WIND_UP;
        break;
    case VOLOPT_P02_RING_ATTACK_STEP_WIND_UP:
        play_persistent_sound(0x4003C616, this, &position, 0, 0);
        advance_animation();
        if (this->frame >= 33.0f) {
            render_anim_model_at_pos();
            get_anim_node_position(57, &pos);
            emitter = (TObject *)create_particle_emitter(&pos, 416);
            timer = 30;
            state = VOLOPT_P02_RING_ATTACK_STEP_CHARGE;
        }
        if (is_passing_frame(15.0f)) {
            play_sound_effect(0x4003A818, &position, 0, 0);
        }
        break;
    case VOLOPT_P02_RING_ATTACK_STEP_CHARGE: {
        play_persistent_sound(0x4003C616, this, &position, 0, 0);
        push_matrix_from(identity_matrix);
        Vec v = { 38.0f, 31.0f, 0.0f };
        rotate_matrix_y(0, rotation.y);
        matrix_mult_vec(0, &v, &out);
        vec3_add_to(&out, &position);
        pop_matrix();
        if (emitter != NULL) {
            ((TParticleCtrl *)emitter)->set_position(&out);
        }
        play_persistent_sound(0x4003AD1A, this, &position, 0, 0);
        if (--timer <= 0) {
            if (emitter != NULL) {
                emitter->queue_destruction();
                emitter = NULL;
            }
            wave_index = 0;
            timer = 300;
            state = VOLOPT_P02_RING_ATTACK_STEP_START_WAVE;
        }
        break;
    }
    case VOLOPT_P02_RING_ATTACK_STEP_START_WAVE:
        state = VOLOPT_P02_RING_ATTACK_STEP_SPIN;
        push_players_out_of_radius();
        ring_timer = wave_index == 0 ? TObjVoloptCage::get_int_param(1) * 0x180 : 0x1555;
    case VOLOPT_P02_RING_ATTACK_STEP_SPIN: {
        play_persistent_sound(0x4003C616, this, &position, 0, 0);
        ring_angle += 0x180;
        ring_timer -= 0x180;
        if (wave_index == 0) {
            ring_phase += 1024;
            ring_radius = FUSED_MUL_ADD(25.0f, sin_table_lookup(ring_phase), 75.0f);
        }
        push_matrix_from(identity_matrix);
        Vec v = { 0.0f, 0.0f, 0.0f };
        v.z = ring_radius;
        rotate_matrix_y(0, ring_angle);
        for (i = 0; i < ARRAY_COUNT(ring_positions); i++) {
            matrix_mult_vec(0, &v, &ring_positions[i]);
            vec3_add_to(&ring_positions[i], &position);
            rotate_matrix_y(0, ANGLE_DEGREES(90));
        }
        pop_matrix();
        if (ring_timer <= 0) {
            if (wave_index == 0) {
                for (i = 0; i < 4; i++) {
                    TObjPlayer *player = get_player_by_client_id(i);
                    if (player != NULL) {
                        for (j = 0; j < ARRAY_COUNT(ring_positions); j++) {
                            if (xz_distance_squared(&player->position, &ring_positions[j]) <= 100.0f) {
                                i = 4;
                                state = VOLOPT_P02_RING_ATTACK_STEP_SPAWN_PILLARS;
                                break;
                            }
                        }
                    }
                }
                if (--timer <= 0) {
                    state = VOLOPT_P02_RING_ATTACK_STEP_SPAWN_PILLARS;
                }
            } else {
                state = VOLOPT_P02_RING_ATTACK_STEP_SPAWN_PILLARS;
            }
        }
        spawn_sub_objects();
        break;
    }
    case VOLOPT_P02_RING_ATTACK_STEP_SPAWN_PILLARS:
        timer = TBoss3VoloptP02::get_int_param(5);
        for (k = 0; k < ARRAY_COUNT(ring_positions); k++) {
            new TObjVoloptPillar(&ring_positions[k], this);
        }
        play_sound_effect(0x4003B722, &position, 0, 0);
        state = VOLOPT_P02_RING_ATTACK_STEP_PILLARS;
        push_players_out_of_radius();
    case VOLOPT_P02_RING_ATTACK_STEP_PILLARS:
        play_persistent_sound(0x4003C616, this, &position, 0, 0);
        if (--timer <= 0) {
            timer = 20;
            state = VOLOPT_P02_RING_ATTACK_STEP_WAVE_DELAY;
        }
        spawn_sub_objects();
        break;
    case VOLOPT_P02_RING_ATTACK_STEP_WAVE_DELAY:
        if (--timer <= 0) {
            timer = 5;
            state = VOLOPT_P02_RING_ATTACK_STEP_NEXT_WAVE;
        }
        spawn_sub_objects();
        break;
    case VOLOPT_P02_RING_ATTACK_STEP_NEXT_WAVE:
        if (--timer <= 0) {
            if (++wave_index < 3) {
                state = VOLOPT_P02_RING_ATTACK_STEP_START_WAVE;
            } else {
                play_sound_effect(0x4003A817, &position, 0, 0);
                run_idle_action();
                break;
            }
        }
        spawn_sub_objects();
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        destroy_sub_objects();
        if (emitter != NULL) {
            emitter->queue_destruction();
            emitter = NULL;
        }
        break;
    }
}

#pragma fp_contract reset

void TBoss3VoloptP02::spawn_sub_objects() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(ring_lines); i++) {
        if (ring_lines[i] == 0) {
            ring_lines[i] = new TBoss3VoloptLine(&line_origin, &ring_positions[i]);
        }
    }
}

void TBoss3VoloptP02::destroy_sub_objects() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(ring_lines); i++) {
        if (ring_lines[i] != 0) {
            ring_lines[i]->queue_destruction();
            ring_lines[i] = 0;
        }
    }
}

void TBoss3VoloptP02::distribute_part_damage() {
    s32 v;
    u32 flags;
    s32 n;
    u32 bit;
    s32 i;
    s32 dmg;
    u32 mask;
    actorFlags &= ~0x200000;
    flags = behavior_flags;
    if (flags & VOLOPT_P02_HAS_PART_HP) {
        n = 0;
        bit = VOLOPT_P02_PART_A_HIT;
        for (i = 0; i < ARRAY_COUNT(part_hp); i++) {
            if (part_hp[i] > 0) {
                if (flags & bit) {
                    n++;
                }
                bit <<= 1;
            }
        }
        if (n > 0) {
            mask = VOLOPT_P02_PART_A_HIT;
            dmg = (n + (referenceHp - hp) - 1) / n;
            dmg = dmg > 0 ? dmg : 0;
            for (i = 0; i < ARRAY_COUNT(part_hp); i++) {
                if (behavior_flags & mask) {
                    behavior_flags &= ~mask;
                    s16 *p = &part_hp[i];
                    v = *p - dmg;
                    *p = v > 0 ? v : 0;
                }
                mask <<= 1;
            }
            broadcast_values();
        }
    }
    referenceHp = hp;
}

void TBoss3VoloptP02::exclude_from_lock_on() {
    set_indexed_flags(0, COLLISION_BODY_NO_LOCK_ON);
}

void TBoss3VoloptP02::include_in_lock_on() {
    clear_player_status_flag(0, COLLISION_BODY_NO_LOCK_ON);
}
