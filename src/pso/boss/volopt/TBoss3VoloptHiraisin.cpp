#include "pso/system/BmlAccessors.h"
#include "pso/object/base/ActorFlags.h"
#include "types.h"
#include "pso/render/NinjaUtil.h"
#include "pso/boss/volopt/TBoss3VoloptHiraisin.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include <ginja/AngleLookup.h>
#include <ginja/MatrixTransforms.h>
#include "pso/effect/TBreakUpMdl.h"
#include "pso/network/TLobby.h"
#include <ginja/TextureState.h>
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/BmlResource.h"
#include "pso/system/vector.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include <ginja/ProjectedStripDraw.h>
#include <ginja/MatrixStack.h>
#include <ginja/MatrixReflect.h>
#include "pso/system/SoundEffect.h"
#include "pso/player/PlayerCommands.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include <ginja/MatrixOps.h>
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "pso/object/base/TObjBase.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/render/model_render_state.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/task/TMainTask.h"
#include "pso/enemy/BattleParamTables.h"
#include "AngleUnits.h"
#include "fused.h"
#include "pso/enemy/EnemyRtIndex.h"

// A model node: evaluation flags, then the node's rotation at 0x14.

static const char *TBoss3VoloptHiraisin_name = "TBoss3VoloptHiraisin";

