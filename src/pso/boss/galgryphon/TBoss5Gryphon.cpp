#include "pso/system/SubtractiveRng.h"
#include "pso/object/base/ActorFlags.h"
#include <ginja/FloatRound.h>
#include "pso/system/memory.h"
#include "pso/system/SoundEffect.h"
#include "pso/enemy/EnemyRtIndex.h"
#include "pso/system/EnemyBmlResource.h"
#include "pso/system/BmlAccessors.h"
#include "pso/boss/galgryphon/Boss5GryphonBehavior.h"
#define TOBJECT_OUT_OF_LINE_HELPERS
#include "pso/boss/DragonAttackParams.h"
#include "pso/enemy/AttackTargetHistory.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include "pso/system/NinjaTypes.h"
#include <ginja/ChunkModelNodeCallback.h>
#include <ginja/ChunkModelDraw.h>
#include "pso/render/ScreenSpriteDraw.h"
#include "pso/system/vector.h"
#include "pso/enemy/EnemyStateEvent.h"
#include "pso/render/MaterialColorFade.h"
#include "types.h"
#include "pso/camera/CameraHelpers.h"
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjChara.h"
#include "pso/boss/goldragon/TBoss8Dragon.h"
#include "pso/boss/goldragon/DragonAttackRange.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/system/GameModeQueries.h"
#include "pso/boss/galgryphon/TBoss5Gryphon.h"
#include "pso/boss/galgryphon/TBoss5GryphonSnarl.h"
#include "pso/boss/galgryphon/TBoss5GryphonDemo.h"
#include "pso/system/PadRumble.h"
#include <ginja/MatrixReflect.h>
#include "pso/system/SoundEffect.h"
#include "pso/player/PlayerCommands.h"
#include <ginja/MatrixOps.h>
#include <ginja/AngleLookup.h>
#include <stdlib.h>
#include "pso/render/render_util.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixVector.h>
#include "pso/system/task/TObject.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include <stddef.h>
#include "pso/boss/galgryphon/TObjBoss5Ctrl.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/player/PlayerStats.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/darkfalz/TBoss4DarkFalz.h"
#include "pso/boss/darkfalz/TBoss4Type2.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/enemy/shinowa/TObjEneMe3ShinowaReal.h"
#include "pso/enemy/berura/TObjEneRe7Berura.h"
#include "pso/render/RenderFadeState.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/hud/TNowLoading.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include <ginja/TextureState.h>
#include "pso/boss/galgryphon/Boss5GryphonActionScripts.h"
#include "pso/boss/goldragon/BossAssetVariant.h"
#include "pso/boss/galgryphon/TBoss5GryphonShockWave.h"
#include "pso/boss/galgryphon/TBoss5GryphonTornado.h"
#include "pso/network/TLobby.h"
#include "pso/network/TGameProtocol.h"
#include "pso/render/psoLoadTexture.h"
#include "pso/render/GinjaTexture.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/system/byteswap.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/network/protocol/subcmd_6x.h"
#include "pso/map/CsnGroundQuery.h"
#include "pso/object/TObjControl.h"
#include "pso/boss/galgryphon/TBoss5GryphonLightningEff.h"
#include <ginja/MaterialAlphaCompare.h>
#include <ginja/ChunkMaterialState.h>
#include "pso/boss/galgryphon/TBoss5GryphonColli.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/object/ambient/TObjLight.h"
#include "pso/boss/galgryphon/TBoss5GryphonLightningHorn.h"
#include "pso/boss/galgryphon/TBoss5GryphonLightningWing.h"
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off
#include "pso/audio/SoundRequests.h"
#include "pso/audio/MusicControl.h"
#include "pso/object/base/ActorCollision.h"
#include <ginja/DebugFont.h>
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixStack.h>
#include "pso/render/model_render_state.h"
#include <ginja/GinjaTextureMatrices.h>
#include "pso/system/task/TMainTask.h"
#include "pso/player/PlayerSlots.h"
#include "pso/quest/QuestStoryFlags.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/enemy/BattleParamTables.h"
#include "AngleUnits.h"
#include "ArrayCount.h"
const char *bm_modelparticle_gryphon_model_names[4] = {
    "boss_rock.gj",
    "fe_obj001_iwaware_01.gj",
    "fe_obj001_iwaware_02.gj",
    NULL,
};
const char *bm_modelparticle_gryphon_motion_names[2] = {
    "boss_rock.njm",
    NULL,
};
// Resource descriptor passed to load_enemy_bml_resource for boss5_gryphon_bml_resource.
BmlResourceDescriptor boss5_gryphon_bml_desc = {
    "bm_modelparticle_gryphon.bml", bm_modelparticle_gryphon_model_names, bm_modelparticle_gryphon_motion_names, 3, 1,
};
// Ids resolved into boss5_gryphon_attack_params / boss5_gryphon_behavior_params by the resource loader.
s32 boss5_gryphon_attack_param_ids[5] = { 30, 31, 32, 33, 34 };
s32 boss5_gryphon_behavior_param_ids[3] = { 30, 31, 32 };
s32 boss5_gryphon_base_stat_indices[3] = { 0, 0, 0 };
s32 boss5_gryphon_attack_stat_indices[3] = { 0, 1, 2 };
s32 boss5_gryphon_resistance_stat_indices[3] = { 0, 0, 0 };
EnemyMoveParams boss5_gryphon_movement_params = { 225.0f, 0.0f, 0x600 };
// clang-format off
CollisionBody boss5_gryphon_collision_body_parts[10] = {
    { { 0.0f, 0.0f, 0.0f }, 10.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 10.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 10.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 10.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 10.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 10.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 15.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 15.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 15.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 15.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on
extern const Vec boss5_gryphon_arena_center = { 0.0f, 0.0f, 0.0f };
extern const DragonAttackParams boss5_gryphon_params_b = { 0, 0.0f, 30.0f, { 7.0f, 1 } };
extern const s32 boss5_gryphon_effect_ids[9] = { 544, 545, 546, 514, 512, 519, 547, 548, 549 };
extern const s32 boss5_gryphon_bone_capture_node_indices[16] = {
    4, 11, 27, 43, 46, 47, 48, 66, 69, 70, 71, 95, 128, 144, 159, 999,
};
const char *bm_boss5_gryphon_model_names[5] = {
    "boss5_s_body.nj", "boss5_ss_body.nj", "lo_boss5_s_body.nj", "lo_boss5_ss_body.nj", NULL,
};
const char *bm_boss5_gryphon_motion_names[28] = {
    "fly_boss5_s_body.njm",     "hoe_boss5_s_body.njm",    "kakuin_boss5_s_body.njm",   "kakuland_boss5_s_body.njm",
    "kakuout_boss5_s_body.njm", "kaku_boss5_s_body.njm",   "land_boss5_s_body.njm",     "op_boss5_s_body.njm",
    "shot_boss5_s_body.njm",    "stand_boss5_s_body.njm",  "takeoff_boss5_s_body.njm",  "walk_boss5_s_body.njm",
    "huseout_boss5_s_body.njm", "houko_boss5_s_body.njm",  "huse_boss5_s_body.njm",     "husein_boss5_s_body.njm",
    "dead_boss5_s_body.njm",    "kiri_boss5_s_body.njm",   "kiriland_boss5_s_body.njm", "kirin_boss5_s_body.njm",
    "kiriout_boss5_s_body.njm", "run_boss5_s_body.njm",    "runin_boss5_s_body.njm",    "runout_boss5_s_body.njm",
    "tuno_boss5_s_body.njm",    "tunoin_boss5_s_body.njm", "tunout_boss5_s_body.njm",   NULL,
};
// Resource descriptor passed to load_enemy_bml_resource for boss5_gryphon_body_bml_resource.
BmlResourceDescriptor boss5_gryphon_body_bml_desc = {
    "bm_boss5_gryphon.bml", bm_boss5_gryphon_model_names, bm_boss5_gryphon_motion_names, 4, 27,
};
extern const char boss5_gryphon_type_name[] = "TBoss5Gryphon";
extern const s32 gryphon_part_attack_index_table[4] = { 1, 2, 12, 13 };
extern const DragonAttackParams gryphon_part_attack_params = { 0, 10.0f, 15.0f, { 8.0f, 1 } };
extern const DragonAttackParams gryphon_collider_desc = { 0, 0.0f, 80.0f, { 0.0f, 1 } };
extern const f32 gryphon_effect_scale_table[5] = { 20.0f, 30.0f, 50.0f, 30.0f, 20.0f };
extern const DragonAttackParams gryphon_effect_param_block = { 0, 0.0f, 0.0f, { 7.0f, 1 } };
extern const DragonAttackParams boss8_dragon_attack_params = { 0, 0.0f, 0.0f, { 7.0f, 1 } };
extern const DragonAttackParams gryphon_run_body_attack_params = { 0, 10.0f, 35.0f, { 10.0f, 1 } };
extern const DragonAttackParams gryphon_ground_contact_attack_params = { 0, 10.0f, 5.0f, { 10.0f, 1 } };
extern const DragonAttackParams gryphon_shockwave_hit_params = { 0, 10.0f, 15.0f, { 10.0f, 1 } };
extern const DragonAttackParams gryphon_tornado_hit_params = { 0, 10.0f, 15.0f, { 10.0f, 1 } };
extern const DragonAttackParams gryphon_snarl_hit_params = { 0, 10.0f, 10.0f, { 10.0f, 1 } };
extern const DragonAttackParams gryphon_lightning_hit_params = { 3, 10.0f, 10.0f, { 20.0f, 1 } };
// update_death_state's leave position and update_demo_state's start pose.
extern const Vec boss5_gryphon_death_position = { 0.0f, 2.0f, 0.0f };
extern const Vec boss5_gryphon_demo_position = { 23.0f, 180.0f, 991.0f };
extern const s32 boss5_gryphon_demo_rotation[3] = { -2928, 36734, 0 };
extern const Vec boss5_gryphon_waypoint_vecs[2] = { { 27.0f, 0.0f, 175.0f }, { 153.0f, 437.0f, 1347.0f } };
extern const f32 boss5_gryphon_scale_x_table[GAL_GRYPHON_FLIGHT_MODE_COUNT] = { 0.3f, 0.75f, 0.75f, 0.0f };
extern const f32 boss5_gryphon_scale_y_table[GAL_GRYPHON_FLIGHT_MODE_COUNT] = { 0.0f, 0.75f, 0.75f, 0.0f };
extern const f32 gryphon_velocity_scale_z_table[GAL_GRYPHON_FLIGHT_MODE_COUNT] = { 0.0f, 0.75f, 0.75f, 0.0f };
extern const f32 gryphon_action_probability_table_a[9] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.2f, 0.3f, 0.4f, 0.5f, 0.6f };
const f32 gryphon_action_probability_table_b[9] = { 0.0f, 0.0f, 0.1f, 0.2f, 0.2f, 0.3f, 0.4f, 0.4f, 0.5f };
const s32 gryphon_bone_copy_index_table[10] = { 0, 1, 2, 12, 13, 11, 3, 5, 7, 9 };
const s32 boss5_gryphon_point_index_table[5] = { 1, 2, 12, 13, 0 };
AttackParams *boss5_gryphon_attack_params[5];
Boss5GryphonParams *boss5_gryphon_behavior_params[3];
Vec boss5_gryphon_bone_capture_origin;
Vec boss5_gryphon_camera_pos_vec;
u8 boss5_gryphon_direction_vec[16]; // a Vec; the split end counts the 4 bytes of .bss alignment after it
// Set up by this file's static initializer (the last function in the object): 3x and 2x the enemies'
// per-frame gravity (TObjEneDD's -0.1f), the pair TBoss1Dragon names lift and gravity accel.
f32 boss5_gryphon_lift_accel = gryphon_three * enemy_gravity_accel;
f32 boss5_gryphon_gravity_accel = 2.0f * enemy_gravity_accel;
player_stats *boss5_gryphon_base_params[1];
ActorParamBlock *boss5_gryphon_resistance_params[1];
BmlResource *boss5_gryphon_body_bml_resource;
BmlResource *boss5_gryphon_bml_resource;
NJS_TEXLIST *boss5_gryphon_texture_list;
s32 boss5_gryphon_render_node_index;
s32 boss5_gryphon_bone_capture_index;
Vec *boss5_gryphon_bone_capture_output; // draw_body points it at bone_positions
s32 boss5_gryphon_render_flags;
TBoss5Gryphon *boss5_gryphon_instance;
f32 boss5_gryphon_camera_player_distance; // blocks_camera_view: camera to player, xz
extern "C" {
TObjMotionAction boss5_gryphon_action_table[GAL_GRYPHON_MOTION_COUNT] = {
    { MOTION_MODE_LOOP, 0, 9, 0.8f, 0 },
    { MOTION_MODE_LOOP, 0, 11, 0.5f, 0 },
    { MOTION_MODE_ONCE, 0, 1, 0.43f, 0 },
    { MOTION_MODE_ONCE, 0, 10, 0.5f, 0 },
    { MOTION_MODE_LOOP, 0, 0, 0.77f, 0 },
    { MOTION_MODE_ONCE, 0, 6, 0.48f, 0 },
    { MOTION_MODE_CHAIN, GAL_GRYPHON_MOTION_KAKU, 2, 0.7f, GAL_GRYPHON_MOTION_KAKUIN },
    { MOTION_MODE_LOOP, 0, 5, 0.9f, GAL_GRYPHON_MOTION_KAKU },
    { MOTION_MODE_ONCE, 0, 4, 0.57f, 0 },
    { MOTION_MODE_ONCE, 0, 3, 0.7f, 0 },
    { MOTION_MODE_CHAIN, GAL_GRYPHON_MOTION_RUN, 22, 1.0f, GAL_GRYPHON_MOTION_RUNIN },
    { MOTION_MODE_LOOP, 0, 21, 1.0f, GAL_GRYPHON_MOTION_RUN },
    { MOTION_MODE_ONCE, 0, 23, 1.0f, 0 },
    { MOTION_MODE_CHAIN, GAL_GRYPHON_MOTION_HUSE, 15, 0.4f, GAL_GRYPHON_MOTION_HUSEIN },
    { MOTION_MODE_LOOP, 0, 14, 0.35f, GAL_GRYPHON_MOTION_HUSE },
    { MOTION_MODE_ONCE, 0, 12, 0.4f, 0 },
    { MOTION_MODE_CHAIN, GAL_GRYPHON_MOTION_TUNO, 25, 0.75f, GAL_GRYPHON_MOTION_TUNOIN },
    { MOTION_MODE_LOOP, 0, 24, 0.35f, GAL_GRYPHON_MOTION_TUNO },
    { MOTION_MODE_ONCE, 0, 26, 0.6f, 0 },
    { MOTION_MODE_CHAIN, GAL_GRYPHON_MOTION_KIRI, 19, 0.5f, GAL_GRYPHON_MOTION_KIRIN },
    { MOTION_MODE_LOOP, 0, 17, 1.0f, GAL_GRYPHON_MOTION_KIRI },
    { MOTION_MODE_ONCE, 0, 20, 0.5f, GAL_GRYPHON_MOTION_KIRIOUT },
    { MOTION_MODE_ONCE, 0, 18, 0.4f, GAL_GRYPHON_MOTION_KIRILAND },
    { MOTION_MODE_ONCE, 0, 13, 0.35f, 0 },
    { MOTION_MODE_ONCE, 0, 8, 0.65f, 0 },
    { MOTION_MODE_ONCE, 0, 7, 1.0f, ACTION_NO_BLEND_IN },
    { MOTION_MODE_ONCE, 0, 16, 0.5f, 0 },
};
Vec boss5_gryphon_follow_camera_target_offset = { 0.0f, 19.8f, -5.0f };
Vec boss5_gryphon_follow_camera_eye_offset = { 0.0f, 25.43f, 45.42f };
extern CurvePathPoint boss5_gryphon_landing_bezier_points[4];
extern CurvePathPoint boss5_gryphon_descend_bezier_points[4];
extern Vec gryphon_left_horn_lightning_offset;
extern Vec gryphon_right_horn_lightning_offset;
extern Vec gryphon_particle_enable_pos;
extern Vec gryphon_particle_position_vec;
typedef void (TBoss5Gryphon::*StateAction)(int);
}
const f32 gryphon_max_floor_height = 6.0f;
#pragma push
#pragma inline on
extern "C" {
static inline StateAction *dispatch_state_actions() {
    static StateAction actions[GAL_GRYPHON_MODE_COUNT] = {
        (StateAction)&TBoss5Gryphon::state_action_noop,
        (StateAction)&TBoss5Gryphon::update_idle_state,
        (StateAction)&TBoss5Gryphon::update_ground_pursuit,
        (StateAction)&TBoss5Gryphon::wait_for_players,
        (StateAction)&TBoss5Gryphon::update_demo_state,
        (StateAction)&TBoss5Gryphon::update_death_state,
        (StateAction)&TBoss5Gryphon::update_ground_takeoff,
        (StateAction)&TBoss5Gryphon::update_shockwave_attack,
        (StateAction)&TBoss5Gryphon::update_turning_flight,
        (StateAction)&TBoss5Gryphon::circle_arena,
        (StateAction)&TBoss5Gryphon::move_to_motion_destination,
        (StateAction)&TBoss5Gryphon::update_landing_attack,
        (StateAction)&TBoss5Gryphon::update_glide_in,
        (StateAction)&TBoss5Gryphon::update_low_flight_straight,
        (StateAction)&TBoss5Gryphon::update_low_flight_circle,
        (StateAction)&TBoss5Gryphon::update_bezier_descent,
        (StateAction)&TBoss5Gryphon::update_dive_motion,
        (StateAction)&TBoss5Gryphon::update_spiral_in,
        (StateAction)&TBoss5Gryphon::handle_descend_state,
        (StateAction)&TBoss5Gryphon::handle_takeoff_state,
        (StateAction)&TBoss5Gryphon::update_run_in,
        (StateAction)&TBoss5Gryphon::state_move,
        (StateAction)&TBoss5Gryphon::update_run_out,
        (StateAction)&TBoss5Gryphon::update_crouch_in,
        (StateAction)&TBoss5Gryphon::update_crouch,
        (StateAction)&TBoss5Gryphon::update_crouch_out,
        (StateAction)&TBoss5Gryphon::update_horn_in,
        (StateAction)&TBoss5Gryphon::update_ground_lightning_attack,
        (StateAction)&TBoss5Gryphon::update_horn_out,
        (StateAction)&TBoss5Gryphon::update_offscreen_climb,
        (StateAction)&TBoss5Gryphon::update_offscreen_dive,
        (StateAction)&TBoss5Gryphon::update_roar_state,
        (StateAction)&TBoss5Gryphon::update_howl_state,
        (StateAction)&TBoss5Gryphon::update_mode_idle,
        (StateAction)&TBoss5Gryphon::handle_message,
    };
    return actions;
}
}
#pragma pop
extern "C" {
CurvePathPoint boss5_gryphon_landing_bezier_points[4] = {
    { { 0.0f, 67.0f, 0.0f }, 0.0f },
    { { 0.0f, 107.0f, 0.0f }, 0.0f },
    { { 0.0f, 147.0f, 0.0f }, 0.0f },
    { { 0.0f, 65.0f, 0.0f }, 0.0f },
};
CurvePathPoint boss5_gryphon_descend_bezier_points[4] = {
    { { 0.0f, 67.0f, 0.0f }, 0.0f },
    { { 0.0f, 157.0f, 0.0f }, 0.0f },
    { { 0.0f, 307.0f, 0.0f }, 0.0f },
    { { 0.0f, 65.0f, 0.0f }, 0.0f },
};
Vec gryphon_left_horn_lightning_offset = { -25.0f, 0.0f, 69.0f };
Vec gryphon_right_horn_lightning_offset = { 19.0f, 0.0f, 69.0f };
typedef void (TBoss5Gryphon::*ScriptAction)(Boss5GryphonMotionEntry *, Boss5GryphonActionStep *);
}
#pragma push
#pragma inline on
extern "C" {
static inline ScriptAction *script_step_actions() {
    static ScriptAction actions[GAL_GRYPHON_MODE_COUNT] = {
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        (ScriptAction)&TBoss5Gryphon::calc_product_and_ratio,
        (ScriptAction)&TBoss5Gryphon::calc_params,
        (ScriptAction)&TBoss5Gryphon::calc_move_params,
        0,
        0,
        0,
        (ScriptAction)&TBoss5Gryphon::calc_attack_params,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        (ScriptAction)&TBoss5Gryphon::set_random_param,
        0,
        0,
        (ScriptAction)&TBoss5Gryphon::set_random_param,
        0,
        0,
        0,
        0,
    };
    return actions;
}
}
#pragma pop
extern "C" {
Vec gryphon_particle_enable_pos = { 0.0f, -10000.0f, 0.0f };
Vec gryphon_particle_position_vec = { 0.0f, -10000.0f, 0.0f };
}

inline s32 TBoss5Gryphon::angle_to_move_target() {
    Boss5GryphonMoveArgs *move = &this->motion->args.move;
    f32 initial_dx = move->x;
    f32 initial_dz = move->z - this->position.z;
    initial_dx -= this->position.x;
    return (s32)(RADIANS_TO_ANGLE * atan2_float(initial_dx, initial_dz));
}

extern "C" {
// Ids resolved into boss5_gryphon_base_params / boss5_gryphon_resistance_params by the resource loader.
s32 boss5_gryphon_base_param_ids[1] = { 30 };
s32 boss5_gryphon_resistance_param_ids[1] = { 30 };
const char *boss5_gryphon_type_name_pointer = boss5_gryphon_type_name;
}

void attach_particle_model(TParticleCtrl *particle, NJS_OBJECT *model, NJS_TEXLIST *texlist, NJS_MOTION *motion,
                           s32 loop, f32 frame) {
    particle->model = model;
    particle->texlist = texlist;
    particle->motion = motion;
    particle->emit_flags |= 0x200;
    particle->motion_frame = frame;
    if (loop != 0) {
        particle->emit_flags |= 0x400;
    }
}

void TObjMotion::disable_motion_blend() {
    motion_flags &= ~MOTION_BLENDING;
    motion_flags |= MOTION_NO_BLEND;
}

void G_GalGryphonBossActions_6x9F::init() {
    header.subcommand = SUBCMD_6x9F_GAL_GRYPHON_BOSS_ACTIONS;
    header.size = 4;
}

void G_GalGryphonBossActions_6x9F::bswap() {
    header.bswap();
    bswap_32(&target_id);
    bswap_32((u32 *)&x);
    bswap_32((u32 *)&z);
}

void G_GalGryphonBossActions_6x9F::send() {
    bswap();
    send_subcommand(this);
}

void Boss5GryphonMotionEntry::bswap() {
    s32 i;
    bswap_16((u16 *)&state);
    bswap_16((u16 *)&timer);
    for (i = 0; i < ARRAY_COUNT(args.words); i++) {
        bswap_32(&args.words[i]);
    }
}

void G_GalGryphonBossActions_6xA0::bswap() {
    header.bswap();
    motion.bswap();
    bswap_32((u32 *)&pos.x);
    bswap_32((u32 *)&pos.y);
    bswap_32((u32 *)&pos.z);
    bswap_32((u32 *)&angle_y);
}

void G_GalGryphonBossActions_6xA0::send() {
    bswap();
    send_subcommand(this);
}

void G_GalGryphonBossActions_6xA0::init() {
    header.subcommand = SUBCMD_6xA0_GAL_GRYPHON_BOSS_ACTIONS;
    header.size = 10;
}

void TBoss5Gryphon::clear_harmful_statuses() {}

void TBoss5Gryphon::apply_shock_status() {}

void TBoss5Gryphon::apply_movement_ailment(CollisionBody *) {}

void TBoss5Gryphon::apply_confusion_status() {}

void TBoss5Gryphon::apply_slow_status() {}

void TBoss5Gryphon::apply_paralysis() {}

void TBoss5Gryphon::apply_poison_status() {}

TBoss5Gryphon *TBoss5Gryphon::get_instance() {
    return boss5_gryphon_instance;
}

const Vec *get_arena_center(void) {
    return &boss5_gryphon_arena_center;
}

void get_gryphon_follow_camera_offsets(Vec *target_offset, Vec *eye_offset) {
    if (boss5_gryphon_instance == NULL) {
        VecCopy(target_offset, &boss5_gryphon_follow_camera_target_offset);
        VecCopy(eye_offset, &boss5_gryphon_follow_camera_eye_offset);
        return;
    }
    boss5_gryphon_instance->fill_follow_camera_params(target_offset, eye_offset);
}

void TBoss5Gryphon::fill_follow_camera_params(Vec *target_offset, Vec *eye_offset) {
    target_offset->x = 0.0f;
    eye_offset->x = 0.0f;
    switch (this->flight_mode) {
    default:
    case GAL_GRYPHON_FLIGHT_MODE_LOW_FLIGHT:
    case GAL_GRYPHON_FLIGHT_MODE_GROUND:
        target_offset->y = boss5_gryphon_behavior_params[0]->camera[0];
        target_offset->z = boss5_gryphon_behavior_params[0]->camera[1];
        eye_offset->y = boss5_gryphon_behavior_params[0]->camera[2];
        eye_offset->z = boss5_gryphon_behavior_params[0]->camera[3];
        return;
    case GAL_GRYPHON_FLIGHT_MODE_FLIGHT:
        target_offset->y = boss5_gryphon_behavior_params[0]->camera[4];
        target_offset->z = boss5_gryphon_behavior_params[0]->camera[5];
        eye_offset->y = boss5_gryphon_behavior_params[1]->camera[0];
        eye_offset->z = boss5_gryphon_behavior_params[1]->camera[1];
        return;
    case GAL_GRYPHON_FLIGHT_MODE_OFFSCREEN:
        target_offset->y = boss5_gryphon_behavior_params[1]->camera[2];
        target_offset->z = boss5_gryphon_behavior_params[1]->camera[3];
        eye_offset->y = boss5_gryphon_behavior_params[1]->camera[4];
        eye_offset->z = boss5_gryphon_behavior_params[1]->camera[5];
        return;
    }
}

// Inferred: TBoss5Gryphon's resource loader (paired with TBoss5Gryphon::cleanup in the boss resource table).
void load_boss5_gryphon_resources(void) {
    switch (get_boss_asset_variant()) {
    case 0:
        boss5_gryphon_body_bml_resource = load_enemy_bml_resource(&boss5_gryphon_body_bml_desc);
        boss5_gryphon_bml_resource = load_enemy_bml_resource(&boss5_gryphon_bml_desc);
        boss5_gryphon_texture_list = LoadPvmFileTls("modelparticle_gryphon.gvm");
        break;
    }
    boss5_gryphon_render_node_index = 0;
    boss5_gryphon_bone_capture_origin.x = 0.0f;
    boss5_gryphon_bone_capture_origin.y = 0.0f;
    boss5_gryphon_bone_capture_origin.z = 0.0f;
    boss5_gryphon_bone_capture_index = 0;
    boss5_gryphon_bone_capture_output = 0;
    boss5_gryphon_render_flags = 0;
    boss5_gryphon_instance = NULL;
    for (s32 i = 0; i < 1; i++) {
        boss5_gryphon_base_params[i] = register_boss(boss5_gryphon_base_param_ids[i]);
    }
    for (s32 i = 0; i < ARRAY_COUNT(boss5_gryphon_attack_params); i++) {
        boss5_gryphon_attack_params[i] = dispatch_shared_handler_b(boss5_gryphon_attack_param_ids[i]);
    }
    for (s32 i = 0; i < 1; i++) {
        boss5_gryphon_resistance_params[i] = register_object(boss5_gryphon_resistance_param_ids[i]);
    }
    for (s32 i = 0; i < ARRAY_COUNT(boss5_gryphon_behavior_params); i++) {
        boss5_gryphon_behavior_params[i] =
            (Boss5GryphonParams *)dispatch_shared_handler_a(boss5_gryphon_behavior_param_ids[i]);
    }
    TWindowCtrl::suppress_all_slots();
    TBoss5GryphonShockWave::select_particle_table();
    TBoss5GryphonTornado::select_particle_table();
    TBoss5GryphonSnarl::select_effect_table();
    TBoss5GryphonLightningEff::load_texture();
}

void *TBoss5Gryphon::create(EnemyPlacement *data) {
    return new TBoss5Gryphon(tl_04, data);
}

void TBoss5Gryphon::cleanup() {
    TBoss5GryphonLightningEff::release_texture();
    TBoss5GryphonSnarl::release_effect_table();
    TBoss5GryphonTornado::release_particle_table();
    TBoss5GryphonShockWave::release_particle_table();
    if (boss5_gryphon_texture_list != NULL) {
        release_texture_list(boss5_gryphon_texture_list);
        safe_free(boss5_gryphon_texture_list);
        boss5_gryphon_texture_list = NULL;
    }
    if (boss5_gryphon_bml_resource != NULL) {
        delete boss5_gryphon_bml_resource;
        boss5_gryphon_bml_resource = NULL;
    }
    if (boss5_gryphon_body_bml_resource != NULL) {
        delete boss5_gryphon_body_bml_resource;
        boss5_gryphon_body_bml_resource = NULL;
    }
}

TBoss5Gryphon::TBoss5Gryphon(TObject *parent, EnemyPlacement *data) : TObjEneDD_ST(parent), sub_tasks(NULL) {
    EnemyStateRecord record;
    s32 i;

    this->m_name = boss5_gryphon_type_name_pointer;
    if (boss5_gryphon_instance == NULL) {
        boss5_gryphon_instance = this;
    }
    this->invoke_initialization_hook(data);
    this->flags = 0;
    if (this->exchange_object_state(&record, 1) != 0 &&
        (record.flags & ENEMY_STATE_BOSS_DEFEATED) == ENEMY_STATE_BOSS_DEFEATED) {
        this->flags |= GAL_GRYPHON_FLAG_ALREADY_BEATEN;
    }
    this->init_position_vectors();
    if (is_split_screen()) {
        this->model = boss5_gryphon_body_bml_resource->models[2].model;
    } else {
        this->model = boss5_gryphon_body_bml_resource->models[0].model;
    }
    this->texlist = boss5_gryphon_body_bml_resource->models[0].texlist;
    this->init_model(boss5_gryphon_collision_body_parts, ARRAY_COUNT(boss5_gryphon_collision_body_parts));
    this->motion_flags = 0;
    this->set_action_table(boss5_gryphon_action_table);
    this->set_motion_list(boss5_gryphon_body_bml_resource->motions);
    this->requested_action = GAL_GRYPHON_MOTION_STAND;
    this->set_animation(this->requested_action);
    this->set_requested_action(this->requested_action);
    this->reset_hp(boss5_gryphon_base_params[boss5_gryphon_base_stat_indices[0]],
                   boss5_gryphon_attack_params[boss5_gryphon_attack_stat_indices[0]],
                   boss5_gryphon_resistance_params[boss5_gryphon_resistance_stat_indices[0]]);
    this->add_altered_beast_attribute();
    this->movementParameters = &boss5_gryphon_movement_params;
    this->initialize_enemy_state(RT_INDEX_GAL_GRYPHON);
    this->wall_reach = 20.0f;
    this->set_target_destination(&boss5_gryphon_arena_center);
    this->enemy_init_acquire_period(10);
    this->enemy_init_validate_period(10);
    this->move_velocity.x = 0.0f;
    this->move_velocity.y = 0.0f;
    this->move_velocity.z = 0.0f;
    this->turn_velocity = 0;
    this->position_correction.x = 0.0f;
    this->position_correction.y = 0.0f;
    this->position_correction.z = 0.0f;
    for (i = 0; i < 2; i++) {
        this->motions[i].init();
    }
    this->motion = this->motions;
    this->flight_mode = GAL_GRYPHON_FLIGHT_MODE_GROUND;
    for (i = 0; i < ARRAY_COUNT(this->bone_positions); i++) {
        VecCopy(&this->bone_positions[i], &this->position);
    }
    for (i = 0; i < ARRAY_COUNT(this->body_points); i++) {
        VecCopy(&this->body_points[i], &this->position);
    }
    for (i = 0; i < ARRAY_COUNT(this->parts); i++) {
        this->parts[i] = 0;
    }
    this->script_entry = 0;
    this->action_scripts = boss5_gryphon_action_scripts;
    VecCopy(&this->sound_origin, &this->position);
    VecCopy(&this->last_body_center, &this->position);
    stat_block->proportions = gryphon_ten;
    this->attack_history = new AreaAttackHistory(4);
    this->collider = new TBoss5GryphonColli(&this->sub_tasks);
    for (i = 0; i < ARRAY_COUNT(this->renderFadeStates); i++) {
        this->renderFadeStates[i].activate_and_dispatch();
    }
    switch (get_boss_asset_variant()) {
    case 0:
        this->effect_ids = boss5_gryphon_effect_ids;
        break;
    }
    this->work.step = 0;
    this->work.timer = 0;
    this->work.substep = 0;
    this->work.demo_flag = 0;
    this->work.target_angle = 0;
    this->work.pad_14 = 0;
    this->work.fall_speed = 0.0f;
    this->work.pad_1C[0] = 0.0f;
    this->work.pad_1C[1] = 0.0f;
    this->work.pad_1C[2] = 0.0f;
    this->work.pad_1C[3] = 0.0f;
    this->work.pad_1C[4] = 0.0f;
    this->work.pad_1C[5] = 0.0f;
    this->work.pad_1C[6] = 0.0f;
    this->work.pad_1C[7] = 0.0f;
    this->work.pad_1C[8] = 0.0f;
    this->work.pad_1C[9] = 0.0f;
    this->pad_720 = 0;
    this->particles[0] = NULL;
    this->particles[1] = NULL;
    this->particles[2] = NULL;
    this->mode = GAL_GRYPHON_MODE_NONE;
    if (is_online()) {
        if (this->is_local_floor_leader()) {
            this->run_mode = BOSS_RUN_MODE_OWNER;
        } else {
            this->run_mode = BOSS_RUN_MODE_FOLLOWER;
        }
    } else {
        this->run_mode = BOSS_RUN_MODE_OWNER;
    }
    this->mode = GAL_GRYPHON_MODE_DEMO;
    if (!(this->flags & GAL_GRYPHON_FLAG_ALREADY_BEATEN)) {
        this->dispatch_action(this->mode, ENEMY_STATE_ENTER);
    }
    this->run_mode_changed = 0;
}

TBoss5Gryphon::~TBoss5Gryphon() {
    s32 i;
    for (i = ARRAY_COUNT(this->parts) - 1; i >= 0; i--) {
        if (this->parts[i] != 0) {
            this->parts[i]->queue_destruction();
            this->parts[i] = 0;
        }
    }
    if (this->collider != 0) {
        delete this->collider;
        this->collider = 0;
    }
    if (this->attack_history != 0) {
        delete this->attack_history;
        this->attack_history = 0;
    }
    free_collision_body_parts(this);
    if (boss5_gryphon_instance == this) {
        boss5_gryphon_instance = 0;
    }
}

void TBoss5Gryphon::run_task() {
    boss_run_mode run_mode;
    s32 teammate_state;
    s32 i;
    if (check_demo_mode()) {
        run_demo_task();
        return;
    }
    if (this->flags & GAL_GRYPHON_FLAG_ALREADY_BEATEN) {
        send_entity_set_flags();
        queue_destruction();
        return;
    }
    if (is_online()) {
        run_mode = this->run_mode;
        if (is_local_floor_leader()) {
            this->run_mode = BOSS_RUN_MODE_OWNER;
            if (this->run_mode != run_mode) {
                this->run_mode_changed = 1;
            }
        } else {
            this->run_mode = BOSS_RUN_MODE_FOLLOWER;
        }
    }
    teammate_state = TObjEneDD::query_teammate_state();
    update_attack_stat_status();
    update_defense_stat_status();
    if (teammate_state == 0) {
        if (get_flag_bit6() != 0) {
            this->actorFlags = (s32)(this->actorFlags | ACTOR_FLAG_DEAD);
        } else {
            this->actorFlags = (s32)(this->actorFlags & ~ACTOR_FLAG_DEAD);
        }
        if (this->run_mode != BOSS_RUN_MODE_FOLLOWER) {
            if (was_hit()) {
                clear_attack_receipts();
            }
            update_state_or_dispatch_tick();
            flush_pending_effect();
            dispatch_action(this->mode, ENEMY_STATE_OWNER_UPDATE);
            dispatch_action(this->mode, ENEMY_STATE_UPDATE);
        } else {
            if (was_hit()) {
                clear_attack_receipts();
            }
            dispatch_action(this->mode, ENEMY_STATE_UPDATE);
        }
    }
    save_mode();
    apply_velocity();
    apply_position_correction();
    advance_motion_timer();
    update_body_colliders();
    shift_position_history();
    submit_default_cursor_candidate();
    add_radar_scaled_marker(&this->position, RADAR_ENEMY_COLOR, 1, 1, 2.0f);
    VecCopy(&this->last_body_center, &this->body_center);
    if (teammate_state == 0) {
        this->sub_tasks.run_tasks();
    }
    project_sound_origin_from_camera(&this->position, &this->sound_origin, gryphon_point_four);
    for (i = 0; i < ARRAY_COUNT(renderFadeStates); i++) {
        renderFadeStates[i].update();
    }
    if (this->flight_mode != GAL_GRYPHON_FLIGHT_MODE_GROUND) {
        update_collider_from_table();
    }
}

void TBoss5Gryphon::update_state_or_dispatch_tick() {
    if (!(flags & (GAL_GRYPHON_FLAG_DEFER_DEATH | GAL_GRYPHON_FLAG_DEATH_STARTED)) && hp <= 0) {
        set_animation_by_state();
    } else {
        dispatch_action(mode, ENEMY_STATE_AI_DECIDE);
    }
}

void TBoss5Gryphon::refresh_target() {}

void TBoss5Gryphon::run_death_reaction() {}

void TBoss5Gryphon::run_hit_reaction() {}

void TBoss5Gryphon::run_miss_reaction() {}

void TBoss5Gryphon::shift_position_history() {
    VecCopy(&body_center, &bone_positions[0]);
    VecCopy(&center, &body_center);
}

void TBoss5Gryphon::update_body_colliders() {
    if (flags & GAL_GRYPHON_FLAG_NO_BODIES) {
        for (s32 i = 0; i < ARRAY_COUNT(boss5_gryphon_collision_body_parts); i++) {
            bodies[i].flags &= ~COLLISION_BODY_ENABLED;
        }
        return;
    }
    update_local_colliders_from_world(body_points);
    {
        f32 lim = gryphon_thirty;
        s32 i;
        for (i = 0; i < ARRAY_COUNT(boss5_gryphon_collision_body_parts); i++) {
            CollisionBody *p;
            bodies[i].flags |= COLLISION_BODY_ENABLED;
            p = &bodies[i];
            if (p->offset.y + p->center.y >= lim) {
                set_collider_contact_high(p);
            } else {
                set_collider_contact_low(p);
            }
        }
    }
    if (flight_mode == GAL_GRYPHON_FLIGHT_MODE_LOW_FLIGHT) {
        bodies[0].flags |= COLLISION_BODY_NO_RESPONSE_PLAYER | COLLISION_BODY_NO_RESPONSE_NPC;
        bodies[1].flags |= COLLISION_BODY_NO_RESPONSE_PLAYER | COLLISION_BODY_NO_RESPONSE_NPC;
        bodies[2].flags |= COLLISION_BODY_NO_RESPONSE_PLAYER | COLLISION_BODY_NO_RESPONSE_NPC;
        bodies[3].flags |= COLLISION_BODY_NO_RESPONSE_PLAYER | COLLISION_BODY_NO_RESPONSE_NPC;
        bodies[2].flags |= COLLISION_BODY_NO_RESPONSE_PLAYER | COLLISION_BODY_NO_RESPONSE_NPC;
        bodies[6].flags &= ~COLLISION_BODY_ENABLED;
        bodies[7].flags &= ~COLLISION_BODY_ENABLED;
        bodies[8].flags &= ~COLLISION_BODY_ENABLED;
        bodies[9].flags &= ~COLLISION_BODY_ENABLED;
        bodies[0].radius = gryphon_one_hundred_ten;
        set_collider_contact_low(&bodies[0]);
        set_collider_contact_low(&bodies[1]);
        set_collider_contact_low(&bodies[2]);
        set_collider_contact_low(&bodies[3]);
        set_collider_contact_low(&bodies[2]);
    } else {
        bodies[0].flags &= ~(COLLISION_BODY_NO_RESPONSE_PLAYER | COLLISION_BODY_NO_RESPONSE_NPC);
        bodies[1].flags &= ~(COLLISION_BODY_NO_RESPONSE_PLAYER | COLLISION_BODY_NO_RESPONSE_NPC);
        bodies[2].flags &= ~(COLLISION_BODY_NO_RESPONSE_PLAYER | COLLISION_BODY_NO_RESPONSE_NPC);
        bodies[3].flags &= ~(COLLISION_BODY_NO_RESPONSE_PLAYER | COLLISION_BODY_NO_RESPONSE_NPC);
        bodies[2].flags &= ~(COLLISION_BODY_NO_RESPONSE_PLAYER | COLLISION_BODY_NO_RESPONSE_NPC);
        bodies[6].flags |= COLLISION_BODY_ENABLED;
        bodies[7].flags |= COLLISION_BODY_ENABLED;
        bodies[8].flags |= COLLISION_BODY_ENABLED;
        bodies[9].flags |= COLLISION_BODY_ENABLED;
        bodies[0].radius = gryphon_ten;
    }
    bodies[0].defense = boss5_gryphon_behavior_params[2]->attack.body0_defense;
    bodies[1].defense = boss5_gryphon_behavior_params[2]->attack.body1_4_defense;
    bodies[2].defense = boss5_gryphon_behavior_params[2]->attack.body1_4_defense;
    bodies[3].defense = boss5_gryphon_behavior_params[2]->attack.body1_4_defense;
    bodies[4].defense = boss5_gryphon_behavior_params[2]->attack.body1_4_defense;
    bodies[5].defense = boss5_gryphon_behavior_params[2]->attack.body5_defense;
    bodies[6].defense = boss5_gryphon_behavior_params[2]->attack.body6_9_defense;
    bodies[7].defense = boss5_gryphon_behavior_params[2]->attack.body6_9_defense;
    bodies[8].defense = boss5_gryphon_behavior_params[2]->attack.body6_9_defense;
    bodies[9].defense = boss5_gryphon_behavior_params[2]->attack.body6_9_defense;
}

void TBoss5Gryphon::update_linked_ground_position() {
    this->update_linked_position(gryphon_thousand);
}

void TBoss5Gryphon::play_se(s32 se_id) {
    play_sound_effect(se_id, &sound_origin, 0, 0);
}

void TBoss5Gryphon::spawn_ancient_trap(s32 id) {
    play_persistent_sound(id, this, &sound_origin, 0, 0);
}

void TBoss5Gryphon::play_walk_footsteps() {
    if (is_passing_frame(gryphon_twenty_one) || is_passing_frame(gryphon_five) || is_passing_frame(20.0f) ||
        is_passing_frame(8.0f)) {
        play_se(0x40032D08);
    }
}

void TBoss5Gryphon::play_run_footsteps() {
    if (is_passing_frame(gryphon_twelve) || is_passing_frame(8.0f) || is_passing_frame(gryphon_fifteen) ||
        is_passing_frame(gryphon_eleven)) {
        play_se(0x40032D08);
    }
}

void TBoss5Gryphon::enter_ground_mode() {
    this->flight_mode = GAL_GRYPHON_FLIGHT_MODE_GROUND;
}

void TBoss5Gryphon::enter_flight_mode() {
    flight_mode = GAL_GRYPHON_FLIGHT_MODE_FLIGHT;
}

void TBoss5Gryphon::enter_low_flight_mode() {
    this->flight_mode = GAL_GRYPHON_FLIGHT_MODE_LOW_FLIGHT;
}

void TBoss5Gryphon::enter_offscreen_mode() {
    this->flight_mode = GAL_GRYPHON_FLIGHT_MODE_OFFSCREEN;
}

void TBoss5Gryphon::set_ground_height() {
    this->position.y = gryphon_ground_height;
}

void TBoss5Gryphon::set_flight_height() {
    this->position.y = gryphon_flight_height;
}

void TBoss5Gryphon::set_low_flight_height() {
    this->position.y = gryphon_sixty_seven;
}

void TBoss5Gryphon::set_offscreen_height() {
    this->position.y = gryphon_offscreen_height;
}

void TBoss5Gryphon::reload_stats_for_type() {
    reload_stats_keep_hp_tp(boss5_gryphon_base_params[boss5_gryphon_base_stat_indices[0]],
                            boss5_gryphon_attack_params[boss5_gryphon_attack_stat_indices[0]],
                            boss5_gryphon_resistance_params[boss5_gryphon_resistance_stat_indices[0]]);
}

void TBoss5Gryphon::reload_stats_for_phase(void *) {
    this->reload_stats_keep_hp_tp(boss5_gryphon_base_params[boss5_gryphon_base_stat_indices[2]],
                                  boss5_gryphon_attack_params[boss5_gryphon_attack_stat_indices[2]],
                                  boss5_gryphon_resistance_params[boss5_gryphon_resistance_stat_indices[2]]);
}

void handle_6x9F_gal_gryphon_boss_actions(G_GalGryphonBossActions_6x9F *cmd) {
    TBoss5Gryphon *boss;
    cmd->bswap();
    boss = (TBoss5Gryphon *)get_enemy_entity(cmd->header.client_id);
    if (boss != NULL) {
        boss->set_target_from_action(cmd);
    }
}

void TBoss5Gryphon::set_target_from_action(G_GalGryphonBossActions_6x9F *packet) {
    enemy_set_target_id((u16)packet->target_id);
    this->destination.x = packet->x;
    this->destination.z = packet->z;
}

void handle_6xA0_gal_gryphon_boss_actions(G_GalGryphonBossActions_6xA0 *cmd) {
    TBoss5Gryphon *boss;
    cmd->bswap();
    boss = (TBoss5Gryphon *)get_enemy_entity(cmd->header.client_id);
    if (boss != NULL) {
        boss->apply_remote_action(cmd);
    }
}

void Boss5GryphonMotionEntry::copy(Boss5GryphonMotionEntry *src) {
    state = src->state;
    timer = src->timer;
    args = src->args;
}

void TBoss5Gryphon::apply_remote_action(G_GalGryphonBossActions_6xA0 *packet) {
    VecCopy(&position_correction, &packet->pos);
    subtract_vector(&position_correction, &position);
    rotation.y = packet->angle_y;
    motions[0].copy(&packet->motion);
    motion = &motions[0];
    if ((s16)mode != motion->state) {
        transition_enemy_state(motion->state);
    }
    flags |= GAL_GRYPHON_FLAG_REMOTE_ACTION_PENDING;
}

void TBoss5Gryphon::send_target_update() {
    G_GalGryphonBossActions_6x9F p;
    p.init();
    p.header.client_id = entity_id;
    p.target_id = target_id;
    p.x = destination.x;
    p.z = destination.z;
    p.send();
}

void TBoss5Gryphon::copy_spawn_params(G_GalGryphonBossActions_6xA0 *packet) {
    packet->header.client_id = entity_id;
    VecCopy(&packet->pos, &position);
    packet->angle_y = rotation.y;
    packet->send();
}

void TBoss5Gryphon::emit_part_attack_effect(int part) {
    DragonAttackParams prm = gryphon_part_attack_params;
    Vec *p;
    fill_value_array(attack_history);
    p = &bone_positions[gryphon_part_attack_index_table[part]];
    reset_hp(NULL, boss5_gryphon_attack_params[0], NULL);
    boss5_attack_floor_in_range(p, &prm);
    TObjEneDD::emit_enemy_effect(this, p, &prm, attack_history);
    reset_hp(NULL, boss5_gryphon_attack_params[0], NULL);
    spawn_particle_effect_with_flags(p, effect_ids[2], PARTICLE_FLAG_ANY_DISTANCE);
    spawn_attack_effect(p);
}

void TBoss5Gryphon::emit_walk_foot_attacks() {
    if (is_passing_frame((f32)gryphon_twenty_one)) {
        query_default();
        return;
    }
    if (is_passing_frame((f32)gryphon_five)) {
        attack_default();
        return;
    }
    if (is_passing_frame(20.0f)) {
        set_state_2();
        return;
    }
    if (is_passing_frame(8.0f)) {
        update_state_3();
    }
}

void TBoss5Gryphon::emit_run_foot_attacks() {
    if (is_passing_frame((f32)gryphon_twelve)) {
        query_default();
        return;
    }
    if (is_passing_frame(8.0f)) {
        attack_default();
        return;
    }
    if (is_passing_frame((f32)gryphon_fifteen)) {
        set_state_2();
        return;
    }
    if (is_passing_frame((f32)gryphon_eleven)) {
        update_state_3();
    }
}

void TBoss5Gryphon::query_default() {
    emit_part_attack_effect(0);
}

void TBoss5Gryphon::attack_default() {
    emit_part_attack_effect(1);
}

void TBoss5Gryphon::set_state_2() {
    emit_part_attack_effect(2);
}

void TBoss5Gryphon::update_state_3() {
    emit_part_attack_effect(3);
}

void TBoss5Gryphon::run_default_state() {
    query_default();
    attack_default();
}

void TBoss5Gryphon::emit_landing_impact() {
    DragonAttackParams stack;
    copy_dragon_attack_params(&stack, &boss5_gryphon_params_b);
    stack.radius = boss5_gryphon_behavior_params[2]->attack.landing_radius;
    reload_stats_for_phase(boss5_gryphon_behavior_params[2]);
    boss5_attack_floor_in_range(&position, &stack);
    emit_effect_at_position(&stack);
    reload_stats_for_type();
}

void TBoss5Gryphon::update_collider_from_table() {
    DragonAttackParams desc = gryphon_collider_desc;
    boss5_attack_pillars_in_range(&bone_positions[0], &desc);
}

void TBoss5Gryphon::emit_wing_attacks() {
    DragonAttackParams fx;
    Vec pts[10];
    Vec *p;
    s32 i;
    copy_dragon_attack_params(&fx, &gryphon_effect_param_block);
    fill_value_array(attack_history);
    p = pts;
    VecCopy(p++, &bone_positions[3]);
    VecCopy(p, &bone_positions[7]);
    p[1].x = 0.5f * (bone_positions[3].x + bone_positions[4].x);
    p[1].y = 0.5f * (bone_positions[3].y + bone_positions[4].y);
    p[1].z = 0.5f * (bone_positions[3].z + bone_positions[4].z);
    p[2].x = 0.5f * (bone_positions[7].x + bone_positions[8].x);
    p[2].y = 0.5f * (bone_positions[7].y + bone_positions[8].y);
    p[2].z = 0.5f * (bone_positions[7].z + bone_positions[8].z);
    p[3].x = 0.5f * (bone_positions[4].x + bone_positions[5].x);
    p[3].y = 0.5f * (bone_positions[4].y + bone_positions[5].y);
    p[3].z = 0.5f * (bone_positions[4].z + bone_positions[5].z);
    p[4].x = 0.5f * (bone_positions[8].x + bone_positions[9].x);
    p[4].y = 0.5f * (bone_positions[8].y + bone_positions[9].y);
    p[4].z = 0.5f * (bone_positions[8].z + bone_positions[9].z);
    p[5].x = 0.5f * (bone_positions[5].x + bone_positions[6].x);
    p[5].y = 0.5f * (bone_positions[5].y + bone_positions[6].y);
    p[5].z = 0.5f * (bone_positions[5].z + bone_positions[6].z);
    p[6].x = 0.5f * (bone_positions[9].x + bone_positions[10].x);
    p[6].y = 0.5f * (bone_positions[9].y + bone_positions[10].y);
    p[6].z = 0.5f * (bone_positions[9].z + bone_positions[10].z);
    p += 7;
    VecCopy(p++, &bone_positions[6]);
    VecCopy(p, &bone_positions[10]);
    reset_hp(NULL, boss5_gryphon_attack_params[3], NULL);
    p = pts;
    for (i = 0; i < ARRAY_COUNT(gryphon_effect_scale_table); i++) {
        fx.radius = gryphon_effect_scale_table[i];
        boss5_attack_pillars_in_range(p, &fx);
        TObjEneDD::emit_enemy_effect(this, p++, &fx, attack_history);
        boss5_attack_pillars_in_range(p, &fx);
        TObjEneDD::emit_enemy_effect(this, p++, &fx, attack_history);
    }
    reset_hp(NULL, boss5_gryphon_attack_params[0], NULL);
}

void TBoss5Gryphon::emit_flight_body_attacks() {
    DragonAttackParams prm;
    Vec *point;
    copy_dragon_attack_params(&prm, &boss8_dragon_attack_params);
    fill_value_array(attack_history);
    reset_hp(NULL, boss5_gryphon_attack_params[3], NULL);
    point = &bone_positions[11];
    prm.radius = gryphon_thirty;
    boss5_attack_pillars_in_range(point, &prm);
    TObjEneDD::emit_enemy_effect(this, point, &prm, attack_history);
    point = &bone_positions[0];
    prm.radius = gryphon_fifty;
    boss5_attack_pillars_in_range(point, &prm);
    TObjEneDD::emit_enemy_effect(this, point, &prm, attack_history);
    reset_hp(NULL, boss5_gryphon_attack_params[0], NULL);
}

void TBoss5Gryphon::emit_run_body_attack() {
    Vec mid;
    DragonAttackParams prm = gryphon_run_body_attack_params;
    f32 bx = bone_positions[11].x;
    mid.x = __fmadds(0.5f, bone_positions[0].x - bx, bx);
    f32 by = bone_positions[11].y;
    mid.y = __fmadds(0.5f, bone_positions[0].y - by, by);
    f32 bz = bone_positions[11].z;
    mid.z = __fmadds(0.5f, bone_positions[0].z - bz, bz);
    fill_value_array(attack_history);
    reset_hp(NULL, boss5_gryphon_attack_params[4], NULL);
    TObjEneDD::emit_enemy_effect(this, &mid, &prm, attack_history);
    reset_hp(NULL, boss5_gryphon_attack_params[0], NULL);
}

void TBoss5Gryphon::emit_ground_contact_attack() {
    DragonAttackParams desc = gryphon_ground_contact_attack_params;
    Vec *pos;
    pos = &bone_positions[14];
    if (!(bone_positions[14].y > gryphon_fifteen)) {
        fill_value_array(attack_history);
        reset_hp(NULL, boss5_gryphon_attack_params[1], NULL);
        TObjEneDD::emit_enemy_effect(this, pos, &desc, attack_history);
        reset_hp(NULL, boss5_gryphon_attack_params[0], NULL);
    }
}

void TBoss5Gryphon::apply_shockwave_hit(TBoss5Gryphon *owner, Vec *pos) {
    DragonAttackParams desc = gryphon_shockwave_hit_params;
    desc.attack.power = boss5_gryphon_behavior_params[2]->attack.shockwave_power;
    boss5_attack_floor_in_range(pos, &desc);
    TObjEneDD::setup_instance(owner, pos, &desc, NULL);
}

void TBoss5Gryphon::apply_tornado_hit(TBoss5Gryphon *owner, Vec *pos) {
    DragonAttackParams desc = gryphon_tornado_hit_params;
    desc.attack.power = boss5_gryphon_behavior_params[2]->attack.tornado_power;
    TObjEneDD::setup_instance(owner, pos, &desc, NULL);
}

void TBoss5Gryphon::apply_snarl_hit(TBoss5Gryphon *owner, Vec *pos, f32 inner, f32 scale) {
    DragonAttackParams desc = gryphon_snarl_hit_params;
    desc.attack.power = boss5_gryphon_behavior_params[2]->attack.snarl_power * scale;
    desc.radius = inner;
    TObjEneDD::setup_instance(owner, pos, &desc, NULL);
}

void TBoss5Gryphon::apply_lightning_hit(TBoss5Gryphon *owner, Vec *pos, f32 inner) {
    DragonAttackParams desc = gryphon_lightning_hit_params;
    desc.attack.power = boss5_gryphon_behavior_params[2]->attack.lightning_power;
    desc.radius = inner;
    TObjEneDD::setup_instance(owner, pos, &desc, NULL);
}

void TBoss5Gryphon::spawn_ground_splash() {
    Vec pos;
    f32 y;
    CsnHit *hit;
    VecCopy(&pos, (Vec *)((void *)(&this->position)));
    hit = csnVecterUnder(&pos, 0x16EF);
    if (hit != NULL) {
        y = hit->contact->point.y;
        if (!(y > 6.0f)) {
            pos.y = y;
            spawn_particle_effect_with_flags(&pos, effect_ids[0], PARTICLE_FLAG_ANY_DISTANCE);
            play_se(0x40032D01);
        }
    }
}

void TBoss5Gryphon::spawn_flight_splash() {
    if (is_passing_frame(gryphon_fourteen)) {
        spawn_ground_splash();
    }
}

void TBoss5Gryphon::spawn_lightning_effect() {
    CurvePathPoint segs[3];
    s32 a;
    s32 b;
    TBoss5GryphonLightningEff *eff;

    a = (s32)(65536.0f * (gryphon_random_unit_scale * (f32)rand()));
    b = (s32)(65536.0f * (gryphon_random_unit_scale * (f32)rand()));
    segs[0].pos.x = __fmadds(gryphon_seventy, sin_table_lookup(a), this->position.x);
    segs[0].pos.y = 0.0f;
    segs[0].pos.z = __fmadds(gryphon_seventy, cos_table_lookup(a), this->position.z);
    segs[0].length = 0.0f;
    segs[2].pos.x = __fmadds(gryphon_seventy, sin_table_lookup(b), this->position.x);
    segs[2].pos.y = 0.0f;
    segs[2].pos.z = __fmadds(gryphon_seventy, cos_table_lookup(b), this->position.z);
    segs[2].length = 0.0f;
    a = (s32)(0.5f * (f32)(a + b));
    if (gryphon_random_unit_scale * (f32)rand() > 0.5f) {
        a += ANGLE_DEGREES(180);
    }
    segs[1].pos.x = __fmadds(gryphon_seventy, sin_table_lookup(a), this->position.x);
    segs[1].pos.y = gryphon_ten;
    segs[1].pos.z = __fmadds(gryphon_seventy, cos_table_lookup(a), this->position.z);
    segs[1].length = 0.0f;
    eff = new TBoss5GryphonLightningEff(this, segs, 3, 0.0f, gryphon_one, 8.0f);
    eff->set_two_sided();
}

void TBoss5Gryphon::spawn_attack_effect(const Vec *pos) {
    TParticleCtrl *particle;

    particle = spawn_particle_effect_with_flags(pos, 528, PARTICLE_FLAG_ANY_DISTANCE);
    if (particle != 0) {
        attach_particle_model(particle, get_bml_model(boss5_gryphon_bml_resource, 1), boss5_gryphon_texture_list, 0, 0,
                              (f32)gryphon_one);
    }
}

void TBoss5Gryphon::spawn_switch_attack(const Vec *pos) {
    TParticleCtrl *particle;

    particle = spawn_particle_effect_with_flags(pos, 529, PARTICLE_FLAG_ANY_DISTANCE);
    if (particle != 0) {
        attach_particle_model(particle, get_bml_model(boss5_gryphon_bml_resource, 2), boss5_gryphon_texture_list, 0, 0,
                              (f32)gryphon_one);
    }
}

void TBoss5Gryphon::dispatch_action(u32 state, s32 event) {
    StateAction *actions = dispatch_state_actions();
    StateAction *action = actions + state;

    if (*action != NULL) {
        (this->**action)(event);
    }
}

void TBoss5Gryphon::state_action_noop() {}

void TBoss5Gryphon::update_idle_state(u32 event) {
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = GAL_GRYPHON_MOTION_STAND;
        this->clear_intangible();
        this->enter_ground_mode();
        this->set_ground_height();
        return;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        return;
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

void TBoss5Gryphon::update_ground_pursuit(s32 event) {
    f32 spd;
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = GAL_GRYPHON_MOTION_WALK;
        this->clear_intangible();
        this->enter_ground_mode();
        this->set_ground_height();
        this->flags |= GAL_GRYPHON_FLAG_GROUND_MOVE;
        this->targetRefreshCounter = 0;
        return;
    case ENEMY_STATE_OWNER_UPDATE:
        this->refresh_target_periodically();
        return;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        this->play_walk_footsteps();
        this->update_velocity();
        this->emit_walk_foot_attacks();
        spd = this->get_motion_frame();
        if (spd < gryphon_four) {
            enemy_turn_and_move_shot_step(0x100, gryphon_one_point_eight);
        } else if (!(spd < gryphon_ten)) {
            if (spd < gryphon_eighteen) {
                enemy_turn_and_move_shot_step(0x100, gryphon_one_point_eight);
            } else if (!(spd < gryphon_twenty_five)) {
                enemy_turn_and_move_shot_step(0x100, gryphon_one_point_eight);
            }
        }
        break;
    case ENEMY_STATE_LEAVE:
        this->flags &= ~GAL_GRYPHON_FLAG_GROUND_MOVE;
        break;
    case 1:
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
        return;
    case ENEMY_STATE_DECIDE:
        return;
    case ENEMY_STATE_SEND_REQUEST:
        return;
    case ENEMY_STATE_RECEIVE_REQUEST:
        return;
    case ENEMY_STATE_AI_DECIDE:
        return;
    case 10:
        return;
    case ENEMY_STATE_PLAYER_DECIDE:
        return;
    }
}

void TBoss5Gryphon::update_ground_takeoff(u32 event) {
    f32 d;
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = GAL_GRYPHON_MOTION_TAKEOFF;
        this->clear_intangible();
        this->enter_ground_mode();
        this->set_ground_height();
        this->takeoff.step = GAL_GRYPHON_GROUND_TAKEOFF_STEP_WIND_UP;
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        switch (this->takeoff.step) {
        case GAL_GRYPHON_GROUND_TAKEOFF_STEP_WIND_UP:
            if (this->is_passing_frame((f32)gryphon_twenty_five)) {
                move_along_angle(gryphon_five, this->rotation.y);
                this->flags |= GAL_GRYPHON_FLAG_DEFER_DEATH;
                this->run_default_state();
                enter_flight_mode();
                start_camera_shake(20, gryphon_point_one_five);
                this->play_se(0x40033409);
                this->takeoff.step = GAL_GRYPHON_GROUND_TAKEOFF_STEP_RISE;
            }
            break;
        case GAL_GRYPHON_GROUND_TAKEOFF_STEP_RISE:
            d = this->get_motion_frame() - gryphon_twenty_five;
            d = gryphon_fifty * (d * d);
            this->position.y = __fmadds(d, gryphon_quarter, gryphon_ground_height);
            move_along_angle(gryphon_one, this->rotation.y);
            if (this->is_passing_frame((f32)gryphon_twenty_seven)) {
                this->takeoff.step = GAL_GRYPHON_GROUND_TAKEOFF_STEP_LEVEL_OFF;
            }
            break;
        case GAL_GRYPHON_GROUND_TAKEOFF_STEP_LEVEL_OFF:
            d = gryphon_thirty - this->get_motion_frame();
            this->position.y = gryphon_flight_height + gryphon_ground_height * -(d * d) / gryphon_nine;
            move_along_angle(gryphon_one, this->rotation.y);
            if (this->is_passing_frame((f32)gryphon_thirty)) {
                this->position.y = gryphon_flight_height;
                this->takeoff.step = GAL_GRYPHON_GROUND_TAKEOFF_STEP_RECOVER;
            }
            break;
        case GAL_GRYPHON_GROUND_TAKEOFF_STEP_RECOVER:
            move_along_angle(gryphon_one, this->rotation.y);
            if (is_motion_finished()) {
                this->advance_motion_entry();
            }
            break;
        }
        if (this->is_passing_frame(20.0f) || this->is_passing_frame((f32)((f32)gryphon_twenty_eight))) {
            this->spawn_ground_splash();
        }
        break;
    case ENEMY_STATE_LEAVE:
        enter_flight_mode();
        this->set_flight_height();
        this->flags &= ~GAL_GRYPHON_FLAG_DEFER_DEATH;
        break;
    case 1:
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
        return;
    case ENEMY_STATE_DECIDE:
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

void TBoss5Gryphon::update_shockwave_attack(u32 event) {
    Vec pos;
    Vec vel;
    f32 speed;
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = GAL_GRYPHON_MOTION_SHOT;
        this->clear_intangible();
        enter_flight_mode();
        this->set_flight_height();
        this->work.step = GAL_GRYPHON_SHOCKWAVE_ATTACK_STEP_START;
        this->work.timer = 0;
        this->particles[0] = NULL;
        this->targetRefreshCounter = 0;
        break;
    case ENEMY_STATE_OWNER_UPDATE:
        this->refresh_target_periodically();
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        switch (this->work.step) {
        case GAL_GRYPHON_SHOCKWAVE_ATTACK_STEP_START:
            this->work.step = GAL_GRYPHON_SHOCKWAVE_ATTACK_STEP_CHARGE;
        case GAL_GRYPHON_SHOCKWAVE_ATTACK_STEP_CHARGE:
            if (this->is_passing_frame(8.0f)) {
                this->play_se(0x40033203);
            }
            if (this->is_passing_frame(20.0f)) {
                this->play_se(0x40033204);
            }
            if (this->is_passing_frame((f32)gryphon_twelve)) {
                this->spawn_ground_splash();
            }
            speed = this->get_motion_frame();
            if (this->particles[0] == NULL) {
                if (speed >= 8.0f && speed <= gryphon_eighteen) {
                    this->particles[0] = spawn_continuous_particle_effect_with_flags(
                        &this->bone_positions[11], this->effect_ids[3], PARTICLE_FLAG_ANY_DISTANCE);
                }
            } else if (speed <= gryphon_eighteen) {
                this->particles[0]->set_position(&this->bone_positions[11]);
            } else {
                this->particles[0]->queue_destruction();
                this->particles[0] = NULL;
            }
            if (this->is_passing_frame((f32)gryphon_twenty_and_half)) {
                pos.x = this->destination.x;
                pos.y = boss5_gryphon_arena_center.y;
                pos.z = this->destination.z;
                vel.x = gryphon_one_hundred_fifty * sin_table_lookup(this->rotation.y);
                vel.y = 0.5f * -(this->bone_positions[11].y - boss5_gryphon_arena_center.y);
                vel.z = gryphon_one_hundred_fifty * cos_table_lookup(this->rotation.y);
                new TBoss5GryphonShockWave(&this->sub_tasks, this, &this->bone_positions[11], &pos, &vel,
                                           this->target_id);
                spawn_particle_effect_with_flags(&this->bone_positions[11], this->effect_ids[4],
                                                 PARTICLE_FLAG_ANY_DISTANCE);
                this->work.step = GAL_GRYPHON_SHOCKWAVE_ATTACK_STEP_RECOVER;
            }
            break;
        case GAL_GRYPHON_SHOCKWAVE_ATTACK_STEP_RECOVER:
            if (is_motion_finished()) {
                this->advance_motion_entry();
            }
            break;
        }
        break;
    case ENEMY_STATE_LEAVE:
        if (this->particles[0] != NULL) {
            this->particles[0]->queue_destruction();
            this->particles[0] = NULL;
        }
        break;
    case 1:
    case ENEMY_STATE_DEBUG_DECIDE:
    case ENEMY_STATE_DECIDE:
    case ENEMY_STATE_SEND_REQUEST:
    case ENEMY_STATE_RECEIVE_REQUEST:
    case ENEMY_STATE_AI_DECIDE:
    case 10:
    case ENEMY_STATE_PLAYER_DECIDE:
        break;
    }
}

void TBoss5Gryphon::update_landing_attack(u32 event) {
    Vec at;
    f32 d;
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = GAL_GRYPHON_MOTION_LAND;
        this->clear_intangible();
        enter_flight_mode();
        this->set_flight_height();
        this->flags |= GAL_GRYPHON_FLAG_DEFER_DEATH;
        this->work.step = GAL_GRYPHON_LANDING_ATTACK_STEP_HOVER;
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        switch (this->work.step) {
        case GAL_GRYPHON_LANDING_ATTACK_STEP_HOVER:
            move_along_angle(gryphon_three_quarters, this->rotation.y);
            if (this->is_passing_frame((f32)gryphon_one)) {
                this->work.step = GAL_GRYPHON_LANDING_ATTACK_STEP_SINK;
            }
            break;
        case GAL_GRYPHON_LANDING_ATTACK_STEP_SINK:
            d = this->get_motion_frame() - gryphon_one;
            this->position.y =
                gryphon_flight_height + gryphon_one_hundred_fifteen * -(d * d) / gryphon_four_hundred_eighty_four;
            move_along_angle(gryphon_three_quarters, this->rotation.y);
            if (this->is_passing_frame((f32)gryphon_twenty_three)) {
                this->enter_ground_mode();
                this->set_ground_height();
                this->play_se(0x40032D0D);
                at.x = this->position.x;
                at.y = 0.0f;
                at.z = this->position.z;
                spawn_particle_effect_with_flags(&at, this->effect_ids[1], PARTICLE_FLAG_ANY_DISTANCE);
                TCameraCtrl::set_shake_preset(CAMERA_SHAKE_HEAVY);
                this->emit_landing_impact();
                this->work.step = GAL_GRYPHON_LANDING_ATTACK_STEP_RECOVER;
            }
            break;
        case GAL_GRYPHON_LANDING_ATTACK_STEP_RECOVER:
            if (is_motion_finished()) {
                this->advance_motion_entry();
            }
            break;
        }
        if (this->is_passing_frame((f32)gryphon_twenty_four)) {
            this->spawn_ground_splash();
        }
        break;
    case ENEMY_STATE_LEAVE:
        this->enter_ground_mode();
        this->set_ground_height();
        this->flags &= ~GAL_GRYPHON_FLAG_DEFER_DEATH;
        break;
    case 1:
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
        return;
    case ENEMY_STATE_DECIDE:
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

#pragma push
#pragma pool_data off

void TBoss5Gryphon::update_death_state(u32 event) {
    CameraPlayback cam;
    Vec v;
    Vec tmp;
    const Vec *p;
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = GAL_GRYPHON_MOTION_DEAD;
        this->set_intangible();
        enter_flight_mode();
        this->set_flight_height();
        this->flags |= GAL_GRYPHON_FLAG_DEFER_DEATH | GAL_GRYPHON_FLAG_DEAD | GAL_GRYPHON_FLAG_NO_BODIES;
        this->work.step = GAL_GRYPHON_DEATH_STEP_MOTION;
        this->work.timer = 0;
        this->work.fall_speed = 0.0f;
        p = get_arena_center();
        this->rotation.y = (s32)(RADIANS_TO_ANGLE * atan2_float(p->x - this->position.x, p->z - this->position.z));
        this->position.x = __fnmsubs(gryphon_six_hundred, sin_table_lookup(this->rotation.y), p->x);
        this->position.y = gryphon_three_hundred_sixty;
        this->position.z = __fnmsubs(gryphon_six_hundred, cos_table_lookup(this->rotation.y), p->z);
        play_cue_stream_file("dradeath.adx");
        TWindowCtrl::suppress_all_slots();
        switch (get_boss_asset_variant()) {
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
        }
        return;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        switch (get_boss_asset_variant()) {
        case 0:
            if (this->is_passing_frame((f32)gryphon_one_hundred_ten)) {
                v.x = this->position.x;
                v.y = gryphon_negative_thirty;
                v.z = this->position.z;
                spawn_particle_effect_with_flags(&v, 513, PARTICLE_FLAG_ANY_DISTANCE);
                spawn_particle_effect_with_flags(&v, 525, PARTICLE_FLAG_ANY_DISTANCE);
                spawn_particle_effect_with_flags(&v, 525, PARTICLE_FLAG_ANY_DISTANCE);
                spawn_particle_effect_with_flags(&v, 525, PARTICLE_FLAG_ANY_DISTANCE);
                play_sound_effect(0x4003230C, 0, 0, 0);
            }
        }
        switch (this->work.step) {
        case GAL_GRYPHON_DEATH_STEP_MOTION:
            if (this->test_motion_held()) {
                this->work.step = GAL_GRYPHON_DEATH_STEP_WAIT;
                this->work.timer = 0;
            }
            break;
        case GAL_GRYPHON_DEATH_STEP_WAIT:
            this->work.timer++;
            if (this->work.timer >= 50) {
                this->advance_motion_entry();
            }
            break;
        }
        break;
    case ENEMY_STATE_LEAVE:
        this->flags &= ~(GAL_GRYPHON_FLAG_DEFER_DEATH | GAL_GRYPHON_FLAG_NO_BODIES);
        VecCopy(&tmp, &this->position);
        VecCopy(&this->position, &boss5_gryphon_death_position);
        this->update_prev_position();
        this->refresh_and_send_entity_flags();
        set_story_flag_or_send_quest_flag(STORY_FLAG_GAL_GRYPHON_DEFEATED);
        VecCopy(&this->position, &tmp);
        this->update_prev_position();
        this->actorFlags = ENEMY_STATE_BOSS_DEFEATED;
        this->sync_enemy_state(0);
        TWindowCtrl::unsuppress_all_slots();
        restore_player_cameras();
        break;
    case 1:
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
        return;
    case ENEMY_STATE_DECIDE:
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

#pragma pop
#pragma push
#pragma pool_data off

void TBoss5Gryphon::update_demo_state(u32 event) {
    s32 *demo_flag = &this->work.demo_flag;
    Vec pos;
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = GAL_GRYPHON_MOTION_STAND;
        enter_flight_mode();
        this->set_flight_height();
        advance_animation();
        this->position.x = 0.0f;
        this->position.y = 0.0f;
        this->position.z = 0.0f;
        this->rotation.x = 0;
        this->rotation.y = 0;
        this->rotation.z = 0;
        switch (get_boss_asset_variant()) {
        case 0:
            this->work.step = GAL_GRYPHON_DEMO_STEP_MOTION;
            break;
        }
        this->flags |= GAL_GRYPHON_FLAG_NO_BODIES;
        this->work.substep = 0;
        this->work.timer = 0;
        *demo_flag = 1;
        new TBoss5GryphonDemo(tl_01, demo_flag, gryphon_one);
        this->requested_action = GAL_GRYPHON_MOTION_OP;
        TWindowCtrl::suppress_all_slots();
        this->get_target_state_b();
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
    case ENEMY_STATE_AI_DECIDE:
        if (this->work.step == GAL_GRYPHON_DEMO_STEP_DONE) {
            init_state_zero();
        }
        break;
    case ENEMY_STATE_UPDATE:
        switch (this->work.step) {
        case GAL_GRYPHON_DEMO_STEP_MOTION:
            advance_animation();
            if (this->test_motion_held()) {
                this->work.step = GAL_GRYPHON_DEMO_STEP_DONE;
                TWindowCtrl::unsuppress_all_slots();
                this->requested_action = GAL_GRYPHON_MOTION_FLY;
            }
            switch (this->work.substep) {
            case 0:
                if (is_passing_frame((f32)gryphon_sixty_eight)) {
                    VecCopy(&pos, boss5_gryphon_waypoint_vecs);
                    spawn_particle_effect_with_flags(&pos, this->effect_ids[1], PARTICLE_FLAG_ANY_DISTANCE);
                    start_pad_rumble_all(0x1C, 60);
                } else if (is_passing_frame((f32)gryphon_two_hundred_ten)) {
                    VecCopy(&pos, &boss5_gryphon_waypoint_vecs[1]);
                    spawn_particle_effect_with_flags(&pos, this->effect_ids[1], PARTICLE_FLAG_ANY_DISTANCE);
                    start_pad_rumble_all(0xC0, 15);
                } else if (is_passing_frame((f32)gryphon_four_hundred_twenty) ||
                           is_passing_frame((f32)gryphon_four_hundred_sixty_three)) {
                    VecCopy(&pos, &boss5_gryphon_waypoint_vecs[1]);
                    spawn_particle_effect_with_flags(&pos, this->effect_ids[0], PARTICLE_FLAG_ANY_DISTANCE);
                }
                if (is_passing_frame((f32)gryphon_two_hundred_ninety)) {
                    play_sound_effect(0x40032A00, NULL, 0, 0);
                    start_pad_rumble_all(0xA0, 60);
                }
                if (is_passing_frame(100.0f) || is_passing_frame((f32)gryphon_four_hundred_five)) {
                    play_sound_effect(0x40033409, NULL, 0, 0);
                }
                if (is_passing_frame((f32)gryphon_two_hundred_ten)) {
                    play_sound_effect(0x40032D0D, NULL, 0, 0);
                }
                if (is_passing_frame((f32)gryphon_four_hundred_fifty_five)) {
                    play_sound_effect(0x40033409, NULL, 0, 0);
                    start_pad_rumble_all(0x80, 7);
                }
                if (is_passing_frame((f32)gryphon_two_hundred_sixty_five)) {
                    TObjBoss5Ctrl::play_pillar_sound();
                }
                break;
            }
            break;
        case GAL_GRYPHON_DEMO_STEP_DONE:
            VecCopy(&this->position, &boss5_gryphon_demo_position);
            copy_xyz(&this->rotation, (void *)boss5_gryphon_demo_rotation);
            advance_animation();
            return;
        }
        break;
    case ENEMY_STATE_LEAVE:
        VecCopy(&this->position, &boss5_gryphon_demo_position);
        copy_xyz(&this->rotation, (void *)boss5_gryphon_demo_rotation);
        this->position_correction.x = 0.0f;
        this->position_correction.y = 0.0f;
        this->position_correction.z = 0.0f;
        *demo_flag = 0;
        this->flags = (s32)(this->flags & ~GAL_GRYPHON_FLAG_NO_BODIES);
        TWindowCtrl::unsuppress_all_slots();
        this->release_cutscene_players();
        break;
    }
}

#pragma pop

void TBoss5Gryphon::wait_for_players(s32 event) {
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = GAL_GRYPHON_MOTION_STAND;
        this->work.step = 0;
        return;
    case ENEMY_STATE_DECIDE:
        if (this->work.step > 150) {
            this->transition_enemy_state(GAL_GRYPHON_MODE_LANDING_ATTACK);
        }
    case ENEMY_STATE_LEAVE:
    case 1:
        return;
    case ENEMY_STATE_UPDATE:
        if ((get_player_by_client_id(0) != 0U) || (get_player_by_client_id(1) != 0U) ||
            (get_player_by_client_id(2) != 0U) || (get_player_by_client_id(3) != 0U)) {
            this->work.step = (s32)(this->work.step + 1);
        }
        break;
    }
}

void TBoss5Gryphon::update_turning_flight(s32 event) {
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = GAL_GRYPHON_MOTION_FLY;
        this->clear_intangible();
        enter_flight_mode();
        this->set_flight_height();
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        this->spawn_flight_splash();
        move_along_angle(this->motion->args.flight.speed, this->rotation.y);
        this->turn_velocity += this->motion->args.flight.turn;
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case 10:
    case ENEMY_STATE_PLAYER_DECIDE:
    default:
        break;
    }
}

