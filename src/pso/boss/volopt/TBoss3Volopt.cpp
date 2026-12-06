#define TOBJECT_OUT_OF_LINE_HELPERS
#include "pso/camera/TCameraFollow.h"
#include "pso/object/TObjRoomId.h"
#include "pso/system/memory.h"
#include "pso/system/SoundEffect.h"
#include "pso/enemy/EnemyTargeting.h"
#include "pso/map/FloorArea.h"
#include "pso/network/client_id.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/system/task/TObject.h"
#include "types.h"
#include "pso/render/NinjaUtil.h"
#include "pso/system/PadRumble.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/volopt/TBoss3VoloptCore.h"
#include "pso/boss/volopt/TBoss3VoloptCtrl.h"
#include "pso/boss/volopt/TBoss3VoloptHiraisin.h"
#include "pso/boss/volopt/TBoss3VoloptMonitor.h"
#include "pso/boss/volopt/TBoss3VoloptP01.h"
#include "pso/boss/volopt/TBoss3VoloptP02.h"
#include "pso/boss/darkfalz/TBoss4DarkFalz.h"
#include "pso/boss/TBoss3VoloptMusicTrigger.h"
#include "pso/boss/volopt/TBoss3VoloptFadeIn.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include <ginja/AngleLookup.h>
#include "pso/camera/CameraHelpers.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/render/TFogCtrl.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/audio/MusicControl.h"
#include "pso/network/TLobby.h"
#include "pso/network/TGameProtocol.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/enemy/gyaranzo/TObjGyaranzoMissile.h"
#include "pso/boss/volopt/TObjVoloptCage.h"
#include "pso/boss/volopt/TObjVoloptPillar.h"
#include "pso/boss/volopt/TObjVoloptShutter.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/system/byteswap.h"
#include "pso/system/vector.h"
#include "pso/quest/QuestStoryFlags.h"
#include "pso/system/task/TMainTask.h"
#include "pso/object/ruins/TOCapsuleAncient01.h"
#include "pso/object/base/ActorCollision.h"
#include <stdlib.h>
#include "pso/object/base/TObjChara.h"
#include <ginja/MemoryMove.h>
#include "pso/object/base/TObjBase.h"
#include "pso/system/SoundEffect.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include "pso/player/PlayerCommands.h"
#include "pso/object/door/TODoorVoShip.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/ui/hud/SplitScreenQuery.h"
#include "AngleUnits.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "fused.h"

static const char *bm_boss3_volopt_model_names[] = {
    "fe_obj_hira_kage.nj",
    "fe_obj_vo_mo_dai_aka.gj",
    "fe_obj_vo_mo_dai_ao.gj",
    "fe_obj_vo_mo_dai_hakai.gj",
    "fe_obj_vo_mo_sho01_aka.gj",
    "fe_obj_vo_mo_sho01_ao.gj",
    "fe_obj_vo_mo_sho01_hakai.gj",
    "fe_obj_vo_mo_sho02_aka.gj",
    "fe_obj_vo_mo_sho02_ao.gj",
    "fe_obj_vo_mo_sho02_hakai.gj",
    "fe_obj_vo_mo_sho03_aka.gj",
    "fe_obj_vo_mo_sho03_ao.gj",
    "fe_obj_vo_mo_sho03_hakai.gj",
    "fe_obj_vo_futa_moto.nj",
    "fe_obj_vo_tenjo_hahen01.nj",
    "fe_obj_vo_tenjo_hahen02.nj",
    "fs_obj_hiraishin_a.nj",
    "me5p01_y_all.nj",
    "me5p02_y_cage.nj",
    "me5p02_y_all.nj",
    "me5p02_y_all_parts.nj",
    "me5p02_y_broken01.nj",
    "me5p02_y_missile.nj",
    "me5p02_y_pillar.nj",
    "me5_y_all.nj",
    NULL,
};

static const char *bm_boss3_volopt_motion_names[] = {
    "attack_me5p01_y_all.njm",   "b_attack_me5p02_y_all.njm", "damage_me5_y_all.njm",
    "damage_me5p01_y_all.njm",   "damage_me5p02_y_all.njm",   "death_me5p02_y_all.njm",
    "fs_obj_hiraishin_a.njm",    "fs_obj_hiraishin_b.njm",    "fs_obj_hiraishin_c.njm",
    "f_attack_me5p02_y_all.njm", "l_attack_me5p02_y_all.njm", "r_attack_me5p02_y_all.njm",
    "start_me5p01_y_all.njm",    "start_me5p02_y_all.njm",    "wait_me5_y_all.njm",
    "wait_me5p01_y_all.njm",     "wait_me5p02_y_all.njm",     NULL,
};

static BmlResourceDescriptor bm_boss3_volopt_resource_descriptor = {
    "bm_boss3_volopt.bml", bm_boss3_volopt_model_names, bm_boss3_volopt_motion_names, 25, 17,
};

static const char *bm_boss3_volopt_ap_model_names[] = {
    "fe_obj_hira_kage.nj",
    "fe_obj_vo_mo_dai_aka.gj",
    "fe_obj_vo_mo_dai_ao.gj",
    "fe_obj_vo_mo_dai_hakai.gj",
    "fe_obj_vo_mo_sho01_aka.gj",
    "fe_obj_vo_mo_sho01_ao.gj",
    "fe_obj_vo_mo_sho01_hakai.gj",
    "fe_obj_vo_mo_sho02_aka.gj",
    "fe_obj_vo_mo_sho02_ao.gj",
    "fe_obj_vo_mo_sho02_hakai.gj",
    "fe_obj_vo_mo_sho03_aka.gj",
    "fe_obj_vo_mo_sho03_ao.gj",
    "fe_obj_vo_mo_sho03_hakai.gj",
    "fe_obj_vo_futa_moto.nj",
    "fe_obj_vo_tenjo_hahen01.nj",
    "fe_obj_vo_tenjo_hahen02.nj",
    "fs_obj_hiraishin_a.nj",
    "me5p01_y_all.nj",
    "me5p02_y_cage.nj",
    "me5p02_y_all.nj",
    "me5p02_y_all_parts.nj",
    "me5p02_y_broken01.nj",
    "me5p02_y_missile.nj",
    "me5p02_y_pillar.nj",
    "me5_y_all.nj",
    NULL,
};

static const char *bm_boss3_volopt_ap_motion_names[] = {
    "attack_me5p01_y_all.njm",   "b_attack_me5p02_y_all.njm", "damage_me5_y_all.njm",
    "damage_me5p01_y_all.njm",   "damage_me5p02_y_all.njm",   "death_me5p02_y_all.njm",
    "fs_obj_hiraishin_a.njm",    "fs_obj_hiraishin_b.njm",    "fs_obj_hiraishin_c.njm",
    "f_attack_me5p02_y_all.njm", "l_attack_me5p02_y_all.njm", "r_attack_me5p02_y_all.njm",
    "start_me5p01_y_all.njm",    "start_me5p02_y_all.njm",    "wait_me5_y_all.njm",
    "wait_me5p01_y_all.njm",     "wait_me5p02_y_all.njm",     NULL,
};

static BmlResourceDescriptor bm_boss3_volopt_ap_resource_descriptor = {
    "bm_boss3_volopt_ap.bml", bm_boss3_volopt_ap_model_names, bm_boss3_volopt_ap_motion_names, 25, 17,
};

static u16 volopt_target_entity_ids[VOLOPT_WALL_COUNT] = { NO_ENTITY_ID, NO_ENTITY_ID, NO_ENTITY_ID,
                                                           NO_ENTITY_ID, NO_ENTITY_ID, NO_ENTITY_ID };
