#include "pso/enemy/EnemyStateRecord.h"
#include "pso/object/base/ActorFlags.h"
#include "pso/system/SubtractiveRng.h"
#include "pso/object/base/EntityId.h"
#include "pso/enemy/EnemyRtIndex.h"
#include "pso/object/base/AttackKind.h"
#define TOBJECT_OUT_OF_LINE_HELPERS
#include "pso/system/memory.h"
#include "pso/system/SoundEffect.h"
#define TOBJECT_OUT_OF_LINE_HELPERS
#include "pso/enemy/AttackTargetHistory.h"
#include "pso/boss/DragonAttackParams.h"
#include "pso/system/BmlResourceLoader.h"
#include "pso/system/BmlResource.h"
#include "pso/system/EnemyBmlResource.h"
#include <ginja/MotionContext.h>
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/ui/window/DeferredPackets.h"
#include "AngleUnits.h"
#include "pso/map/TSetManager.h"
#include "ArrayCount.h"
#include "pso/object/base/ActorStatusFlags.h"
struct NJS_OBJECT;
#include "pso/camera/TCameraCtrl.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/system/task/TObject.h"
#include "pso/boss/derolle/AccelerationCurve.h"
#include "pso/boss/TBoss1DragonAttackCollider.h"
#include "pso/math/FloatRounding.h"
#include "pso/enemy/TObjEnemy.h"
#include <ginja/ChunkModelNodeCallback.h>
#include "pso/network/protocol/protocol_types.h"
#include "pso/network/protocol/subcmd_6x.h"
#include <ginja/ChunkMaterialState.h>
#include "pso/enemy/EnemyStateEvent.h"
#include "pso/enemy/shinowa/TObjEneMe3ShinowaReal.h"
#include "pso/ui/window/TWindowKeyBoardHard.h"
#include "pso/network/TGameProtocol.h"
#include "pso/system/byteswap.h"
#include "pso/system/ControllerInputState.h"
#include "pso/boss/dragon/TBoss1Dragon.h"
#include "pso/system/NinjaTypes.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/boss/dragon/TObjBoss1Rock.h"
#include "pso/system/vector.h"
#include <ginja/DebugFont.h>
#include "pso/enemy/epsilon/TObjEneEpsilon.h"
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/object/base/TObjChara.h"
#include "pso/render/MaterialColorFade.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/system/GameModeQueries.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjMotion.h"
#include <ginja/MatrixReflect.h>
#include <ginja/AngleLookup.h>
#include <ginja/ProjectedStripDraw.h>
#include <ginja/MatrixStack.h>
#include "pso/boss/dragon/TObjBoss1Crater.h"
#include "pso/boss/dragon/TBoss1DragonDemo.h"
#include "pso/boss/dragon/TBoss1DragonEffBreath.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/hud/TMainCursor.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/boss/dragon/TBoss1DragonEffTail.h"
#include "pso/boss/dragon/TBoss1DragonEffBullet.h"
#include "pso/boss/dragon/TBoss1DragonColli.h"
#include "pso/boss/dragon/TObjBoss1MokoHill_SoloM.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/darkfalz/TBoss4DarkFalz.h"
#include "pso/boss/darkfalz/TBoss4Type2.h"
#include "pso/boss/goldragon/TBoss8Dragon.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/boss/derolle/TObjBoss2Tunnel_Snapshot.h"
#include "pso/enemy/berura/TObjEneRe7Berura.h"
#include "pso/render/RenderFadeState.h"
#include "pso/network/TLobby.h"
#include "pso/audio/SoundRequests.h"
#include "pso/audio/MusicControl.h"
#include "pso/ui/hud/TNowLoading.h"
#include "pso/ui/window/TWindowCtrl.h"
#include <ginja/TextureState.h>
#include "pso/object/base/TAttackCollider.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/object/ambient/TObjLight.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include <ginja/MatrixTransforms.h>
#include "pso/system/SoundEffect.h"
#include "pso/render/model_render_state.h"
#include "pso/player/PlayerSlots.h"
#include "types.h"