void TBoss5Gryphon::circle_arena(s32 event) {
    s32 ofs;
    s32 ang;
    s32 a;
    Boss5GryphonMotionEntry *t;
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = GAL_GRYPHON_MOTION_FLY;
        this->clear_intangible();
        enter_flight_mode();
        this->set_flight_height();
        this->targetRefreshCounter = 0;
        return;
    case ENEMY_STATE_OWNER_UPDATE:
        this->refresh_target_periodically();
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        spawn_flight_splash();
        ofs = 0x4000;
        if (this->position.x * this->position.x + this->position.z * this->position.z >
            this->motion->args.circle.radius * this->motion->args.circle.radius) {
            ofs = 0x5000;
        }
        a = (s32)(RADIANS_TO_ANGLE * atan2_float(this->position.x, this->position.z));
        t = this->motion;
        ang = a - ofs;
        if (t->args.circle.direction > 0) {
            ang = a + ofs;
        }
        move_along_angle(t->args.circle.speed, ang);
        this->update_heading(this->motion->args.circle.turn_rate);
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
    case ENEMY_STATE_AI_DECIDE:
        return;
    case 10:
        return;
    case ENEMY_STATE_PLAYER_DECIDE:
        return;
    }
}

void TBoss5Gryphon::move_to_motion_destination(s32 event) {
    f32 dx;
    f32 dz;

    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = GAL_GRYPHON_MOTION_FLY;
        this->clear_intangible();
        enter_flight_mode();
        this->set_flight_height();
        this->work.target_angle = angle_to_move_target();
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        this->spawn_flight_splash();
        dx = this->motion->args.move.x - this->position.x;
        dz = this->motion->args.move.z - this->position.z;
        turn_toward_angle_limited(this->motion->args.move.turn_rate, this->work.target_angle);
        move_along_angle(this->motion->args.move.speed, (s32)(RADIANS_TO_ANGLE * atan2_float(dx, dz)));
        if (__fmadds(dx, dx, dz * dz) < gryphon_ten) {
            this->advance_motion_entry();
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case 10:
    case ENEMY_STATE_PLAYER_DECIDE:
    default:
        break;
    }
}