static Vec boss3_volopt_intro_camera_poses[4] = {
    { 0.0f, 20.0f, -4890.0f },
    { 0.0f, 20.0f, -6000.0f },
    { 0.0f, 20.0f, -4890.0f },
    { 0.0f, 20.0f, -6000.0f },
};
static Vec volopt_phase2_player_positions[4] = {
    { 0.0f, 0.0f, -5090.0f },
    { 0.0f, 0.0f, -4910.0f },
    { -90.0f, 0.0f, -5000.0f },
    { 90.0f, 0.0f, -5000.0f },
};
static s32 volopt_phase2_player_angles[4] = { 0, ANGLE_DEGREES(180), ANGLE_DEGREES(90), ANGLE_DEGREES(270) };

u16 volopt_cage_id = NO_ENTITY_ID;
s32 volopt_cage_group = 0xFFFF;
u16 volopt_p02_id = NO_ENTITY_ID;
u16 volopt_hiraisin_id = NO_ENTITY_ID;
u16 volopt_core_id = NO_ENTITY_ID;
static const char *TBoss3Volopt_name = "TBoss3Volopt";

BmlResource *boss3_volopt_resources;
s32 vol_opt_active_hit_zone;
u16 boss3_volopt_monitor_base_actor_id;
static s32 lbl_805D4C1C;
static Vec *volopt_camera_focus;
s32 volopt_death_active;
s32 volopt_breakup_flag;
s32 volopt_resources_loaded;
static VoloptCameraParams *volopt_phase1_camera;
static VoloptCameraParams *volopt_phase2_camera;
static VoloptCameraParams *volopt_cage_camera;
s32 boss3_volopt_cage_flag;
static s32 volopt_v2_mode;
s32 volopt_p01_tech;
static s32 volopt_candidate_count;

Vec boss3_volopt_spawn_pos;
static s8 volopt_p01_order[VOLOPT_WALL_COUNT];
static Vec boss3_volopt_seq2_camera_position;
static Vec boss3_volopt_seq2_camera_target;
static Vec boss3_volopt_seq4_camera_position;
static Vec boss3_volopt_seq4_camera_target;
TObjPlayer *TBoss3Volopt::candidate_players[5];

TBoss3VoloptCore *TBoss3VoloptCore::create(TBoss3Volopt *parent, u16 id, s32 group) {
    return new TBoss3VoloptCore(parent, id, group);
}

BOOL TBoss3VoloptCore::is_mode_0() {
    return mode == VOLOPT_CORE_MODE_FREEZE;
}

BOOL TBoss3VoloptP02::can_action_wait() {
    return !(behavior_flags & VOLOPT_P02_PART_D_BROKEN);
}

BOOL TBoss3VoloptP02::can_action() {
    return !(behavior_flags & VOLOPT_P02_PART_B_BROKEN);
}

BOOL TBoss3VoloptP02::can_trigger() {
    return !(behavior_flags & VOLOPT_P02_PART_C_BROKEN);
}

BOOL TBoss3VoloptP02::can_set_motion() {
    return !(behavior_flags & VOLOPT_P02_PART_A_BROKEN);
}

BOOL TBoss3VoloptP02::is_mode_0() {
    return mode == VOLOPT_P02_MODE_IDLE;
}

int TBoss3VoloptP01::is_broken() {
    return (behavior_flags >> 18) & 1;
}

void TObject::pause_update() {
    m_flags |= PAUSE_UPDATE;
}

BOOL TObject::check_value_equals(const char *name) const {
    return m_name == name;
}

void clear_volopt_cage_flag() {
    boss3_volopt_cage_flag = 0;
}

u16 TBoss3Volopt::get_part_id(s32 index) {
    return entity_id + index;
}

s32 TBoss3Volopt::get_part_group(s32 index) {
    return set_index + index;
}

BOOL TBoss3Volopt::is_v2_mode() {
    return volopt_v2_mode;
}

void TBoss3VoloptAttackPacket::init() {
    header.subcommand = SUBCMD_6x84_VOL_OPT_BOSS_ACTIONS;
    header.size = 4;
}

void TBoss3VoloptAttackPacket::send() {
    swap();
    send_subcommand(this);
}

void TBoss3VoloptTargetsPacket::init() {
    header.subcommand = SUBCMD_6x16_VOL_OPT_BOSS_ACTIONS;
    header.size = 3;
}

void TBoss3VoloptTargetsPacket::send() {
    swap();
    send_subcommand(this);
}

void TBoss3VoloptActionPacket::init() {
    header.subcommand = SUBCMD_6x15_VOL_OPT_BOSS_ACTIONS;
    header.size = 3;
}

void TBoss3VoloptActionPacket::send() {
    swap();
    send_subcommand(this);
}

void TBoss3VoloptActionPacket::swap() {
    ((G_ClientIDHeader *)&header)->bswap();
    bswap_16((u16 *)&action);
    bswap_16(&target_id);
    bswap_16((u16 *)&param);
    bswap_16((u16 *)&moves);
}

void TBoss3VoloptTargetsPacket::swap() {
    ((G_ClientIDHeader *)&header)->bswap();
    bswap_16((u16 *)&count);
}

void TBoss3VoloptPositionPacket::init() {
    header.subcommand = SUBCMD_6x17_SET_ENTITY_POSITION_AND_ANGLE;
    header.size = 5;
}

void TBoss3VoloptPositionPacket::send() {
    swap();
    send_subcommand(this);
}

void TBoss3VoloptPositionPacket::swap() {
    ((G_ClientIDHeader *)&header)->bswap();
    bswap_32((u32 *)&rotation_y);
    bswap_32((u32 *)&pos.x);
    bswap_32((u32 *)&pos.y);
    bswap_32((u32 *)&pos.z);
}

void TBoss3VoloptAttackPacket::swap() {
    ((G_ClientIDHeader *)&header)->bswap();
    bswap_16((u16 *)&tech);
    bswap_16((u16 *)&count);
    bswap_16((u16 *)&reserved);
}

void VoloptPhase2Message::swap() {
    s32 i;
    ((G_ClientIDHeader *)&header)->bswap();
    bswap_16((u16 *)&mode);
    for (i = 0; i < ARRAY_COUNT(delays); i++) {
        bswap_16((u16 *)&delays[i]);
    }
}

s32 TObjPlayer::get_area() {
    return current_area;
}

void TObjEnemy::register_by_id() {
    this->register_object_by_id();
}

TBoss3Volopt::TBoss3Volopt(EnemyPlacement *set_data) : TObjEnemyCustom(tl_04) {
    m_name = TBoss3Volopt_name;
    apply_set_data(set_data);
    register_by_id();
    move_to_arena(0);
    VecCopy(&position, VecCopy(&body_center, &boss3_volopt_spawn_pos));
    actorFlags |= ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_HIDDEN | ACTOR_FLAG_INVULNERABLE;
    volopt_cage_id = get_part_id(32);
    volopt_cage_group = get_part_group(32);
    next_action = VOLOPT_MODE_SPAWN_PARTS;
    mode = VOLOPT_MODE_SPAWN_PARTS;
    pad_3bc = 0;
    set_story_flag_or_send_quest_flag(STORY_FLAG_VOL_OPT_APPEARED);
    volopt_camera_focus = NULL;
    volopt_p01_tech = VOLOPT_P01_TECH_NONE;
    clear_lobby_object_state();
}

