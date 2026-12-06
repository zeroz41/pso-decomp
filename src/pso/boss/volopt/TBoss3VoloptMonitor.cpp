#include "pso/system/BmlAccessors.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "pso/render/GinjaUvScroll.h"
#include "types.h"
#include "pso/render/NinjaUtil.h"
#include "pso/boss/volopt/TBoss3VoloptCore.h"
#include "pso/boss/volopt/TBoss3VoloptMonitor.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include "pso/network/TLobby.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/render/render_util.h"
#include "pso/system/BmlResource.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/GinjaMaterialState.h>
#include "pso/system/vector.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixReflect.h>
#include "pso/system/SoundEffect.h"
#include "pso/player/PlayerCommands.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include <stdlib.h>
#include <ginja/DebugFont.h>
#include <ginja/MatrixVector.h>
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/render/GinjaTexture.h"
#include "pso/render/model_render_state.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include <dolphin/base/PPCArch.h>
#include "pso/object/base/TObjBase.h"
#include "pso/render/psoLoadTexture.h"
#include "pso/enemy/BattleParamTables.h"
#include "AngleUnits.h"
#include "ArrayCount.h"
#include "pso/enemy/EnemyRtIndex.h"

enum MonitorScreen {
    MONITOR_SCREEN_TEXT = 0,
    MONITOR_SCREEN_NOISE = 8,
    MONITOR_SCREEN_TARGET = 16,
    MONITOR_SCREEN_BROKEN = 24
};

static const char *TBoss3VoloptMonitor_name = "TBoss3VoloptMonitor";

static EnemyMoveParams volopt_monitor_movement = {
    150.0f,
    0.5555555f,
    0x400,
    { 0x1E0000, 0, 1, 0 },
};

// clang-format off
static CollisionBody volopt_monitor_collision[4] = {
    { { 0.0f, 43.0f, 0.0f }, 20.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_HIGH | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 15.0f, 0.0f }, 10.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 15.0f, 0.0f }, 15.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 15.0f, 0.0f }, 10.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on

static Vec volopt_monitor_offsets[4] = {
    { 0.0f, 0.0f, -110.0f },
    { -26.0f, 0.0f, -110.0f },
    { 0.0f, 0.0f, -115.0f },
    { 26.0f, 0.0f, -110.0f },
};

static s32 volopt_monitor_models[3][4] = {
    { 2, 5, 8, 11 },
    { 1, 4, 7, 10 },
    { 3, 6, 9, 12 },
};

static NJS_TEXLIST volopt_monitor_screen = { NULL, 2 };

static NJS_TEXNAME volopt_monitor_texture_entries[25] = {
    { "ki_u256_vo_mo_moji001" },   { "ki_u256_vo_mo_moji002" },   { "ki_u256_vo_mo_moji003" },
    { "ki_u256_vo_mo_moji004" },   { "ki_u256_vo_mo_moji005" },   { "ki_u256_vo_mo_moji006" },
    { "ki_u256_vo_mo_moji007" },   { "ki_u256_vo_mo_moji008" },   { "ki_u256_vo_mo_noize001" },
    { "ki_u256_vo_mo_noize002" },  { "ki_u256_vo_mo_noize003" },  { "ki_u256_vo_mo_noize004" },
    { "ki_u256_vo_mo_noize005" },  { "ki_u256_vo_mo_noize006" },  { "ki_u256_vo_mo_noize007" },
    { "ki_u256_vo_mo_noize008" },  { "ki_u256_vo_mo_target001" }, { "ki_u256_vo_mo_target002" },
    { "ki_u256_vo_mo_target003" }, { "ki_u256_vo_mo_target004" }, { "ki_u256_vo_mo_target005" },
    { "ki_u256_vo_mo_target006" }, { "ki_u256_vo_mo_target007" }, { "ki_u256_vo_mo_target008" },
    { "ki_u064_vo_mo" },
};

static NJS_TEXLIST volopt_monitor_texture_table = { volopt_monitor_texture_entries, 25 };

static BossStats *volopt_monitor_stats;
static AttackParams *volopt_monitor_stats_b;
static ActorParamBlock *volopt_monitor_object_params;
static MonitorStatTable *volopt_monitor_stat_table;
static BmlResource *volopt_monitor_resources;
static NJS_TEXLIST *volopt_monitor_textures;
static s32 volopt_monitor_last_tick;