void TBoss5Gryphon::update_glide_in(s32 event) {
    f32 speed;
    f32 f;
    f32 d;
    s32 t;

    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = GAL_GRYPHON_MOTION_KAKUIN;
        this->clear_intangible();
        enter_flight_mode();
        this->set_flight_height();
        this->flags |= GAL_GRYPHON_FLAG_DEFER_DEATH;
        this->work.step = GAL_GRYPHON_GLIDE_IN_STEP_RISE;
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        switch (this->work.step) {
        case GAL_GRYPHON_GLIDE_IN_STEP_RISE:
            speed = gryphon_quarter;
            this->position.y =
                __fmadds(gryphon_one_hundred_twenty,
                         sin_table_lookup((s32)(gryphon_quarter_turn * this->get_motion_frame() / gryphon_eighteen)),
                         gryphon_flight_height);
            if (this->is_passing_frame(gryphon_eighteen)) {
                this->work.step = GAL_GRYPHON_GLIDE_IN_STEP_SINK;
                this->work.timer = 0;
            }
            break;
        case GAL_GRYPHON_GLIDE_IN_STEP_SINK:
            t = this->work.timer;
            speed = gryphon_two_point_one;
            if ((f32)t < *(const f32 *)&gryphon_fifteen) {
                f = (f32)t;
                d = cos_table_lookup((s32)(gryphon_quarter_turn * f / gryphon_fifteen));
                d = __fmadds(gryphon_one_hundred_sixteen_and_half, d, gryphon_one_hundred_sixteen_and_half);
                this->position.y = gryphon_sixty_seven + d;
            } else {
                f = (f32)(30 - t);
                d = cos_table_lookup((s32)(gryphon_quarter_turn * f / gryphon_fifteen));
                d = __fmadds(-gryphon_one_hundred_sixteen_and_half, d, gryphon_one_hundred_sixteen_and_half);
                this->position.y = gryphon_sixty_seven + d;
            }
            this->rotation.x = (s32)(gryphon_three_32nds_turn * f / gryphon_fifteen);
            this->work.timer++;
            if (this->work.timer > 30) {
                this->enter_low_flight_mode();
                this->set_low_flight_height();
                this->rotation.x = 0;
                this->work.step = GAL_GRYPHON_GLIDE_IN_STEP_WAIT_MOTION;
            }
            break;
        case GAL_GRYPHON_GLIDE_IN_STEP_WAIT_MOTION:
            speed = gryphon_two_point_one;
            if (this->action_flags == GAL_GRYPHON_MOTION_KAKU) {
                this->advance_motion_entry();
            }
            break;
        }
        move_along_angle(speed, this->rotation.y);
        if (this->is_passing_frame(gryphon_ten)) {
            this->spawn_ground_splash();
        }
        break;
    case ENEMY_STATE_LEAVE:
        this->flags &= ~GAL_GRYPHON_FLAG_DEFER_DEATH;
        this->enter_low_flight_mode();
        this->set_low_flight_height();
        this->rotation.x = 0;
        break;
    case 10:
    case ENEMY_STATE_PLAYER_DECIDE:
    default:
        break;
    }
}

