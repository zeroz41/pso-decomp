#define TOBJECT_OUT_OF_LINE_HELPERS
#include "types.h"
#include "pso/render/NinjaUtil.h"
#include "pso/boss/volopt/TBoss3VoloptCore.h"
#include "pso/boss/volopt/TBoss3VoloptP01.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/technique/TTecZondeEff.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/volopt/TBoss3VoloptHiraisin.h"
#include "pso/boss/darkfalz/TBoss4Type2.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include <ginja/AngleLookup.h>
#include <ginja/MatrixTransforms.h>
#include "pso/effect/TBreakUpMdl.h"
#include "pso/network/TLobby.h"
#include "pso/ui/hud/TNowLoading.h"
#include "pso/technique/TTecFoie.h"
#include "pso/technique/TTecGiBarta.h"
#include "pso/technique/TTecGiZonde.h"
#include <ginja/TextureState.h>
#include "pso/enemy/gyaranzo/TObjGyaranzoMissile.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/boss/volopt/TObjVoloptShutter.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/vector.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include <ginja/MatrixStack.h>
#include <ginja/ProjectedStripDraw.h>
#include <ginja/MatrixReflect.h>
#include "pso/object/base/ActorCollision.h"
#include "pso/system/SoundEffect.h"
#include "pso/player/PlayerCommands.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include <ginja/MatrixOps.h>
#include <ginja/DebugFont.h>
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "pso/object/base/TObjBase.h"
#include <ginja/MatrixStack.h>
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/enemy/BattleParamTables.h"
#include "AngleUnits.h"
#include "pso/object/base/EntityId.h"
#include "pso/enemy/EnemyRtIndex.h"
#include "pso/object/base/AttackKind.h"

// TBoss3Volopt.cpp defines these; its header does not declare them yet.

static const char *TBoss3VoloptP01_class_name = "TBoss3VoloptP01";
static const Vec volopt_p01_node_origin = { 0.0f, 0.0f, 0.0f };
static const DirectAttackPayload volopt_p01_zonde_attack = { ATTACK_KIND_THUNDER, 0.0f };

static player_stats *volopt_p01_boss_stat_handle_a;
static AttackParams *volopt_p01_shared_handler_b;
static ActorParamBlock *volopt_p01_object_handle;
static TBoss3VoloptP01Params *volopt_p01_shared_handler_handle;
BmlResource *TBoss3VoloptP01::resource_bundle;
TBreakUpMdlData *TBoss3VoloptP01::breakup_model;
static NJS_OBJECT *volopt_p01_chunk_list;
static u8 *volopt_p01_breakup_color_ptr;

static TObjMotionAction volopt_p01_action_table[6] = {
    { MOTION_MODE_LOOP, 0, 15, 0.7f, 0 },    { MOTION_MODE_LOOP, 0, 15, 1.0f, 0x1 },
    { MOTION_MODE_CHAIN, 0, 0, 0.5f, 0x4 },  { MOTION_MODE_CHAIN, 0, 3, 1.4f, 0x8 },
    { MOTION_MODE_LOOP, 0, 15, 1.0f, 0x10 }, { MOTION_MODE_CHAIN, 2, 12, 1.0f, 0 },
};
static EnemyMoveParams volopt_p01_movement = { 150.0f, 0.5555555f, 0x400, { 0x1E0000, 0, 1, 0 } };
static CollisionBody volopt_p01_collision_parts = { { 0.0f, 18.0f, 0.0f },
                                                    8.0f,
                                                    0.0f,
                                                    COLLISION_SHAPE_SPHERE,
                                                    COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY,
                                                    { 0.0f, 0.0f, 0.0f },
                                                    0.0f };
static BreakUpParamRow volopt_p01_breakup_params = { 20, 0.06f, 1.5f, 0.9f, 0.12f, 0.55f, 0.5f };