TBoss3Volopt::~TBoss3Volopt() {
    s32 i;
    if (is_death_active()) {
        send_entity_set_flags();
    }
    vol_opt_active_hit_zone = 0xFFFF;
    volopt_cage_id = NO_ENTITY_ID;
    volopt_cage_group = 0xFFFF;
    volopt_p02_id = NO_ENTITY_ID;
    volopt_hiraisin_id = NO_ENTITY_ID;
    for (i = 0; i < ARRAY_COUNT(volopt_target_entity_ids); i++) {
        volopt_target_entity_ids[i] = NO_ENTITY_ID;
    }
    volopt_core_id = NO_ENTITY_ID;
}

void TBoss3Volopt::load_resources() {
    s32 v2;
    BmlResource *resource;
    v2 = TObjEneDD::check_v2_mode();
    if (v2 != 0) {
        resource = new BmlResource(5, &bm_boss3_volopt_ap_resource_descriptor, 0, 0, NULL);
        boss3_volopt_resources = resource;
    } else {
        resource = new BmlResource(5, &bm_boss3_volopt_resource_descriptor, 0, 0, NULL);
        boss3_volopt_resources = resource;
    }
    volopt_v2_mode = v2;
    TBoss3VoloptP01::init_breakup_effect();
    TBoss3VoloptCore::load_resources();
    TBoss3VoloptP02::load_resources();
    TBoss3VoloptHiraisin::init_models();
    TBoss3VoloptMonitor::load_resources();
    volopt_shutter_model_b = boss3_volopt_resources->models[13].model->model;
    volopt_shutter_model_a = boss3_volopt_resources->models[13].model->child->model;
    volopt_shutter_global_param = boss3_volopt_resources->models[13].texlist;
    TObjVoloptPillar::cache_target_values();
    TObjVoloptCage::init_break_model();
    volopt_p02_id = NO_ENTITY_ID;
    volopt_resources_loaded = 0;
    volopt_phase1_camera = (VoloptCameraParams *)dispatch_shared_handler_a(39);
    volopt_phase2_camera = (VoloptCameraParams *)dispatch_shared_handler_a(40);
    volopt_cage_camera = (VoloptCameraParams *)dispatch_shared_handler_a(41);
}

void TBoss3Volopt::free_parts() {
    TObjVoloptCage::destroy();
    if (boss3_volopt_resources != NULL) {
        delete boss3_volopt_resources;
        boss3_volopt_resources = NULL;
    }
    TBoss3VoloptP01::destroy();
    TBoss3VoloptCore::release();
    TBoss3VoloptP02::free_resources();
    TBoss3VoloptHiraisin::destroy();
    TBoss3VoloptMonitor::release();
}

void *TBoss3Volopt::create(EnemyPlacement *set_data) {
    return new TBoss3Volopt(set_data);
}

void TBoss3Volopt::run_task() {
    if (test_actor_flags(ACTOR_FLAG_DEAD)) {
        queue_destruction();
        return;
    }
    if (test_actor_flags(ACTOR_FLAG_ACTION_HOLD)) {
        if (this->add_status_effect_timer(STATUS_SLOT_ACTION_HOLD, -1) <= 0) {
            status_effects[STATUS_SLOT_ACTION_HOLD].clear();
            clear_actor_flags(ACTOR_FLAG_ACTION_HOLD);
        }
    } else {
        if (next_action != mode) {
            if ((s32)state != ENEMY_CUSTOM_STATE_LEAVE) {
                state = ENEMY_CUSTOM_STATE_LEAVE;
                dispatch_mode();
            }
            mode = next_action;
            state = ENEMY_CUSTOM_STATE_ENTER;
        }
        dispatch_mode();
    }
}

void TBoss3Volopt::dispatch_mode() {
    VoloptCameraParams *camera;
    switch (mode) {
    case VOLOPT_MODE_SPAWN_PARTS:
        spawn_parts();
        break;
    case VOLOPT_MODE_INTRO_CUTSCENE:
        update_intro_cutscene();
        play_persistent_sound(0x4003C600, this, NULL, 0, 0);
        break;
    case VOLOPT_MODE_PHASE1:
        update_phase1();
        camera = volopt_phase1_camera;
        if (camera->enabled != 0) {
            boss3_volopt_seq2_camera_position.x = 0.0f;
            boss3_volopt_seq2_camera_position.y = camera->position_y;
            boss3_volopt_seq2_camera_position.z = camera->position_z;
            boss3_volopt_seq2_camera_target.x = 0.0f;
            boss3_volopt_seq2_camera_target.y = camera->target_y;
            boss3_volopt_seq2_camera_target.z = camera->target_z;
            request_follow_camera_offsets(&boss3_volopt_seq2_camera_position, &boss3_volopt_seq2_camera_target,
                                          CAMERA_ALL_VIEWS);
        }
        break;
    case VOLOPT_MODE_PHASE2_INTRO:
        update_phase2_intro();
        play_persistent_sound(0x4003C601, this, NULL, 0, 0);
        break;
    case VOLOPT_MODE_PHASE2:
        update_phase2();
        if (boss3_volopt_cage_flag != 0) {
            camera = volopt_cage_camera;
        } else {
            camera = volopt_phase2_camera;
        }
        if (camera->enabled != 0) {
            boss3_volopt_seq4_camera_position.x = 0.0f;
            boss3_volopt_seq4_camera_position.y = camera->position_y;
            boss3_volopt_seq4_camera_position.z = camera->position_z;
            boss3_volopt_seq4_camera_target.x = 0.0f;
            boss3_volopt_seq4_camera_target.y = camera->target_y;
            boss3_volopt_seq4_camera_target.z = camera->target_z;
            request_follow_camera_offsets(&boss3_volopt_seq4_camera_position, &boss3_volopt_seq4_camera_target,
                                          CAMERA_ALL_VIEWS);
        }
        break;
    case VOLOPT_MODE_DEAD:
        break;
    }
}

void TBoss3Volopt::render() {}

void TBoss3Volopt::move_to_arena(s32 phase2) {
    s32 allowed;
    s32 i;
    TObjPlayer *player;
    f32 z;

    boss3_volopt_spawn_pos.x = 0.0f;
    boss3_volopt_spawn_pos.y = 0.0f;
    z = 0.0f;
    if (phase2 != 0) {
        z = -5000.0f;
    }
    boss3_volopt_spawn_pos.z = z;
    allowed = 0;
    if (get_main_phase() == MAIN_PHASE_ONLINE) {
        if (is_local_client_floor_leader()) {
            allowed = 1;
        }
    } else {
        allowed = 1;
    }
    if (allowed != 0) {
        if (phase2 != 0) {
            for (i = 0; i < registered_player_count; i++) {
                player = TObjPlayer::get_player_data(i);
                if (player != NULL && get_entity_id_kind(player->get_entity_id()) == FIRST_PLAYER_ID &&
                    player->get_area() == AREA_VOL_OPT) {
                    send_position(player, &volopt_phase2_player_positions[i], volopt_phase2_player_angles[i]);
                }
            }
        }
        push_actors_out(phase2);
    }
}