void TBoss5Gryphon::update_low_flight_straight(s32 event) {
    switch (event) {
    case ENEMY_STATE_ENTER:
        if (this->flags & GAL_GRYPHON_FLAG_KIRI_FLIGHT) {
            this->requested_action = GAL_GRYPHON_MOTION_KIRI;
        } else {
            this->requested_action = GAL_GRYPHON_MOTION_KAKU;
        }
        this->clear_intangible();
        this->enter_low_flight_mode();
        this->set_low_flight_height();
        this->work.timer = 0;
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        move_along_angle(gryphon_three_and_half, this->rotation.y);
        if (this->flags & GAL_GRYPHON_FLAG_KIRI_FLIGHT) {
            this->emit_flight_body_attacks();
            this->update_low_flight_particles();
        } else {
            this->emit_wing_attacks();
            this->update_ground_effects();
            this->spawn_ancient_trap(0x40032802);
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case 10:
    case ENEMY_STATE_PLAYER_DECIDE:
    default:
        break;
    }
}

void TBoss5Gryphon::update_low_flight_circle(s32 event) {
    s32 ofs;
    s32 a;
    s32 d;
    s32 v;
    f32 speed;

    switch (event) {
    case ENEMY_STATE_ENTER:
        if (this->flags & GAL_GRYPHON_FLAG_KIRI_FLIGHT) {
            this->requested_action = GAL_GRYPHON_MOTION_KIRI;
        } else {
            this->requested_action = GAL_GRYPHON_MOTION_KAKU;
        }
        this->clear_intangible();
        this->enter_low_flight_mode();
        this->set_low_flight_height();
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        ofs = 0x4000;
        if (this->position.x * this->position.x + this->position.z * this->position.z >
            this->motion->args.flight.radius_sq) {
            ofs = 0x5000;
        }
        speed = this->motion->args.flight.speed;
        a = (s32)(RADIANS_TO_ANGLE * atan2_float(this->position.x, this->position.z));
        if (this->motion->args.flight.turn > 0) {
            a += ofs;
            d = angle_diff_s16(this->rotation.y, a);
            if (d > 0) {
                this->turn_velocity += this->motion->args.flight.turn;
            }
        } else {
            a -= ofs;
            d = angle_diff_s16(this->rotation.y, a);
            if (d < 0) {
                this->turn_velocity += this->motion->args.flight.turn;
            }
        }
        if (fabs_float((f32)d) > gryphon_three_32nds_turn) {
            speed *= gryphon_point_eight;
        }
        move_along_angle(speed, this->rotation.y);
        if ((f32)this->motion->timer > 6.0f) {
            v = (s32)(gryphon_negative_four * (f32)this->turn_velocity);
            v = (v < -1536) ? -1536 : ((v < 1536) ? v : 1536);
            d = angle_diff_s16(this->rotation.z, v);
            this->rotation.z = (s32)__fmadds(gryphon_point_two, (f32)d, (f32)this->rotation.z);
        } else {
            this->rotation.z -= this->rotation.z / this->motion->timer;
        }
        if (this->flags & GAL_GRYPHON_FLAG_KIRI_FLIGHT) {
            emit_flight_body_attacks();
            update_low_flight_particles();
        } else {
            emit_wing_attacks();
            this->update_ground_effects();
            spawn_ancient_trap(0x40032802);
        }
        break;
    case ENEMY_STATE_LEAVE:
        this->rotation.z = 0;
        break;
    case 10:
    case ENEMY_STATE_PLAYER_DECIDE:
    default:
        break;
    }
}

void TBoss5Gryphon::update_bezier_descent(s32 event) {
    Vec out;
    Vec at;

    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = GAL_GRYPHON_MOTION_KAKULAND;
        this->clear_intangible();
        enter_flight_mode();
        this->set_flight_height();
        this->flags |= GAL_GRYPHON_FLAG_DEFER_DEATH;
        this->enable_particles();
        this->work.step = GAL_GRYPHON_BEZIER_DESCENT_STEP_SINK;
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        switch (this->work.step) {
        case GAL_GRYPHON_BEZIER_DESCENT_STEP_SINK:
            move_along_angle(gryphon_one_and_half, this->rotation.y);
            TBoss8Dragon::eval_bezier_curve(boss5_gryphon_landing_bezier_points, 4, 0, &out,
                                            this->get_motion_frame() / 20.0f);
            this->position.y = out.y;
            if (this->is_passing_frame(20.0f)) {
                this->enter_ground_mode();
                this->set_ground_height();
                this->play_se(0x40032D0D);
                at.x = this->position.x;
                at.y = 0.0f;
                at.z = this->position.z;
                spawn_particle_effect_with_flags(&at, this->effect_ids[1], PARTICLE_FLAG_ANY_DISTANCE);
                TCameraCtrl::set_shake_preset(CAMERA_SHAKE_HEAVY);
                this->emit_landing_impact();
                this->work.step = GAL_GRYPHON_BEZIER_DESCENT_STEP_RECOVER;
            }
            break;
        case GAL_GRYPHON_BEZIER_DESCENT_STEP_RECOVER:
            if (this->is_motion_finished()) {
                this->advance_motion_entry();
            }
            break;
        }
        break;
    case ENEMY_STATE_LEAVE:
        this->flags &= ~GAL_GRYPHON_FLAG_DEFER_DEATH;
        this->destroy_parts();
        break;
    case 10:
    case ENEMY_STATE_PLAYER_DECIDE:
    default:
        break;
    }
}