void TObjVoloptShutter::open() {
    state = VOLOPT_SHUTTER_STATE_OPENING;
    substate = VOLOPT_SHUTTER_OPENING_DROP;
}

void TObjVoloptShutter::close() {
    state = VOLOPT_SHUTTER_STATE_CLOSING;
    substate = VOLOPT_SHUTTER_CLOSING_SLIDE;
}

void TBoss3VoloptP01::load_model(s32 index) {
    model = TBoss3VoloptP01::resource_bundle->models[index].model;
    texlist = TBoss3VoloptP01::resource_bundle->models[index].texlist;
}

s32 TBoss3VoloptP01::get_shared_value(s32 index) {
    return volopt_p01_shared_handler_handle->values[index];
}

void TargetCursorRecord::init_cursor_record() {
    id = NO_ENTITY_ID;
    flag = 0;
    value = 0.0f;
}

TargetCursorRecord::TargetCursorRecord() {
    init_cursor_record();
}

TargetCursorList::TargetCursorList() {
    clear_target_cursor_list(this);
}

void clear_target_cursor_list(TargetCursorList *list) {
    list->count = 0;
}

TBoss3VoloptP01::TBoss3VoloptP01(TObject *parent, EnemyPlacement *set_data) : TObjEnemyCustom(parent) {
    m_name = TBoss3VoloptP01_class_name;
    apply_set_data(set_data);
    init_params();
    shutter = new TObjVoloptShutter(0);
}

TBoss3VoloptP01::TBoss3VoloptP01(TBoss3Volopt *parent, s32 index, u16 id, s32 group) : TObjEnemyCustom(parent) {
    s32 angle;

    m_name = TBoss3VoloptP01_class_name;
    entity_id = id;
    set_index = group;
    set_entry = NULL;
    room = parent->room;
    set_group = parent->set_group;
    init_params();
    angle = (s32)(DEGREES_TO_ANGLE * (f32)(index * 60));
    position.x = __fmadds(76.0f, cos_table_lookup(angle), boss3_volopt_spawn_pos.x);
    position.z = __fmadds(76.0f, sin_table_lookup(angle), boss3_volopt_spawn_pos.z);
    position.y = 0.0f;
    rotation.y = -ANGLE_DEGREES(90) - angle;
    shutter = new TObjVoloptShutter(index);
}

void TBoss3VoloptP01::init_params() {
    motion_list = TBoss3VoloptP01::resource_bundle->motions;
    action_table = volopt_p01_action_table;
    set_action_table(action_table);
    init_collision_body_parts(this, &volopt_p01_collision_parts, 1);
    variant = 0;
    movementParameters = &volopt_p01_movement;
    recalc_combat_stats(volopt_p01_boss_stat_handle_a, volopt_p01_shared_handler_b, volopt_p01_object_handle, 1.0f,
                        1.0f);
    this->requested_action = 0;
    set_animation(this->requested_action);
    set_requested_action(this->requested_action);
    hp = hpmax;
    tp = tpmax;
    referenceHp = hp;
    set_param(RT_INDEX_VOL_OPT);
    update_prev_position();
    register_by_id();
    load_model(17);
    start_rise();
    bodies->flags &= ~COLLISION_BODY_ENABLED;
    charge_effect = NULL;
    glow_effect = NULL;
    add_target_attributes(TARGET_ATTRIBUTE_MACHINE);
    set_actor_flags(0x8000);
    clear_lobby_object_state();
}

TBoss3VoloptP01::~TBoss3VoloptP01() {
    free_collision_body_parts(this);
}

void *TBoss3VoloptP01::create(EnemyPlacement *set_data) {
    return new TBoss3VoloptP01(tl_04, set_data);
}