#include "pso/camera/CameraPlayback.h"
#include "pso/system/PadRumble.h"
#include "pso/object/base/TObjBase.h"
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off
#include <dolphin/mtx.h>
#include <math.h>
#include <stddef.h>
#include <ginja/ChunkModelDraw.h>
#include "pso/network/client_id.h"
#include <ginja/MaterialAlphaCompare.h>
#include "pso/object/TObjControl.h"
#include "pso/render/render_util.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/player/PlayerCommands.h"
void dragon_capture_node_points(NJS_OBJECT *);
extern "C" {
extern const Vec boss1_dragon_arena_center = { 0.0f, 0.0f, 0.0f };
extern const DragonAttackParams boss1_dragon_attack_sphere_params = { ATTACK_KIND_PHYSICAL, 0.0f, 30.0f, { 7.0f, 1 } };
extern const DragonAttackParams boss1_dragon_head_fall_attack_params = {
    ATTACK_KIND_PHYSICAL, 0.0f, 35.0f, { 50.0f, 1 }
};
extern const DragonAttackParams boss1_dragon_ground_impact_params = { ATTACK_KIND_PHYSICAL, 10.0f, 25.0f, { 7.5f, 1 } };
extern const Vec boss1_dragon_death_impact_point_a = { -35.0f, 0.0f, 10.0f };
extern const Vec boss1_dragon_death_impact_point_b = { -60.0f, 0.0f, -20.0f };
extern const s32 boss1_dragon_normal_action_table[8] = { 65, 76, 547, 240, 544, 545, 546, 549 };
extern const s32 boss1_dragon_normal_particle_table[8] = { 512, 513, 514, 148, 525, 524, 523, 521 };
extern const s32 boss1_dragon_capture_node_table[35] = { 0,  8,  10, 40, 41, 50, 51, 54, 55,  56,  57, 58,
                                                         67, 70, 71, 72, 74, 76, 79, 80, 81,  82,  83, 84,
                                                         85, 88, 89, 90, 91, 92, 93, 94, 100, 102, 999 };
s32 boss1_dragon_primary_sequence_table[8] = {
    DRAGON_MODE_WALKING, DRAGON_MODE_BREATH_ATTACK, DRAGON_MODE_TAIL_ATTACK, DRAGON_MODE_LIFT,
    DRAGON_MODE_FLIGHT,  DRAGON_MODE_AIR_FIRE,      DRAGON_MODE_FALL,        DRAGON_SEQUENCE_RESTART_PRIMARY,
};
s32 boss1_dragon_sequence_remap_table[8] = { 0, 0, 2, 3, 3, 3, 0, 0 };
s32 boss1_dragon_primary_sequence_table_b[10] = {
    DRAGON_MODE_WALKING,     DRAGON_MODE_BREATH_ATTACK,
    DRAGON_MODE_WALKING,     DRAGON_MODE_BREATH_ATTACK,
    DRAGON_MODE_TAIL_ATTACK, DRAGON_MODE_LIFT,
    DRAGON_MODE_FLIGHT,      DRAGON_MODE_SPINNING_PROJECTILE_ATTACK,
    DRAGON_MODE_FALL,        DRAGON_SEQUENCE_RESTART_PRIMARY,
};
s32 boss1_dragon_sequence_remap_table_b[10] = { 0, 0, 2, 0, 2, 3, 3, 3, 0, 0 };
s32 boss1_dragon_action_sequence_table[14] = {
    DRAGON_MODE_LIFT,
    DRAGON_MODE_FLIGHT,
    DRAGON_MODE_DIVE,
    DRAGON_MODE_BURROW_FIRST_INWARD_RUN,
    DRAGON_MODE_BURROW_OUTWARD_RUN,
    DRAGON_MODE_BURROW_REPEAT_INWARD_RUN,
    DRAGON_MODE_BURROW_OUTWARD_RUN,
    DRAGON_MODE_BURROW_REPEAT_INWARD_RUN,
    DRAGON_MODE_BURROW_OUTWARD_RUN,
    DRAGON_MODE_EMERGENCE,
    DRAGON_MODE_FALL,
    DRAGON_MODE_WALKING,
    DRAGON_MODE_BREATH_ATTACK,
    DRAGON_SEQUENCE_RESTART_SECONDARY,
};
s32 boss1_dragon_action_sequence_table_b[13] = {
    DRAGON_MODE_LIFT,
    DRAGON_MODE_FLIGHT,
    DRAGON_MODE_DIVE,
    DRAGON_MODE_BURROW_FIRST_INWARD_RUN,
    DRAGON_MODE_BURROW_OUTWARD_RUN,
    DRAGON_MODE_BURROW_REPEAT_INWARD_RUN,
    DRAGON_MODE_BURROW_OUTWARD_RUN,
    DRAGON_MODE_SPIRAL,
    DRAGON_MODE_EMERGENCE,
    DRAGON_MODE_FALL,
    DRAGON_MODE_WALKING,
    DRAGON_MODE_BREATH_ATTACK,
    DRAGON_SEQUENCE_RESTART_SECONDARY,
};
s32 boss1_dragon_attack_param_ids[5] = { 18, 20, 21, 22, 23 };
s32 boss1_dragon_behavior_param_ids[3] = { 17, 18, 19 };
s32 boss1_dragon_base_stat_indices[5] = { 0, 0, 0, 0, 0 };
s32 boss1_dragon_attack_stat_indices[5] = { 0, 1, 2, 3, 4 };
s32 boss1_dragon_resistance_stat_indices[5] = { 0, 0, 0, 0, 0 };
EnemyMoveParams boss1_dragon_init_params = { 225.0f, 0.0f, 0x600, { 0, 0, 0, 0 } };
// clang-format off
CollisionBody boss1_dragon_collision_body_parts[7] = {
    { { 0.0f, 0.0f, 0.0f }, 10.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 10.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 10.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 15.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 15.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 10.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 10.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on
const char *boss1_dragon_model_names[3] = {
    "boss1_s_nb_dragon.nj",
    "boss1_s_sd_dragon.nj",
    NULL,
};
const char *boss1_dragon_motion_names[27] = {
    "bossop_boss1_s_nb_dragon.njm",   "daml_boss1_s_nb_dragon.njm",     "dams_boss1_s_nb_dragon.njm",
    "dead_boss1_s_nb_dragon.njm",     "down_boss1_s_nb_dragon.njm",     "fire_boss1_s_nb_dragon.njm",
    "flyshot_boss1_s_nb_dragon.njm",  "fly_boss1_s_nb_dragon.njm",      "frin_boss1_s_nb_dragon.njm",
    "frloop_boss1_s_nb_dragon.njm",   "frout_boss1_s_nb_dragon.njm",    "kiri_boss1_s_nb_dragon.njm",
    "land_boss1_s_nb_dragon.njm",     "lift_boss1_s_nb_dragon.njm",     "nkdown_boss1_s_nb_dragon.njm",
    "nkup_boss1_s_nb_dragon.njm",     "nobi_boss1_s_nb_dragon.njm",     "stand_boss1_s_nb_dragon.njm",
    "tatk_boss1_s_nb_dragon.njm",     "tobidasi_boss1_s_nb_dragon.njm", "tukomi_boss1_s_nb_dragon.njm",
    "walk_boss1_s_nb_dragon.njm",     "wgwalk_boss1_s_nb_dragon.njm",   "wing_boss1_s_nb_dragon.njm",
    "wngclose_boss1_s_nb_dragon.njm", "wngopn_boss1_s_nb_dragon.njm",   NULL,
};
BmlResourceDescriptor boss1_dragon_bml_descriptor = { "bm_boss1_dragon.bml", boss1_dragon_model_names,
                                                      boss1_dragon_motion_names, 2, 26 };
// inferred: the ids load_resources passes to register_boss and register_object
// (de_rol_le_base_param_ids / boss5_gryphon_base_param_ids twins)
s32 boss1_dragon_base_param_ids[1] = { 18 };
s32 boss1_dragon_register_object_ids[1] = { 18 };
}
const char *TBoss1Dragon::name = "TBoss1Dragon";
const DragonAttackParams TBoss1Dragon::foot_step_attack_params = { ATTACK_KIND_PHYSICAL, 10.0f, 15.0f, { 8.0f, 1 } };
extern "C" {
extern const DragonAttackParams dragon_breath_attack_params = { ATTACK_KIND_PHYSICAL, 500.0f, 45.0f, { 100.0f, 1 } };
extern const DragonAttackParams dragon_fireball_attack_params = { ATTACK_KIND_FIRE, 2.0f, 10.0f, { 10.0f, 1 } };
extern const DragonAttackParams dragon_fireball_impact_damage_params = { ATTACK_KIND_FIRE, 10.0f, 30.0f, { 10.0f, 1 } };
extern const NJS_ARGB dragon_boss1_render_color = { 0.2f, 0.0f, 0.0f, 0.0f };
TObjMotionAction boss1_dragon_motion_actions[DRAGON_MOTION_COUNT] = {
    { MOTION_MODE_LOOP, 0, 17, 0.5f, 0 },
    { MOTION_MODE_LOOP, 0, 21, 0.5f, 0 },
    { MOTION_MODE_ONCE, 0, 16, 0.7f, 0 },
    { MOTION_MODE_ONCE, 0, 5, 0.9f, 0 },
    { MOTION_MODE_ONCE, 0, 8, 0.5f, 0 },
    { MOTION_MODE_LOOP, 0, 9, 0.4f, 0 },
    { MOTION_MODE_ONCE, 0, 10, 0.5f, 0 },
    { MOTION_MODE_ONCE, 0, 18, 0.5f, 0 },
    { MOTION_MODE_CHAIN, DRAGON_MOTION_DOWN, 14, 0.5f, 0 },
    { MOTION_MODE_LOOP, 0, 4, 0.3f, 0 },
    { MOTION_MODE_ONCE, 0, 15, 0.3f, 0 },
    { MOTION_MODE_ONCE, 0, 2, 0.6f, 0 },
    { MOTION_MODE_ONCE, 0, 1, 0.5f, 0 },
    { MOTION_MODE_ONCE, 0, 25, 0.5f, 0 },
    { MOTION_MODE_ONCE, 0, 24, 0.5f, 0 },
    { MOTION_MODE_ONCE, 0, 13, 1.0f, 0 },
    { MOTION_MODE_LOOP, 0, 7, 1.0f, 0 },
    { MOTION_MODE_CHAIN, DRAGON_MOTION_WNGCLOSE, 12, 1.0f, 0 },
    { MOTION_MODE_CHAIN, DRAGON_MOTION_FLY, 6, 1.1f, 0 },
    { MOTION_MODE_ONCE, 0, 3, 0.5f, 0 },
    { MOTION_MODE_LOOP, 0, 23, 1.0f, 0 },
    { MOTION_MODE_LOOP, 0, 22, 0.5f, 0 },
    { MOTION_MODE_ONCE, 0, 20, 1.0f, 0 },
    { MOTION_MODE_LOOP, 0, 11, 1.0f, 0 },
    { MOTION_MODE_CHAIN, DRAGON_MOTION_FLY, 19, 0.5f, ACTION_NO_BLEND_IN },
    { MOTION_MODE_ONCE, 0, 0, 0.5f, ACTION_NO_BLEND_IN },
    { MOTION_MODE_CHAIN, DRAGON_MOTION_NKDOWN, 2, 0.6f, 0 },
};
static Vec boss1_dragon_follow_camera_target_offset[1] = {
    { 0.0f, 19.8f, -5.0f },
};
static Vec boss1_dragon_follow_camera_eye_offset[1] = {
    { 0.0f, 25.43f, 45.42f },
};
static Vec boss1_dragon_follow_camera_phase_target_offsets[3] = {
    { 0.0f, 23.0f, -3.0f },
    { 0.0f, 32.0f, 0.0f },
    { 0.0f, 25.0f, -5.0f },
};
static Vec boss1_dragon_follow_camera_phase_eye_offsets[3] = {
    { 0.0f, 11.0f, 40.0f },
    { 0.0f, 5.0f, 35.0f },
    { 0.0f, 50.0f, 60.0f },
};
static Vec boss1_dragon_held_camera_target_offsets[4] = {
    { 0.0f, 20.0f, -120.0f },
    { 0.0f, 120.0f, -120.0f },
    { 0.0f, 25.0f, -30.0f },
    { 0.0f, 50.0f, -80.0f },
};
static Vec boss1_dragon_held_camera_eye_offsets[4] = {
    { 0.0f, 120.0f, 50.0f },
    { 0.0f, 300.0f, -30.0f },
    { 0.0f, 40.0f, 0.0f },
    { 300.0f, 120.0f, 50.0f },
};
}
static const f64 boss1_dragon_angle_units_per_radian = RADIANS_TO_ANGLE;
#include "pso/enemy/panarms/TObjEnePanarms.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/camera/CameraHelpers.h"
#include "pso/player/TPlyDispData.h"
#include "pso/quest/QuestStoryFlags.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/network/TProtocol.h"
#include "pso/enemy/BattleParamTables.h"
extern "C" {
AttackParams *boss1_dragon_part_hp_stats[5];
Boss1DragonParams *boss1_dragon_behavior_params[3];
Vec boss1_dragon_node_origin;
DragonCaptureVectors boss1_dragon_breath_local_points;
DragonModelState boss1_dragon_capture_chunk_model;
}
// The camera's xz position and its normalized xz direction to the camera target, set by render before it
// tests the model's points with is_sphere_visible (twins of boss8_dragon_reference_pos_vec and
// dragon_forward_reference_vec).
Vec boss1_dragon_reference_pos_vec;
Vec boss1_dragon_forward_reference_vec;
extern const f32 boss1_dragon_lift_accel = 3.0f * enemy_gravity_accel;
const f32 TBoss1Dragon::gravity_accel = 2.0f * enemy_gravity_accel;
f32 boss1_dragon_dive_accel = 5.0f * enemy_gravity_accel;
f32 boss1_dragon_gravity = 7.0f * enemy_gravity_accel;
player_stats *boss1_dragon_base_params[1];
ActorParamBlock *boss1_dragon_resistance_params[1];
BmlResource *boss1_dragon_resource;
s32 boss1_dragon_capture_node;
s32 boss1_dragon_breath_node;
Vec *boss1_dragon_breath_points_out;
s32 boss1_dragon_capture_cursor;
Vec *boss1_dragon_capture_points_out;
s32 boss1_dragon_capture_flags;
s32 boss1_dragon_model_node_count;
NJS_OBJECT *boss1_dragon_capture_model;
TBoss1Dragon *boss1_dragon_main_instance;
f32 boss1_dragon_visibility_distance;
s32 boss1_dragon_hold_mode;
s32 boss1_dragon_player_control;
u16 boss1_dragon_control_client_id;
extern const f32 boss1_dragon_fall_accel = 5.0f * enemy_gravity_accel;

void fill_value_array(PointerBuffer *buffer) {
    s32 i;
    for (i = 0; i < buffer->capacity; i++) {
        buffer->entries[i] = buffer->empty;
    }
    buffer->count = 0;
}

// Keep the individual field accesses used for the retail state-table copy.
void EnemyStateRecord::copy_header(const EnemyStateRecord *source) {
    volatile EnemyStateRecord *target = this;
    const volatile EnemyStateRecord *input = source;
    target->flags = input->flags;
    target->drop_id = input->drop_id;
    target->damage = input->damage;
    target->attack_status = input->attack_status;
    target->attack_status_level = input->attack_status_level;
    target->defense_status = input->defense_status;
    target->defense_status_level = input->defense_status_level;
}

s32 TObjEnemy::exchange_object_state(EnemyStateRecord *record, s16 mode) {
    s16 index;
    index = this->set_index;
    if ((index < 0) || (index > ENEMY_STATE_RECORD_COUNT - 1)) {
        return 0;
    }
    if (mode == 0) {
        enemy_state_records[index].copy_header(record);
    }
    if (mode == 1) {
        record->copy_header(&enemy_state_records[index]);
    }
    return 1;
}

void G_DragonBossActions_6x10_6x11::bswap_6x10() {
    ((G_ClientIDHeader *)&header)->bswap();
    bswap_16((u16 *)&state);
    bswap_16((u16 *)&action_index);
    bswap_32(&target_id);
}

void G_DragonBossActions_6x10_6x11::bswap_6x11() {
    ((G_ClientIDHeader *)&header)->bswap();
    bswap_16((u16 *)&state);
    bswap_16((u16 *)&action_index);
    bswap_32(&target_id);
}

void G_DragonBossActions_6x12::init() {
    action.header.subcommand = SUBCMD_6x12_DRAGON_BOSS_ACTIONS;
    action.header.size = 5;
}

void G_DragonBossActions_6x12::bswap() {
    ((G_ClientIDHeader *)&action.header)->bswap();
    bswap_16((u16 *)&action.state);
    bswap_16((u16 *)&action.action_index);
    bswap_32(&action.target_id);
}

void G_DragonBossActions_6x12::send() {
    bswap();
    send_subcommand(this);
}

void ProtectionTimer::set_frames(s32 frames) {
    this->frames = frames;
}

void ProtectionTimer::reset_type() {
    frames = 0;
}

void ProtectionTimer::reset_lobby_model() {
    reset_type();
}

void TObjMotion::set_action_table(TObjMotionAction *actions) {
    action_table = actions;
}

void TObjMotion::set_motion_list(BmlMotionEntry *motions) {
    motion_list = motions;
}

void TObjMotion::set_requested_action(s16 v) {
    this->requested_action = v;
}

void TObjMotion::enable_motion_blend() {
    this->motion_flags = (s32)(this->motion_flags & ~MOTION_NO_BLEND);
}

void MaterialColorFade::set_speed(f32 v) {
    rate = v;
}

s32 TWindowKeyBoardHard::test_card_flag_2(s32 client_id) {
    return test_card_flag(client_id, 2);
}

s32 get_control_button_mask(s32 client_id) {
    return TWindowKeyBoardHard::test_card_flag_2(client_id) ? BUTTON_L : BUTTON_R;
}

f32 floor_to_float(f32 value) {
    return (f32)floor((f64)value);
}

int TObjEneDD::test_motion_held() {
    return (this->motion_flags >> 4) & 0x1;
}

s32 TCameraCtrl::get_camera_mode() {
    return TCameraCtrl::camera_mode;
}

s32 TLobby::get_game_mode() {
    return registered_player_count;
}

void TBoss1Dragon::clear_harmful_statuses() {}

void TBoss1Dragon::apply_shock_status() {}

void TBoss1Dragon::apply_movement_ailment(CollisionBody *) {}

void TBoss1Dragon::apply_confusion_status() {}

void TBoss1Dragon::apply_slow_status() {}

void TBoss1Dragon::apply_paralysis() {}

void TBoss1Dragon::apply_poison_status() {}

s32 TBoss1Dragon::countModelNodes(NJS_OBJECT *source) {
    s32 count = 1;
    NJS_OBJECT *child = source->child;
    if (child != 0)
        count = countModelNodes(child) + 1;
    NJS_OBJECT *sibling = source->sibling;
    if (sibling != 0)
        count += countModelNodes(sibling);
    return count;
}

#pragma push
#pragma scheduling off

void copy_model_node(NJS_OBJECT *dst, const NJS_OBJECT *src) {
    *dst = *src;
}

#pragma pop

NJS_OBJECT *TBoss1Dragon::cloneModelHierarchy(NJS_OBJECT *source, NJS_OBJECT *output, void *model) {
    NJS_OBJECT *current = output;
    ++output;
    copy_model_node(current, source);
    current->model = model;
    if (source->child != 0) {
        current->child = output;
        output = cloneModelHierarchy(source->child, output, model);
    }
    if (source->sibling != 0) {
        current->sibling = output;
        output = cloneModelHierarchy(source->sibling, output, model);
    }
    return output;
}

TBoss1DragonAttackCollider::TBoss1DragonAttackCollider(TObject *parent, TObjBase *owner)
    : TAttackCollider(parent, owner) {}

TBoss1DragonAttackCollider::~TBoss1DragonAttackCollider() {}

void apply_dragon_hit_ailment(TObjChara *target) {
    if (!target->obj_isState2_324()) {
        target->apply_movement_ailment(0);
    }
}

void TBoss1DragonAttackCollider::area_attack_receive_direct(TObjChara *chara, const f32 *,
                                                            DirectAttackPayload *payload) {
    s32 i;
    CollisionBody *e;

    for (i = 0; i < chara->body_count; i++) {
        e = &chara->bodies[i];
        if (e->flags & COLLISION_BODY_HIT) {
            DirectAttackPayload attack = *payload;
            chara->receive_direct_attack(this->owner, attack, e, -1, -1);
            apply_dragon_hit_ailment(chara);
            return;
        }
    }
}

void TBoss1DragonAttackCollider::apply_hit_if_active(TObjChara *target, const f32 *) {
    target->receive_physical_attack((TObjChara *)this->owner, 1.0f);
    apply_dragon_hit_ailment(target);
}

TBoss1Dragon *TBoss1Dragon::get_instance() {
    return boss1_dragon_main_instance;
}

void get_dragon_follow_camera_offsets(Vec *target_offset, Vec *eye_offset) {
    if (boss1_dragon_main_instance == NULL) {
        VecCopy(target_offset, boss1_dragon_follow_camera_target_offset);
        VecCopy(eye_offset, boss1_dragon_follow_camera_eye_offset);
        return;
    }
    boss1_dragon_main_instance->calc_follow_camera_offsets(target_offset, eye_offset);
}

void TBoss1Dragon::calc_follow_camera_offsets(Vec *target_offset, Vec *eye_offset) {
    s32 phase;
    Vec *limit;

    if (boss1_dragon_main_instance->mode == DRAGON_MODE_FADE) {
        VecCopy(target_offset, boss1_dragon_follow_camera_target_offset);
        VecCopy(eye_offset, boss1_dragon_follow_camera_eye_offset);
        return;
    }
    switch (this->phase) {
    case DRAGON_PHASE_GROUND:
    default:
        phase = 0;
        break;
    case DRAGON_PHASE_AIR:
        phase = 1;
        break;
    case DRAGON_PHASE_UNDERGROUND:
        phase = 2;
        break;
    }
    VecCopy(target_offset, boss1_dragon_follow_camera_phase_target_offsets + phase);
    VecCopy(eye_offset, boss1_dragon_follow_camera_phase_eye_offsets + phase);
    if (this->camera_eye_raised == 1) {
        eye_offset->y += 10.0f;
        eye_offset->z += 10.0f;
    }
    if (this->player_controlled != 0 && this->target_client_id == local_client_id) {
        if (this->mode == DRAGON_MODE_DIVE) {
            VecCopy(target_offset, boss1_dragon_held_camera_target_offsets + 3);
            limit = boss1_dragon_held_camera_eye_offsets + 3;
            target_offset->y = __fmadds(0.5f, this->height, target_offset->y);
            VecCopy(eye_offset, limit);
            eye_offset->x = 0.0f;
            eye_offset->y += this->height;
            if (eye_offset->y > limit->x) {
                eye_offset->y = limit->x;
            } else if (eye_offset->y < 10.0f) {
                eye_offset->y = 1.0f;
            }
        } else {
            VecCopy(target_offset, boss1_dragon_held_camera_target_offsets + phase);
            VecCopy(eye_offset, boss1_dragon_held_camera_eye_offsets + phase);
        }
        target_offset->y += 200.0f;
        eye_offset->y += 200.0f;
    }
}

#pragma push
#pragma opt_propagation off

void TBoss1Dragon::load_resources() {
    NJS_OBJECT *source;
    NJS_MKEY_F *nodes;
    s32 *table;
    void *out;
    Vec *capture;
    Vec *delta;
    s32 i;

    switch (TBoss1Dragon::isV2Mode()) {
    case 0:
        boss1_dragon_resource = load_enemy_bml_resource(&boss1_dragon_bml_descriptor);
        break;
    case 1:
        boss1_dragon_resource = load_enemy_bml_resource_named(&boss1_dragon_bml_descriptor, "bm_boss1_dragon_a.bml");
        break;
    }
    source = boss1_dragon_resource->models[0].model;
    boss1_dragon_model_node_count = TBoss1Dragon::countModelNodes(source);
    boss1_dragon_capture_model = static_cast<NJS_OBJECT *>(alloc(boss1_dragon_model_node_count * 80));
    boss1_dragon_capture_chunk_model.state[0] = 0;
    boss1_dragon_capture_chunk_model.state[1] = 0;
    boss1_dragon_capture_chunk_model.params[0] = 0.0f;
    boss1_dragon_capture_chunk_model.params[1] = 0.0f;
    boss1_dragon_capture_chunk_model.params[2] = 0.0f;
    boss1_dragon_capture_chunk_model.params[3] = 0.0f;
    source = boss1_dragon_resource->models[0].model;
    TBoss1Dragon::cloneModelHierarchy(source, boss1_dragon_capture_model, boss1_dragon_capture_chunk_model.state);

    boss1_dragon_capture_node = 0;
    boss1_dragon_breath_node = 60;
    boss1_dragon_node_origin.x = 0.0f;
    boss1_dragon_node_origin.y = 0.0f;
    boss1_dragon_node_origin.z = 0.0f;
    boss1_dragon_breath_local_points.vectors[0].x = 0.0f;
    boss1_dragon_breath_local_points.vectors[0].y = 0.0f;
    boss1_dragon_breath_local_points.vectors[0].z = 5.0f;
    capture = &boss1_dragon_breath_local_points.vectors[0];
    delta = capture + 1;
    delta->x = 0.0f;
    boss1_dragon_breath_local_points.vectors[1].y = sin_table_lookup(-ANGLE_DEGREES(30));
    boss1_dragon_breath_local_points.vectors[1].z = cos_table_lookup(-ANGLE_DEGREES(30));
    vec3_add_to(delta, &boss1_dragon_breath_local_points.vectors[0]);
    boss1_dragon_breath_local_points.vectors[2].x = 0.0f;
    boss1_dragon_breath_local_points.vectors[2].y = -1.0f;
    boss1_dragon_breath_local_points.vectors[2].z = 1.0f;
    boss1_dragon_breath_points_out = NULL;
    boss1_dragon_capture_cursor = 0;
    boss1_dragon_capture_points_out = NULL;
    boss1_dragon_capture_flags = 0;
    boss1_dragon_main_instance = NULL;

    NJS_MOTION *landing_motion = reinterpret_cast<NJS_MOTION *>(boss1_dragon_resource->motions[13].motion);
    NJS_MDATA2 *data = static_cast<NJS_MDATA2 *>(landing_motion->mdata);
    for (i = 0; i < 1; i++) {
        nodes = static_cast<NJS_MKEY_F *>(data[i].p[0]);
        nodes[25].key[1] -= 0.2f;
        nodes[26].key[1] -= 0.3f;
        nodes[27].key[1] -= 0.6f;
        nodes[28].key[1] -= 0.8f;
        nodes[29].key[1] -= 1.0f;
        nodes[30].key[1] -= 1.25f;
        nodes[31].key[1] -= 1.25f;
        nodes[32].key[1] -= 1.25f;
        nodes[33].key[1] -= 1.25f;
        nodes[34].key[1] -= 0.85f;
        nodes[35].key[1] -= 0.35f;
        nodes[36].key[1] += 0.4f;
        nodes[37].key[1] += 2.3f;
    }
    nodes[38].key[1] += 7.9f;
    nodes[39].key[1] += 18.5f;
    nodes[40].key[1] += 30.0f;

    NJS_MOTION *falling_motion = reinterpret_cast<NJS_MOTION *>(boss1_dragon_resource->motions[12].motion);
    data = static_cast<NJS_MDATA2 *>(falling_motion->mdata);
    nodes = static_cast<NJS_MKEY_F *>(data->p[0]);
    nodes[41].key[1] += 21.0f;
    nodes[42].key[1] += 20.5f;
    nodes[43].key[1] += 20.0f;
    nodes[44].key[1] += 19.0f;
    nodes[45].key[1] += 16.5f;
    nodes[46].key[1] += 12.25f;
    nodes[47].key[1] += 8.6f;
    nodes[48].key[1] += 4.1f;
    nodes[50].key[1] -= 2.5f;
    nodes[51].key[1] -= 4.0f;
    nodes[52].key[1] -= 4.1f;
    nodes[53].key[1] -= 2.75f;
    nodes[54].key[1] -= 1.65f;
    nodes[55].key[1] -= 0.5f;

    out = boss1_dragon_base_params;
    for (s32 i = 0; i < 1; i++) {
        static_cast<player_stats **>(out)[i] = register_boss(boss1_dragon_base_param_ids[i]);
    }
    table = boss1_dragon_attack_param_ids;
    out = boss1_dragon_part_hp_stats;
    for (s32 i = 0; i < ARRAY_COUNT(boss1_dragon_part_hp_stats); i++) {
        static_cast<AttackParams **>(out)[i] = dispatch_shared_handler_b(table[i]);
    }
    for (s32 i = 0; i < 1; i++) {
        boss1_dragon_resistance_params[i] = register_object(boss1_dragon_register_object_ids[i]);
    }
    for (s32 i = 0; i < ARRAY_COUNT(boss1_dragon_behavior_params); i++) {
        boss1_dragon_behavior_params[i] =
            (Boss1DragonParams *)dispatch_shared_handler_a(boss1_dragon_behavior_param_ids[i]);
    }
    boss1_dragon_hold_mode = 0;
    boss1_dragon_player_control = 0;
    boss1_dragon_control_client_id = NO_ENTITY_ID;
    TWindowCtrl::suppress_all_slots();
    TBoss1Dragon::select_fireball_particle_table();
}

#pragma pop

void *TBoss1Dragon::create(EnemyPlacement *set_data) {
    set_story_flag_or_send_quest_flag(STORY_FLAG_DRAGON_APPEARED);
    return new TBoss1Dragon(tl_04, set_data);
}

void TBoss1Dragon::free_resources() {
    if (boss1_dragon_capture_model != NULL) {
        safe_free(boss1_dragon_capture_model);
        boss1_dragon_capture_model = 0U;
    }
    if (boss1_dragon_resource != NULL) {
        delete boss1_dragon_resource;
        boss1_dragon_resource = NULL;
    }
}

void TBoss1Dragon::requestActionRefresh() {
    boss1_dragon_hold_mode = 1;
}

void TBoss1Dragon::setControlOverride(u16 controlId) {
    if (enable_v2_features != 0) {
        boss1_dragon_control_client_id = controlId;
        boss1_dragon_player_control = 1;
    }
}

void TBoss1Dragon::clearControlOverride() {
    boss1_dragon_player_control = 0;
}

#pragma push
#pragma opt_loop_invariants off
#pragma opt_common_subs off

TBoss1Dragon::TBoss1Dragon(TObject *parent, EnemyPlacement *set_data) : TObjEneDD_ST(parent) {
    EnemyStateRecord state;
    s32 i;
    s32 j;

    this->m_name = TBoss1Dragon::name;
    if (boss1_dragon_main_instance == NULL) {
        boss1_dragon_main_instance = this;
    }
    this->invoke_initialization_hook(set_data);
    this->flags = 0;
    if (this->exchange_object_state(&state, 1) != 0 &&
        ((u32)state.flags & ENEMY_STATE_BOSS_DEFEATED) == ENEMY_STATE_BOSS_DEFEATED) {
        this->flags |= DRAGON_FLAG_ALREADY_BEATEN;
    }
    this->init_position_vectors();
    this->model = boss1_dragon_resource->models[0].model;
    this->texlist = boss1_dragon_resource->models[0].texlist;
    this->init_model(boss1_dragon_collision_body_parts, 7);
    this->motion_flags = 0;
    this->set_action_table(boss1_dragon_motion_actions);
    this->set_motion_list(boss1_dragon_resource->motions);
    this->requested_action = DRAGON_MOTION_STAND;
    this->set_animation(this->requested_action);
    this->set_requested_action(this->requested_action);
    this->reset_hp(boss1_dragon_base_params[boss1_dragon_base_stat_indices[0]],
                   boss1_dragon_part_hp_stats[boss1_dragon_attack_stat_indices[0]],
                   boss1_dragon_resistance_params[boss1_dragon_resistance_stat_indices[0]]);
    this->add_native_attribute();
    this->movementParameters = &boss1_dragon_init_params;
    this->initialize_enemy_state(RT_INDEX_DRAGON);
    this->wall_reach = 20.0f;
    this->enemy_init_acquire_period(10);
    this->enemy_init_validate_period(10);
    this->phase = DRAGON_PHASE_GROUND;
    this->flags |= 0x100;
    for (i = 0; i < ARRAY_COUNT(this->breath_node_points); i++) {
        VecCopy(&this->breath_node_points[i], &this->position);
    }
    VecCopy(&this->breath_origin, &this->position);
    VecCopy(&this->breath_direction, &this->position);
    VecCopy(&this->breath_effect_position, &this->position);
    for (i = 0; i < ARRAY_COUNT(this->node_positions); i++) {
        VecCopy(&this->node_positions[i], &this->position);
    }
    this->target_vector.x = 0.0f;
    this->target_vector.y = 0.0f;
    this->target_vector.z = 0.0f;
    this->target_distance = 0.0f;
    this->height = 0.0f;
    this->defaultHeightOffset = 0.0f;
    this->heightOffset = this->defaultHeightOffset;
    this->pad_5e4 = 0.0f;
    this->last_flight_direction.x = 0.0f;
    this->last_flight_direction.y = 0.0f;
    this->last_flight_direction.z = 0.0f;
    this->curve0.reset_coords();
    this->curve1.reset_coords();
    VecCopy(&this->sound_origin, &this->position);
    VecCopy(&this->last_body_center, &this->position);
    this->camera_eye_raised = 0;
    this->airTurnVelocity = 0;
    this->airTurnDirection = 1;
    this->airTurnAcceleration = 0.0f;
    this->airTurnFinalAcceleration = 0.0f;
    this->airTurnTime = 0.0f;
    this->sequenceCursor = DRAGON_PRIMARY_SEQUENCE_START;
    this->hpThreshold = 0;
    this->finalHpThreshold = this->hpmax * 3 / 10;
    this->stat_block->proportions = 10.0f;
    this->update_damage_threshold();
    this->tail = new TBoss1DragonEffTail(this, &this->node_positions[15]);
    this->attack_history = new AreaAttackHistory(4);
    this->collider = new TBoss1DragonColli(&this->sub_tasks);
    this->destinationX = 0.0f;
    this->destinationZ = 0.0f;
    this->savedX = 0.0f;
    this->savedZ = 0.0f;
    this->sector_count = 0;
    this->crater_count = 0;
    for (i = 0; i < ARRAY_COUNT(this->sector_radii); i++) {
        this->sector_radii[i] = 0.0f;
    }
    this->moko_hill = new TObjBoss1MokoHill_SoloM(tl_05, &this->position, &this->rotation.y);
    this->burrow_run_count = 0;
    for (j = 0; j < ARRAY_COUNT(this->viewFade); j++) {
        this->viewFade[j].activate_and_dispatch();
    }
    this->pad_758 = 0;
    this->pad_75c = 0xA8C;
    this->player_controlled = 0;
    this->target_client_id = NO_ENTITY_ID;
    this->controlTimer = 0;
    this->facingAngle = 0;
    switch (TBoss1Dragon::isV2Mode()) {
    case 0:
        this->attack_kind = ATTACK_KIND_FIRE;
        this->effectResource = (DragonEffectResource *)boss1_dragon_normal_action_table;
        break;
    case 1:
        this->attack_kind = ATTACK_KIND_ICE_NO_FREEZE;
        this->effectResource = (DragonEffectResource *)boss1_dragon_normal_particle_table;
        break;
    }
    this->attack_collider = new TBoss1DragonAttackCollider(NULL, this);
    this->stateStep = 0;
    this->impactAge = 0;
    this->action_frames = 0;
    this->demo_flag = 0;
    this->action_angle = 0;
    this->action_spin = 0;
    this->fallVelocity = 0.0f;
    this->rootHeight = 0.0f;
    this->action_speed = 0.0f;
    this->vertical_speed = 0.0f;
    this->root_height_speed = 0.0f;
    this->action_point.x = 0.0f;
    this->action_point.y = 0.0f;
    this->action_point.z = 0.0f;
    this->pad_89c = 0.0f;
    this->pad_8a0 = 0.0f;
    this->pad_8a4 = 0.0f;
    this->ground_impact_done = 0;
    this->breath_particles[0] = 0;
    this->breath_particles[1] = 0;
    this->breath_particles[2] = 0;
    this->controller_input = &controller_input_state.controllers[2];
    this->run_mode_locked = 0;
    this->mode = DRAGON_MODE_IDLE;
    if (is_online()) {
        if (this->is_local_floor_leader()) {
            this->run_mode = BOSS_RUN_MODE_OWNER;
        } else {
            this->run_mode = BOSS_RUN_MODE_FOLLOWER;
        }
    } else {
        this->run_mode = BOSS_RUN_MODE_OWNER;
    }
    this->restart_primary_sequence();
    this->mode = DRAGON_MODE_APPEARANCE;
    if (!(this->flags & DRAGON_FLAG_ALREADY_BEATEN)) {
        this->dispatch_action(this->mode, ENEMY_STATE_ENTER);
    }
    this->run_mode_changed = 0;
}

#pragma pop

TBoss1Dragon::~TBoss1Dragon() {
    if (this->attack_collider != 0) {
        delete this->attack_collider;
        this->attack_collider = 0;
    }
    if (this->moko_hill != 0) {
        this->moko_hill->queue_destruction();
        this->moko_hill = 0;
    }
    if (this->collider != 0) {
        delete this->collider;
        this->collider = 0;
    }
    if (this->attack_history != 0) {
        delete this->attack_history;
        this->attack_history = 0;
    }
    if (this->tail != 0) {
        delete this->tail;
        this->tail = 0;
    }
    free_collision_body_parts(this);
    if (boss1_dragon_main_instance == this) {
        boss1_dragon_main_instance = NULL;
    }
}

void TBoss1Dragon::run_task() {
    s16 mode;
    boss_run_mode state;
    boss_run_mode old_state;
    s32 teammate_state;
    if (check_demo_mode()) {
        this->run_demo_task();
        return;
    }
    if (this->flags & DRAGON_FLAG_ALREADY_BEATEN) {
        this->send_entity_set_flags();
        this->queue_destruction();
        return;
    }
    if ((s32)this->player_controlled != 0) {
        this->hold_captured_player();
        this->controlTimer = (s32)(this->controlTimer + 1);
    } else if (is_online() && ((s32)this->run_mode_locked == 0)) {
        old_state = this->run_mode;
        if (this->is_local_floor_leader()) {
            this->run_mode = BOSS_RUN_MODE_OWNER;
            if ((s32)this->run_mode != old_state) {
                this->run_mode_changed = 1;
            }
        } else {
            this->run_mode = BOSS_RUN_MODE_FOLLOWER;
        }
    }
    teammate_state = TObjEneDD::query_teammate_state();
    this->update_attack_stat_status();
    this->update_defense_stat_status();
    if (teammate_state == 0) {
        mode = this->mode;
        if ((mode == DRAGON_MODE_DEATH) || (mode == DRAGON_MODE_FADE)) {
            this->actorFlags = (s32)(this->actorFlags | ACTOR_FLAG_DEAD);
        } else {
            this->actorFlags = (s32)(this->actorFlags & ~ACTOR_FLAG_DEAD);
        }
        if ((s32)this->player_controlled != 0) {
            if ((s32)this->target_client_id == (s32)local_client_id) {
                if (this->was_hit() && this->is_primary_sequence()) {
                    ;
                    if ((s16)this->hp < (s16)this->finalHpThreshold) {
                        this->hp = this->finalHpThreshold;
                    }
                    this->clear_attack_receipts();
                }
                if (boss1_dragon_player_control == 0) {
                    this->release_held_player();
                } else {
                    this->check_death();
                }
                this->dispatch_action(this->mode, ENEMY_STATE_OWNER_UPDATE);
                this->dispatch_action(this->mode, ENEMY_STATE_UPDATE);
            } else {
                if (this->was_hit() && this->is_primary_sequence()) {
                    ;
                    if ((s16)this->hp < (s16)this->finalHpThreshold) {
                        this->hp = this->finalHpThreshold;
                    }
                    this->clear_attack_receipts();
                }
                if (boss1_dragon_player_control == 0) {
                    this->release_held_player();
                }
                this->dispatch_action(this->mode, ENEMY_STATE_UPDATE);
            }
        } else {
            state = this->run_mode;
            if (state != BOSS_RUN_MODE_FOLLOWER) {
                if (state == BOSS_RUN_MODE_DEBUG) {
                    this->dispatch_action(this->mode, ENEMY_STATE_DEBUG_DECIDE);
                } else {
                    if (this->was_hit() && this->is_primary_sequence()) {
                        ;
                        if ((s16)this->hp < (s16)this->finalHpThreshold) {
                            this->hp = this->finalHpThreshold;
                        }
                        this->clear_attack_receipts();
                    }
                    this->choose_next_action();
                }
                this->dispatch_action(this->mode, ENEMY_STATE_OWNER_UPDATE);
                this->dispatch_action(this->mode, ENEMY_STATE_UPDATE);
            } else {
                if (this->was_hit() && this->is_primary_sequence()) {
                    ;
                    if ((s16)this->hp < (s16)this->finalHpThreshold) {
                        this->hp = this->finalHpThreshold;
                    }
                    this->clear_attack_receipts();
                }
                this->dispatch_action(this->mode, ENEMY_STATE_UPDATE);
            }
        }
    }
    this->save_mode();
    this->update_body_colliders();
    this->update_position_history();
    this->submit_default_cursor_candidate();
    add_radar_scaled_marker(&this->position, RADAR_ENEMY_COLOR, 1, 1, 2.0f);
    VecCopy(&this->last_body_center, &this->body_center);
    if (teammate_state == 0) {
        this->sub_tasks.run_tasks();
    }
    project_sound_origin_from_camera(&this->position, &this->sound_origin, 0.4f);
}

void TBoss1Dragon::choose_next_action() {
    if (this->is_primary_sequence()) {
        if (!(this->flags & 0x400)) {
            if (update_max_hp_phase() == 0) {
                if (check_phase_advance() != 0) {
                    return;
                }
                goto continue_sequence;
            }
        } else {
            goto continue_sequence;
        }
    } else {
        if (!(this->flags & 0x800) && (this->hp <= 0)) {
            if ((s32)this->phase == DRAGON_PHASE_AIR) {
                if ((s32)enable_v2_features != 0) {
                    this->request_state_change(DRAGON_MODE_FALL_TO_DEATH);
                    return;
                }
                transition_enemy_state(DRAGON_MODE_FALL_TO_DEATH);
                return;
            }
            this->request_state_change(DRAGON_MODE_DEATH);
            return;
        }
    continue_sequence:
        if (boss1_dragon_hold_mode != 0) {
            this->dispatch_action(this->mode, ENEMY_STATE_DEBUG_DECIDE);
            return;
        }
        if ((s32)this->player_controlled != 0) {
            this->dispatch_action(this->mode, ENEMY_STATE_PLAYER_DECIDE);
            return;
        }
        this->dispatch_action(this->mode, ENEMY_STATE_AI_DECIDE);
    }
}

void TBoss1Dragon::check_death() {
    if (this->is_primary_sequence()) {
        if (update_max_hp_phase() != 0) {
            return;
        }
        goto dispatch_final_action;
    }
    if (!(this->flags & 0x800) && ((s32)this->hp <= 0)) {
        if ((s32)this->phase == DRAGON_PHASE_AIR) {
            this->request_state_change(DRAGON_MODE_FALL_TO_DEATH);
            return;
        }
        this->request_state_change(DRAGON_MODE_DEATH);
        return;
    }
dispatch_final_action:
    this->dispatch_action(this->mode, ENEMY_STATE_PLAYER_DECIDE);
}

void TBoss1Dragon::refresh_target() {}

void TBoss1Dragon::run_death_reaction() {}

void TBoss1Dragon::run_hit_reaction() {}

void TBoss1Dragon::run_miss_reaction() {}

void TBoss1Dragon::update_position_history() {
    VecCopy(&this->body_center, &this->node_positions[0]);
    VecCopy(&this->center, &this->body_center);
}

void TBoss1Dragon::update_body_colliders() {
    Vec pts[7];
    Vec *p;
    f32 lim;
    s32 off;
    s32 i;
    CollisionBody *c;
    p = pts;
    VecCopy(p++, this->node_positions);
    VecCopy(p++, &this->node_positions[5]);
    VecCopy(p++, &this->node_positions[3]);
    VecCopy(p++, &this->node_positions[1]);
    VecCopy(p++, &this->node_positions[32]);
    VecCopy(p++, &this->node_positions[12]);
    VecCopy(p, &this->node_positions[17]);
    update_local_colliders_from_world(pts);
    lim = 30.0f;
    i = 0;
    off = 0;
    do {
        c = &this->bodies[i];
        if (c->offset.y >= lim) {
            set_collider_contact_high(c);
        } else {
            set_collider_contact_low(c);
        }
        i++;
        off += sizeof(CollisionBody);
    } while (i < 7);
    if (this->mode != DRAGON_MODE_HEAD_DOWN_ATTACK) {
        set_collider_contact_high(&this->bodies[3]);
        set_collider_contact_high(&this->bodies[4]);
    }
    this->bodies[0].defense = boss1_dragon_behavior_params[0]->defense[2];
    this->bodies[1].defense = boss1_dragon_behavior_params[0]->defense[1];
    this->bodies[2].defense = boss1_dragon_behavior_params[0]->defense[1];
    this->bodies[3].defense = boss1_dragon_behavior_params[0]->defense[2];
    this->bodies[4].defense = boss1_dragon_behavior_params[0]->defense[2];
    this->bodies[5].defense = boss1_dragon_behavior_params[0]->defense[0];
    this->bodies[6].defense = boss1_dragon_behavior_params[0]->defense[2];
}

s32 TBoss1Dragon::update_linked_epsilon_position() {
    return this->update_linked_position(1000.0f);
}

void TBoss1Dragon::calc_target_vector() {
    this->target_vector.x = this->destination.x - this->breath_origin.x;
    this->target_vector.y = 0.0f;
    this->target_vector.z = this->destination.z - this->breath_origin.z;
    this->target_distance = normalize_vector_xz(&this->target_vector);
}

void TBoss1Dragon::calc_forward_point(f32 *x, f32 *z) {
    *x = __fmadds(185.0f, sin_table_lookup(this->rotation.y), this->position.x);
    *z = __fmadds(185.0f, cos_table_lookup(this->rotation.y), this->position.z);
}

s32 TBoss1Dragon::is_destination_ahead() {
    Vec pt;
    Vec diff;
    Vec unused;

    this->calc_forward_point(&pt.x, &pt.z);
    VecCopy(&diff, &this->destination);
    subtract_vector(&diff, &pt);
    return normalize_vector_xz(&diff) <= 35.0f;
}

f32 TBoss1Dragon::sample_root_height() {
    struct Vec v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    push_matrix_from(identity_matrix);
    scale_matrix(0, 2.0f, 2.0f, 2.0f);
    bind_motion_context((NJS_MOTION *)this->current_motion, this->frame);
    compose_motion_node_matrix(this->model);
    matrix_mult_vec(NULL, &v, &v);
    pop_matrix();
    return v.y;
}

void TBoss1Dragon::restart_primary_sequence() {
    select_sequence(0);
}

void TBoss1Dragon::select_sequence(int secondary) {
    if (secondary == 0) {
        sequenceCursor = DRAGON_PRIMARY_SEQUENCE_START;
        return;
    }
    sequenceCursor = DRAGON_SECONDARY_SEQUENCE_START;
}

s32 TBoss1Dragon::is_primary_sequence() {
    return sequenceCursor < DRAGON_SECONDARY_SEQUENCE_START;
}

s32 TBoss1Dragon::is_secondary_sequence() {
    return (u8)(sequenceCursor >= DRAGON_SECONDARY_SEQUENCE_START);
}

void TBoss1Dragon::update_damage_threshold() {
    s16 current = this->hp;
    s32 hp = this->hpmax;
    s16 step = hp / 10;
    s16 threshold = hp - step;
    step += step;
    while (current <= threshold) {
        threshold -= step;
    }
    hpThreshold = threshold;
}

s32 TBoss1Dragon::select_air_fire_target(Vec *out) {
    TObjChara *p;
    TObjChara *list[12];
    s32 top;
    s32 count;
    s32 i;
    s32 best;
    Vec *apos;
    TObjChara *a;
    TObjChara *b;
    s32 found;
    s32 i2;
    s32 j;
    f32 range;
    s32 sum;
    range = 6400.0f;
    count = 0;
    for (i = 0; i < CLIENT_SLOT_COUNT; i++) {
        p = get_player_by_client_id(i);
        if (p->is_valid_target() && horizontal_distance_squared(&p->position, &this->position) >= range) {
            list[count++] = p;
        }
    }
    if (count <= 0) {
        return 0;
    }
    if (count == 1) {
        VecCopy(out, &list[0]->position);
    } else {
        range = 100.0f;
        best = 0;
        found = 0;
        for (i2 = 0; i2 < count; i2++) {
            a = list[i2];
            apos = &a->position;
            for (j = i2 + 1; j < count; j++) {
                b = list[j];
                if (newton_sqrtf(horizontal_distance_squared(&b->position, apos)) < range) {
                    found = 1;
                    sum = a->hp + b->hp;
                    if (sum > best) {
                        best = sum;
                        out->x = 0.5f * (apos->x + b->position.x);
                        out->y = 0.5f * (apos->y + b->position.y);
                        out->z = 0.5f * (apos->z + b->position.z);
                    }
                }
            }
        }
        if (found == 0) {
            s32 k;
            top = 0;
            for (k = 0; k < count; k++) {
                if (top < list[k]->hp) {
                    top = list[k]->hp;
                    VecCopy(out, &list[k]->position);
                }
            }
        }
    }
    return 1;
}

s32 TBoss1Dragon::choose_burrow_ring_destination(Vec *out) {
    s32 idx;
    f32 r;
    idx = (s32)floor_to_float((f32)ARRAY_COUNT(this->sector_radii) * this->random_ratio());
    if (this->sector_count < ARRAY_COUNT(this->sector_radii)) {
        this->sector_count++;
        while (0.0f != this->sector_radii[idx]) {
            idx++;
            if (idx >= ARRAY_COUNT(this->sector_radii)) {
                idx = 0;
            }
        }
        r = this->rand_range(100.0f, 220.0f);
        this->sector_radii[idx] = r;
    } else {
        r = this->sector_radii[idx];
    }
    out->x = r * sin_table_lookup(idx * ANGLE_DEGREES(30));
    out->y = 0.0f;
    out->z = r * cos_table_lookup(idx * ANGLE_DEGREES(30));
    return 1;
}

void TBoss1Dragon::prepare_flight_destination(Vec *dest) {
    if (this->is_primary_sequence()) {
        VecCopy(&this->destination, &this->position);
        this->destination.y = 0.0f;
        normalize_vector_xz(&this->destination);
        this->destination.x *= -100.0f;
        this->destination.z *= -100.0f;
        return;
    }
    VecCopy(&this->destination, &boss1_dragon_arena_center);
}

s32 TBoss1Dragon::select_forward_target() {
    u16 selected[4];
    Vec delta;
    Vec fwd;
    f32 cutoff;
    s32 n;
    s32 count;
    TObjPlayer *p;
    s32 i;
    n = 0;
    count = TLobby::get_game_mode();
    if (count > 4) {
        count = 4;
    }
    cutoff = cos_table_lookup(0x3000);
    fwd.x = sin_table_lookup(this->rotation.y);
    fwd.y = 0.0f;
    fwd.z = cos_table_lookup(this->rotation.y);
    for (i = 0; i < count; i++) {
        p = TObjPlayer::get_player_data(i);
        if (p->is_alive()) {
            VecCopy(&delta, &p->position);
            subtract_vector(&delta, &this->position);
            normalize_vector_xz(&delta);
            if (vec3_dot(&delta, &fwd) > cutoff) {
                selected[n++] = p->get_entity_id();
            }
        }
    }
    if (n <= 0) {
        this->enemy_clear_target();
        return 0;
    }
    if (n == 1) {
        enemy_set_target_id(selected[0]);
        return 1;
    }
    enemy_set_target_id(selected[(s32)floor_to_float((f32)n * this->random_ratio())]);
    return 1;
}

void TBoss1Dragon::play_se_at_pos(s32 id) {
    play_sound_effect(id, &this->sound_origin, 0, 0);
}

void TBoss1Dragon::spawn_trap(s32 id) {
    play_persistent_sound(id, this, &this->sound_origin, 0, 0);
}

void TBoss1Dragon::play_sound_if_in_band() {
    if (this->is_passing_frame(4.0f) || this->is_passing_frame(24.5f)) {
        this->play_se_at_pos(0x4003A801);
    }
}

void TBoss1Dragon::play_nearby_se() {
    if (this->is_passing_frame(5.0f)) {
        this->play_se_at_pos(0x4003A804);
    }
}

void TBoss1Dragon::clearState() {
    phase = DRAGON_PHASE_GROUND;
}

void TBoss1Dragon::setActive() {
    phase = DRAGON_PHASE_AIR;
}

void TBoss1Dragon::setPhase2() {
    phase = DRAGON_PHASE_UNDERGROUND;
}

void TBoss1Dragon::beginHeightTransition() {
    flags |= 0x100;
    height = position.y;
    heightOffset = defaultHeightOffset;
}

void TBoss1Dragon::set_flight_height() {
    this->flags = (s32)(this->flags | 0x100);
    this->height = (f32)(180.0f + this->position.y);
    this->heightOffset = (f32)(180.0f + this->defaultHeightOffset);
}

void TBoss1Dragon::set_burrow_height() {
    this->flags = (s32)(this->flags & 0xFFFFFEFF);
    this->height = (f32)(-400.0f + this->position.y);
    this->heightOffset = (f32)(-400.0f + this->defaultHeightOffset);
}

void TBoss1Dragon::set_air_turn_direction(s32 angle, s32 target_angle) {
    if (angle_diff_s16(angle, target_angle) >= 0) {
        this->airTurnDirection = 1;
        return;
    }
    this->airTurnDirection = -1;
}

void TBoss1Dragon::init_air_turn(s32 targetAngle) {
    f32 target;
    f32 difference;
    f32 work;
    f32 half;
    airTurnVelocity = (s16)airTurnVelocity;
    target = (f32)airTurnVelocity;
    difference = (f32)angle_diff_s16(rotation.y, targetAngle);
    f32 duration = 35.0f;
    f32 endTime = 25.0f;
    half = 0.5f;
    airTurnFinalAcceleration = -(__fnmsubs(target * 0.5f, duration, difference) * 2.0f) / 1500.0f;
    airTurnAcceleration = __fnmadds(airTurnFinalAcceleration, endTime, target) / duration;
    airTurnTime = 0.0f;
    airTurnInitialVelocity = target;
    airTurnFinalVelocity = -(airTurnFinalAcceleration * endTime);
    work = half * airTurnAcceleration;
    work = __fmadds(work, duration, target);
    airTurnMidpointAngle = duration * work;
    airTurnStartAngle = rotation.y;
}

s32 TBoss1Dragon::advance_air_turn() {
    f32 t;
    airTurnTime += 1.0f;
    t = airTurnTime;
    if (t <= 35.0f) {
        rotation.y = airTurnStartAngle + (s32)(t * __fmadds(0.5f * airTurnAcceleration, t, airTurnInitialVelocity));
        return 0;
    }
    if (t <= 60.0f) {
        t -= 35.0f;
        rotation.y =
            airTurnStartAngle +
            (s32)__fmadds(t, __fmadds(0.5f * airTurnFinalAcceleration, t, airTurnFinalVelocity), airTurnMidpointAngle);
        return 0;
    }
    return 1;
}

void TBoss1Dragon::reload_difficulty_stats() {
    this->reload_stats_keep_hp_tp(boss1_dragon_base_params[boss1_dragon_base_stat_indices[0]],
                                  boss1_dragon_part_hp_stats[boss1_dragon_attack_stat_indices[0]],
                                  boss1_dragon_resistance_params[boss1_dragon_resistance_stat_indices[0]]);
}

void TBoss1Dragon::reset_tail_hp() {
    this->reset_hp(NULL, boss1_dragon_part_hp_stats[1], NULL);
}

void TBoss1Dragon::reload_stats_for_phase(Boss1DragonParams *) {
    this->reload_stats_keep_hp_tp(boss1_dragon_base_params[boss1_dragon_base_stat_indices[2]],
                                  boss1_dragon_part_hp_stats[boss1_dragon_attack_stat_indices[2]],
                                  boss1_dragon_resistance_params[boss1_dragon_resistance_stat_indices[2]]);
}

void TBoss1Dragon::reload_impact_stats() {
    this->reload_stats_keep_hp_tp(boss1_dragon_base_params[boss1_dragon_base_stat_indices[3]],
                                  boss1_dragon_part_hp_stats[boss1_dragon_attack_stat_indices[3]],
                                  boss1_dragon_resistance_params[boss1_dragon_resistance_stat_indices[3]]);
}

void handle_6x10_dragon_boss_actions(G_DragonBossActions_6x10_6x11 *packet) {
    TBoss1Dragon *x;
    packet->bswap_6x10();
    x = (TBoss1Dragon *)get_enemy_entity(packet->header.entity_id);
    if (x != NULL) {
        x->copy_params(packet);
    }
}

void TBoss1Dragon::copy_params(G_DragonBossActions_6x10_6x11 *action) {
    enemy_set_target_id((u16)action->target_id);
    this->sequenceCursor = action->action_index;
    transition_enemy_state(action->state);
}

void handle_6x11_dragon_boss_actions(G_DragonBossActions_6x10_6x11 *packet) {
    TBoss1Dragon *x;
    packet->bswap_6x11();
    x = (TBoss1Dragon *)get_enemy_entity(packet->header.entity_id);
    if (x != NULL) {
        x->set_params(packet);
    }
}

void TBoss1Dragon::set_params(G_DragonBossActions_6x10_6x11 *action) {
    enemy_set_target_id((u16)action->target_id);
    this->sequenceCursor = action->action_index;
    if ((s16)this->mode != (s16)action->state) {
        transition_enemy_state(action->state);
    }
}

void handle_6x12_dragon_boss_actions(G_DragonBossActions_6x12 *packet) {
    TBoss1Dragon *x;
    packet->bswap();
    x = (TBoss1Dragon *)get_enemy_entity(packet->action.header.entity_id);
    if (x != NULL) {
        x->receive_state_request(packet);
    }
}

void TBoss1Dragon::receive_state_request(G_DragonBossActions_6x12 *sync) {
    const G_DragonBossActions_6x10_6x11 *action = &sync->action;
    s32 state;
    enemy_set_target_id((u16)action->target_id);
    this->sequenceCursor = action->action_index;
    this->savedX = sync->x;
    this->savedZ = sync->z;
    this->dispatch_action(action->state, ENEMY_STATE_RECEIVE_REQUEST);
    state = action->state;
    if ((s16)this->mode != state) {
        transition_enemy_state(state);
    }
}

void TBoss1Dragon::send_state_sync() {
    G_DragonBossActions_6x12 pkt;
    pkt.init();
    pkt.action.header.entity_id = this->entity_id;
    pkt.action.state = this->mode;
    pkt.action.action_index = (s16)this->sequenceCursor;
    pkt.action.target_id = this->target_id;
    pkt.x = this->destinationX;
    pkt.z = this->destinationZ;
    pkt.send();
}

void TBoss1Dragon::request_state_change(u32 state32) {
    G_DragonBossActions_6x12 pkt;

    dispatch_action(state32, ENEMY_STATE_SEND_REQUEST);
    pkt.init();
    pkt.action.header.entity_id = entity_id;
    pkt.action.state = state32;
    pkt.action.action_index = sequenceCursor;
    pkt.action.target_id = target_id;
    pkt.x = destinationX;
    pkt.z = destinationZ;
    pkt.send();
}

void TBoss1Dragon::restoreTargetPosition() {
    destination.x = savedX;
    destination.z = savedZ;
}

void TBoss1Dragon::copySavedX(int *x) {
    *x = (int)savedX;
}

void TBoss1Dragon::restorePosition() {
    position.x = savedX;
    position.z = savedZ;
}

void TBoss1Dragon::saveTargetDestination() {
    destinationX = destination.x;
    destinationZ = destination.z;
}

void TBoss1Dragon::setDestinationX(int x) {
    destinationX = (f32)x;
    destinationZ = 0.0f;
}

void TBoss1Dragon::saveCurrentDestination() {
    destinationX = position.x;
    destinationZ = position.z;
}

void TBoss1Dragon::next_sequence_action() {
    s32 idx;
    s32 *seq;
    s32 code;
    s32 again;

    s32 pos = this->sequenceCursor;
    if (pos < DRAGON_SECONDARY_SEQUENCE_START) {
        idx = pos;
        switch (TBoss1Dragon::isV2Mode()) {
        case 0:
            seq = boss1_dragon_primary_sequence_table;
            break;
        case 1:
            seq = boss1_dragon_primary_sequence_table_b;
            break;
        }
    } else {
        idx = pos - DRAGON_SECONDARY_SEQUENCE_START;
        switch (TBoss1Dragon::isV2Mode()) {
        case 0:
            seq = boss1_dragon_action_sequence_table;
            break;
        case 1:
            seq = boss1_dragon_action_sequence_table_b;
            break;
        }
    }
    do {
        code = seq[idx];
        again = 0;
        idx++;
        this->sequenceCursor++;
        switch (code) {
        case DRAGON_SEQUENCE_RESTART_PRIMARY:
            this->sequenceCursor = DRAGON_PRIMARY_SEQUENCE_START;
            again = 1;
            idx = 0;
            break;
        case DRAGON_SEQUENCE_RESTART_SECONDARY:
            this->sequenceCursor = DRAGON_SECONDARY_SEQUENCE_START;
            again = 1;
            idx = 0;
            break;
        }
    } while (again != 0);
    this->request_state_change(code);
}

void TBoss1Dragon::remap_sequence_after_recovery() {
    if ((s32)this->player_controlled != 0) {
        next_sequence_action();
        return;
    }
    if (this->update_max_hp_phase() == 0) {
        switch (TBoss1Dragon::isV2Mode()) {
        case 0:
            this->sequenceCursor = boss1_dragon_sequence_remap_table[this->sequenceCursor];
            break;
        case 1:
            this->sequenceCursor = boss1_dragon_sequence_remap_table_b[this->sequenceCursor];
            break;
        }
        next_sequence_action();
    }
}

s32 TBoss1Dragon::update_max_hp_phase() {
    s16 threshold;

    if ((s16)this->hp <= (threshold = this->finalHpThreshold)) {
        this->hp = threshold;
        this->select_sequence(1);
        if ((s32)this->phase == DRAGON_PHASE_GROUND) {
            this->request_state_change(DRAGON_MODE_STRETCH);
            return 1;
        }
        this->request_state_change(DRAGON_MODE_FALL_TO_STRETCH);
        return 1;
    }
    return 0;
}

s32 TBoss1Dragon::check_phase_advance() {
    if ((s16)this->hp <= (s16)this->hpThreshold) {
        if ((s32)this->phase == DRAGON_PHASE_AIR) {
            this->request_state_change(DRAGON_MODE_FALL_TO_HEAD_DOWN_ATTACK);
            return 1;
        }
        this->request_state_change(DRAGON_MODE_HEAD_DOWN_ATTACK);
        return 1;
    }
    return 0;
}

f32 TBoss1Dragon::calc_burrow_speed() {
    return __fmadds(4.0f, (f32)this->burrow_run_count, 4.0f);
}

void TBoss1Dragon::spawn_impact_crater(Vec *pos) {
    Vec position;
    s32 count;
    VecCopy(&position, pos);
    count = this->crater_count;
    if (count < 12) {
        position.y = __fmadds(0.05f, (f32)count, position.y);
        this->crater_count = (count + 1);
        TObjBoss1Crater::create(tl_02, &position);
    }
    spawn_particle_effect_with_flags(&position, this->effectResource->particle_ids[0], 0x840);
    TCameraCtrl::set_shake_preset(CAMERA_SHAKE_HEAVY);
}

void TBoss1Dragon::start_rumble() {
    start_pad_rumble_at(&this->position, 0xE0, this);
}

void TBoss1Dragon::apply_foot_step_attack(int side) {
    DragonAttackParams params = TBoss1Dragon::foot_step_attack_params;
    Vec *a;
    Vec *b;

    fill_value_array(this->attack_history);
    if (side == 0) {
        a = &this->node_positions[5];
        b = &this->node_positions[6];
    } else {
        a = &this->node_positions[3];
        b = &this->node_positions[4];
    }
    reset_hp(NULL, boss1_dragon_part_hp_stats[0], NULL);
    switch (TBoss1Dragon::isV2Mode()) {
    case 0:
        TObjEneDD::emit_enemy_effect(this, a, &params, this->attack_history);
        TObjEneDD::emit_enemy_effect(this, b, &params, this->attack_history);
        break;
    case 1:
        this->emit_v2_enemy_effect(a, &params, this->attack_history);
        this->emit_v2_enemy_effect(b, &params, this->attack_history);
        break;
    }
    reset_hp(NULL, boss1_dragon_part_hp_stats[0], NULL);
    spawn_particle_effect_with_flags(b, this->effectResource->particle_ids[3], PARTICLE_FLAG_ANY_DISTANCE);
}

void TBoss1Dragon::apply_foot_attack_pair_0() {
    apply_foot_step_attack(0);
}

void TBoss1Dragon::apply_foot_attack_pair_1() {
    apply_foot_step_attack(1);
}

void TBoss1Dragon::apply_landing_attack() {
    DragonAttackParams stack;
    copy_dragon_attack_params(&stack, &boss1_dragon_attack_sphere_params);
    stack.radius = boss1_dragon_behavior_params[0]->landing_attack_radius;
    this->reload_stats_for_phase(boss1_dragon_behavior_params[0]);
    switch (TBoss1Dragon::isV2Mode()) {
    case 0:
        this->emit_effect_at_position(&stack);
        break;
    case 1:
        this->emit_v2_effect_at_position(&stack);
        break;
    }
    this->reload_difficulty_stats();
}

void TBoss1Dragon::apply_head_fall_attack() {
    reset_hp(NULL, boss1_dragon_part_hp_stats[4], NULL);
    switch (TBoss1Dragon::isV2Mode()) {
    case 0:
        emit_effect_at_position(&boss1_dragon_head_fall_attack_params);
        break;
    case 1:
        this->emit_v2_effect_at_position(&boss1_dragon_head_fall_attack_params);
        break;
    }
    reset_hp(NULL, boss1_dragon_part_hp_stats[0], NULL);
}

void TBoss1Dragon::sweep_body_attack_spheres(f32 a, f32 b, f32 c) {
    f32 factor;
    Vec pos;
    Vec base;
    DragonAttackParams fx = boss1_dragon_head_fall_attack_params;
    f32 s0;
    f32 s1;
    f32 d;

    fx.radius = a - 2.0f;
    fill_value_array(this->attack_history);
    s0 = sin_table_lookup(this->rotation.y);
    s1 = cos_table_lookup(this->rotation.y);
    VecCopy(&base, &this->position);
    base.x = __fmadds(-4.0f, s1, base.x);
    base.y = 0.0f;
    base.z = __fnmsubs(-4.0f, s0, base.z);
    d = 0.5f * (b + c);
    VecCopy(&pos, &base);
    pos.x = __fmadds(s0, d, pos.x);
    pos.z = __fmadds(s1, d, pos.z);
    spawn_particle_effect_with_flags(&pos, this->effectResource->particle_ids[3], PARTICLE_FLAG_ANY_DISTANCE);
    this->reset_hp(NULL, boss1_dragon_part_hp_stats[4], NULL);
    c = c - a;
    d = b - a;
    factor = 2.0f;
    a = a * factor;
    b = 0.5f * (0.5f * a);
    while (d > c) {
        VecCopy(&pos, &base);
        pos.x = __fmadds(s0, d, pos.x);
        pos.z = __fmadds(s1, d, pos.z);
        switch (TBoss1Dragon::isV2Mode()) {
        case 0:
            TObjEneDD::emit_enemy_effect(this, &pos, &fx, this->attack_history);
            break;
        case 1:
            this->emit_v2_enemy_effect(&pos, &fx, this->attack_history);
            break;
        }
        d -= a;
        push_matrix();
        post_translate_matrix(&pos.x);
        scale_matrix(0, b, 2.0f, b);
        draw_chunk_object(debug_cylinder_object);
        pop_matrix();
    }
    this->reset_hp(NULL, boss1_dragon_part_hp_stats[0], NULL);
}

void TBoss1Dragon::sweep_head_fall_spheres_early() {
    sweep_body_attack_spheres(10.0f, -60.0f, -140.0f);
}

void TBoss1Dragon::sweep_head_fall_spheres_late() {
    sweep_body_attack_spheres(10.0f, 90.0f, 60.0f);
}

void TBoss1Dragon::apply_ground_impact_attack() {
    reload_impact_stats();
    switch (TBoss1Dragon::isV2Mode()) {
    case 0:
        this->emit_effect_at_position(&boss1_dragon_ground_impact_params);
        break;
    case 1:
        this->emit_v2_effect_at_position(&boss1_dragon_ground_impact_params);
        break;
    }
    reload_difficulty_stats();
}

#pragma push
#pragma scheduling off

void copy_dragon_attack_params(DragonAttackParams *destination, const DragonAttackParams *source) {
    __memcpy(destination, source, 8);
    destination->radius = source->radius;
    // Character views start at the complete objects, not a smaller member.
    __memcpy(reinterpret_cast<u8 *>(destination) + 12, reinterpret_cast<const u8 *>(source) + 12, 8);
}

#pragma pop
#pragma push
#pragma opt_common_subs off

void TBoss1Dragon::sweep_death_body_attack() {
    Vec *pts[8];
    Vec pos;
    DragonAttackParams params;
    s32 i;
    s32 off;
    reset_hp(NULL, boss1_dragon_part_hp_stats[4], NULL);
    fill_value_array(this->attack_history);
    copy_dragon_attack_params(&params, &boss1_dragon_head_fall_attack_params);
    VecCopy(&pos, &this->node_positions[12]);
    params.radius = 15.0f;
    switch (TBoss1Dragon::isV2Mode()) {
    case 0:
        TObjEneDD::emit_enemy_effect(this, &pos, &params, this->attack_history);
        break;
    case 1:
        this->emit_v2_enemy_effect(&pos, &params, this->attack_history);
        break;
    }
    params.radius = 12.0f;
    pts[0] = &this->node_positions[7];
    pts[1] = &this->node_positions[9];
    for (i = 0; i < 2; i++) {
        switch (TBoss1Dragon::isV2Mode()) {
        case 0:
            TObjEneDD::emit_enemy_effect(this, pts[i], &params, this->attack_history);
            break;
        case 1:
            this->emit_v2_enemy_effect(pts[i], &params, this->attack_history);
            break;
        }
    }
    params.radius = 11.0f;
    pts[0] = &this->node_positions[14];
    pts[1] = &this->node_positions[15];
    pts[2] = &this->node_positions[16];
    pts[3] = &this->node_positions[17];
    for (i = 0; i < 4; i++) {
        switch (TBoss1Dragon::isV2Mode()) {
        case 0:
            TObjEneDD::emit_enemy_effect(this, pts[i], &params, this->attack_history);
            break;
        case 1:
            this->emit_v2_enemy_effect(pts[i], &params, this->attack_history);
            break;
        }
    }
    reset_hp(NULL, boss1_dragon_part_hp_stats[0], NULL);
}

#pragma pop

void TBoss1Dragon::apply_trail_attack() {
    TObjBoss1MokoHill_SoloM *moko_hill = this->moko_hill;
    if ((moko_hill != NULL) && moko_hill->is_dragon_trail_damaging()) {
        DragonAttackParams params = dragon_breath_attack_params;
        params.attack.power = boss1_dragon_behavior_params[0]->trail_attack_power;
        switch (TBoss1Dragon::isV2Mode()) {
        case 0:
            TObjEneDD::setup_instance(this, &this->position, &params, this->attack_history);
            return;
        case 1:
            this->setup_v2_instance(&this->position, &params, this->attack_history);
            break;
        }
    }
}

void TBoss1Dragon::deliver_breath_attack(Vec *position, AreaAttackHistory *attack_history) {
    DragonAttackParams params = dragon_fireball_attack_params;
    params.attack.power = boss1_dragon_behavior_params[0]->breath_attack_power;
    params.attack.kind = this->attack_kind;
    switch (TBoss1Dragon::isV2Mode()) {
    case 0:
        TObjEneDD::setup_instance(this, position, &params, attack_history);
        return;
    case 1:
        this->setup_v2_instance(position, &params, attack_history);
        return;
    }
}

void TBoss1Dragon::apply_fireball_impact_damage(Vec *position) {
    DragonAttackParams params = dragon_fireball_impact_damage_params;
    params.attack.power = boss1_dragon_behavior_params[0]->fireball_impact_power;
    params.attack.kind = this->attack_kind;
    switch (TBoss1Dragon::isV2Mode()) {
    case 0:
        TObjEneDD::setup(this, position, &params);
        return;
    case 1:
        this->setup_v2_instance(position, &params, 0);
        return;
    }
}

f32 TBoss1Dragon::get_crater_attack_power() {
    return 0.666f * boss1_dragon_behavior_params[0]->fireball_impact_power;
}

void TBoss1Dragon::emit_v2_enemy_effect(const Vec *position, const DragonAttackParams *params,
                                        AreaAttackHistory *history) {
    ((TAttackCollider *)this->attack_collider)->set_position_from(position);
    this->attack_collider->bodies->radius = params->radius;
    this->attack_collider->bodies->flags = COLLISION_BODY_ENABLED | COLLISION_BODY_LOW |
                                           COLLISION_BODY_NO_RESPONSE_PLAYER | COLLISION_BODY_NO_RESPONSE_ENEMY |
                                           COLLISION_BODY_NO_RESPONSE_OBJECT | COLLISION_BODY_NO_RESPONSE_ATTACK |
                                           COLLISION_BODY_ENEMY;
    this->attack_collider->call_vt16_with_default(const_cast<AreaAttackContact *>(&params->contact), history);
}

void TBoss1Dragon::emit_v2_effect_at_position(const DragonAttackParams *params) {
    this->emit_v2_enemy_effect(&this->position, params, NULL);
}

void TBoss1Dragon::setup_v2_instance(const Vec *position, DragonAttackParams *params, AreaAttackHistory *history) {
    ((TAttackCollider *)this->attack_collider)->set_position_from(position);
    this->attack_collider->bodies->radius = params->radius;
    this->attack_collider->bodies->flags = COLLISION_BODY_ENABLED | COLLISION_BODY_LOW |
                                           COLLISION_BODY_NO_RESPONSE_PLAYER | COLLISION_BODY_NO_RESPONSE_ENEMY |
                                           COLLISION_BODY_NO_RESPONSE_OBJECT | COLLISION_BODY_NO_RESPONSE_ATTACK |
                                           COLLISION_BODY_ENEMY;
    this->attack_collider->call_vt13_with_default(&params->contact, &params->attack, history);
}

void TBoss1Dragon::update_switch_attack() {
    spawn_particle_effect_with_flags(&this->position, this->effectResource->particle_ids[1],
                                     PARTICLE_FLAG_ANY_DISTANCE);
}

void TBoss1Dragon::update_flap_effect() {
    if (this->is_passing_frame(14.0f)) {
        this->update_switch_attack();
    }
}

u16 TBoss1Dragon::find_player_on_floor() {
    TObjPlayer *p;
    u16 idx;
    u16 i;
    p = get_player_by_client_id(designated_client_id);
    if (p != NULL) {
        if (p->get_floor() == get_current_floor()) {
            return designated_client_id;
        }
    }
    for (i = 0; i < 4; i++) {
        idx = (designated_client_id + i + 1) % 4;
        p = get_player_by_client_id(idx);
        if (p != NULL) {
            if (p->get_floor() == get_current_floor()) {
                break;
            }
        }
    }
    return idx;
}

void TBoss1Dragon::init_control_mode() {
    u16 id;

    if (boss1_dragon_player_control != 0) {
        this->player_controlled = 1;
    } else {
        this->player_controlled = 0;
        this->target_client_id = NO_ENTITY_ID;
        return;
    }
    this->controlTimer = 150;
    this->controller_input = &controller_input_state.controllers[0];
    if (is_online()) {
        if (boss1_dragon_control_client_id == NO_ENTITY_ID) {
            id = this->find_player_on_floor();
        } else {
            id = boss1_dragon_control_client_id;
        }
    } else {
        id = local_client_id;
    }
    {
        TObjPlayer *player = get_player_by_client_id(id);
        if (player != NULL) {
            player->start_freeze();
        }
    }
    this->target_client_id = id;
}

void TBoss1Dragon::hold_captured_player() {
    s32 current_floor;
    s32 player_floor;
    TObjPlayer *player;
    player = get_player_by_client_id(this->target_client_id);
    if (player != NULL) {
        current_floor = get_current_floor();
        player_floor = player->get_floor();
        if (player_floor == current_floor) {
            player->start_freeze();
            player->protection.set_frames(20);
            player->actorFlags = player->actorFlags & ~(ACTOR_STATUS_FREEZE | ACTOR_FLAG_TARGET_NEAR);
            VecCopy(&player->position, &this->position);
            player->position.y = player->position.y - 200.0f;
            player->rotation.y = this->rotation.y;
            return;
        }
    }
    TBoss1Dragon::clearControlOverride();
}

void TBoss1Dragon::release_held_player() {
    s32 pick_next_action;
    u16 client_id;
    TObjPlayer *player;
    player = get_player_by_client_id((s32)this->target_client_id);
    if (player != NULL) {
        player->end_camera_pan();
        player->actorFlags = player->actorFlags & ~ACTOR_FLAG_HIDDEN;
        player->protection.reset_lobby_model();
        player->position.y = 0.0f;
        client_id = this->target_client_id;
        if (((s32)client_id == (s32)local_client_id) && ((s16)this->mode == DRAGON_MODE_DEATH)) {
            send_6x2F_change_player_hp(NO_ENTITY_ID, client_id, 0);
        }
    }
    this->player_controlled = 0;
    if ((s16)this->mode != DRAGON_MODE_DEATH) {
        pick_next_action = 0;
        if (this->is_primary_sequence()) {
            this->sequenceCursor = 0;
            switch (this->mode) {
            case DRAGON_MODE_CONTROLLED_STAND:
            case DRAGON_MODE_CONTROLLED_WALK:
                pick_next_action = 1;
                this->sequenceCursor = 0;
                break;
            case DRAGON_MODE_BREATH_ATTACK:
                this->sequenceCursor = 2;
                break;
            case DRAGON_MODE_TAIL_ATTACK:
                this->sequenceCursor = 3;
                break;
            case DRAGON_MODE_LIFT:
                this->sequenceCursor = 4;
                break;
            case DRAGON_MODE_CONTROLLED_HOVER:
            case DRAGON_MODE_CONTROLLED_FLIGHT:
                pick_next_action = 1;
                this->sequenceCursor = 6;
                break;
            case DRAGON_MODE_AIR_FIRE:
                this->sequenceCursor = 6;
                break;
            case DRAGON_MODE_FALL:
                this->sequenceCursor = 7;
                break;
            case DRAGON_MODE_HEAD_DOWN_ATTACK:
                this->sequenceCursor = 0;
                break;
            }
        } else {
            this->sequenceCursor = 0;
            switch (this->mode) {
            case DRAGON_MODE_CONTROLLED_STAND:
            case DRAGON_MODE_CONTROLLED_WALK:
                pick_next_action = 1;
                this->sequenceCursor = 0;
                break;
            case DRAGON_MODE_BREATH_ATTACK:
            case DRAGON_MODE_TAIL_ATTACK:
                this->sequenceCursor = 0;
                break;
            case DRAGON_MODE_LIFT:
                this->sequenceCursor = 1;
                break;
            case DRAGON_MODE_CONTROLLED_HOVER:
            case DRAGON_MODE_CONTROLLED_FLIGHT:
                pick_next_action = 1;
                this->sequenceCursor = 10;
                break;
            case DRAGON_MODE_AIR_FIRE:
                this->sequenceCursor = 10;
                break;
            case DRAGON_MODE_FALL:
            case DRAGON_MODE_EMERGENCE:
                this->sequenceCursor = 11;
                break;
            case DRAGON_MODE_DIVE:
                this->sequenceCursor = 2;
                break;
            case DRAGON_MODE_CIRCLE_FLIGHT:
            case DRAGON_MODE_UNDERGROUND_RUN:
                pick_next_action = 1;
                this->sequenceCursor = 9;
                break;
            case DRAGON_MODE_HEAD_DOWN_ATTACK:
                this->sequenceCursor = 0;
                break;
            }
            this->sequenceCursor = (this->sequenceCursor + DRAGON_SECONDARY_SEQUENCE_START);
        }
        if (pick_next_action != 0) {
            next_sequence_action();
        }
    }
}

f32 TBoss1Dragon::clamp_step_in_radius(f32 dir_x, f32 dir_z, f32 step) {
    Vec v;
    v.x = __fmadds(dir_x, step, this->position.x);
    v.y = 0.0f;
    v.z = __fmadds(dir_z, step, this->position.z);
    if (vec3_dot(&v, &v) > 28900.0f) {
        step = 0.0f;
    }
    return step;
}

s32 TBoss1Dragon::check_attack_ready() {
    u8 ready;

    ready = 0;
    if (((s32)this->controlTimer >= 150) &&
        (this->filter_input_flags(this->controller_input->pressed_buttons, BUTTON_X) != 0)) {
        ready = 1;
    }
    return ready;
}

s32 TBoss1Dragon::check_can_attack() {
    u8 can_attack;

    can_attack = 0;
    if ((this->filter_input_flags(this->controller_input->pressed_buttons, BUTTON_X) != 0) &&
        this->is_secondary_sequence()) {
        can_attack = 1;
    }
    return can_attack;
}

void TBoss1Dragon::updateFacingPosition() {
    position.x = 330.0f * sin_table_lookup(facingAngle);
    position.z = 330.0f * cos_table_lookup(facingAngle);
}

s32 TBoss1Dragon::filter_input_flags(s32 input_flags, s32 mask) {
    TObjPlayer *player = get_player_by_client_id(local_client_id);
    if ((player == NULL) || player->is_controls_locked()) {
        input_flags &= 0xFFFCF9F9;
    }
    return input_flags & mask;
}

void TBoss1Dragon::dispatch_action(u32 state, s32 reason) {
    switch (state) {
    case DRAGON_MODE_IDLE:
        this->update_idle_state((u32)reason);
        return;
    case DRAGON_MODE_STAND:
        this->update_stand_state((u32)reason);
        return;
    case DRAGON_MODE_WALKING:
        this->update_walking_state(reason);
        return;
    case DRAGON_MODE_BREATH_ATTACK:
        this->update_breath_attack_state(reason);
        return;
    case DRAGON_MODE_TAIL_ATTACK:
        this->update_tail_attack_state(reason);
        return;
    case DRAGON_MODE_LIFT:
        this->update_lift_state(reason);
        return;
    case DRAGON_MODE_FLIGHT:
        this->update_flight_state(reason);
        return;
    case DRAGON_MODE_AIR_FIRE:
        this->update_air_fire_state((u32)reason);
        return;
    case DRAGON_MODE_FALL:
    case DRAGON_MODE_FALL_TO_HEAD_DOWN_ATTACK:
    case DRAGON_MODE_FALL_TO_STRETCH:
    case DRAGON_MODE_FALL_TO_DEATH:
        this->handleFallState(reason);
        return;
    case DRAGON_MODE_HEAD_DOWN_ATTACK:
        this->update_head_down_attack_state(reason);
        return;
    case DRAGON_MODE_STRETCH:
        this->update_stretch_state(reason);
        return;
    case DRAGON_MODE_ROAR:
        this->update_roar_state(reason);
        return;
    case DRAGON_MODE_DIVE:
        update_dive_state((u32)reason);
        return;
    case DRAGON_MODE_BURROW_FIRST_INWARD_RUN:
    case DRAGON_MODE_BURROW_REPEAT_INWARD_RUN:
        this->update_burrow_inward_run(reason, state);
        return;
    case DRAGON_MODE_BURROW_OUTWARD_RUN:
        this->update_burrow_outward_run(reason);
        return;
    case DRAGON_MODE_EMERGENCE:
        this->update_emergence_state((u32)reason);
        return;
    case DRAGON_MODE_DEATH:
        update_death_state((u32)reason);
        return;
    case DRAGON_MODE_FADE:
        this->update_fade_state(reason);
        return;
    case DRAGON_MODE_CONTROLLED_STAND:
        this->update_controlled_stand_state((u32)reason);
        return;
    case DRAGON_MODE_CONTROLLED_WALK:
        this->update_controlled_walk_state((u32)reason);
        return;
    case DRAGON_MODE_CONTROLLED_HOVER:
        this->update_controlled_hover_state((u32)reason);
        return;
    case DRAGON_MODE_CONTROLLED_FLIGHT:
        this->update_controlled_flight_state((u32)reason);
        return;
    case DRAGON_MODE_CONTROLLED_BURROW:
        this->handle_state(reason);
        return;
    case DRAGON_MODE_CONTROLLED_BURROW_RUN:
        this->handle_walk_state((u32)reason);
        return;
    case DRAGON_MODE_APPEARANCE:
        this->update_appearance_state(reason);
        return;
    case DRAGON_MODE_WAIT_FOR_PLAYERS:
        this->wait_for_players(reason);
        return;
    case DRAGON_MODE_WANDER:
        this->update_wander_state(reason);
        return;
    case DRAGON_MODE_SPINNING_PROJECTILE_ATTACK:
        this->update_spinning_projectile_attack((u32)reason);
        return;
    case DRAGON_MODE_SPIRAL:
        this->handle_spiral_state((u32)reason);
        return;
    case DRAGON_MODE_CIRCLE_FLIGHT:
        this->state_circle_flight(reason);
        return;
    case DRAGON_MODE_UNDERGROUND_RUN:
        this->handle_fall_state(reason);
    default:
        return;
    }
}

void TBoss1Dragon::update_idle_state(u32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->init_control_mode();
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
    case ENEMY_STATE_PLAYER_DECIDE:
        this->request_state_change(DRAGON_MODE_CONTROLLED_STAND);
        return;
    case ENEMY_STATE_AI_DECIDE:
        if ((s32)this->player_controlled != 0) {
            this->request_state_change(DRAGON_MODE_CONTROLLED_STAND);
            return;
        }
        this->next_sequence_action();
    default:
        return;
    }
}

void TBoss1Dragon::update_stand_state(u32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = DRAGON_MOTION_STAND;
        this->stateStep = 0;
        this->height = (f32)this->position.y;
        this->heightOffset = (f32)this->defaultHeightOffset;
        this->play_se_at_pos(0x4003AD00);
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
    case ENEMY_STATE_PLAYER_DECIDE:
        if (this->filter_input_flags(this->controller_input->pressed_buttons, BUTTON_A) != 0) {
            this->request_state_change(DRAGON_MODE_BREATH_ATTACK);
            return;
        }
        if (this->filter_input_flags(this->controller_input->pressed_buttons, BUTTON_X) != 0) {
            this->request_state_change(DRAGON_MODE_LIFT);
            return;
        }
        if (this->controller_input->stick_magnitude > 0.1f) {
            this->request_state_change(DRAGON_MODE_CONTROLLED_WALK);
            return;
        }
        break;
    case ENEMY_STATE_UPDATE:
        this->stateStep = this->stateStep + 1;
        this->advance_animation();
        break;
    }
}