static GinjaModel *volopt_monitor_screen_meshes[4];
s8 volopt_target_slot_used[VOLOPT_MONITOR_SLOTS];
Vec volopt_slot_positions[VOLOPT_MONITOR_SLOTS];

s32 get_monitor_hp(s32 index);

s32 get_monitor_hp(s32 index) {
    return volopt_monitor_stat_table->hp[index];
}

void TBoss3VoloptMonitor::set_model(s32 index) {
    model = volopt_monitor_resources->models[index].model;
}

void TObjEnemyCustom::clear_flags_30() {
    actorFlags &= ~(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE);
}

void TObjEnemyCustom::set_flags_30() {
    actorFlags |= ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE;
}

TBoss3VoloptMonitor::TBoss3VoloptMonitor(TObject *parent, EnemyPlacement *set_data) : TObjEnemyCustom(parent) {
    m_name = TBoss3VoloptMonitor_name;
    apply_set_data(set_data);
    variant = 0;
    timer = 0;
    init_params();
    init_collision_body_parts(this, volopt_monitor_collision, 1);
    set_model(1);
}

TBoss3VoloptMonitor::TBoss3VoloptMonitor(TObjBase *parent, u16 id, s32 index, s32 slot_index, s32 start_timer)
    : TObjEnemyCustom(parent) {
    m_name = TBoss3VoloptMonitor_name;
    entity_id = id;
    set_index = index;
    set_entry = NULL;
    room = parent->room;
    set_group = parent->set_group;
    slot = slot_index;
    variant = slot_index & 3;
    timer = start_timer;
    init_params();
    rotation.y = DEGREES_TO_ANGLE * (f32)((slot_index / VOLOPT_WALL_MONITOR_COUNT) * 60);
    set_model(volopt_monitor_models[0][variant]);
    push_matrix();
    set_matrix_identity(NULL);
    rotate_matrix_y(NULL, rotation.y);
    matrix_mult_vec(NULL, &volopt_monitor_offsets[variant], &position);
    pop_matrix();
    VecCopy(&volopt_slot_positions[slot], &position);
    volopt_slot_positions[slot].y = (slot & 3) == 0 ? 43.0f : 15.0f;
    init_collision_body_parts(this, &volopt_monitor_collision[variant], 1);
    bodies->flags |= COLLISION_BODY_NO_RESPONSE_PLAYER | COLLISION_BODY_NO_RESPONSE_ENEMY;
}

TBoss3VoloptMonitor::~TBoss3VoloptMonitor() {
    free_collision_body_parts(this);
}

void TBoss3VoloptMonitor::init_params() {
    movementParameters = &volopt_monitor_movement;
    volopt_monitor_stats->hp = get_monitor_hp(slot % VOLOPT_WALL_MONITOR_COUNT ? 1 : 0);
    recalc_combat_stats((player_stats *)volopt_monitor_stats, volopt_monitor_stats_b, volopt_monitor_object_params,
                        1.0f, 1.0f);
    hp = hpmax;
    tp = tpmax;
    referenceHp = hp;
    set_param(RT_INDEX_VOL_OPT);
    update_prev_position();
    register_by_id();
    anim_frame = 8.0f * ((1.0f / 32768.0f) * (f32)rand());
    anim_timer = 3.0f * ((1.0f / 32768.0f) * (f32)rand());
    add_target_attributes(TARGET_ATTRIBUTE_MACHINE);
    volopt_target_slot_used[slot] = 0;
    set_actor_flags(0x8000);
    clear_lobby_object_state();
}

void *TBoss3VoloptMonitor::create(EnemyPlacement *set_data) {
    return new TBoss3VoloptMonitor(tl_04, set_data);
}