void TBoss3VoloptP01::init_breakup_effect() {
    TBoss3VoloptP01::resource_bundle = boss3_volopt_resources;
    TBoss3VoloptP01::breakup_model = new TBreakUpMdlData(TBoss3VoloptP01::resource_bundle->models[17].model);
    volopt_p01_chunk_list = find_model_node(TBoss3VoloptP01::resource_bundle->models[17].model, 13);
    volopt_p01_boss_stat_handle_a = register_boss(34);
    volopt_p01_shared_handler_b = dispatch_shared_handler_b(34);
    volopt_p01_object_handle = register_object(34);
    volopt_p01_shared_handler_handle = (TBoss3VoloptP01Params *)dispatch_shared_handler_a(34);
    volopt_p01_breakup_color_ptr = reinterpret_cast<u8 *>(volopt_p01_chunk_list->chunk_model->polygon_list);
}

void TBoss3VoloptP01::destroy() {
    delete TBoss3VoloptP01::breakup_model;
    TBoss3VoloptP01::breakup_model = NULL;
}

void TBoss3VoloptP01::run_task() {
    f32 y;
    s32 angle;

    if (check_demo_mode() == 1) {
        run_demo_task();
        return;
    }
    if (is_actor_dead()) {
        run_death_reaction();
    } else if (was_hit() && !(actorFlags & ACTOR_FLAG_INVULNERABLE)) {
        run_hit_reaction();
    }
    if (test_actor_flags(ACTOR_FLAG_ACTION_HOLD)) {
        if (this->add_status_effect_timer(STATUS_SLOT_ACTION_HOLD, -1) <= 0) {
            status_effects[STATUS_SLOT_ACTION_HOLD].clear();
            clear_actor_flags(ACTOR_FLAG_ACTION_HOLD);
        }
    } else {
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
        y = body_center.y;
        body_center.y = y + (18.0f + y_offset);
        bodies->offset.y = 18.0f + y_offset;
        copy_position();
        angle = pulse_angle;
        pulse_angle = angle + 0x400;
        clear_all_status_effects();
    }
}

void TBoss3VoloptP01::dispatch_state() {
    switch (mode) {
    case VOLOPT_P01_MODE_IDLE:
        update_idle();
        return;
    case VOLOPT_P01_MODE_ATTACK:
        update_attack();
        return;
    case VOLOPT_P01_MODE_HIT:
        update_state();
        return;
    case VOLOPT_P01_MODE_GLOW:
        run_state_machine();
        return;
    case VOLOPT_P01_MODE_BREAKUP:
        update_breakup();
        break;
    }
}

void TBoss3VoloptP01::run_demo_task() {}

void TBoss3VoloptP01::render() {
    u32 flags;

    if (!(actorFlags & ACTOR_FLAG_HIDDEN) && update_object_view_visibility(400.0f, 40.0f) != 0) {
        set_texture_list(texlist);
        select_actor_lighting(this);
        toggle_particle_effect();
        push_matrix();
        if (check_demo_mode() == 1) {
            post_translate_matrix(&position.x);
            rotate_matrix_y(0, rotation.y);
            draw_chunk_object(model);
        } else {
            translate_matrix(0, position.x, position.y + y_offset, position.z);
            rotate_matrix_y(0, rotation.y);
            flags = behavior_flags;
            if (flags & VOLOPT_P01_BROKEN) {
                draw_chunk_model(model->child->model);
            } else {
                if (flags & VOLOPT_P01_PRIMARY_ATTACKING) {
                    volopt_p01_breakup_color_ptr[7] = 255.0f * fabs_float(sin_table_lookup(pulse_angle));
                    volopt_p01_breakup_color_ptr[4] = 0;
                    volopt_p01_breakup_color_ptr[5] = 0;
                } else {
                    volopt_p01_breakup_color_ptr[7] = 0;
                    volopt_p01_breakup_color_ptr[4] = 0xCC;
                    volopt_p01_breakup_color_ptr[5] = 0xFF;
                }
                draw();
            }
        }
        pop_matrix();
        restore_scene_lighting();
        end_effect_render();
    }
}