void TBoss1Dragon::update_walking_state(u32 reason) {
    s32 ticks;
    f32 scale;
    s32 iscale;
    s32 next;
    f32 v;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = DRAGON_MOTION_WALK;
        this->clear_intangible();
        this->clearState();
        this->beginHeightTransition();
        this->flags &= ~0xE80;
        this->stateStep = 0;
        switch (TBoss1Dragon::isV2Mode()) {
        case 0:
            this->fallVelocity = 5.0f + TObjBoss2Tunnel::calc_scaled_value(256, 0.8f);
            break;
        case 1: {
            f32 s1 = boss1_dragon_behavior_params[0]->walk_speed_scale;
            this->fallVelocity = 5.0f + TObjBoss2Tunnel::calc_scaled_value((s32)(320.0f * s1), s1);
        } break;
        }
        break;
    case ENEMY_STATE_DEBUG_DECIDE:
    case ENEMY_STATE_PLAYER_DECIDE:
        this->request_state_change(DRAGON_MODE_CONTROLLED_STAND);
        break;
    case ENEMY_STATE_AI_DECIDE:
        ticks = this->stateStep;
        next = 0;
        if (ticks >= 150 && this->current_target != 0) {
            if (this->destination_distance < this->fallVelocity) {
                next = 1;
            } else if (this->is_destination_ahead()) {
                next = 1;
            } else if (TBoss1Dragon::isV2Mode() >= 1 && this->stateStep >= 600) {
                next = 1;
            }
        } else if (ticks >= 300) {
            next = 1;
        }
        if (next != 0) {
            next_sequence_action();
        }
        break;
    case ENEMY_STATE_OWNER_UPDATE:
        this->update_linked_epsilon_position();
        (this->stateStep)++;
        if (this->stateStep % 20 == 19) {
            if (enemy_validate_retained_target() != 0) {
                this->enemy_copy_target_destination();
            } else {
                this->set_target_destination(&boss1_dragon_arena_center);
            }
            this->saveTargetDestination();
            this->send_state_sync();
        }
        break;
    case ENEMY_STATE_RECEIVE_REQUEST:
        this->restoreTargetPosition();
        break;
    case ENEMY_STATE_SEND_REQUEST:
        this->acquire_counter = this->acquire_period;
        if (this->update_linked_epsilon_position() != 0) {
            this->enemy_copy_target_destination();
        } else {
            this->set_target_destination(&boss1_dragon_arena_center);
        }
        this->saveTargetDestination();
        break;
    case ENEMY_STATE_UPDATE:
        switch (TBoss1Dragon::isV2Mode()) {
        case 0:
            scale = 0.8f;
            break;
        case 1:
            scale = boss1_dragon_behavior_params[0]->walk_speed_scale;
            break;
        }
        iscale = (s32)(320.0f * scale);
        if (this->motion_flags & MOTION_BLENDING) {
            this->play_speed = 0.125f * scale;
        } else {
            this->play_speed = 0.6f * scale;
        }
        this->advance_animation();
        this->play_sound_if_in_band();
        this->update_velocity();
        this->calc_target_vector();
        if (this->is_passing_frame(3.0f)) {
            this->apply_foot_attack_pair_0();
        } else if (this->is_passing_frame(24.0f)) {
            this->apply_foot_attack_pair_1();
        }
        v = this->frame;
        if (v < 4.0f) {
            this->move_to_shot_position(sin_table_lookup(this->rotation.y), cos_table_lookup(this->rotation.y), scale);
        } else if (!(v < 9.0f)) {
            if (v < 19.0f) {
                enemy_turn_and_move_shot_step(iscale, scale);
            } else if (v < 24.0f) {
                this->move_to_shot_position(sin_table_lookup(this->rotation.y), cos_table_lookup(this->rotation.y),
                                            scale);
            } else if (!(v < 30.0f)) {
                enemy_turn_and_move_shot_step(iscale, scale);
            }
        }
        break;
    }
}

