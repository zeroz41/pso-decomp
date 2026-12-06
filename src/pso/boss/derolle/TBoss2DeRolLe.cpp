#include "pso/system/memory.h"
#include "pso/boss/derolle/TBoss2DeRolLe.h"
#include "pso/system/EnemyBmlResource.h"
#include "pso/system/BmlResource.h"
#include "pso/system/NinjaTypes.h"
#include "pso/effect/particle/ParticleFactory.h"
#include <ginja/MotionContext.h>
#include "AngleUnits.h"
#include "ArrayCount.h"
#include "pso/system/ControllerInputState.h"
#include "pso/enemy/EnemyStateEvent.h"
#include "pso/enemy/EnemyRtIndex.h"

struct NJS_OBJECT;

#include "pso/math/FloatRounding.h"

#include "pso/enemy/TObjEnemy.h"

#include <ginja/ChunkModelNodeCallback.h>

#include "pso/system/vector.h"
#include <ginja/MatrixTransforms.h>

#include "pso/network/protocol/protocol_types.h"

#include "pso/network/TGameProtocol.h"
#include "pso/network/protocol/protocol.h"
#include "pso/object/TObjControl.h"

#include "types.h"
#include "clib/fp_convert.h"

#include "pso/camera/CameraPlayback.h"

#include "pso/render/NinjaUtil.h"

#include "pso/system/PadRumble.h"

#include "pso/boss/DragonAttackParams.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/system/GameModeQueries.h"

#include "pso/enemy/dd/TObjEneDD_ST.h"

#include "pso/player/TObjPlayer.h"

#include "pso/object/base/TObjChara.h"

#include "pso/ui/hud/TRaderMapCore.h"

#include "pso/object/base/TObjMotion.h"

#include "pso/boss/derolle/TBoss2DeRolLe.h"

#include "pso/boss/derolle/TBoss2MotionProfile.h"

#include <ginja/MatrixReflect.h>

#include <ginja/AngleLookup.h>

#include <ginja/ProjectedStripDraw.h>

#include <ginja/MatrixStack.h>

#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"

#include "pso/effect/TBreakUpMdl.h"

#include "pso/boss/derolle/TBoss2Tentacle.h"

#include "pso/object/TObjEZRopeBase.h"

#include "pso/system/task/TObject.h"
#include "pso/boss/derolle/TBoss2PhotonPad.h"
#include "pso/boss/derolle/TBoss2LaserLight.h"
#include "pso/system/SoundEffect.h"
#include "pso/boss/TBoss2DeRolLeLaserTrail.h"

#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/boss/derolle/TBoss2BreakUp.h"
#include <ginja/ChunkModelDraw.h>
#include "pso/render/model_render_state.h"

#include "pso/boss/derolle/TBoss2Fin.h"

#include "pso/boss/derolle/TBoss2Joint.h"

#include "pso/boss/derolle/TBoss2Mine.h"
#include "pso/system/ControllerInput.h"

#include "pso/boss/derolle/TBoss2TargetMine.h"

#include "pso/boss/derolle/TBoss2FloorMine.h"
#include "pso/enemy/AttackTargetHistory.h"
#include <ginja/MatrixVector.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include <ginja/DebugFont.h>
#include "pso/camera/CameraHelpers.h"
#include "pso/audio/SoundRequests.h"
#include "pso/audio/MusicControl.h"
#include "pso/map/CsnQuery.h"
#include "pso/system/task/TMainTask.h"
#include "pso/object/base/ActorCollision.h"

#include "pso/boss/volopt/TBoss3Volopt.h"

#include "pso/boss/darkfalz/TBoss4DarkFalz.h"

#include "pso/boss/darkfalz/TBoss4Type2.h"

#include "pso/boss/goldragon/TBoss8Dragon.h"

#include "pso/boss/derolle/TObjBoss2CeilJunk.h"

#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/boss/derolle/TObjBoss2RaftSplash.h"

#include "pso/enemy/berura/TObjEneRe7Berura.h"

#include "pso/camera/TCameraCtrl.h"

#include "pso/network/TLobby.h"

#include "pso/ui/hud/TNowLoading.h"

#include "pso/ui/window/TWindowCtrl.h"

#include <ginja/TextureState.h>

#include "pso/system/BmlResourceDescriptor.h"

#include <stddef.h>

// The model nodes whose positions derolle_capture_node_points records into node_positions, -1 ended.
const s32 derolle_position_node_ids[21] = {
    24, 26, 28, 29, 30, 31, 34, 69, 74, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, -1,
};

const Vec TBoss2DeRolLe::position_point_table[4] = {
    { -175.0f, 7.0f, 25.0f },
    { 0.0f, 7.0f, 500.0f },
    { 175.0f, 7.0f, 25.0f },
    { 0.0f, 7.0f, -250.0f },
};

const DragonAttackParams derolle_effect_params = { 0, 0.0f, 8.0f, { 5.0f, 1 } };

// inferred: the five mine positions load_resources grounds into TBoss2DeRolLe::mine_ground_targets
const Vec derolle_mine_offsets[5] = {
    { 0.0f, 0.0f, 0.0f },    { 45.0f, 0.0f, 30.0f },   { 45.0f, 0.0f, -30.0f },
    { -45.0f, 0.0f, 30.0f }, { -45.0f, 0.0f, -30.0f },
};

// inferred: the effect handle_laser_attack_state spawns where the laser hits
const DragonAttackParams derolle_laser_hit_effect_params = { 0, 120.0f, 16.0f, { 20.0f, 1 } };

s32 de_rol_le_base_param_ids[1] = { 15 };

s32 de_rol_le_resistance_param_ids[1] = { 15 };

// inferred: the ids load_resources passes to dispatch_shared_handler_a, the
// counterpart of TBoss2DeRolLe::shared_handler_id_table (dispatch_shared_handler_b)
s32 de_rol_le_shared_handler_a_ids[1] = { 15 };

// The four points matrix_mult_vec_array places along a breakup piece (derolle_capture_node_points).
Vec derolle_part_transform_template[4] = {
    { 0.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 1.0f },
    { 0.0f, 0.0f, 4.0f },
    { 0.0f, 0.0f, 13.0f },
};

s32 derolle_action_mode_sequence_table[44] = {
    DE_ROL_LE_MODE_INTRO_CAMERA,
    DE_ROL_LE_MODE_TRAVEL_0_TO_1,
    DE_ROL_LE_MODE_LAUNCH_FLOOR_MINES,
    DE_ROL_LE_MODE_TRAVEL_1_TO_2,
    DE_ROL_LE_MODE_PHOTON_PADS_AT_2,
    DE_ROL_LE_MODE_TRAVEL_2_TO_3,
    DE_ROL_LE_MODE_TRAVEL_3_TO_0,
    DE_ROL_LE_MODE_BITE_AT_0,
    DE_ROL_LE_MODE_TENTACLE_VOLLEY_AT_0,
    DE_ROL_LE_MODE_ROLL_DIVE_AT_0,
    DE_ROL_LE_MODE_TRAVEL_0_TO_1,
    DE_ROL_LE_MODE_TRAVEL_1_TO_2,
    DE_ROL_LE_MODE_PHOTON_PADS_AT_2,
    DE_ROL_LE_MODE_TRAVEL_2_TO_3,
    DE_ROL_LE_MODE_FORWARD_JUMP,
    DE_ROL_LE_MODE_LAUNCH_TARGET_MINES,
    DE_ROL_LE_MODE_TRAVEL_1_TO_0,
    DE_ROL_LE_MODE_PHOTON_PADS_AT_0,
    DE_ROL_LE_MODE_SIDE_JUMP_0_TO_2,
    DE_ROL_LE_MODE_BITE_AT_2,
    DE_ROL_LE_MODE_TENTACLE_VOLLEY_AT_2,
    DE_ROL_LE_MODE_ROLL_DIVE_AT_2,
    DE_ROL_LE_MODE_TRAVEL_2_TO_3,
    DE_ROL_LE_MODE_CEILING_PASS,
    DE_ROL_LE_SEQUENCE_STEP_TRAVEL_1_TO_SIDE,
    DE_ROL_LE_SEQUENCE_STEP_TRAVEL_SIDE_TO_3,
    DE_ROL_LE_MODE_CEILING_ATTACK,
    DE_ROL_LE_MODE_LASER_ATTACK,
    DE_ROL_LE_MODE_LASER_ATTACK,
    DE_ROL_LE_MODE_LASER_ATTACK,
    DE_ROL_LE_MODE_LASER_ATTACK,
    DE_ROL_LE_MODE_SURFACE,
    DE_ROL_LE_SEQUENCE_STEP_TRAVEL_3_TO_SIDE,
    DE_ROL_LE_SEQUENCE_STEP_TRAVEL_SIDE_TO_1,
    DE_ROL_LE_SEQUENCE_STEP_LAUNCH_MINES,
    DE_ROL_LE_SEQUENCE_STEP_TRAVEL_1_TO_SIDE,
    DE_ROL_LE_SEQUENCE_STEP_TRAVEL_SIDE_TO_3,
    DE_ROL_LE_MODE_CEILING_ATTACK,
    DE_ROL_LE_MODE_LASER_ATTACK,
    DE_ROL_LE_MODE_LASER_ATTACK,
    DE_ROL_LE_MODE_LASER_ATTACK,
    DE_ROL_LE_MODE_LASER_ATTACK,
    DE_ROL_LE_MODE_SURFACE_SET_TUNNEL_FLAG,
    DE_ROL_LE_SEQUENCE_STEP_RESTART,
};

s32 derolle_action_sequence_table[50] = {
    DE_ROL_LE_MODE_INTRO_CAMERA,
    DE_ROL_LE_SEQUENCE_STEP_PHOTON_PADS,
    DE_ROL_LE_SEQUENCE_STEP_BITE,
    DE_ROL_LE_SEQUENCE_STEP_TENTACLE_VOLLEY,
    DE_ROL_LE_SEQUENCE_STEP_ROLL_DIVE,
    DE_ROL_LE_SEQUENCE_STEP_TRAVEL_SIDE_TO_3,
    DE_ROL_LE_MODE_FORWARD_JUMP,
    DE_ROL_LE_SEQUENCE_STEP_LAUNCH_MINES,
    DE_ROL_LE_SEQUENCE_STEP_TRAVEL_1_TO_SIDE,
    DE_ROL_LE_SEQUENCE_STEP_PHOTON_PADS,
    DE_ROL_LE_SEQUENCE_STEP_SIDE_JUMP,
    DE_ROL_LE_SEQUENCE_STEP_BITE,
    DE_ROL_LE_SEQUENCE_STEP_TENTACLE_VOLLEY,
    DE_ROL_LE_SEQUENCE_STEP_ROLL_DIVE,
    DE_ROL_LE_SEQUENCE_STEP_SIDE_JUMP,
    DE_ROL_LE_SEQUENCE_STEP_TRAVEL_SIDE_TO_3,
    DE_ROL_LE_MODE_CEILING_PASS,
    DE_ROL_LE_SEQUENCE_STEP_TRAVEL_1_TO_SIDE,
    DE_ROL_LE_SEQUENCE_STEP_PHOTON_PADS,
    DE_ROL_LE_SEQUENCE_STEP_SIDE_JUMP,
    DE_ROL_LE_SEQUENCE_STEP_PHOTON_PADS,
    DE_ROL_LE_SEQUENCE_STEP_SIDE_JUMP,
    DE_ROL_LE_SEQUENCE_STEP_PHOTON_PADS,
    DE_ROL_LE_SEQUENCE_STEP_TRAVEL_SIDE_TO_3,
    DE_ROL_LE_MODE_CEILING_ATTACK,
    DE_ROL_LE_MODE_LASER_ATTACK,
    DE_ROL_LE_MODE_LASER_ATTACK,
    DE_ROL_LE_MODE_LASER_ATTACK,
    DE_ROL_LE_MODE_LASER_ATTACK,
    DE_ROL_LE_MODE_LASER_ATTACK,
    DE_ROL_LE_MODE_SURFACE,
    DE_ROL_LE_MODE_FORWARD_JUMP,
    DE_ROL_LE_SEQUENCE_STEP_LAUNCH_MINES,
    DE_ROL_LE_SEQUENCE_STEP_TRAVEL_1_TO_SIDE,
    DE_ROL_LE_SEQUENCE_STEP_PHOTON_PADS,
    DE_ROL_LE_SEQUENCE_STEP_BITE,
    DE_ROL_LE_SEQUENCE_STEP_TENTACLE_VOLLEY,
    DE_ROL_LE_SEQUENCE_STEP_ROLL_DIVE,
    DE_ROL_LE_SEQUENCE_STEP_PHOTON_PADS,
    DE_ROL_LE_SEQUENCE_STEP_TRAVEL_SIDE_TO_3,
    DE_ROL_LE_MODE_CEILING_ATTACK,
    DE_ROL_LE_MODE_LASER_ATTACK,
    DE_ROL_LE_MODE_LASER_ATTACK,
    DE_ROL_LE_MODE_LASER_ATTACK,
    DE_ROL_LE_MODE_LASER_ATTACK,
    DE_ROL_LE_MODE_LASER_ATTACK,
    DE_ROL_LE_MODE_LASER_ATTACK,
    DE_ROL_LE_MODE_LASER_ATTACK,
    DE_ROL_LE_MODE_SURFACE_SET_TUNNEL_FLAG,
    DE_ROL_LE_SEQUENCE_STEP_RESTART,
};

s32 TBoss2DeRolLe::shared_handler_id_table[3] = { 15, 16, 17 };

EnemyMoveParams boss2_derolle_movement = { 225.0f, 0.0f, 0x600, { 0, 0, 0, 0 } };