void TBoss5Gryphon::update_dive_motion(s32 event) {
    f32 speed;
    f32 f;
    f32 d;
    s32 t;

    switch (event) {
    case 10:
    case ENEMY_STATE_PLAYER_DECIDE:
        break;
    case ENEMY_STATE_ENTER:
        this->requested_action = GAL_GRYPHON_MOTION_KAKU;
        this->clear_intangible();
        enter_flight_mode();
        this->set_flight_height();
        this->flags |= GAL_GRYPHON_FLAG_DEFER_DEATH;
        this->enable_particles();
        this->work.step = GAL_GRYPHON_DIVE_STEP_CLIMB;
        this->work.timer = 0;
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        switch (this->work.step) {
        case GAL_GRYPHON_DIVE_STEP_CLIMB:
            t = this->work.timer;
            speed = gryphon_two_point_three;
            if ((f32)t < *(const f32 *)&gryphon_nineteen_and_half) {
                f = (f32)t;
                d = cos_table_lookup((s32)(gryphon_quarter_turn * f / gryphon_nineteen_and_half));
                d = __fmadds(-gryphon_one_hundred_sixteen_and_half, d, gryphon_one_hundred_sixteen_and_half);
                this->position.y = gryphon_sixty_seven + d;
            } else {
                f = (f32)(39 - t);
                d = cos_table_lookup((s32)(gryphon_quarter_turn * f / gryphon_nineteen_and_half));
                d = __fmadds(gryphon_one_hundred_sixteen_and_half, d, gryphon_one_hundred_sixteen_and_half);
                this->position.y = gryphon_sixty_seven + d;
            }
            this->rotation.x = (s32)(-(gryphon_five_64ths_turn * f) / gryphon_nineteen_and_half);
            this->work.timer++;
            if (this->work.timer == 17) {
                this->requested_action = GAL_GRYPHON_MOTION_KAKUOUT;
            } else if (this->work.timer > 39) {
                this->position.y = gryphon_three_hundred;
                this->rotation.x = 0;
                this->work.step = GAL_GRYPHON_DIVE_STEP_LEVEL_OFF;
            }
            break;
        case GAL_GRYPHON_DIVE_STEP_LEVEL_OFF:
            speed = gryphon_quarter;
            f = this->frame_count - gryphon_ten;
            d = this->get_motion_frame() - gryphon_ten;
            this->position.y = __fnmsubs(gryphon_one_hundred_twenty,
                                         sin_table_lookup((s32)(gryphon_quarter_turn * d / f)), gryphon_three_hundred);
            if (this->is_passing_frame((f32)gryphon_seventeen)) {
                this->spawn_ground_splash();
            }
            if (is_motion_finished()) {
                this->advance_motion_entry();
            }
            break;
        }
        move_along_angle(speed, this->rotation.y);
        break;
    case ENEMY_STATE_LEAVE:
        this->flags &= ~GAL_GRYPHON_FLAG_DEFER_DEATH;
        this->destroy_parts();
        this->rotation.x = 0;
        break;
    }
}

void TBoss5Gryphon::update_spiral_in(s32 event) {
    f32 speed;
    f32 f;
    f32 d;
    s32 t;

    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = GAL_GRYPHON_MOTION_KIRIN;
        this->clear_intangible();
        enter_flight_mode();
        this->set_flight_height();
        this->flags |= GAL_GRYPHON_FLAG_DEFER_DEATH | GAL_GRYPHON_FLAG_KIRI_FLIGHT;
        this->work.step = GAL_GRYPHON_SPIRAL_IN_STEP_RISE;
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        switch (this->work.step) {
        case GAL_GRYPHON_SPIRAL_IN_STEP_RISE:
            speed = gryphon_quarter;
            this->position.y =
                __fmadds(20.0f, sin_table_lookup((s32)(gryphon_quarter_turn * this->get_motion_frame() / gryphon_nine)),
                         gryphon_flight_height);
            if (this->is_passing_frame(gryphon_nine)) {
                this->work.step = GAL_GRYPHON_SPIRAL_IN_STEP_SINK;
                this->work.timer = 0;
            }
            break;
        case GAL_GRYPHON_SPIRAL_IN_STEP_SINK:
            t = this->work.timer;
            speed = gryphon_two_point_one;
            if ((f32)t < *(const f32 *)&gryphon_ten) {
                f = (f32)t;
                d = cos_table_lookup((s32)(gryphon_quarter_turn * f / gryphon_ten));
                d = __fmadds(gryphon_sixty_six_and_half, d, gryphon_sixty_six_and_half);
                this->position.y = gryphon_sixty_seven + d;
            } else {
                f = (f32)(20 - t);
                d = cos_table_lookup((s32)(gryphon_quarter_turn * f / gryphon_ten));
                d = __fmadds(-gryphon_sixty_six_and_half, d, gryphon_sixty_six_and_half);
                this->position.y = gryphon_sixty_seven + d;
            }
            this->rotation.x = (s32)(gryphon_three_32nds_turn * f / gryphon_ten);
            this->work.timer++;
            if (this->work.timer > 20) {
                this->enter_low_flight_mode();
                this->set_low_flight_height();
                this->rotation.x = 0;
                this->work.step = GAL_GRYPHON_SPIRAL_IN_STEP_WAIT_MOTION;
            }
            break;
        case GAL_GRYPHON_SPIRAL_IN_STEP_WAIT_MOTION:
            speed = gryphon_two_point_one;
            if (this->action_flags == GAL_GRYPHON_MOTION_KIRI) {
                this->advance_motion_entry();
            }
            break;
        }
        move_along_angle(speed, this->rotation.y);
        if (this->is_passing_frame(gryphon_five)) {
            this->spawn_ground_splash();
        }
        break;
    case ENEMY_STATE_LEAVE:
        this->flags &= ~GAL_GRYPHON_FLAG_DEFER_DEATH;
        this->enter_low_flight_mode();
        this->set_low_flight_height();
        this->rotation.x = 0;
        break;
    case 10:
    case ENEMY_STATE_PLAYER_DECIDE:
    default:
        break;
    }
}