#pragma push
#pragma opt_common_subs off

void TBoss1Dragon::update_breath_attack_state(u32 reason) {
    Angle3 rotation;

    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = DRAGON_MOTION_FRIN;
        this->clear_intangible();
        this->clearState();
        this->beginHeightTransition();
        this->flags = (s32)(this->flags & ~0xE80);
        this->stateStep = DRAGON_BREATH_ATTACK_STEP_CHARGE;
        this->impactAge = 2;
        this->action_frames = 0;
        this->breath_particles[0] = 0;
        this->breath_particles[1] = 0;
        this->breath_particles[2] = 0;
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
    case ENEMY_STATE_PLAYER_DECIDE:
        if ((s32)this->stateStep == DRAGON_BREATH_ATTACK_STEP_DONE) {
            this->request_state_change(DRAGON_MODE_CONTROLLED_STAND);
        }
        return;
    case ENEMY_STATE_AI_DECIDE:
        if ((s32)this->stateStep == DRAGON_BREATH_ATTACK_STEP_DONE) {
            next_sequence_action();
            return;
        }
        break;
    case ENEMY_STATE_RECEIVE_REQUEST:
        this->restoreTargetPosition();
        return;
    case ENEMY_STATE_SEND_REQUEST:
        if (enemy_validate_retained_target() != 0) {
            this->enemy_copy_target_destination();
        } else {
            this->destination.x = (f32)__fmadds(115.0f, sin_table_lookup(this->rotation.y), this->breath_origin.x);
            this->destination.y = (f32)this->position.y;
            this->destination.z = (f32)__fmadds(115.0f, cos_table_lookup(this->rotation.y), this->breath_origin.z);
        }
        this->saveTargetDestination();
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        switch (this->stateStep) {
        case DRAGON_BREATH_ATTACK_STEP_CHARGE:
            this->update_velocity();
            this->calc_target_vector();
            this->rotation.y = approach_angle_limited(
                this->rotation.y,
                ((s32)(boss1_dragon_angle_units_per_radian *
                       atan2_float(this->destination_direction.x, this->destination_direction.z))),
                0xA0);
            this->rotation.y = (s32)(s16)this->rotation.y;
            if (this->test_motion_held()) {
                this->requested_action = DRAGON_MOTION_FRLOOP;
                this->stateStep = DRAGON_BREATH_ATTACK_STEP_FIRE;
                return;
            }
            break;
        case DRAGON_BREATH_ATTACK_STEP_FIRE:
            this->action_frames = (this->action_frames + 1);
            if (this->action_frames >= 120) {
                this->requested_action = DRAGON_MOTION_FROUT;
                if (this->breath_particles[0] != 0) {
                    this->breath_particles[0]->queue_destruction();
                    this->breath_particles[0] = 0;
                }
                if (this->breath_particles[1] != 0) {
                    this->breath_particles[1]->queue_destruction();
                    this->breath_particles[1] = 0;
                }
                if (this->breath_particles[2] != 0) {
                    this->breath_particles[2]->queue_destruction();
                    this->breath_particles[2] = 0;
                }
                this->stateStep = DRAGON_BREATH_ATTACK_STEP_RECOVER;
                this->impactAge = 0;
                return;
            }
            if (!(this->motion_flags & MOTION_BLENDING)) {
                this->spawn_trap(0x4003AD0D);
                direction_to_rotation_xz((u8 *)&this->breath_direction, &rotation.x, &rotation.z);
                this->impactAge = (this->impactAge + 1);
                if ((s32)this->impactAge >= 2) {
                    new TBoss1DragonEffBreath(&this->sub_tasks, &this->breath_origin, &this->breath_direction);
                    this->impactAge = 0;
                }
                if (this->breath_particles[0] == 0) {
                    this->breath_particles[0] = (TParticleCtrl *)spawn_particle_effect_with_rotation(
                        &this->breath_origin, &rotation, this->effectResource->particle_ids[4], 0x40);
                    if (this->breath_particles[0] != 0) {
                        this->breath_particles[0]->enable();
                    }
                } else {
                    this->breath_particles[0]->set_position(&this->breath_effect_position);
                    this->breath_particles[0]->set_direction(&rotation);
                }
                if (this->breath_particles[2] == 0) {
                    this->breath_particles[2] = (TParticleCtrl *)spawn_particle_effect_with_rotation(
                        &this->breath_origin, &rotation, this->effectResource->particle_ids[5], 0x40);
                    if (this->breath_particles[2] != 0) {
                        this->breath_particles[2]->enable();
                        return;
                    }
                } else {
                    this->breath_particles[2]->set_position(&this->breath_effect_position);
                    this->breath_particles[2]->set_direction(&rotation);
                    return;
                }
            }
            break;
        case DRAGON_BREATH_ATTACK_STEP_RECOVER:
            this->impactAge = (this->impactAge + 1);
            if ((s32)this->impactAge < 30) {
                this->spawn_trap(0x4003AD0D);
            }
            if (this->test_motion_held()) {
                this->stateStep = DRAGON_BREATH_ATTACK_STEP_DONE;
                return;
            }
            break;
        }
        break;
    case ENEMY_STATE_LEAVE:
        if (this->breath_particles[0] != 0) {
            this->breath_particles[0]->queue_destruction();
            this->breath_particles[0] = 0;
        }
        if (this->breath_particles[1] != 0) {
            this->breath_particles[1]->queue_destruction();
            this->breath_particles[1] = 0;
        }
        if (this->breath_particles[2] != 0) {
            this->breath_particles[2]->queue_destruction();
            this->breath_particles[2] = 0;
        }
        break;
    default:
        return;
    }
}