static BreakUpParamRow volopt_hiraisin_breakup_params = { 20, 0.06f, 1.5f, 0.9f, 0.12f, 0.55f, 0.5f };
static TObjMotionAction volopt_hiraisin_motions[5] = {
    { MOTION_MODE_LOOP, 0, 6, 0.7f, 0 },    { MOTION_MODE_LOOP, 0, 6, 0.7f, 0x1 },
    { MOTION_MODE_CHAIN, 0, 6, 0.7f, 0x4 }, { MOTION_MODE_CHAIN, 0, 8, 0.7f, 0x8 },
    { MOTION_MODE_ONCE, 4, 7, 0.5f, 0x10 },
};
static EnemyMoveParams volopt_hiraisin_movement = { 150.0f, 0.5555555f, 0x400, { 0x1E0000, 0, 1, 0 } };
// clang-format off
static CollisionBody volopt_hiraisin_body_parts[1] = {
    { { 0.0f, -5.0f, 0.0f }, 6.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_HIGH | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on

static player_stats *volopt_hiraisin_stats;
static AttackParams *volopt_hiraisin_stats_b;
static ActorParamBlock *volopt_hiraisin_object_params;
static BattleMovementParams *volopt_hiraisin_stat_table;
static BmlResource *volopt_hiraisin_resources;
static NJS_OBJECT *volopt_hiraisin_spin_node;
static TBreakUpMdlData *volopt_hiraisin_breakup_model;

void TBoss3VoloptHiraisin::load_params_from_table(s32 index) {
    model = volopt_hiraisin_resources->models[index].model;
    texlist = volopt_hiraisin_resources->models[index].texlist;
}

void TObjChara::copy_position() {
    VecCopy(&center, &body_center);
}

TBoss3VoloptHiraisin::TBoss3VoloptHiraisin(TObject *parent, EnemyPlacement *set_data) : TObjEnemyCustom(parent) {
    m_name = TBoss3VoloptHiraisin_name;
    apply_set_data(set_data);
    init_params();
}

TBoss3VoloptHiraisin::TBoss3VoloptHiraisin(TObjBase *parent, u16 id, s32 index) : TObjEnemyCustom(parent) {
    m_name = TBoss3VoloptHiraisin_name;
    entity_id = id;
    set_index = index;
    set_entry = NULL;
    room = parent->room;
    set_group = parent->set_group;
    position.y = 80.0f;
    position.x = boss3_volopt_spawn_pos.x;
    position.z = boss3_volopt_spawn_pos.z;
    init_params();
}

void TBoss3VoloptHiraisin::init_params() {
    VecCopy(&body_center, &position);
    body_center.y -= 30.0f;
    copy_position();
    motion_list = volopt_hiraisin_resources->motions;
    action_table = volopt_hiraisin_motions;
    set_action_table(action_table);
    init_collision_body_parts(this, volopt_hiraisin_body_parts, 1);
    variant = 0;
    movementParameters = &volopt_hiraisin_movement;
    recalc_combat_stats(volopt_hiraisin_stats, volopt_hiraisin_stats_b, volopt_hiraisin_object_params, 1.0f, 1.0f);
    this->requested_action = 0;
    set_animation(this->requested_action);
    set_requested_action(this->requested_action);
    hp = hpmax;
    tp = tpmax;
    referenceHp = hp;
    set_param(RT_INDEX_VOL_OPT);
    register_by_id();
    load_params_from_table(16);
    start_appear();
    add_target_attributes(TARGET_ATTRIBUTE_MACHINE);
    set_actor_flags(0x8000);
    clear_lobby_object_state();
}

TBoss3VoloptHiraisin::~TBoss3VoloptHiraisin() {
    free_collision_body_parts(this);
}

void *TBoss3VoloptHiraisin::create(EnemyPlacement *set_data) {
    return new TBoss3VoloptHiraisin(tl_04, set_data);
}

void TBoss3VoloptHiraisin::init_models() {
    TBreakUpMdlData *breakup;
    volopt_hiraisin_resources = boss3_volopt_resources;
    volopt_hiraisin_spin_node = find_model_node(get_bml_model((BmlResource *)boss3_volopt_resources, 16), 11);
    volopt_hiraisin_spin_node->evalflags &= ~NJD_EVAL_UNIT_ANG;
    breakup = new TBreakUpMdlData(get_bml_model(volopt_hiraisin_resources, 16));
    volopt_hiraisin_breakup_model = breakup;
    volopt_hiraisin_stats = register_boss(36);
    volopt_hiraisin_stats_b = dispatch_shared_handler_b(36);
    volopt_hiraisin_object_params = register_object(36);
    volopt_hiraisin_stat_table = dispatch_shared_handler_a(36);
}

void TBoss3VoloptHiraisin::destroy() {
    delete volopt_hiraisin_breakup_model;
    volopt_hiraisin_breakup_model = NULL;
}

void TBoss3VoloptHiraisin::run_task() {
    if (check_demo_mode() != 1) {
        if (mode != VOLOPT_HIRAISIN_MODE_DROP) {
            if (is_actor_dead()) {
                run_death_reaction();
            } else if (was_hit()) {
                run_hit_reaction();
            }
        }
        if (mode != next_action) {
            if ((s32)state != ENEMY_CUSTOM_STATE_LEAVE) {
                state = ENEMY_CUSTOM_STATE_LEAVE;
                dispatch_state();
            }
            mode = next_action;
            state = ENEMY_CUSTOM_STATE_ENTER;
        }
        dispatch_state();
        VecCopy(&body_center, &position);
        if (mode != VOLOPT_HIRAISIN_MODE_DROP) {
            body_center.y -= 30.0f;
        }
        copy_position();
        submit_cursor_candidate(this, -1);
        minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
        volopt_hiraisin_spin_node->ang[1] += ANGLE_DEGREES(90);
        clear_all_status_effects();
    }
}

void TBoss3VoloptHiraisin::dispatch_state() {
    switch (mode) {
    case VOLOPT_HIRAISIN_MODE_WAIT:
    case VOLOPT_HIRAISIN_MODE_HOVER:
        update_hover();
        break;
    case VOLOPT_HIRAISIN_MODE_HIT:
        update_hit();
        break;
    case VOLOPT_HIRAISIN_MODE_DROP:
        update_drop();
        break;
    case VOLOPT_HIRAISIN_MODE_DESCEND:
        update_descend();
        break;
    }
}

#pragma fp_contract on

void TBoss3VoloptHiraisin::render() {
    f32 scale;
    if (!(actorFlags & ACTOR_FLAG_HIDDEN) && update_object_view_visibility(400.0f, 40.0f) != 0) {
        set_texture_list(texlist);
        saved_model_render_flags = model_render_flags;
        model_render_flags |= 0x01000000;
        select_actor_lighting(this);
        toggle_particle_effect();
        push_matrix();
        model_render_flags &= ~0x400;
        post_translate_matrix(&position.x);
        if (this->action_flags == 8) {
            translate_matrix(0, 0.0f, 20.0f, 0.0f);
        }
        translate_matrix(0, 0.0f, sin_table_lookup(hover_angle), 0.0f);
        rotate_matrix_y(NULL, rotation.y);
        if (check_demo_mode() == 1) {
            draw_chunk_object(model);
        } else {
            draw();
        }
        pop_matrix();
        restore_scene_lighting();
        end_effect_render();
        model_render_flags = saved_model_render_flags;
        if (position.y < 50.0f) {
            push_matrix();
            scale = FUSED_SUB_MUL(1.0f, 0.02202643f, position.y - 4.6f);
            translate_matrix(0, position.x, 4.5f, position.z);
            scale_matrix(NULL, scale, scale, scale);
            set_texture_list(get_bml_texlist(volopt_hiraisin_resources, 0));
            draw_chunk_object(get_bml_model(volopt_hiraisin_resources, 0));
            pop_matrix();
        }
    }
}

#pragma fp_contract reset

void TBoss3VoloptHiraisin::update_hit() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    case ENEMY_CUSTOM_STATE_ENTER:
        actorFlags &= ~0x200000;
        this->requested_action = 3;
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        advance_animation();
        if (this->action_flags != 8) {
            referenceHp = hp;
            actorFlags &= ~ACTOR_FLAG_HIT;
            behavior_flags &= ~1;
            run_move_action();
        }
        break;
    }
    refresh_collision_body_centers();
}