void TBoss5Gryphon::handle_descend_state(s32 event) {
    Vec out;
    Vec at;

    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = GAL_GRYPHON_MOTION_KIRILAND;
        this->clear_intangible();
        enter_flight_mode();
        this->set_flight_height();
        this->flags |= GAL_GRYPHON_FLAG_DEFER_DEATH;
        this->update_particle_positions();
        this->work.step = GAL_GRYPHON_DESCEND_STEP_SINK;
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        switch (this->work.step) {
        case GAL_GRYPHON_DESCEND_STEP_SINK:
            move_along_angle(gryphon_one_and_half, this->rotation.y);
            TBoss8Dragon::eval_bezier_curve(boss5_gryphon_descend_bezier_points, 4, 0, &out,
                                            this->get_motion_frame() / gryphon_seventeen);
            this->position.y = out.y;
            if (this->is_passing_frame((f32)gryphon_seventeen)) {
                this->enter_ground_mode();
                this->set_ground_height();
                this->play_se(0x40032D0D);
                at.x = this->position.x;
                at.y = 0.0f;
                at.z = this->position.z;
                spawn_particle_effect_with_flags(&at, this->effect_ids[1], PARTICLE_FLAG_ANY_DISTANCE);
                TCameraCtrl::set_shake_preset(CAMERA_SHAKE_HEAVY);
                this->emit_landing_impact();
                this->work.step = GAL_GRYPHON_DESCEND_STEP_RECOVER;
            }
            break;
        case GAL_GRYPHON_DESCEND_STEP_RECOVER:
            if (this->is_motion_finished()) {
                this->advance_motion_entry();
            }
            break;
        }
        if (this->is_passing_frame((f32)gryphon_four)) {
            this->spawn_ground_splash();
        }
        break;
    case ENEMY_STATE_LEAVE:
        this->flags &= ~(GAL_GRYPHON_FLAG_DEFER_DEATH | GAL_GRYPHON_FLAG_KIRI_FLIGHT);
        this->free_parts();
        break;
    case 10:
    case ENEMY_STATE_PLAYER_DECIDE:
    default:
        break;
    }
}

void TBoss5Gryphon::handle_takeoff_state(s32 event) {
    f32 speed;
    f32 f;
    f32 d;
    s32 t;

    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = GAL_GRYPHON_MOTION_KIRI;
        this->clear_intangible();
        enter_flight_mode();
        this->set_flight_height();
        this->flags |= GAL_GRYPHON_FLAG_DEFER_DEATH;
        this->update_particle_positions();
        this->work.step = GAL_GRYPHON_TAKEOFF_STEP_CLIMB;
        this->work.timer = 0;
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        switch (this->work.step) {
        case GAL_GRYPHON_TAKEOFF_STEP_CLIMB:
            t = this->work.timer;
            speed = gryphon_two_point_three;
            if ((f32)t < *(const f32 *)&gryphon_nineteen_and_half) {
                f = (f32)t;
                d = cos_table_lookup((s32)(gryphon_quarter_turn * f / gryphon_nineteen_and_half));
                d = __fmadds(-gryphon_eighty_one_and_half, d, gryphon_eighty_one_and_half);
                this->position.y = gryphon_sixty_seven + d;
            } else {
                f = (f32)(39 - t);
                d = cos_table_lookup((s32)(gryphon_quarter_turn * f / gryphon_nineteen_and_half));
                d = __fmadds(gryphon_eighty_one_and_half, d, gryphon_eighty_one_and_half);
                this->position.y = gryphon_sixty_seven + d;
            }
            this->rotation.x = (s32)(-(gryphon_five_64ths_turn * f) / gryphon_nineteen_and_half);
            this->work.timer++;
            if (this->work.timer == 11) {
                this->requested_action = GAL_GRYPHON_MOTION_KIRIOUT;
            } else if (this->work.timer > 39) {
                this->position.y = gryphon_two_hundred_thirty;
                this->rotation.x = 0;
                this->work.step = GAL_GRYPHON_TAKEOFF_STEP_LEVEL_OFF;
            }
            if (this->is_passing_frame(gryphon_seven)) {
                this->spawn_ground_splash();
            }
            break;
        case GAL_GRYPHON_TAKEOFF_STEP_LEVEL_OFF: {
            f32 phase_speed;
            f32 base;
            speed = gryphon_quarter;
            phase_speed = this->get_motion_frame();
            base = gryphon_eleven;
            phase_speed -= base;
            d = this->frame_count - base;
            this->position.y = __fnmsubs(gryphon_fifty, sin_table_lookup((s32)(gryphon_quarter_turn * phase_speed / d)),
                                         gryphon_two_hundred_thirty);
            if (this->is_motion_finished()) {
                this->advance_motion_entry();
            }
            break;
        }
        }
        move_along_angle(speed, this->rotation.y);
        break;
    case ENEMY_STATE_LEAVE:
        this->flags &= ~(GAL_GRYPHON_FLAG_DEFER_DEATH | GAL_GRYPHON_FLAG_KIRI_FLIGHT);
        this->free_parts();
        this->position.y = gryphon_flight_height;
        this->rotation.x = 0;
        break;
    case 10:
    case ENEMY_STATE_PLAYER_DECIDE:
    default:
        break;
    }
}

void TBoss5Gryphon::update_run_in(s32 event) {
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = GAL_GRYPHON_MOTION_RUNIN;
        this->clear_intangible();
        this->enter_ground_mode();
        this->set_ground_height();
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        if (this->action_flags == GAL_GRYPHON_MOTION_RUN) {
            this->advance_motion_entry();
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case 10:
    case ENEMY_STATE_PLAYER_DECIDE:
    default:
        break;
    }
}

void TBoss5Gryphon::state_move(s32 event) {
    f32 speed;
    f32 scale;
    f32 depth;
    f32 v;
    s32 ang;
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = GAL_GRYPHON_MOTION_RUN;
        this->clear_intangible();
        this->enter_ground_mode();
        this->set_ground_height();
        this->flags |= GAL_GRYPHON_FLAG_GROUND_MOVE | GAL_GRYPHON_FLAG_KEEP_VELOCITY;
        return;
    case ENEMY_STATE_OWNER_UPDATE:
        this->refresh_target_periodically();
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        play_run_footsteps();
        this->update_velocity();
        emit_run_body_attack();
        emit_run_foot_attacks();
        v = this->get_motion_frame();
        if (v < gryphon_ten || v >= gryphon_seventeen) {
            depth = gryphon_three_quarters;
            ang = 0;
            speed = 0.0f;
            scale = gryphon_point_nine;
        } else {
            depth = gryphon_three_quarters;
            ang = 0xD0;
            speed = gryphon_one;
            scale = gryphon_point_eight_six;
        }
        if (is_passing_frame(0.5f)) {
            ang += 0x500;
            speed += gryphon_nine;
        }
        this->scale_size(scale, depth, depth);
        move_along_angle(speed, this->rotation.y);
        this->update_heading(ang);
        return;
    case ENEMY_STATE_LEAVE:
        this->flags &= ~(GAL_GRYPHON_FLAG_GROUND_MOVE | GAL_GRYPHON_FLAG_KEEP_VELOCITY);
        return;
    case 1:
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
        return;
    case ENEMY_STATE_DECIDE:
        return;
    case ENEMY_STATE_SEND_REQUEST:
        return;
    case ENEMY_STATE_RECEIVE_REQUEST:
        return;
    case ENEMY_STATE_AI_DECIDE:
        return;
    case 10:
        return;
    case ENEMY_STATE_PLAYER_DECIDE:
        return;
    }
}

void TBoss5Gryphon::update_run_out(s32 event) {
    Vec at;
    f32 v;
    f32 speed;
    f32 scale;
    f32 depth;

    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = GAL_GRYPHON_MOTION_RUNOUT;
        this->clear_intangible();
        this->enter_ground_mode();
        this->set_ground_height();
        this->flags |= GAL_GRYPHON_FLAG_GROUND_MOVE | GAL_GRYPHON_FLAG_KEEP_VELOCITY;
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        v = this->get_motion_frame();
        speed = 0.0f;
        if (v < gryphon_fifteen) {
            depth = gryphon_three_quarters;
            scale = gryphon_point_nine;
        } else {
            depth = gryphon_three_quarters;
            scale = gryphon_point_eight_six;
        }
        if (this->is_passing_frame(gryphon_three)) {
            speed += gryphon_eleven;
        }
        this->scale_size(scale, depth, depth);
        move_along_angle(speed, this->rotation.y);
        if (this->is_passing_frame(gryphon_fifteen)) {
            at.x = this->position.x;
            at.y = 0.0f;
            at.z = this->position.z;
            spawn_particle_effect_with_flags(&at, this->effect_ids[1], PARTICLE_FLAG_ANY_DISTANCE);
            this->emit_landing_impact();
            this->play_se(0x40032D0D);
        }
        if (this->is_motion_finished()) {
            this->advance_motion_entry();
        }
        break;
    case ENEMY_STATE_LEAVE:
        this->flags &= ~(GAL_GRYPHON_FLAG_GROUND_MOVE | GAL_GRYPHON_FLAG_KEEP_VELOCITY);
        break;
    case 10:
    case ENEMY_STATE_PLAYER_DECIDE:
    default:
        break;
    }
}

void TBoss5Gryphon::update_crouch_in(s32 event) {
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = GAL_GRYPHON_MOTION_HUSEIN;
        this->clear_intangible();
        this->enter_ground_mode();
        this->set_ground_height();
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        this->emit_ground_contact_attack();
        if (this->is_passing_frame(gryphon_seven)) {
            this->collider->enable_blocking_bodies(&this->position, this->rotation.y);
        }
        if (this->is_passing_frame(gryphon_one)) {
            this->play_se(0x40032D0E);
        }
        if (this->action_flags == GAL_GRYPHON_MOTION_HUSE) {
            this->advance_motion_entry();
        }
        break;
    case ENEMY_STATE_LEAVE:
        this->collider->disable_blocking_bodies();
        break;
    case 10:
    case ENEMY_STATE_PLAYER_DECIDE:
    default:
        break;
    }
}

void TBoss5Gryphon::update_crouch(s32 event) {
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = GAL_GRYPHON_MOTION_HUSE;
        this->clear_intangible();
        this->enter_ground_mode();
        this->set_ground_height();
        this->collider->enable_blocking_bodies(&this->position, this->rotation.y);
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        this->emit_ground_contact_attack();
        break;
    case ENEMY_STATE_LEAVE:
        this->collider->disable_blocking_bodies();
        break;
    case 10:
    case ENEMY_STATE_PLAYER_DECIDE:
    default:
        break;
    }
}

void TBoss5Gryphon::update_crouch_out(s32 event) {
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = GAL_GRYPHON_MOTION_HUSEOUT;
        this->clear_intangible();
        this->enter_ground_mode();
        this->set_ground_height();
        this->collider->enable_blocking_bodies(&this->position, this->rotation.y);
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        this->emit_ground_contact_attack();
        if (this->is_passing_frame(gryphon_five)) {
            this->collider->disable_blocking_bodies();
        }
        if (this->is_motion_finished()) {
            this->advance_motion_entry();
        }
        break;
    case ENEMY_STATE_LEAVE:
        this->collider->disable_blocking_bodies();
        break;
    case 10:
    case ENEMY_STATE_PLAYER_DECIDE:
    default:
        break;
    }
}

void TBoss5Gryphon::update_horn_in(s32 event) {
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = GAL_GRYPHON_MOTION_TUNOIN;
        this->clear_intangible();
        this->enter_ground_mode();
        this->set_ground_height();
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        if (this->is_passing_frame(gryphon_nineteen)) {
            this->play_se(0x4003320F);
        }
        if (this->action_flags == GAL_GRYPHON_MOTION_TUNO) {
            this->advance_motion_entry();
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case 10:
    case ENEMY_STATE_PLAYER_DECIDE:
    default:
        break;
    }
}

void TBoss5Gryphon::update_ground_lightning_attack(s32 event) {
    Vec left;
    Vec right;

    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = GAL_GRYPHON_MOTION_TUNO;
        this->clear_intangible();
        this->enter_ground_mode();
        this->set_ground_height();
        this->collider->enable_blocking_bodies(&this->position, this->rotation.y);
        this->lightning.frame = 0;
        push_matrix();
        set_matrix_identity(NULL);
        post_translate_matrix(&this->position.x);
        rotate_matrix_y(0, this->rotation.y);
        matrix_mult_vec(NULL, &gryphon_left_horn_lightning_offset, &left);
        matrix_mult_vec(NULL, &gryphon_right_horn_lightning_offset, &right);
        pop_matrix();
        this->lightning.horns[0] = TBoss5GryphonLightningHorn::spawn_ground_lightning(this, &left, this->rotation.y);
        this->lightning.horns[1] = TBoss5GryphonLightningHorn::spawn_ground_lightning(this, &right, this->rotation.y);
        this->rng.set_seed(this->motion->args.seed);
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        this->emit_ground_contact_attack();
        if (boss5_gryphon_behavior_params[2]->attack.action_level >= 2) {
            this->spawn_lightning_effect();
            apply_lightning_hit(this, &this->position, gryphon_sixty);
        }
        if (boss5_gryphon_behavior_params[2]->attack.action_level >= 4 && this->lightning.frame % 20 == 0) {
            this->fire_horn_lightning((this->lightning.frame / 20) & 1 ? 0 : 1, gryphon_four * this->rng.next_ratio());
        }
        this->spawn_ancient_trap(0x40032D11);
        this->lightning.frame++;
        break;
    case ENEMY_STATE_LEAVE:
        if (this->lightning.horns[1] != NULL) {
            this->lightning.horns[1]->queue_destruction();
            this->lightning.horns[1] = NULL;
        }
        if (this->lightning.horns[0] != NULL) {
            this->lightning.horns[0]->queue_destruction();
            this->lightning.horns[0] = NULL;
        }
        this->collider->disable_blocking_bodies();
        break;
    case 10:
    case ENEMY_STATE_PLAYER_DECIDE:
    default:
        break;
    }
}

void TBoss5Gryphon::update_horn_out(s32 event) {
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = GAL_GRYPHON_MOTION_TUNOUT;
        this->clear_intangible();
        this->enter_ground_mode();
        this->set_ground_height();
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        if (this->is_passing_frame(6.0f)) {
            this->play_se(0x40032D10);
        }
        if (this->is_motion_finished()) {
            this->advance_motion_entry();
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case 10:
    case ENEMY_STATE_PLAYER_DECIDE:
    default:
        break;
    }
}

void TBoss5Gryphon::update_offscreen_climb(s32 event) {
    f32 speed;

    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = GAL_GRYPHON_MOTION_KIRIN;
        this->clear_intangible();
        enter_flight_mode();
        this->set_flight_height();
        this->flags |= GAL_GRYPHON_FLAG_DEFER_DEATH;
        this->work.timer = 0;
        this->work.step = GAL_GRYPHON_OFFSCREEN_CLIMB_STEP_RISE;
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        switch (this->work.step) {
        case GAL_GRYPHON_OFFSCREEN_CLIMB_STEP_RISE: {
            f32 t;
            speed = gryphon_point_two_eight;
            t = this->get_motion_frame();
            this->position.y = gryphon_flight_height + gryphon_sixty * (t * t) / gryphon_twenty_five;
            if (this->is_passing_frame(gryphon_five)) {
                this->work.timer = 0;
                this->work.step = GAL_GRYPHON_OFFSCREEN_CLIMB_STEP_CLIMB;
            }
            break;
        }
        case GAL_GRYPHON_OFFSCREEN_CLIMB_STEP_CLIMB:
            this->position.y += gryphon_forty;
            speed = gryphon_point_two_eight;
            this->work.timer++;
            if (this->work.timer >= 40) {
                this->enter_offscreen_mode();
                this->set_offscreen_height();
                this->rotation.x = ANGLE_DEGREES(90);
                this->advance_motion_entry();
            }
            break;
        }
        move_along_angle(speed, this->rotation.y);
        break;
    case ENEMY_STATE_LEAVE:
        this->flags &= ~GAL_GRYPHON_FLAG_DEFER_DEATH;
        this->enter_offscreen_mode();
        this->set_offscreen_height();
        this->rotation.x = ANGLE_DEGREES(90);
        break;
    case 10:
    case ENEMY_STATE_PLAYER_DECIDE:
    default:
        break;
    }
}

void TBoss5Gryphon::update_offscreen_dive(u32 event) {
    Vec w;
    Vec v;
    Vec p;
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = GAL_GRYPHON_MOTION_KIRI;
        this->clear_intangible();
        this->enter_offscreen_mode();
        this->set_offscreen_height();
        this->flags |= GAL_GRYPHON_FLAG_DEFER_DEATH;
        this->play_se(0x4003A818);
        this->rng.set_seed(this->motion->args.seed);
        this->rotation.x = ANGLE_DEGREES(90);
        this->dive.frame = 0;
        this->dive.frame_limit = (f32)this->motion->timer - round_away_from_zero(gryphon_seventy_five);
        this->dive.fall_speed =
            gryphon_offscreen_drop / ((f32)this->motion->timer - round_away_from_zero(gryphon_thirty_two_and_half));
        this->dive.step = GAL_GRYPHON_OFFSCREEN_DIVE_STEP_LIGHTNING;
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        switch (this->dive.step) {
        case GAL_GRYPHON_OFFSCREEN_DIVE_STEP_LIGHTNING: {
            TObjPlayer *pl;
            s32 a2;
            s32 ang;
            s32 found;
            f32 r;
            f32 xx = this->position.x * this->position.x;
            f32 zz = this->position.z * this->position.z;
            if (xx + zz > gryphon_arena_radius_sq) {
                this->fire_at_angle(0x100);
            } else {
                this->update_heading(0x100);
            }
            this->update_facing(gryphon_three);
            this->position.y -= this->dive.fall_speed;
            this->rotation.z += 0x3311;
            if (this->dive.frame >= this->dive.frame_limit) {
                this->requested_action = GAL_GRYPHON_MOTION_KIRILAND;
                this->disable_motion_blend();
                this->dive.step = GAL_GRYPHON_OFFSCREEN_DIVE_STEP_PULL_UP;
            }
            found = 0;
            ang = 65536.0f * this->rng.next_ratio();
            r = this->rng.next_ratio();
            if (this->rng.next_ratio() > 0.5f) {
                pl = get_player_by_client_id((u16)((s32)(gryphon_four * this->rng.next_ratio())));
                if (pl->is_alive()) {
                    CsnHit *hit;
                    r *= gryphon_fifty;
                    do {
                        v.x = __fmadds(r, sin_table_lookup(ang), pl->position.x);
                        v.y = gryphon_fifty + pl->position.y;
                        v.z = __fmadds(r, cos_table_lookup(ang), pl->position.z);
                        hit = csnVecterUnder(&v, 0x16EF);
                        ang += ANGLE_DEGREES(45);
                    } while (hit == NULL || hit->contact->point.y > 6.0f);
                    found = 1;
                }
            }
            if (found == 0) {
                CsnHit *hit;
                r *= gryphon_three_hundred_sixty;
                do {
                    v.x = r * sin_table_lookup(ang);
                    v.y = 0.0f;
                    v.z = r * cos_table_lookup(ang);
                    hit = csnVecterUnder(&v, 0x16EF);
                    r -= gryphon_four;
                } while (hit == NULL || hit->contact->point.y > 6.0f);
            }
            {
                a2 = RADIANS_TO_ANGLE * atan2_float(v.x - this->position.x, v.z - this->position.z);
                w.x = __fmadds(gryphon_fifty, sin_table_lookup(a2), this->position.x);
                w.y = gryphon_fifty + this->position.y;
                w.z = __fmadds(gryphon_fifty, cos_table_lookup(a2), this->position.z);
            }
            if (this->dive.frame % 5 == 0) {
                TBoss5GryphonLightningWing::spawn_corner(this, &w, &v, 0x28, 0x11);
            }
            if (this->dive.frame == 20) {
                this->play_se(0x40033C12);
            }
            this->dive.frame++;
            break;
        }
        case GAL_GRYPHON_OFFSCREEN_DIVE_STEP_PULL_UP: {
            f32 s;
            this->move_along_angle(gryphon_one, this->rotation.y);
            this->position.y -= this->dive.fall_speed;
            s = this->get_motion_frame();
            this->rotation.x = __fnmsubs(gryphon_three_quarter_turn, gryphon_one - s / gryphon_seven, 65536.0f);
            this->rotation.z = gryphon_dive_roll_scale * (gryphon_seven - s) * (gryphon_seven - s);
            if (this->is_passing_frame((f32)gryphon_seven)) {
                this->rotation.x = 0;
                this->rotation.z = 0;
                this->dive.step = GAL_GRYPHON_OFFSCREEN_DIVE_STEP_SINK;
            }
            break;
        }
        case GAL_GRYPHON_OFFSCREEN_DIVE_STEP_SINK:
            this->move_along_angle(gryphon_one, this->rotation.y);
            this->position.y -= this->dive.fall_speed;
            if (this->is_passing_frame((f32)gryphon_seventeen)) {
                this->enter_ground_mode();
                this->set_ground_height();
                this->play_se(0x40032D0D);
                p.x = this->position.x;
                p.y = 0.0f;
                p.z = this->position.z;
                spawn_particle_effect_with_flags(&p, this->effect_ids[1], PARTICLE_FLAG_ANY_DISTANCE);
                TCameraCtrl::set_shake_preset(CAMERA_SHAKE_HEAVY);
                this->emit_landing_impact();
                this->dive.step = GAL_GRYPHON_OFFSCREEN_DIVE_STEP_DONE;
            }
            break;
        case GAL_GRYPHON_OFFSCREEN_DIVE_STEP_DONE:
            break;
        }
        break;
    case ENEMY_STATE_LEAVE:
        this->enter_ground_mode();
        this->set_ground_height();
        this->rotation.x = 0;
        this->rotation.z = 0;
        this->flags &= ~GAL_GRYPHON_FLAG_DEFER_DEATH;
        break;
    case ENEMY_STATE_OWNER_UPDATE:
        switch (this->dive.step) {
        case GAL_GRYPHON_OFFSCREEN_DIVE_STEP_LIGHTNING:
        case GAL_GRYPHON_OFFSCREEN_DIVE_STEP_PULL_UP:
            this->refresh_target_periodically();
            break;
        case GAL_GRYPHON_OFFSCREEN_DIVE_STEP_SINK:
        case GAL_GRYPHON_OFFSCREEN_DIVE_STEP_DONE:
            break;
        }
        break;
    case ENEMY_STATE_PLAYER_DECIDE:
        break;
    }
}