#pragma pop

void TBoss1Dragon::update_tail_attack_state(u32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = DRAGON_MOTION_TATK;
        this->clear_intangible();
        this->clearState();
        this->beginHeightTransition();
        this->flags &= ~0xC80;
        this->flags |= 0x200;
        this->stateStep = 0;
        this->tail->enable();
        break;
    case ENEMY_STATE_DEBUG_DECIDE:
    case ENEMY_STATE_PLAYER_DECIDE:
        if (this->test_motion_held()) {
            this->request_state_change(DRAGON_MODE_CONTROLLED_STAND);
        }
        break;
    case ENEMY_STATE_AI_DECIDE:
        if (this->test_motion_held()) {
            next_sequence_action();
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        this->stateStep++;
        if (this->is_passing_frame(0.0f) || this->is_passing_frame(12.0f)) {
            this->play_se_at_pos(0x4003AD09);
        }
        if (this->stateStep > 1) {
            if (this->is_passing_frame(10.0f)) {
                this->tail->disable();
            } else if (this->is_passing_frame(23.0f)) {
                this->tail->enable();
            }
            this->tail->run_task();
        }
        break;
    }
}

void TBoss1Dragon::update_lift_state(u32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = DRAGON_MOTION_LIFT;
        advance_animation();
        this->clear_intangible();
        this->clearState();
        this->beginHeightTransition();
        this->flags = this->flags & ~0xE80;
        this->stateStep = 0;
        this->fallVelocity = 0.0f;
        this->impactAge = DRAGON_LIFT_STEP_MOTION;
        this->height = this->position.y;
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
    case ENEMY_STATE_PLAYER_DECIDE:
        this->controlTimer = 0;
        if (this->fallVelocity < 0.0f) {
            this->request_state_change(DRAGON_MODE_CONTROLLED_HOVER);
        }
        return;
    case ENEMY_STATE_AI_DECIDE:
        if (this->fallVelocity < 0.0f) {
            next_sequence_action();
            return;
        }
        break;
    case ENEMY_STATE_RECEIVE_REQUEST:
        this->restorePosition();
        return;
    case ENEMY_STATE_SEND_REQUEST:
        this->saveCurrentDestination();
        return;
    case ENEMY_STATE_UPDATE:
        this->stateStep = this->stateStep + 1;
        switch (this->impactAge) {
        case DRAGON_LIFT_STEP_MOTION:
            if ((this->frame + this->play_speed) >= 40.0f) {
                f32 t;
                this->rootHeight = this->sample_root_height();
                t = -2.0f * boss1_dragon_lift_accel;
                this->fallVelocity = newton_sqrtf(t * (180.0f - this->rootHeight));
                this->impactAge = DRAGON_LIFT_STEP_RISE;
                this->flags = this->flags | 0xC00;
                this->setActive();
            }
            break;
        }
        this->advance_animation();
        if (this->is_passing_frame(14.0f)) {
            this->play_se_at_pos(0x4003A804);
        }
        if (this->is_passing_frame(42.0f)) {
            this->play_se_at_pos(0x4003A803);
        }
        if (this->is_passing_frame(46.0f)) {
            spawn_particle_effect_with_flags((const Vec *)&this->position.x, this->effectResource->particle_ids[1],
                                             PARTICLE_FLAG_ANY_DISTANCE);
        }
        switch (this->impactAge) {
        case DRAGON_LIFT_STEP_RISE:
            this->heightOffset = this->defaultHeightOffset + (this->rootHeight - this->sample_root_height());
            this->height = this->position.y + this->rootHeight;
            this->rootHeight = this->rootHeight + this->fallVelocity;
            this->fallVelocity = this->fallVelocity + boss1_dragon_lift_accel;
            break;
        case DRAGON_LIFT_STEP_MOTION:
            break;
        }
        break;
    default:
        return;
    }
}

void TBoss1Dragon::update_flight_state(u32 reason) {
    Vec *base;
    s32 var;
    s32 old;
    f32 t;

    base = &this->action_point;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = DRAGON_MOTION_FLY;
        this->clear_intangible();
        this->setActive();
        this->set_flight_height();
        old = this->flags;
        this->flags = old & ~0xE80;
        this->update_velocity();
        switch (TBoss1Dragon::isV2Mode()) {
        case 0:
            this->curve0.init(0.1f, -0.1f, this->destination_distance, 2.0f);
            break;
        case 1:
            this->curve0.init(0.1f, -0.1f, this->destination_distance, boss1_dragon_behavior_params[0]->flight_speed);
            break;
        }
        VecCopy(base, &this->position);
        var = angle_diff_s16(this->rotation.y,
                             (s32)(boss1_dragon_angle_units_per_radian *
                                   atan2_float(this->destination_direction.x, this->destination_direction.z)));
        if (var >= 0) {
            this->airTurnDirection = 1;
        } else {
            var = -var;
            this->airTurnDirection = -1;
        }
        switch (TBoss1Dragon::isV2Mode()) {
        case 0:
            this->curve1.init(16.0f, -16.0f, (f32)var, 512.0f);
            break;
        case 1:
            this->curve1.init(16.0f, -16.0f, (f32)var,
                              (f32)(s32)(256.0f * boss1_dragon_behavior_params[0]->flight_speed));
            break;
        }
        this->action_angle = this->rotation.y;
        this->stateStep = DRAGON_FLIGHT_STEP_TURN;
        this->fallVelocity = 0.0f;
        break;
    case ENEMY_STATE_DEBUG_DECIDE:
        this->request_state_change(DRAGON_MODE_CONTROLLED_HOVER);
        break;
    case ENEMY_STATE_PLAYER_DECIDE:
        if (this->stateStep == DRAGON_FLIGHT_STEP_DONE) {
            this->request_state_change(DRAGON_MODE_DIVE);
        }
        break;
    case ENEMY_STATE_AI_DECIDE:
        if (this->stateStep == DRAGON_FLIGHT_STEP_DONE) {
            next_sequence_action();
        }
        break;
    case ENEMY_STATE_RECEIVE_REQUEST:
        this->restoreTargetPosition();
        break;
    case ENEMY_STATE_SEND_REQUEST:
        this->prepare_flight_destination(&this->destination);
        this->saveTargetDestination();
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        play_nearby_se();
        this->update_flap_effect();
        switch (this->stateStep) {
        case DRAGON_FLIGHT_STEP_TURN:
            this->fallVelocity += 1.0f;
            t = this->curve1.sample(this->fallVelocity);
            this->rotation.y = (s32)__fmadds((f32)this->airTurnDirection, t, (f32)this->action_angle);
            if (this->curve1.check_param_threshold(this->fallVelocity)) {
                this->fallVelocity = 0.0f;
                this->stateStep = DRAGON_FLIGHT_STEP_MOVE;
            }
            break;
        case DRAGON_FLIGHT_STEP_MOVE:
            this->fallVelocity += 1.0f;
            t = this->curve0.sample(this->fallVelocity);
            this->position.x = __fmadds(this->destination_direction.x, t, base->x);
            this->position.z = __fmadds(this->destination_direction.z, t, base->z);
            if (this->curve0.check_param_threshold(this->fallVelocity)) {
                this->stateStep = DRAGON_FLIGHT_STEP_DONE;
            }
            break;
        }
        break;
    case ENEMY_STATE_LEAVE:
        VecCopy(&this->last_flight_direction, &this->destination_direction);
        break;
    }
}

void TBoss1Dragon::update_air_fire_state(u32 reason) {
    Vec *tgt;
    f32 dist;
    Vec dest;
    Vec d;
    Vec out;

    tgt = (Vec *)&this->action_point;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = DRAGON_MOTION_FLY;
        this->clear_intangible();
        this->setActive();
        this->set_flight_height();
        this->flags &= ~0xE80;
        this->stateStep = DRAGON_AIR_FIRE_STEP_AIM;
        this->impactAge = 0;
        this->action_frames = 0;
        this->breath_particles[0] = 0;
        break;
    case ENEMY_STATE_DEBUG_DECIDE:
    case ENEMY_STATE_PLAYER_DECIDE:
        if (this->stateStep == DRAGON_AIR_FIRE_STEP_RECOVER) {
            this->request_state_change(DRAGON_MODE_CONTROLLED_HOVER);
        }
        break;
    case ENEMY_STATE_AI_DECIDE:
        if (this->stateStep == DRAGON_AIR_FIRE_STEP_DONE) {
            next_sequence_action();
        }
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        switch (this->stateStep) {
        case DRAGON_AIR_FIRE_STEP_AIM:
            if (this->select_air_fire_target(tgt) != 0) {
                this->action_angle = (s32)(boss1_dragon_angle_units_per_radian *
                                           atan2_float(tgt->x - this->position.x, tgt->z - this->position.z));
            } else {
                this->action_angle = this->get_random_scaled();
                tgt->x = 125.0f * sin_table_lookup(this->action_angle);
                tgt->y = 0.0f;
                tgt->z = 125.0f * cos_table_lookup(this->action_angle);
            }
            this->action_angle = (s16)this->action_angle;
            this->stateStep = DRAGON_AIR_FIRE_STEP_TURN;
            if (this->player_controlled != 0) {
                this->action_angle = (s16)this->rotation.y;
                VecCopy(tgt, &this->position);
                tgt->x = __fmadds(125.0f, sin_table_lookup(this->action_angle), tgt->x);
                tgt->y = 0.0f;
                tgt->z = __fmadds(125.0f, cos_table_lookup(this->action_angle), tgt->z);
                this->stateStep = DRAGON_AIR_FIRE_STEP_FIRE;
                this->airTurnVelocity = 0;
                this->rotation.y = this->action_angle;
                this->requested_action = DRAGON_MOTION_FLYSHOT;
                this->flags |= 0xC00;
            }
            this->set_air_turn_direction(this->rotation.y, this->action_angle);
            this->init_air_turn(this->action_angle);
        case DRAGON_AIR_FIRE_STEP_TURN:
            this->play_nearby_se();
            this->update_flap_effect();
            if (this->advance_air_turn() != 0) {
                this->airTurnVelocity = 0;
                this->rotation.y = this->action_angle;
                this->stateStep = DRAGON_AIR_FIRE_STEP_FIRE;
                this->requested_action = DRAGON_MOTION_FLYSHOT;
                this->flags |= 0xC00;
            }
            break;
        case DRAGON_AIR_FIRE_STEP_FIRE:
            if (this->is_passing_frame(2.0f)) {
                this->play_se_at_pos(0x4003A804);
            }
            if (this->is_passing_frame(45.0f)) {
                this->play_se_at_pos(0x4003AD0A);
            }
            if (this->is_passing_frame(14.0f) || this->is_passing_frame(53.0f)) {
                this->update_switch_attack();
            }
            if (this->breath_particles[0] == NULL) {
                if (this->frame >= 20.0f) {
                    this->breath_particles[0] = spawn_continuous_particle_effect_with_flags(
                        &this->breath_origin, this->effectResource->particle_ids[6], PARTICLE_FLAG_ANY_DISTANCE);
                }
            } else if (this->frame <= 40.0f) {
                this->breath_particles[0]->set_position(&this->breath_origin);
            } else {
                this->breath_particles[0]->queue_destruction();
                this->breath_particles[0] = 0;
            }
            if (this->is_passing_frame(47.0f)) {
                VecCopy(&d, tgt);
                subtract_vector(&d, &this->position);
                dist = normalize_vector_xz(&d);
                d.y = 0.0f;
                VecCopy(&dest, tgt);
                dest.y = boss1_dragon_arena_center.y;
                new TBoss1DragonEffBullet(&this->sub_tasks, &this->breath_origin, &dest);
                rotate_vec_xz(&d, &out, 0x1000);
                VecCopy(&dest, &this->position);
                dest.x = __fmadds(out.x, dist, dest.x);
                dest.y = boss1_dragon_arena_center.y;
                dest.z = __fmadds(out.z, dist, dest.z);
                new TBoss1DragonEffBullet(&this->sub_tasks, &this->breath_origin, &dest);
                rotate_vec_xz(&d, &out, -0x1000);
                VecCopy(&dest, &this->position);
                dest.x = __fmadds(out.x, dist, dest.x);
                dest.y = boss1_dragon_arena_center.y;
                dest.z = __fmadds(out.z, dist, dest.z);
                new TBoss1DragonEffBullet(&this->sub_tasks, &this->breath_origin, &dest);
                spawn_particle_effect_with_flags(&this->breath_origin, this->effectResource->particle_ids[7],
                                                 PARTICLE_FLAG_ANY_DISTANCE);
                this->stateStep = DRAGON_AIR_FIRE_STEP_RECOVER;
                this->action_frames = 0;
                this->flags &= ~0xC00;
            }
            break;
        case DRAGON_AIR_FIRE_STEP_RECOVER:
            (this->action_frames)++;
            if (this->action_frames > 10) {
                (this->impactAge)++;
                if (this->impactAge >= 2) {
                    this->stateStep = DRAGON_AIR_FIRE_STEP_DONE;
                } else {
                    this->stateStep = DRAGON_AIR_FIRE_STEP_AIM;
                }
            }
            break;
        }
        break;
    case ENEMY_STATE_LEAVE:
        if (this->breath_particles[0] != NULL) {
            this->breath_particles[0]->queue_destruction();
            this->breath_particles[0] = 0;
        }
        break;
    }
}

#pragma push
#pragma opt_common_subs off

void TBoss1Dragon::update_spinning_projectile_attack(u32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = DRAGON_MOTION_TUKOMI;
        this->clear_intangible();
        this->setActive();
        this->set_flight_height();
        this->flags |= 0xC00;
        this->flags &= ~0x280;
        this->stateStep = DRAGON_SPINNING_PROJECTILE_ATTACK_STEP_WIND_UP;
        this->impactAge = 0;
        this->action_frames = 0;
        this->action_angle = 0;
        this->fallVelocity = 13.0f;
        break;
    case ENEMY_STATE_DEBUG_DECIDE:
    case ENEMY_STATE_PLAYER_DECIDE:
        this->request_state_change(DRAGON_MODE_CONTROLLED_HOVER);
        break;
    case ENEMY_STATE_AI_DECIDE:
        if (this->stateStep == DRAGON_SPINNING_PROJECTILE_ATTACK_STEP_DONE) {
            next_sequence_action();
        }
        break;
    case ENEMY_STATE_RECEIVE_REQUEST: {
        u32 seed = (u32)(s32)(100.0f * this->savedX);
        s32 low = (s32)(100.0f * this->savedZ);
        seed *= 0x10000UL;
        seed |= (u32)low & 0xFFFFUL;
        this->randomState.set_seed(seed);
        break;
    }
    case ENEMY_STATE_SEND_REQUEST:
        this->saveCurrentDestination();
        break;
    case ENEMY_STATE_UPDATE:
        switch (this->stateStep) {
        case DRAGON_SPINNING_PROJECTILE_ATTACK_STEP_WIND_UP:
            this->advance_animation();
            if (this->frame >= 18.0f) {
                this->stateStep = DRAGON_SPINNING_PROJECTILE_ATTACK_STEP_PITCH;
                this->play_se_at_pos(0x4003B210);
            }
            break;
        case DRAGON_SPINNING_PROJECTILE_ATTACK_STEP_PITCH:
            this->advance_animation();
            if (this->frame > 22.0f) {
                this->rotation.x = (s32)(-16384.0f * ((this->frame - 22.0f) / (this->frame_count - 22.0f)));
            }
            if (this->test_motion_held()) {
                this->requested_action = DRAGON_MOTION_TOBIDASI;
                this->stateStep = DRAGON_SPINNING_PROJECTILE_ATTACK_STEP_LEAP;
            }
            break;
        case DRAGON_SPINNING_PROJECTILE_ATTACK_STEP_LEAP:
            this->advance_animation();
            this->rotation.x = 0;
            if (this->frame > 22.0f) {
                this->action_angle = 0x1000;
                this->stateStep = DRAGON_SPINNING_PROJECTILE_ATTACK_STEP_FIRE;
                this->camera_eye_raised = 1;
            }
            break;
        case DRAGON_SPINNING_PROJECTILE_ATTACK_STEP_FIRE: {
            Vec position;
            s32 found;
            this->action_angle += 0x40;
            if (this->action_angle > ANGLE_DEGREES(45)) {
                this->action_angle = ANGLE_DEGREES(45);
            }
            this->impactAge++;
            if (this->impactAge >= 4) {
                this->impactAge = 0;
                this->action_frames += 1;
                if (this->action_frames >= 40) {
                    this->stateStep = DRAGON_SPINNING_PROJECTILE_ATTACK_STEP_SPIN_DOWN;
                    this->camera_eye_raised = 0;
                }
                found = 0;
                if ((this->action_frames & 1) == 0) {
                    TObjPlayer *player = get_player_by_client_id((u16)((this->action_frames >> 1) % 4));
                    if (((TObjBase *)player)->is_alive()) {
                        VecCopy(&position, &player->position);
                        position.x = __fmadds(100.0f, this->randomState.next_ratio() - 0.5f, position.x);
                        position.z = __fmadds(100.0f, this->randomState.next_ratio() - 0.5f, position.z);
                        found = 1;
                    }
                }
                if (found == 0) {
                    position.x = 700.0f * (this->randomState.next_ratio() - 0.5f);
                    position.y = 0.0f;
                    position.z = 700.0f * (this->randomState.next_ratio() - 0.5f);
                }
                new TBoss1DragonEffBullet(&this->sub_tasks, &this->breath_origin, &position);
            }
            this->rotation.x -= this->action_angle;
            break;
        }
        case DRAGON_SPINNING_PROJECTILE_ATTACK_STEP_SPIN_DOWN: {
            s32 angle;
            this->action_angle -= 0x50;
            if (this->action_angle < 0x1300) {
                this->action_angle = 0x1300;
                this->rotation.x -= this->action_angle;
                angle = (u16)this->rotation.x;
                if (angle <= 0x1300 || angle >= ANGLE_DEGREES(360) - 0x1300) {
                    this->rotation.x = 0;
                    this->action_spin =
                        (s32)(boss1_dragon_angle_units_per_radian * atan2_float(-this->position.x, -this->position.z));
                    this->stateStep = DRAGON_SPINNING_PROJECTILE_ATTACK_STEP_TURN;
                }
            } else {
                this->rotation.x -= this->action_angle;
            }
            break;
        }
        case DRAGON_SPINNING_PROJECTILE_ATTACK_STEP_TURN: {
            f32 delta;
            this->advance_animation();
            delta = (f32)angle_diff_s16(this->rotation.y, this->action_spin);
            delta *= 0.3f;
            if ((delta < 512.0f && delta >= -512.0f) || this->test_motion_held()) {
                this->rotation.y = this->action_spin;
                this->stateStep = DRAGON_SPINNING_PROJECTILE_ATTACK_STEP_DONE;
            } else {
                this->rotation.y += (s32)delta;
            }
            break;
        }
        case DRAGON_SPINNING_PROJECTILE_ATTACK_STEP_DONE:
            this->advance_animation();
            break;
        }
        if (this->stateStep == DRAGON_SPINNING_PROJECTILE_ATTACK_STEP_PITCH ||
            this->stateStep == DRAGON_SPINNING_PROJECTILE_ATTACK_STEP_LEAP) {
            this->fallVelocity += boss1_dragon_fall_accel;
            if (this->fallVelocity < 0.0f) {
                this->fallVelocity = 0.0f;
            }
            this->heightOffset += this->fallVelocity;
            if (this->heightOffset - this->defaultHeightOffset <= 180.0f) {
                this->heightOffset = 180.0f + this->defaultHeightOffset;
            }
        }
        if (this->stateStep == DRAGON_SPINNING_PROJECTILE_ATTACK_STEP_FIRE ||
            this->stateStep == DRAGON_SPINNING_PROJECTILE_ATTACK_STEP_SPIN_DOWN ||
            this->stateStep == DRAGON_SPINNING_PROJECTILE_ATTACK_STEP_TURN) {
            this->heightOffset -= 1.0f;
            if (this->heightOffset - this->defaultHeightOffset < 180.0f) {
                this->heightOffset = 180.0f + this->defaultHeightOffset;
            }
        }
        this->height = this->position.y + this->heightOffset;
        break;
    case ENEMY_STATE_LEAVE:
        this->rotation.x = 0;
        this->enable_motion_blend();
        this->camera_eye_raised = 0;
        break;
    }
}

#pragma pop

void TBoss1Dragon::handleFallState(u32 reason) {
    f32 root_height;
    f32 fall_height;
    f32 ground_y;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = DRAGON_MOTION_LAND;
        this->clear_intangible();
        this->clearState();
        this->set_flight_height();
        this->flags = (s32)(this->flags | 0xE80);
        this->stateStep = DRAGON_FALL_STEP_DESCEND;
        this->fallVelocity = 0.0f;
        this->impactAge = 0;
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
    case ENEMY_STATE_PLAYER_DECIDE:
        this->controlTimer = 0;
        if (test_motion_held()) {
            this->request_state_change(DRAGON_MODE_CONTROLLED_STAND);
        }
        return;
    case ENEMY_STATE_AI_DECIDE:
        if (test_motion_held()) {
            switch (this->mode) {
            default:
            case DRAGON_MODE_FALL:
                next_sequence_action();
                return;
            case DRAGON_MODE_FALL_TO_HEAD_DOWN_ATTACK:
                this->request_state_change(DRAGON_MODE_HEAD_DOWN_ATTACK);
                return;
            case DRAGON_MODE_FALL_TO_STRETCH:
                this->request_state_change(DRAGON_MODE_STRETCH);
                return;
            case DRAGON_MODE_FALL_TO_DEATH:
                this->request_state_change(DRAGON_MODE_DEATH);
                return;
            }
        }
        break;
    case ENEMY_STATE_RECEIVE_REQUEST:
        this->restorePosition();
        return;
    case ENEMY_STATE_SEND_REQUEST:
        this->saveCurrentDestination();
        return;
    case ENEMY_STATE_UPDATE:
        switch (this->stateStep) {
        case DRAGON_FALL_STEP_DROP:
            break;
        case DRAGON_FALL_STEP_DESCEND:
            advance_animation();
            this->rootHeight = sample_root_height();
            if (this->frame >= 44.0f) {
                this->stateStep = DRAGON_FALL_STEP_DROP;
            }
            if (is_passing_frame(2.0f)) {
                this->play_se_at_pos(0x4003A804);
            }
            if (is_passing_frame(11.0f)) {
                update_switch_attack();
            }
            break;
        case DRAGON_FALL_STEP_LAND:
            advance_animation();
            break;
        }
        switch (this->stateStep) {
        case DRAGON_FALL_STEP_DESCEND:
            if (this->frame > 18.0f) {
                this->fallVelocity = (f32)(this->fallVelocity + TBoss1Dragon::gravity_accel);
                this->height = (f32)(this->height + this->fallVelocity);
            }
            this->heightOffset =
                (f32)(this->defaultHeightOffset + ((this->height - this->rootHeight) - this->position.y));
            return;
        case DRAGON_FALL_STEP_DROP:
            this->fallVelocity = (f32)(this->fallVelocity + TBoss1Dragon::gravity_accel);
            this->height = (f32)(this->height + this->fallVelocity);
            ground_y = this->position.y;
            root_height = this->rootHeight;
            fall_height = this->height;
            if (fall_height < (ground_y + root_height)) {
                this->stateStep = DRAGON_FALL_STEP_LAND;
                this->height = (f32)this->position.y;
                this->heightOffset = (f32)this->defaultHeightOffset;
                this->play_se_at_pos(0x4003AD0E);
                return;
            }
            this->heightOffset = (f32)(this->defaultHeightOffset + ((fall_height - root_height) - ground_y));
            return;
        case DRAGON_FALL_STEP_LAND:
            this->impactAge = (this->impactAge + 1);
            if ((s32)this->impactAge == 4) {
                spawn_particle_effect_with_flags(&this->position, this->effectResource->particle_ids[2],
                                                 PARTICLE_FLAG_ANY_DISTANCE);
                TCameraCtrl::set_shake_preset(CAMERA_SHAKE_HEAVY);
                this->apply_landing_attack();
                return;
            }
            break;
        }
        break;
    case ENEMY_STATE_LEAVE:
        this->beginHeightTransition();
        break;
    default:
        return;
    }
}