void TBoss3Volopt::select_phase1_attack() {
    TBoss3VoloptCore *core;
    TBoss3VoloptActionPacket move_core;
    TBoss3VoloptActionPacket release_core;
    TBoss3VoloptAttackPacket attack;
    TBoss3VoloptActionPacket move_core_v1;
    TBoss3VoloptActionPacket release_core_v1;
    TBoss3VoloptTargetsPacket targets;
    s32 i;
    s32 found;
    s32 moves;
    s32 count;
    s32 count_v1;

    if (are_p01s_idle() && find_nearest_visible_player(this, 0, 400.0f) != NO_ENTITY_ID) {
        if (attack_delay > 0) {
            attack_delay--;
        } else if (is_v2_mode()) {
            switch (attack_step) {
            case VOLOPT_PHASE1_ATTACK_STEP_MOVE_CORE:
                found = 0;
                for (i = 0; i < VOLOPT_WALL_COUNT; i++) {
                    if (volopt_target_slot_used[i * VOLOPT_WALL_MONITOR_COUNT] == 0) {
                        found = 1;
                    }
                }
                if (found != 0) {
                    if ((core = (TBoss3VoloptCore *)find_entity_by_id(volopt_core_id)) != NULL && core->is_mode_0()) {
                        moves = (s32)(2.0f * random_ratio()) + 2;
                        move_core.init();
                        move_core.header.entity_id = entity_id;
                        move_core.action = VOLOPT_ACTION_MOVE_CORE;
                        move_core.param = core_slot;
                        move_core.moves = moves;
                        move_core.send();
                        core_slot -= moves;
                        if (core_slot < 0) {
                            core_slot += VOLOPT_WALL_COUNT;
                        }
                        attack_delay = 30;
                        attack_step = VOLOPT_PHASE1_ATTACK_STEP_WAIT_CORE;
                    }
                } else {
                    attack_step = VOLOPT_PHASE1_ATTACK_STEP_RESET_TRIES;
                }
                break;
            case VOLOPT_PHASE1_ATTACK_STEP_WAIT_CORE:
                if (boss3_volopt_core_active_flag != 0) {
                    attack_step = VOLOPT_PHASE1_ATTACK_STEP_RESET_TRIES;
                }
                break;
            case VOLOPT_PHASE1_ATTACK_STEP_RESET_TRIES:
                breakup_tries = 0;
                volopt_breakup_flag = 0;
                attack_step = VOLOPT_PHASE1_ATTACK_STEP_P01_ATTACK;
                break;
            case VOLOPT_PHASE1_ATTACK_STEP_P01_ATTACK:
                if (volopt_breakup_flag == 1 || breakup_tries >= 2) {
                    volopt_breakup_flag = 1;
                    release_core.init();
                    release_core.header.entity_id = entity_id;
                    release_core.action = VOLOPT_ACTION_RELEASE_CORE;
                    release_core.send();
                    attack_step = VOLOPT_PHASE1_ATTACK_STEP_MOVE_CORE;
                    attack_delay = 30;
                } else {
                    breakup_tries++;
                    count = shuffle_p01_order();
                    attack.init();
                    attack.header.entity_id = entity_id;
                    attack.count = max_targets < count ? max_targets : count;
                    attack.tech = VOLOPT_P01_TECH_COUNT * random_ratio();
                    move_data(attack.order, volopt_p01_order, sizeof(volopt_p01_order));
                    attack.send();
                    if (max_targets < 5) {
                        max_targets++;
                    }
                    attack_delay = 30;
                }
                break;
            }
        } else {
            switch (attack_step) {
            case VOLOPT_PHASE1_ATTACK_STEP_MOVE_CORE:
                found = 0;
                for (i = 0; i < VOLOPT_WALL_COUNT; i++) {
                    if (volopt_target_slot_used[i * VOLOPT_WALL_MONITOR_COUNT] == 0) {
                        found = 1;
                    }
                }
                if (found != 0) {
                    if ((core = (TBoss3VoloptCore *)find_entity_by_id(volopt_core_id)) != NULL && core->is_mode_0()) {
                        moves = (s32)(2.0f * random_ratio()) + 2;
                        move_core_v1.init();
                        move_core_v1.header.entity_id = entity_id;
                        move_core_v1.action = VOLOPT_ACTION_MOVE_CORE;
                        move_core_v1.param = core_slot;
                        move_core_v1.moves = moves;
                        move_core_v1.send();
                        core_slot -= moves;
                        if (core_slot < 0) {
                            core_slot += VOLOPT_WALL_COUNT;
                        }
                        attack_delay = 30;
                        attack_step = VOLOPT_PHASE1_ATTACK_STEP_WAIT_CORE;
                    }
                } else {
                    attack_step = VOLOPT_PHASE1_ATTACK_STEP_RESET_TRIES;
                }
                break;
            case VOLOPT_PHASE1_ATTACK_STEP_WAIT_CORE:
                if (boss3_volopt_core_active_flag != 0) {
                    attack_step = VOLOPT_PHASE1_ATTACK_STEP_RESET_TRIES;
                }
                break;
            case VOLOPT_PHASE1_ATTACK_STEP_RESET_TRIES:
                breakup_tries = 0;
                volopt_breakup_flag = 0;
                attack_step = VOLOPT_PHASE1_ATTACK_STEP_P01_ATTACK;
                break;
            case VOLOPT_PHASE1_ATTACK_STEP_P01_ATTACK:
                if (volopt_breakup_flag == 1 || breakup_tries >= 2) {
                    volopt_breakup_flag = 1;
                    release_core_v1.init();
                    release_core_v1.header.entity_id = entity_id;
                    release_core_v1.action = VOLOPT_ACTION_RELEASE_CORE;
                    release_core_v1.send();
                    attack_step = VOLOPT_PHASE1_ATTACK_STEP_MOVE_CORE;
                    attack_delay = 30;
                } else {
                    breakup_tries++;
                    count_v1 = shuffle_p01_order();
                    targets.init();
                    targets.header.entity_id = entity_id;
                    targets.count = max_targets < count_v1 ? max_targets : count_v1;
                    move_data(targets.order, volopt_p01_order, sizeof(volopt_p01_order));
                    targets.send();
                    if (max_targets < 5) {
                        max_targets++;
                    }
                    attack_delay = 30;
                }
                break;
            }
        }
    }
}