void TBoss3VoloptMonitor::load_resources() {
    s32 i;
    volopt_monitor_textures = &volopt_monitor_texture_table;
    volopt_monitor_resources = boss3_volopt_resources;
    clear_texlist_names(&volopt_monitor_texture_table);
    psoLoadTexturePvmFile("fe_obj_vo_momitor.gvm", volopt_monitor_textures);
    for (i = 0; i < ARRAY_COUNT(volopt_monitor_screen_meshes); i++) {
        volopt_monitor_screen_meshes[i] =
            get_bml_model(volopt_monitor_resources, volopt_monitor_models[2][i])->ginja_model;
    }
    volopt_monitor_stats = (BossStats *)register_boss(35);
    volopt_monitor_stats_b = dispatch_shared_handler_b(35);
    volopt_monitor_object_params = register_object(35);
    volopt_monitor_stat_table = (MonitorStatTable *)dispatch_shared_handler_a(35);
}

void TBoss3VoloptMonitor::release() {
    if (volopt_monitor_textures != NULL) {
        release_texture_list(volopt_monitor_textures);
        volopt_monitor_textures = NULL;
    }
}

void TBoss3VoloptMonitor::run_task() {
    s32 i;
    s32 in_zone;
    s32 base;
    if (check_demo_mode() == 1) {
        run_demo_task();
        return;
    }
    if (is_actor_dead()) {
        run_death_reaction();
    } else if (was_hit()) {
        run_hit_reaction();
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
    update_prev_position();
    if (!test_actor_flags(ACTOR_FLAG_DEAD)) {
        copy_position();
        submit_cursor_candidate(this, -1);
        minimap_render_dot(&position, RADAR_ENEMY_COLOR, 1, 0);
    }
    if (!(actorFlags & ACTOR_FLAG_DEAD)) {
        if (--anim_timer <= 0) {
            anim_timer = 3;
            if (++anim_frame >= 8) {
                anim_frame = 0;
                if (behavior_flags & 0x10000) {
                    behavior_flags &= ~0x10000;
                } else if ((1.0f / 32768.0f) * (f32)rand() <= 0.1f) {
                    behavior_flags |= 0x10000;
                }
            }
        }
    }
    if (volopt_monitor_last_tick != actor_frame_tick) {
        volopt_monitor_last_tick = actor_frame_tick;
        for (i = 0; i < ARRAY_COUNT(volopt_monitor_screen_meshes); i++) {
            scroll_ginja_mesh_uvs(volopt_monitor_screen_meshes[i], 0, 32, 0, 1);
            PPCSync();
        }
    }
    in_zone = 0;
    if (vol_opt_active_hit_zone >= 0) {
        base = (vol_opt_active_hit_zone / VOLOPT_WALL_MONITOR_COUNT) * VOLOPT_WALL_MONITOR_COUNT;
        if (slot >= base && slot < base + VOLOPT_WALL_MONITOR_COUNT) {
            in_zone = 1;
        }
    }
    if (in_zone != 0) {
        clear_flags_30();
    } else {
        set_flags_30();
    }
    clear_all_status_effects();
}

void TBoss3VoloptMonitor::dispatch_state() {
    switch (mode) {
    case VOLOPT_MONITOR_MODE_WAIT:
        update_wait();
        return;
    case VOLOPT_MONITOR_MODE_IDLE:
        update_idle();
        return;
    case VOLOPT_MONITOR_MODE_HIT:
        update_hit();
        return;
    case VOLOPT_MONITOR_MODE_DESTROYED:
        update_destroyed();
        return;
    }
}

void TBoss3VoloptMonitor::run_demo_task() {}

void TBoss3VoloptMonitor::render() {
    s32 frame;
    s32 aligned;
    if (!(actorFlags & ACTOR_FLAG_HIDDEN) && update_object_view_visibility(400.0f, 40.0f) != 0) {
        if (actorFlags & ACTOR_FLAG_DEAD) {
            set_model(volopt_monitor_models[2][variant]);
            frame = MONITOR_SCREEN_BROKEN;
        } else {
            aligned = 0;
            if (vol_opt_active_hit_zone >= 0 &&
                vol_opt_active_hit_zone / VOLOPT_WALL_MONITOR_COUNT == slot / VOLOPT_WALL_MONITOR_COUNT) {
                aligned = 1;
            }
            if (aligned != 0) {
                set_model(volopt_monitor_models[1][variant]);
                frame = anim_frame + MONITOR_SCREEN_TARGET;
            } else {
                set_model(volopt_monitor_models[0][variant]);
                frame = anim_frame;
                if (behavior_flags & 0x10000) {
                    frame += MONITOR_SCREEN_NOISE;
                }
            }
        }
        volopt_monitor_screen.textures = &volopt_monitor_textures->textures[frame];
        set_texture_list(&volopt_monitor_screen);
        set_draw_list_mask(3);
        push_matrix();
        model_render_flags &= ~0x400;
        rotate_matrix_y(NULL, rotation.y);
        draw_ginja_object(model);
        pop_matrix();
        restore_draw_list_mask();
    }
}

void TBoss3VoloptMonitor::update_hit() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    case ENEMY_CUSTOM_STATE_ENTER:
        behavior_flags |= 1;
        anim_timer = 3;
        anim_frame = 0;
        behavior_flags |= 0x10000;
        play_sound_effect(0x4003BC03, &position, 0, 0);
        damage_player_if_aligned();
        referenceHp = hp;
        timer = 3;
        state = ENEMY_CUSTOM_STATE_RUN;
        break;
    case ENEMY_CUSTOM_STATE_RUN:
        if (--timer <= 0) {
            clear_actor_flags(0x200200);
            this->update_if_active(VOLOPT_MONITOR_MODE_WAIT);
            behavior_flags &= ~1;
        }
        break;
    }
}