void TBoss1Dragon::update_head_down_attack_state(u32 reason) {
    f32 step;
    f32 dir_x;
    f32 dir_z;
    f32 frame;

    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = DRAGON_MOTION_NKDOWN;
        this->clear_intangible();
        this->clearState();
        this->beginHeightTransition();
        this->flags = (s32)(this->flags | 0x680);
        this->flags = (this->flags & 0xFFFFF7FF);
        this->stateStep = 0;
        this->impactAge = DRAGON_HEAD_DOWN_ATTACK_STEP_FALL;
        this->play_se_at_pos(0x4003AD06);
        return;
    case ENEMY_STATE_PLAYER_DECIDE:
        if (((s32)this->stateStep >= 150) &&
            (this->filter_input_flags(this->controller_input->pressed_buttons, BUTTON_B) != 0)) {
            this->stateStep = 450;
        }
        if (((s32)this->impactAge == DRAGON_HEAD_DOWN_ATTACK_STEP_RISE) && this->test_motion_held()) {
            this->request_state_change(DRAGON_MODE_CONTROLLED_STAND);
        }
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
        if (((s32)this->impactAge == DRAGON_HEAD_DOWN_ATTACK_STEP_RISE) && this->test_motion_held()) {
            this->request_state_change(DRAGON_MODE_CONTROLLED_STAND);
            return;
        }
        break;
    case ENEMY_STATE_AI_DECIDE:
        if (((s32)this->impactAge == DRAGON_HEAD_DOWN_ATTACK_STEP_RISE) && this->test_motion_held()) {
            this->remap_sequence_after_recovery();
            return;
        }
        break;
    case ENEMY_STATE_RECEIVE_REQUEST:
        this->restorePosition();
        return;
    case ENEMY_STATE_SEND_REQUEST:
        this->saveCurrentDestination();
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        switch (this->impactAge) {
        case DRAGON_HEAD_DOWN_ATTACK_STEP_FALL:
            if (this->is_passing_frame(7.0f)) {
                apply_head_fall_attack();
            } else if (this->is_passing_frame(14.0f)) {
                this->sweep_head_fall_spheres_early();
            } else if (this->is_passing_frame(18.0f)) {
                this->sweep_head_fall_spheres_late();
            }
            if ((s16)this->requested_action != DRAGON_MOTION_NKDOWN) {
                this->collider->enable_blocking_bodies(&this->position, this->rotation.y);
                this->impactAge = DRAGON_HEAD_DOWN_ATTACK_STEP_DOWN;
                return;
            }
            break;
        case DRAGON_HEAD_DOWN_ATTACK_STEP_DOWN:
            this->spawn_trap(0x4003AD12);
            this->stateStep = (this->stateStep + 1);
            if ((s32)this->stateStep >= 450) {
                this->requested_action = DRAGON_MOTION_NKUP;
                this->impactAge = DRAGON_HEAD_DOWN_ATTACK_STEP_RISE;
                this->collider->disable_blocking_bodies();
                return;
            }
            break;
        case DRAGON_HEAD_DOWN_ATTACK_STEP_RISE:
            step = 0.9f;
            dir_x = sin_table_lookup(this->rotation.y);
            dir_z = cos_table_lookup(this->rotation.y);
            if ((s32)this->player_controlled != 0) {
                step = this->clamp_step_in_radius(dir_x, dir_z, 0.9f);
            }
            frame = this->frame;
            if ((frame >= 13.0f) && (frame <= 20.0f)) {
                this->move_to_shot_position(dir_x, dir_z, step);
                return;
            }
            break;
        }
        break;
    case ENEMY_STATE_LEAVE:
        this->update_damage_threshold();
        this->collider->disable_blocking_bodies();
        break;
    default:
        return;
    }
}

void TBoss1Dragon::update_stretch_state(u32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = DRAGON_MOTION_NOBI;
        this->set_intangible();
        this->clearState();
        this->beginHeightTransition();
        this->flags = (s32)(this->flags | 0xC00);
        this->flags = (s32)(this->flags & ~0x280);
        this->set_invulnerable();
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
    case ENEMY_STATE_PLAYER_DECIDE:
        if (this->test_motion_held()) {
            this->request_state_change(DRAGON_MODE_CONTROLLED_STAND);
            return;
        }
        break;
    case ENEMY_STATE_AI_DECIDE:
        if (this->test_motion_held()) {
            next_sequence_action();
            return;
        }
        break;
    case ENEMY_STATE_RECEIVE_REQUEST:
        this->restorePosition();
        return;
    case ENEMY_STATE_SEND_REQUEST:
        this->saveCurrentDestination();
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (this->is_passing_frame(20.0f)) {
            play_cue_stream_file("draroar.adx");
            return;
        }
        break;
    case ENEMY_STATE_LEAVE:
        this->clear_invulnerable();
        break;
    }
}

void TBoss1Dragon::update_roar_state(u32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = DRAGON_MOTION_FLY;
        this->clear_intangible();
        this->setActive();
        this->set_flight_height();
        this->flags |= 0xC00;
        this->flags &= ~0x280;
        play_cue_stream_file("draroar.adx");
        this->set_invulnerable();
        this->stateStep = 0;
        return;
    case ENEMY_STATE_AI_DECIDE:
        if ((s32)this->stateStep >= 60) {
            next_sequence_action();
            return;
        }
        break;
    case ENEMY_STATE_PLAYER_DECIDE:
        break;
    case ENEMY_STATE_RECEIVE_REQUEST:
        this->restorePosition();
        return;
    case ENEMY_STATE_SEND_REQUEST:
        this->saveCurrentDestination();
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        this->stateStep = this->stateStep + 1;
        play_nearby_se();
        this->update_flap_effect();
        return;
    case ENEMY_STATE_LEAVE:
        this->clear_invulnerable();
        break;
    }
}

void TBoss1Dragon::update_dive_state(u32 reason) {
    f32 factor;
    Vec pos;
    Vec vel;
    s32 r;
    s32 a;
    f32 k;
    f32 t;
    f32 q;
    f32 c;
    f32 sn;
    f32 cs;
    f32 s;
    u8 *mem;

    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = DRAGON_MOTION_FLY;
        this->clear_intangible();
        this->setActive();
        this->set_flight_height();
        this->flags &= ~0xE80;
        this->stateStep = DRAGON_DIVE_STEP_TURN;
        this->vertical_speed = 0.0f;
        this->ground_impact_done = 0;
        this->action_spin = 0;
        this->action_angle = boss1_dragon_angle_units_per_radian *
                             atan2_float(this->destination_direction.x, this->destination_direction.z);
        factor = 5.0f;
        this->destination_distance = this->destination_distance + factor;
        this->init_air_turn(this->action_angle);
        k = -(13.0f / boss1_dragon_dive_accel);
        t = newton_sqrtf((2.0f + (this->heightOffset - 169.0f / (2.0f * boss1_dragon_dive_accel))) /
                         -boss1_dragon_gravity);
        if (this->destination_distance < 50.0f) {
            t = this->destination_distance / (k + t);
            this->action_speed = t;
            this->rootHeight = t;
            this->root_height_speed = 0.0f;
        } else {
            q = 50.0f / t;
            this->action_speed = q;
            c = (2.0f * __fmsubs(q, k, this->destination_distance - 50.0f)) / k;
            this->root_height_speed = c / k;
            this->rootHeight = q - c;
        }
        this->vertical_speed = 13.0f;
        break;
    case ENEMY_STATE_DEBUG_DECIDE:
        if (this->stateStep == DRAGON_DIVE_STEP_DONE) {
            this->request_state_change(DRAGON_MODE_CONTROLLED_BURROW);
        }
        break;
    case ENEMY_STATE_PLAYER_DECIDE:
        if (this->stateStep == DRAGON_DIVE_STEP_DONE) {
            this->request_state_change(DRAGON_MODE_CIRCLE_FLIGHT);
        }
        break;
    case ENEMY_STATE_AI_DECIDE:
        if (this->stateStep == DRAGON_DIVE_STEP_DONE) {
            next_sequence_action();
        }
        break;
    case ENEMY_STATE_RECEIVE_REQUEST:
        this->restoreTargetPosition();
        if (enable_v2_features != 0) {
            update_velocity();
        }
        break;
    case ENEMY_STATE_SEND_REQUEST:
        if (this->choose_burrow_ring_destination(&this->destination) == 0) {
            this->destination.x = 0.0f;
            this->destination.y = 0.0f;
            this->destination.z = 0.0f;
        }
        update_velocity();
        this->saveTargetDestination();
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        switch (this->stateStep) {
        case DRAGON_DIVE_STEP_TURN:
            this->play_nearby_se();
            this->update_flap_effect();
            if (this->advance_air_turn() != 0) {
                this->airTurnVelocity = 0;
                this->rotation.y = this->action_angle;
                this->stateStep = DRAGON_DIVE_STEP_WIND_UP;
                this->requested_action = DRAGON_MOTION_TUKOMI;
            }
            break;
        case DRAGON_DIVE_STEP_WIND_UP:
            if (this->frame >= 18.0f) {
                this->stateStep = DRAGON_DIVE_STEP_DIVE;
                this->flags |= 0xC00;
                this->play_se_at_pos(0x4003B210);
            }
            break;
        case DRAGON_DIVE_STEP_DIVE:
            if (this->vertical_speed > 0.0f) {
                this->vertical_speed = this->vertical_speed + boss1_dragon_dive_accel;
                this->rootHeight = this->rootHeight + this->root_height_speed;
                this->move_with_wall_stop(this->destination_direction.x, this->destination_direction.z,
                                          this->rootHeight);
            } else {
                this->vertical_speed = this->vertical_speed + boss1_dragon_gravity;
                this->move_with_wall_stop(this->destination_direction.x, this->destination_direction.z,
                                          this->action_speed);
            }
            this->heightOffset = this->heightOffset + this->vertical_speed;
            this->height = this->position.y + this->heightOffset;
            if (this->vertical_speed < 0.0f) {
                a = -(s32)(boss1_dragon_angle_units_per_radian * atan2_float(this->vertical_speed, this->rootHeight));
                if (a > this->rotation.x) {
                    this->rotation.x = a;
                }
                if (this->action_spin < 0x2800) {
                    this->action_spin += 288;
                }
                this->rotation.z += this->action_spin;
            } else {
                this->rotation.x = approach_angle_limited(this->rotation.x, ANGLE_DEGREES(90), 0x200);
            }
            if (this->breath_origin.y <= boss1_dragon_arena_center.y - 50.0f) {
                this->stateStep = DRAGON_DIVE_STEP_SINK;
                this->play_se_at_pos(0x4003AD0F);
            }
            if (this->test_motion_held()) {
                this->requested_action = DRAGON_MOTION_KIRI;
            }
            break;
        case DRAGON_DIVE_STEP_SINK:
            if (this->heightOffset - this->defaultHeightOffset <= -400.0f) {
                this->stateStep = DRAGON_DIVE_STEP_DONE;
                this->flags &= ~0x100;
            }
            if (this->heightOffset - this->defaultHeightOffset <= 0.0f && this->ground_impact_done == 0) {
                this->spawn_impact_crater(&this->position);
                this->apply_ground_impact_attack();
                this->ground_impact_done = 1;
                this->set_invulnerable();
                this->disable_body_collision();
                this->setPhase2();
            }
            r = get_random_scaled();
            sn = sin_table_lookup(r);
            cs = cos_table_lookup(r);
            pos.x = __fmadds(20.0f, sn, this->destination.x);
            pos.y = this->destination.y;
            pos.z = __fmadds(20.0f, cs, this->destination.z);
            s = rand_range(2.0f, 0.5f);
            vel.x = sn * s;
            vel.y = rand_range(10.0f, 4.0f);
            vel.z = cs * s;
            mem = (u8 *)new TObjBoss1Rock(tl_05, &pos, &vel);
            this->heightOffset = this->heightOffset + this->vertical_speed;
            this->move_with_wall_stop(this->destination_direction.x, this->destination_direction.z, this->action_speed);
            this->height = this->position.y + this->heightOffset;
            if (this->action_spin < 0x2800) {
                this->action_spin += 128;
            }
            this->rotation.z += this->action_spin;
            break;
        case DRAGON_DIVE_STEP_DONE:
            break;
        }
        break;
    case ENEMY_STATE_LEAVE:
        this->rotation.x = 0;
        this->rotation.z = 0;
        break;
    }
}

void TBoss1Dragon::update_burrow_inward_run(u32 reason, s32 state) {
    f32 factor;
    s32 angle;
    Vec v;

    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->clear_intangible();
        this->setPhase2();
        this->set_burrow_height();
        this->flags = (s32)(this->flags | 0xC00);
        this->flags = (s32)(this->flags & 0xFFFFFC7F);
        this->set_invulnerable();
        this->disable_body_collision();
        if (state == DRAGON_MODE_BURROW_FIRST_INWARD_RUN) {
            this->burrow_run_count = 0;
        } else {
            this->burrow_run_count = (this->burrow_run_count + 1);
        }
        fill_value_array(this->attack_history);
        this->stateStep = DRAGON_BURROW_INWARD_RUN_STEP_WAIT;
        this->impactAge = 0;
        this->fallVelocity = 0.0f;
        this->rootHeight = calc_burrow_speed();
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
    case ENEMY_STATE_PLAYER_DECIDE:
        this->request_state_change(DRAGON_MODE_CONTROLLED_BURROW);
        return;
    case ENEMY_STATE_AI_DECIDE:
        if ((s32)this->run_mode_changed != 0) {
            next_sequence_action();
            this->run_mode_changed = 0;
            return;
        }
        if ((s32)this->stateStep == DRAGON_BURROW_INWARD_RUN_STEP_MOVE) {
            VecCopy(&v, &this->position);
            v.y = 0.0f;
            if (normalize_vector_xz(&v) < 50.0f) {
                next_sequence_action();
            }
        }
        return;
    case ENEMY_STATE_SEND_REQUEST:
        this->position.x = (f32)(350.0f * sin_table_lookup(angle = (s32)(65536.0f * this->random_ratio())));
        this->position.z = (f32)(350.0f * cos_table_lookup(angle));
        this->saveCurrentDestination();
        return;
    case ENEMY_STATE_UPDATE:
        switch (this->stateStep) {
        case DRAGON_BURROW_INWARD_RUN_STEP_WAIT:
            this->impactAge = (this->impactAge + 1);
            if ((f32)this->impactAge >= 60.0f) {
                this->impactAge = 0;
                this->stateStep = DRAGON_BURROW_INWARD_RUN_STEP_MOVE;
                this->moko_hill->start();
                this->restorePosition();
                this->rotation.y =
                    (s32)((s32)(boss1_dragon_angle_units_per_radian * atan2_float(this->position.x, this->position.z)) +
                          ANGLE_DEGREES(180));
                this->destination_direction.x = sin_table_lookup(this->rotation.y);
                this->destination_direction.z = cos_table_lookup(this->rotation.y);
            }
            break;
        case DRAGON_BURROW_INWARD_RUN_STEP_MOVE:
            factor = 0.1f;
            this->fallVelocity = (f32)(this->fallVelocity + factor);
            if (this->fallVelocity > this->rootHeight) {
                this->fallVelocity = this->rootHeight;
            }
            this->position.x = (f32)__fmadds(this->destination_direction.x, this->fallVelocity, this->position.x);
            this->position.z = (f32)__fmadds(this->destination_direction.z, this->fallVelocity, this->position.z);
            this->apply_trail_attack();
            this->impactAge = (this->impactAge + 1);
            if ((s32)this->impactAge > 10) {
                start_rumble();
                this->impactAge = 0;
            }
            break;
        }
        this->spawn_trap(0x40038F11);
        return;
    case ENEMY_STATE_LEAVE:
        this->clear_invulnerable();
        this->enable_body_collision();
        break;
    default:
        return;
    }
}

void TBoss1Dragon::update_burrow_outward_run(u32 reason) {
    Vec offset;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->clear_intangible();
        this->setPhase2();
        this->set_burrow_height();
        this->flags |= 0xC00;
        this->flags &= ~0x380;
        this->set_invulnerable();
        this->disable_body_collision();
        this->stateStep = 0;
        this->impactAge = 0;
        this->rootHeight = this->calc_burrow_speed();
        this->moko_hill->start();
        if (TBoss1Dragon::isV2Mode() == 1 && this->burrow_run_count == 2) {
            this->burrow_run_count += 1;
            this->rootHeight = this->calc_burrow_speed();
            this->burrow_run_count -= 1;
        }
        break;
    case ENEMY_STATE_DEBUG_DECIDE:
    case ENEMY_STATE_PLAYER_DECIDE:
        this->request_state_change(DRAGON_MODE_CONTROLLED_BURROW);
        break;
    case ENEMY_STATE_AI_DECIDE:
        VecCopy(&offset, &this->position);
        if (normalize_vector_xz(&offset) > 350.0f) {
            next_sequence_action();
        }
        break;
    case ENEMY_STATE_RECEIVE_REQUEST:
        this->restoreTargetPosition();
        break;
    case ENEMY_STATE_SEND_REQUEST:
        if (this->select_forward_target() != 0) {
            this->enemy_copy_target_destination();
            this->update_velocity();
        } else {
            this->destination_direction.x = sin_table_lookup(this->rotation.y);
            this->destination_direction.z = cos_table_lookup(this->rotation.y);
        }
        this->destination.x = 350.0f * this->destination_direction.x;
        this->destination.y = 0.0f;
        this->destination.z = 350.0f * this->destination_direction.z;
        this->saveTargetDestination();
        break;
    case ENEMY_STATE_UPDATE:
        this->update_velocity();
        this->rotation.y =
            approach_angle_limited(this->rotation.y,
                                   (boss1_dragon_angle_units_per_radian *
                                    atan2_float(this->destination_direction.x, this->destination_direction.z)),
                                   0x600);
        this->position.x = __fmadds(this->rootHeight, sin_table_lookup(this->rotation.y), this->position.x);
        this->position.z = __fmadds(this->rootHeight, cos_table_lookup(this->rotation.y), this->position.z);
        this->apply_trail_attack();
        this->impactAge += 1;
        if (this->impactAge > 10) {
            this->start_rumble();
            this->impactAge = 0;
        }
        this->spawn_trap(0x40038F11);
        break;
    case ENEMY_STATE_LEAVE:
        this->clear_invulnerable();
        this->enable_body_collision();
        this->moko_hill->stop();
        break;
    }
}

void TBoss1Dragon::handle_spiral_state(u32 reason) {
    s32 angle;
    s32 turn;

    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->clear_intangible();
        this->setPhase2();
        this->set_burrow_height();
        this->flags = (s32)(this->flags | 0xC00);
        this->flags = (s32)(this->flags & 0xFFFFFC7F);
        this->set_invulnerable();
        this->disable_body_collision();
        fill_value_array(this->attack_history);
        this->stateStep = DRAGON_SPIRAL_STEP_WAIT;
        this->impactAge = 0;
        this->rootHeight = this->calc_burrow_speed();
        this->fallVelocity = (f32)(2.5f * this->rootHeight);
        this->action_speed = 350.0f;
        this->action_angle = 0;
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
    case ENEMY_STATE_PLAYER_DECIDE:
        this->request_state_change(DRAGON_MODE_CONTROLLED_BURROW);
        return;
    case ENEMY_STATE_AI_DECIDE:
        if ((s32)this->run_mode_changed != 0) {
            this->next_sequence_action();
            this->run_mode_changed = 0;
            return;
        }
        if ((s32)this->stateStep == DRAGON_SPIRAL_STEP_DONE) {
            this->next_sequence_action();
        }
        return;
    case ENEMY_STATE_SEND_REQUEST:
        angle = (s32)(65536.0f * this->random_ratio());
        this->position.x = (f32)(350.0f * sin_table_lookup(angle));
        this->position.z = (f32)(350.0f * cos_table_lookup(angle));
        this->saveCurrentDestination();
        return;
    case ENEMY_STATE_UPDATE:
        switch (this->stateStep) {
        case DRAGON_SPIRAL_STEP_DONE:
            break;
        case DRAGON_SPIRAL_STEP_WAIT:
            this->impactAge = (this->impactAge + 1);
            if ((f32)this->impactAge >= 60.0f) {
                this->impactAge = 0;
                this->stateStep = DRAGON_SPIRAL_STEP_MOVE;
                this->moko_hill->start_without_hold();
                this->restorePosition();
                this->action_angle =
                    (s32)(boss1_dragon_angle_units_per_radian * atan2_float(this->position.x, this->position.z));
                return;
            }
            break;
        case DRAGON_SPIRAL_STEP_MOVE:
            turn = (s32)(boss1_dragon_angle_units_per_radian * (this->fallVelocity / this->action_speed));
            this->action_angle += turn;
            this->position.x = this->action_speed * sin_table_lookup(this->action_angle);
            this->position.z = this->action_speed * cos_table_lookup(this->action_angle);
            this->action_speed = __fnmsubs(0.001068115234375f, (f32)turn, this->action_speed);
            if (this->action_speed < 5.0f) {
                this->stateStep = DRAGON_SPIRAL_STEP_DONE;
            }
            this->apply_trail_attack();
            this->impactAge = (this->impactAge + 1);
            if ((s32)this->impactAge > 10) {
                this->start_rumble();
                this->impactAge = 0;
            }
            this->spawn_trap(0x40038F11);
            return;
        }
        break;
    case ENEMY_STATE_LEAVE:
        this->clear_invulnerable();
        this->enable_body_collision();
        this->moko_hill->stop();
        break;
    default:
        return;
    }
}

void TBoss1Dragon::update_emergence_state(u32 reason) {
    f32 factor;
    Vec *v = (Vec *)&this->action_point;
    f32 len;

    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = DRAGON_MOTION_TOBIDASI;
        advance_animation();
        this->clear_intangible();
        this->setPhase2();
        this->set_burrow_height();
        this->flags = (s32)(this->flags | 0xC00);
        this->flags = (s32)(this->flags & 0xFFFFFC7F);
        this->stateStep = DRAGON_EMERGENCE_STEP_WAIT;
        this->impactAge = 0;
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
    case ENEMY_STATE_PLAYER_DECIDE:
        if (this->stateStep == DRAGON_EMERGENCE_STEP_DONE) {
            this->request_state_change(DRAGON_MODE_CONTROLLED_HOVER);
        }
        return;
    case ENEMY_STATE_AI_DECIDE:
        if (this->stateStep == DRAGON_EMERGENCE_STEP_DONE) {
            this->request_state_change(DRAGON_MODE_FALL);
        }
        return;
    case ENEMY_STATE_SEND_REQUEST:
        if (this->choose_burrow_ring_destination(&this->destination) == 0) {
            this->destination.x = 0.0f;
            this->destination.y = this->position.y;
            this->destination.z = 0.0f;
            this->update_velocity();
        }
        this->saveTargetDestination();
        return;
    case ENEMY_STATE_UPDATE:
        switch (this->stateStep) {
        case DRAGON_EMERGENCE_STEP_WAIT:
            (this->impactAge)++;
            if ((f32)this->impactAge >= 100.0f) {
                this->stateStep = DRAGON_EMERGENCE_STEP_RISE;
                this->restorePosition();
                this->flags |= 0x100;
                v->x = boss1_dragon_arena_center.x - this->position.x;
                v->y = 0.0f;
                v->z = boss1_dragon_arena_center.z - this->position.z;
                len = normalize_vector_xz(v);
                if (len <= 100.0f) {
                    this->fallVelocity = 0.0f;
                    this->rotation.x = 0;
                } else {
                    f32 k = 37.333335876464844f;
                    k += newton_sqrtf(298.66668701171875f);
                    this->fallVelocity = len / k;
                    this->rotation.x =
                        (s32)(boss1_dragon_angle_units_per_radian * atan2_float(this->fallVelocity, 15.0f));
                }
                this->rotation.y = (s32)(boss1_dragon_angle_units_per_radian * atan2_float(v->x, v->z));
                this->rootHeight = 15.0f;
                v->x *= this->fallVelocity;
                v->z *= this->fallVelocity;
                factor = -11.333333015441895f;
                this->position.x = __fmadds(v->x, factor, this->position.x);
                this->position.z = __fmadds(v->z, factor, this->position.z);
                this->height = -170.0f;
                this->heightOffset = this->defaultHeightOffset + (this->height - this->position.y);
            }
            break;
        case DRAGON_EMERGENCE_STEP_RISE:
            if (this->height > boss1_dragon_arena_center.y) {
                this->stateStep = DRAGON_EMERGENCE_STEP_LEAP;
                this->clear_invulnerable();
                this->enable_body_collision();
                this->setActive();
                this->spawn_impact_crater(&this->position);
                this->apply_ground_impact_attack();
                this->play_se_at_pos(0x4003AD0F);
            }
            break;
        case DRAGON_EMERGENCE_STEP_LEAP:
            if (this->height > 110.0f) {
                this->stateStep = DRAGON_EMERGENCE_STEP_ARC;
            }
            break;
        case DRAGON_EMERGENCE_STEP_ARC:
            if (this->rootHeight < 0.0f && this->height < 220.0f) {
                this->stateStep = DRAGON_EMERGENCE_STEP_BRAKE;
                this->action_speed = (this->rootHeight * this->rootHeight) / 80.0f;
            }
            break;
        case DRAGON_EMERGENCE_STEP_BRAKE:
            if (this->rootHeight > 0.0f) {
                this->stateStep = DRAGON_EMERGENCE_STEP_HOVER;
                this->rootHeight = 0.0f;
                this->impactAge = 0;
            }
            break;
        }
        switch (this->stateStep) {
        case DRAGON_EMERGENCE_STEP_RISE:
            vec3_add_to(&this->position, v);
            this->height += this->rootHeight;
            this->heightOffset = this->defaultHeightOffset + (this->height - this->position.y);
            break;
        case DRAGON_EMERGENCE_STEP_LEAP:
            vec3_add_to(&this->position, v);
            this->rootHeight += -0.4017857015132904f;
            this->height += this->rootHeight;
            this->heightOffset = this->defaultHeightOffset + (this->height - this->position.y);
            break;
        case DRAGON_EMERGENCE_STEP_ARC:
            advance_animation();
            this->rootHeight += -0.4017857015132904f;
            this->height += this->rootHeight;
            if (this->frame >= 15.0f) {
                v->x *= 0.98f;
                v->z *= 0.98f;
            }
            vec3_add_to(&this->position, v);
            this->rotation.x = approach_angle_limited(this->rotation.x, 0, 0x80);
            this->heightOffset = this->height - this->position.y;
            break;
        case DRAGON_EMERGENCE_STEP_BRAKE:
            advance_animation();
            if (this->requested_action == DRAGON_MOTION_FLY) {
                this->play_nearby_se();
            }
            this->rootHeight += this->action_speed;
            this->height += this->rootHeight;
            this->heightOffset = this->defaultHeightOffset + (this->height - this->position.y);
            v->x *= 0.98f;
            v->z *= 0.98f;
            vec3_add_to(&this->position, v);
            break;
        case DRAGON_EMERGENCE_STEP_HOVER:
            advance_animation();
            this->play_nearby_se();
            (this->impactAge)++;
            if (this->impactAge >= 50) {
                this->stateStep = DRAGON_EMERGENCE_STEP_DONE;
            }
            break;
        }
        break;
    case ENEMY_STATE_LEAVE:
        this->rotation.x = 0;
        break;
    }
}