void TBoss5Gryphon::update_roar_state(s32 event) {
    Vec pos;
    Vec *bones;

    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = GAL_GRYPHON_MOTION_HOE;
        this->clear_intangible();
        this->enter_ground_mode();
        this->set_ground_height();
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        if (this->is_passing_frame(gryphon_roar_frame)) {
            bones = this->bone_positions;
            pos.x = 0.5f * (bones[1].x + bones[2].x);
            pos.y = 0.5f * (bones[1].y + bones[2].y);
            pos.z = 0.5f * (bones[1].z + bones[2].z);
            new TBoss5GryphonSnarl(&this->sub_tasks, &pos);
            TCameraCtrl::set_shake_preset(CAMERA_SHAKE_HEAVY);
            this->play_se(0x40032306);
        }
        if (this->is_motion_finished()) {
            this->advance_motion_entry();
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case 10:
    case ENEMY_STATE_PLAYER_DECIDE:
    default:
        break;
    }
}

void TBoss5Gryphon::update_howl_state(s32 event) {
    switch (event) {
    case ENEMY_STATE_ENTER:
        this->requested_action = GAL_GRYPHON_MOTION_HOUKO;
        this->clear_intangible();
        this->enter_ground_mode();
        this->set_ground_height();
        this->flags &= ~GAL_GRYPHON_FLAG_DEFER_DEATH;
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        if (this->is_passing_frame(gryphon_twelve)) {
            this->play_se(0x4003A817);
        }
        if (this->is_motion_finished()) {
            this->advance_motion_entry();
        }
        break;
    case ENEMY_STATE_LEAVE:
        this->enter_ground_mode();
        this->set_ground_height();
        break;
    case 10:
    case ENEMY_STATE_PLAYER_DECIDE:
    default:
        break;
    }
}

void TBoss5Gryphon::update_mode_idle(s32 event) {
    switch (event) {
    case ENEMY_STATE_ENTER:
        switch (this->flight_mode) {
        case GAL_GRYPHON_FLIGHT_MODE_GROUND:
            this->requested_action = GAL_GRYPHON_MOTION_STAND;
            break;
        case GAL_GRYPHON_FLIGHT_MODE_FLIGHT:
            this->requested_action = GAL_GRYPHON_MOTION_FLY;
            break;
        case GAL_GRYPHON_FLIGHT_MODE_LOW_FLIGHT:
            this->requested_action = GAL_GRYPHON_MOTION_KAKU;
            break;
        }
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        switch (this->flight_mode) {
        case GAL_GRYPHON_FLIGHT_MODE_GROUND:
            break;
        case GAL_GRYPHON_FLIGHT_MODE_FLIGHT:
            this->spawn_flight_splash();
            break;
        case GAL_GRYPHON_FLIGHT_MODE_LOW_FLIGHT:
            move_along_angle(gryphon_three, this->rotation.y);
            break;
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case 10:
    case ENEMY_STATE_PLAYER_DECIDE:
    default:
        break;
    }
}

void TBoss5Gryphon::handle_message(s32 msg) {
    switch (msg) {
    case ENEMY_STATE_ENTER:
        this->flags |= GAL_GRYPHON_FLAG_NO_BODIES;
        this->queue_destruction();
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_SEND_REQUEST:
    case ENEMY_STATE_RECEIVE_REQUEST:
    case ENEMY_STATE_OWNER_UPDATE:
    case ENEMY_STATE_AI_DECIDE:
    case 10:
    case ENEMY_STATE_PLAYER_DECIDE:
        return;
    }
}

#pragma push
#pragma pool_data off

void TBoss5Gryphon::apply_velocity() {
    Vec shot;
    Vec v;
    f32 len;
    if (this->flags & GAL_GRYPHON_FLAG_GROUND_MOVE) {
        this->position.y += this->move_velocity.y;
        this->rotation.y += this->turn_velocity;
        v.x = this->move_velocity.x;
        v.y = 0.0f;
        v.z = this->move_velocity.z;
        len = normalize_vector_xz(&v);
        this->calc_shot_position(&shot, v.x, v.z, len);
        this->try_move_actor_xz_on_ground(&shot);
    } else {
        this->position.x += this->move_velocity.x;
        this->position.y += this->move_velocity.y;
        this->position.z += this->move_velocity.z;
        this->rotation.y += this->turn_velocity;
    }
    if (!(this->flags & GAL_GRYPHON_FLAG_KEEP_VELOCITY)) {
        this->scale_size(boss5_gryphon_scale_x_table[this->flight_mode], boss5_gryphon_scale_y_table[this->flight_mode],
                         gryphon_velocity_scale_z_table[this->flight_mode]);
    }
}

#pragma pop

void TBoss5Gryphon::apply_position_correction() {
    position.x = position.x + position_correction.x;
    position.z = position.z + position_correction.z;
    position_correction.x = 0.0f;
    position_correction.y = 0.0f;
    position_correction.z = 0.0f;
}

void TBoss5Gryphon::advance_motion_timer() {
    int timer;
    Boss5GryphonMotionEntry *entry;

    if ((s16)this->mode != GAL_GRYPHON_MODE_DEMO) {
        entry = this->motion;
        timer = entry->timer;
        if (timer > 0) {
            entry->timer = timer - 1;
            if (this->motion->timer == 0) {
                advance_motion_entry();
            }
        }
    }
}

void TBoss5Gryphon::advance_motion_entry() {
    this->motion++;
    if ((s16)this->mode != this->motion->state) {
        transition_enemy_state(this->motion->state);
    }
}

s32 TBoss5Gryphon::is_motion_finished() {
    return play_speed <= 0.0f;
}

void TBoss5Gryphon::move_along_angle(f32 speed, s32 ang) {
    move_velocity.x = __fmadds(speed, sin_table_lookup(ang), move_velocity.x);
    move_velocity.z = __fmadds(speed, cos_table_lookup(ang), move_velocity.z);
}

void TBoss5Gryphon::update_facing(f32 speed) {
    update_velocity();
    move_along_angle(speed, (s32)(RADIANS_TO_ANGLE * atan2_float(destination_direction.x, destination_direction.z)));
}

void TBoss5Gryphon::turn_toward_angle_limited(s32 ang, s32 target) {
    s32 t;
    s32 v;

    t = angle_diff_s16(rotation.y, target);
    t = angle_diff_s16((s32)((f32)t * gryphon_point_six), turn_velocity);
    v = (t < -ang) ? -ang : ((t < ang) ? t : ang);
    turn_velocity = turn_velocity - v;
}

void TBoss5Gryphon::update_heading(s32 ang) {
    this->update_velocity();
    turn_toward_angle_limited(ang,
                              (s32)(RADIANS_TO_ANGLE * atan2_float(destination_direction.x, destination_direction.z)));
}

void TBoss5Gryphon::fire_at_angle(s32 ang) {
    turn_toward_angle_limited(ang, (s32)(RADIANS_TO_ANGLE * atan2_float(-position.x, -position.z)));
}

void TBoss5Gryphon::scale_size(f32 scale, f32 scale_y, f32 turn_scale) {
    this->move_velocity.x = this->move_velocity.x * scale;
    this->move_velocity.y = this->move_velocity.y * scale_y;
    this->move_velocity.z = this->move_velocity.z * scale;
    this->turn_velocity = (s32)((f32)this->turn_velocity * turn_scale);
}

void TBoss5Gryphon::refresh_target_periodically() {
    TBoss5Gryphon::update_linked_ground_position();
    if (!(this->targetRefreshCounter & 0x1F)) {
        if (enemy_validate_retained_target() != 0) {
            enemy_copy_target_destination();
        } else {
            this->set_target_destination(&boss5_gryphon_arena_center);
        }
        send_target_update();
    }
    this->targetRefreshCounter = (this->targetRefreshCounter + 1);
}

void TBoss5Gryphon::flush_pending_effect() {
    G_GalGryphonBossActions_6xA0 p;
    if ((this->flags & GAL_GRYPHON_FLAG_REMOTE_ACTION_PENDING) && this->motion >= &this->motions[1]) {
        p.init();
        init_packet_motion(&p);
        fill_action_steps(&p);
        this->flags &= ~GAL_GRYPHON_FLAG_REMOTE_ACTION_PENDING;
        copy_spawn_params(&p);
    }
}

void TBoss5Gryphon::init_packet_motion(G_GalGryphonBossActions_6xA0 *packet) {
    packet->motion.init();
}

void TBoss5Gryphon::fill_action_steps(G_GalGryphonBossActions_6xA0 *packet) {
    s32 i;
    Boss5GryphonMotionEntry *out;

    if (script_entry == NULL) {
        update_target_from_state();
    }
    out = &packet->motion;
    for (i = 0; i < 1;) {
        Boss5GryphonActionStep *step = script_entry;
        if (step->command == GAL_GRYPHON_MODE_CHOOSE_ACTION) {
            choose_next_action(step);
            continue;
        }
        if (run_action_script_step(out, step) != 0) {
            break;
        }
        i++;
        out++;
        script_entry++;
    }
}

void TBoss5Gryphon::init_state_zero() {
    play_animation_index(0);
}

void TBoss5Gryphon::set_animation_by_state() {
    flags |= GAL_GRYPHON_FLAG_DEATH_STARTED;
    switch (flight_mode) {
    default:
    case GAL_GRYPHON_FLIGHT_MODE_GROUND:
        play_animation_index(25);
        return;
    case GAL_GRYPHON_FLIGHT_MODE_FLIGHT:
        play_animation_index(26);
        return;
    case GAL_GRYPHON_FLIGHT_MODE_OFFSCREEN:
        play_animation_index(27);
        return;
    case GAL_GRYPHON_FLIGHT_MODE_LOW_FLIGHT:
        play_animation_index(28);
        return;
    }
}

void TBoss5Gryphon::play_animation_index(s32 index) {
    G_GalGryphonBossActions_6xA0 packet;
    packet.init();
    script_entry = action_scripts[index];
    init_packet_motion(&packet);
    fill_action_steps(&packet);
    copy_spawn_params(&packet);
}

void TBoss5Gryphon::update_target_from_state() {
    TBoss5Gryphon_flight_mode flight_mode;

    flight_mode = this->flight_mode;
    switch (flight_mode) {
    default:
    case GAL_GRYPHON_FLIGHT_MODE_GROUND:
        this->script_entry = this->action_scripts[16];
        return;
    case GAL_GRYPHON_FLIGHT_MODE_FLIGHT:
        this->script_entry = this->action_scripts[2];
        return;
    case GAL_GRYPHON_FLIGHT_MODE_OFFSCREEN:
        this->script_entry = this->action_scripts[24];
        return;
    case GAL_GRYPHON_FLIGHT_MODE_LOW_FLIGHT:
        this->script_entry = this->action_scripts[23];
        return;
    }
}

void TBoss5Gryphon::choose_next_action(Boss5GryphonActionStep *step) {
    f32 r;
    if (step->command != GAL_GRYPHON_MODE_CHOOSE_ACTION) {
        update_target_from_state();
        return;
    }
    r = gryphon_random_unit_scale * (f32)rand();
    switch (get_table_min(step, 0)) {
    case GAL_GRYPHON_ACTION_CHOICE_SHOCKWAVE:
        if (r < gryphon_point_six) {
            script_entry = action_scripts[2];
        } else if (r < gryphon_point_nine) {
            script_entry = action_scripts[3];
        } else {
            script_entry = action_scripts[4];
        }
        break;
    case GAL_GRYPHON_ACTION_CHOICE_FLIGHT_ATTACK:
        if ((flags & GAL_GRYPHON_FLAG_DIVE_DUE) && boss5_gryphon_behavior_params[2]->attack.action_level >= 5) {
            script_entry = action_scripts[9];
            flags &= ~GAL_GRYPHON_FLAG_DIVE_DUE;
            break;
        }
        flags |= GAL_GRYPHON_FLAG_DIVE_DUE;
        if (r < gryphon_action_probability_table_a[boss5_gryphon_behavior_params[2]->attack.action_level]) {
            script_entry = action_scripts[9];
            break;
        }
        r = (f32)hp / (f32)hpmax;
        if (gryphon_random_unit_scale * (f32)rand() <
            gryphon_action_probability_table_b[boss5_gryphon_behavior_params[2]->attack.action_level]) {
            if (gryphon_random_unit_scale * (f32)rand() < r) {
                script_entry = action_scripts[7];
            } else {
                script_entry = action_scripts[8];
            }
        } else {
            if (gryphon_random_unit_scale * (f32)rand() < r) {
                script_entry = action_scripts[5];
            } else {
                script_entry = action_scripts[6];
            }
        }
        break;
    case GAL_GRYPHON_ACTION_CHOICE_LANDING:
        if (r < gryphon_action_probability_table_a[boss5_gryphon_behavior_params[2]->attack.action_level]) {
            script_entry = action_scripts[9];
        } else {
            script_entry = action_scripts[10];
        }
        break;
    case GAL_GRYPHON_ACTION_CHOICE_GROUND_ATTACK:
        if (r < gryphon_point_three) {
            script_entry = action_scripts[11];
        } else if (r < gryphon_point_four) {
            script_entry = action_scripts[12];
        } else if (r < gryphon_point_six) {
            script_entry = action_scripts[13];
        } else if (r < gryphon_point_eight) {
            script_entry = action_scripts[14];
        } else {
            script_entry = action_scripts[15];
        }
        break;
    case GAL_GRYPHON_ACTION_CHOICE_GROUND_CHASE:
        if (r < gryphon_point_two) {
            if (boss5_gryphon_behavior_params[2]->attack.action_level >= 2) {
                script_entry = action_scripts[19];
            } else {
                script_entry = action_scripts[16];
            }
        } else if (r < gryphon_point_six) {
            if (boss5_gryphon_behavior_params[2]->attack.action_level >= 4) {
                script_entry = action_scripts[20];
            } else {
                script_entry = action_scripts[17];
            }
        } else {
            if (boss5_gryphon_behavior_params[2]->attack.action_level >= 6) {
                script_entry = action_scripts[21];
            } else {
                script_entry = action_scripts[18];
            }
        }
        break;
    case GAL_GRYPHON_ACTION_CHOICE_GROUND_TAKEOFF:
        script_entry = action_scripts[22];
        break;
    case GAL_GRYPHON_ACTION_CHOICE_SHOCKWAVE_AFTER_TAKEOFF:
        script_entry = action_scripts[4];
        break;
    }
}

s32 TBoss5Gryphon::run_action_script_step(Boss5GryphonMotionEntry *out, Boss5GryphonActionStep *step) {
    ScriptAction *actions = script_step_actions();
    ScriptAction *action;
    u32 index = step->command;

    this->copy_angle_state(out, step);
    action = actions + index;
    if (*action != NULL) {
        (this->**action)(out, step);
    }
    if (index == GAL_GRYPHON_MODE_DESTROY) {
        return 1;
    }
    return 0;
}

void TBoss5Gryphon::copy_angle_state(Boss5GryphonMotionEntry *dst, Boss5GryphonActionStep *src) {
    dst->state = src->command;
    dst->timer = rand_scaled_offset(src->base, src->spread);
}

void TBoss5Gryphon::calc_product_and_ratio(Boss5GryphonMotionEntry *motion, Boss5GryphonActionStep *step) {
    motion->args.flight.turn = calc_product(step, 0, 1);
    motion->args.flight.speed = random_float_in_table_range(step, 0);
}

void TBoss5Gryphon::calc_params(Boss5GryphonMotionEntry *motion, Boss5GryphonActionStep *step) {
    motion->args.circle.turn_rate = random_in_table_range(step, 1);
    motion->args.circle.speed = random_float_in_table_range(step, 0);
    motion->args.circle.radius = random_float_in_table_range(step, 1);
    motion->args.circle.direction = get_random_sign(step, 0);
}

void TBoss5Gryphon::calc_move_params(Boss5GryphonMotionEntry *motion, Boss5GryphonActionStep *step) {
    f32 distance;
    s32 angle;
    switch (random_in_table_range(step, 0)) {
    case GAL_GRYPHON_MOVE_TARGET_RADIAL:
        angle = (s32)(RADIANS_TO_ANGLE * atan2_float(position.x, position.z));
        distance = random_float_in_table_range(step, 1);
        motion->args.move.x = distance * sin_table_lookup(angle);
        motion->args.move.z = distance * cos_table_lookup(angle);
        break;
    case GAL_GRYPHON_MOVE_TARGET_POINT_UNUSED:
        motion->args.move.x = random_float_in_table_range(step, 1);
        motion->args.move.z = random_float_in_table_range(step, 2);
        break;
    }
    motion->args.move.speed = random_float_in_table_range(step, 0);
    motion->args.move.turn_rate = random_in_table_range(step, 1);
}

void TBoss5Gryphon::calc_attack_params(Boss5GryphonMotionEntry *motion, Boss5GryphonActionStep *step) {
    f32 radius = random_float_in_table_range(step, 1);
    motion->args.flight.radius_sq = radius * radius;
    motion->args.flight.speed = random_float_in_table_range(step, 0);
    motion->args.flight.turn = calc_product(step, 0, 1);
}

void TBoss5Gryphon::set_random_param(Boss5GryphonMotionEntry *motion) {
    motion->args.seed = (s32)(gryphon_u32_range * (gryphon_random_unit_scale * (f32)rand()));
}

#pragma push
#pragma scheduling off

f32 TBoss5Gryphon::random_float_in_table_range(Boss5GryphonActionStep *step, s32 i) {
    return random_in_range(step->floats[i].min, step->floats[i].range);
}

#pragma pop

f32 TBoss5Gryphon::random_in_range(f32 min, f32 range) {
    return __fmadds(range, gryphon_random_unit_scale * (f32)rand(), min);
}

s32 TBoss5Gryphon::random_in_table_range(Boss5GryphonActionStep *step, s32 i) {
    return (s32)random_in_range((f32)step->ints[i].min, (f32)step->ints[i].range);
}

s32 TBoss5Gryphon::get_table_min(Boss5GryphonActionStep *step, s32 i) {
    return step->ints[i].min;
}

s32 TBoss5Gryphon::rand_scaled_offset(s32 base, s32 spread) {
    return (s32)__fmadds((f32)spread, gryphon_random_unit_scale * (f32)rand(), (f32)base);
}

s32 TBoss5Gryphon::calc_product(Boss5GryphonActionStep *step, s32 sign_index, s32 range_index) {
    s32 value;

    value = random_in_table_range(step, range_index);
    return value * get_random_sign(step, sign_index);
}

s32 TBoss5Gryphon::get_random_sign(Boss5GryphonActionStep *step, s32 i) {
    s32 v;

    v = step->ints[i].min;
    if (v > 0) {
        return 1;
    }
    if (v < 0) {
        return -1;
    }
    if ((gryphon_random_unit_scale * (f32)rand()) >= 0.5f) {
        return 1;
    }
    return -1;
}

void TBoss5Gryphon::update_ground_effects() {
    Vec pts[16];
    Vec *p;
    Vec *q;
    s32 i;
    p = pts;
    VecCopy(p++, &this->bone_positions[3]);
    VecCopy(p++, &this->bone_positions[4]);
    VecCopy(p++, &this->bone_positions[5]);
    VecCopy(p, &this->bone_positions[6]);
    p[1].x = __fmadds(2.0f, this->bone_positions[3].x, this->bone_positions[4].x) / gryphon_three;
    p[1].y = __fmadds(2.0f, this->bone_positions[3].y, this->bone_positions[4].y) / gryphon_three;
    p[1].z = __fmadds(2.0f, this->bone_positions[3].z, this->bone_positions[4].z) / gryphon_three;
    p[2].x = __fmadds(2.0f, this->bone_positions[4].x, this->bone_positions[3].x) / gryphon_three;
    p[2].y = __fmadds(2.0f, this->bone_positions[4].y, this->bone_positions[3].y) / gryphon_three;
    p[2].z = __fmadds(2.0f, this->bone_positions[4].z, this->bone_positions[3].z) / gryphon_three;
    p[3].x = 0.5f * (this->bone_positions[4].x + this->bone_positions[5].x);
    p[3].y = 0.5f * (this->bone_positions[4].y + this->bone_positions[5].y);
    p[3].z = 0.5f * (this->bone_positions[4].z + this->bone_positions[5].z);
    p[4].x = 0.5f * (this->bone_positions[5].x + this->bone_positions[6].x);
    p[4].y = 0.5f * (this->bone_positions[5].y + this->bone_positions[6].y);
    p[4].z = 0.5f * (this->bone_positions[5].z + this->bone_positions[6].z);
    p += 5;
    VecCopy(p++, &this->bone_positions[7]);
    VecCopy(p++, &this->bone_positions[8]);
    VecCopy(p++, &this->bone_positions[9]);
    VecCopy(p, &this->bone_positions[10]);
    p[1].x = __fmadds(2.0f, this->bone_positions[7].x, this->bone_positions[8].x) / gryphon_three;
    p[1].y = __fmadds(2.0f, this->bone_positions[7].y, this->bone_positions[8].y) / gryphon_three;
    p[1].z = __fmadds(2.0f, this->bone_positions[7].z, this->bone_positions[8].z) / gryphon_three;
    p[2].x = __fmadds(2.0f, this->bone_positions[8].x, this->bone_positions[7].x) / gryphon_three;
    p[2].y = __fmadds(2.0f, this->bone_positions[8].y, this->bone_positions[7].y) / gryphon_three;
    p[2].z = __fmadds(2.0f, this->bone_positions[8].z, this->bone_positions[7].z) / gryphon_three;
    p[3].x = 0.5f * (this->bone_positions[8].x + this->bone_positions[9].x);
    p[3].y = 0.5f * (this->bone_positions[8].y + this->bone_positions[9].y);
    p[3].z = 0.5f * (this->bone_positions[8].z + this->bone_positions[9].z);
    p[4].x = 0.5f * (this->bone_positions[9].x + this->bone_positions[10].x);
    p[4].y = 0.5f * (this->bone_positions[9].y + this->bone_positions[10].y);
    p[4].z = 0.5f * (this->bone_positions[9].z + this->bone_positions[10].z);
    q = pts;
    for (i = 0; i < ARRAY_COUNT(pts); i++, q++) {
        CsnHit *hit = csnVecterUnder(q, 0x16EF);
        if (hit == NULL) {
            q->y = gryphon_negative_thousand;
        } else {
            f32 y = hit->contact->point.y;
            if (y > 6.0f) {
                q->y = 6.0f;
            } else {
                q->y = y;
            }
        }
        if (this->parts[i] == NULL) {
            this->parts[i] =
                spawn_continuous_particle_effect_with_flags(q, this->effect_ids[5], PARTICLE_FLAG_ANY_DISTANCE);
        } else {
            this->parts[i]->set_position(q);
        }
    }
}

void TBoss5Gryphon::enable_particles() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(this->parts); i++) {
        if (this->parts[i] != 0) {
            this->parts[i]->set_position(&gryphon_particle_enable_pos);
            this->parts[i]->enable();
        }
    }
}