// clang-format off
CollisionBody boss2_derolle_collision_bodies[3] = {
    { { 0.0f, 0.0f, 0.0f }, 25.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 10.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 10.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on

const char *bm_boss2_de_rol_le_model_names[8] = {
    "boss2_b_derorure_fin_b.nj",    "boss2_b_derorure_fin_a.nj",
    "boss2_b_derorure_body.nj",     "boss2_b_derorure_sting.nj",
    "boss2_b_derorure_tentacle.nj", "boss2_b_helm_break.nj",
    "boss2_b_shell_break.nj",       NULL,
};

const char *bm_boss2_de_rol_le_motion_names[19] = {
    "beam02_boss2_b_body.njm",
    "beamwait_boss2_b_body.njm",
    "beam_a_boss2_b_body.njm",
    "beam_b_boss2_b_body.njm",
    "beam_c_boss2_b_body.njm",
    "bite_lloop_boss2_b_body.njm",
    "bite_rloop_boss2_b_body.njm",
    "die_boss2_b_body.njm",
    "enter_boss2_b_body.njm",
    "fd02_boss2_b_body.njm",
    "fjump_boss2_b_body.njm",
    "forward_boss2_b_body.njm",
    "lrjump_boss2_b_body.njm",
    "l_bite_boss2_b_body.njm",
    "rljump_boss2_b_body.njm",
    "r_bite_boss2_b_body.njm",
    "scatter_boss2_b_body.njm",
    "tloop_boss2_b_tentacle.njm",
    NULL,
};

BmlResourceDescriptor boss2_derolle_bml_descriptor = {
    "bm_boss2_de_rol_le.bml", bm_boss2_de_rol_le_model_names, bm_boss2_de_rol_le_motion_names, 7, 18,
};

TObjMotionAction boss2_derolle_action_table[DE_ROL_LE_MOTION_COUNT] = {
    { MOTION_MODE_ONCE, 0, 8, 0.8f, ACTION_NO_BLEND_IN | ACTION_NO_BLEND_OUT },
    { MOTION_MODE_LOOP, 0, 11, 0.6f, 0 },
    { MOTION_MODE_LOOP, 0, 9, 1.0f, 0 },
    { MOTION_MODE_ONCE, 0, 0, 0.4f, 0 },
    { MOTION_MODE_CHAIN, DE_ROL_LE_MOTION_FORWARD, 10, 0.3f, 0 },
    { MOTION_MODE_CHAIN, DE_ROL_LE_MOTION_FORWARD, 14, 0.5f, 0 },
    { MOTION_MODE_CHAIN, DE_ROL_LE_MOTION_FORWARD, 12, 0.5f, 0 },
    { MOTION_MODE_CHAIN, DE_ROL_LE_MOTION_BITE_RLOOP, 15, 0.28f, 0 },
    { MOTION_MODE_CHAIN, DE_ROL_LE_MOTION_BITE_LLOOP, 13, 0.28f, 0 },
    { MOTION_MODE_LOOP, 0, 6, 2.0f, 0 },
    { MOTION_MODE_LOOP, 0, 5, 2.0f, 0 },
    { MOTION_MODE_ONCE, 0, 16, 0.6f, 0 },
    { MOTION_MODE_CHAIN, DE_ROL_LE_MOTION_BEAMWAIT, 2, 0.4f, 0 },
    { MOTION_MODE_ONCE, 0, 3, 0.3f, 0 },
    { MOTION_MODE_CHAIN, DE_ROL_LE_MOTION_FORWARD, 4, 0.4f, 0 },
    { MOTION_MODE_LOOP, 0, 1, 0.5f, 0 },
    { MOTION_MODE_ONCE, 0, 7, 0.7f, 0 },
};

s32 boss2_derolle_particle_node_indices[3] = { 0, 5, 9 };

f32 boss2_derolle_particle_limits[3] = { 32.0f, 30.0f, 30.0f };

const char *boss2_de_rol_le_class_name = "TBoss2DeRolLe";

#include <stddef.h>
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/object/ambient/TObjLight.h"
#include "pso/object/TSceneAmbientLight.h"
#include "pso/quest/QuestStoryFlags.h"
#include "pso/enemy/BattleParamTables.h"
#include "fused.h"

player_stats *TBoss2DeRolLe::base_params[1];
ActorParamBlock *TBoss2DeRolLe::resistance_params[1];
TBoss2DeRolLeParams *derolle_params[1];
BmlResource *boss2_derolle_resource;
// derolle_capture_node_points's state while the body draws (derolle_begin_node_capture sets it up).
s32 derolle_capture_node_index;
s32 derolle_capture_position_index;
s32 derolle_capture_flags;
Vec *derolle_capture_positions;
Vec *derolle_capture_part_points;
GC_Mtx *derolle_capture_tentacle_matrices;
GC_Mtx *derolle_capture_node_matrices;
TBoss2DeRolLe *TBoss2DeRolLe::instance;
NJS_OBJECT *derolle_breakup_node;       // body node 77; its children are swapped while broken up
NJS_OBJECT *derolle_breakup_node_child; // the node's own first child

Vec TBoss2DeRolLe::mine_ground_targets[5];

u32 *boss2_derolle_primary_color_targets[3];

TBoss2JointMaterial *derolle_segment_joint_node_offsets[10];

TBoss2JointMaterial *boss2_derolle_segment_color_targets[10];

AttackParams *TBoss2DeRolLe::attack_params_table[3];
NJS_ARGB derolle_capture_color; // the body colour while it draws (derolle_begin_node_capture)
Vec derolle_capture_origin;     // the node-local point derolle_capture_node_points places

// The hidden nodes that stand in for derolle_breakup_node's children while the body is broken up.
NJS_OBJECT derolle_breakup_stub_nodes[11];

void TBoss2DeRolLe::init_6x14(DeRolLeActionTargetPacket *packet) {
    packet->header.subcommand = SUBCMD_6x14_DE_ROL_LE_BOSS_ACTIONS_WITH_TARGET;
    packet->header.size = 3;
}

void TBoss2DeRolLe::update_and_send(DeRolLeActionTargetPacket *packet) {
    swap_endian(packet);
    send_subcommand(packet);
}

void TBoss2DeRolLe::init_6x13(DeRolLeActionPacket *packet) {
    packet->header.subcommand = SUBCMD_6x13_DE_ROL_LE_BOSS_ACTIONS;
    packet->header.size = 2;
}

void TBoss2DeRolLe::send_6x13(DeRolLeActionPacket *packet) {
    swap_6x13_fields(packet);
    send_subcommand(packet);
}

void TBoss2DeRolLe::swap_6x13_fields(DeRolLeActionPacket *packet) {
    packet->header.bswap();
    bswap_16((u16 *)&packet->state);
    bswap_16((u16 *)&packet->sequence_index);
}

void TBoss2DeRolLe::swap_endian(DeRolLeActionTargetPacket *packet) {
    packet->header.bswap();
    bswap_16((u16 *)&packet->state);
    bswap_16((u16 *)&packet->sequence_index);
    bswap_32((u32 *)&packet->target_id);
}

void TBoss2DeRolLe::clear_harmful_statuses() {}

void TBoss2DeRolLe::apply_shock_status() {}

void TBoss2DeRolLe::apply_movement_ailment(CollisionBody *) {}

void TBoss2DeRolLe::apply_confusion_status() {}

void TBoss2DeRolLe::apply_slow_status() {}

void TBoss2DeRolLe::apply_paralysis() {}

void TBoss2DeRolLe::apply_poison_status() {}

TBoss2DeRolLe *TBoss2DeRolLe::get_instance() {
    return (TBoss2DeRolLe *)TBoss2DeRolLe::instance;
}

TBoss2MotionProfile::TBoss2MotionProfile() {
    init_float_block();
}

TBoss2MotionProfile::~TBoss2MotionProfile() {}

void TBoss2MotionProfile::init_float_block() {
    state = MOTION_PROFILE_SPEEDING_UP;
    accel = 0.0f;
    decel = 0.0f;
    max_speed = 0.0f;
    speed = 0.0f;
    distance = 0.0f;
    travelled = 0.0f;
    brake_point = 0.0f;
}

void TBoss2MotionProfile::init_params(f32 max_speed, f32 distance, f32 accel) {
    state = MOTION_PROFILE_SPEEDING_UP;
    this->accel = accel;
    decel = accel;
    this->max_speed = max_speed;
    speed = 0.0f;
    this->distance = distance;
    travelled = 0.0f;
    plan_profile();
}

void TBoss2MotionProfile::set_move_params(f32 max_speed, f32 distance, f32 accel, f32 decel) {
    state = MOTION_PROFILE_SPEEDING_UP;
    this->accel = accel;
    this->decel = decel;
    this->max_speed = max_speed;
    speed = 0.0f;
    this->distance = distance;
    travelled = 0.0f;
    plan_profile();
}

extern "C" {

void TBoss2MotionProfile::plan_profile() {
    f32 cur_speed = speed;
    f32 neg_decel = -decel;
    f32 speed_sq = cur_speed * cur_speed;
    f32 ramp = 1.0f / accel - 1.0f / neg_decel;
    f32 reach = distance + speed_sq / (-2.0f * neg_decel);
    f32 top;
    if ((1.0f / accel - 1.0f / neg_decel) * (0.5f * speed_sq) > reach) {
        max_speed = newton_sqrtf((2.0f * reach) / ramp);
    }
    top = max_speed;
    brake_point = distance + (0.5f * (top * top)) / neg_decel;
}

s32 TBoss2MotionProfile::advance() {
    switch (state) {
    case MOTION_PROFILE_SPEEDING_UP:
        speed = speed + accel;
        if (speed > max_speed) {
            speed = max_speed;
            state = MOTION_PROFILE_CRUISING;
        }
        break;
    case MOTION_PROFILE_CRUISING:
        if (travelled > brake_point) {
            speed = speed - decel;
            state = MOTION_PROFILE_SLOWING_DOWN;
        }
        break;
    case MOTION_PROFILE_SLOWING_DOWN:
        speed = speed - decel;
        if (speed < 0.0f) {
            speed = 0.0f;
            state = MOTION_PROFILE_ARRIVED;
        }
        break;
    }
    travelled = travelled + speed;
    if (travelled > distance) {
        travelled = distance;
    }
    return state;
}

void TBoss2DeRolLe::load_resources() {
    s32 k;
    s32 m2;
    s32 m3;
    BmlResource *res;
    s32 i;
    NJS_OBJECT *n;
    NJS_OBJECT *m;
    NJS_OBJECT *p;
    if (TObjEneDD::check_v2_mode()) {
        res = (BmlResource *)load_enemy_bml_resource_named(&boss2_derolle_bml_descriptor, "bm_boss2_de_rol_le_a.bml");
    } else {
        res = (BmlResource *)load_enemy_bml_resource(&boss2_derolle_bml_descriptor);
    }
    boss2_derolle_resource = res;
    derolle_capture_node_index = 0;
    derolle_capture_position_index = 0;
    derolle_capture_flags = 0;
    derolle_capture_color.a = 0.0f;
    derolle_capture_color.r = 0.0f;
    derolle_capture_color.g = 0.0f;
    derolle_capture_color.b = 0.0f;
    derolle_capture_origin.x = 0.0f;
    derolle_capture_origin.y = 0.0f;
    derolle_capture_origin.z = 0.0f;
    derolle_capture_positions = NULL;
    derolle_capture_part_points = NULL;
    derolle_capture_tentacle_matrices = NULL;
    derolle_capture_node_matrices = NULL;
    for (i = 0; i < 1; i++) {
        TBoss2DeRolLe::base_params[i] = register_boss(de_rol_le_base_param_ids[i]);
    }
    for (i = 0; i < ARRAY_COUNT(TBoss2DeRolLe::attack_params_table); i++) {
        TBoss2DeRolLe::attack_params_table[i] = dispatch_shared_handler_b(TBoss2DeRolLe::shared_handler_id_table[i]);
    }
    for (i = 0; i < 1; i++) {
        TBoss2DeRolLe::resistance_params[i] = register_object(de_rol_le_resistance_param_ids[i]);
    }
    for (i = 0; i < 1; i++) {
        derolle_params[i] = (TBoss2DeRolLeParams *)dispatch_shared_handler_a(de_rol_le_shared_handler_a_ids[i]);
    }
    TBoss2DeRolLe::instance = 0;
    TBoss2Tentacle::load_shared_model();
    TBoss2Mine::load_resources();
    for (k = 0; k < ARRAY_COUNT(derolle_mine_offsets); k++) {
        TObjBoss2Tunnel::adjust_to_ground(&derolle_mine_offsets[k], &TBoss2DeRolLe::mine_ground_targets[k]);
    }
    TBoss2Fin::init_effect_table();
    res = boss2_derolle_resource;
    // The shell segments' material colour words (just past each chunk list's first 8 bytes).
    n = res->models[2].model->child;
    for (i = 0; i < ARRAY_COUNT(derolle_segment_joint_node_offsets); i++) {
        derolle_segment_joint_node_offsets[i] = (TBoss2JointMaterial *)(n->chunk_model->polygon_list + 4);
        boss2_derolle_segment_color_targets[i] = (TBoss2JointMaterial *)(n->child->chunk_model->polygon_list + 4);
        n = n->sibling;
    }
    boss2_derolle_primary_color_targets[0] = (u32 *)(n->chunk_model->polygon_list + 4);
    m = n->sibling;
    boss2_derolle_primary_color_targets[1] = (u32 *)(m->chunk_model->polygon_list + 4);
    boss2_derolle_primary_color_targets[2] = (u32 *)(m->sibling->chunk_model->polygon_list + 4);
    derolle_breakup_node = find_model_node(res->models[2].model, 77);
    derolle_breakup_node_child = derolle_breakup_node->child;
    for (m2 = 0; m2 < ARRAY_COUNT(derolle_breakup_stub_nodes); m2++) {
        p = &derolle_breakup_stub_nodes[m2];
        p->evalflags = NJD_EVAL_UNIT_POS | NJD_EVAL_UNIT_ANG | NJD_EVAL_UNIT_SCL | NJD_EVAL_HIDE;
        p->model = 0;
        p->pos[0] = 0.0f;
        p->pos[1] = 0.0f;
        p->pos[2] = 0.0f;
        p->ang[0] = 0;
        p->ang[1] = 0;
        p->ang[2] = 0;
        p->scl[0] = 0.0f;
        p->scl[1] = 0.0f;
        p->scl[2] = 0.0f;
        p->child = 0;
        p->sibling = 0;
    }
    for (m3 = 0; m3 < ARRAY_COUNT(derolle_breakup_stub_nodes) - 1; m3++) {
        derolle_breakup_stub_nodes[m3].child = &derolle_breakup_stub_nodes[m3 + 1];
    }
    p = &derolle_breakup_stub_nodes[ARRAY_COUNT(derolle_breakup_stub_nodes) - 1];
    p->evalflags = NJD_EVAL_UNIT_POS | NJD_EVAL_UNIT_ANG | NJD_EVAL_UNIT_SCL | NJD_EVAL_HIDE | NJD_EVAL_BREAK;
    p->child = 0;
    TBoss2JointBreakUp::create_model();
    TBoss2BodyBreakUp::create_model();
    TWindowCtrl::suppress_all_slots();
}

void *TBoss2DeRolLe::create(EnemyPlacement *set_data) {
    return new TBoss2DeRolLe(tl_04, set_data);
}

void TBoss2DeRolLe::reset_parts() {
    TBoss2BodyBreakUp::free_model();
    TBoss2JointBreakUp::free_model();
    TBoss2Fin::release_effect_table();
    TBoss2Mine::free_resources();
    TBoss2Tentacle::release_shared_model();
    if (boss2_derolle_resource != NULL) {
        delete boss2_derolle_resource;
        boss2_derolle_resource = NULL;
    }
}
}

#pragma push
#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

TBoss2DeRolLe::TBoss2DeRolLe(TObject *parent, EnemyPlacement *set_data) : TObjEneDD_ST(parent), part_group(NULL) {
    u16 id;
    s32 set;
    s32 i;
    s32 j;
    s32 k;
    s32 m;

    m_name = boss2_de_rol_le_class_name;
    if (TBoss2DeRolLe::instance == NULL) {
        TBoss2DeRolLe::instance = this;
    }
    invoke_initialization_hook(set_data);
    state_flags = 0;
    {
        EnemyStateRecord record;
        if (exchange_object_state(&record, 1) != 0 &&
            (record.flags & ENEMY_STATE_BOSS_DEFEATED) == ENEMY_STATE_BOSS_DEFEATED) {
            state_flags |= DE_ROL_LE_FLAG_ALREADY_BEATEN;
        }
    }
    init_position_vectors();
    model = boss2_derolle_resource->models[2].model;
    texlist = boss2_derolle_resource->models[2].texlist;
    init_model(boss2_derolle_collision_bodies, 3);
    motion_flags = 0;
    set_action_table(boss2_derolle_action_table);
    set_motion_list(boss2_derolle_resource->motions);
    requested_action = DE_ROL_LE_MOTION_ENTER;
    set_animation(requested_action);
    set_requested_action(requested_action);
    reset_hp(TBoss2DeRolLe::base_params[0], TBoss2DeRolLe::attack_params_table[0], TBoss2DeRolLe::resistance_params[0]);
    add_altered_beast_attribute();
    movementParameters = &boss2_derolle_movement;
    initialize_enemy_state(RT_INDEX_DE_ROL_LE);
    wall_reach = 20.0f;
    enemy_init_acquire_period(30);
    enemy_init_validate_period(30);
    stat_phase = DE_ROL_LE_STAT_PHASE_DEFAULT;
    pad_3D0 = 0;
    action_index = 0;
    for (i = 0; i < ARRAY_COUNT(node_positions); i++) {
        node_positions[i].x = 0.0f;
        node_positions[i].y = 0.0f;
        node_positions[i].z = 0.0f;
    }
    for (i = 0; i < ARRAY_COUNT(part_points); i++) {
        part_points[i].x = 0.0f;
        part_points[i].y = 0.0f;
        part_points[i].z = 0.0f;
    }
    tentacle_matrices = new GC_Mtx[4];
    for (i = 0; i < ARRAY_COUNT(tentacles); i++) {
        set_matrix_identity((u8 *)tentacle_matrices[i]);
        tentacles[i] = new TBoss2Tentacle(&part_group, tentacle_matrices[i], i);
    }
    Vec v = { 10000.0f, 10000.0f, 10000.0f };
    id = entity_id + 1;
    set = set_index + 1;
    for (j = 0; j < ARRAY_COUNT(joint_positions); j++) {
        VecCopy(&joint_positions[j], &v);
        pad_5B8[j] = -1;
        joints[j] = new TBoss2Joint(this, id++, set++, &joint_positions[j], derolle_segment_joint_node_offsets[j],
                                    boss2_derolle_segment_color_targets[j]);
    }
    for (i = 0; i < ARRAY_COUNT(mines); i++) {
        mines[i] = new TBoss2FloorMine(&part_group, id++, set++);
    }
    for (i = 0; i < ARRAY_COUNT(target_mines); i++) {
        target_mines[i] = new TBoss2TargetMine(&part_group, id++, set++);
    }
    fin = new TBoss2Fin(&part_group, &node_positions[1], &node_positions[10]);
    position_index = 0;
    next_position_index = 0;
    travel_step_zx = DE_ROL_LE_TRAVEL_ZX_STEP_Z;
    travel_step_xz = DE_ROL_LE_TRAVEL_XZ_STEP_X;
    motion_x.init_float_block();
    motion_z.init_float_block();
    height_offset = 0.0f;
    body_max_hp = body_hp = derolle_params[0]->body_hp;
    shell_hp = derolle_params[0]->shell_hp;
    hpmax = hp = 20000;
    photon_pad_level = 0;
    laser_light = new TBoss2LaserLight(&part_group, &laser_light_pos);
    laser_light_pos.x = 0.0f;
    laser_light_pos.y = 0.0f;
    laser_light_pos.z = 0.0f;
    attack_history = new AreaAttackHistory(4);
    fill_value_array(attack_history);
    hit_trail = NULL;
    hit_trail_long = NULL;
    pulse_phase = 1.0f;
    pulse_speed = 0.1f;
    for (k = 0; k < ARRAY_COUNT(sound_origins); k++) {
        VecCopy(&sound_origins[k], &position);
    }
    loop_sound_frames = 0;
    body_color.a = 1.0f;
    body_color.r = 1.0f;
    body_color.g = 1.0f;
    body_color.b = 1.0f;
    node_matrices = new GC_Mtx[12];
    for (i = 0; i < 12; i++) {
        set_matrix_identity((u8 *)node_matrices[i]);
    }
    for (m = 0; m < ARRAY_COUNT(splash_ctrls); m++) {
        splash_ctrls[m] = NULL;
    }
    splash_joint = 0;
    laser_shot_count = 0;
    state_step = 0;
    state_ints[0] = 0;
    state_ints[1] = 0;
    state_ints[2] = 0;
    state_ints[3] = 0;
    state_ints[4] = 0;
    state_ints[5] = 0;
    state_floats[0] = 0.0f;
    state_floats[1] = 0.0f;
    state_floats[2] = 0.0f;
    state_floats[3] = 0.0f;
    state_floats[4] = 0.0f;
    state_floats[5] = 0.0f;
    state_floats[6] = 0.0f;
    state_floats[7] = 0.0f;
    state_floats[8] = 0.0f;
    state_floats[9] = 0.0f;
    state_vectors[0].x = 0.0f;
    state_vectors[0].y = 0.0f;
    state_vectors[0].z = 0.0f;
    state_vectors[1].x = 0.0f;
    state_vectors[1].y = 0.0f;
    state_vectors[1].z = 0.0f;
    state_emitter = NULL;
    debug_pad_active = 0;
    debug_pad = &controller_input_state.controllers[1];
    if (is_online()) {
        if (is_local_floor_leader()) {
            run_mode = BOSS_RUN_MODE_OWNER;
        } else {
            run_mode = BOSS_RUN_MODE_FOLLOWER;
        }
    } else {
        run_mode = BOSS_RUN_MODE_OWNER;
    }
    reset_action_sequence();
    if (!(state_flags & DE_ROL_LE_FLAG_ALREADY_BEATEN)) {
        mode = DE_ROL_LE_MODE_INTRO_CAMERA;
        dispatch_action(mode, ENEMY_STATE_ENTER);
    }
}

#pragma pop

TBoss2DeRolLe::~TBoss2DeRolLe() {
    s32 i;
    if (state_emitter != NULL) {
        state_emitter->queue_destruction();
        state_emitter = NULL;
    }
    for (i = 0; i < ARRAY_COUNT(splash_ctrls); i++) {
        if (splash_ctrls[i] != NULL) {
            splash_ctrls[i]->queue_destruction();
            splash_ctrls[i] = NULL;
        }
    }
    delete[] node_matrices;
    node_matrices = NULL;
    if (hit_trail != NULL) {
        hit_trail->queue_destruction();
        hit_trail = NULL;
    }
    if (hit_trail_long != NULL) {
        hit_trail_long->queue_destruction();
        hit_trail_long = NULL;
    }
    if (attack_history != NULL) {
        delete attack_history;
        attack_history = NULL;
    }
    if (laser_light != NULL) {
        laser_light->queue_destruction();
        laser_light = NULL;
    }
    if (fin != NULL) {
        fin->queue_destruction();
        fin = NULL;
    }
    for (i = ARRAY_COUNT(target_mines) - 1; i >= 0; i--) {
        target_mines[i]->queue_destruction();
        target_mines[i] = NULL;
    }
    for (i = ARRAY_COUNT(mines) - 1; i >= 0; i--) {
        mines[i]->queue_destruction();
        mines[i] = NULL;
    }
    for (i = ARRAY_COUNT(joints) - 1; i >= 0; i--) {
        joints[i]->queue_destruction();
        joints[i] = NULL;
    }
    for (i = ARRAY_COUNT(tentacles) - 1; i >= 0; i--) {
        tentacles[i]->queue_destruction();
        tentacles[i] = NULL;
    }
    delete[] tentacle_matrices;
    free_collision_body_parts(this);
    if (TBoss2DeRolLe::instance == this) {
        TBoss2DeRolLe::instance = NULL;
    }
}

extern "C" {

void TBoss2DeRolLe::run_task() {
    s32 teammate_state;
    s32 flags;
    if (get_target_info() != 0) {
        vfunc_105();
        return;
    }
    flags = state_flags;
    if (flags & DE_ROL_LE_FLAG_ALREADY_BEATEN) {
        send_entity_set_flags();
        queue_destruction();
        return;
    }
    if (flags & DE_ROL_LE_FLAG_BODY_BREAKUP_REQUESTED) {
        state_flags = flags & ~DE_ROL_LE_FLAG_BODY_BREAKUP_REQUESTED;
        state_flags |= DE_ROL_LE_FLAG_BODY_BREAKUP_SPAWNED;
        new TBoss2BodyBreakUp(this, node_matrices[0]);
    }
    if (is_online() && (debug_pad_active == 0)) {
        if (is_local_floor_leader()) {
            run_mode = BOSS_RUN_MODE_OWNER;
        } else {
            run_mode = BOSS_RUN_MODE_FOLLOWER;
        }
    }
    if ((debug_pad_active != 0) && (debug_pad->pressed_buttons & BUTTON_R)) {
        switch (run_mode) {
        case BOSS_RUN_MODE_FOLLOWER:
            run_mode = BOSS_RUN_MODE_OWNER;
            advance_action_sequence();
            break;
        case BOSS_RUN_MODE_OWNER:
            run_mode = BOSS_RUN_MODE_DEBUG;
            break;
        case BOSS_RUN_MODE_DEBUG:
            run_mode = BOSS_RUN_MODE_FOLLOWER;
            break;
        }
    }
    teammate_state = TObjEneDD::query_teammate_state();
    update_attack_stat_status();
    update_defense_stat_status();
    if (teammate_state == 0) {
        if (mode == DE_ROL_LE_MODE_DEATH || mode == DE_ROL_LE_MODE_DESPAWN || mode == DE_ROL_LE_MODE_DEEP_SINK) {
            actorFlags |= ACTOR_FLAG_DEAD;
        } else {
            actorFlags &= ~ACTOR_FLAG_DEAD;
        }
        if (run_mode != BOSS_RUN_MODE_FOLLOWER) {
            if (run_mode == BOSS_RUN_MODE_DEBUG) {
                if (is_ready()) {
                    start_death_sequence();
                } else {
                    dispatch_action(mode, ENEMY_STATE_DEBUG_DECIDE);
                }
            } else {
                update_or_dispatch();
            }
            if (was_hit()) {
                run_hit_reaction();
            }
            dispatch_action(mode, ENEMY_STATE_OWNER_UPDATE);
            dispatch_action(mode, ENEMY_STATE_UPDATE);
        } else {
            if (was_hit()) {
                run_hit_reaction();
            }
            dispatch_action(mode, ENEMY_STATE_UPDATE);
        }
        advance_phase_wrap();
        update_projectile_spawns();
    }
    save_mode();
    update_body_colliders();
    backup_pos();
    submit_default_cursor_candidate();
    add_radar_scaled_marker(&position, RADAR_ENEMY_COLOR, 1, 1, 2.0f);
    update_particle_ctrls();
    if (teammate_state == 0) {
        part_group.run_tasks();
    }
}
}

void TBoss2DeRolLe::update_or_dispatch() {
    if (is_ready()) {
        start_death_sequence();
        return;
    }
    dispatch_action(mode, ENEMY_STATE_AI_DECIDE);
}

extern "C" {

void TBoss2DeRolLe::refresh_target() {}

void TBoss2DeRolLe::run_death_reaction() {}
}

extern "C" {

void TBoss2DeRolLe::run_hit_reaction() {
    s32 damage;
    damage = hpmax - hp;
    if (state_flags & DE_ROL_LE_FLAG_SHELL_BROKEN) {
        body_hp = body_hp - damage;
        spawn_offset_particle(&bodies->center, 2.0f, 8.0f);
        play_sound(0x4003A80F, &sound_origins[0]);
    } else {
        shell_hp = shell_hp - damage;
        if (shell_hp < 0) {
            shell_hp = 0;
            set_flags_play_sound();
        }
    }
    hp = hpmax;
    clear_attack_receipts();
}

void TBoss2DeRolLe::run_miss_reaction() {}

void TBoss2DeRolLe::backup_pos() {
    VecCopy(&body_center, &position);
    VecCopy(&center, &body_center);
}

void TBoss2DeRolLe::update_body_colliders() {
    Vec offsets[3];
    VecCopy(&offsets[0], &node_positions[6]);
    VecCopy(&offsets[1], &part_points[2]);
    VecCopy(&offsets[2], &part_points[3]);
    update_local_colliders_from_world(offsets);
}
}

void TBoss2DeRolLe::set_state_and_send(s32 state) {
    DeRolLeActionTargetPacket target_packet;
    DeRolLeActionPacket packet;
    dispatch_action(state, ENEMY_STATE_SEND_REQUEST);
    if (state == DE_ROL_LE_MODE_LAUNCH_TARGET_MINES || (state - DE_ROL_LE_MODE_TENTACLE_VOLLEY_AT_0) <= 1U ||
        state == DE_ROL_LE_MODE_LASER_ATTACK) {
        init_6x14(&target_packet);
        target_packet.header.client_id = entity_id;
        target_packet.state = state;
        target_packet.sequence_index = action_index;
        target_packet.target_id = target_id;
        update_and_send(&target_packet);
        return;
    }
    init_6x13(&packet);
    packet.header.client_id = entity_id;
    packet.state = state;
    packet.sequence_index = action_index;
    send_6x13(&packet);
}

void TBoss2DeRolLe::reload_stats_for_phase(TBoss2DeRolLe_stat_phase kind) {
    s32 a;
    s32 i;
    s32 b;
    switch (kind) {
    case DE_ROL_LE_STAT_PHASE_DEFAULT:
    default:
        a = 0;
        i = 0;
        b = 0;
        break;
    case DE_ROL_LE_STAT_PHASE_CEIL_JUNK:
        a = 0;
        i = 1;
        b = 0;
        break;
    case DE_ROL_LE_STAT_PHASE_TENTACLE:
        a = 0;
        i = 2;
        b = 0;
        break;
    }
    reload_stats_keep_hp_tp(TBoss2DeRolLe::base_params[a], TBoss2DeRolLe::attack_params_table[i],
                            TBoss2DeRolLe::resistance_params[b]);
}

extern "C" {

// A ceiling junk piece that lands on a player (TObjBoss2CeilJunk) hits it through the boss.
void TBoss2DeRolLe::forward_switch_phase_stats(TObjChara *victim) {
    if (TBoss2DeRolLe::instance != NULL) {
        TBoss2DeRolLe::instance->switch_phase_stats(victim);
    }
}

// Hits victim with the DE_ROL_LE_STAT_PHASE_CEIL_JUNK stats, then restores the running phase's stats.
void TBoss2DeRolLe::switch_phase_stats(TObjChara *victim) {
    if (victim->bodies != NULL) {
        victim->bodies->flags |= COLLISION_BODY_HIT;
        reload_stats_for_phase(DE_ROL_LE_STAT_PHASE_CEIL_JUNK);
        victim->receive_physical_attack(this, 1.0f);
        reload_stats_for_phase(stat_phase);
    }
}

// A tentacle's strike (TBoss2Tentacle) emits its effect at pos with the DE_ROL_LE_STAT_PHASE_TENTACLE stats.
void TBoss2DeRolLe::emit_effect_and_step(Vec *pos) {
    reload_stats_for_phase(DE_ROL_LE_STAT_PHASE_TENTACLE);
    TObjEneDD::emit_effect(this, pos, &derolle_effect_params);
    reload_stats_for_phase(stat_phase);
}

f32 TBoss2DeRolLe::get_bullet_power() {
    return derolle_params[0]->bullet_power;
}

f32 TBoss2DeRolLe::get_mine_power() {
    return derolle_params[0]->mine_power;
}

s32 TBoss2DeRolLe::get_shell_max_hp() {
    return derolle_params[0]->shell_max_hp;
}
}

void TBoss2DeRolLe::set_position_index(s32 index) {
    VecCopy(&position, &TBoss2DeRolLe::position_point_table[index]);
    height_offset = 0.0f;
    rotation.z = 0;
}

#pragma push
#pragma opt_common_subs off

void TBoss2DeRolLe::set_move_target_point(s32 index) {
    VecCopy(&destination, &TBoss2DeRolLe::position_point_table[index]);
    VecCopy(&destination_direction, &destination);
    subtract_vector(&destination_direction, &position);
    destination_distance = normalize_vector_xz(&destination_direction);
}

#pragma pop

// Puts the body at the side of position_index it swims out from (the TBoss7DeRolLeC twin is
// set_swim_direction); the callers pass position_index, which it reads itself.
void TBoss2DeRolLe::set_move_direction(s32) {
    if (position_index == 0) {
        position.x = -100.0f;
        rotation.z = 0x500;
    } else {
        position.x = 100.0f;
        rotation.z = -0x500;
    }
    position.z = 10.0f;
    height_offset = 4.0f;
}

// The height of the model's root node in the current motion frame (body scale 2).
f32 TBoss2DeRolLe::calc_node_height() {
    Vec v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    push_matrix_from(identity_matrix);
    scale_matrix(0, 2.0f, 2.0f, 2.0f);
    bind_motion_context(current_motion, frame);
    compose_motion_node_matrix(model);
    matrix_mult_vec(0, &v, &v);
    pop_matrix();
    return v.y;
}

// Where the model's root node sits in the current motion frame (body scale 2).
void TBoss2DeRolLe::get_node_world_pos(Vec *out) {
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    push_matrix();
    set_matrix_identity(0);
    Vec scale = { 2.0f, 2.0f, 2.0f };
    scale_current_matrix(&scale.x);
    bind_motion_context(current_motion, frame);
    compose_motion_node_matrix(model);
    matrix_mult_vec(0, out, out);
    pop_matrix();
}

void TBoss2DeRolLe::update_angle() {
    if (height_offset > 0.4f) {
        height_offset -= 0.4f;
        return;
    }
    if (height_offset < -0.4f) {
        height_offset += 0.4f;
        return;
    }
    height_offset = 0.0f;
}

void TBoss2DeRolLe::init_head_params() {
    travel_step_zx = DE_ROL_LE_TRAVEL_ZX_STEP_Z;
    motion_x.init_params(3.0f, fabs_float(-position.x), 0.08f);
    motion_z.init_params(5.0f, fabs_float(500.0f - position.z), 0.08f);
}

#pragma push
#pragma opt_common_subs off

s32 TBoss2DeRolLe::update_phase_is_done() {
    motion_z.advance();
    switch (travel_step_zx) {
    case DE_ROL_LE_TRAVEL_ZX_STEP_Z:
        if (motion_z.travelled > 380.0f) {
            travel_step_zx = DE_ROL_LE_TRAVEL_ZX_STEP_Z_AND_X;
        }
        break;
    case DE_ROL_LE_TRAVEL_ZX_STEP_Z_AND_X:
        if (motion_x.advance() == MOTION_PROFILE_ARRIVED) {
            travel_step_zx = DE_ROL_LE_TRAVEL_ZX_STEP_DONE;
        }
        break;
    }
    play_speed += 0.1f;
    if (play_speed > 0.9f) {
        play_speed = 0.9f;
    }
    return travel_step_zx == DE_ROL_LE_TRAVEL_ZX_STEP_DONE;
}

#pragma pop

void TBoss2DeRolLe::init_movement() {
    travel_step_xz = DE_ROL_LE_TRAVEL_XZ_STEP_X;
    motion_x.init_params(3.0f, fabs_float(-175.0f - position.x), 0.08f);
    motion_z.set_move_params(7.0f, fabs_float(25.0f - position.z), 0.2f, 0.05f);
}

s32 TBoss2DeRolLe::update_phase_settling() {
    motion_x.advance();
    switch (travel_step_xz) {
    case DE_ROL_LE_TRAVEL_XZ_STEP_X:
        if (motion_x.travelled > 160.0f) {
            travel_step_xz = DE_ROL_LE_TRAVEL_XZ_STEP_SLOW_DOWN;
        }
        break;
    case DE_ROL_LE_TRAVEL_XZ_STEP_SLOW_DOWN:
        play_speed = 0.3f;
        travel_step_xz = DE_ROL_LE_TRAVEL_XZ_STEP_X_AND_Z;
        break;
    case DE_ROL_LE_TRAVEL_XZ_STEP_X_AND_Z:
        if (motion_z.advance() == MOTION_PROFILE_ARRIVED) {
            travel_step_xz = DE_ROL_LE_TRAVEL_XZ_STEP_DONE;
        }
        if (motion_z.travelled > 200.0f) {
            play_speed += 0.1f;
            if (play_speed > 0.9f) {
                play_speed = 0.9f;
            }
        }
        break;
    }
    return travel_step_xz == DE_ROL_LE_TRAVEL_XZ_STEP_DONE;
}

void TBoss2DeRolLe::init_move_params() {
    travel_step_zx = DE_ROL_LE_TRAVEL_ZX_STEP_Z;
    motion_x.init_params(3.0f, fabs_float(-position.x), 0.08f);
    motion_z.set_move_params(7.0f, fabs_float(-250.0f - position.z), 0.2f, 0.05f);
}

s32 TBoss2DeRolLe::update_state() {
    motion_z.advance();
    switch (travel_step_zx) {
    case DE_ROL_LE_TRAVEL_ZX_STEP_Z:
        play_speed = 0.3f;
        if (motion_z.travelled > 100.0f) {
            travel_step_zx = DE_ROL_LE_TRAVEL_ZX_STEP_Z_AND_X;
        }
        break;
    case DE_ROL_LE_TRAVEL_ZX_STEP_Z_AND_X:
        if (motion_x.advance() == MOTION_PROFILE_ARRIVED) {
            travel_step_zx = DE_ROL_LE_TRAVEL_ZX_STEP_DONE;
        }
        break;
    }
    if (motion_z.travelled > 100.0f) {
        play_speed = 0.9f;
    }
    return travel_step_zx == DE_ROL_LE_TRAVEL_ZX_STEP_DONE;
}

void TBoss2DeRolLe::init_wave_params() {
    travel_step_xz = DE_ROL_LE_TRAVEL_XZ_STEP_X_BACKING_UP;
    motion_x.init_params(3.0f, fabs_float(-175.0f - position.x), 0.08f);
    motion_z.init_params(5.0f, fabs_float(25.0f - position.z), 0.08f);
}

s32 TBoss2DeRolLe::update_phase_rising() {
    f32 speed;
    motion_x.advance();
    switch (travel_step_xz) {
    case DE_ROL_LE_TRAVEL_XZ_STEP_SLOW_DOWN:
        break;
    case DE_ROL_LE_TRAVEL_XZ_STEP_X_BACKING_UP:
        speed = motion_z.speed - 0.1f;
        if (speed < -4.0f) {
            speed = -4.0f;
        }
        motion_z.speed = speed;
        motion_z.travelled = motion_z.travelled + speed;
        if (motion_x.travelled > 30.0f) {
            travel_step_xz = DE_ROL_LE_TRAVEL_XZ_STEP_X_AND_Z;
        }
        break;
    case DE_ROL_LE_TRAVEL_XZ_STEP_X_AND_Z:
        if (motion_z.advance() == MOTION_PROFILE_ARRIVED) {
            travel_step_xz = DE_ROL_LE_TRAVEL_XZ_STEP_DONE;
        }
        break;
    }
    play_speed += 0.1f;
    if (play_speed > 0.9f) {
        play_speed = 0.9f;
    }
    return travel_step_xz == DE_ROL_LE_TRAVEL_XZ_STEP_DONE;
}

void TBoss2DeRolLe::spawn_photon_pad(s32 joint, s32 level) {
    Vec dir;
    s32 ang;
    ang = 0x3800 - joint * 0x33;
    dir.x = sin_table_lookup(ang);
    dir.y = 0.0f;
    dir.z = cos_table_lookup(ang);
    if (position_index == 2) {
        dir.x *= -1.0f;
    }
    new TBoss2PhotonPad(&part_group, &joint_positions[joint], &dir, level);
    play_sound_effect(0x4003B708, &joint_positions[joint], 0, 1);
    joints[joint]->start_pad_flash();
}

void TBoss2DeRolLe::calc_offset_position() {
    VecCopy(&laser_light_pos, &part_points[0]);
    laser_light_pos.x = __fmadds(30.0f, part_points[1].x, laser_light_pos.x);
    laser_light_pos.y = __fmadds(30.0f, part_points[1].y, laser_light_pos.y);
    laser_light_pos.z = __fmadds(30.0f, part_points[1].z, laser_light_pos.z);
}

void TBoss2DeRolLe::activate_laser_light() {
    if (laser_light != NULL) {
        laser_light->turn_on();
    }
    state_flags |= DE_ROL_LE_FLAG_LASER_LIGHT_ON;
}

void TBoss2DeRolLe::free_laser() {
    if (laser_light != NULL) {
        laser_light->turn_off();
    }
    state_flags &= ~DE_ROL_LE_FLAG_LASER_LIGHT_ON;
}

void TBoss2DeRolLe::pick_random_target() {
    s32 n;
    TObjPlayer *player;
    s32 j;
    s32 i;

    n = TLobby::get_game_mode();
    if (n == 0) {
        enemy_clear_target();
        return;
    }
    if (n == 1) {
        player = TObjPlayer::get_player_data(0);
        set_target_player(player);
        return;
    }
    j = (s32)floor_to_float((f32)n * random_ratio());
    enemy_clear_target();
    for (i = 0; i < n; i++) {
        player = TObjPlayer::get_player_data(j);
        if (player->is_alive()) {
            set_target_player(player);
            return;
        }
        if (++j >= n) {
            j = 0;
        }
    }
}

void TBoss2DeRolLe::set_all_intangible() {
    s32 i;
    set_intangible();
    for (i = 0; i < ARRAY_COUNT(joints); i++) {
        joints[i]->set_intangible();
    }
}

void TBoss2DeRolLe::clear_all_intangible() {
    s32 i;
    clear_intangible();
    for (i = 0; i < ARRAY_COUNT(joints); i++) {
        joints[i]->clear_intangible();
    }
}

extern "C" {

void TBoss2DeRolLe::enable_body_collision() {
    TObjEneDD::enable_body_collision();
    if ((state_flags & DE_ROL_LE_FLAG_SHELL_BROKEN) || TObjEneDD::check_v2_mode()) {
        clear_play_flags();
    }
}
}

void TBoss2DeRolLe::apply_hp_damage_with_sound(s32 damage, u16) {
    body_hp = body_hp - (s32)(0.5f * damage);
    play_sound(0x4003A80F, &position);
}

void TBoss2DeRolLe::set_flags_play_sound() {
    state_flags |= DE_ROL_LE_FLAG_SHELL_BROKEN | DE_ROL_LE_FLAG_BODY_BREAKUP_REQUESTED;
    clear_play_flags();
    play_sound(0x4003AA06, &position);
}

void TBoss2DeRolLe::clear_play_flags() {
    bodies[1].flags &= ~COLLISION_BODY_ENABLED;
    bodies[2].flags &= ~COLLISION_BODY_ENABLED;
}

s32 TBoss2DeRolLe::is_ready() {
    int ready;

    ready = 0;
    if (body_hp <= 0 && !(state_flags & DE_ROL_LE_FLAG_HOLD_DEATH)) {
        ready = 1;
    }
    return (u8)ready;
}

void TBoss2DeRolLe::start_death_sequence() {
    s16 st = mode;
    if (st != DE_ROL_LE_MODE_DEATH && st != DE_ROL_LE_MODE_DESPAWN) {
        if (st == DE_ROL_LE_MODE_TENTACLE_VOLLEY_AT_0 || st == DE_ROL_LE_MODE_TENTACLE_VOLLEY_AT_2) {
            advance_action_sequence();
        } else if (st == DE_ROL_LE_MODE_ROLL_DIVE_AT_0 || st == DE_ROL_LE_MODE_ROLL_DIVE_AT_2) {
            set_state_and_send(DE_ROL_LE_MODE_DEATH);
        } else {
            set_state_and_send(DE_ROL_LE_MODE_DEEP_SINK);
        }
    }
}

void handle_6x13_de_rol_le_boss_actions(DeRolLeActionPacket *packet) {
    TBoss2DeRolLe *boss;
    TBoss2DeRolLe::swap_6x13_fields(packet);
    boss = (TBoss2DeRolLe *)get_enemy_entity(packet->header.client_id);
    if (boss != NULL) {
        boss->init_from_param(packet);
    }
}

void handle_6x14_de_rol_le_boss_actions_with_target(DeRolLeActionTargetPacket *packet) {
    TBoss2DeRolLe *boss;
    TBoss2DeRolLe::swap_endian(packet);
    boss = (TBoss2DeRolLe *)get_enemy_entity(packet->header.client_id);
    if (boss != NULL) {
        boss->set_params(packet);
    }
}

void TBoss2DeRolLe::init_from_param(DeRolLeActionPacket *packet) {
    action_index = packet->sequence_index;
    transition_enemy_state(packet->state);
}

void TBoss2DeRolLe::set_params(DeRolLeActionTargetPacket *packet) {
    enemy_set_target_id(packet->target_id);
    action_index = packet->sequence_index;
    transition_enemy_state(packet->state);
}

void TBoss2DeRolLe::reset_action_sequence() {
    pad_3D0 = 0;
    action_index = 0;
}

void TBoss2DeRolLe::advance_action_sequence() {
    s32 retry;
    s32 mode;
    do {
        retry = 0;
        action_index++;
        if (TObjEneDD::check_v2_mode()) {
            mode = derolle_action_sequence_table[action_index];
        } else {
            mode = derolle_action_mode_sequence_table[action_index];
        }
        switch (mode) {
        case DE_ROL_LE_SEQUENCE_STEP_TRAVEL_1_TO_SIDE:
            if (calc_elapsed_scaled() > 0.0f) {
                mode = DE_ROL_LE_MODE_TRAVEL_1_TO_0;
            } else {
                mode = DE_ROL_LE_MODE_TRAVEL_1_TO_2;
            }
            break;
        case DE_ROL_LE_SEQUENCE_STEP_TRAVEL_SIDE_TO_3:
            if (next_position_index == 0) {
                mode = DE_ROL_LE_MODE_TRAVEL_0_TO_3;
            } else {
                mode = DE_ROL_LE_MODE_TRAVEL_2_TO_3;
            }
            break;
        case DE_ROL_LE_SEQUENCE_STEP_TRAVEL_3_TO_SIDE:
            if (calc_elapsed_scaled() > 0.0f) {
                mode = DE_ROL_LE_MODE_TRAVEL_3_TO_0;
            } else {
                mode = DE_ROL_LE_MODE_TRAVEL_3_TO_2;
            }
            break;
        case DE_ROL_LE_SEQUENCE_STEP_TRAVEL_SIDE_TO_1:
            if (next_position_index == 0) {
                mode = DE_ROL_LE_MODE_TRAVEL_0_TO_1;
            } else {
                mode = DE_ROL_LE_MODE_TRAVEL_2_TO_1;
            }
            break;
        case DE_ROL_LE_SEQUENCE_STEP_LAUNCH_MINES:
            if (calc_elapsed_scaled() > 0.0f) {
                mode = DE_ROL_LE_MODE_LAUNCH_FLOOR_MINES;
            } else {
                mode = DE_ROL_LE_MODE_LAUNCH_TARGET_MINES;
            }
            break;
        case DE_ROL_LE_SEQUENCE_STEP_SIDE_JUMP:
            if (next_position_index == 0) {
                mode = DE_ROL_LE_MODE_SIDE_JUMP_0_TO_2;
            } else {
                mode = DE_ROL_LE_MODE_SIDE_JUMP_2_TO_0;
            }
            break;
        case DE_ROL_LE_SEQUENCE_STEP_PHOTON_PADS:
            if (next_position_index == 0) {
                mode = DE_ROL_LE_MODE_PHOTON_PADS_AT_0;
            } else {
                mode = DE_ROL_LE_MODE_PHOTON_PADS_AT_2;
            }
            break;
        case DE_ROL_LE_SEQUENCE_STEP_BITE:
            if (next_position_index == 0) {
                mode = DE_ROL_LE_MODE_BITE_AT_0;
            } else {
                mode = DE_ROL_LE_MODE_BITE_AT_2;
            }
            break;
        case DE_ROL_LE_SEQUENCE_STEP_TENTACLE_VOLLEY:
            if (next_position_index == 0) {
                mode = DE_ROL_LE_MODE_TENTACLE_VOLLEY_AT_0;
            } else {
                mode = DE_ROL_LE_MODE_TENTACLE_VOLLEY_AT_2;
            }
            break;
        case DE_ROL_LE_SEQUENCE_STEP_ROLL_DIVE:
            if (next_position_index == 0) {
                mode = DE_ROL_LE_MODE_ROLL_DIVE_AT_0;
            } else {
                mode = DE_ROL_LE_MODE_ROLL_DIVE_AT_2;
            }
            break;
        case DE_ROL_LE_SEQUENCE_STEP_RESTART:
            retry = 1;
            action_index = 5;
            break;
        }
    } while (retry != 0);
    set_state_and_send(mode);
}

void TBoss2DeRolLe::update_particle_ctrls() {
    Vec t;
    Angle3 ang;
    s32 ok;
    s32 j;
    s32 i;
    s32 k;
    TParticleCtrl *p;
    s32 m;
    s32 n;
    ok = 1;
    for (i = 0; i < ARRAY_COUNT(splash_ctrls); i++) {
        if (splash_ctrls[i] == NULL) {
            ang.z = 0;
            ang.y = 0;
            ang.x = 0;
            p = create_particle_controller_with_angles(joint_positions, &ang, 288, 1, 0x40);
            if (p != NULL) {
                splash_ctrls[i] = p;
                splash_ctrls[i]->set_flags(2);
                splash_ctrls[i]->enable();
            } else {
                for (j = 0; j < i; j++) {
                    splash_ctrls[j]->enable();
                }
                ok = 0;
                break;
            }
        }
    }
    if (ok != 0) {
        if (splash_joint == 0) {
            for (k = 0; k < ARRAY_COUNT(boss2_derolle_particle_node_indices); k++) {
                Vec *v = &joint_positions[boss2_derolle_particle_node_indices[k]];
                f32 r = fabs_float(v->y - -10.0f);
                f32 lim = boss2_derolle_particle_limits[k];
                if (r < 0.9f * lim) {
                    VecCopy(&t, v);
                    lim -= r;
                    t.y = -5.0f;
                    t.x += lim;
                    splash_ctrls[k * 2]->set_position(&t);
                    t.x = __fnmsubs(2.0f, lim, t.x);
                    splash_ctrls[k * 2 + 1]->set_position(&t);
                } else {
                    splash_ctrls[k * 2]->enable();
                    splash_ctrls[k * 2 + 1]->enable();
                }
            }
        } else {
            VecCopy(&t, &joint_positions[splash_joint]);
            t.y = -5.0f;
            t.x += 20.0f;
            splash_ctrls[0]->set_position(&t);
            t.x -= 40.0f;
            splash_ctrls[1]->set_position(&t);
            for (m = 2; m < ARRAY_COUNT(splash_ctrls); m++) {
                splash_ctrls[m]->enable();
            }
            splash_joint = 0;
        }
        for (n = 0; n < ARRAY_COUNT(splash_ctrls); n++) {
            release_splash_particles(splash_ctrls[n]);
        }
    }
}

void TBoss2DeRolLe::release_splash_particles(TParticleCtrl *ctrl) {
    TObjBoss2RaftSplash::release_splash_children(ctrl);
}

void TBoss2DeRolLe::spawn_ceil_junk(Vec *pos) {
    TObjBoss2CeilJunk::create_particle(pos, 289);
}

void TBoss2DeRolLe::spawn_offset_particle(Vec *position, f32 height, f32 distance) {
    Vec pos;
    VecCopy(&pos, position);
    pos.x = __fnmsubs(ninja_camera.vx, distance, pos.x);
    pos.y -= __fmsubs(ninja_camera.vy, distance, height);
    pos.z = __fnmsubs(ninja_camera.vz, distance, pos.z);
    spawn_particle_effect_with_flags(&pos, 295, PARTICLE_FLAG_ANY_DISTANCE);
}

void TBoss2DeRolLe::update_projectile_spawns() {
    Vec *mid;

    project_sound_origin_from_camera(&position, &sound_origins[0], 0.3f);
    project_sound_origin_from_camera(&node_positions[18], &sound_origins[1], 0.3f);
    mid = &sound_origins[2];
    VecCopy(mid, &sound_origins[1]);
    vec3_add_to(mid, &sound_origins[1]);
    mid->x *= 0.5f;
    mid->y *= 0.5f;
    mid->z *= 0.5f;
    if ((state_flags & DE_ROL_LE_FLAG_LOOP_SOUND_CUES) && (is_passing_frame(3.0f) || is_passing_frame(20.0f))) {
        loop_sound_frames = 0;
    }
    if (loop_sound_frames <= 16) {
        play_persistent_sound(0x4003AD00, this, &sound_origins[2], 0, 0);
        loop_sound_frames = loop_sound_frames + 1;
    }
}

void TBoss2DeRolLe::position_travel_stub() {}

s32 play_sound(s32 id, Vec *position) {
    return play_sound_effect(id, position, 0, 0);
}

s32 TBoss2DeRolLe::spawn_trap(s32 id, void *owner, Vec *pos) {
    return play_persistent_sound(id, owner, pos, 0, 0);
}

#pragma push
#pragma opt_common_subs off

void TBoss2DeRolLe::advance_phase_wrap() {
    f32 phase;
    pulse_phase = pulse_phase + pulse_speed;
    phase = pulse_phase;
    if (phase >= 2.0f) {
        pulse_phase = phase - 2.0f;
    }
}

#pragma pop

#define SWAP_COLOR_HALVES(x) ((((x) & 0xFF00) << 16) | ((x) >> 16) | (((x) & 0xFF) << 16))

// SWAP_COLOR_HALVES swaps the two halfwords of a packed colour (0xAARRGGBB -> 0xGGBBAARR)

void TBoss2DeRolLe::update_pulsing_colors() {
    s32 i;
    f32 t;
    u8 v;
    u32 c;
    f32 ph;
    t = pulse_phase;
    if (t > 1.0f) {
        t = 2.0f - t;
    }
    v = __cvt_fp2unsigned(255.0f * __fmadds(0.9f, t, 0.1f));
    c = 0xFF000000;
    c |= v << 16;
    c |= v >> 2;
    *boss2_derolle_primary_color_targets[2] = *boss2_derolle_primary_color_targets[0] = SWAP_COLOR_HALVES(c);
    c = 0xFF000000;
    c |= v << 16;
    c |= v << 8;
    *boss2_derolle_primary_color_targets[1] = SWAP_COLOR_HALVES(c);
    ph = pulse_phase;
    for (i = 0; i < 10; i++) {
        ph += 0.2f;
        if (ph > 2.0f) {
            ph -= 2.0f;
        }
        t = ph;
        if (ph > 1.0f) {
            t = 2.0f - ph;
        }
        v = __cvt_fp2unsigned(255.0f * __fmadds(0.9f, t, 0.1f));
        c = 0xFF000000;
        c |= v << 16;
        c |= v << 8;
        boss2_derolle_segment_color_targets[i]->diffuse = SWAP_COLOR_HALVES(c);
    }
}

#undef SWAP_COLOR_HALVES

extern "C" {

void TBoss2DeRolLe::dispatch_action(u32 state, s32 reason) {
    switch (state) {
    case DE_ROL_LE_MODE_OPENING:
        handle_opening_state(reason);
        return;
    case DE_ROL_LE_MODE_INTRO_CAMERA:
        handle_intro_camera_state(reason);
        return;
    case DE_ROL_LE_MODE_DEBUG_PAD_INPUT:
        handle_debug_pad_input(reason);
        return;
    case DE_ROL_LE_MODE_TRAVEL_0_TO_1:
        handle_position_travel_state(reason, 0, 1);
        return;
    case DE_ROL_LE_MODE_SIDE_JUMP_0_TO_2:
        handle_side_jump_state(reason, 0, 2);
        return;
    case DE_ROL_LE_MODE_TRAVEL_0_TO_3:
        handle_position_travel_state(reason, 0, 3);
        return;
    case DE_ROL_LE_MODE_TRAVEL_1_TO_2:
        handle_position_travel_state(reason, 1, 2);
        return;
    case DE_ROL_LE_MODE_TRAVEL_1_TO_0:
        handle_position_travel_state(reason, 1, 0);
        return;
    case DE_ROL_LE_MODE_TRAVEL_2_TO_3:
        handle_position_travel_state(reason, 2, 3);
        return;
    case DE_ROL_LE_MODE_SIDE_JUMP_2_TO_0:
        handle_side_jump_state(reason, 2, 0);
        return;
    case DE_ROL_LE_MODE_TRAVEL_2_TO_1:
        handle_position_travel_state(reason, 2, 1);
        return;
    case DE_ROL_LE_MODE_TRAVEL_3_TO_0:
        handle_position_travel_state(reason, 3, 0);
        return;
    case DE_ROL_LE_MODE_FORWARD_JUMP:
        handle_forward_jump_state(reason);
        return;
    case DE_ROL_LE_MODE_TRAVEL_3_TO_2:
        handle_position_travel_state(reason, 3, 2);
        return;
    case DE_ROL_LE_MODE_BITE_AT_0:
        handle_bite_state(reason, 0);
        return;
    case DE_ROL_LE_MODE_BITE_AT_2:
        handle_bite_state(reason, 2);
        return;
    case DE_ROL_LE_MODE_TENTACLE_VOLLEY_AT_0:
        handle_tentacle_volley_state(reason, 0);
        return;
    case DE_ROL_LE_MODE_TENTACLE_VOLLEY_AT_2:
        handle_tentacle_volley_state(reason, 2);
        return;
    case DE_ROL_LE_MODE_ROLL_DIVE_AT_0:
        handle_roll_dive_state(reason, 0);
        return;
    case DE_ROL_LE_MODE_ROLL_DIVE_AT_2:
        handle_roll_dive_state(reason, 2);
        return;
    case DE_ROL_LE_MODE_PHOTON_PADS_AT_0:
        state_photon_pads(reason, 0);
        return;
    case DE_ROL_LE_MODE_PHOTON_PADS_AT_2:
        state_photon_pads(reason, 2);
        return;
    case DE_ROL_LE_MODE_CEILING_PASS:
        handle_ceiling_pass_state(reason);
        return;
    case DE_ROL_LE_MODE_LAUNCH_FLOOR_MINES:
        state_launch_mines(reason, DE_ROL_LE_MODE_LAUNCH_FLOOR_MINES);
        return;
    case DE_ROL_LE_MODE_LAUNCH_TARGET_MINES:
        state_launch_mines(reason, DE_ROL_LE_MODE_LAUNCH_TARGET_MINES);
        return;
    case DE_ROL_LE_MODE_CEILING_ATTACK:
        state_ceiling_attack(reason);
        return;
    case DE_ROL_LE_MODE_LASER_ATTACK:
        handle_laser_attack_state(reason);
        return;
    case DE_ROL_LE_MODE_SURFACE:
        handle_surface_state(reason, 0);
        return;
    case DE_ROL_LE_MODE_SURFACE_SET_TUNNEL_FLAG:
        handle_surface_state(reason, 1);
        return;
    case DE_ROL_LE_MODE_DEEP_SINK:
        handle_deep_sink_state(reason);
        return;
    case DE_ROL_LE_MODE_DEATH:
        handle_death_state(reason);
        return;
    case DE_ROL_LE_MODE_DESPAWN:
        handle_despawn_state(reason);
    default:
        return;
    }
}
}

void TBoss2DeRolLe::handle_opening_state(u32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = DE_ROL_LE_MOTION_FORWARD;
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
        set_state_and_send(DE_ROL_LE_MODE_INTRO_CAMERA);
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        return;
    case 1:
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
    }
}

void TBoss2DeRolLe::handle_intro_camera_state(u32 reason) {
    Vec *p = &state_vectors[0];
    CameraPlayback cam;
    CameraPlayback cam2;
    Vec v1;
    Vec v2;
    Vec v3;
    f32 t;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = DE_ROL_LE_MOTION_ENTER;
        set_all_intangible();
        state_flags &= ~DE_ROL_LE_FLAG_HOLD_DEATH;
        state_flags &= ~DE_ROL_LE_FLAG_LOOP_SOUND_CUES;
        position.x = 70.0f;
        height_offset = 0.0f;
        rotation.z = 0;
        state_step = DE_ROL_LE_INTRO_CAMERA_STEP_MOTION;
        state_ints[0] = 0;
        state_ints[1] = 0;
        state_floats[0] = 0.0f;
        p->x = 0.0f;
        p->y = 0.0f;
        p->z = 0.0f;
        if (TObjEneDD::check_v2_mode()) {
            cam.index = 1;
            cam.bank = 1;
            cam.flags = 0;
            cam.frame = 0.0f;
            cam.frame_step = 0.8f;
            activate_camera_mode(CAMERA_MODE_SCRIPTED);
            cam.play(ANGLE_DEGREES(40));
        } else {
            cam2.index = 0;
            cam2.bank = 1;
            cam2.flags = 0;
            cam2.frame = 0.0f;
            cam2.frame_step = 0.8f;
            activate_camera_mode(CAMERA_MODE_SCRIPTED);
            cam2.play(ANGLE_DEGREES(40));
        }
        TWindowCtrl::suppress_all_slots();
        get_target_state_b();
        break;
    case ENEMY_STATE_DEBUG_DECIDE:
        if (state_step == DE_ROL_LE_INTRO_CAMERA_STEP_DONE) {
            position_index = 0;
            set_state_and_send(DE_ROL_LE_MODE_DEBUG_PAD_INPUT);
        }
        break;
    case ENEMY_STATE_AI_DECIDE:
        if (state_step == DE_ROL_LE_INTRO_CAMERA_STEP_DONE) {
            position_index = 0;
            advance_action_sequence();
        }
        break;
    case ENEMY_STATE_UPDATE:
        if (state_step == DE_ROL_LE_INTRO_CAMERA_STEP_START_MOVE) {
            requested_action = DE_ROL_LE_MOTION_FORWARD;
            vec3_add_to(&position, p);
            set_move_target_point(0);
            state_step = DE_ROL_LE_INTRO_CAMERA_STEP_MOVE;
        }
        advance_animation();
        switch (state_step) {
        case DE_ROL_LE_INTRO_CAMERA_STEP_WAIT_UNUSED:
            state_ints[1]++;
            if (state_ints[1] >= 55) {
                state_ints[1] = 0;
                state_step = DE_ROL_LE_INTRO_CAMERA_STEP_MOTION;
                position.x = 0.0f;
                position.y = 7.0f;
                position.z = -190.0f;
                height_offset = 0.0f;
                rotation.z = 0;
            }
            break;
        case DE_ROL_LE_INTRO_CAMERA_STEP_MOTION:
            get_node_world_pos(p);
            state_ints[0]++;
            t = frame;
            if (t >= 34.0f && t <= 42.0f) {
                if ((f32)state_ints[0] >= 3.0f) {
                    state_ints[0] = 0;
                    VecCopy(&v1, &position);
                    vec3_add_to(&v1, p);
                    v1.x = __fmadds(30.0f, calc_elapsed_scaled(), v1.x);
                    v1.y = -5.0f;
                    v1.z += 70.0f;
                    spawn_ceil_junk(&v1);
                }
            } else if (t >= 64.0f && t <= 72.0f) {
                if ((f32)state_ints[0] >= 2.0f) {
                    state_ints[0] = 0;
                    VecCopy(&v2, &position);
                    vec3_add_to(&v2, p);
                    v2.x = __fmadds(40.0f, calc_elapsed_scaled(), v2.x);
                    v2.y = -5.0f;
                    v2.z += 40.0f;
                    spawn_ceil_junk(&v2);
                }
            } else if (t >= 110.0f && t <= 120.0f && (f32)state_ints[0] >= 2.0f) {
                state_ints[0] = 0;
                VecCopy(&v3, &position);
                vec3_add_to(&v3, p);
                v3.x = __fmadds(30.0f, calc_elapsed_scaled(), v3.x);
                v3.y = -5.0f;
                v3.z += 70.0f;
                spawn_ceil_junk(&v3);
            }
            if (is_passing_frame(35.0f) || is_passing_frame(112.0f)) {
                play_sound_effect(0x4003AD11, 0, 0, 0);
            } else if (is_passing_frame(65.0f)) {
                play_sound_effect(0x4003AD12, 0, 0, 0);
            }
            if (frame >= 34.0f) {
                position.x -= 1.0f;
            } else if (frame >= 18.0f) {
                position.x -= 5.0f;
            }
            if (test_motion_held()) {
                state_step = DE_ROL_LE_INTRO_CAMERA_STEP_START_MOVE;
                state_flags |= DE_ROL_LE_FLAG_LOOP_SOUND_CUES;
            }
            break;
        case DE_ROL_LE_INTRO_CAMERA_STEP_START_MOVE:
            break;
        case DE_ROL_LE_INTRO_CAMERA_STEP_MOVE:
            position.x = __fmadds(3.0f, destination_direction.x, position.x);
            position.z = __fmadds(3.0f, destination_direction.z, position.z);
            state_floats[0] += 3.0f;
            if (state_floats[0] >= destination_distance) {
                state_step = DE_ROL_LE_INTRO_CAMERA_STEP_WAIT_CAMERA;
            }
            break;
        case DE_ROL_LE_INTRO_CAMERA_STEP_WAIT_CAMERA:
            if (get_scripted_camera_playback()->flags & CameraPlayback::FLAG_DONE) {
                restore_player_cameras();
                state_step = DE_ROL_LE_INTRO_CAMERA_STEP_DONE;
            }
            break;
        }
        break;
    case ENEMY_STATE_LEAVE:
        restore_player_cameras();
        TWindowCtrl::unsuppress_all_slots();
        release_cutscene_players();
        break;
    }
}