void TBoss3Volopt::select_phase2_attack() {
    TBoss3VoloptP02 *p02;
    if (!is_p02_idle()) {
        return;
    }
    if (find_nearest_visible_player(this, 0, 400.0f) == NO_ENTITY_ID) {
        return;
    }
    if (attack_delay > 0) {
        attack_delay--;
        return;
    }
    p02 = (TBoss3VoloptP02 *)find_entity_by_id(volopt_p02_id);
    if (p02 == NULL) {
        return;
    }
    if (is_v2_mode()) {
        s32 kinds[5];
        f32 thresholds[5];
        f32 total = 0.0f;
        u16 target;
        s32 n = 0;
        if (p02->can_action_wait()) {
            total += 0.27f;
            thresholds[0] = 0.27f;
            kinds[n++] = VOLOPT_PHASE2_ATTACK_STEP_BACK_ATTACK;
        }
        if (p02->can_action()) {
            thresholds[n] = 0.15f + total;
            total += 0.15f;
            kinds[n++] = VOLOPT_PHASE2_ATTACK_STEP_ATTACK;
            thresholds[n] = 0.2f + total;
            total += 0.2f;
            kinds[n++] = VOLOPT_PHASE2_ATTACK_STEP_RING_ATTACK;
        }
        if (p02->can_trigger()) {
            thresholds[n] = 0.18f + total;
            total += 0.18f;
            kinds[n++] = VOLOPT_PHASE2_ATTACK_STEP_PILLAR_HEAL;
        }
        if (p02->can_set_motion()) {
            thresholds[n] = 0.2f + total;
            total += 0.2f;
            kinds[n++] = VOLOPT_PHASE2_ATTACK_STEP_FRONT_ATTACK;
        }
        if (n == 0) {
            return;
        }
        {
            f32 roll = total * random_ratio();
            s32 i;
            attack_step = VOLOPT_PHASE2_ATTACK_STEP_NONE;
            for (i = 0; i < n; i++) {
                if (thresholds[i] >= roll) {
                    attack_step = kinds[i];
                    break;
                }
            }
        }
        attack_count++;
        if (attack_count >= 3) {
            attack_count = 0;
            target = find_random_player();
        } else {
            target = find_strongest_player();
        }
        targetId = target;
        switch (attack_step) {
        case VOLOPT_PHASE2_ATTACK_STEP_BACK_ATTACK:
            if (p02->can_action_wait()) {
                TBoss3VoloptActionPacket packet;
                packet.init();
                packet.header.entity_id = entity_id;
                packet.action = VOLOPT_ACTION_P02_BACK_ATTACK;
                packet.target_id = target;
                packet.send();
                attack_delay = __fmadds(30.0f, (f32)p02->count_dead_parts(), 30.0f);
            }
            attack_step++;
            return;
        case VOLOPT_PHASE2_ATTACK_STEP_ATTACK:
            if (p02->can_action() && targetId != NO_ENTITY_ID) {
                TBoss3VoloptActionPacket packet;
                packet.init();
                packet.header.entity_id = entity_id;
                packet.action = VOLOPT_ACTION_P02_ATTACK;
                if (is_v2_mode()) {
                    TBoss3VoloptP02::send_random_params();
                }
                packet.target_id = target;
                packet.send();
                attack_delay = __fmadds(30.0f, (f32)p02->count_dead_parts(), 30.0f);
            }
            attack_step++;
            return;
        case VOLOPT_PHASE2_ATTACK_STEP_PILLAR_HEAL:
            if (p02->can_trigger()) {
                TBoss3VoloptActionPacket packet;
                packet.init();
                packet.header.entity_id = entity_id;
                packet.action = VOLOPT_ACTION_P02_PILLAR_HEAL;
                packet.send();
                attack_delay = __fmadds(30.0f, (f32)p02->count_dead_parts(), 30.0f);
            }
            attack_step++;
            return;
        case VOLOPT_PHASE2_ATTACK_STEP_FRONT_ATTACK:
            if (p02->can_set_motion() && target != NO_ENTITY_ID) {
                TBoss3VoloptActionPacket packet;
                packet.init();
                packet.header.entity_id = entity_id;
                packet.action = VOLOPT_ACTION_P02_FRONT_ATTACK;
                packet.target_id = target;
                packet.send();
                attack_delay = __fmadds(30.0f, (f32)p02->count_dead_parts(), 30.0f);
            }
            attack_step = VOLOPT_PHASE2_ATTACK_STEP_BACK_ATTACK;
            return;
        case VOLOPT_PHASE2_ATTACK_STEP_RING_ATTACK:
            if (p02->can_action()) {
                TBoss3VoloptActionPacket packet;
                packet.init();
                packet.header.entity_id = entity_id;
                packet.action = VOLOPT_ACTION_P02_RING_ATTACK;
                packet.param = 40.0f * random_ratio();
                packet.send();
                attack_delay = __fmadds(30.0f, (f32)p02->count_dead_parts(), 30.0f);
            }
            return;
        }
    } else {
        switch (attack_step) {
        case VOLOPT_PHASE2_ATTACK_STEP_BACK_ATTACK:
            if (p02->can_action_wait()) {
                TBoss3VoloptActionPacket packet;
                packet.init();
                packet.header.entity_id = entity_id;
                packet.action = VOLOPT_ACTION_P02_BACK_ATTACK;
                packet.target_id = p02->find_facing_player();
                packet.send();
                attack_delay = __fmadds(30.0f, (f32)p02->count_dead_parts(), 30.0f);
            }
            attack_step++;
            return;
        case VOLOPT_PHASE2_ATTACK_STEP_ATTACK:
            if (p02->can_action()) {
                u16 target = find_nearest_visible_player(this, 0, 400.0f);
                if (target != NO_ENTITY_ID) {
                    TBoss3VoloptActionPacket packet;
                    packet.init();
                    packet.header.entity_id = entity_id;
                    packet.action = VOLOPT_ACTION_P02_ATTACK;
                    if (is_v2_mode()) {
                        TBoss3VoloptP02::send_random_params();
                    }
                    packet.target_id = target;
                    packet.send();
                    attack_delay = __fmadds(30.0f, (f32)p02->count_dead_parts(), 30.0f);
                }
            }
            attack_step++;
            return;
        case VOLOPT_PHASE2_ATTACK_STEP_PILLAR_HEAL:
            if (p02->can_trigger()) {
                TBoss3VoloptActionPacket packet;
                packet.init();
                packet.header.entity_id = entity_id;
                packet.action = VOLOPT_ACTION_P02_PILLAR_HEAL;
                packet.send();
                attack_delay = __fmadds(30.0f, (f32)p02->count_dead_parts(), 30.0f);
            }
            attack_step++;
            return;
        case VOLOPT_PHASE2_ATTACK_STEP_FRONT_ATTACK:
            if (p02->can_set_motion()) {
                u16 target = find_nearest_visible_player(this, 0, 400.0f);
                if (target != NO_ENTITY_ID) {
                    TBoss3VoloptActionPacket packet;
                    packet.init();
                    packet.header.entity_id = entity_id;
                    packet.action = VOLOPT_ACTION_P02_FRONT_ATTACK;
                    packet.target_id = target;
                    packet.send();
                    attack_delay = __fmadds(30.0f, (f32)p02->count_dead_parts(), 30.0f);
                }
            }
            attack_step = VOLOPT_PHASE2_ATTACK_STEP_BACK_ATTACK;
            return;
        case VOLOPT_PHASE2_ATTACK_STEP_RING_ATTACK:
            if (p02->can_action()) {
                TBoss3VoloptActionPacket packet;
                packet.init();
                packet.header.entity_id = entity_id;
                packet.action = VOLOPT_ACTION_P02_RING_ATTACK;
                packet.param = 40.0f * random_ratio();
                packet.send();
                attack_delay = __fmadds(30.0f, (f32)p02->count_dead_parts(), 30.0f);
            }
            return;
        }
    }
}

void TBoss3Volopt::start_phase1() {
    in_phase2 = 0;
    vol_opt_active_hit_zone = -1;
    move_to_arena(0);
    core_slot = 4;
    attack_step = VOLOPT_PHASE1_ATTACK_STEP_MOVE_CORE;
    attack_delay = 0;
    pad_3f4 = 0;
    breakup_tries = 0;
    pad_3fa = 0;
    lbl_805D4C1C = 0;
    pad_400 = 1;
    max_targets = 2;
    volopt_death_active = 0;
    play_area_music("vol_opt1.adx");
    volopt_resources_loaded = 1;
}

void TBoss3Volopt::start_phase2() {
    in_phase2 = 1;
    TObjEnemyCustom *p02 = (TObjEnemyCustom *)find_entity_by_id(volopt_p02_id);
    if (p02 != NULL) {
        p02->start_appear();
    }
    move_to_arena(1);
    VecCopy(&position, VecCopy(&body_center, &boss3_volopt_spawn_pos));
    attack_step = VOLOPT_PHASE2_ATTACK_STEP_BACK_ATTACK;
    attack_delay = 0;
    clear_volopt_cage_flag();
    play_area_music("vol_opt2.adx");
    attack_count = 0;
}