void TBoss3VoloptMonitor::update_destroyed() {
    s32 base;
    s32 all;
    s32 j;
    TBoss3VoloptMonitor *other;
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        play_sound_effect(0x4003A804, &position, 0, 0);
        damage_player_if_aligned();
        spawn_effects();
        volopt_target_slot_used[slot] = 1;
        if (slot % VOLOPT_WALL_MONITOR_COUNT > 0) {
            all = 1;
            base = (slot / VOLOPT_WALL_MONITOR_COUNT) * VOLOPT_WALL_MONITOR_COUNT;
            for (j = base + 1; j < base + VOLOPT_WALL_MONITOR_COUNT; j++) {
                if (volopt_target_slot_used[j] == 0) {
                    all = 0;
                }
            }
            if (all != 0) {
                other = (TBoss3VoloptMonitor *)find_entity_by_id(boss3_volopt_monitor_base_actor_id + base);
                if (other != NULL) {
                    other->set_hit_flags_and_notify();
                }
            }
        } else {
            for (j = slot + 1; j < slot + VOLOPT_WALL_MONITOR_COUNT; j++) {
                other = (TBoss3VoloptMonitor *)find_entity_by_id(boss3_volopt_monitor_base_actor_id + j);
                if (other != NULL) {
                    other->set_hit_flags_and_notify();
                }
            }
        }
        state = ENEMY_CUSTOM_STATE_RUN;
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        return;
    case ENEMY_CUSTOM_STATE_RUN:
        break;
    case 2:
        break;
    }
}

void TBoss3VoloptMonitor::update_idle() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    case ENEMY_CUSTOM_STATE_ENTER:
        actorFlags &= ~ACTOR_FLAG_UNTARGETABLE;
        state = ENEMY_CUSTOM_STATE_RUN;
        break;
    case ENEMY_CUSTOM_STATE_RUN:
        break;
    }
}

void TBoss3VoloptMonitor::update_wait() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        actorFlags |= ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN;
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        if (--timer <= 0) {
            run_move_action();
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        actorFlags &= ~(ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN);
        break;
    }
}

void TBoss3VoloptMonitor::damage_player_if_aligned() {
    if (!(behavior_flags & 0x40000) && vol_opt_active_hit_zone >= 0 &&
        vol_opt_active_hit_zone / VOLOPT_WALL_MONITOR_COUNT == slot / VOLOPT_WALL_MONITOR_COUNT) {
        TBoss3VoloptCore::link_photon(attacker_id, 0);
    }
}

void TBoss3VoloptMonitor::spawn_effects() {
    Angle3 angle;
    angle.x = 0;
    angle.y = rotation.y;
    angle.z = 0;
    spawn_directional_particle(&body_center, &angle, (slot & 3) == 0 ? 98 : 97);
    spawn_particle_effect(&body_center, 69);
}

void TBoss3VoloptMonitor::set_hit_flags_and_notify() {
    behavior_flags |= 0x40000;
    set_actor_flags(ACTOR_FLAG_DEAD);
    run_death_reaction();
}