void TBoss3VoloptP01::update_state() {
    u32 flags;

    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        actorFlags &= ~0x00200200;
        referenceHp = hp;
        if (is_primary != 0) {
            volopt_breakup_flag = 1;
            TBoss3VoloptCore::link_photon(attacker_id, 0);
            TBoss3VoloptCore::set_grabbed_state(300);
        }
        if (TBoss3Volopt::is_v2_mode()) {
            flags = behavior_flags;
            if (flags & VOLOPT_P01_RESUME_ATTACK) {
                behavior_flags = flags & ~1;
                next_action = VOLOPT_P01_MODE_ATTACK;
                mode = VOLOPT_P01_MODE_ATTACK;
                state = last_state;
            } else if (flags & VOLOPT_P01_RESUME_GLOW) {
                behavior_flags = flags & ~1;
                enter_state_machine();
            } else {
                play_sound_effect(0x4003A810, &position, 10, 0);
                state = VOLOPT_P01_HIT_STEP_SINK;
            }
        } else {
            this->requested_action = 3;
            state = VOLOPT_P01_HIT_STEP_MOTION;
        case VOLOPT_P01_HIT_STEP_MOTION:
            advance_animation();
            if (this->action_flags != 8) {
                flags = behavior_flags;
                if (flags & VOLOPT_P01_RESUME_ATTACK) {
                    behavior_flags = flags & ~1;
                    run_attack_action();
                } else if (flags & VOLOPT_P01_RESUME_GLOW) {
                    behavior_flags = flags & ~1;
                    enter_state_machine();
                } else {
                    play_sound_effect(0x4003A810, &position, 10, 0);
                    state = VOLOPT_P01_HIT_STEP_SINK;
                }
            }
        }
        break;
    case VOLOPT_P01_HIT_STEP_SINK:
        if (update_sink() == 1) {
            behavior_flags &= ~1;
            run_idle_action();
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        behavior_flags &= ~1;
        break;
    }
    submit_cursor_candidate(this, -1);
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
}

void TBoss3VoloptP01::update_breakup() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        set_flags_30();
        actorFlags |= ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE | ACTOR_FLAG_OBJECT;
        actorFlags &= ~ACTOR_FLAG_ENEMY;
        bodies->flags |= COLLISION_BODY_NO_RESPONSE_ATTACK;
        this->requested_action = 4;
        state = VOLOPT_P01_BREAKUP_STEP_MOTION;
        timer = 90;
        spawn_effect_f8(&body_center, timer);
        if (is_primary != 0) {
            volopt_breakup_flag = 1;
            TBoss3VoloptCore::link_photon(attacker_id, 0);
            TBoss3VoloptCore::set_grabbed_state(300);
        }
        state = VOLOPT_P01_BREAKUP_STEP_MOTION;
    case VOLOPT_P01_BREAKUP_STEP_MOTION:
        advance_animation();
        timer--;
        if (timer < 0) {
            create_breakup_mdl(TBoss3VoloptP01::breakup_model, &volopt_p01_breakup_params, texlist, &body_center,
                               rotation.y);
            trigger_dell_biter_events(&body_center);
            behavior_flags |= VOLOPT_P01_BROKEN;
            play_sound_effect(0x4003AD07, &position, 0, 0);
            state = VOLOPT_P01_BREAKUP_STEP_BROKEN;
            actorFlags &= ~ACTOR_FLAG_DEAD;
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        return;
    case VOLOPT_P01_BREAKUP_STEP_BROKEN:
        break;
    }
    update_collisions();
}

void TBoss3VoloptP01::update_idle() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        actorFlags |= ACTOR_FLAG_UNTARGETABLE;
        this->requested_action = 0;
        advance_animation();
        y_offset = -40.0f;
        shutter->close();
        is_primary = 0;
        behavior_flags &= ~VOLOPT_P01_PRIMARY_ATTACKING;
        state = ENEMY_CUSTOM_STATE_RUN;
        break;
    case ENEMY_CUSTOM_STATE_RUN:
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        actorFlags &= ~ACTOR_FLAG_UNTARGETABLE;
        break;
    }
}