void TBoss3VoloptHiraisin::update_drop() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        this->requested_action = 4;
        velocity.y = -2.27f;
        state = VOLOPT_HIRAISIN_DROP_STEP_FALL;
        hover_angle = 0;
        break;
    case VOLOPT_HIRAISIN_DROP_STEP_FALL:
        advance_animation();
        position.y = position.y + velocity.y;
        if (position.y <= 4.6f) {
            position.y = 4.6f;
            state = VOLOPT_HIRAISIN_DROP_STEP_LAND;
            bodies->flags &= ~COLLISION_BODY_HIGH;
            bodies->flags |= COLLISION_BODY_LOW;
            play_sound_effect(0x4003A808, &position, 0, 0);
        }
        break;
    case VOLOPT_HIRAISIN_DROP_STEP_LAND:
        advance_animation();
        if (this->frame >= this->frame_count - 1.5f) {
            state = VOLOPT_HIRAISIN_DROP_STEP_DONE;
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        return;
    case VOLOPT_HIRAISIN_DROP_STEP_DONE:
        break;
    }
    update_collisions();
}

void TBoss3VoloptHiraisin::update_hover() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        this->requested_action = 0;
        state = ENEMY_CUSTOM_STATE_RUN;
        break;
    case ENEMY_CUSTOM_STATE_RUN:
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    }
    refresh_collision_body_centers();
    hover_angle += 0x800;
}

void TBoss3VoloptHiraisin::start_attack() {
    s16 max_hp;
    u32 flags;
    create_breakup_mdl(volopt_hiraisin_breakup_model, &volopt_hiraisin_breakup_params,
                       get_bml_texlist(volopt_hiraisin_resources, 16), &body_center, rotation.y);
    trigger_dell_biter_events(&body_center);
    play_sound_effect(0x4001C112, &position, 0, 0);
    behavior_flags &= ~1;
    max_hp = hpmax;
    referenceHp = max_hp;
    hp = max_hp;
    flags = actorFlags;
    actorFlags = flags & ~(ACTOR_FLAG_HIT | ACTOR_FLAG_DEAD);
    start_appear();
}

void TBoss3VoloptHiraisin::update_descend() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    case ENEMY_CUSTOM_STATE_ENTER:
        behavior_flags |= 1;
        this->requested_action = 0;
        advance_animation();
        position.y = 80.0f;
        actorFlags |= ACTOR_FLAG_UNTARGETABLE;
        bodies->flags |= COLLISION_BODY_HIGH;
        bodies->flags &= ~COLLISION_BODY_LOW;
        play_sound_effect(0x4003A306, &position, 0, 0);
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        position.y -= 0.5f;
        if (position.y <= 50.0f) {
            position.y = 50.0f;
            behavior_flags &= ~1;
            actorFlags &= ~ACTOR_FLAG_UNTARGETABLE;
            run_move_action();
        }
        break;
    }
    refresh_collision_body_centers();
}

s32 TBoss3VoloptHiraisin::is_grounded() {
    return (bodies->flags >> 1) & 1;
}

void TBoss3VoloptHiraisin::exclude_from_lock_on() {
    set_indexed_flags(0, COLLISION_BODY_NO_LOCK_ON);
}

void TBoss3VoloptHiraisin::include_in_lock_on() {
    clear_player_status_flag(0, COLLISION_BODY_NO_LOCK_ON);
}