void TBoss3Volopt::update_intro_cutscene() {
    CameraPlayback first;
    CameraPlayback second;
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        start_phase1();
        TObjPlayer::freeze_all_players();
        TWindowCtrl::suppress_all_slots();
        {
            TBoss3VoloptHiraisin *hiraisin = (TBoss3VoloptHiraisin *)find_entity_by_id(volopt_hiraisin_id);
            if (hiraisin != NULL) {
                hiraisin->exclude_from_lock_on();
            }
        }
        state_timer = 210;
        TFogCtrl::apply_all(10, 0);
        first.index = 0;
        first.bank = 1;
        first.flags = 0;
        first.frame = 0.0f;
        first.frame_step = 0.0f;
        activate_camera_mode(CAMERA_MODE_SCRIPTED);
        first.play(ANGLE_DEGREES(55));
        state = VOLOPT_INTRO_CUTSCENE_STEP_HOLD_CAMERA;
    case VOLOPT_INTRO_CUTSCENE_STEP_HOLD_CAMERA:
        play_persistent_sound(0x4003B202, this, NULL, 0, 0);
        if (--state_timer <= 0) {
            state_timer = 60;
            state = VOLOPT_INTRO_CUTSCENE_STEP_PLAY_CAMERA;
            TFogCtrl::update_all(0);
            second.index = 0;
            second.bank = 1;
            second.flags = 0;
            second.frame = 0.0f;
            second.frame_step = 1.0f;
            activate_camera_mode(CAMERA_MODE_SCRIPTED);
            second.play(ANGLE_DEGREES(55));
        }
        break;
    case VOLOPT_INTRO_CUTSCENE_STEP_PLAY_CAMERA:
        if (get_scripted_camera_playback()->flags & CameraPlayback::FLAG_DONE) {
            TObjEnemyCustom *core = (TObjEnemyCustom *)find_entity_by_id(volopt_core_id);
            if (core != NULL) {
                core->start_appear();
            }
            state_timer = 90;
            state = VOLOPT_INTRO_CUTSCENE_STEP_WAIT_CORE;
        }
        break;
    case VOLOPT_INTRO_CUTSCENE_STEP_WAIT_CORE:
        if (--state_timer <= 0) {
            next_action = VOLOPT_MODE_PHASE1;
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE: {
        TBoss3VoloptHiraisin *hiraisin = (TBoss3VoloptHiraisin *)find_entity_by_id(volopt_hiraisin_id);
        if (hiraisin != NULL) {
            hiraisin->include_in_lock_on();
        }
    }
        TWindowCtrl::unsuppress_all_slots();
        restore_player_cameras();
        release_players_from_cutscene();
        break;
    }
}

void TBoss3Volopt::update_phase1() {
    Vec pos;
    s32 i;
    f32 radius;
    s32 angle;
    play_persistent_sound(0x4003C600, this, NULL, 0, 0);
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        state = VOLOPT_PHASE1_STEP_FIGHT;
    case VOLOPT_PHASE1_STEP_FIGHT:
        if (get_main_phase() == MAIN_PHASE_ONLINE) {
            if (is_local_client_floor_leader()) {
                select_phase1_attack();
            }
        } else {
            select_phase1_attack();
        }
        if (are_p01s_broken()) {
            state = VOLOPT_PHASE1_STEP_START_SHAKE;
        }
        break;
    case VOLOPT_PHASE1_STEP_START_SHAKE: {
        state_timer = 150;
        start_camera_shake(180, 0.03f);
        for (i = 0; i < ARRAY_COUNT(volopt_target_entity_ids); i++) {
            TObject *p01 = (TObject *)find_entity_by_id(volopt_target_entity_ids[i]);
            if (p01 != NULL) {
                p01->pause_update();
            }
        }
        TObjEnemy *core = (TObjEnemy *)find_entity_by_id(volopt_core_id);
        if (core != NULL) {
            core->actorFlags |= ACTOR_FLAG_DEAD;
        }
        state = VOLOPT_PHASE1_STEP_SHAKE;
        start_rumble();
    }
    case VOLOPT_PHASE1_STEP_SHAKE:
        if (--state_timer <= 0) {
            state = VOLOPT_PHASE1_STEP_START_FADE_OUT;
        }
        angle = (s32)(DEGREES_TO_ANGLE * (360.0f * ((1.0f / 32768.0f) * (f32)rand())));
        radius = __fmadds(30.0f, (1.0f / 32768.0f) * (f32)rand(), 60.0f);
        pos.x = radius * cos_table_lookup(angle);
        pos.y = __fmadds(50.0f, (1.0f / 32768.0f) * (f32)rand(), 10.0f);
        pos.z = radius * sin_table_lookup(angle);
        spawn_particle_effect(&pos, 251);
        play_persistent_sound(0x4003AD21, this, NULL, 0, 0);
        break;
    case VOLOPT_PHASE1_STEP_START_FADE_OUT:
        new TBoss3VoloptFadeOut(this, NULL);
        stop_rumble();
        state = VOLOPT_PHASE1_STEP_WAIT_FADE_OUT;
        break;
    case VOLOPT_PHASE1_STEP_WAIT_FADE_OUT:
        if (volopt_fade_out_done == 1) {
            next_action = VOLOPT_MODE_PHASE2_INTRO;
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        new TBoss3VoloptFadeIn(this, NULL);
        break;
    }
}

void TBoss3Volopt::update_phase2_intro() {
    CameraPlayback playback;
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        start_phase2();
        activate_camera_mode(CAMERA_MODE_FIXED);
        set_active_camera_pose(&boss3_volopt_intro_camera_poses[0], &boss3_volopt_intro_camera_poses[1]);
        TObjPlayer::freeze_all_players();
        TWindowCtrl::suppress_all_slots();
        {
            TBoss3VoloptP02 *p02 = (TBoss3VoloptP02 *)find_entity_by_id(volopt_p02_id);
            if (p02 != NULL) {
                p02->exclude_from_lock_on();
            }
        }
        state = VOLOPT_PHASE2_INTRO_STEP_WAIT_FADE_IN;
        return;
    case VOLOPT_PHASE2_INTRO_STEP_WAIT_FADE_IN:
        if (volopt_fade_in_done == 1) {
            state_timer = 150;
            state = VOLOPT_PHASE2_INTRO_STEP_HOLD_CAMERA;
        }
        return;
    case VOLOPT_PHASE2_INTRO_STEP_HOLD_CAMERA:
        if (--state_timer <= 0) {
            restore_player_cameras();
            state = VOLOPT_PHASE2_INTRO_STEP_START_CAMERA;
            return;
        }
        break;
    case VOLOPT_PHASE2_INTRO_STEP_START_CAMERA:
        playback.index = 0;
        playback.bank = 2;
        playback.flags = 0;
        playback.frame = 0.0f;
        playback.frame_step = 1.0f;
        activate_camera_mode(CAMERA_MODE_SCRIPTED);
        playback.play(0x160A);
        set_scripted_camera_origin(&position, &position, &rotation);
        state = VOLOPT_PHASE2_INTRO_STEP_PLAY_CAMERA;
        return;
    case VOLOPT_PHASE2_INTRO_STEP_PLAY_CAMERA:
        if (get_scripted_camera_playback()->flags & CameraPlayback::FLAG_DONE) {
            restore_player_cameras();
            next_action = VOLOPT_MODE_PHASE2;
            return;
        }
        break;
    case ENEMY_CUSTOM_STATE_LEAVE: {
        TBoss3VoloptP02 *p02 = (TBoss3VoloptP02 *)find_entity_by_id(volopt_p02_id);
        if (p02 != NULL) {
            p02->include_in_lock_on();
        }
    }
        TWindowCtrl::unsuppress_all_slots();
        release_players_from_cutscene();
        break;
    }
}