void TBoss3VoloptP01::run_state_machine() {
    clear_flags_30();
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        this->requested_action = 0;
        advance_animation();
        glow_effect = NULL;
        if (!(behavior_flags & VOLOPT_P01_RESUME_GLOW)) {
            effect_timer = 150;
            behavior_flags |= VOLOPT_P01_RESUME_GLOW;
        }
        if (y_offset >= 0.0f) {
            state = VOLOPT_P01_GLOW_STEP_START_GLOW;
        } else {
            start_rise();
            shutter->open();
            push_nearby_players();
            state = VOLOPT_P01_GLOW_STEP_RISE;
        }
        behavior_flags &= ~VOLOPT_P01_PRIMARY_ATTACKING;
        break;
    case VOLOPT_P01_GLOW_STEP_RISE:
        set_flags_30();
        if (update_rise() == 1) {
            state = VOLOPT_P01_GLOW_STEP_START_GLOW;
        }
        break;
    case VOLOPT_P01_GLOW_STEP_START_GLOW:
        if (glow_effect == NULL) {
            glow_effect = create_particle_emitter(&body_center, 33);
            glow_effect->set_flags(PARTICLE_FLAG_ANY_DISTANCE);
        }
        state = VOLOPT_P01_GLOW_STEP_GLOW;
    case VOLOPT_P01_GLOW_STEP_GLOW:
        if (glow_effect != NULL) {
            glow_effect->set_position(&body_center);
        }
        effect_timer--;
        if (effect_timer <= 0) {
            if (glow_effect != NULL) {
                glow_effect->queue_destruction();
                glow_effect = NULL;
            }
            state = VOLOPT_P01_GLOW_STEP_SINK;
            behavior_flags &= ~VOLOPT_P01_RESUME_GLOW;
        }
        break;
    case VOLOPT_P01_GLOW_STEP_SINK:
        set_flags_30();
        if (update_sink() == 1) {
            shutter->close();
            run_idle_action();
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        if (glow_effect != NULL) {
            glow_effect->queue_destruction();
            glow_effect = NULL;
        }
        break;
    }
    submit_cursor_candidate(this, -1);
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
}