void TBoss2DeRolLe::handle_debug_pad_input(u32 reason) {
    u32 b;

    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = DE_ROL_LE_MOTION_FORWARD;
        clear_all_intangible();
        state_flags &= ~DE_ROL_LE_FLAG_HOLD_DEATH;
        state_flags |= DE_ROL_LE_FLAG_LOOP_SOUND_CUES;
        height_offset = 0.0f;
        rotation.z = 0;
        state_ints[0] = 1;
        state_ints[1] = 0;
        state_step = 0;
        break;
    case ENEMY_STATE_DEBUG_DECIDE:
        switch (position_index) {
        case 0:
            b = debug_pad->pressed_buttons;
            if (b & BUTTON_UP) {
                set_state_and_send(DE_ROL_LE_MODE_TRAVEL_0_TO_1);
            } else if (b & BUTTON_LEFT) {
                set_state_and_send(DE_ROL_LE_MODE_SIDE_JUMP_0_TO_2);
            } else if (b & BUTTON_DOWN) {
                set_state_and_send(DE_ROL_LE_MODE_TRAVEL_0_TO_3);
            } else if (b & BUTTON_X) {
                set_state_and_send(DE_ROL_LE_MODE_BITE_AT_0);
            } else if (b & BUTTON_A) {
                set_state_and_send(DE_ROL_LE_MODE_PHOTON_PADS_AT_0);
            } else if (b & BUTTON_B) {
                position.z = -210.0f;
                set_state_and_send(DE_ROL_LE_MODE_INTRO_CAMERA);
            }
            break;
        case 1:
            b = debug_pad->pressed_buttons;
            if (b & BUTTON_LEFT) {
                set_state_and_send(DE_ROL_LE_MODE_TRAVEL_1_TO_2);
            } else if (b & BUTTON_DOWN) {
            } else if (b & BUTTON_RIGHT) {
                set_state_and_send(DE_ROL_LE_MODE_TRAVEL_1_TO_0);
            } else if (b & BUTTON_X) {
                set_state_and_send(DE_ROL_LE_MODE_LAUNCH_FLOOR_MINES);
            } else if (b & BUTTON_A) {
                set_state_and_send(DE_ROL_LE_MODE_LAUNCH_TARGET_MINES);
            } else if (b & BUTTON_B) {
                set_state_and_send(DE_ROL_LE_MODE_DEEP_SINK);
            }
            break;
        case 2:
            b = debug_pad->pressed_buttons;
            if (b & BUTTON_DOWN) {
                set_state_and_send(DE_ROL_LE_MODE_TRAVEL_2_TO_3);
            } else if (b & BUTTON_RIGHT) {
                set_state_and_send(DE_ROL_LE_MODE_SIDE_JUMP_2_TO_0);
            } else if (b & BUTTON_UP) {
                set_state_and_send(DE_ROL_LE_MODE_TRAVEL_2_TO_1);
            } else if (b & BUTTON_X) {
                set_state_and_send(DE_ROL_LE_MODE_BITE_AT_2);
            } else if (b & BUTTON_A) {
                set_state_and_send(DE_ROL_LE_MODE_PHOTON_PADS_AT_2);
            } else if (b & BUTTON_B) {
                set_state_and_send(DE_ROL_LE_MODE_DEEP_SINK);
            }
            break;
        case 3:
            b = debug_pad->pressed_buttons;
            if (b & BUTTON_RIGHT) {
                set_state_and_send(DE_ROL_LE_MODE_TRAVEL_3_TO_0);
            } else if (b & BUTTON_UP) {
                set_state_and_send(DE_ROL_LE_MODE_FORWARD_JUMP);
            } else if (b & BUTTON_LEFT) {
                set_state_and_send(DE_ROL_LE_MODE_TRAVEL_3_TO_2);
            } else if (b & BUTTON_X) {
                set_state_and_send(DE_ROL_LE_MODE_CEILING_PASS);
            } else if (b & BUTTON_A) {
                set_state_and_send(DE_ROL_LE_MODE_CEILING_ATTACK);
            } else if (b & BUTTON_Y) {
                if (TObjBoss2Tunnel::is_active()) {
                    TObjBoss2Tunnel::request_fog_restore();
                } else {
                    TObjBoss2Tunnel::request_fog_on();
                }
            } else if (b & BUTTON_B) {
                set_state_and_send(DE_ROL_LE_MODE_DEATH);
            }
            break;
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (!(motion_flags & MOTION_BLENDING)) {
            play_speed -= 0.03f;
            if (play_speed < 0.6f) {
                play_speed = 0.6f;
            }
        }
        break;
    case 1:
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
    }
}