#pragma push
#pragma pool_data off

void TBoss1Dragon::update_death_state(u32 reason) {
    CameraPlayback cam;
    Angle3 rot;
    Vec v;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = DRAGON_MOTION_DEAD;
        this->set_intangible();
        this->clearState();
        this->beginHeightTransition();
        this->flags |= 0xE80;
        this->stateStep = DRAGON_DEATH_STEP_MOTION;
        this->impactAge = 0;
        this->fallVelocity = 0.0f;
        this->breath_particles[0] = 0;
        play_cue_stream_file("dradeath.adx");
        TWindowCtrl::suppress_all_slots();
        switch (TBoss1Dragon::isV2Mode()) {
        case 0:
            cam.index = 0;
            cam.bank = 2;
            cam.flags = 0;
            cam.frame = 0.0f;
            cam.frame_step = 0.5f;
            activate_camera_mode(CAMERA_MODE_SCRIPTED);
            cam.play(ANGLE_DEGREES(70));
            set_scripted_camera_origin(&this->position, &this->position, &this->rotation);
            break;
        case 1:
            cam.index = 1;
            cam.bank = 2;
            cam.flags = 0;
            cam.frame = 0.0f;
            cam.frame_step = 0.5f;
            activate_camera_mode(CAMERA_MODE_SCRIPTED);
            cam.play(ANGLE_DEGREES(72));
            set_scripted_camera_origin(&this->position, &this->position, &this->rotation);
            break;
        }
        break;
    case ENEMY_STATE_DEBUG_DECIDE:
    case ENEMY_STATE_PLAYER_DECIDE:
        if (this->impactAge >= 50) {
            this->request_state_change(DRAGON_MODE_FADE);
        }
        break;
    case ENEMY_STATE_AI_DECIDE:
        if (this->impactAge >= 50) {
            this->request_state_change(DRAGON_MODE_FADE);
        }
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        switch (this->stateStep) {
        case DRAGON_DEATH_STEP_MOTION:
            if (this->is_passing_frame(60.0f) || this->is_passing_frame(98.0f)) {
                play_sound_effect(0x4003AD07, 0, 0, 0);
                start_pad_rumble_all(0xA0, 15);
            }
            if (this->frame >= 25.0f && this->frame < 40.0f) {
                direction_to_rotation_xz((u8 *)&this->breath_direction, &rot.x, &rot.z);
                if (this->breath_particles[0] == 0) {
                    this->breath_particles[0] = spawn_particle_effect_with_rotation(
                        &this->breath_origin, &rot, this->effectResource->particle_ids[5], 0x40);
                }
                if (this->breath_particles[0] != 0) {
                    this->breath_particles[0]->set_position(&this->breath_effect_position);
                    this->breath_particles[0]->set_direction(&rot);
                }
            } else if (this->breath_particles[0] != 0) {
                ((TObject *)(this->breath_particles[0]))->queue_destruction();
                this->breath_particles[0] = 0;
            }
            if (this->is_passing_frame(57.0f)) {
                DragonAttackParams eff1 = boss1_dragon_head_fall_attack_params;
                eff1.radius = 12.0f;
                VecCopy(&v, &boss1_dragon_death_impact_point_a);
                rotate_xz_pair_by_angle(&v.x, &v.z, this->rotation.y);
                vec3_add_to(&v, &this->position);
                reset_hp(NULL, boss1_dragon_part_hp_stats[4], NULL);
                switch (TBoss1Dragon::isV2Mode()) {
                case 0:
                    TObjEneDD::emit_effect(this, &v, &eff1);
                    break;
                case 1:
                    this->emit_v2_enemy_effect(&v, &eff1, NULL);
                    break;
                }
                reset_hp(NULL, boss1_dragon_part_hp_stats[0], NULL);
                spawn_particle_effect_with_flags(&v, this->effectResource->particle_ids[2], PARTICLE_FLAG_ANY_DISTANCE);
            }
            if (this->is_passing_frame(88.0f)) {
                DragonAttackParams eff2 = boss1_dragon_head_fall_attack_params;
                eff2.radius = 25.0f;
                VecCopy(&v, &boss1_dragon_death_impact_point_b);
                rotate_xz_pair_by_angle(&v.x, &v.z, this->rotation.y);
                vec3_add_to(&v, &this->position);
                reset_hp(NULL, boss1_dragon_part_hp_stats[4], NULL);
                switch (TBoss1Dragon::isV2Mode()) {
                case 0:
                    TObjEneDD::emit_effect(this, &v, &eff2);
                    break;
                case 1:
                    this->emit_v2_enemy_effect(&v, &eff2, NULL);
                    break;
                }
                reset_hp(NULL, boss1_dragon_part_hp_stats[0], NULL);
                spawn_particle_effect_with_flags(&v, this->effectResource->particle_ids[2], PARTICLE_FLAG_ANY_DISTANCE);
            }
            if (this->is_passing_frame(97.0f)) {
                this->sweep_death_body_attack();
            }
            if (this->test_motion_held()) {
                this->stateStep = DRAGON_DEATH_STEP_REST;
                this->impactAge = 0;
            }
            break;
        case DRAGON_DEATH_STEP_REST:
            this->impactAge += 1;
            if (this->impactAge >= 50) {
                TWindowCtrl::unsuppress_all_slots();
                restore_player_cameras();
            }
            break;
        }
        break;
    case ENEMY_STATE_LEAVE:
        this->refresh_and_send_entity_flags();
        set_story_flag_or_send_quest_flag(STORY_FLAG_DRAGON_DEFEATED);
        this->actorFlags = ENEMY_STATE_BOSS_DEFEATED;
        this->sync_enemy_state(0);
        TWindowCtrl::unsuppress_all_slots();
        restore_player_cameras();
        if (this->breath_particles[0] != 0) {
            ((TObject *)(this->breath_particles[0]))->queue_destruction();
            this->breath_particles[0] = 0;
        }
        if (this->player_controlled != 0) {
            this->release_held_player();
        }
        break;
    }
}

#pragma pop

void TBoss1Dragon::update_fade_state(u32 reason) {
    s32 i;

    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = DRAGON_MOTION_DEAD;
        this->set_intangible();
        this->clearState();
        this->beginHeightTransition();
        this->flags |= 0xE80;
        for (i = 0; i < ARRAY_COUNT(this->viewFade); i++) {
            this->viewFade[i].set_speed(0.005f);
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        for (i = 0; i < ARRAY_COUNT(this->viewFade); i++) {
            if (this->viewFade[i].decay_value_toward_floor() != 0) {
                queue_destruction();
            }
        }
        break;
    case 1:
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
        return;
    case ENEMY_STATE_DECIDE:
        return;
    case ENEMY_STATE_LEAVE:
        return;
    case ENEMY_STATE_SEND_REQUEST:
        return;
    case ENEMY_STATE_RECEIVE_REQUEST:
        return;
    case ENEMY_STATE_OWNER_UPDATE:
        return;
    case ENEMY_STATE_AI_DECIDE:
        return;
    case 10:
        return;
    case ENEMY_STATE_PLAYER_DECIDE:
        return;
    }
}

void TBoss1Dragon::update_controlled_stand_state(u32 reason) {
    ControllerInputContext *in;
    s32 flags;

    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = DRAGON_MOTION_STAND;
        this->clear_intangible();
        this->clearState();
        this->beginHeightTransition();
        this->flags = this->flags & ~0xE80;
        return;
    case ENEMY_STATE_PLAYER_DECIDE:
        in = this->controller_input;
        if (in->stick_magnitude > 0.1f) {
            this->request_state_change(DRAGON_MODE_CONTROLLED_WALK);
            return;
        }
        if (this->filter_input_flags(in->pressed_buttons, BUTTON_A) != 0) {
            this->request_state_change(DRAGON_MODE_BREATH_ATTACK);
            return;
        }
        if (this->filter_input_flags(this->controller_input->pressed_buttons, BUTTON_B) != 0) {
            this->request_state_change(DRAGON_MODE_TAIL_ATTACK);
            return;
        }
        if (this->check_attack_ready()) {
            this->request_state_change(DRAGON_MODE_LIFT);
            return;
        }
        if (this->filter_input_flags(this->controller_input->pressed_buttons,
                                     get_control_button_mask(boss1_dragon_control_client_id)) != 0) {
            this->request_state_change(DRAGON_MODE_HEAD_DOWN_ATTACK);
        }
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
        in = this->controller_input;
        if (in->stick_magnitude > 0.1f) {
            this->request_state_change(DRAGON_MODE_CONTROLLED_WALK);
            return;
        }
        flags = in->pressed_buttons;
        if (flags & BUTTON_A) {
            this->request_state_change(DRAGON_MODE_BREATH_ATTACK);
            return;
        }
        if (flags & BUTTON_B) {
            this->request_state_change(DRAGON_MODE_TAIL_ATTACK);
            return;
        }
        if (flags & BUTTON_X) {
            this->request_state_change(DRAGON_MODE_LIFT);
            return;
        }
        break;
    case ENEMY_STATE_RECEIVE_REQUEST:
        this->restorePosition();
        return;
    case ENEMY_STATE_SEND_REQUEST:
        this->saveCurrentDestination();
        return;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        break;
    default:
        return;
    }
}

void TBoss1Dragon::update_controlled_walk_state(u32 reason) {
    f32 dir_x;
    f32 dir_z;
    f32 step;
    f32 frame;
    s32 input_flags;
    ControllerInputContext *input;
    s32 *saved = &this->action_angle;

    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = DRAGON_MOTION_WALK;
        this->clear_intangible();
        this->clearState();
        this->beginHeightTransition();
        this->flags = (s32)(this->flags & ~0xE80);
        this->stateStep = 0;
        this->impactAge = 0;
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
        if ((s32)this->impactAge == 1) {
            this->request_state_change(DRAGON_MODE_CONTROLLED_STAND);
            return;
        }
        input_flags = this->controller_input->pressed_buttons;
        if (input_flags & BUTTON_A) {
            this->request_state_change(DRAGON_MODE_BREATH_ATTACK);
            return;
        }
        if (input_flags & BUTTON_B) {
            this->request_state_change(DRAGON_MODE_TAIL_ATTACK);
            return;
        }
        if (input_flags & BUTTON_X) {
            this->request_state_change(DRAGON_MODE_LIFT);
        }
        return;
    case ENEMY_STATE_PLAYER_DECIDE:
        if ((s32)this->impactAge == 1) {
            this->request_state_change(DRAGON_MODE_CONTROLLED_STAND);
            return;
        }
        if (this->filter_input_flags(this->controller_input->pressed_buttons, BUTTON_A) != 0) {
            this->request_state_change(DRAGON_MODE_BREATH_ATTACK);
            return;
        }
        if (this->filter_input_flags(this->controller_input->pressed_buttons, BUTTON_B) != 0) {
            this->request_state_change(DRAGON_MODE_TAIL_ATTACK);
            return;
        }
        if (this->check_attack_ready()) {
            this->request_state_change(DRAGON_MODE_LIFT);
            return;
        }
        if (this->filter_input_flags(this->controller_input->pressed_buttons,
                                     get_control_button_mask(boss1_dragon_control_client_id)) != 0) {
            this->request_state_change(DRAGON_MODE_HEAD_DOWN_ATTACK);
            return;
        }
        break;
    case ENEMY_STATE_OWNER_UPDATE:
        this->stateStep = (this->stateStep + 1);
        if ((s32)this->stateStep >= 30) {
            this->stateStep = 0;
            input = this->controller_input;
            if (input->stick_magnitude <= 0.1f) {
                this->impactAge = 1;
                return;
            }
            *saved = input->stick_angle;
            this->setDestinationX(*saved);
            this->send_state_sync();
            return;
        }
        break;
    case ENEMY_STATE_RECEIVE_REQUEST:
        this->copySavedX((int *)saved);
        return;
    case ENEMY_STATE_SEND_REQUEST:
        this->setDestinationX(this->rotation.y);
        return;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        if ((s16)this->requested_action == DRAGON_MOTION_WALK) {
            this->play_sound_if_in_band();
        }
        if (this->is_passing_frame(3.0f)) {
            this->apply_foot_attack_pair_0();
        } else if (this->is_passing_frame(24.0f)) {
            this->apply_foot_attack_pair_1();
        }
        step = 0.8f;
        this->play_speed = 0.48000001907348633f;
        frame = this->frame;
        if ((!(frame > 4.0f) || !(frame < 9.0f)) && (!(frame > 24.0f) || !(frame < 30.0f))) {
            this->rotation.y = approach_angle_limited(this->rotation.y, *saved, 0x200);
            dir_x = sin_table_lookup(this->rotation.y);
            dir_z = cos_table_lookup(this->rotation.y);
            if ((s32)this->player_controlled != 0) {
                step = this->clamp_step_in_radius(dir_x, dir_z, 0.8f);
            }
            this->move_to_shot_position(dir_x, dir_z, step);
        }
        break;
    default:
        return;
    }
}

void TBoss1Dragon::update_controlled_hover_state(u32 reason) {
    ControllerInputContext *in;
    s32 flags;

    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = DRAGON_MOTION_FLY;
        this->clear_intangible();
        this->setActive();
        this->set_flight_height();
        this->flags = this->flags & ~0xE80;
        return;
    case ENEMY_STATE_PLAYER_DECIDE:
        if (this->controlTimer > 450 ||
            this->filter_input_flags(this->controller_input->pressed_buttons, BUTTON_B) != 0) {
            this->request_state_change(DRAGON_MODE_FALL);
            return;
        }
        in = this->controller_input;
        if (in->stick_magnitude > 0.1f) {
            this->request_state_change(DRAGON_MODE_CONTROLLED_FLIGHT);
            return;
        }
        if (this->filter_input_flags(in->pressed_buttons, BUTTON_A) != 0) {
            this->request_state_change(DRAGON_MODE_AIR_FIRE);
            return;
        }
        if (this->check_can_attack() != 0) {
            this->request_state_change(DRAGON_MODE_DIVE);
        }
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
        in = this->controller_input;
        if (in->stick_magnitude > 0.1f) {
            this->request_state_change(DRAGON_MODE_CONTROLLED_FLIGHT);
            return;
        }
        flags = in->pressed_buttons;
        if (flags & BUTTON_A) {
            this->request_state_change(DRAGON_MODE_AIR_FIRE);
            return;
        }
        if (flags & BUTTON_B) {
            this->request_state_change(DRAGON_MODE_DIVE);
            return;
        }
        if (flags & BUTTON_X) {
            this->request_state_change(DRAGON_MODE_FALL);
            return;
        }
        break;
    case ENEMY_STATE_RECEIVE_REQUEST:
        this->restorePosition();
        return;
    case ENEMY_STATE_SEND_REQUEST:
        this->saveCurrentDestination();
        return;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        this->play_nearby_se();
        this->update_flap_effect();
        break;
    default:
        return;
    }
}

void TBoss1Dragon::update_controlled_flight_state(u32 reason) {
    f32 dir_x;
    f32 dir_z;
    f32 step;
    s32 input_flags;
    ControllerInputContext *input;
    s32 *saved = &this->action_angle;

    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = DRAGON_MOTION_FLY;
        this->clear_intangible();
        this->setActive();
        this->set_flight_height();
        this->flags = (s32)(this->flags & ~0xE80);
        this->stateStep = 100;
        this->impactAge = 0;
        return;
    case ENEMY_STATE_PLAYER_DECIDE:
        if (((s32)this->controlTimer > 450) ||
            (this->filter_input_flags(this->controller_input->pressed_buttons, BUTTON_B) != 0)) {
            this->request_state_change(DRAGON_MODE_FALL);
            return;
        }
        if ((s32)this->impactAge == 1) {
            this->request_state_change(DRAGON_MODE_CONTROLLED_HOVER);
            return;
        }
        if (this->filter_input_flags(this->controller_input->pressed_buttons, BUTTON_A) != 0) {
            this->request_state_change(DRAGON_MODE_AIR_FIRE);
            return;
        }
        if (this->check_can_attack() != 0) {
            this->request_state_change(DRAGON_MODE_DIVE);
        }
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
        if ((s32)this->impactAge == 1) {
            this->request_state_change(DRAGON_MODE_CONTROLLED_HOVER);
            return;
        }
        input_flags = this->controller_input->pressed_buttons;
        if (input_flags & BUTTON_A) {
            this->request_state_change(DRAGON_MODE_AIR_FIRE);
            return;
        }
        if (input_flags & BUTTON_B) {
            this->request_state_change(DRAGON_MODE_DIVE);
            return;
        }
        if (input_flags & BUTTON_X) {
            this->request_state_change(DRAGON_MODE_FALL);
            return;
        }
        break;
    case ENEMY_STATE_OWNER_UPDATE:
        this->stateStep = (this->stateStep + 1);
        if ((s32)this->stateStep >= 30) {
            this->stateStep = 0;
            input = this->controller_input;
            if (input->stick_magnitude <= 0.1f) {
                this->impactAge = 1;
                return;
            }
            *saved = input->stick_angle;
            this->setDestinationX(*saved);
            this->send_state_sync();
            return;
        }
        break;
    case ENEMY_STATE_RECEIVE_REQUEST:
        this->copySavedX((int *)saved);
        return;
    case ENEMY_STATE_SEND_REQUEST:
        this->setDestinationX(*saved);
        return;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        this->play_nearby_se();
        this->update_flap_effect();
        this->rotation.y = approach_angle_limited(this->rotation.y, *saved, 0x200);
        dir_x = sin_table_lookup(this->rotation.y);
        dir_z = cos_table_lookup(this->rotation.y);
        step = 2.0f;
        if ((s32)this->player_controlled != 0) {
            step = this->clamp_step_in_radius(dir_x, dir_z, step);
        }
        this->move_with_wall_stop(dir_x, dir_z, step);
        break;
    default:
        return;
    }
}

void TBoss1Dragon::handle_state(u32 reason) {
    ControllerInputContext *input;

    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->clear_intangible();
        this->setPhase2();
        this->set_burrow_height();
        this->flags = (s32)(this->flags | 0xC00);
        this->flags = (s32)(this->flags & 0xFFFFFC7F);
        this->set_invulnerable();
        this->disable_body_collision();
        this->stateStep = 0;
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
    case ENEMY_STATE_PLAYER_DECIDE:
        input = this->controller_input;
        if (input->stick_magnitude > 0.1f) {
            this->request_state_change(DRAGON_MODE_CONTROLLED_BURROW_RUN);
            return;
        }
        if (input->pressed_buttons & BUTTON_B) {
            this->request_state_change(DRAGON_MODE_EMERGENCE);
            return;
        }
        break;
    case ENEMY_STATE_RECEIVE_REQUEST:
        this->restorePosition();
        return;
    case ENEMY_STATE_SEND_REQUEST:
        this->saveCurrentDestination();
        return;
    case ENEMY_STATE_UPDATE:
        this->stateStep = (this->stateStep + 1);
        if ((s32)this->stateStep > 10) {
            this->start_rumble();
            this->stateStep = 0;
        }
        break;
    }
}

#pragma push
#pragma opt_common_subs off

void TBoss1Dragon::handle_walk_state(u32 reason) {
    f32 factor;
    f32 dx;
    f32 dz;
    Vec *home;
    ControllerInputContext *in;

    home = &this->action_point;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = DRAGON_MOTION_LAND;
        this->clear_intangible();
        this->setPhase2();
        this->set_burrow_height();
        this->flags = this->flags | 0xC00;
        this->flags = this->flags & 0xFFFFFC7F;
        this->set_invulnerable();
        this->disable_body_collision();
        VecCopy(home, &this->position);
        this->stateStep = 100;
        this->impactAge = 0;
        home->y = boss1_dragon_arena_center.y;
        this->fallVelocity = 0.0f;
        this->rootHeight = 0.0f;
        this->moko_hill->start();
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
    case ENEMY_STATE_PLAYER_DECIDE:
        if (this->impactAge == 1) {
            this->request_state_change(DRAGON_MODE_CONTROLLED_BURROW);
            return;
        }
        if (this->controller_input->pressed_buttons & BUTTON_B) {
            this->request_state_change(DRAGON_MODE_EMERGENCE);
        }
        return;
    case ENEMY_STATE_OWNER_UPDATE:
        this->stateStep = this->stateStep + 1;
        if (this->stateStep >= 30) {
            this->stateStep = 0;
            in = this->controller_input;
            if (in->stick_magnitude <= 0.1f) {
                this->impactAge = 1;
                return;
            }
            this->rotation.y = in->stick_angle;
            this->setDestinationX(this->rotation.y);
            this->send_state_sync();
            return;
        }
        break;
    case ENEMY_STATE_RECEIVE_REQUEST:
        this->copySavedX((int *)&this->rotation.y);
        return;
    case ENEMY_STATE_SEND_REQUEST:
        this->setDestinationX(this->rotation.y);
        return;
    case ENEMY_STATE_UPDATE:
        dx = sin_table_lookup(this->rotation.y);
        dz = cos_table_lookup(this->rotation.y);
        factor = 4.0f;
        this->position.x = __fmadds(dx, factor, this->position.x);
        this->position.z = __fmadds(dz, factor, this->position.z);
        dx = newton_sqrtf(horizontal_distance_squared(&this->position, home));
        VecCopy(home, &this->position);
        this->fallVelocity = this->fallVelocity + dx;
        return;
    case ENEMY_STATE_LEAVE:
        this->moko_hill->stop();
        break;
    default:
        return;
    }
}

#pragma pop

void TBoss1Dragon::state_circle_flight(u32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = DRAGON_MOTION_LAND;
        this->clear_intangible();
        this->setPhase2();
        this->set_burrow_height();
        this->flags = (s32)(this->flags | 0xC00);
        this->flags = (s32)(this->flags & 0xFFFFFC7F);
        this->set_invulnerable();
        this->disable_body_collision();
        this->updateFacingPosition();
        this->moko_hill->start_without_hold();
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
    case ENEMY_STATE_PLAYER_DECIDE:
        if (((s32)this->stateStep >= 450) ||
            (this->filter_input_flags(this->controller_input->pressed_buttons, BUTTON_X) != 0)) {
            this->request_state_change(DRAGON_MODE_UNDERGROUND_RUN);
        }
        return;
    case ENEMY_STATE_RECEIVE_REQUEST:
        this->facingAngle = (s32)this->savedX;
        if (this->savedZ > 0.0f) {
            this->action_angle = 0x180;
            return;
        }
        this->action_angle = -0x180;
        return;
    case ENEMY_STATE_SEND_REQUEST:
        this->destinationX = (f32)(65536.0f * this->random_ratio());
        this->destinationZ = this->calc_elapsed_scaled();
        return;
    case ENEMY_STATE_UPDATE:
        this->facingAngle = (s32)(this->facingAngle + this->action_angle);
        if ((s32)this->action_angle >= 0) {
            this->rotation.y = (this->facingAngle + 0x9800);
        } else {
            this->rotation.y = (this->facingAngle + 0xFFFF6800);
        }
        this->updateFacingPosition();
        this->stateStep++;
        this->apply_trail_attack();
        return;
    case ENEMY_STATE_LEAVE:
        this->moko_hill->stop();
        break;
    default:
        break;
    }
}