void TBoss3Volopt::update_phase2() {
    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        state = ENEMY_CUSTOM_STATE_RUN;
    case ENEMY_CUSTOM_STATE_RUN:
        if (get_main_phase() == MAIN_PHASE_ONLINE) {
            if (is_local_client_floor_leader()) {
                select_phase2_attack();
            }
        } else {
            select_phase2_attack();
        }
        if (is_dead()) {
            update_phase();
            set_actor_flags(ACTOR_FLAG_DEAD);
            sync_enemy_state(0);
            next_action = VOLOPT_MODE_DEAD;
            new TBoss3VoloptMusicTrigger;
        }
        play_persistent_sound(0x4003C601, this, NULL, 0, 0);
        break;
    case ENEMY_CUSTOM_STATE_LEAVE:
        break;
    case 2:
        break;
    }
}

#pragma push
#pragma opt_lifetimes off
#pragma fp_contract on

void TBoss3Volopt::spawn_parts() {
    s32 timer;
    s32 i;
    s32 j;

    switch (state) {
    case ENEMY_CUSTOM_STATE_ENTER:
        for (i = 0; i < ARRAY_COUNT(volopt_target_entity_ids); i++) {
            volopt_target_entity_ids[i] = get_part_id(i + 1);
            new TBoss3VoloptP01(this, i, volopt_target_entity_ids[i], get_part_group(i + 1));
        }
        boss3_volopt_monitor_base_actor_id = get_part_id(7);
        for (j = 0; j < VOLOPT_MONITOR_SLOTS; j++) {
            timer = (s32)FUSED_MUL_ADD(30.0f, 5.0f * ((1.0f / 32768.0f) * (f32)rand()), 90.0f);
            new TBoss3VoloptMonitor(this, boss3_volopt_monitor_base_actor_id + j, get_part_group(j + 7), j, timer);
        }
        volopt_core_id = get_part_id(34);
        TBoss3VoloptCore::create(this, volopt_core_id, get_part_group(34));
        volopt_hiraisin_id = get_part_id(33);
        if (!is_v2_mode()) {
            new TBoss3VoloptHiraisin(this, volopt_hiraisin_id, get_part_group(33));
        }
        next_action = VOLOPT_MODE_INTRO_CUTSCENE;
        break;
    }
}

#pragma fp_contract reset
#pragma pop

// Not called anywhere in the game, so the linker drops it; its 400.0f still
// takes its place in this file's constant pool.
u16 TBoss3Volopt::find_attack_target() {
    return find_nearest_visible_player(this, 0, 400.0f);
}

BOOL TBoss3Volopt::are_p01s_idle() {
    s32 i;
    TBoss3VoloptP01 *p01;
    for (i = 0; i < ARRAY_COUNT(volopt_target_entity_ids); i++) {
        p01 = (TBoss3VoloptP01 *)find_entity_by_id(volopt_target_entity_ids[i]);
        if (p01 != NULL && !p01->is_broken() && !p01->is_mode_0()) {
            return 0;
        }
    }
    return 1;
}

BOOL TBoss3Volopt::is_p02_idle() {
    TBoss3VoloptP02 *p02 = (TBoss3VoloptP02 *)find_entity_by_id(volopt_p02_id);
    if (p02 != NULL && p02->is_mode_0()) {
        return 1;
    }
    return 0;
}

BOOL TBoss3Volopt::are_p01s_broken() {
    s32 i;
    TObjEnemy *core = (TObjEnemy *)find_entity_by_id(volopt_core_id);
    if (core != NULL && (core->actorFlags & ACTOR_FLAG_DEAD)) {
        return 1;
    }
    for (i = 0; i < ARRAY_COUNT(volopt_target_entity_ids); i++) {
        TBoss3VoloptP01 *p01 = (TBoss3VoloptP01 *)find_entity_by_id(volopt_target_entity_ids[i]);
        if (p01 != NULL && !p01->is_broken()) {
            return 0;
        }
    }
    return 1;
}

BOOL TBoss3Volopt::is_dead() {
    return volopt_death_active;
}

#pragma push
#pragma opt_lifetimes off

s32 TBoss3Volopt::shuffle_p01_order() {
    s32 count;
    s32 i;
    s32 a;
    s32 b;
    s32 swap;

    count = 0;
    for (i = 0; i < ARRAY_COUNT(volopt_target_entity_ids); i++) {
        TBoss3VoloptP01 *p01 = (TBoss3VoloptP01 *)find_entity_by_id(volopt_target_entity_ids[i]);
        if (p01 != NULL && !p01->is_broken()) {
            volopt_p01_order[count] = i;
            count++;
        }
    }
    if (count <= 1) {
        return count;
    }
    for (i = 0; i < count * 5; i++) {
        a = (s32)((f32)count * random_ratio());
        b = (s32)((f32)count * random_ratio());
        if (a != b) {
            swap = volopt_p01_order[a];
            volopt_p01_order[a] = volopt_p01_order[b];
            volopt_p01_order[b] = swap;
        }
    }
    return count;
}

#pragma pop

void TBoss3Volopt::set_primary_p01s(s32 count) {
    s32 i;
    TBoss3VoloptP01 *p01;
    if (count == 0) {
        return;
    }
    p01 = (TBoss3VoloptP01 *)find_entity_by_id(((volatile u16 *)volopt_target_entity_ids)[volopt_p01_order[0]]);
    if (p01 != NULL) {
        p01->set_primary(1);
    }
    for (i = 1; i < count; i++) {
        p01 = (TBoss3VoloptP01 *)find_entity_by_id(((volatile u16 *)volopt_target_entity_ids)[volopt_p01_order[i]]);
        if (p01 != NULL) {
            p01->set_primary(0);
        }
    }
}

Vec *TBoss3Volopt::get_camera_focus() {
    return volopt_camera_focus;
}

void TBoss3Volopt::set_camera_focus(Vec *pos) {
    volopt_camera_focus = pos;
}

void TBoss3Volopt::push_actors_out(s32 phase2) {
    f32 center_z;
    s32 i;
    TObjPlayer *actor;

    center_z = (f32)((phase2 != 0) ? -5000 : 0);
    for (i = registered_player_count + registered_enemy_count; i < entity_table_count; i++) {
        actor = TObjPlayer::get_player_data(i);
        if (actor == NULL)
            continue;
        if (actor->bodies == NULL)
            continue;
        if (actor->check_value_equals(TOCapsuleAncient01::class_name))
            continue;
        if (actor->check_value_equals(door_vo_ship_class_name))
            continue;
        if (!(actor->bodies->flags & COLLISION_BODY_INTERACT))
            continue;
        if (fabs_float(actor->position.z - center_z) > 1000.0f) {
            Vec pos = *&actor->position;
            pos.z += (f32)((phase2 != 0) ? -5000 : 5000);
            if (phase2 == 1) {
                Vec offset;
                offset.x = pos.x;
                offset.y = 0.0f;
                offset.z = pos.z - center_z;
                if (newton_sqrtf(offset.x * offset.x + offset.z * offset.z) < 50.0f) {
                    vec_set_length(&offset, 50.0f);
                    pos.x = offset.x;
                    pos.z = offset.z + center_z;
                }
            }
            send_position(actor, &pos, actor->rotation.y);
        }
    }
}