void TBoss2DeRolLe::handle_position_travel_state(u32 reason, s32 from, s32 to) {
    s32 r;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = DE_ROL_LE_MOTION_FORWARD;
        clear_all_intangible();
        state_flags &= ~DE_ROL_LE_FLAG_HOLD_DEATH;
        state_flags |= DE_ROL_LE_FLAG_LOOP_SOUND_CUES;
        position_index = from;
        next_position_index = to;
        set_position_index(position_index);
        state_step = DE_ROL_LE_TRAVEL_STEP_MOVE;
        state_floats[0] = position.x;
        state_floats[1] = position.z;
        switch (position_index) {
        case 0:
            state_floats[2] = 1.0f;
            switch (next_position_index) {
            case 2:
                break;
            case 1:
                state_ints[0] = DE_ROL_LE_TRAVEL_ROUTE_SIDE_TO_1;
                break;
            case 3:
                state_ints[0] = DE_ROL_LE_TRAVEL_ROUTE_SIDE_TO_3;
                break;
            }
            break;
        case 1:
            state_ints[0] = DE_ROL_LE_TRAVEL_ROUTE_1_TO_SIDE;
            switch (next_position_index) {
            case 1:
                break;
            case 2:
                state_floats[2] = 1.0f;
                break;
            case 0:
                state_floats[2] = -1.0f;
                break;
            }
            break;
        case 2:
            state_floats[2] = -1.0f;
            switch (next_position_index) {
            case 2:
                break;
            case 1:
                state_ints[0] = DE_ROL_LE_TRAVEL_ROUTE_SIDE_TO_1;
                break;
            case 3:
                state_ints[0] = DE_ROL_LE_TRAVEL_ROUTE_SIDE_TO_3;
                break;
            }
            break;
        case 3:
            state_ints[0] = DE_ROL_LE_TRAVEL_ROUTE_3_TO_SIDE;
            switch (next_position_index) {
            case 1:
                break;
            case 2:
                state_floats[2] = 1.0f;
                break;
            case 0:
                state_floats[2] = -1.0f;
                break;
            }
            break;
        }
        switch (state_ints[0]) {
        case DE_ROL_LE_TRAVEL_ROUTE_3_TO_SIDE:
            init_wave_params();
            state_floats[3] = 1.0f;
            break;
        case DE_ROL_LE_TRAVEL_ROUTE_SIDE_TO_1:
            init_head_params();
            state_floats[3] = 1.0f;
            break;
        case DE_ROL_LE_TRAVEL_ROUTE_1_TO_SIDE:
            init_movement();
            state_floats[3] = -1.0f;
            break;
        case DE_ROL_LE_TRAVEL_ROUTE_SIDE_TO_3:
            init_move_params();
            state_floats[3] = -1.0f;
            break;
        }
        break;
    case ENEMY_STATE_DEBUG_DECIDE:
        if (state_step == DE_ROL_LE_TRAVEL_STEP_DONE) {
            set_state_and_send(DE_ROL_LE_MODE_DEBUG_PAD_INPUT);
        }
        break;
    case ENEMY_STATE_AI_DECIDE:
        if (state_step == DE_ROL_LE_TRAVEL_STEP_DONE) {
            advance_action_sequence();
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        position_travel_stub();
        r = 0;
        switch (state_ints[0]) {
        case DE_ROL_LE_TRAVEL_ROUTE_3_TO_SIDE:
            r = update_phase_rising();
            break;
        case DE_ROL_LE_TRAVEL_ROUTE_SIDE_TO_1:
            r = update_phase_is_done();
            position.z = state_floats[1] + motion_z.travelled;
            break;
        case DE_ROL_LE_TRAVEL_ROUTE_1_TO_SIDE:
            r = update_phase_settling();
            position.z = state_floats[1] - motion_z.travelled;
            break;
        case DE_ROL_LE_TRAVEL_ROUTE_SIDE_TO_3:
            r = update_state();
            position.z = state_floats[1] - motion_z.travelled;
            break;
        }
        if (r != 0) {
            state_step = DE_ROL_LE_TRAVEL_STEP_DONE;
        }
        position.x = __fmadds(motion_x.travelled, state_floats[2], state_floats[0]);
        position.z = __fmadds(motion_z.travelled, state_floats[3], state_floats[1]);
        break;
    case ENEMY_STATE_LEAVE:
        position_index = next_position_index;
        break;
    }
}