#pragma push
#pragma opt_common_subs off

void TBoss1Dragon::handle_fall_state(u32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = DRAGON_MOTION_LAND;
        this->clear_intangible();
        this->setPhase2();
        this->set_burrow_height();
        this->flags = this->flags | 0xC00;
        this->flags = this->flags & 0xFFFFFC7F;
        this->set_invulnerable();
        this->disable_body_collision();
        this->fallVelocity = 0.0f;
        this->destination_direction.x = -this->position.x;
        this->destination_direction.y = 0.0f;
        this->destination_direction.z = -this->position.z;
        normalize_vector_xz((Vec *)&this->destination_direction);
        this->rotation.y = (s32)(boss1_dragon_angle_units_per_radian *
                                 atan2_float(this->destination_direction.x, this->destination_direction.z));
        this->moko_hill->start_without_hold();
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
    case ENEMY_STATE_PLAYER_DECIDE:
        if (this->rootHeight >= 680.0f) {
            this->request_state_change(DRAGON_MODE_EMERGENCE);
        }
        return;
    case ENEMY_STATE_RECEIVE_REQUEST:
        this->restorePosition();
        return;
    case ENEMY_STATE_SEND_REQUEST:
        this->saveCurrentDestination();
        return;
    case ENEMY_STATE_UPDATE:
        this->fallVelocity += 0.1f;
        if (this->fallVelocity > 12.0f) {
            this->fallVelocity = 12.0f;
        }
        this->rootHeight = this->rootHeight + this->fallVelocity;
        this->position.x = __fmadds(this->destination_direction.x, this->fallVelocity, this->position.x);
        this->position.z = __fmadds(this->destination_direction.z, this->fallVelocity, this->position.z);
        this->apply_trail_attack();
        return;
    case ENEMY_STATE_LEAVE:
        this->moko_hill->stop();
        break;
    default:
        return;
    }
}

#pragma pop

void TBoss1Dragon::update_wander_state(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = DRAGON_MOTION_DAMS;
        this->stateStep = 0;
        return;
    case ENEMY_STATE_UPDATE:
        this->stateStep = (this->stateStep + 1);
        if ((s32)this->stateStep > 90) {
            this->stateStep = 0;
            this->requested_action = (this->requested_action + 1);
            if ((s16)this->requested_action >= DRAGON_MOTION_COUNT) {
                this->requested_action = DRAGON_MOTION_STAND;
            }
        }
        advance_animation();
    case ENEMY_STATE_DECIDE:
    case ENEMY_STATE_LEAVE:
    case 1:
        return;
    }
}

void TBoss1Dragon::update_appearance_state(u32 reason) {
    s32 *demo = &this->demo_flag;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = DRAGON_MOTION_STAND;
        this->clearState();
        advance_animation();
        this->position.x = 0.0f;
        this->position.y = 0.0f;
        this->position.z = 0.0f;
        this->rotation.x = 0;
        this->rotation.y = 0;
        this->rotation.z = 0;
        this->height = 0.0f;
        this->heightOffset = this->defaultHeightOffset;
        this->breath_particles[0] = 0;
        switch (TBoss1Dragon::isV2Mode()) {
        case 0:
            this->stateStep = DRAGON_APPEARANCE_STEP_MOTION;
            break;
        case 1:
            this->stateStep = DRAGON_APPEARANCE_STEP_MOTION_V2;
            break;
        }
        this->action_frames = 0;
        this->impactAge = 0;
        *demo = 1;
        new TBoss1DragonDemo(tl_01, demo, 0.5f);
        this->requested_action = DRAGON_MOTION_BOSSOP;
        TWindowCtrl::suppress_all_slots();
        this->get_target_state_b();
        disable_all_bodies();
        break;
    case ENEMY_STATE_DEBUG_DECIDE:
    case ENEMY_STATE_AI_DECIDE:
        if (this->stateStep == DRAGON_APPEARANCE_STEP_DONE) {
            this->request_state_change(DRAGON_MODE_IDLE);
        }
        break;
    case ENEMY_STATE_UPDATE:
        switch (this->stateStep) {
        case DRAGON_APPEARANCE_STEP_UNUSED:
            break;
        case DRAGON_APPEARANCE_STEP_MOTION:
            advance_animation();
            if (this->test_motion_held()) {
                this->stateStep = DRAGON_APPEARANCE_STEP_DONE;
                TWindowCtrl::unsuppress_all_slots();
                this->requested_action = DRAGON_MOTION_STAND;
            }
            switch (this->action_frames) {
            case 0:
                if (this->is_passing_frame(2.0f)) {
                    play_sound_effect(0x4003A804, 0, 0, 0);
                    this->action_frames++;
                }
                break;
            case 1:
                if (this->is_passing_frame(32.0f)) {
                    play_sound_effect(0x4003AD0E, 0, 0, 0);
                }
                if (this->is_passing_frame(35.0f)) {
                    spawn_particle_effect_with_flags(&this->position, this->effectResource->particle_ids[2],
                                                     PARTICLE_FLAG_ANY_DISTANCE);
                    this->action_frames++;
                }
                break;
            case 2:
                if (this->is_passing_frame(75.0f)) {
                    play_sound_effect(0x4003AD06, 0, 0, 0);
                    this->action_frames++;
                    this->impactAge = 0;
                }
                break;
            case 3:
                if (this->frame <= 80.0f) {
                    this->impactAge++;
                    if (this->impactAge % 4 == 0) {
                        spawn_particle_effect_with_flags(&this->breath_origin, this->effectResource->particle_ids[7],
                                                         PARTICLE_FLAG_ANY_DISTANCE);
                    }
                } else {
                    this->action_frames++;
                }
                break;
            case 4:
                if (this->is_passing_frame(105.0f)) {
                    play_cue_stream_file("dradeath.adx");
                    this->action_frames++;
                    this->impactAge = 0;
                }
                break;
            case 5:
                if (this->frame < 150.0f) {
                    Angle3 rot;
                    direction_to_rotation_xz((u8 *)&this->breath_direction, &rot.x, &rot.z);
                    if (this->breath_particles[0] == 0) {
                        this->breath_particles[0] = (TParticleCtrl *)spawn_particle_effect_with_rotation(
                            &this->breath_origin, &rot, this->effectResource->particle_ids[5], 0x40);
                    } else {
                        this->breath_particles[0]->set_position(&this->breath_origin);
                        this->breath_particles[0]->set_direction(&rot);
                    }
                } else {
                    if (this->breath_particles[0] != 0) {
                        this->breath_particles[0]->queue_destruction();
                        this->breath_particles[0] = 0;
                    }
                    this->action_frames++;
                }
                break;
            }
            break;
        case DRAGON_APPEARANCE_STEP_MOTION_V2:
            advance_animation();
            if (this->test_motion_held()) {
                this->stateStep = DRAGON_APPEARANCE_STEP_DONE;
                TWindowCtrl::unsuppress_all_slots();
                this->requested_action = DRAGON_MOTION_STAND;
            }
            switch (this->action_frames) {
            case 0:
                if (this->is_passing_frame(9.0f) || this->is_passing_frame(40.0f)) {
                    play_sound_effect(0x4003A804, 0, 0, 0);
                }
                if (this->is_passing_frame(62.0f)) {
                    play_sound_effect(0x4003AD0E, 0, 0, 0);
                }
                if (this->is_passing_frame(64.0f)) {
                    play_sound_effect(0x4003A804, 0, 0, 0);
                    spawn_particle_effect_with_flags(&this->position, this->effectResource->particle_ids[2],
                                                     PARTICLE_FLAG_ANY_DISTANCE);
                    this->action_frames++;
                }
                break;
            case 1:
                if (this->is_passing_frame(92.0f)) {
                    play_sound_effect(0x4003AD06, 0, 0, 0);
                    this->action_frames++;
                    this->impactAge = 0;
                }
                break;
            case 2:
                if (this->frame <= 99.0f) {
                    this->impactAge++;
                    if (this->impactAge % 4 == 0) {
                        spawn_particle_effect_with_flags(&this->breath_origin, this->effectResource->particle_ids[7],
                                                         PARTICLE_FLAG_ANY_DISTANCE);
                    }
                } else {
                    this->action_frames++;
                }
                break;
            case 3:
                if (this->is_passing_frame(120.0f)) {
                    play_cue_stream_file("dradeath.adx");
                    this->action_frames++;
                    this->impactAge = 0;
                }
                break;
            case 4:
                if (this->frame < 155.0f) {
                    Angle3 rot;
                    direction_to_rotation_xz((u8 *)&this->breath_direction, &rot.x, &rot.z);
                    if (this->breath_particles[0] == 0) {
                        this->breath_particles[0] = (TParticleCtrl *)spawn_particle_effect_with_rotation(
                            &this->breath_origin, &rot, this->effectResource->particle_ids[5], 0x40);
                    } else {
                        this->breath_particles[0]->set_position(&this->breath_origin);
                        this->breath_particles[0]->set_direction(&rot);
                    }
                } else {
                    if (this->breath_particles[0] != 0) {
                        this->breath_particles[0]->queue_destruction();
                        this->breath_particles[0] = 0;
                    }
                    this->action_frames++;
                }
                break;
            }
            break;
        case DRAGON_APPEARANCE_STEP_MOTION_ALT_UNUSED:
            advance_animation();
            if (this->test_motion_held()) {
                this->stateStep = DRAGON_APPEARANCE_STEP_DONE;
                TWindowCtrl::unsuppress_all_slots();
                this->requested_action = DRAGON_MOTION_STAND;
            }
            switch (this->action_frames) {
            case 0:
                if (this->is_passing_frame(2.0f)) {
                    play_sound_effect(0x4003A804, 0, 0, 0);
                    this->action_frames++;
                }
                break;
            case 1:
                if (this->is_passing_frame(60.0f)) {
                    play_sound_effect(0x4003AD0E, 0, 0, 0);
                }
                if (this->is_passing_frame(63.0f)) {
                    spawn_particle_effect_with_flags(&this->position, this->effectResource->particle_ids[2],
                                                     PARTICLE_FLAG_ANY_DISTANCE);
                    spawn_particle_effect_with_flags(&this->position, 515, PARTICLE_FLAG_ANY_DISTANCE);
                    this->action_frames++;
                }
                break;
            case 2:
                if (this->is_passing_frame(75.0f)) {
                    play_sound_effect(0x4003AD06, 0, 0, 0);
                    this->action_frames++;
                    this->impactAge = 0;
                }
                break;
            case 3:
                if (this->frame > 80.0f) {
                    this->action_frames++;
                }
                break;
            case 4:
                if (this->is_passing_frame(105.0f)) {
                    play_cue_stream_file("dradeath.adx");
                    this->action_frames++;
                    this->impactAge = 0;
                }
                break;
            case 5:
                if (this->frame < 150.0f) {
                    Angle3 rot;
                    direction_to_rotation_xz((u8 *)&this->breath_direction, &rot.x, &rot.z);
                    if (this->breath_particles[0] == 0) {
                        this->breath_particles[0] = (TParticleCtrl *)spawn_particle_effect_with_rotation(
                            &this->breath_origin, &rot, this->effectResource->particle_ids[5], 0x40);
                    } else {
                        this->breath_particles[0]->set_position(&this->breath_origin);
                        this->breath_particles[0]->set_direction(&rot);
                    }
                } else {
                    if (this->breath_particles[0] != 0) {
                        this->breath_particles[0]->queue_destruction();
                        this->breath_particles[0] = 0;
                    }
                    this->action_frames++;
                }
                break;
            }
            break;
        case DRAGON_APPEARANCE_STEP_DONE:
            advance_animation();
            break;
        }
        break;
    case ENEMY_STATE_LEAVE:
        if (this->breath_particles[0] != 0) {
            this->breath_particles[0]->queue_destruction();
            this->breath_particles[0] = 0;
        }
        enable_all_bodies();
        *demo = 0;
        TWindowCtrl::unsuppress_all_slots();
        this->release_cutscene_players();
        break;
    }
}

void TBoss1Dragon::wait_for_players(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        this->requested_action = DRAGON_MOTION_STAND;
        this->stateStep = 0;
        this->position.y = 0.0f;
        this->heightOffset = (f32)(300.0f + this->defaultHeightOffset);
        this->height = (f32)(this->defaultHeightOffset + (this->heightOffset + this->position.y));
        return;
    case ENEMY_STATE_DECIDE:
        if ((s32)this->stateStep > 150) {
            transition_enemy_state((s16)(DRAGON_MODE_FALL));
        }
    case ENEMY_STATE_LEAVE:
    case 1:
        return;
    case ENEMY_STATE_UPDATE:
        if ((get_player_by_client_id(0) != NULL) || (get_player_by_client_id(1) != NULL) ||
            (get_player_by_client_id(2) != NULL) || (get_player_by_client_id(3) != NULL)) {
            this->stateStep = (this->stateStep + 1);
        }
        break;
    }
}

s32 TBoss1Dragon::is_sphere_visible(Vec *center, f32 radius) {
    Vec delta;
    f32 distance;
    VecCopy(&delta, center);
    delta.y = 0.0f;
    subtract_vector(&delta, &boss1_dragon_reference_pos_vec);
    distance = normalize_vector_xz(&delta);
    if ((distance + radius) < boss1_dragon_visibility_distance) {
        if (vec3_dot(&delta, &boss1_dragon_forward_reference_vec) >=
            (distance * (1.0f / newton_sqrtf((f32)__fmadds(distance, distance, radius * radius))))) {
            return 1;
        }
    }
    return 0;
}

s32 TBoss1Dragon::check_parts_visible(TObjCollidable *parts) {
    s32 n;
    s32 i;
    n = parts->body_count;
    for (i = 0; i < n; i++) {
        if (this->is_sphere_visible(&parts->bodies[i].center, parts->bodies[i].radius)) {
            return 1;
        }
    }
    return 0;
}

void dragon_capture_node_points(NJS_OBJECT *) {
    s32 cursor;
    Vec *point;
    if (boss1_dragon_capture_node == boss1_dragon_breath_node) {
        push_matrix();
        forward_split_screen_view_matrix();
        matrix_mult_vec_array(NULL, boss1_dragon_breath_local_points.vectors, boss1_dragon_breath_points_out, 3);
        pop_matrix();
    }
    if (boss1_dragon_capture_node == (s32)boss1_dragon_capture_node_table[boss1_dragon_capture_cursor]) {
        point = boss1_dragon_capture_points_out;
        boss1_dragon_capture_points_out = point + 1;
        forward_transform_to_view(&boss1_dragon_node_origin, point);
        cursor = boss1_dragon_capture_cursor + 1;
        boss1_dragon_capture_cursor = cursor;
        if ((cursor == 7) && !(boss1_dragon_capture_flags & 0x80)) {
            boss1_dragon_capture_cursor = 12;
            boss1_dragon_capture_points_out += 5;
        }
        if ((boss1_dragon_capture_cursor == 18) && !(boss1_dragon_capture_flags & 0x200)) {
            boss1_dragon_capture_cursor = 32;
            boss1_dragon_capture_points_out += 14;
        }
    }
    boss1_dragon_capture_node += 1;
}

void TBoss1Dragon::draw() {
    NJS_OBJECT *saved_model;

    saved_model = this->model;
    this->model = boss1_dragon_capture_model;
    set_chunk_model_node_callback(dragon_capture_node_points);
    push_matrix();
    post_translate_matrix(&this->position.x);
    translate_matrix(0, 0.0f, this->heightOffset, 0.0f);
    rotate_matrix_y(0, this->rotation.y);
    rotate_matrix_x(0, this->rotation.x);
    rotate_matrix_z(0, this->rotation.z);
    scale_matrix(0, 2.0f, 2.0f, 2.0f);
    TObjMotion::draw();
    pop_matrix();
    set_chunk_model_node_callback(NULL);
    this->model = saved_model;
}

#pragma push
#pragma opt_common_subs off

void TBoss1Dragon::render() {
    s32 view;
    NJS_OBJECT *saved_model;
    s32 i;
    RenderFadeState *ch;
    s32 visible;
    s16 state;
    TObjCollidable *ent;
    s32 hit;
    f32 dist;
    view = 0;
    if (check_demo_mode()) {
        this->render_low_detail();
        return;
    }
    if (is_split_screen()) {
        view = TCameraCtrl::get_camera_mode();
    }
    boss1_dragon_capture_node = 0;
    boss1_dragon_breath_points_out = this->breath_node_points;
    boss1_dragon_capture_cursor = 0;
    boss1_dragon_capture_points_out = this->node_positions;
    boss1_dragon_capture_flags = this->flags;
    this->update_object_view_visibility(1000.0f, 1000.0f);
    ch = &this->viewFade[view];
    if (ch->has_visible_opacity()) {
        if (is_split_screen() && this->heightOffset - this->defaultHeightOffset >= -5.0f &&
            this->mode != DRAGON_MODE_FADE) {
            push_matrix();
            post_translate_matrix(&this->position.x);
            translate_matrix(0, 0.0f, 2.0f, 0.0f);
            rotate_matrix_y(0, this->rotation.y);
            scale_matrix(0, 2.0f, 0.001f, 2.0f);
            rotate_matrix_x(0, this->rotation.x);
            rotate_matrix_z(0, this->rotation.z);
            NJS_ARGB color = dragon_boss1_render_color;
            saved_model = this->model;
            this->model = boss1_dragon_resource->models[1].model;
            saved_model_render_flags = model_render_flags;
            model_render_flags = saved_model_render_flags | 0x10;
            set_constant_material((const NJS_ARGB *)((&color)));
            TObjMotion::draw();
            model_render_flags = saved_model_render_flags;
            this->model = saved_model;
            pop_matrix();
        }
        set_texture_list(this->texlist);
        TObjEneDD::enable_model_depth_write();
        saved_model_render_flags = model_render_flags;
        set_material_alpha_compare_reference(0);
        state = this->mode;
        visible = 1;
        if (state == DRAGON_MODE_FADE) {
            ch->set_flags_and_apply_damage_color();
            visible = 0;
        } else {
            hit = 0;
            if (camera_ctrl_instance != NULL && state != DRAGON_MODE_APPEARANCE && state != DRAGON_MODE_FADE &&
                state != DRAGON_MODE_DEATH && this->phase == DRAGON_PHASE_GROUND) {
                ent = find_entity_by_id(TCameraCtrl::get_camera_target_id(-1));
                if (ent != NULL) {
                    Vec origin;
                    Vec delta;
                    Vec *points[4];
                    Vec probe;
                    VecCopy(&origin, &camera_ctrl_instance->pos);
                    origin.y = 0.0f;
                    VecCopy(&delta, &ent->position);
                    subtract_vector(&delta, &origin);
                    delta.y = 0.0f;
                    dist = normalize_vector_xz(&delta);
                    VecCopy(&boss1_dragon_reference_pos_vec, &origin);
                    VecCopy(&boss1_dragon_forward_reference_vec, &delta);
                    *&boss1_dragon_visibility_distance = dist;
                    points[0] = &this->node_positions[3];
                    points[1] = &this->node_positions[4];
                    points[2] = &this->node_positions[5];
                    points[3] = &this->node_positions[6];
                    for (i = 0; i < ARRAY_COUNT(points); i++) {
                        if (this->is_sphere_visible(points[i], 12.0f)) {
                            hit = 1;
                            break;
                        }
                    }
                    if (this->mode == DRAGON_MODE_HEAD_DOWN_ATTACK) {
                        if (hit == 0) {
                            probe.x = __fnmsubs(25.0f, sin_table_lookup(this->rotation.y), this->position.x);
                            probe.y = 0.0f;
                            probe.z = __fnmsubs(25.0f, cos_table_lookup(this->rotation.y), this->position.z);
                            hit = this->is_sphere_visible(&probe, 20.0f);
                        }
                        if (hit == 0) {
                            hit = this->check_parts_visible(this->collider->get_object(1));
                        }
                        if (hit == 0) {
                            hit = this->check_parts_visible(this->collider->get_object(2));
                        }
                    }
                }
            }
            if (hit != 0) {
                ch->fadeOut();
            } else {
                ch->restore();
            }
            ch->update();
            if (ch->isFading()) {
                ch->set_flags_and_apply_damage_color();
                visible = 0;
            }
        }
        if (visible == 0) {
            if (defer_render() != 0) {
                visible = 0;
            } else {
                visible = 1;
            }
        }
        if (visible != 0) {
            push_matrix();
            post_translate_matrix(&this->position.x);
            translate_matrix(0, 0.0f, this->heightOffset, 0.0f);
            rotate_matrix_y(0, this->rotation.y);
            rotate_matrix_x(0, this->rotation.x);
            rotate_matrix_z(0, this->rotation.z);
            scale_matrix(0, 2.0f, 2.0f, 2.0f);
            set_chunk_model_node_callback(dragon_capture_node_points);
            toggle_particle_effect();
            TObjMotion::draw();
            end_effect_render();
            set_chunk_model_node_callback(NULL);
            current_scene_light->debug_scene_light_hook();
            pop_matrix();
        }
        set_chunk_material_override_pair(NJD_FST_MASK, 0);
        set_material_alpha_compare_reference(0xBF);
        model_render_flags = saved_model_render_flags;
    } else {
        this->draw();
        this->update_object_view_visibility(1000.0f, 1000.0f);
    }
    VecCopy(&this->breath_origin, &this->breath_node_points[0]);
    VecCopy(&this->breath_direction, &this->breath_node_points[1]);
    subtract_vector(&this->breath_direction, &this->breath_origin);
    VecCopy(&this->breath_effect_position, &this->breath_node_points[2]);
    saved_model_render_flags = model_render_flags;
    model_render_flags = saved_model_render_flags | 0x400;
    this->sub_tasks.render_nodes();
    model_render_flags = saved_model_render_flags;
}

#pragma pop

void TBoss1Dragon::render_shadows() {
    NJS_OBJECT *body_model;
    s32 view;

    view = 0;
    if (!check_demo_mode()) {
        if (is_split_screen()) {
            view = TCameraCtrl::get_camera_mode();
        }
        if (this->viewFade[view].has_visible_opacity() && ((this->heightOffset - this->defaultHeightOffset) >= -5.0f) &&
            ((s16)this->mode != DRAGON_MODE_FADE)) {
            push_matrix();
            post_translate_matrix(&this->position.x);
            rotate_matrix_y(0, (int)(this->rotation.y));
            scale_matrix(0, 2.0f, 2.0f, 2.0f);
            rotate_matrix_x(0, this->rotation.x);
            rotate_matrix_z(0, (int)(this->rotation.z));
            body_model = this->model;
            this->model = boss1_dragon_resource->models[1].model;
            TObjMotion::draw();
            this->model = body_model;
            pop_matrix();
        }
    }
}

int TBoss1Dragon::run_demo_task() {
    return this->get_target_info();
}

void TBoss1Dragon::render_low_detail() {
    NJS_MOTION *m;
    s32 i;
    f32 frame;

    if (this->update_object_view_visibility(400.0f, 20.0f) == 0) {
        return;
    }
    set_texture_list(this->texlist);
    push_matrix();
    post_translate_matrix(&this->position.x);
    rotate_matrix_y(0, this->rotation.y);
    push_matrix();
    scale_matrix(0, 8.0f, 2.0f, 8.0f);
    pop_matrix();
    scale_matrix(0, 2.0f, 2.0f, 2.0f);
    model_render_flags &= ~0x400;
    i = (s32)this->parameters[0];
    if (i < 0) {
        i = 0;
    } else if (i >= 27) {
        i = 26;
    }
    m = motion_list[action_table[i].motion].motion;
    frame = this->parameters[1];
    if (frame < 0.0f) {
        frame = 0.0f;
    } else {
        if (frame > (m->nbFrame - 1)) {
            frame = (f32)m->nbFrame;
        }
    }
    draw_model_motion(this->model, m, frame);
    current_scene_light->debug_scene_light_hook();
    pop_matrix();
}

s32 TBoss1Dragon::isV2Mode() {
    return TObjEneDD::check_v2_mode() ? 1 : 0;
}

void copy_xyz(void *dst, void *src) {
    u32 *src_u32 = (u32 *)src;
    u32 *dst_u32 = (u32 *)dst;
    dst_u32[0] = src_u32[0];
    dst_u32[1] = src_u32[1];
    dst_u32[2] = src_u32[2];
}