void TBoss5Gryphon::destroy_parts() {
    s32 i;
    for (i = ARRAY_COUNT(this->parts) - 1; i >= 0; i--) {
        if (this->parts[i] != 0) {
            this->parts[i]->queue_destruction();
            this->parts[i] = 0;
        }
    }
}

void TBoss5Gryphon::update_low_flight_particles() {
    Vec pos;
    Angle3 rot;
    pos.x = __fmadds(gryphon_forty, sin_table_lookup(rotation.y), bone_positions[11].x);
    pos.y = bone_positions[11].y;
    pos.z = __fmadds(gryphon_forty, cos_table_lookup(rotation.y), bone_positions[11].z);
    rot.x = 0;
    rot.y = rotation.y;
    rot.x = ANGLE_DEGREES(90);

    if (particles[0] == NULL) {
        particles[0] = spawn_continuous_particle_effect_with_flags(
            &pos, effect_ids[6], PARTICLE_FLAG_REFRACTION | PARTICLE_FLAG_ANY_DISTANCE);
        particles[0]->set_direction(&rot);
    } else {
        particles[0]->set_position(&pos);
        particles[0]->set_direction(&rot);
    }
    if (particles[1] == NULL) {
        particles[1] = spawn_continuous_particle_effect_with_flags(&pos, effect_ids[7], PARTICLE_FLAG_ANY_DISTANCE);
    } else {
        particles[1]->set_position(&pos);
    }
    if (particles[2] == NULL) {
        particles[2] = spawn_continuous_particle_effect_with_flags(&pos, effect_ids[8], PARTICLE_FLAG_ANY_DISTANCE);
        particles[2]->set_direction(&rot);
    } else {
        particles[2]->set_position(&pos);
        particles[2]->set_direction(&rot);
    }
}

void TBoss5Gryphon::update_particle_positions() {
    if (particles[0] != NULL) {
        particles[0]->set_position(&gryphon_particle_position_vec);
        particles[0]->enable();
    }
    if (particles[1] != NULL) {
        particles[1]->set_position(&gryphon_particle_position_vec);
        particles[1]->enable();
    }
    if (particles[2] != NULL) {
        particles[2]->set_position(&gryphon_particle_position_vec);
        particles[2]->enable();
    }
}

void TBoss5Gryphon::free_parts() {
    if (particles[2] != NULL) {
        particles[2]->queue_destruction();
        particles[2] = NULL;
    }
    if (particles[1] != NULL) {
        particles[1]->queue_destruction();
        particles[1] = NULL;
    }
    if (particles[0] != NULL) {
        particles[0]->queue_destruction();
        particles[0] = NULL;
    }
}

s32 TBoss5Gryphon::is_sphere_in_camera_cone(Vec *point, f32 radius) {
    Vec dir;
    f32 dist;
    f32 cos_limit;
    VecCopy(&dir, point);
    dir.y = 0.0f;
    subtract_vector(&dir, &boss5_gryphon_camera_pos_vec);
    dist = normalize_vector_xz(&dir);
    if (dist + radius < boss5_gryphon_camera_player_distance) {
        cos_limit = dist * (gryphon_one / newton_sqrtf(__fmadds(dist, dist, radius * radius)));
        if (vec3_dot(&dir, (Vec *)boss5_gryphon_direction_vec) >= cos_limit) {
            return 1;
        }
    }
    return 0;
}

extern "C" {

void TBoss5Gryphon::capture_bone_node(NJS_OBJECT *) {
    Vec *pos;
    if (boss5_gryphon_render_node_index == boss5_gryphon_bone_capture_node_indices[boss5_gryphon_bone_capture_index]) {
        pos = boss5_gryphon_bone_capture_output;
        boss5_gryphon_bone_capture_output = pos + 1;
        forward_transform_to_view(&boss5_gryphon_bone_capture_origin, pos);
        boss5_gryphon_bone_capture_index += 1;
    }
    boss5_gryphon_render_node_index += 1;
}
}

void TBoss5Gryphon::draw_body() {
    boss5_gryphon_render_node_index = 0;
    boss5_gryphon_bone_capture_index = 0;
    boss5_gryphon_bone_capture_output = this->bone_positions;
    boss5_gryphon_render_flags = this->flags;
    set_chunk_model_node_callback(capture_bone_node);
    push_matrix();
    set_motion_packed_rotation();
    post_translate_matrix(&this->position.x);
    rotate_matrix_y(0, this->rotation.y);
    rotate_matrix_x(0, this->rotation.x);
    rotate_matrix_z(0, this->rotation.z);
    scale_matrix(0, 2.0f, 2.0f, 2.0f);
    draw_motion(this->model, this->current_motion, this->get_motion_frame());
    clear_motion_packed_rotation();
    pop_matrix();
    set_chunk_model_node_callback(0);
}

void TBoss5Gryphon::copy_bone_positions() {
    s32 i;
    Vec *d = this->body_points;
    for (i = 0; i < ARRAY_COUNT(gryphon_bone_copy_index_table); i++) {
        VecCopy(d, &this->bone_positions[gryphon_bone_copy_index_table[i]]);
        d++;
    }
}

void TBoss5Gryphon::snap_to_ground_height() {
    if (flight_mode == GAL_GRYPHON_FLIGHT_MODE_GROUND) {
        position.y = gryphon_ground_height;
    }
}

void TBoss5Gryphon::render() {
    s32 view = 0;
    if (check_demo_mode()) {
        this->render_demo();
        return;
    }
    if (is_split_screen()) {
        view = TCameraCtrl::get_camera_mode();
    }
    if (this->defer_render() != 0) {
        snap_to_ground_height();
        this->draw_body();
        this->copy_bone_positions();
        if (!this->renderFadeStates[view].isFading()) {
            this->render_with_fade(view);
        }
        this->render_nodes_with_flag();
    } else if (this->renderFadeStates[view].isFading()) {
        this->render_with_fade(view);
    }
}

void TBoss5Gryphon::render_shadows() {
    if (!check_demo_mode()) {
        render_model();
    }
}

void TBoss5Gryphon::render_model() {
    NJS_OBJECT *body_model;

    push_matrix();
    post_translate_matrix(&this->position.x);
    rotate_matrix_y(0, this->rotation.y);
    rotate_matrix_x(0, this->rotation.x);
    rotate_matrix_z(0, this->rotation.z);
    scale_matrix(0, 2.0f, 2.0f, 2.0f);
    body_model = this->model;
    this->model = boss5_gryphon_body_bml_resource->models[1].model;
    TObjMotion::draw();
    this->model = body_model;
    pop_matrix();
}

void TBoss5Gryphon::render_with_fade(s32 fade_index) {
    RenderFadeState *fade;
    set_texture_list(this->texlist);
    TObjEneDD::enable_model_depth_write();
    saved_model_render_flags = model_render_flags;
    set_material_alpha_compare_reference(0);
    if (blocks_camera_view() != 0) {
        this->renderFadeStates[fade_index].fadeOut();
    } else {
        this->renderFadeStates[fade_index].restore();
    }
    fade = &this->renderFadeStates[fade_index];
    if (fade->isFading()) {
        fade->set_flags_and_apply_damage_color();
    }
    push_matrix();
    post_translate_matrix(&this->position.x);
    rotate_matrix_y(0, this->rotation.y);
    rotate_matrix_x(0, this->rotation.x);
    rotate_matrix_z(0, this->rotation.z);
    scale_matrix(0, 2.0f, 2.0f, 2.0f);
    toggle_particle_effect();
    draw();
    end_effect_render();
    current_scene_light->debug_scene_light_hook();
    pop_matrix();
    set_chunk_material_override_pair(NJD_FST_MASK, 0);
    set_material_alpha_compare_reference(0xBF);
    model_render_flags = saved_model_render_flags;
}

s32 TBoss5Gryphon::blocks_camera_view() {
    Vec cam;
    Vec dir;
    f32 len;
    TObjCollidable *pl;
    s32 i;
    if (camera_ctrl_instance == 0) {
        return 0;
    }
    if (mode == GAL_GRYPHON_MODE_DEMO) {
        return 0;
    }
    if (get_flag_bit6() != 0) {
        return 0;
    }
    if (flight_mode != GAL_GRYPHON_FLIGHT_MODE_GROUND) {
        return 0;
    }
    pl = find_entity_by_id(TCameraCtrl::get_camera_target_id(-1));
    if (pl == 0) {
        return 0;
    }
    VecCopy(&cam, &camera_ctrl_instance->pos);
    cam.y = 0.0f;
    VecCopy(&dir, &pl->position);
    subtract_vector(&dir, &cam);
    dir.y = 0.0f;
    len = normalize_vector_xz(&dir);
    VecCopy(&boss5_gryphon_camera_pos_vec, &cam);
    VecCopy((Vec *)boss5_gryphon_direction_vec, &dir);
    boss5_gryphon_camera_player_distance = len;
    for (i = 0; i < 4; i++) {
        if (is_sphere_in_camera_cone(&bone_positions[boss5_gryphon_point_index_table[i]], gryphon_twelve)) {
            return 1;
        }
    }
    return 0;
}

void TBoss5Gryphon::render_nodes_with_flag() {
    s32 saved_flags;

    saved_flags = model_render_flags;
    saved_model_render_flags = saved_flags;
    model_render_flags = saved_flags | 0x400;
    this->sub_tasks.render_nodes();
    model_render_flags = saved_model_render_flags;
}

extern "C" {

// Strikes a lightning wing from the left or right horn at a player in its arc, else at the ground beside the boss.
void TBoss5Gryphon::fire_horn_lightning(s32 left, s32 client_id) {
    Vec pos;
    Vec mid;
    Vec out;
    Vec tmp;
    f32 r;
    s32 ang;
    CsnHit *hit;

    r = this->rng.next_ratio();
    r = __fmadds(100.0f, r, 100.0f);
    ang = (s32)__fmadds(45056.0f, this->rng.next_ratio(), (f32)this->rotation.y);
    if (left != 0) {
        if (this->lightning.horns[0] == NULL)
            return;
        this->lightning.horns[0]->get_start_position(&pos);
    } else {
        if (this->lightning.horns[1] == NULL)
            return;
        this->lightning.horns[1]->get_start_position(&pos);
    }
    if (this->get_player_pos_in_arc(left, client_id, &pos, &out) == 0) {
        if (left != 0) {
            ang += 20480.0f;
        }
        out.x = __fmadds(r, sin_table_lookup(ang), this->position.x);
        out.y = this->position.y;
        out.z = __fmadds(r, cos_table_lookup(ang), this->position.z);
        VecCopy(&tmp, &out);
        hit = csnVecterUnder(&tmp, 0x16EF);
        if (hit == NULL || hit->contact->point.y > 6.0f) {
            out.x = __fmadds(100.0f, sin_table_lookup(ang), this->position.x);
            out.y = this->position.y;
            out.z = __fmadds(100.0f, cos_table_lookup(ang), this->position.z);
        }
    }
    mid.x = 0.5f * (pos.x + out.x);
    mid.y = 250.0f + pos.y;
    mid.z = 0.5f * (pos.z + out.z);
    TBoss5GryphonLightningWing::spawn(this, &pos, &mid, &out, 0x14, 0x11);
}
}

s32 TBoss5Gryphon::get_player_pos_in_arc(s32 left, s32 client_id, Vec *org, Vec *out) {
    TObjPlayer *p;
    f32 dx;
    f32 dz;
    f32 px;
    f32 pz;
    s32 ang;

    p = get_player_by_client_id(client_id);
    if (p == 0) {
        return 0;
    }
    pz = p->position.z;
    px = p->position.x;
    dz = pz - this->position.z;
    dx = px - this->position.x;
    if (__fmadds(dx, dx, dz * dz) < 10000.0f) {
        return 0;
    }
    ang = angle_diff_s16((s32)(RADIANS_TO_ANGLE * atan2_float(px - org->x, pz - org->z)), this->rotation.y);
    if (left != 0) {
        if ((f32)(s32)(u16)ang > 45056.0f) {
            return 0;
        }
    } else {
        if ((f32)(s32)(u16)ang < 20480.0f) {
            return 0;
        }
    }
    VecCopy(out, &p->position);
    return 1;
}

void TBoss5Gryphon::run_demo_task() {
    get_target_info();
}

// parameters[0] holds the demo's action and parameters[1] its frame.
void TBoss5Gryphon::render_demo() {
    NJS_MOTION *anim;
    f32 frame;
    s32 action;
    if (this->update_object_view_visibility(400.0f, 20.0f) != 0) {
        set_texture_list(this->texlist);
        push_matrix();
        post_translate_matrix(&this->position.x);
        rotate_matrix_y(0, this->rotation.y);
        push_matrix();
        scale_matrix(0, 8.0f, 2.0f, 8.0f);
        pop_matrix();
        scale_matrix(0, 2.0f, 2.0f, 2.0f);
        model_render_flags &= ~0x400;
        action = (s32)this->parameters[0];
        if (action < 0) {
            action = 0;
        } else if (action >= 27) {
            action = 26;
        }
        anim = this->motion_list[this->action_table[action].motion].motion;
        frame = this->parameters[1];
        if (frame < 0.0f) {
            frame = 0.0f;
        } else {
            u32 n = anim->nbFrame;
            if (frame > (n - 1)) {
                frame = (f32)n;
            }
        }
        draw_model_motion(this->model, anim, frame);
        current_scene_light->debug_scene_light_hook();
        pop_matrix();
    }
}