#pragma fp_contract on

void TBoss2DeRolLe::handle_side_jump_state(u32 reason, s32 from, s32 to) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        clear_all_intangible();
        state_flags |= DE_ROL_LE_FLAG_HOLD_DEATH;
        state_flags &= ~DE_ROL_LE_FLAG_LOOP_SOUND_CUES;
        position_index = from;
        next_position_index = to;
        set_position_index(position_index);
        if (position_index == 0) {
            requested_action = DE_ROL_LE_MOTION_RLJUMP;
            state_floats[0] = -1.0f;
        } else {
            requested_action = DE_ROL_LE_MOTION_LRJUMP;
            state_floats[0] = 1.0f;
        }
        state_step = DE_ROL_LE_SIDE_JUMP_STEP_WAIT_BLEND;
        state_ints[0] = 0;
        state_ints[1] = DE_ROL_LE_SIDE_JUMP_PHASE_FALL_BACK;
        state_floats[1] = 0.0f;
        state_floats[2] = 0.0f;
        state_floats[4] = 0.0f;
        state_floats[5] = 0.0f;
        state_floats[3] = 0.0f;
        state_ints[2] = 0;
        break;
    case ENEMY_STATE_DEBUG_DECIDE:
        if (state_step == DE_ROL_LE_SIDE_JUMP_STEP_DONE) {
            set_state_and_send(DE_ROL_LE_MODE_DEBUG_PAD_INPUT);
        }
        break;
    case ENEMY_STATE_AI_DECIDE:
        if (state_step == DE_ROL_LE_SIDE_JUMP_STEP_DONE) {
            advance_action_sequence();
        }
        break;
    case ENEMY_STATE_UPDATE:
        switch (state_step) {
        case DE_ROL_LE_SIDE_JUMP_STEP_WAIT_BLEND:
            advance_animation();
            if (!(motion_flags & MOTION_BLENDING)) {
                state_step = DE_ROL_LE_SIDE_JUMP_STEP_JUMP;
            }
            break;
        case DE_ROL_LE_SIDE_JUMP_STEP_JUMP:
            advance_animation();
            switch (state_ints[1]) {
            case DE_ROL_LE_SIDE_JUMP_PHASE_FALL_BACK:
                if (frame >= 10.0f) {
                    state_ints[1] = DE_ROL_LE_SIDE_JUMP_PHASE_SWING_OUT;
                    state_floats[4] = 3.25f * state_floats[0];
                }
                break;
            case DE_ROL_LE_SIDE_JUMP_PHASE_SWING_OUT:
                if (frame >= 20.0f) {
                    state_ints[1] = DE_ROL_LE_SIDE_JUMP_PHASE_CLOSE_IN;
                    state_floats[4] = -5.625f * state_floats[0];
                    state_floats[5] = FUSED_ADD_MUL(270.0f - position.z, 72.666664f, -state_floats[3]) / 1034.6666f;
                }
                break;
            case DE_ROL_LE_SIDE_JUMP_PHASE_CLOSE_IN:
                if (frame >= 28.0f) {
                    state_ints[1] = DE_ROL_LE_SIDE_JUMP_PHASE_LEAP;
                    state_floats[1] = (calc_node_height() - state_floats[1]) / 2.5f;
                    state_floats[2] = (2.0f * state_floats[1]) / 56.666664f;
                    state_floats[4] = -6.5294123f * state_floats[0];
                    state_ints[2] = 0;
                }
                break;
            case DE_ROL_LE_SIDE_JUMP_PHASE_LEAP:
                if (frame >= 45.0f) {
                    state_ints[1] = DE_ROL_LE_SIDE_JUMP_PHASE_LAND;
                    state_floats[4] = -15.0f * state_floats[0];
                    motion_z.set_move_params(7.0f, fabs_float(25.0f - position.z), 0.2f, 0.05f);
                    motion_z.speed = -(0.5f * state_floats[3]);
                    state_floats[3] = position.z;
                }
                break;
            case DE_ROL_LE_SIDE_JUMP_PHASE_LAND:
                if (frame >= 46.0f) {
                    state_ints[1] = DE_ROL_LE_SIDE_JUMP_PHASE_MOVE_TO_SIDE;
                    state_floats[4] = state_floats[0] * (__fnmsubs(position.x, state_floats[0], -175.0f) / 36.0f);
                }
                break;
            case DE_ROL_LE_SIDE_JUMP_PHASE_MOVE_TO_SIDE:
                if (frame >= 64.0f) {
                    state_ints[1] = DE_ROL_LE_SIDE_JUMP_PHASE_SETTLE;
                }
                break;
            }
            if (requested_action != DE_ROL_LE_MOTION_FORWARD) {
                if (is_passing_frame(10.0f) || is_passing_frame(41.0f)) {
                    play_sound(0x4003AD11, &sound_origins[0]);
                } else if (is_passing_frame(25.0f)) {
                    play_sound(0x4003AD12, &sound_origins[0]);
                }
            }
            state_ints[2]++;
            if (state_ints[1] != DE_ROL_LE_SIDE_JUMP_PHASE_SETTLE) {
                f32 f = frame;
                if (f >= 24.0f && f <= 32.0f) {
                    if (state_ints[2] >= 3) {
                        Vec v;
                        s32 i;
                        state_ints[2] = 0;
                        VecCopy(&v, &position);
                        for (i = 0; i < ARRAY_COUNT(joint_positions); i++) {
                            if (v.y * joint_positions[i].y < 0.0f) {
                                break;
                            }
                            VecCopy(&v, &joint_positions[i]);
                        }
                        v.x = __fnmsubs(state_floats[0], __fmadds(20.0f, random_ratio(), 40.0f), v.x);
                        v.y = -5.0f;
                        v.z = v.z + __fmadds(20.0f, calc_elapsed_scaled(), 70.0f);
                        spawn_ceil_junk(&v);
                    }
                } else if (f >= 41.0f && f <= 46.0f && state_ints[2] >= 3) {
                    Vec v;
                    state_ints[2] = 0;
                    VecCopy(&v, &position);
                    v.x = __fmadds(state_floats[0], __fmadds(20.0f, random_ratio(), 20.0f), v.x);
                    v.y = -5.0f;
                    v.z = v.z + __fmadds(60.0f, calc_elapsed_scaled(), 10.0f);
                    spawn_ceil_junk(&v);
                }
            }
            switch (state_ints[1]) {
            case DE_ROL_LE_SIDE_JUMP_PHASE_FALL_BACK:
                state_floats[3] = state_floats[3] - 0.2f;
                position.z = position.z + state_floats[3];
                break;
            case DE_ROL_LE_SIDE_JUMP_PHASE_SWING_OUT:
                position.x = position.x + state_floats[4];
                position.z = position.z + state_floats[3];
                break;
            case DE_ROL_LE_SIDE_JUMP_PHASE_CLOSE_IN:
                position.x = position.x + state_floats[4];
                state_floats[3] = state_floats[3] + state_floats[5];
                position.z = position.z + state_floats[3];
                state_floats[1] = calc_node_height();
                break;
            case DE_ROL_LE_SIDE_JUMP_PHASE_LEAP:
                position.x = position.x + state_floats[4];
                frame = frame - 0.19999999f;
                height_offset = height_offset + state_floats[1];
                state_floats[1] = state_floats[1] - state_floats[2];
                position.z = position.z + state_floats[3];
                break;
            case DE_ROL_LE_SIDE_JUMP_PHASE_LAND:
                position.x = position.x + state_floats[4];
                update_angle();
                motion_z.advance();
                position.z = state_floats[3] - motion_z.travelled;
                break;
            case DE_ROL_LE_SIDE_JUMP_PHASE_MOVE_TO_SIDE:
                position.x = position.x + state_floats[4];
                update_angle();
                motion_z.advance();
                position.z = state_floats[3] - motion_z.travelled;
                break;
            case DE_ROL_LE_SIDE_JUMP_PHASE_SETTLE:
                update_angle();
                if (motion_z.advance() == MOTION_PROFILE_ARRIVED) {
                    state_step = DE_ROL_LE_SIDE_JUMP_STEP_DONE;
                }
                position.z = state_floats[3] - motion_z.travelled;
                if (requested_action == DE_ROL_LE_MOTION_FORWARD) {
                    state_flags |= DE_ROL_LE_FLAG_LOOP_SOUND_CUES;
                }
                break;
            }
            break;
        }
        break;
    case ENEMY_STATE_LEAVE:
        position_index = next_position_index;
        state_flags &= ~DE_ROL_LE_FLAG_HOLD_DEATH;
        break;
    }
}