void TBoss3VoloptP01::update_attack() {
    clear_flags_30();
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        charge_effect = NULL;
        if (behavior_flags & VOLOPT_P01_RESUME_ATTACK) {
            state = resume_state;
            switch (state) {
            case VOLOPT_P01_ATTACK_STEP_RISE:
            case VOLOPT_P01_ATTACK_STEP_RISE_MOTION:
                this->requested_action = 5;
                break;
            case VOLOPT_P01_ATTACK_STEP_CHARGE: {
                Vec v;
                get_node_position(5, &v);
                charge_effect = (TObject *)create_particle_emitter(&v, 282);
                this->requested_action = 2;
                break;
            }
            case VOLOPT_P01_ATTACK_STEP_CAST_MOTION:
                this->requested_action = 2;
                advance_animation();
                this->frame = 8.0f;
                state = VOLOPT_P01_ATTACK_STEP_CAST;
                break;
            }
        } else {
            quarter_hp = hpmax / 4;
            this->requested_action = 5;
            start_rise();
            behavior_flags |= VOLOPT_P01_RESUME_ATTACK;
            shutter->open();
            timer = 20;
            resume_state = VOLOPT_P01_ATTACK_STEP_WAIT_SHUTTER;
            state = VOLOPT_P01_ATTACK_STEP_WAIT_SHUTTER;
            push_nearby_players();
            cast_count = 0;
        }
        if (is_primary != 0) {
            behavior_flags |= VOLOPT_P01_PRIMARY_ATTACKING;
        } else {
            behavior_flags &= ~VOLOPT_P01_PRIMARY_ATTACKING;
        }
        advance_animation();
        break;
    case VOLOPT_P01_ATTACK_STEP_WAIT_SHUTTER:
        set_flags_30();
        if (--timer <= 0) {
            play_sound_effect(0x4003A306, &position, 10, 0);
            state = VOLOPT_P01_ATTACK_STEP_RISE;
        }
        break;
    case VOLOPT_P01_ATTACK_STEP_RISE:
        set_flags_30();
        if (update_rise() == 1) {
            resume_state = VOLOPT_P01_ATTACK_STEP_RISE_MOTION;
            state = VOLOPT_P01_ATTACK_STEP_RISE_MOTION;
        }
        break;
    case VOLOPT_P01_ATTACK_STEP_RISE_MOTION:
        advance_animation();
        if (this->requested_action == 2) {
            if (is_primary != 0) {
                resume_state = VOLOPT_P01_ATTACK_STEP_START_CHARGE;
                state = VOLOPT_P01_ATTACK_STEP_START_CHARGE;
            } else {
                resume_state = VOLOPT_P01_ATTACK_STEP_WAIT_NOT_PRIMARY;
                state = VOLOPT_P01_ATTACK_STEP_WAIT_NOT_PRIMARY;
                behavior_flags &= ~VOLOPT_P01_RESUME_ATTACK;
                attack_timer = 175;
            }
        }
        break;
    case VOLOPT_P01_ATTACK_STEP_START_CHARGE: {
        Vec v;
        attack_timer = 25;
        get_node_position(5, &v);
        charge_effect = (TObject *)create_particle_emitter(&v, 282);
        resume_state = VOLOPT_P01_ATTACK_STEP_CHARGE;
        state = VOLOPT_P01_ATTACK_STEP_CHARGE;
    }
    case VOLOPT_P01_ATTACK_STEP_CHARGE:
        play_persistent_sound(0x4002B51E, this, &position, 0, 0);
        if (--attack_timer <= 0) {
            if (charge_effect != NULL) {
                charge_effect->queue_destruction();
                charge_effect = NULL;
            }
            resume_state = VOLOPT_P01_ATTACK_STEP_CAST_MOTION;
            state = VOLOPT_P01_ATTACK_STEP_CAST_MOTION;
        }
        break;
    case VOLOPT_P01_ATTACK_STEP_CAST_MOTION:
        advance_animation();
        if (this->frame >= 8.0f) {
            state = VOLOPT_P01_ATTACK_STEP_CAST;
        }
        break;
    case VOLOPT_P01_ATTACK_STEP_CAST:
        if (is_primary != 0) {
            if (TBoss3Volopt::is_v2_mode()) {
                cast_tech_on_players();
            } else {
                fire_zonde_at_players();
            }
            cast_count++;
        }
        behavior_flags &= ~VOLOPT_P01_RESUME_ATTACK;
        timer = 120;
        state = VOLOPT_P01_ATTACK_STEP_WAIT_AFTER_CAST;
    case VOLOPT_P01_ATTACK_STEP_WAIT_AFTER_CAST:
        timer--;
        if (timer <= 0) {
            state = VOLOPT_P01_ATTACK_STEP_RECOVER;
        }
        break;
    case VOLOPT_P01_ATTACK_STEP_RECOVER:
        advance_animation();
        if (this->action_flags != 4) {
            if (cast_count >= 2) {
                state = VOLOPT_P01_ATTACK_STEP_START_SINK;
            } else {
                state = VOLOPT_P01_ATTACK_STEP_START_CHARGE;
            }
        }
        break;
    case VOLOPT_P01_ATTACK_STEP_START_SINK:
        set_flags_30();
        play_sound_effect(0x4003A810, &position, 10, 0);
        state = VOLOPT_P01_ATTACK_STEP_SINK;
    case VOLOPT_P01_ATTACK_STEP_SINK:
        set_flags_30();
        if (update_sink() == 1) {
            shutter->close();
            run_idle_action();
            behavior_flags &= ~VOLOPT_P01_PRIMARY_ATTACKING;
        }
        break;
    case VOLOPT_P01_ATTACK_STEP_WAIT_NOT_PRIMARY:
        if (--attack_timer <= 0) {
            state = VOLOPT_P01_ATTACK_STEP_START_SINK;
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        if (charge_effect != NULL) {
            charge_effect->queue_destruction();
            charge_effect = NULL;
        }
        break;
    }
    submit_cursor_candidate(this, -1);
    minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
    if ((s32)state != ENEMY_CUSTOM_STATE_LEAVE) {
        last_state = state;
    }
}