void handle_6x15_vol_opt_boss_actions(TBoss3VoloptActionPacket *packet) {
    s32 i;

    packet->swap();
    switch (packet->action) {
    case VOLOPT_ACTION_MOVE_CORE: {
        TBoss3VoloptCore *core = (TBoss3VoloptCore *)find_entity_by_id(volopt_core_id);
        if (core != NULL) {
            core->set_boss_target_pos(packet->param, packet->moves, 600);
        }
        break;
    }
    case VOLOPT_ACTION_RELEASE_CORE:
        TBoss3VoloptCore::set_grabbed_state(0);
        break;
    case VOLOPT_ACTION_HIRAISIN_START_ATTACK: {
        TBoss3VoloptHiraisin *hiraisin = (TBoss3VoloptHiraisin *)find_entity_by_id(volopt_hiraisin_id);
        if (hiraisin != NULL) {
            hiraisin->start_attack();
        }
        for (i = 0; i < ARRAY_COUNT(volopt_target_entity_ids); i++) {
            TBoss3VoloptP01 *p01 = (TBoss3VoloptP01 *)find_entity_by_id(volopt_target_entity_ids[i]);
            if (p01 != NULL) {
                p01->enter_state_machine();
            }
        }
        break;
    }
    case VOLOPT_ACTION_P02_BACK_ATTACK: {
        TBoss3VoloptP02 *p02 = (TBoss3VoloptP02 *)find_entity_by_id(volopt_p02_id);
        if (p02 != NULL) {
            p02->set_action_wait(packet->target_id);
        }
        break;
    }
    case VOLOPT_ACTION_P02_ATTACK: {
        TBoss3VoloptP02 *p02 = (TBoss3VoloptP02 *)find_entity_by_id(volopt_p02_id);
        if (p02 != NULL) {
            p02->set_action(packet->target_id);
        }
        break;
    }
    case VOLOPT_ACTION_P02_PILLAR_HEAL: {
        TBoss3VoloptP02 *p02 = (TBoss3VoloptP02 *)find_entity_by_id(volopt_p02_id);
        if (p02 != NULL) {
            p02->check_and_trigger();
        }
        break;
    }
    case VOLOPT_ACTION_P02_FRONT_ATTACK: {
        TBoss3VoloptP02 *p02 = (TBoss3VoloptP02 *)find_entity_by_id(volopt_p02_id);
        if (p02 != NULL) {
            p02->set_motion(packet->target_id);
        }
        break;
    }
    case VOLOPT_ACTION_P02_RING_ATTACK: {
        TBoss3VoloptP02 *p02 = (TBoss3VoloptP02 *)find_entity_by_id(volopt_p02_id);
        if (p02 != NULL) {
            p02->start_ring_attack(packet->param);
        }
        break;
    }
    }
}

void handle_6x16_vol_opt_boss_actions(TBoss3VoloptTargetsPacket *packet) {
    packet->swap();
    move_data(volopt_p01_order, packet->order, sizeof(volopt_p01_order));
    TBoss3Volopt::set_primary_p01s(packet->count);
    volopt_p01_tech = VOLOPT_P01_TECH_NONE;
}

void TBoss3Volopt::send_position(TObjPlayer *player, Vec *pos, s32 rotation_y) {
    TBoss3VoloptPositionPacket packet;
    if (player != NULL) {
        packet.init();
        packet.header.entity_id = player->get_entity_id();
        VecCopy(&packet.pos, pos);
        packet.rotation_y = rotation_y;
        packet.send();
    }
}

void handle_6x17_set_entity_position_and_angle(TBoss3VoloptPositionPacket *packet) {
    TObjCollidable *actor;

    packet->swap();
    actor = find_entity_by_id(packet->header.entity_id);
    if (actor != NULL) {
        VecCopy(&actor->position, &packet->pos);
        actor->rotation.y = packet->rotation_y;
        actor->refresh_collision_body_centers();
        if ((s32)packet->header.entity_id == local_client_id) {
            reset_cameras_to_actor(static_cast<TObjPlayer *>(actor), 0);
        }
    }
}

BOOL TBoss3Volopt::is_death_active() {
    if (volopt_death_active != 0) {
        return 1;
    }
    return 0;
}

void TBoss3Volopt::start_rumble() {
    start_pad_rumble(0xA0, 0);
}

void TBoss3Volopt::stop_rumble() {
    cancel_pad_rumble(0);
}

void TBoss3Volopt::update_phase() {
    set_story_flag_or_send_quest_flag(STORY_FLAG_VOL_OPT_DEFEATED);
    if (get_main_phase() == MAIN_PHASE_ONLINE) {
        TBoss3VoloptCtrl::dispatch_state(VOLOPT_CTRL_STATE_DEFEATED_ONLINE);
        return;
    }
    if (is_split_screen_active() == 1) {
        TBoss3VoloptCtrl::dispatch_state(VOLOPT_CTRL_STATE_DEFEATED_SPLIT_SCREEN);
        return;
    }
    if (get_story_flag(STORY_FLAG_RUINS_SEAL_OPEN) != 0) {
        TBoss3VoloptCtrl::dispatch_state(VOLOPT_CTRL_STATE_DEFEATED_SEAL_OPEN);
        return;
    }
    TBoss3VoloptCtrl::dispatch_state(VOLOPT_CTRL_STATE_DEFEATED_SEAL_CLOSED);
}

void handle_6x84_vol_opt_boss_actions(TBoss3VoloptAttackPacket *packet) {
    packet->swap();
    move_data(volopt_p01_order, packet->order, sizeof(volopt_p01_order));
    volopt_p01_tech = packet->tech;
    TBoss3Volopt::set_primary_p01s(packet->count);
}

void handle_6x85_vol_opt_phase2_boss_actions(VoloptPhase2Message *message) {
    if (TBoss3Volopt::is_v2_mode()) {
        message->swap();
        switch (message->mode) {
        case VOLOPT_PHASE2_MESSAGE_WAVE_DELAYS:
            TBoss3VoloptP02::copy_phase2_positions_to_global(message);
            break;
        }
    }
}

s32 TBoss3Volopt::collect_candidate_players() {
    s32 i;
    TObjPlayer *player;

    volopt_candidate_count = 0;
    for (i = 0; i < registered_player_count; i++) {
        player = TObjPlayer::get_player_data(i);
        if ((player->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN)) == 0) {
            s32 floor = get_current_floor();
            s32 room = player->get_floor();
            if (room == floor) {
                candidate_players[volopt_candidate_count++] = player;
            }
        }
    }
    for (i = volopt_candidate_count; i < 4; i++) {
        candidate_players[i] = NULL;
    }
    return volopt_candidate_count;
}

u16 TBoss3Volopt::find_random_player() {
    TObjPlayer *player;
    if (collect_candidate_players() == 0) {
        return NO_ENTITY_ID;
    }
    player = candidate_players[(s32)((f32)volopt_candidate_count * ((1.0f / 32768.0f) * (f32)rand()))];
    if (player != NULL) {
        return player->get_entity_id();
    }
    return NO_ENTITY_ID;
}

u16 TBoss3Volopt::find_strongest_player() {
    s32 best_hp;
    TObjPlayer *best;
    s32 i;
    TObjPlayer *player;

    if (collect_candidate_players() == 0) {
        return NO_ENTITY_ID;
    }
    best_hp = 0;
    best = NULL;
    for (i = 0; i < volopt_candidate_count; i++) {
        player = candidate_players[i];
        if (player != NULL) {
            s16 hp = ((TObjChara *)player)->get_actor_hp();
            if (hp > best_hp) {
                best_hp = hp;
                best = player;
            }
        }
    }
    if (best != NULL) {
        return best->get_entity_id();
    }
    return NO_ENTITY_ID;
}