#pragma fp_contract reset

#pragma fp_contract on

void TBoss2DeRolLe::handle_forward_jump_state(u32 reason) {
    Vec va;
    Vec vb;

    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = DE_ROL_LE_MOTION_FORWARD;
        clear_all_intangible();
        state_flags |= DE_ROL_LE_FLAG_HOLD_DEATH;
        state_flags &= ~DE_ROL_LE_FLAG_LOOP_SOUND_CUES;
        position_index = 3;
        set_position_index(position_index);
        state_step = DE_ROL_LE_FORWARD_JUMP_STEP_FALL_BACK;
        state_ints[1] = 0;
        state_ints[0] = DE_ROL_LE_FORWARD_JUMP_PHASE_FALL_BACK;
        state_floats[0] = 0.0f;
        state_floats[1] = 0.0f;
        state_floats[2] = 0.0f;
        state_floats[3] = 0.0f;
        state_ints[2] = 0;
        break;
    case ENEMY_STATE_DEBUG_DECIDE:
        if (state_step == DE_ROL_LE_FORWARD_JUMP_STEP_DONE) {
            set_state_and_send(DE_ROL_LE_MODE_DEBUG_PAD_INPUT);
        }
        break;
    case ENEMY_STATE_AI_DECIDE:
        if (state_step == DE_ROL_LE_FORWARD_JUMP_STEP_DONE) {
            advance_action_sequence();
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        switch (state_step) {
        case DE_ROL_LE_FORWARD_JUMP_STEP_FALL_BACK:
            state_ints[1]++;
            if (state_ints[1] > 20) {
                requested_action = DE_ROL_LE_MOTION_FJUMP;
                state_step = DE_ROL_LE_FORWARD_JUMP_STEP_WAIT_BLEND;
            }
            state_floats[2] -= 0.2f;
            if (state_floats[2] < -7.0f) {
                state_floats[2] = -7.0f;
            }
            position.z += state_floats[2];
            break;
        case DE_ROL_LE_FORWARD_JUMP_STEP_WAIT_BLEND:
            if (!(motion_flags & MOTION_BLENDING)) {
                state_step = DE_ROL_LE_FORWARD_JUMP_STEP_JUMP;
            }
            break;
        case DE_ROL_LE_FORWARD_JUMP_STEP_JUMP:
            switch (state_ints[0]) {
            case DE_ROL_LE_FORWARD_JUMP_PHASE_FALL_BACK:
                if (frame >= 10.5f) {
                    state_ints[0] = DE_ROL_LE_FORWARD_JUMP_PHASE_CLOSE_IN;
                    state_floats[3] = FUSED_ADD_MUL(300.0f - position.z, 49.102562f, -state_floats[2]) / 732.1581f;
                    state_ints[2] = 0;
                }
                break;
            case DE_ROL_LE_FORWARD_JUMP_PHASE_CLOSE_IN:
                if (frame >= 16.0f) {
                    state_ints[0] = DE_ROL_LE_FORWARD_JUMP_PHASE_LEAP;
                    state_floats[0] = 4.0f * (40.0f - position.y) / 30.76923f;
                    state_floats[1] = 2.0f * state_floats[0] / 30.76923f;
                    state_ints[2] = 0;
                }
                break;
            case DE_ROL_LE_FORWARD_JUMP_PHASE_LEAP:
                if (frame >= 22.0f) {
                    state_ints[0] = DE_ROL_LE_FORWARD_JUMP_PHASE_LAND;
                    state_floats[2] *= 0.5f;
                    state_floats[3] = 0.0f;
                }
                break;
            case DE_ROL_LE_FORWARD_JUMP_PHASE_LAND:
                if (frame >= 29.0f) {
                    state_ints[0] = DE_ROL_LE_FORWARD_JUMP_PHASE_SETTLE;
                }
                break;
            }
            if (requested_action != DE_ROL_LE_MOTION_FORWARD) {
                if (is_passing_frame(4.0f) || is_passing_frame(22.0f)) {
                    play_sound(0x4003AD11, &sound_origins[0]);
                } else if (is_passing_frame(14.0f)) {
                    play_sound(0x4003AD12, &sound_origins[0]);
                }
            }
            switch (state_ints[0]) {
            case DE_ROL_LE_FORWARD_JUMP_PHASE_CLOSE_IN:
                state_ints[2]++;
                if (frame >= 13.5f && state_ints[2] >= 2) {
                    state_ints[2] = 0;
                    VecCopy(&va, &position);
                    va.x = __fmadds(50.0f, calc_elapsed_scaled(), va.x);
                    va.y = -5.0f;
                    va.z += 180.0f;
                    spawn_ceil_junk(&va);
                }
                break;
            case DE_ROL_LE_FORWARD_JUMP_PHASE_LEAP:
            case DE_ROL_LE_FORWARD_JUMP_PHASE_LAND:
                state_ints[2]++;
                if (state_ints[2] >= 2 && frame >= 21.0f && frame <= 26.0f) {
                    state_ints[2] = 0;
                    VecCopy(&vb, &position);
                    vb.x = __fmadds(50.0f, calc_elapsed_scaled(), vb.x);
                    vb.y = -5.0f;
                    vb.z += -20.0f;
                    spawn_ceil_junk(&vb);
                }
                break;
            }
            switch (state_ints[0]) {
            case DE_ROL_LE_FORWARD_JUMP_PHASE_FALL_BACK:
                state_floats[2] -= 0.2f;
                if (state_floats[2] < -7.0f) {
                    state_floats[2] = -7.0f;
                }
                position.z += state_floats[2];
                break;
            case DE_ROL_LE_FORWARD_JUMP_PHASE_CLOSE_IN:
                state_floats[2] += state_floats[3];
                position.z += state_floats[2];
                state_floats[0] = calc_node_height();
                break;
            case DE_ROL_LE_FORWARD_JUMP_PHASE_LEAP:
                position.z += state_floats[2];
                height_offset += state_floats[0];
                state_floats[0] -= state_floats[1];
                frame -= 0.105000004f;
                break;
            case DE_ROL_LE_FORWARD_JUMP_PHASE_LAND:
            case DE_ROL_LE_FORWARD_JUMP_PHASE_SETTLE:
                if (state_floats[3] <= 0.0f) {
                    state_floats[2] -= 0.2f;
                    if (state_floats[2] <= 0.0f) {
                        state_floats[3] = 1.0f;
                        motion_z.set_move_params(7.0f, fabs_float(500.0f - position.z), 0.2f, 0.05f);
                        state_floats[2] = position.z;
                    } else {
                        position.z += state_floats[2];
                    }
                } else if (motion_z.advance() == MOTION_PROFILE_ARRIVED) {
                    state_step = DE_ROL_LE_FORWARD_JUMP_STEP_DONE;
                } else {
                    position.z = state_floats[2] - motion_z.travelled;
                }
                update_angle();
                break;
            }
            break;
        }
        break;
    case ENEMY_STATE_LEAVE:
        position_index = 1;
        state_flags &= ~DE_ROL_LE_FLAG_HOLD_DEATH;
        break;
    }
}

#pragma fp_contract reset

void TBoss2DeRolLe::handle_bite_state(u32 reason, s32 side) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = DE_ROL_LE_MOTION_FORWARD;
        clear_all_intangible();
        state_flags |= DE_ROL_LE_FLAG_HOLD_DEATH;
        state_flags &= ~DE_ROL_LE_FLAG_LOOP_SOUND_CUES;
        position_index = side;
        set_position_index(position_index);
        state_floats[0] = 0.0f;
        state_floats[3] = 0.0f;
        state_floats[2] = 0.0f;
        state_floats[1] = 0.0f;
        state_floats[4] = -0.2f;
        state_floats[5] = 0.0f;
        state_floats[6] = position.z;
        state_floats[7] = 0.0f;
        state_ints[0] = 0;
        state_step = DE_ROL_LE_BITE_STEP_WAIT;
        state_ints[1] = 0;
        state_emitter = 0;
        state_ints[2] = 0;
        break;
    case ENEMY_STATE_DEBUG_DECIDE: {
        u32 buttons = debug_pad->pressed_buttons;
        if (buttons & BUTTON_X) {
            if (position_index == 0) {
                set_state_and_send(DE_ROL_LE_MODE_TENTACLE_VOLLEY_AT_0);
            } else {
                set_state_and_send(DE_ROL_LE_MODE_TENTACLE_VOLLEY_AT_2);
            }
        } else if (buttons & BUTTON_A) {
            if (position_index == 0) {
                set_state_and_send(DE_ROL_LE_MODE_ROLL_DIVE_AT_0);
            } else {
                set_state_and_send(DE_ROL_LE_MODE_ROLL_DIVE_AT_2);
            }
        }
        break;
    }
    case ENEMY_STATE_AI_DECIDE:
        if (requested_action == DE_ROL_LE_MOTION_BITE_LLOOP || requested_action == DE_ROL_LE_MOTION_BITE_RLOOP) {
            advance_action_sequence();
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        switch (state_step) {
        case DE_ROL_LE_BITE_STEP_WAIT:
            state_ints[0]++;
            if (state_ints[0] > 10) {
                state_ints[0] = 0;
                state_step = DE_ROL_LE_BITE_STEP_WAIT_BLEND;
                if (position_index == 0) {
                    requested_action = DE_ROL_LE_MOTION_R_BITE;
                    state_floats[0] = -1.0f;
                } else {
                    requested_action = DE_ROL_LE_MOTION_L_BITE;
                    state_floats[0] = 1.0f;
                }
            }
            break;
        case DE_ROL_LE_BITE_STEP_WAIT_BLEND:
            if (!(motion_flags & MOTION_BLENDING)) {
                state_step = DE_ROL_LE_BITE_STEP_FALL_BACK;
            }
            break;
        case DE_ROL_LE_BITE_STEP_FALL_BACK:
            if (frame >= 6.0f) {
                state_step = DE_ROL_LE_BITE_STEP_CLOSE_IN;
                state_floats[3] = 0.0f;
                state_floats[1] = position.x;
                state_floats[2] = __fmsubs(100.0f, state_floats[0], state_floats[1]) / 7.0f;
                state_floats[4] = -(state_floats[5] / 7.0f);
                state_floats[6] = position.z;
                state_floats[5] = 0.0f;
            }
            break;
        case DE_ROL_LE_BITE_STEP_CLOSE_IN:
            if (frame >= 13.0f) {
                state_step = DE_ROL_LE_BITE_STEP_RISE;
                state_floats[3] = 0.0f;
                state_floats[1] = 100.0f * state_floats[0];
                state_floats[2] = __fmsubs(135.0f, state_floats[0], state_floats[1]) / 7.0f;
                state_floats[6] = position.z;
                state_floats[4] = (2.0f * (10.0f - position.z)) / 144.0f;
                state_floats[5] = 0.0f;
            }
            break;
        case DE_ROL_LE_BITE_STEP_RISE:
            if (frame >= 20.0f) {
                state_step = DE_ROL_LE_BITE_STEP_ROLL;
                state_floats[3] = 0.0f;
                state_floats[1] = 135.0f * state_floats[0];
                state_floats[2] = __fmsubs(100.0f, state_floats[0], state_floats[1]) / 5.0f;
                state_floats[7] = (1280.0f * -state_floats[0]) / 5.0f;
            }
            break;
        case DE_ROL_LE_BITE_STEP_ROLL:
            if (frame >= 25.0f) {
                s32 i;
                state_step = DE_ROL_LE_BITE_STEP_HOLD;
                TCameraCtrl::set_shake_preset(CAMERA_SHAKE_HEAVY);
                if (position_index == 0) {
                    TObjBoss2Tunnel::start_sway_negative_x();
                } else {
                    TObjBoss2Tunnel::start_sway_positive_x();
                }
                play_sound(0x4003A507, &sound_origins[0]);
                for (i = 0; i < ARRAY_COUNT(tentacles); i++) {
                    tentacles[i]->raise();
                }
            }
            break;
        case DE_ROL_LE_BITE_STEP_HOLD:
            break;
        }
        state_ints[1]++;
        if (state_step != DE_ROL_LE_BITE_STEP_WAIT && state_step != DE_ROL_LE_BITE_STEP_WAIT_BLEND) {
            if (frame >= 15.0f && frame <= 17.0f && state_ints[1] >= 2) {
                Vec v;
                f32 s;
                state_ints[1] = 0;
                VecCopy(&v, &part_points[0]);
                s = 50.0f * random_ratio();
                v.x = __fnmsubs(state_floats[0], s, v.x);
                v.y = -5.0f;
                v.z += 40.0f;
                spawn_ceil_junk(&v);
            }
            if (is_passing_frame(15.0f)) {
                play_sound(0x4003AD11, &sound_origins[0]);
            }
            if (state_emitter == 0) {
                state_emitter = create_particle_emitter(&position, 353);
                if (state_emitter != 0) {
                    state_emitter->enable();
                }
            } else if (frame >= 24.0f && frame <= 30.0f) {
                state_ints[2]++;
                if (state_ints[2] % 4 == 0) {
                    state_emitter->set_position(&node_positions[7]);
                } else if (state_ints[2] % 4 == 2) {
                    state_emitter->set_position(&node_positions[8]);
                } else {
                    state_emitter->enable();
                }
            } else {
                state_emitter->enable();
            }
        }
        switch (state_step) {
        case DE_ROL_LE_BITE_STEP_WAIT:
        case DE_ROL_LE_BITE_STEP_WAIT_BLEND:
        case DE_ROL_LE_BITE_STEP_FALL_BACK:
            state_floats[5] += state_floats[4];
            if (state_floats[5] < -7.0f) {
                state_floats[5] = -7.0f;
            }
            position.z += state_floats[5];
            break;
        case DE_ROL_LE_BITE_STEP_CLOSE_IN: {
            f32 t = frame - 6.0f;
            position.x = __fmadds(state_floats[2], t, state_floats[1]);
            f32 h = 0.5f * state_floats[4];
            position.z = __fmadds(t, __fmadds(h, t, -7.0f), state_floats[6]);
            if (is_passing_frame(8.5f)) {
                play_sound(0x4003AD12, &sound_origins[0]);
            }
            break;
        }
        case DE_ROL_LE_BITE_STEP_RISE: {
            f32 t = frame - 13.0f;
            position.x = __fmadds(state_floats[2], t, state_floats[1]);
            f32 h = 0.5f * state_floats[4];
            position.z = __fmadds(t, h * t, state_floats[6]);
            height_offset = 28.0f * t;
            if (height_offset > 4.0f) {
                height_offset = 4.0f;
            }
            break;
        }
        case DE_ROL_LE_BITE_STEP_ROLL: {
            f32 t = frame - 20.0f;
            f32 u;
            position.x = __fmadds(state_floats[2], t, state_floats[1]);
            u = frame - 13.0f;
            {
                f32 h = 0.5f * state_floats[4];
                f32 w = u * (h * u);
                position.z = state_floats[6] + w;
            }
            rotation.z = state_floats[7] * t;
            break;
        }
        case DE_ROL_LE_BITE_STEP_HOLD:
            break;
        }
        break;
    case ENEMY_STATE_LEAVE:
        state_flags &= ~DE_ROL_LE_FLAG_HOLD_DEATH;
        if (state_emitter != 0) {
            state_emitter->queue_destruction();
            state_emitter = 0;
        }
        break;
    }
}