void TBoss3VoloptP01::start_rise() {
    rise_phase = VOLOPT_P01_RISE_OVERSHOOT;
    y_offset = -40.0f;
    bodies->flags |= COLLISION_BODY_ENABLED;
}

s32 TBoss3VoloptP01::update_rise() {
    switch (rise_phase) {
    case VOLOPT_P01_RISE_OVERSHOOT:
        y_offset += 2.9333334f;
        if (y_offset >= 4.0f) {
            rise_phase = VOLOPT_P01_RISE_SETTLE;
        }
        break;
    case VOLOPT_P01_RISE_SETTLE: {
        f32 rest = 0.0f;
        y_offset += -0.6666667f;
        if (y_offset <= rest) {
            y_offset = rest;
            return 1;
        }
        break;
    }
    default:
        rise_phase = VOLOPT_P01_RISE_OVERSHOOT;
        break;
    }
    return 0;
}

#pragma push
#pragma opt_common_subs off

s32 TBoss3VoloptP01::update_sink() {
    y_offset -= 2.9333334f;
    if (y_offset <= -40.0f) {
        y_offset = -40.0f;
        rise_phase = VOLOPT_P01_RISE_OVERSHOOT;
        bodies->flags &= ~COLLISION_BODY_ENABLED;
        return 1;
    }
    return 0;
}

#pragma pop

void TBoss3VoloptP01::enter_state_machine() {
    if (!test_actor_flags(ACTOR_FLAG_DEAD | ACTOR_FLAG_INVULNERABLE)) {
        this->update_if_active(VOLOPT_P01_MODE_GLOW);
    }
}

void TBoss3VoloptP01::get_node_position(s32 node, Vec *out) {
    push_matrix_from(identity_matrix);
    translate_matrix(0, position.x, position.y + y_offset, position.z);
    rotate_matrix_y(0, rotation.y);
    calc_joint_matrices(frame);
    pop_matrix();
    Vec origin = volopt_p01_node_origin;
    push_matrix_from(anim_model_matrix_array[node]);
    matrix_mult_vec(0, &origin, out);
    pop_matrix();
}

BOOL TBoss3VoloptP01::is_mode_0() {
    return mode == VOLOPT_P01_MODE_IDLE;
}

void TBoss3VoloptP01::push_nearby_players() {
    f32 radius_sq;
    s32 i;
    TObjPlayer *player;

    radius_sq = 64.0f;
    for (i = 0; i < registered_player_count; i++) {
        player = TObjPlayer::get_player_data(i);
        if (player == NULL || player->get_entity_id() >= FIRST_ENEMY_ID) {
            break;
        }
        {
            Vec v = *&player->position;
            subtract_vector(&v, &position);
            if (v.x * v.x + v.z * v.z <= radius_sq) {
                v.y = 0.0f;
                vec_set_length(&v, 13.0f);
                vec3_add_to(&player->position, &v);
            }
        }
    }
}