void TBoss2DeRolLe::handle_tentacle_volley_state(u32 reason, s32 side) {
    Vec v;
    s32 a;
    s32 ok;
    s32 i;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        clear_all_intangible();
        state_flags &= ~DE_ROL_LE_FLAG_HOLD_DEATH;
        state_flags &= ~DE_ROL_LE_FLAG_LOOP_SOUND_CUES;
        position_index = side;
        set_move_direction(position_index);
        if (position_index == 0) {
            requested_action = DE_ROL_LE_MOTION_BITE_RLOOP;
        } else {
            requested_action = DE_ROL_LE_MOTION_BITE_LLOOP;
        }
        state_step = DE_ROL_LE_TENTACLE_VOLLEY_STEP_WAIT;
        state_ints[0] = 0;
        state_ints[1] = 0;
        if (TObjEneDD::check_v2_mode()) {
            state_ints[2] = derolle_params[0]->volley_interval;
            state_ints[3] = derolle_params[0]->volley_hold_time;
        } else {
            state_ints[2] = 180;
            state_ints[3] = 120;
        }
        break;
    case ENEMY_STATE_DEBUG_DECIDE:
        if (state_step == DE_ROL_LE_TENTACLE_VOLLEY_STEP_DONE) {
            if (position_index == 0) {
                set_state_and_send(DE_ROL_LE_MODE_ROLL_DIVE_AT_0);
            } else {
                set_state_and_send(DE_ROL_LE_MODE_ROLL_DIVE_AT_2);
            }
        }
        break;
    case ENEMY_STATE_AI_DECIDE:
        if (state_step == DE_ROL_LE_TENTACLE_VOLLEY_STEP_DONE) {
            advance_action_sequence();
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        switch (state_step) {
        case DE_ROL_LE_TENTACLE_VOLLEY_STEP_WAIT:
            state_ints[0]++;
            if (state_ints[0] > 40) {
                state_step = DE_ROL_LE_TENTACLE_VOLLEY_STEP_ATTACK;
                state_ints[0] = 0;
                state_ints[1] = 0;
            }
            break;
        case DE_ROL_LE_TENTACLE_VOLLEY_STEP_ATTACK:
            state_ints[0]++;
            if (state_ints[0] >= state_ints[2]) {
                state_ints[0] = 0;
                if (enemy_has_live_target() != 0) {
                    VecCopy(&v, &current_target->position);
                } else {
                    f32 r = 120.0f * random_ratio();
                    a = get_random_scaled();
                    v.x = r * sin_table_lookup(a);
                    v.y = -1.85f;
                    v.z = r * cos_table_lookup(a);
                    TObjBoss2Tunnel::adjust_to_ground(&v, &v);
                }
                tentacles[state_ints[1]]->start_attack_at_target(&v, state_ints[3]);
                state_ints[1]++;
                if (state_ints[1] >= ARRAY_COUNT(tentacles)) {
                    state_ints[0] = 0;
                    state_step = DE_ROL_LE_TENTACLE_VOLLEY_STEP_WAIT_REST;
                }
            }
            break;
        case DE_ROL_LE_TENTACLE_VOLLEY_STEP_WAIT_REST:
            ok = 1;
            state_ints[0]++;
            for (i = 0; i < ARRAY_COUNT(tentacles); i++) {
                if (!tentacles[i]->is_turning_to_rest()) {
                    ok = 0;
                    break;
                }
            }
            if (ok != 0 || state_ints[0] > 600) {
                state_step = DE_ROL_LE_TENTACLE_VOLLEY_STEP_DONE;
            }
            break;
        }
        break;
    case ENEMY_STATE_SEND_REQUEST:
        pick_random_target();
        break;
    case ENEMY_STATE_LEAVE: {
        s32 j;
        for (j = 0; j < ARRAY_COUNT(tentacles); j++) {
            tentacles[j]->drop_back();
        }
    } break;
    }
}

void TBoss2DeRolLe::handle_roll_dive_state(u32 reason, s32 side) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        clear_all_intangible();
        state_flags |= DE_ROL_LE_FLAG_HOLD_DEATH;
        state_flags &= ~DE_ROL_LE_FLAG_LOOP_SOUND_CUES;
        position_index = side;
        set_move_direction(position_index);
        if (position_index == 0) {
            state_floats[1] = -1.0f;
            requested_action = DE_ROL_LE_MOTION_BITE_RLOOP;
        } else {
            state_floats[1] = 1.0f;
            requested_action = DE_ROL_LE_MOTION_BITE_LLOOP;
        }
        state_step = DE_ROL_LE_ROLL_DIVE_STEP_SINK;
        state_ints[0] = 0;
        state_floats[0] = 0.0f;
        state_floats[3] = -1.0f;
        state_floats[2] = 0.0f;
        state_ints[4] = 1280;
        TObjBoss2Tunnel::stop_sway();
        break;
    case ENEMY_STATE_DEBUG_DECIDE:
        if (state_step == DE_ROL_LE_ROLL_DIVE_STEP_DONE) {
            set_state_and_send(DE_ROL_LE_MODE_DEBUG_PAD_INPUT);
        }
        break;
    case ENEMY_STATE_AI_DECIDE:
        if (state_step == DE_ROL_LE_ROLL_DIVE_STEP_DONE) {
            advance_action_sequence();
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        switch (state_step) {
        case DE_ROL_LE_ROLL_DIVE_STEP_SINK:
            state_floats[2] += 0.2f;
            position.z -= state_floats[2];
            state_floats[0] += 0.08f;
            position.x = __fmadds(state_floats[0], state_floats[1], position.x);
            state_floats[3] += 0.1f;
            height_offset -= state_floats[3];
            state_ints[4] += 256.0f;
            if ((f32)state_ints[4] >= 16384.0f) {
                state_ints[4] = 0x4000;
            }
            rotation.z = (s32)((f32)state_ints[4] * -state_floats[1]);
            if (state_ints[0] == 0 && state_ints[4] >= 0x2200) {
                state_ints[0] = 1;
                play_sound(0x4003AD12, &sound_origins[0]);
            }
            if (height_offset < -137.0f) {
                state_step = DE_ROL_LE_ROLL_DIVE_STEP_RISE;
                set_position_index(position_index);
                height_offset = -137.0f;
                requested_action = DE_ROL_LE_MOTION_FORWARD;
                state_floats[3] = 0.0f;
                state_flags &= ~DE_ROL_LE_FLAG_HOLD_DEATH;
                state_flags |= DE_ROL_LE_FLAG_LOOP_SOUND_CUES;
            }
            break;
        case DE_ROL_LE_ROLL_DIVE_STEP_RISE:
            height_offset += 2.0f;
            if (height_offset >= 0.0f) {
                height_offset = 0.0f;
                state_step = DE_ROL_LE_ROLL_DIVE_STEP_DONE;
            }
            break;
        }
        break;
    case ENEMY_STATE_LEAVE:
        state_flags &= ~DE_ROL_LE_FLAG_HOLD_DEATH;
        break;
    case 1:
    case ENEMY_STATE_DECIDE:
    case ENEMY_STATE_SEND_REQUEST:
    case ENEMY_STATE_RECEIVE_REQUEST:
    case ENEMY_STATE_OWNER_UPDATE:
        break;
    }
}

void TBoss2DeRolLe::handle_ceiling_pass_state(u32 reason) {
    Vec v;

    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = DE_ROL_LE_MOTION_FORWARD;
        clear_all_intangible();
        state_flags = state_flags | DE_ROL_LE_FLAG_HOLD_DEATH;
        state_flags = state_flags & ~DE_ROL_LE_FLAG_LOOP_SOUND_CUES;
        set_position_index(3);
        state_step = DE_ROL_LE_CEILING_PASS_STEP_SINK;
        state_ints[0] = 0;
        state_ints[1] = 30;
        state_floats[0] = 0.0f;
        state_floats[1] = 3.0f;
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
        if (state_step == DE_ROL_LE_CEILING_PASS_STEP_DONE) {
            set_state_and_send(DE_ROL_LE_MODE_DEBUG_PAD_INPUT);
        }
        return;
    case ENEMY_STATE_AI_DECIDE:
        if (state_step == DE_ROL_LE_CEILING_PASS_STEP_DONE) {
            advance_action_sequence();
            return;
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        switch (state_step) {
        case DE_ROL_LE_CEILING_PASS_STEP_SINK:
            state_floats[0] += 0.2f;
            position.z -= state_floats[0];
            state_floats[1] += -0.2f;
            height_offset += state_floats[1];
            if (height_offset < -137.0f) {
                state_step = DE_ROL_LE_CEILING_PASS_STEP_WAIT_BEFORE_PASS;
                state_ints[0] = 0;
            }
            break;
        case DE_ROL_LE_CEILING_PASS_STEP_WAIT_BEFORE_PASS:
            state_ints[0] += 1;
            if (state_ints[0] >= 45) {
                state_step = DE_ROL_LE_CEILING_PASS_STEP_PASS;
                requested_action = DE_ROL_LE_MOTION_FD02;
                position.z = -1200.0f;
                rotation.z = ANGLE_DEGREES(180);
                height_offset = 93.0f;
            }
            break;
        case DE_ROL_LE_CEILING_PASS_STEP_PASS:
            state_ints[1] += 1;
            if (state_ints[1] >= 30) {
                state_ints[1] = 0;
            }
            spawn_trap(0x40039E02, this, &sound_origins[0]);
            position.z += 6.0f;
            if (position.z >= 360.0f) {
                state_step = DE_ROL_LE_CEILING_PASS_STEP_SINK_AFTER_PASS;
                state_floats[1] = 0.0f;
            }
            if (random_ratio() <= derolle_params[0]->ceil_junk_chance) {
                VecCopy(&v, &position);
                v.x = __fmadds(derolle_params[0]->ceil_junk_drift, calc_elapsed_scaled(), v.x);
                v.z = __fnmsubs(100.0f, random_ratio(), v.z);
                v.y += 10.0f + height_offset;
                TObjBoss2CeilJunk::create(&v);
            }
            break;
        case DE_ROL_LE_CEILING_PASS_STEP_SINK_AFTER_PASS:
            play_speed -= 0.02f;
            if (play_speed < 0.0f) {
                play_speed = 0.0f;
            }
            if (height_offset > 0.0f) {
                state_floats[1] += -0.1f;
                position.z += 4.8f;
            } else {
                position.z += 1.2f;
            }
            height_offset += state_floats[1];
            if (height_offset < -137.0f) {
                state_step = DE_ROL_LE_CEILING_PASS_STEP_WAIT_AFTER_PASS;
                state_ints[0] = 0;
                play_sound(0x4003AD12, &sound_origins[0]);
            }
            break;
        case DE_ROL_LE_CEILING_PASS_STEP_WAIT_AFTER_PASS:
            state_ints[0] += 1;
            if (state_ints[0] >= 45) {
                state_step = DE_ROL_LE_CEILING_PASS_STEP_RISE;
                requested_action = DE_ROL_LE_MOTION_FORWARD;
                position_index = 1;
                set_position_index(position_index);
                rotation.z = 0;
                height_offset = -137.0f;
                TObjBoss2Tunnel::request_fog_on();
            }
            break;
        case DE_ROL_LE_CEILING_PASS_STEP_RISE:
            height_offset += 0.9f;
            if (height_offset >= 0.0f) {
                height_offset = 0.0f;
                state_step = DE_ROL_LE_CEILING_PASS_STEP_DONE;
            }
            break;
        }
        break;
    default:
        break;
    }
}

void TBoss2DeRolLe::state_photon_pads(u32 reason, s32 position) {
    s32 i;

    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = DE_ROL_LE_MOTION_BEAM02;
        clear_all_intangible();
        state_flags = state_flags & ~DE_ROL_LE_FLAG_HOLD_DEATH;
        state_flags = state_flags & ~DE_ROL_LE_FLAG_LOOP_SOUND_CUES;
        position_index = position;
        set_position_index(position_index);
        state_step = 0;
        state_ints[0] = DE_ROL_LE_PHOTON_PADS_STEP_WAIT_BLEND;
        state_floats[0] = -1000.0f;
        photon_pad_level = photon_pad_level + 1;
        if (photon_pad_level >= 3) {
            photon_pad_level = 0;
        }
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
        if (test_motion_held()) {
            set_state_and_send(DE_ROL_LE_MODE_DEBUG_PAD_INPUT);
            return;
        }
        break;
    case ENEMY_STATE_AI_DECIDE:
        if (test_motion_held()) {
            advance_action_sequence();
            return;
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        switch (state_ints[0]) {
        case DE_ROL_LE_PHOTON_PADS_STEP_WAIT_BLEND:
            if (!(motion_flags & MOTION_BLENDING)) {
                spawn_photon_pad(state_step, photon_pad_level);
                state_ints[0] = DE_ROL_LE_PHOTON_PADS_STEP_SPAWN;
                return;
            }
            break;
        case DE_ROL_LE_PHOTON_PADS_STEP_SPAWN:
            i = state_step;
            if (joint_positions[i].y < joint_positions[i + 1].y) {
                state_step = i + 1;
                if ((f32)state_step >= 4.0f) {
                    state_ints[0] = DE_ROL_LE_PHOTON_PADS_STEP_DONE;
                }
                spawn_photon_pad(state_step, photon_pad_level);
            }
            break;
        }
        break;
    default:
        break;
    }
}

void TBoss2DeRolLe::state_launch_mines(u32 reason, s32 state) {
    Vec *pos;
    s32 i;
    s32 j;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        state_flags &= ~DE_ROL_LE_FLAG_HOLD_DEATH;
        state_flags |= DE_ROL_LE_FLAG_LOOP_SOUND_CUES;
        requested_action = DE_ROL_LE_MOTION_SCATTER;
        position_index = 1;
        set_position_index(position_index);
        break;
    case ENEMY_STATE_DEBUG_DECIDE:
        if (test_motion_held()) {
            set_state_and_send(DE_ROL_LE_MODE_DEBUG_PAD_INPUT);
        }
        break;
    case ENEMY_STATE_AI_DECIDE:
        if (test_motion_held()) {
            advance_action_sequence();
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (is_passing_frame(18.0f)) {
            pos = &node_positions[18];
            if (state == DE_ROL_LE_MODE_LAUNCH_FLOOR_MINES) {
                for (i = 0; i < ARRAY_COUNT(mines); i++) {
                    mines[i]->set_launch_position_velocity(pos, &TBoss2DeRolLe::mine_ground_targets[i]);
                }
            } else if (enemy_has_live_target() != 0) {
                for (j = 0; j < ARRAY_COUNT(target_mines); j++) {
                    target_mines[j]->init_launch(pos, current_target, j);
                }
            }
            play_sound(0x4003A303, &sound_origins[1]);
        }
        break;
    case ENEMY_STATE_SEND_REQUEST:
        if (state == DE_ROL_LE_MODE_LAUNCH_TARGET_MINES) {
            pick_random_target();
        }
        break;
    }
}

void TBoss2DeRolLe::state_ceiling_attack(u32 reason) {
    Vec v;
    f32 frame_now;

    switch (reason) {
    case ENEMY_STATE_ENTER:
        state_flags = state_flags & ~DE_ROL_LE_FLAG_HOLD_DEATH;
        state_flags = state_flags | DE_ROL_LE_FLAG_LOOP_SOUND_CUES;
        clear_all_intangible();
        requested_action = DE_ROL_LE_MOTION_BEAM_A;
        position_index = 3;
        set_position_index(position_index);
        state_step = 0;
        laser_shot_count = 0;
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
        if (requested_action == DE_ROL_LE_MOTION_BEAMWAIT) {
            set_state_and_send(DE_ROL_LE_MODE_LASER_ATTACK);
        }
        return;
    case ENEMY_STATE_AI_DECIDE:
        if (requested_action == DE_ROL_LE_MOTION_BEAMWAIT) {
            advance_action_sequence();
            return;
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        state_step = state_step + 1;
        frame_now = frame;
        if (frame_now >= 10.0f && frame_now <= 14.0f && (f32)state_step >= 3.0f) {
            state_step = 0;
            VecCopy(&v, &position);
            v.x = __fmadds(30.0f, calc_elapsed_scaled(), v.x);
            v.y = -5.0f;
            v.z += 80.0f;
            spawn_ceil_junk(&v);
        }
        if (is_passing_frame(10.0f)) {
            play_sound(0x4003AD12, &sound_origins[0]);
        }
        break;
    default:
        break;
    }
}

void TBoss2DeRolLe::handle_laser_attack_state(u32 reason) {
    Vec *vel;
    Vec *hit;
    vel = &state_vectors[0];
    switch (reason) {
    case ENEMY_STATE_ENTER:
        state_flags &= ~DE_ROL_LE_FLAG_HOLD_DEATH;
        state_flags |= DE_ROL_LE_FLAG_LOOP_SOUND_CUES;
        clear_all_intangible();
        requested_action = DE_ROL_LE_MOTION_BEAMWAIT;
        position_index = 3;
        set_position_index(position_index);
        fill_value_array(attack_history);
        state_step = DE_ROL_LE_LASER_ATTACK_STEP_WAIT;
        state_ints[0] = 0;
        state_ints[1] = 0;
        state_ints[4] = 0;
        state_floats[0] = 0.0f;
        state_floats[1] = 0.0f;
        vel->x = 0.0f;
        vel->y = 0.0f;
        vel->z = 0.0f;
        state_emitter = NULL;
        break;
    case ENEMY_STATE_DEBUG_DECIDE:
        if (state_step == DE_ROL_LE_LASER_ATTACK_STEP_DONE) {
            if (laser_shot_count >= 4) {
                set_state_and_send(DE_ROL_LE_MODE_SURFACE);
            } else {
                set_state_and_send(DE_ROL_LE_MODE_LASER_ATTACK);
            }
        }
        break;
    case ENEMY_STATE_AI_DECIDE:
        if (state_step == DE_ROL_LE_LASER_ATTACK_STEP_DONE) {
            advance_action_sequence();
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        splash_joint = 6;
        switch (state_step) {
        case DE_ROL_LE_LASER_ATTACK_STEP_WAIT:
            state_ints[0]++;
            if (state_ints[0] >= 20) {
                state_ints[0] = 0;
                state_step = DE_ROL_LE_LASER_ATTACK_STEP_CHARGE;
                fill_value_array(attack_history);
                requested_action = DE_ROL_LE_MOTION_BEAM_B;
                if (enemy_check_target_valid() != 0) {
                    VecCopy(vel, &current_target->position);
                } else {
                    vel->x = 0.0f;
                    vel->y = 0.0f;
                    vel->z = 0.0f;
                }
                calc_offset_position();
                activate_laser_light();
                play_sound(0x4003A809, &sound_origins[0]);
            }
            break;
        case DE_ROL_LE_LASER_ATTACK_STEP_CHARGE:
            if (laser_shot_count != 0 && TObjEneDD::check_v2_mode()) {
                frame = 13.0f;
            }
            if (frame <= 12.0f) {
                if (state_emitter == NULL) {
                    state_emitter =
                        spawn_continuous_particle_effect_with_flags(&part_points[0], 290, PARTICLE_FLAG_ANY_DISTANCE);
                    if (state_emitter != NULL) {
                        state_emitter->enable();
                    }
                } else {
                    Vec a;
                    VecCopy(&a, &part_points[0]);
                    a.x = __fmadds(2.0f, 5.0f * part_points[1].x, a.x);
                    a.y = __fmadds(5.0f, part_points[1].y, a.y);
                    a.z = __fmadds(5.0f, part_points[1].z, a.z);
                    state_emitter->set_position(&a);
                }
            } else if (state_emitter != NULL) {
                state_emitter->queue_destruction();
                state_emitter = NULL;
            }
            calc_offset_position();
            if (frame >= 13.0f) {
                frame = 13.0f;
                state_step = DE_ROL_LE_LASER_ATTACK_STEP_FIRE;
                subtract_vector(vel, &part_points[0]);
                normalize_vector_xz(vel);
                vel->y = 0.0f;
                state_ints[4] = RADIANS_TO_ANGLE * atan2_float(vel->x, vel->z);
                state_floats[0] = 80.0f;
                spawn_particle_effect_with_flags(&part_points[0], 294, PARTICLE_FLAG_ANY_DISTANCE);
            }
            break;
        case DE_ROL_LE_LASER_ATTACK_STEP_FIRE: {
            f32 k;
            f32 dist;
            f32 s;
            CsnHit *col;
            frame = 13.0f;
            state_floats[0] += 30.0f;
            if (state_emitter == NULL) {
                state_emitter =
                    spawn_continuous_particle_effect_with_flags(&part_points[0], 375, PARTICLE_FLAG_ANY_DISTANCE);
                if (state_emitter != NULL) {
                    state_emitter->enable();
                }
            } else {
                Vec b;
                VecCopy(&b, &part_points[0]);
                b.x = __fmadds(2.0f, 5.0f * part_points[1].x, b.x);
                b.y = __fmadds(5.0f, part_points[1].y, b.y);
                b.z = __fmadds(5.0f, part_points[1].z, b.z);
                state_emitter->set_position(&b);
            }
            {
                Vec e;
                Vec c;
                Vec p;
                Vec d;
                f32 h;
                f32 dy;
                f32 t;
                hit = &state_vectors[1];
                h = part_points[0].y;
                dy = -10.0f - h;
                e.x = vel->x * state_floats[0];
                e.y = dy;
                e.z = vel->z * state_floats[0];
                t = (10.0f - h) / dy;
                c.x = e.x * t;
                c.y = dy * t;
                c.z = e.z * t;
                vec3_add_to(&c, &part_points[0]);
                VecCopy(hit, &e);
                vec3_add_to(hit, &part_points[0]);
                state_floats[1] += 5.0f;
                if (state_floats[1] >= 20.0f) {
                    state_floats[1] -= 20.0f;
                }
                s = state_floats[1];
                VecCopy(&p, &part_points[0]);
                VecCopy(&d, hit);
                subtract_vector(&d, &p);
                dist = normalize_vector_safe(&d);
                p.x = __fmadds(d.x, s, p.x);
                p.y = __fmadds(d.y, s, p.y);
                p.z = __fmadds(d.z, s, p.z);
                k = 20.0f;
                d.x *= k;
                d.y *= k;
                d.z *= k;
                for (; dist > s; s += k) {
                    spawn_particle_effect_with_flags(&p, 374, PARTICLE_FLAG_ANY_DISTANCE);
                    vec3_add_to(&p, &d);
                }
                col = csnVector(&c, hit, 0x16EF);
                if (col != NULL) {
                    VecCopy(hit, &col->contact->point);
                    if (hit_trail == NULL) {
                        hit_trail = new TBoss2DeRolLeLaserTrail(this, 6, 292);
                    } else {
                        hit_trail->push_ring_point(hit);
                    }
                    if (hit_trail_long == NULL) {
                        hit_trail_long = new TBoss2DeRolLeLaserTrail(this, 15, 293);
                    } else {
                        hit_trail_long->push_ring_point(hit);
                    }
                }
                {
                    DragonAttackParams r = derolle_laser_hit_effect_params;
                    r.attack.power = derolle_params[0]->laser_power;
                    TObjEneDD::setup_instance(this, hit, &r, attack_history);
                }
            }
            spawn_trap(0x4003B00A, this, hit);
            if (state_floats[0] >= 500.0f) {
                state_floats[0] = 500.0f;
                state_step = DE_ROL_LE_LASER_ATTACK_STEP_RECOVER;
                if (state_emitter != NULL) {
                    state_emitter->queue_destruction();
                    state_emitter = NULL;
                }
            }
            break;
        }
        case DE_ROL_LE_LASER_ATTACK_STEP_RECOVER:
            if (TObjEneDD::check_v2_mode()) {
                state_step = DE_ROL_LE_LASER_ATTACK_STEP_DONE;
            }
            if (test_motion_held()) {
                state_step = DE_ROL_LE_LASER_ATTACK_STEP_DONE;
            }
            break;
        }
        break;
    case ENEMY_STATE_SEND_REQUEST:
        pick_random_target();
        break;
    case ENEMY_STATE_LEAVE:
        laser_shot_count++;
        free_laser();
        if (state_emitter != NULL) {
            state_emitter->queue_destruction();
            state_emitter = NULL;
        }
        if (hit_trail != NULL) {
            hit_trail->queue_destruction();
            hit_trail = NULL;
        }
        if (hit_trail_long != NULL) {
            hit_trail_long->queue_destruction();
            hit_trail_long = NULL;
        }
        break;
    }
}

void TBoss2DeRolLe::handle_surface_state(u32 reason, s32 set_tunnel_flag) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        state_flags &= ~DE_ROL_LE_FLAG_HOLD_DEATH;
        state_flags |= DE_ROL_LE_FLAG_LOOP_SOUND_CUES;
        requested_action = DE_ROL_LE_MOTION_BEAM_C;
        clear_all_intangible();
        position_index = 3;
        set_position_index(position_index);
        if (set_tunnel_flag != 0) {
            TObjBoss2Tunnel::request_fog_restore();
        }
        break;
    case ENEMY_STATE_DEBUG_DECIDE:
        if (requested_action == DE_ROL_LE_MOTION_FORWARD) {
            set_state_and_send(DE_ROL_LE_MODE_DEBUG_PAD_INPUT);
        }
        break;
    case ENEMY_STATE_AI_DECIDE:
        if (requested_action == DE_ROL_LE_MOTION_FORWARD) {
            advance_action_sequence();
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        break;
    }
}

void TBoss2DeRolLe::handle_deep_sink_state(u32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        state_flags = state_flags | DE_ROL_LE_FLAG_HOLD_DEATH;
        state_flags = state_flags & ~DE_ROL_LE_FLAG_LOOP_SOUND_CUES;
        set_all_intangible();
        rotation.x = 0;
        height_offset = 0.0f;
        return;
    case ENEMY_STATE_AI_DECIDE:
        if (requested_action == DE_ROL_LE_MOTION_FORWARD) {
            advance_action_sequence();
        }
        break;
    case ENEMY_STATE_OWNER_UPDATE:
        if (height_offset < -200.0f) {
            set_state_and_send(DE_ROL_LE_MODE_DEATH);
            return;
        }
        break;
    case ENEMY_STATE_UPDATE:
        height_offset = height_offset - 2.0f;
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
    }
}

void TBoss2DeRolLe::handle_death_state(u32 reason) {
    CameraPlayback cam;
    Vec v;
    Vec w;
    Vec save;
    s32 i;
    f32 t;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        state_flags &= ~DE_ROL_LE_FLAG_LOOP_SOUND_CUES;
        state_flags |= DE_ROL_LE_FLAG_HOLD_DEATH;
        set_all_intangible();
        requested_action = DE_ROL_LE_MOTION_DIE;
        position_index = 3;
        set_position_index(position_index);
        rotation.x = 0;
        height_offset = 0.0f;
        state_step = DE_ROL_LE_DEATH_STEP_MOTION;
        state_ints[0] = 0;
        state_ints[4] = 0;
        body_hp = 0;
        for (i = 0; i < ARRAY_COUNT(tentacles); i++) {
            tentacles[i]->speed_up_sway();
        }
        TWindowCtrl::suppress_all_slots();
        cam.index = 0;
        cam.bank = 2;
        cam.flags = 0;
        cam.frame = 0.0f;
        cam.frame_step = 0.7f;
        activate_camera_mode(CAMERA_MODE_SCRIPTED);
        cam.play(ANGLE_DEGREES(60));
        set_scripted_camera_origin(&position, &position, &rotation);
        break;
    case ENEMY_STATE_DEBUG_DECIDE:
        if (debug_pad->pressed_buttons & BUTTON_X) {
            actorFlags &= ~ACTOR_FLAG_DEAD;
            clear_all_intangible();
            set_state_and_send(DE_ROL_LE_MODE_DEBUG_PAD_INPUT);
        }
        break;
    case ENEMY_STATE_AI_DECIDE:
        if (state_step == DE_ROL_LE_DEATH_STEP_DONE) {
            set_state_and_send(DE_ROL_LE_MODE_DESPAWN);
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        switch (state_step) {
        case DE_ROL_LE_DEATH_STEP_MOTION:
            if (is_passing_frame(27.0f)) {
                play_cue_stream_file("deldeath.adx");
            } else if (is_passing_frame(20.0f)) {
                play_sound_effect(0x4003AD11, 0, 0, 0);
            } else if (is_passing_frame(99.0f)) {
                play_sound_effect(0x4003AD12, 0, 0, 0);
                start_pad_rumble_all(0xC0, 15);
            }
            state_ints[0]++;
            t = frame;
            if (t >= 20.0f && t <= 28.0f) {
                if ((f32)state_ints[0] >= 2.0f) {
                    state_ints[0] = 0;
                    VecCopy(&v, &position);
                    for (i = 0; i < ARRAY_COUNT(joint_positions); i++) {
                        if (v.y * joint_positions[i].y < 0.0f) {
                            break;
                        }
                        VecCopy(&v, &joint_positions[i]);
                    }
                    v.x = __fmadds(40.0f, calc_elapsed_scaled(), v.x);
                    v.y = -5.0f;
                    v.z = __fmadds(80.0f, random_ratio(), v.z);
                    spawn_ceil_junk(&v);
                }
            } else if (t >= 99.0f && t <= 140.0f && (f32)state_ints[0] >= 2.0f) {
                state_ints[0] = 0;
                VecCopy(&w, &position);
                w.x += __fmadds(40.0f, calc_elapsed_scaled(), 20.0f);
                w.y = -5.0f;
                w.z += __fmadds(40.0f, calc_elapsed_scaled(), 20.0f);
                spawn_ceil_junk(&w);
            }
            if (frame >= 20.0f) {
                splash_joint = 5;
            }
            if (frame > 100.0f) {
                state_step = DE_ROL_LE_DEATH_STEP_SINK;
            }
            break;
        case DE_ROL_LE_DEATH_STEP_BOB_UNUSED:
            state_ints[4] += 1024;
            height_offset = 0.5f * (6.0f * (cos_table_lookup(state_ints[4]) - 1.0f));
            break;
        case DE_ROL_LE_DEATH_STEP_SINK:
            height_offset -= 1.0f;
            if (height_offset < -100.0f) {
                state_step = DE_ROL_LE_DEATH_STEP_DONE;
                TWindowCtrl::unsuppress_all_slots();
                restore_player_cameras();
            }
            break;
        }
        break;
    case 1:
        break;
    case ENEMY_STATE_DECIDE:
        break;
    case ENEMY_STATE_LEAVE:
        VecCopy(&save, &position);
        position.x = -55.8f;
        position.y = 2.0f;
        position.z = 60.29f;
        update_prev_position();
        for (i = 0; i != ARRAY_COUNT(joints); i++) {
            assign_slots_from_list(joints[i]);
        }
        refresh_and_send_entity_flags();
        set_story_flag_or_send_quest_flag(STORY_FLAG_DE_ROL_LE_DEFEATED);
        VecCopy(&position, &save);
        update_prev_position();
        actorFlags = ENEMY_STATE_BOSS_DEFEATED;
        sync_enemy_state(0);
        TWindowCtrl::unsuppress_all_slots();
        restore_player_cameras();
        break;
    case ENEMY_STATE_SEND_REQUEST:
        break;
    case ENEMY_STATE_RECEIVE_REQUEST:
        break;
    case ENEMY_STATE_OWNER_UPDATE:
        break;
    }
}

void TBoss2DeRolLe::handle_despawn_state(u32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = DE_ROL_LE_MOTION_DIE;
        set_all_intangible();
        state_flags = state_flags | DE_ROL_LE_FLAG_HOLD_DEATH;
        state_flags = state_flags & ~DE_ROL_LE_FLAG_LOOP_SOUND_CUES;
        TObjBoss2Tunnel::request_brake();
        if (TObjBoss2Tunnel::is_active()) {
            TObjBoss2Tunnel::request_fog_restore();
        }
        break;
    case ENEMY_STATE_UPDATE:
        queue_destruction();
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
    }
}

// The model-node callback the body draws with: records the listed nodes' positions, the breakup
// piece points and the matrices the tentacles and joints follow.
void derolle_capture_node_points(NJS_OBJECT *) {
    if (derolle_capture_node_index == derolle_position_node_ids[derolle_capture_position_index]) {
        forward_transform_to_view(&derolle_capture_origin, derolle_capture_positions);
        derolle_capture_position_index += 1;
        derolle_capture_positions++;
    }
    if (derolle_capture_node_index == 51) {
        push_matrix();
        forward_split_screen_view_matrix();
        matrix_mult_vec_array(0, derolle_part_transform_template, derolle_capture_part_points, 4);
        pop_matrix();
        subtract_vector(&derolle_capture_part_points[1], &derolle_capture_part_points[0]);
    }
    if ((derolle_capture_flags & DE_ROL_LE_FLAG_BODY_BREAKUP_REQUESTED) && derolle_capture_node_index >= 77 &&
        derolle_capture_node_index <= 88) {
        push_matrix();
        forward_split_screen_view_matrix();
        get_current_matrix(derolle_capture_node_matrices);
        pop_matrix();
        derolle_capture_node_matrices++;
    }
    if (derolle_capture_node_index >= 29 && derolle_capture_node_index <= 32) {
        push_matrix();
        forward_split_screen_view_matrix();
        get_current_matrix(derolle_capture_tentacle_matrices);
        pop_matrix();
        derolle_capture_tentacle_matrices++;
    }
    derolle_capture_node_index += 1;
}

void derolle_begin_node_capture(TBoss2DeRolLe *boss) {
    derolle_capture_node_index = 0;
    copy_argb(&derolle_capture_color, &boss->body_color);
    derolle_capture_flags = boss->state_flags;
    derolle_capture_position_index = 0;
    derolle_capture_positions = boss->node_positions;
    derolle_capture_tentacle_matrices = boss->tentacle_matrices;
    derolle_capture_node_matrices = boss->node_matrices;
    derolle_capture_part_points = boss->part_points;
}

void copy_argb(NJS_ARGB *dst, NJS_ARGB *src) {
    dst->a = src->a;
    dst->r = src->r;
    dst->g = src->g;
    dst->b = src->b;
}

void TBoss2DeRolLe::render() {
    NJS_ARGB *col;
    s32 i;
    Vec *out;

    if (this->get_target_info() != 0) {
        render_body();
        return;
    }
    update_object_view_visibility(1000.0f, 1000.0f);
    saved_model_render_flags = model_render_flags;
    saved_chunk_polygon_flags_and_mask = chunk_polygon_flags_and_mask;
    saved_chunk_polygon_flags_or_mask = chunk_polygon_flags_or_mask;
    TObjEneDD::enable_model_depth_write();
    begin_effect_render();
    push_matrix();
    post_translate_matrix(&position.x);
    translate_matrix(0, 0.0f, height_offset, 0.0f);
    rotate_matrix_y(0, rotation.y);
    rotate_matrix_x(0, rotation.x);
    rotate_matrix_z(0, rotation.z);
    {
        Vec sc = { 2.0f, 2.0f, 2.0f };
        scale_current_matrix(&sc.x);
    }
    update_pulsing_colors();
    for (i = 0; i < ARRAY_COUNT(joints); i++) {
        joints[i]->apply_flash_color();
    }
    if (state_flags & DE_ROL_LE_FLAG_BODY_BREAKUP_SPAWNED) {
        derolle_breakup_node->child = derolle_breakup_stub_nodes;
    } else {
        derolle_breakup_node->child = derolle_breakup_node_child;
    }
    derolle_begin_node_capture(this);
    set_texture_list(texlist);
    set_chunk_model_node_callback(derolle_capture_node_points);
    {
        NJS_ARGB saved;
        col = &scene_light_state.color;
        copy_argb(&saved, col);
        if (TObjBoss2Tunnel::is_active()) {
            scene_light_state.color.r = 0.3f;
            scene_light_state.color.g = 0.4f;
            scene_light_state.color.b = 0.5f;
            current_scene_light->apply_scene_light_stub(&scene_light_state);
            ambient_light_instance->update_stub();
        }
        this->draw();
        copy_argb(col, &saved);
    }
    set_chunk_model_node_callback(NULL);
    current_scene_light->debug_scene_light_hook();
    pop_matrix();
    chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
    chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
    model_render_flags = saved_model_render_flags;
    end_effect_render();
    {
        Vec v;
        out = joint_positions;
        VecCopy(&v, &node_positions[0]);
        vec3_add_to(&v, &node_positions[9]);
        v.x *= 0.5f;
        v.y *= 0.5f;
        v.z *= 0.5f;
        VecCopy(out, &v);
        VecCopy(&v, &node_positions[9]);
        vec3_add_to(&v, &node_positions[11]);
        v.x *= 0.5f;
        v.y *= 0.5f;
        v.z *= 0.5f;
        VecCopy(out + 1, &v);
        out += 2;
        for (i = 0; i < 8; i++) {
            VecCopy(&v, &node_positions[i + 11]);
            vec3_add_to(&v, &node_positions[i + 12]);
            v.x *= 0.5f;
            v.y *= 0.5f;
            v.z *= 0.5f;
            VecCopy(out, &v);
            out++;
        }
    }
    part_group.render_nodes();
}

int TBoss2DeRolLe::vfunc_105() {
    return this->get_target_info();
}

#pragma push
#pragma opt_common_subs off

void TBoss2DeRolLe::render_body() {
    s32 i;
    NJS_MOTION *motion;
    s32 idx;
    f32 frame;
    f32 max;
    this->update_object_view_visibility(1000.0f, 1000.0f);
    saved_model_render_flags = model_render_flags;
    TObjEneDD::enable_model_depth_write();
    push_matrix();
    post_translate_matrix(&position.x);
    rotate_matrix_y(0, this->rotation.y);
    rotate_matrix_x(0, this->rotation.x);
    rotate_matrix_z(0, this->rotation.z);
    Vec scale = { 2.0f, 2.0f, 2.0f };
    TObjEneDD::check_v2_mode();
    scale_current_matrix(&scale.x);
    for (i = 0; i < ARRAY_COUNT(joints); i++) {
        joints[i]->apply_flash_color();
    }
    idx = parameters[0];
    if (idx < 0) {
        idx = 0;
    } else if (idx >= 17) {
        idx = 16;
    }
    motion = motion_list[action_table[idx].motion].motion;
    if (test_previous_buttons_packed(&controller_input_state.controllers[2], BUTTON_A)) {
        max = motion->nbFrame - 1;
        this->frame = this->frame + parameters[2];
        while (this->frame < 0.0f) {
            this->frame = this->frame + max;
        }
        while (this->frame > max) {
            this->frame = this->frame - max;
        }
        frame = this->frame;
    } else {
        frame = parameters[1];
        if (frame < 0.0f) {
            frame = 0.0f;
        } else if (frame > (motion->nbFrame - 1)) {
            frame = motion->nbFrame;
        }
    }
    derolle_begin_node_capture(this);
    set_chunk_model_node_callback(derolle_capture_node_points);
    set_texture_list(this->texlist);
    draw_model_motion(model, motion, frame);
    set_chunk_model_node_callback(NULL);
    current_scene_light->debug_scene_light_hook();
    pop_matrix();
}

#pragma pop