void TBoss3VoloptP01::set_primary(s32 primary) {
    if (!test_actor_flags(ACTOR_FLAG_DEAD)) {
        behavior_flags &= ~1;
        this->update_if_active(VOLOPT_P01_MODE_ATTACK);
        is_primary = primary;
    }
}

s32 TBoss3VoloptP01::fire_zonde_at_players() {
    TObjPlayer *list[4];
    Vec pos;
    Vec dir;
    s32 n;
    TObjPlayer *player;
    Vec *target_pos;
    TObjPlayer *target;
    s32 i;
    s32 j;
    TBoss3VoloptHiraisin *hiraisin;
    f32 len;
    TTecZondeEff *bolt;
    DirectAttackPayload attack = volopt_p01_zonde_attack;

    attack.power = get_shared_value(0);
    n = 0;
    for (i = 0; i < registered_player_count; i++) {
        player = TObjPlayer::get_player_data(i);
        if (player == NULL || player->get_entity_id() >= FIRST_ENEMY_ID) {
            break;
        }
        if (!(player->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN))) {
            list[n] = player;
            n++;
        }
    }
    if (n > 0) {
        get_node_position(12, &pos);
        for (j = 0; j < n; j++) {
            target = list[j];
            target_pos = &target->body_center;
            VecCopy(&dir, target_pos);
            subtract_vector(&dir, &pos);
            len = normalize_vector(&dir);
            new TTecZondeEff(tl_07, &pos, &dir, len);
            VecCopy(&pos, target_pos);
            target->receive_direct_attack(this, attack, NULL, -1, -1);
        }
        hiraisin = (TBoss3VoloptHiraisin *)find_entity_by_id(volopt_hiraisin_id);
        if (hiraisin != NULL) {
            Vec to_hiraisin = *&hiraisin->position;
            subtract_vector(&to_hiraisin, &pos);
            len = normalize_vector(&to_hiraisin);
            new TTecZondeEff(tl_07, &pos, &to_hiraisin, len);
            if (hiraisin->is_grounded()) {
                TBoss3VoloptActionPacket packet;
                packet.init();
                packet.header.entity_id = entity_id;
                packet.action = VOLOPT_ACTION_HIRAISIN_START_ATTACK;
                packet.send();
            }
        }
        play_sound_effect(0x4002A509, NULL, 0, 0);
    }
    return n;
}

void TBoss3VoloptP01::cast_tech_on_players() {
    Vec pos;
    s32 n;
    s32 i;
    TObjPlayer *player;
    s32 j;
    TObjPlayer *target;
    s32 k;

    get_node_position(12, &pos);
    switch (volopt_p01_tech) {
    case VOLOPT_P01_TECH_GIZONDE:
        clear_target_cursor_list(&targets);
        n = 0;
        for (i = 0; i < registered_player_count; i++) {
            player = TObjPlayer::get_player_data(i);
            if (player != NULL && player->get_entity_id() < FIRST_ENEMY_ID &&
                !(player->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN))) {
                targets.records[n].id = player->get_entity_id();
                targets.records[n].flag = 1;
                n++;
            }
        }
        targets.count = n;
        if (n > 0) {
            TTecGiZonde::create(this, &pos, &targets, 29);
        }
        break;
    case VOLOPT_P01_TECH_FOIE:
        for (j = 0; j < registered_player_count; j++) {
            player = TObjPlayer::get_player_data(j);
            if (player != NULL && player->get_entity_id() < FIRST_ENEMY_ID &&
                !(player->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN))) {
                TTecFoie::create_ex(this, &pos, &player->body_center, 29);
            }
        }
        break;
    case VOLOPT_P01_TECH_GIBARTA:
        for (k = 0; k < registered_player_count; k++) {
            target = TObjPlayer::get_player_data(k);
            if (target != NULL && target->get_entity_id() < FIRST_ENEMY_ID &&
                !(target->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN))) {
                TTecGiBarta::create(this, &pos, &target->body_center, 29);
            }
        }
        break;
    }
}
