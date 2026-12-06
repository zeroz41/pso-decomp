#include "pso/system/Difficulty.h"
#include "pso/system/memory.h"
#include "pso/system/SoundEffect.h"
#include "pso/system/BmlAccessors.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "pso/system/ControllerInputState.h"
#include "pso/enemy/EnemyStateEvent.h"
#include "pso/enemy/EnemyRtIndex.h"

#define TOBJECT_OUT_OF_LINE_HELPERS
#include "pso/object/base/TObjBase.h"

#include <ginja/MotionContext.h>
#include <ginja/DebugFont.h>
#include "AngleUnits.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"

struct NJS_OBJECT;

#include "pso/math/FloatRounding.h"

#include "pso/enemy/TObjEnemy.h"

#include "pso/system/NinjaTypes.h"

#include "types.h"
#include <string.h>

#include "pso/camera/CameraPlayback.h"

#include "pso/render/NinjaUtil.h"

#include "pso/ui/hud/TRaderMapCore.h"

#include "pso/object/base/TObjMotion.h"

#include "pso/boss/barbaray/TBoss7PhotonBullet.h"

#include "pso/boss/barbaray/TBoss7Tentacle.h"

#include "pso/effect/particle/TParticleCtrl.h"

#include "pso/boss/volopt/TBoss3Volopt.h"

#include "pso/boss/darkfalz/TBoss4DarkFalz.h"

#include "pso/boss/darkfalz/TBoss4Type2.h"

#include "pso/boss/barbaray/TBoss7Joint.h"

#include "pso/boss/barbaray/TBoss7LaserPtcl.h"
#include "pso/map/CsnQuery.h"
#include "pso/boss/TBoss7LaserImpact.h"
#include "pso/network/protocol/subcmd_6x.h"
#include <ginja/MatrixStack.h>
#include "pso/boss/barbaray/TBoss7TentacleNeedle.h"

#include "pso/boss/barbaray/TBoss7LaserLight.h"

#include "pso/boss/barbaray/TBoss7DeRolLeCLaserTrail.h"

#include "pso/boss/goldragon/TBoss8Dragon.h"

#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/boss/barbaray/TObjBoss7Tunnel.h"
#include "pso/boss/barbaray/TObjBoss7RaftSplash.h"

#include "pso/boss/DragonAttackParams.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/system/GameModeQueries.h"

#include "pso/enemy/dd/TObjEneDD_ST.h"

#include "pso/camera/TCameraCtrl.h"

#include "pso/network/TLobby.h"

#include "pso/ui/hud/TNowLoading.h"

#include "pso/ui/window/TWindowCtrl.h"

#include <ginja/TextureState.h>

#include "pso/player/TObjPlayer.h"

#include "pso/boss/barbaray/TBoss7DeRolLeC.h"

#include "pso/enemy/TObjEnemyCustom.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"

// The BML resource descriptor, followed by the action table that
// TBoss7DeRolLeC's constructor hands to set_action_table.
extern Boss7LoadCallback boss7_derolle_c_load_callbacks[6];
extern BmlResourceDescriptor bm_boss7_de_rol_le_c_resource_descriptor;
extern TObjMotionAction de_rol_le_c_action_table[BARBA_RAY_MOTION_COUNT];

#include "pso/boss/barbaray/TBoss7Crawfish.h"

#include "pso/system/task/TObject.h"

#include "pso/system/vector.h"

#include "pso/boss/barbaray/TBoss7PhotonPad.h"

#include <stddef.h>

#include "pso/player/PlayerCommands.h"

#include <ginja/AngleLookup.h>

#include <ginja/MatrixStack.h>

#include "pso/object/base/TObjChara.h"

#include <ginja/ChunkModelDraw.h>

#include <ginja/MatrixVector.h>
#include <ginja/MatrixOps.h>

#include "pso/boss/goldragon/AreaAttackHistory.h"

#include "pso/enemy/AttackTargetHistory.h"

#include "pso/render/TNodeMatrixRecorder.h"

#include "pso/system/BmlResource.h"

#include "pso/system/task/TMainTask.h"
#include "pso/boss/barbaray/TBoss7JointBreakUp.h"
#include "pso/camera/CameraHelpers.h"
#include "pso/object/TObjControl.h"
#include <ginja/MatrixTransforms.h>
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/render/model_render_state.h"
#include "pso/map/area/AreaScene.h"
#include "pso/boss/barbaray/TBoss7BodyBreakUp.h"
#include "pso/player/PlayerSlots.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/quest/QuestStoryFlags.h"
#include "pso/enemy/BattleParamTables.h"
#include "fused.h"

extern const s32 boss7_derolle_c_body_point_node_ids[21] = { 24, 26, 28, 29,  30,  31,  34,  69,  74,  95, 96,
                                                             97, 98, 99, 100, 101, 102, 103, 104, 105, -1 };

extern const Vec boss7_derolle_c_position_points[10] = { { -175.0f, 7.0f, 25.0f },   { 0.0f, 7.0f, 500.0f },
                                                         { 175.0f, 7.0f, 25.0f },    { 0.0f, 7.0f, -250.0f },
                                                         { 0.0f, 7.0f, 25.0f },      { -205.0f, -100.0f, 25.0f },
                                                         { 0.0f, -100.0f, 530.0f },  { 205.0f, -100.0f, 25.0f },
                                                         { 0.0f, -100.0f, -280.0f }, { 0.0f, -100.0f, 25.0f } };

extern const DragonAttackParams boss7_derolle_c_hit_effect_params = { 0, 0.0f, 8.0f, { 5.0f, 1 } };

extern const DragonAttackParams boss7_laser_particle_params = { 0, 120.0f, 16.0f, { 20.0f, 1 } };

extern const Boss7ActionStep boss7_derolle_c_actions_normal[68] = {
    { BARBA_RAY_MODE_INTRO_CAMERA, 0 },
    { BARBA_RAY_MODE_TRAVEL_0_TO_1, 0 },
    { BARBA_RAY_MODE_TRAVEL_1_TO_0, 0 },
    { BARBA_RAY_MODE_PHOTON_PAD_SPAWN_AT_0, 0 },
    { BARBA_RAY_MODE_TRAVEL_0_TO_1, 0 },
    { BARBA_RAY_MODE_SUBMERGE, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_Z, 0 },
    { BARBA_RAY_MODE_TRAVEL_6_TO_9, 0 },
    { BARBA_RAY_MODE_TENTACLE_NEEDLE_BARRAGE, 0 },
    { BARBA_RAY_MODE_TRAVEL_9_TO_5, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_Z, 0 },
    { BARBA_RAY_MODE_EMERGE, 0 },
    { BARBA_RAY_MODE_BITE_AT_0, 0 },
    { BARBA_RAY_MODE_WAIT, 10 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_0, 0 },
    { BARBA_RAY_MODE_BITE_AT_0, 0 },
    { BARBA_RAY_MODE_WAIT, 7 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_0, 0 },
    { BARBA_RAY_MODE_SUBMERGE, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_X, 0 },
    { BARBA_RAY_MODE_TRAVEL_5_TO_9, 0 },
    { BARBA_RAY_MODE_TENTACLE_NEEDLE_BARRAGE, 0 },
    { BARBA_RAY_MODE_TRAVEL_9_TO_7, 0 },
    { BARBA_RAY_MODE_EMERGE, 0 },
    { BARBA_RAY_MODE_PHOTON_PAD_SPAWN_AT_2, 0 },
    { BARBA_RAY_MODE_BITE_AT_2, 0 },
    { BARBA_RAY_MODE_WAIT, 10 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_2, 0 },
    { BARBA_RAY_MODE_BITE_AT_2, 0 },
    { BARBA_RAY_MODE_WAIT, 7 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_2, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_X, 0 },
    { BARBA_RAY_MODE_SIDE_JUMP_2_TO_0, 0 },
    { BARBA_RAY_MODE_SUBMERGE, 0 },
    { BARBA_RAY_MODE_TRAVEL_5_TO_8, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_Z, 0 },
    { BARBA_RAY_MODE_EMERGE, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_Z, 0 },
    { BARBA_RAY_MODE_CEILING_ATTACK, 0 },
    { BARBA_RAY_MODE_LASER_ATTACK, 0 },
    { BARBA_RAY_MODE_LASER_ATTACK, 0 },
    { BARBA_RAY_MODE_SURFACE, 0 },
    { BARBA_RAY_MODE_FORWARD_JUMP, 0 },
    { BARBA_RAY_MODE_SUBMERGE, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_Z, 0 },
    { BARBA_RAY_MODE_TRAVEL_6_TO_9, 0 },
    { BARBA_RAY_MODE_TENTACLE_NEEDLE_BARRAGE, 0 },
    { BARBA_RAY_MODE_TRAVEL_9_TO_7, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_X, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_X, 0 },
    { BARBA_RAY_MODE_EMERGE, 0 },
    { BARBA_RAY_MODE_PHOTON_PAD_SPAWN_AT_2, 0 },
    { BARBA_RAY_MODE_BITE_AT_2, 0 },
    { BARBA_RAY_MODE_WAIT, 10 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_2, 0 },
    { BARBA_RAY_MODE_SIDE_JUMP_2_TO_0, 0 },
    { BARBA_RAY_MODE_PHOTON_PAD_SPAWN_AT_0, 0 },
    { BARBA_RAY_MODE_BITE_AT_0, 0 },
    { BARBA_RAY_MODE_WAIT, 10 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_0, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_X, 0 },
    { BARBA_RAY_MODE_TRAVEL_0_TO_3, 0 },
    { BARBA_RAY_MODE_CEILING_ATTACK, 0 },
    { BARBA_RAY_MODE_LASER_ATTACK, 0 },
    { BARBA_RAY_MODE_LASER_ATTACK, 0 },
    { BARBA_RAY_MODE_SURFACE, 0 },
    { BARBA_RAY_MODE_FORWARD_JUMP, 0 },
    { BARBA_RAY_SEQUENCE_STEP_RESTART, 0 },
};

extern const Boss7ActionStep boss7_derolle_c_actions_hard[87] = {
    { BARBA_RAY_MODE_INTRO_CAMERA, 0 },
    { BARBA_RAY_MODE_TRAVEL_0_TO_1, 0 },
    { BARBA_RAY_MODE_TRAVEL_1_TO_2, 0 },
    { BARBA_RAY_MODE_PHOTON_PAD_SPAWN_AT_2, 0 },
    { BARBA_RAY_MODE_SUBMERGE, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_X, 1 },
    { BARBA_RAY_MODE_TRAVEL_7_TO_9, 0 },
    { BARBA_RAY_MODE_TENTACLE_NEEDLE_BARRAGE, 0 },
    { BARBA_RAY_MODE_TRAVEL_9_TO_5, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_X, 2 },
    { BARBA_RAY_MODE_EMERGE, 0 },
    { BARBA_RAY_MODE_PHOTON_PAD_SPAWN_AT_0, 0 },
    { BARBA_RAY_MODE_BITE_AT_0, 0 },
    { BARBA_RAY_MODE_WAIT, 3 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_0, 0 },
    { BARBA_RAY_MODE_BITE_AT_0, 0 },
    { BARBA_RAY_MODE_WAIT, 3 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_0, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_X, 3 },
    { BARBA_RAY_MODE_BITE_AT_0, 0 },
    { BARBA_RAY_MODE_WAIT, 1 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_0, 0 },
    { BARBA_RAY_MODE_SUBMERGE, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_X, 3 },
    { BARBA_RAY_MODE_TRAVEL_5_TO_9, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_X, 1 },
    { BARBA_RAY_MODE_TENTACLE_NEEDLE_BARRAGE, 0 },
    { BARBA_RAY_MODE_TRAVEL_9_TO_7, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_X, 1 },
    { BARBA_RAY_MODE_EMERGE, 0 },
    { BARBA_RAY_MODE_PHOTON_PAD_SPAWN_AT_2, 0 },
    { BARBA_RAY_MODE_BITE_AT_2, 0 },
    { BARBA_RAY_MODE_WAIT, 3 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_2, 0 },
    { BARBA_RAY_MODE_BITE_AT_2, 0 },
    { BARBA_RAY_MODE_WAIT, 3 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_2, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_X, 3 },
    { BARBA_RAY_MODE_BITE_AT_2, 0 },
    { BARBA_RAY_MODE_WAIT, 1 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_2, 0 },
    { BARBA_RAY_MODE_SIDE_JUMP_2_TO_0, 0 },
    { BARBA_RAY_MODE_SUBMERGE, 0 },
    { BARBA_RAY_MODE_TRAVEL_5_TO_8, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_Z, 2 },
    { BARBA_RAY_MODE_EMERGE, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_Z, 3 },
    { BARBA_RAY_MODE_CEILING_ATTACK, 0 },
    { BARBA_RAY_MODE_LASER_ATTACK, 0 },
    { BARBA_RAY_MODE_LASER_ATTACK, 0 },
    { BARBA_RAY_MODE_SURFACE, 0 },
    { BARBA_RAY_MODE_FORWARD_JUMP, 0 },
    { BARBA_RAY_MODE_SUBMERGE, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_Z, 1 },
    { BARBA_RAY_MODE_TRAVEL_6_TO_9, 0 },
    { BARBA_RAY_MODE_TENTACLE_NEEDLE_BARRAGE, 0 },
    { BARBA_RAY_MODE_TRAVEL_9_TO_7, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_Z, 2 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_Z, 2 },
    { BARBA_RAY_MODE_EMERGE, 0 },
    { BARBA_RAY_MODE_PHOTON_PAD_SPAWN_AT_2, 0 },
    { BARBA_RAY_MODE_BITE_AT_2, 0 },
    { BARBA_RAY_MODE_WAIT, 2 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_2, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_X, 4 },
    { BARBA_RAY_MODE_BITE_AT_2, 0 },
    { BARBA_RAY_MODE_WAIT, 2 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_2, 0 },
    { BARBA_RAY_MODE_SIDE_JUMP_2_TO_0, 0 },
    { BARBA_RAY_MODE_PHOTON_PAD_SPAWN_AT_0, 0 },
    { BARBA_RAY_MODE_BITE_AT_0, 0 },
    { BARBA_RAY_MODE_WAIT, 2 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_0, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_X, 4 },
    { BARBA_RAY_MODE_BITE_AT_0, 0 },
    { BARBA_RAY_MODE_WAIT, 2 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_0, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_X, 3 },
    { BARBA_RAY_MODE_TRAVEL_0_TO_3, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_Z, 3 },
    { BARBA_RAY_MODE_CEILING_ATTACK, 0 },
    { BARBA_RAY_MODE_LASER_ATTACK, 0 },
    { BARBA_RAY_MODE_LASER_ATTACK, 0 },
    { BARBA_RAY_MODE_SURFACE, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_Z, 3 },
    { BARBA_RAY_MODE_FORWARD_JUMP, 0 },
    { BARBA_RAY_SEQUENCE_STEP_RESTART, 0 },
};

extern const Boss7ActionStep boss7_derolle_c_actions_very_hard[88] = {
    { BARBA_RAY_MODE_INTRO_CAMERA, 0 },
    { BARBA_RAY_MODE_TRAVEL_0_TO_1, 0 },
    { BARBA_RAY_MODE_TRAVEL_1_TO_0, 0 },
    { BARBA_RAY_MODE_PHOTON_PAD_SPAWN_AT_0, 0 },
    { BARBA_RAY_MODE_SUBMERGE, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_X, 3 },
    { BARBA_RAY_MODE_TRAVEL_5_TO_9, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_X, 5 },
    { BARBA_RAY_MODE_TENTACLE_NEEDLE_BARRAGE, 0 },
    { BARBA_RAY_MODE_TRAVEL_9_TO_7, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_X, 3 },
    { BARBA_RAY_MODE_EMERGE, 0 },
    { BARBA_RAY_MODE_PHOTON_PAD_SPAWN_AT_2, 0 },
    { BARBA_RAY_MODE_BITE_AT_2, 0 },
    { BARBA_RAY_MODE_WAIT, 3 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_2, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_X, 4 },
    { BARBA_RAY_MODE_BITE_AT_2, 0 },
    { BARBA_RAY_MODE_WAIT, 3 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_2, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_X, 3 },
    { BARBA_RAY_MODE_SUBMERGE, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_X, 5 },
    { BARBA_RAY_MODE_TRAVEL_5_TO_9, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_X, 1 },
    { BARBA_RAY_MODE_TENTACLE_NEEDLE_BARRAGE, 0 },
    { BARBA_RAY_MODE_TRAVEL_9_TO_5, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_X, 5 },
    { BARBA_RAY_MODE_EMERGE, 0 },
    { BARBA_RAY_MODE_PHOTON_PAD_SPAWN_AT_0, 0 },
    { BARBA_RAY_MODE_BITE_AT_0, 0 },
    { BARBA_RAY_MODE_WAIT, 3 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_0, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_X, 4 },
    { BARBA_RAY_MODE_BITE_AT_0, 0 },
    { BARBA_RAY_MODE_WAIT, 3 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_0, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_X, 5 },
    { BARBA_RAY_MODE_BITE_AT_0, 0 },
    { BARBA_RAY_MODE_WAIT, 3 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_0, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_X, 3 },
    { BARBA_RAY_MODE_SIDE_JUMP_0_TO_2, 0 },
    { BARBA_RAY_MODE_SUBMERGE, 0 },
    { BARBA_RAY_MODE_TRAVEL_7_TO_8, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_Z, 2 },
    { BARBA_RAY_MODE_EMERGE, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_Z, 7 },
    { BARBA_RAY_MODE_CEILING_ATTACK, 0 },
    { BARBA_RAY_MODE_LASER_ATTACK, 0 },
    { BARBA_RAY_MODE_LASER_ATTACK, 0 },
    { BARBA_RAY_MODE_SURFACE, 0 },
    { BARBA_RAY_MODE_FORWARD_JUMP, 0 },
    { BARBA_RAY_MODE_SUBMERGE, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_Z, 1 },
    { BARBA_RAY_MODE_TRAVEL_6_TO_9, 0 },
    { BARBA_RAY_MODE_TENTACLE_NEEDLE_BARRAGE, 0 },
    { BARBA_RAY_MODE_TRAVEL_9_TO_7, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_Z, 2 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_Z, 2 },
    { BARBA_RAY_MODE_EMERGE, 0 },
    { BARBA_RAY_MODE_PHOTON_PAD_SPAWN_AT_2, 0 },
    { BARBA_RAY_MODE_BITE_AT_2, 0 },
    { BARBA_RAY_MODE_WAIT, 2 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_2, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_X, 4 },
    { BARBA_RAY_MODE_BITE_AT_2, 0 },
    { BARBA_RAY_MODE_WAIT, 2 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_2, 0 },
    { BARBA_RAY_MODE_SIDE_JUMP_2_TO_0, 0 },
    { BARBA_RAY_MODE_PHOTON_PAD_SPAWN_AT_0, 0 },
    { BARBA_RAY_MODE_BITE_AT_0, 0 },
    { BARBA_RAY_MODE_WAIT, 2 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_0, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_X, 4 },
    { BARBA_RAY_MODE_BITE_AT_0, 0 },
    { BARBA_RAY_MODE_WAIT, 2 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_0, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_X, 2 },
    { BARBA_RAY_MODE_TRAVEL_0_TO_3, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_Z, 5 },
    { BARBA_RAY_MODE_CEILING_ATTACK, 0 },
    { BARBA_RAY_MODE_LASER_ATTACK, 0 },
    { BARBA_RAY_MODE_LASER_ATTACK, 0 },
    { BARBA_RAY_MODE_SURFACE, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_Z, 4 },
    { BARBA_RAY_MODE_FORWARD_JUMP, 0 },
    { BARBA_RAY_SEQUENCE_STEP_RESTART, 0 },
};

extern const Boss7ActionStep boss7_derolle_c_actions_ultimate[97] = {
    { BARBA_RAY_MODE_INTRO_CAMERA, 0 },
    { BARBA_RAY_MODE_TRAVEL_0_TO_1, 0 },
    { BARBA_RAY_MODE_TRAVEL_1_TO_2, 0 },
    { BARBA_RAY_MODE_PHOTON_PAD_SPAWN_AT_2, 0 },
    { BARBA_RAY_MODE_SUBMERGE, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_X, 3 },
    { BARBA_RAY_MODE_TRAVEL_7_TO_9, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_X, 5 },
    { BARBA_RAY_MODE_TENTACLE_NEEDLE_BARRAGE, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_X, 5 },
    { BARBA_RAY_MODE_TRAVEL_9_TO_5, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_X, 3 },
    { BARBA_RAY_MODE_EMERGE, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_X, 4 },
    { BARBA_RAY_MODE_BITE_AT_0, 0 },
    { BARBA_RAY_MODE_WAIT, 2 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_0, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_X, 5 },
    { BARBA_RAY_MODE_BITE_AT_0, 0 },
    { BARBA_RAY_MODE_WAIT, 2 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_0, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_X, 3 },
    { BARBA_RAY_MODE_BITE_AT_0, 0 },
    { BARBA_RAY_MODE_WAIT, 0 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_0, 0 },
    { BARBA_RAY_MODE_SUBMERGE, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_X, 2 },
    { BARBA_RAY_MODE_TRAVEL_5_TO_9, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_X, 8 },
    { BARBA_RAY_MODE_TENTACLE_NEEDLE_BARRAGE, 0 },
    { BARBA_RAY_MODE_TRAVEL_9_TO_7, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_X, 8 },
    { BARBA_RAY_MODE_EMERGE, 0 },
    { BARBA_RAY_MODE_PHOTON_PAD_SPAWN_AT_2, 0 },
    { BARBA_RAY_MODE_BITE_AT_2, 0 },
    { BARBA_RAY_MODE_WAIT, 2 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_2, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_X, 4 },
    { BARBA_RAY_MODE_BITE_AT_2, 0 },
    { BARBA_RAY_MODE_WAIT, 2 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_2, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_X, 5 },
    { BARBA_RAY_MODE_BITE_AT_2, 0 },
    { BARBA_RAY_MODE_WAIT, 0 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_2, 0 },
    { BARBA_RAY_MODE_SUBMERGE, 0 },
    { BARBA_RAY_MODE_TRAVEL_7_TO_8, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_Z, 4 },
    { BARBA_RAY_MODE_EMERGE, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_Z, 9 },
    { BARBA_RAY_MODE_CEILING_ATTACK, 0 },
    { BARBA_RAY_MODE_LASER_ATTACK, 0 },
    { BARBA_RAY_MODE_LASER_ATTACK, 0 },
    { BARBA_RAY_MODE_LASER_ATTACK, 0 },
    { BARBA_RAY_MODE_SURFACE, 0 },
    { BARBA_RAY_MODE_FORWARD_JUMP, 0 },
    { BARBA_RAY_MODE_SUBMERGE, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_Z, 1 },
    { BARBA_RAY_MODE_TRAVEL_6_TO_9, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_Z, 8 },
    { BARBA_RAY_MODE_TENTACLE_NEEDLE_BARRAGE, 0 },
    { BARBA_RAY_MODE_TRAVEL_9_TO_7, 0 },
    { BARBA_RAY_MODE_EMERGE, 0 },
    { BARBA_RAY_MODE_PHOTON_PAD_SPAWN_AT_2, 0 },
    { BARBA_RAY_MODE_BITE_AT_2, 0 },
    { BARBA_RAY_MODE_WAIT, 2 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_2, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_X, 4 },
    { BARBA_RAY_MODE_BITE_AT_2, 0 },
    { BARBA_RAY_MODE_WAIT, 2 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_2, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_X, 4 },
    { BARBA_RAY_MODE_SIDE_JUMP_2_TO_0, 0 },
    { BARBA_RAY_MODE_PHOTON_PAD_SPAWN_AT_0, 0 },
    { BARBA_RAY_MODE_BITE_AT_0, 0 },
    { BARBA_RAY_MODE_WAIT, 2 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_0, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_X, 4 },
    { BARBA_RAY_MODE_BITE_AT_0, 0 },
    { BARBA_RAY_MODE_WAIT, 2 },
    { BARBA_RAY_MODE_ROLL_DIVE_AT_0, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_X, 2 },
    { BARBA_RAY_MODE_TRAVEL_0_TO_3, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_Z, 4 },
    { BARBA_RAY_MODE_CRAWFISH_DRAIN, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_Z, 8 },
    { BARBA_RAY_MODE_CRAWFISH_DRAIN, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_Z, 9 },
    { BARBA_RAY_MODE_CRAWFISH_DRAIN, 0 },
    { BARBA_RAY_MODE_CEILING_ATTACK, 0 },
    { BARBA_RAY_MODE_LASER_ATTACK, 0 },
    { BARBA_RAY_MODE_LASER_ATTACK, 0 },
    { BARBA_RAY_MODE_LASER_ATTACK, 0 },
    { BARBA_RAY_MODE_SURFACE, 0 },
    { BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_Z, 4 },
    { BARBA_RAY_MODE_FORWARD_JUMP, 0 },
    { BARBA_RAY_SEQUENCE_STEP_RESTART, 0 },
};

extern const s32 boss7_derolle_c_crawfish_patterns[10][9] = {
    1, 0, 1, 0, 1, 0, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1,
    0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 2, 0, 1, 1, 1, 1, 1, 0, 2, 0, 2,
    0, 1, 1, 2, 1, 0, 1, 1, 1, 0, 1, 2, 1, 2, 1, 1, 2, 1, 1, 2, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2,
};

extern const s32 boss7_derolle_c_joint_node_ids[10] = { 98, 99, 100, 101, 102, 103, 25, 25, 25, 25 };

extern const s32 boss7_derolle_c_shell_node_ids[10] = { 25, 28, 28, 28, 28, 25, 28, 28, 28, 28 };

extern const Vec boss7_derolle_c_crawfish_positions_pos_x[9] = {
    { 72.0f, 12.0f, 60.0f },  { 65.0f, 12.0f, 45.0f },  { 72.0f, 12.0f, 30.0f },
    { 65.0f, 12.0f, 15.0f },  { 72.0f, 12.0f, 0.0f },   { 65.0f, 12.0f, -15.0f },
    { 72.0f, 12.0f, -30.0f }, { 65.0f, 12.0f, -45.0f }, { 72.0f, 12.0f, -60.0f },
};

extern const Vec boss7_derolle_c_crawfish_positions_neg_x[9] = {
    { -72.0f, 12.0f, 60.0f },  { -65.0f, 12.0f, 45.0f },  { -72.0f, 12.0f, 30.0f },
    { -65.0f, 12.0f, 15.0f },  { -72.0f, 12.0f, 0.0f },   { -65.0f, 12.0f, -15.0f },
    { -72.0f, 12.0f, -30.0f }, { -65.0f, 12.0f, -45.0f }, { -72.0f, 12.0f, -60.0f },
};

extern const Vec boss7_derolle_c_crawfish_positions_pos_z[9] = {
    { 50.0f, 12.0f, 75.0f },  { 37.5f, 12.0f, 65.0f },  { 25.0f, 12.0f, 75.0f },
    { 12.5f, 12.0f, 65.0f },  { 0.0f, 12.0f, 75.0f },   { -12.5f, 12.0f, 65.0f },
    { -25.0f, 12.0f, 75.0f }, { -37.5f, 12.0f, 65.0f }, { -50.0f, 12.0f, 75.0f },
};

extern const Vec boss7_derolle_c_crawfish_positions_neg_z[9] = {
    { 50.0f, 12.0f, -95.0f },  { 37.5f, 12.0f, -85.0f },  { 25.0f, 12.0f, -95.0f },
    { 12.5f, 12.0f, -85.0f },  { 0.0f, 12.0f, -95.0f },   { -12.5f, 12.0f, -85.0f },
    { -25.0f, 12.0f, -95.0f }, { -37.5f, 12.0f, -85.0f }, { -50.0f, 12.0f, -95.0f },
};

extern const s32 boss7_derolle_c_crawfish_angles_pos_x[9] = {
    ANGLE_DEGREES(270), ANGLE_DEGREES(270), ANGLE_DEGREES(270), ANGLE_DEGREES(270), ANGLE_DEGREES(270),
    ANGLE_DEGREES(270), ANGLE_DEGREES(270), ANGLE_DEGREES(270), ANGLE_DEGREES(270)
};

extern const s32 boss7_derolle_c_crawfish_angles_neg_x[9] = { ANGLE_DEGREES(90), ANGLE_DEGREES(90), ANGLE_DEGREES(90),
                                                              ANGLE_DEGREES(90), ANGLE_DEGREES(90), ANGLE_DEGREES(90),
                                                              ANGLE_DEGREES(90), ANGLE_DEGREES(90), ANGLE_DEGREES(90) };

extern const s32 boss7_derolle_c_crawfish_angles_pos_z[9] = {
    ANGLE_DEGREES(180), ANGLE_DEGREES(180), ANGLE_DEGREES(180), ANGLE_DEGREES(180), ANGLE_DEGREES(180),
    ANGLE_DEGREES(180), ANGLE_DEGREES(180), ANGLE_DEGREES(180), ANGLE_DEGREES(180)
};

extern const s32 boss7_derolle_c_crawfish_angles_neg_z[9] = { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 };

extern const CollisionBody boss7_derolle_c_collision_body = { { 0.0f, 0.0f, 0.0f },
                                                              25.0f,
                                                              0.0f,
                                                              COLLISION_SHAPE_SPHERE,
                                                              COLLISION_BODY_ENABLED | COLLISION_BODY_LOW |
                                                                  COLLISION_BODY_ENEMY,
                                                              { 0.0f, 0.0f, 0.0f },
                                                              0.0f };

extern const char boss7_de_rol_le_c_model_name_boss2_b_derorure_body_nj[] = "boss2_b_derorure_body.nj";

extern const char boss7_de_rol_le_c_model_name_boss2_b_derorure_tentacle_nj[] = "boss2_b_derorure_tentacle.nj";

extern const char boss7_de_rol_le_c_model_name_boss2_b_helm_break_nj[] = "boss2_b_helm_break.nj";

extern const char boss7_de_rol_le_c_model_name_boss2_b_shell_break_nj[] = "boss2_b_shell_break.nj";

extern const char boss7_de_rol_le_c_model_name_ikada_h_hahen_gj[] = "ikada_h_hahen.gj";

extern const char boss7_de_rol_le_c_model_name_hige_at01_tentacle_nj[] = "hige_at01_tentacle.nj";

extern const char boss7_de_rol_le_c_motion_name_beam02_boss2_b_body_njm[] = "beam02_boss2_b_body.njm";

extern const char boss7_de_rol_le_c_motion_name_beamwait_boss2_b_body_njm[] = "beamwait_boss2_b_body.njm";

extern const char boss7_de_rol_le_c_motion_name_beam_a_boss2_b_body_njm[] = "beam_a_boss2_b_body.njm";

extern const char boss7_de_rol_le_c_motion_name_beam_b_boss2_b_body_njm[] = "beam_b_boss2_b_body.njm";

extern const char boss7_de_rol_le_c_motion_name_beam_c_boss2_b_body_njm[] = "beam_c_boss2_b_body.njm";

extern const char boss7_de_rol_le_c_motion_name_bite_lloop_boss2_b_body_njm[] = "bite_lloop_boss2_b_body.njm";

extern const char boss7_de_rol_le_c_motion_name_bite_rloop_boss2_b_body_njm[] = "bite_rloop_boss2_b_body.njm";

extern const char boss7_de_rol_le_c_motion_name_ed_boss2_b_derorure_body_njm[] = "ed_boss2_b_derorure_body.njm";

extern const char boss7_de_rol_le_c_motion_name_op_boss2_b_derorure_body_njm[] = "op_boss2_b_derorure_body.njm";

extern const char boss7_de_rol_le_c_motion_name_fd02_boss2_b_body_njm[] = "fd02_boss2_b_body.njm";

extern const char boss7_de_rol_le_c_motion_name_fjump_boss2_b_body_njm[] = "fjump_boss2_b_body.njm";

extern const char boss7_de_rol_le_c_motion_name_forward_boss2_b_body_njm[] = "forward_boss2_b_body.njm";

extern const char boss7_de_rol_le_c_motion_name_lrjump_boss2_b_body_njm[] = "lrjump_boss2_b_body.njm";

extern const char boss7_de_rol_le_c_motion_name_l_bite_boss2_b_body_njm[] = "l_bite_boss2_b_body.njm";

extern const char boss7_de_rol_le_c_motion_name_rljump_boss2_b_body_njm[] = "rljump_boss2_b_body.njm";

extern const char boss7_de_rol_le_c_motion_name_r_bite_boss2_b_body_njm[] = "r_bite_boss2_b_body.njm";

extern const char boss7_de_rol_le_c_motion_name_scatter_boss2_b_body_njm[] = "scatter_boss2_b_body.njm";

extern const char boss7_de_rol_le_c_motion_name_tloop_boss2_b_tentacle_njm[] = "tloop_boss2_b_tentacle.njm";

extern const char boss7_de_rol_le_c_motion_name_hige_down_hige_down_tentacle_njm[] = "hige_down_hige_down_tentacle.njm";

extern const char boss7_de_rol_le_c_motion_name_hige_up_hige_up_tentacle_njm[] = "hige_up_hige_up_tentacle.njm";

extern const char boss7_de_rol_le_c_motion_name_hige_wait_hige_wait_tentacle_njm[] = "hige_wait_hige_wait_tentacle.njm";

extern const char bm_boss7_de_rol_le_c_bml_filename[] = "bm_boss7_de_rol_le_c.bml";

const char TBoss7DeRolLeC::class_name_string[] = "TBoss7DeRolLeC";

const char *TBoss7DeRolLeC::class_name = TBoss7DeRolLeC::class_name_string;

extern const Vec boss7_derolle_c_joint_start_position = { 10000.0f, 10000.0f, 10000.0f };

// Where handle_intro_camera_state spawns effect 527 at frames 85 (far) and 98 (near).
extern const Vec boss7_derolle_c_intro_effect_far_point = { 0.0f, 0.0f, -600.0f };

extern const Vec boss7_derolle_c_intro_effect_near_point = { 0.0f, 0.0f, -275.0f };

extern const Vec boss7_derolle_c_death_effect_point = { 0.0f, 0.0f, -520.0f };

extern const Angle3 boss7_derolle_c_zero_angles = { 0, 0, 0 };

Vec boss7_derolle_c_model_scale = { 2.5f, 2.5f, 2.5f };

Vec boss7_derolle_c_part_transform_template[4] = {
    { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, 4.0f }, { 0.0f, 0.0f, 13.0f }
};

// Action sequences per difficulty, then the crawfish spawn positions and
// y angles per spawn pattern variant.
const Boss7ActionStep *boss7_derolle_c_difficulty_actions[DIFFICULTY_COUNT] = { boss7_derolle_c_actions_normal,
                                                                                boss7_derolle_c_actions_hard,
                                                                                boss7_derolle_c_actions_very_hard,
                                                                                boss7_derolle_c_actions_ultimate };

const Vec *boss7_derolle_c_crawfish_position_sets[4] = { boss7_derolle_c_crawfish_positions_pos_x,
                                                         boss7_derolle_c_crawfish_positions_neg_x,
                                                         boss7_derolle_c_crawfish_positions_pos_z,
                                                         boss7_derolle_c_crawfish_positions_neg_z };

const s32 *boss7_derolle_c_crawfish_angle_sets[4] = { boss7_derolle_c_crawfish_angles_pos_x,
                                                      boss7_derolle_c_crawfish_angles_neg_x,
                                                      boss7_derolle_c_crawfish_angles_pos_z,
                                                      boss7_derolle_c_crawfish_angles_neg_z };

Boss7LoadCallback boss7_derolle_c_load_callbacks[6] = {
    { TBoss7Tentacle::load_static_resource, TBoss7Tentacle::destroy_instance },
    { TBoss7JointBreakUp::load_static_resource, TBoss7JointBreakUp::destroy_instance },
    { TBoss7BodyBreakUp::load_static_resource, TBoss7BodyBreakUp::destroy_instance },
    { TBoss7Crawfish::load_static_resource, TBoss7Crawfish::destroy_instance },
    { TBoss7TentacleNeedle::load_static_resource, TBoss7TentacleNeedle::destroy_instance },
    { load_static_resource, TBoss7LaserImpact::destroy_instance },
};

EnemyMoveParams boss7_derolle_c_movement = { 225.0f, 0.0f, 0x600, { 0, 0, 0, 0 } };

const char *bm_boss7_de_rol_le_c_model_names[7] = {
    boss7_de_rol_le_c_model_name_boss2_b_derorure_body_nj,
    boss7_de_rol_le_c_model_name_boss2_b_derorure_tentacle_nj,
    boss7_de_rol_le_c_model_name_boss2_b_helm_break_nj,
    boss7_de_rol_le_c_model_name_boss2_b_shell_break_nj,
    boss7_de_rol_le_c_model_name_ikada_h_hahen_gj,
    boss7_de_rol_le_c_model_name_hige_at01_tentacle_nj,
    NULL,
};

const char *bm_boss7_de_rol_le_c_motion_names[22] = {
    boss7_de_rol_le_c_motion_name_beam02_boss2_b_body_njm,
    boss7_de_rol_le_c_motion_name_beamwait_boss2_b_body_njm,
    boss7_de_rol_le_c_motion_name_beam_a_boss2_b_body_njm,
    boss7_de_rol_le_c_motion_name_beam_b_boss2_b_body_njm,
    boss7_de_rol_le_c_motion_name_beam_c_boss2_b_body_njm,
    boss7_de_rol_le_c_motion_name_bite_lloop_boss2_b_body_njm,
    boss7_de_rol_le_c_motion_name_bite_rloop_boss2_b_body_njm,
    boss7_de_rol_le_c_motion_name_ed_boss2_b_derorure_body_njm,
    boss7_de_rol_le_c_motion_name_op_boss2_b_derorure_body_njm,
    boss7_de_rol_le_c_motion_name_fd02_boss2_b_body_njm,
    boss7_de_rol_le_c_motion_name_fjump_boss2_b_body_njm,
    boss7_de_rol_le_c_motion_name_forward_boss2_b_body_njm,
    boss7_de_rol_le_c_motion_name_lrjump_boss2_b_body_njm,
    boss7_de_rol_le_c_motion_name_l_bite_boss2_b_body_njm,
    boss7_de_rol_le_c_motion_name_rljump_boss2_b_body_njm,
    boss7_de_rol_le_c_motion_name_r_bite_boss2_b_body_njm,
    boss7_de_rol_le_c_motion_name_scatter_boss2_b_body_njm,
    boss7_de_rol_le_c_motion_name_tloop_boss2_b_tentacle_njm,
    boss7_de_rol_le_c_motion_name_hige_down_hige_down_tentacle_njm,
    boss7_de_rol_le_c_motion_name_hige_up_hige_up_tentacle_njm,
    boss7_de_rol_le_c_motion_name_hige_wait_hige_wait_tentacle_njm,
    NULL,
};

BmlResourceDescriptor bm_boss7_de_rol_le_c_resource_descriptor = {
    bm_boss7_de_rol_le_c_bml_filename, bm_boss7_de_rol_le_c_model_names, bm_boss7_de_rol_le_c_motion_names, 6, 21,
};

TObjMotionAction de_rol_le_c_action_table[BARBA_RAY_MOTION_COUNT] = {
    { MOTION_MODE_ONCE, 0, 8, 0.7f, ACTION_NO_BLEND_IN | ACTION_NO_BLEND_OUT },
    { MOTION_MODE_LOOP, 0, 11, 0.6f, 0 },
    { MOTION_MODE_LOOP, 0, 9, 1.0f, 0 },
    { MOTION_MODE_ONCE, 0, 0, 0.4f, 0 },
    { MOTION_MODE_CHAIN, BARBA_RAY_MOTION_FORWARD, 10, 0.3f, 0 },
    { MOTION_MODE_CHAIN, BARBA_RAY_MOTION_FORWARD, 14, 0.5f, 0 },
    { MOTION_MODE_CHAIN, BARBA_RAY_MOTION_FORWARD, 12, 0.5f, 0 },
    { MOTION_MODE_CHAIN, BARBA_RAY_MOTION_BITE_RLOOP, 15, 0.28f, 0 },
    { MOTION_MODE_CHAIN, BARBA_RAY_MOTION_BITE_LLOOP, 13, 0.28f, 0 },
    { MOTION_MODE_LOOP, 0, 6, 2.0f, 0 },
    { MOTION_MODE_LOOP, 0, 5, 2.0f, 0 },
    { MOTION_MODE_ONCE, 0, 16, 0.6f, 0 },
    { MOTION_MODE_CHAIN, BARBA_RAY_MOTION_BEAMWAIT, 2, 0.4f, 0 },
    { MOTION_MODE_ONCE, 0, 3, 0.3f, 0 },
    { MOTION_MODE_CHAIN, BARBA_RAY_MOTION_FORWARD, 4, 0.4f, 0 },
    { MOTION_MODE_LOOP, 0, 1, 0.5f, 0 },
    { MOTION_MODE_ONCE, 0, 7, 0.7f, 0 },
};

s32 particle_pos_index_table[3] = { 0, 5, 9 };

f32 boss7_derolle_c_particle_limits[3] = { 32.0f, 30.0f, 30.0f };

extern "C" {

#pragma push

static inline void add_crawfish_slot_base(CrawfishSlotOffset &offset) {
    offset.value += 11;
    offset.value = (s16)offset.value;
}
}

#pragma pop

NJS_OBJECT boss7_derolle_light_pool[11];

BmlResource *boss7_derolle_c_bml_resource; // loaded by load_resources
// State of the draw callback record_node_transforms, reset by reset_node_transforms before
// each draw: the node it is at, the points and matrices it records, and a copy of state_flags.
s32 boss7_derolle_c_node_index;
s32 boss7_derolle_c_body_point_index;
s32 boss7_derolle_c_draw_state_flags;
Vec *boss7_derolle_c_body_point_cursor;
Vec *boss7_derolle_c_part_points;
GC_Mtx *boss7_derolle_c_tentacle_matrix_cursor;
GC_Mtx *boss7_derolle_c_node_matrix_cursor;
TBoss7DeRolLeC *boss7_joint_state; // the destructor clears it when it holds this object
// Model node 77; render swaps its children for the hidden boss7_derolle_light_pool
// nodes while BARBA_RAY_FLAG_BODY_BREAKUP_SPAWNED is set.
NJS_OBJECT *boss7_derolle_c_hideable_node;
NJS_OBJECT *boss7_derolle_c_hideable_node_child;
Vec *boss7_derolle_c_emitter_points;

void TBoss7DeRolLeC::clear_harmful_statuses() {}

void TBoss7DeRolLeC::apply_shock_status() {}

void TBoss7DeRolLeC::apply_movement_ailment(CollisionBody *) {}

void TBoss7DeRolLeC::apply_confusion_status() {}

void TBoss7DeRolLeC::apply_slow_status() {}

void TBoss7DeRolLeC::apply_paralysis() {}

void TBoss7DeRolLeC::apply_poison_status() {}

TBoss7DeRolLeC *TBoss7DeRolLeC::get_instance() {
    return boss7_joint_state;
}

void TBoss7DeRolLeC::load_resources() {
    s32 i;
    boss7_derolle_c_bml_resource = new BmlResource(1, &bm_boss7_de_rol_le_c_resource_descriptor, 0, 0, NULL);
    boss7_derolle_c_node_index = 0;
    boss7_derolle_c_body_point_index = 0;
    boss7_derolle_c_draw_state_flags = 0;
    boss7_derolle_c_body_point_cursor = NULL;
    boss7_derolle_c_part_points = NULL;
    boss7_derolle_c_tentacle_matrix_cursor = NULL;
    boss7_derolle_c_node_matrix_cursor = NULL;
    boss7_joint_state = NULL;
    run_load_callback_table(boss7_derolle_c_load_callbacks, sizeof(boss7_derolle_c_load_callbacks));
    boss7_derolle_c_hideable_node = find_model_node(boss7_derolle_c_bml_resource->models[0].model, 77);
    boss7_derolle_c_hideable_node_child = boss7_derolle_c_hideable_node->child;
    for (i = 0; i < ARRAY_COUNT(boss7_derolle_light_pool); i++) {
        NJS_OBJECT *node = &boss7_derolle_light_pool[i];
        node->evalflags = NJD_EVAL_UNIT_POS | NJD_EVAL_UNIT_ANG | NJD_EVAL_UNIT_SCL | NJD_EVAL_HIDE;
        node->model = NULL;
        node->pos[0] = 0.0f;
        node->pos[1] = 0.0f;
        node->pos[2] = 0.0f;
        node->ang[0] = 0;
        node->ang[1] = 0;
        node->ang[2] = 0;
        node->scl[0] = 0.0f;
        node->scl[1] = 0.0f;
        node->scl[2] = 0.0f;
        node->child = NULL;
        node->sibling = NULL;
    }
    for (i = 0; i < ARRAY_COUNT(boss7_derolle_light_pool) - 1; i++) {
        boss7_derolle_light_pool[i].child = &boss7_derolle_light_pool[i + 1];
    }
    {
        NJS_OBJECT *last = &boss7_derolle_light_pool[ARRAY_COUNT(boss7_derolle_light_pool) - 1];
        last->evalflags = NJD_EVAL_UNIT_POS | NJD_EVAL_UNIT_ANG | NJD_EVAL_UNIT_SCL | NJD_EVAL_HIDE | NJD_EVAL_BREAK;
        last->child = NULL;
    }
    TWindowCtrl::suppress_all_slots();
}

void *TBoss7DeRolLeC::create(EnemyPlacement *set_data) {
    return new TBoss7DeRolLeC(tl_04, set_data);
}

void TBoss7DeRolLeC::run_exit_callbacks() {
    call_funcs_reverse(boss7_derolle_c_load_callbacks, (unsigned int)sizeof(boss7_derolle_c_load_callbacks));
    if (boss7_derolle_c_bml_resource != NULL) {
        delete boss7_derolle_c_bml_resource;
        boss7_derolle_c_bml_resource = NULL;
    }
}

TBoss7DeRolLeC::TBoss7DeRolLeC(TObject *parent, EnemyPlacement *set_data) : TObjEneDD_ST(parent), part_group(NULL) {
    EnemyStateRecord state;

    m_name = TBoss7DeRolLeC::class_name;
    if (boss7_joint_state == NULL) {
        boss7_joint_state = this;
    }
    reset_hp(register_boss(15), dispatch_shared_handler_b(15), register_object(15));
    boss_params = (TBoss7DeRolLeCParams *)dispatch_shared_handler_a(15);
    invoke_initialization_hook(set_data);
    state_flags = 0;
    if (exchange_object_state(&state, 1) &&
        ((u32)state.flags & ENEMY_STATE_BOSS_DEFEATED) == ENEMY_STATE_BOSS_DEFEATED) {
        state_flags |= BARBA_RAY_FLAG_ALREADY_BEATEN;
    }
    init_position_vectors();
    model = get_bml_model(boss7_derolle_c_bml_resource, 0);
    texlist = get_bml_texlist(boss7_derolle_c_bml_resource, 0);
    save_joint_polygons();
    copy_collision_body(&collision_body, &boss7_derolle_c_collision_body);
    set_collision_body(&collision_body);
    transform_part_positions();
    motion_flags = 0;
    set_action_table(de_rol_le_c_action_table);
    set_motion_list(boss7_derolle_c_bml_resource->motions);
    requested_action = BARBA_RAY_MOTION_OP;
    set_animation(requested_action);
    set_requested_action(requested_action);
    add_altered_beast_attribute();
    movementParameters = &boss7_derolle_c_movement;
    initialize_enemy_state(RT_INDEX_BARBA_RAY);
    wall_reach = 20.0f;
    enemy_init_acquire_period(30);
    enemy_init_validate_period(30);
    laser_ptcl = 0;
    crawfish_parent = new TObject(this);
    stat_phase = 0;
    pad_6B0 = 0;
    action_index = 0;
    for (s32 i = 0; i < ARRAY_COUNT(node_positions); i++) {
        node_positions[i].x = 0.0f;
        node_positions[i].y = 0.0f;
        node_positions[i].z = 0.0f;
    }
    for (s32 i = 0; i < ARRAY_COUNT(part_points); i++) {
        part_points[i].x = 0.0f;
        part_points[i].y = 0.0f;
        part_points[i].z = 0.0f;
    }
    tentacle_matrices = new GC_Mtx[4];
    for (s32 i = 0; i < ARRAY_COUNT(tentacles); i++) {
        set_matrix_identity((u8 *)tentacle_matrices[i]);
        tentacles[i] = new TBoss7Tentacle(&part_group, tentacle_matrices[i], i);
    }
    Vec v = boss7_derolle_c_joint_start_position;
    u16 id = entity_id + 1;
    s32 set = set_index + 1;
    for (s32 i = 0; i < ARRAY_COUNT(joint_positions); i++) {
        VecCopy(&joint_positions[i], &v);
        joints[i] = new TBoss7Joint(this, id++, set++, &joint_positions[i], i);
    }
    position_slot = 0;
    next_position_slot = 0;
    travel_step_zx = BARBA_RAY_TRAVEL_ZX_STEP_Z;
    motion_y_done = 0;
    travel_step_xz = BARBA_RAY_TRAVEL_XZ_STEP_X;
    motion_x.init_float_block();
    motion_y.init_float_block();
    motion_z.init_float_block();
    body_offset.x = 0.0f;
    body_offset.y = 0.0f;
    body_offset.z = 0.0f;
    body_max_hp = body_hp = boss_params->body_hp;
    shell_hp = boss_params->shell_hp;
    hpmax = hp = 20000;
    photon_pad_level = 0;
    laser_light = new TBoss7LaserLight(&part_group, &laser_light_pos);
    laser_light_pos.x = 0.0f;
    laser_light_pos.y = 0.0f;
    laser_light_pos.z = 0.0f;
    attack_history = new AreaAttackHistory(4);
    fill_value_array(attack_history);
    hit_trail = NULL;
    hit_trail_long = NULL;
    for (s32 i = 0; i < ARRAY_COUNT(sound_origins); i++) {
        VecCopy(&sound_origins[i], &position);
    }
    loop_sound_frames = 0;
    node_matrices = new GC_Mtx[12];
    for (s32 i = 0; i < 12; i++) {
        set_matrix_identity((u8 *)node_matrices[i]);
    }
    for (s32 i = 0; i < ARRAY_COUNT(splash_ctrls); i++) {
        splash_ctrls[i] = NULL;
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
    if (!(state_flags & BARBA_RAY_FLAG_ALREADY_BEATEN)) {
        mode = BARBA_RAY_MODE_INTRO_CAMERA;
        dispatch_action(mode, ENEMY_STATE_ENTER);
    }
    node_recorder = new TNodeMatrixRecorder(this, model);
    if (node_recorder != NULL) {
        node_recorder->set_node_callback(record_node_transforms);
    }
    aimed_emitter = NULL;
    emitter_points[0].x = 0.0f;
    emitter_points[0].y = 0.0f;
    emitter_points[0].z = 0.0f;
    emitter_points[1].x = 0.0f;
    emitter_points[1].y = 0.0f;
    emitter_points[1].z = 0.0f;
    needle_targets[0] = NO_ENTITY_ID;
    needle_targets[1] = NO_ENTITY_ID;
    needle_targets[2] = NO_ENTITY_ID;
    needle_targets[3] = NO_ENTITY_ID;
}

TBoss7DeRolLeC::~TBoss7DeRolLeC() {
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
        ((TObject *)laser_light)->queue_destruction();
        laser_light = NULL;
    }
    for (i = ARRAY_COUNT(tentacles) - 1; i >= 0; i--) {
        ((TObject *)tentacles[i])->queue_destruction();
        tentacles[i] = NULL;
    }
    delete[] tentacle_matrices;
    clear_collision_bodies();
    if (boss7_joint_state == this) {
        boss7_joint_state = NULL;
    }
    destroy_child();
}

void TBoss7DeRolLeC::run_task() {
    s32 teammate_state;
    s32 flags;
    boss7_run_task_stub();
    flags = this->state_flags;
    if (flags & BARBA_RAY_FLAG_ALREADY_BEATEN) {
        this->send_entity_set_flags();
        queue_destruction();
        return;
    }
    if (flags & BARBA_RAY_FLAG_BODY_BREAKUP_REQUESTED) {
        this->state_flags = flags & ~BARBA_RAY_FLAG_BODY_BREAKUP_REQUESTED;
        this->state_flags |= BARBA_RAY_FLAG_BODY_BREAKUP_SPAWNED;
        new TBoss7BodyBreakUp(this, node_matrices);
    }
    if (is_online() && (this->debug_pad_active == 0)) {
        if (this->is_local_floor_leader()) {
            this->run_mode = BOSS_RUN_MODE_OWNER;
        } else {
            this->run_mode = BOSS_RUN_MODE_FOLLOWER;
        }
    }
    if ((this->debug_pad_active != 0) && (debug_pad->pressed_buttons & BUTTON_R)) {
        switch (this->run_mode) {
        case BOSS_RUN_MODE_FOLLOWER:
            this->run_mode = BOSS_RUN_MODE_OWNER;
            this->advance_action_sequence();
            break;
        case BOSS_RUN_MODE_OWNER:
            this->run_mode = BOSS_RUN_MODE_DEBUG;
            break;
        case BOSS_RUN_MODE_DEBUG:
            this->run_mode = BOSS_RUN_MODE_FOLLOWER;
            break;
        }
    }
    teammate_state = TObjEneDD::query_teammate_state();
    this->update_attack_stat_status();
    this->update_defense_stat_status();
    if (teammate_state == 0) {
        if ((this->mode == BARBA_RAY_MODE_DEATH) || (this->mode == BARBA_RAY_MODE_DESPAWN) ||
            (this->mode == BARBA_RAY_MODE_DEEP_SINK)) {
            this->actorFlags |= ACTOR_FLAG_DEAD;
        } else {
            this->actorFlags &= ~ACTOR_FLAG_DEAD;
        }
        if (this->run_mode != BOSS_RUN_MODE_FOLLOWER) {
            if (this->run_mode == BOSS_RUN_MODE_DEBUG) {
                if (is_ready()) {
                    this->start_death_sequence();
                } else {
                    dispatch_action(this->mode, ENEMY_STATE_DEBUG_DECIDE);
                }
            } else {
                this->update_or_dispatch();
            }
            if (this->was_hit()) {
                this->run_hit_reaction();
            }
            dispatch_action(this->mode, ENEMY_STATE_OWNER_UPDATE);
            dispatch_action(this->mode, ENEMY_STATE_UPDATE);
        } else {
            if (this->was_hit()) {
                this->run_hit_reaction();
            }
            dispatch_action(this->mode, ENEMY_STATE_UPDATE);
        }
        this->update_projectile_spawns();
    }
    this->save_mode();
    this->update_body_colliders();
    sync_position_vectors();
    this->flee_if_disturbed();
    update_particle_ctrls();
    if (teammate_state == 0) {
        this->part_group.run_tasks();
    }
    if (this->node_recorder != 0) {
        set_motion_packed_rotation();
        push_matrix();
        set_matrix_identity(0);
        post_translate_matrix(&position.x);
        post_translate_matrix(&body_offset.x);
        rotate_matrix_by_node_angles(&rotation.x, 1);
        scale_current_matrix(&boss7_derolle_c_model_scale.x);
        this->reset_node_transforms();
        node_recorder->record_pose((NJS_MOTION *)current_motion, get_frame());
        pop_matrix();
        clear_motion_packed_rotation();
        calc_joint_positions();
    }
}

void boss7_run_task_stub(void) {}

void TBoss7DeRolLeC::update_or_dispatch() {
    if (is_ready()) {
        start_death_sequence();
        return;
    }
    dispatch_action(this->mode, ENEMY_STATE_AI_DECIDE);
}

#pragma push
#pragma inline_depth(1)
#pragma auto_inline off

void TBoss7DeRolLeC::refresh_target() {}

void TBoss7DeRolLeC::run_death_reaction() {}

void TBoss7DeRolLeC::run_hit_reaction() {
    s32 damage;
    damage = hpmax - hp;
    if (state_flags & BARBA_RAY_FLAG_SHELL_BROKEN) {
        body_hp = body_hp - damage;
        spawn_offset_particle(&bodies->center, 2.0f, 8.0f);
        play_sound_at(0x3B213, &sound_origins[0]);
    } else {
        shell_hp = shell_hp - damage;
        if (shell_hp < 0) {
            shell_hp = 0;
            set_hooked_effect_target();
        }
    }
    hp = (s16)hpmax;
    mark_hit_received();
    clear_attack_receipts();
}

void TBoss7DeRolLeC::run_miss_reaction() {}

void TBoss7DeRolLeC::sync_position_vectors() {
    VecCopy(&body_center, &position);
    VecCopy(&center, &body_center);
}

void TBoss7DeRolLeC::update_body_colliders() {
    Vec v;
    f32 f;
    s32 set;
    s32 clr;
    s32 i;
    VecCopy(&v, &node_positions[6]);
    update_local_colliders_from_world(&v);
    f = position.y;
    if (f < -35.0f) {
        set = 0;
        clr = 7;
    } else if (f >= 30.0f) {
        set = 5;
        clr = 2;
    } else {
        set = 3;
        clr = 4;
    }
    f = position.z;
    if (f < -180.0f && 180.0f < f) {
        set = 0;
        clr = 7;
    }
    for (i = 0; i != body_count; i++) {
        bodies[i].flags |= set;
        (this->bodies)[i].flags &= ~clr;
    }
}

void TBoss7DeRolLeC::flee_if_disturbed() {
    if (bodies->flags & COLLISION_BODY_ENABLED) {
        submit_default_cursor_candidate();
        add_radar_scaled_marker(&position, RADAR_ENEMY_COLOR, 1, 1, 2.0f);
    }
}

void TBoss7DeRolLeC::set_state_and_send(s32 state) {
    G_BarbaRayBossActions_6xAA pa;
    G_BarbaRayBossActions_6xA9 pb;
    dispatch_action(state, ENEMY_STATE_SEND_REQUEST);
    if (((state - BARBA_RAY_MODE_TENTACLE_ATTACK_AT_0) <= 1U) ||
        ((state - BARBA_RAY_MODE_TENTACLE_VOLLEY_AT_0) <= 1U) || (state == BARBA_RAY_MODE_TENTACLE_NEEDLE_BARRAGE) ||
        (state == BARBA_RAY_MODE_LASER_ATTACK)) {
        pa.init();
        pa.header.client_id = this->entity_id;
        pa.what = state;
        pa.action_index = this->action_index;
        pa.target_client_id = this->target_id;
        pa.send();
        return;
    }
    pb.init();
    pb.header.client_id = this->entity_id;
    pb.what = state;
    pb.action_index = this->action_index;
    pb.send();
}

void TBoss7DeRolLeC::reload_stats_for_phase(s32 phase) {
    s32 v;
    switch (phase) {
    case 0:
    default:
        v = 15;
        break;
    case 1:
        v = 16;
        break;
    case 2:
        v = 17;
        break;
    }
    reload_stats_keep_hp_tp(register_boss(15), dispatch_shared_handler_b(v), register_object(15));
}

void TBoss7DeRolLeC::emit_hit_effect(const Vec *position) {
    reload_stats_for_phase(2);
    TObjEneDD::emit_effect(this, position, &boss7_derolle_c_hit_effect_params);
    reload_stats_for_phase(stat_phase);
}

f32 TBoss7PhotonBullet::get_target_pos_y() {
    return ((TBoss7DeRolLeCParams *)dispatch_shared_handler_a(15))->target_pos_y;
}

s32 TBoss7Joint_get_shell_max_hp(void) {
    return ((TBoss7DeRolLeCParams *)dispatch_shared_handler_a(15))->shell_max_hp;
}

void TBoss7DeRolLeC::set_position_index(s32 index) {
    VecCopy(&position, &boss7_derolle_c_position_points[index]);
    body_offset.y = 0.0f;
    rotation.z = 0;
}

void TBoss7DeRolLeC::set_swim_direction(s32) {
    if (position_slot == 0) {
        position.x = -100.0f;
        rotation.z = 0x500;
    } else {
        position.x = 100.0f;
        rotation.z = -0x500;
    }
    position.z = 10.0f;
    body_offset.y = 4.0f;
}

f32 TBoss7DeRolLeC::calc_node_height() {
    Vec v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    push_matrix_from(identity_matrix);
    scale_matrix(NULL, 2.5f, 2.5f, 2.5f);
    bind_motion_context(current_motion, frame);
    compose_motion_node_matrix(model);
    transform_point_by_current_matrix(&v.x, &v);
    pop_matrix();
    return v.y;
}

void TBoss7DeRolLeC::update_wobble_angle() {
    if (body_offset.y > 0.4f) {
        body_offset.y -= 0.4f;
    } else if (body_offset.y < -0.4f) {
        body_offset.y += 0.4f;
    } else {
        body_offset.y = 0.0f;
    }
}

s32 TBoss7DeRolLeC::is_all_parts_done() {
    motion_z.advance();
    motion_x.advance();
    motion_y.advance();
    if (motion_x.state == MOTION_PROFILE_ARRIVED && motion_y.state == MOTION_PROFILE_ARRIVED &&
        motion_z.state == MOTION_PROFILE_ARRIVED) {
        return 1;
    }
    return 0;
}

#pragma push
#pragma opt_common_subs off

u32 TBoss7DeRolLeC::update_anim_state() {
    u8 done;
    motion_z.advance();
    if (motion_y.advance() == MOTION_PROFILE_ARRIVED) {
        motion_y_done = 1;
    }
    switch (travel_step_zx) {
    case BARBA_RAY_TRAVEL_ZX_STEP_Z:
        if (motion_z.travelled > 380.0f) {
            travel_step_zx = BARBA_RAY_TRAVEL_ZX_STEP_Z_AND_X;
        }
        break;
    case BARBA_RAY_TRAVEL_ZX_STEP_Z_AND_X:
        if (motion_x.advance() == MOTION_PROFILE_ARRIVED) {
            travel_step_zx = BARBA_RAY_TRAVEL_ZX_STEP_DONE;
        }
        break;
    }
    play_speed += 0.1f;
    if (play_speed > 0.9f) {
        play_speed = 0.9f;
    }
    done = 0;
    if (travel_step_zx == BARBA_RAY_TRAVEL_ZX_STEP_DONE && motion_y_done == 1) {
        done = 1;
    }
    return done;
}

#pragma pop
#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off

u32 TBoss7DeRolLeC::update_phase_settling() {
    u8 done;
    motion_x.advance();
    if (motion_y.advance() == MOTION_PROFILE_ARRIVED) {
        motion_y_done = 1;
    }
    switch (travel_step_xz) {
    case BARBA_RAY_TRAVEL_XZ_STEP_X:
        if (motion_x.travelled > 160.0f) {
            travel_step_xz = BARBA_RAY_TRAVEL_XZ_STEP_SLOW_DOWN;
        }
        break;
    case BARBA_RAY_TRAVEL_XZ_STEP_SLOW_DOWN:
        play_speed = 0.3f;
        travel_step_xz = BARBA_RAY_TRAVEL_XZ_STEP_X_AND_Z;
        break;
    case BARBA_RAY_TRAVEL_XZ_STEP_X_AND_Z:
        if (motion_z.advance() == MOTION_PROFILE_ARRIVED) {
            travel_step_xz = BARBA_RAY_TRAVEL_XZ_STEP_DONE;
        }
        if (motion_z.travelled > 200.0f) {
            play_speed += 0.1f;
            if (play_speed > 0.9f) {
                play_speed = 0.9f;
            }
        }
        break;
    }
    done = 0;
    if (travel_step_xz == BARBA_RAY_TRAVEL_XZ_STEP_DONE && motion_y_done == 1) {
        done = 1;
    }
    return done;
}

#pragma pop

u32 TBoss7DeRolLeC::update_tail_anim_state() {
    u8 done;
    motion_z.advance();
    if (motion_y.advance() == MOTION_PROFILE_ARRIVED) {
        motion_y_done = 1;
    }
    switch (travel_step_zx) {
    case BARBA_RAY_TRAVEL_ZX_STEP_Z:
        play_speed = 0.3f;
        if (motion_z.travelled > 100.0f) {
            travel_step_zx = BARBA_RAY_TRAVEL_ZX_STEP_Z_AND_X;
        }
        break;
    case BARBA_RAY_TRAVEL_ZX_STEP_Z_AND_X:
        if (motion_x.advance() == MOTION_PROFILE_ARRIVED) {
            travel_step_zx = BARBA_RAY_TRAVEL_ZX_STEP_DONE;
        }
        break;
    }
    if (motion_z.travelled > 100.0f) {
        play_speed = 0.9f;
    }
    done = 0;
    if (travel_step_zx == BARBA_RAY_TRAVEL_ZX_STEP_DONE && motion_y_done == 1) {
        done = 1;
    }
    return done;
}

#pragma push
#pragma opt_common_subs off

u32 TBoss7DeRolLeC::update_phase_rising() {
    f32 speed;
    u8 done;
    motion_x.advance();
    if (motion_y.advance() == MOTION_PROFILE_ARRIVED) {
        motion_y_done = 1;
    }
    switch (travel_step_xz) {
    case BARBA_RAY_TRAVEL_XZ_STEP_SLOW_DOWN:
        break;
    case BARBA_RAY_TRAVEL_XZ_STEP_X_BACKING_UP:
        speed = motion_z.speed - 0.1f;
        if (speed < -4.0f) {
            speed = -4.0f;
        }
        motion_z.speed = speed;
        motion_z.travelled = motion_z.travelled + speed;
        if (motion_x.travelled > 30.0f) {
            travel_step_xz = BARBA_RAY_TRAVEL_XZ_STEP_X_AND_Z;
        }
        break;
    case BARBA_RAY_TRAVEL_XZ_STEP_X_AND_Z:
        if (motion_z.advance() == MOTION_PROFILE_ARRIVED) {
            travel_step_xz = BARBA_RAY_TRAVEL_XZ_STEP_DONE;
        }
        break;
    }
    play_speed += 0.1f;
    if (play_speed > 0.9f) {
        play_speed = 0.9f;
    }
    done = 0;
    if (travel_step_xz == BARBA_RAY_TRAVEL_XZ_STEP_DONE && motion_y_done == 1) {
        done = 1;
    }
    return done;
}

#pragma pop

void TBoss7DeRolLeC::spawn_photon_pad(s32 joint, s32 shot_level) {
    s32 angle;
    Vec dir;
    angle = 0x3800 - joint * 51;
    dir.x = sin_table_lookup(angle);
    dir.y = 0.0f;
    dir.z = cos_table_lookup(angle);
    if (position_slot == 2) {
        dir.x *= -1.0f;
    }
    new TBoss7PhotonPad(&part_group, &joint_positions[joint], &dir, shot_level);
    play_sound_effect(0x39D11, &joint_positions[joint], 0, 1);
}

void TBoss7DeRolLeC::calc_offset_position() {
    VecCopy(&laser_light_pos, &part_points[0]);
    laser_light_pos.x = __fmadds(30.0f, part_points[1].x, laser_light_pos.x);
    laser_light_pos.y = __fmadds(30.0f, part_points[1].y, laser_light_pos.y);
    laser_light_pos.z = __fmadds(30.0f, part_points[1].z, laser_light_pos.z);
}

void TBoss7DeRolLeC::turn_on_laser_light() {
    if (laser_light != NULL) {
        laser_light->turn_on();
    }
    state_flags |= BARBA_RAY_FLAG_LASER_LIGHT_ON;
}

void TBoss7DeRolLeC::turn_off_laser_light() {
    if (laser_light != NULL) {
        laser_light->turn_off();
    }
    state_flags &= ~BARBA_RAY_FLAG_LASER_LIGHT_ON;
}

void TBoss7DeRolLeC::pick_random_target() {
    s32 n;
    TObjPlayer *p;
    s32 idx;
    s32 i;
    n = TLobby::get_game_mode();
    if (n == 0) {
        enemy_clear_target();
        return;
    }
    if (n == 1) {
        p = TObjPlayer::get_player_data(0);
        set_target_player(p);
        return;
    }
    idx = (s32)floor_to_float((f32)n * random_ratio());
    enemy_clear_target();
    for (i = 0; i < n; i++) {
        p = TObjPlayer::get_player_data(idx);
        if (p->is_alive()) {
            set_target_player(p);
            return;
        }
        idx++;
        if (idx >= n) {
            idx = 0;
        }
    }
}

void TBoss7DeRolLeC::set_all_intangible() {
    s32 i;
    set_intangible();
    for (i = 0; i < ARRAY_COUNT(joints); i++) {
        joints[i]->set_intangible();
    }
}

void TBoss7DeRolLeC::clear_all_intangible() {
    s32 i;
    clear_intangible();
    for (i = 0; i < ARRAY_COUNT(joints); i++) {
        joints[i]->clear_intangible();
    }
}

void TBoss7DeRolLeC::apply_damage_and_set_effect(s32 damage, u16) {
    body_hp = body_hp - (s32)(0.5f * (f32)damage);
    play_sound_at(0x3B213, &position);
}

void TBoss7DeRolLeC::set_hooked_effect_target() {
    state_flags |= BARBA_RAY_FLAG_SHELL_BROKEN | BARBA_RAY_FLAG_BODY_BREAKUP_REQUESTED;
    play_sound_at(0x3A312, &position);
}

s32 TBoss7DeRolLeC::is_ready() {
    int ready;

    ready = 0;
    if ((this->body_hp <= 0) && !(this->state_flags & BARBA_RAY_FLAG_HOLD_DEATH)) {
        ready = 1;
    }
    return (u8)ready;
}

void TBoss7DeRolLeC::start_death_sequence() {
    if (mode == BARBA_RAY_MODE_DEATH || mode == BARBA_RAY_MODE_DESPAWN) {
    } else if (mode == BARBA_RAY_MODE_TENTACLE_ATTACK_AT_0 || mode == BARBA_RAY_MODE_TENTACLE_ATTACK_AT_2) {
        advance_action_sequence();
    } else if (mode == BARBA_RAY_MODE_ROLL_DIVE_AT_0 || mode == BARBA_RAY_MODE_ROLL_DIVE_AT_2) {
        set_state_and_send(BARBA_RAY_MODE_DEATH);
    } else {
        set_state_and_send(BARBA_RAY_MODE_DEEP_SINK);
    }
}

void handle_6xA9_barba_ray_boss_actions(G_BarbaRayBossActions_6xA9 *cmd) {
    TBoss7DeRolLeC *boss;
    cmd->bswap();
    boss = (TBoss7DeRolLeC *)get_enemy_entity(cmd->header.client_id);
    if (boss != NULL) {
        boss->init_from_param(cmd);
    }
}

void handle_6xAA_barba_ray_boss_actions(G_BarbaRayBossActions_6xAA *cmd) {
    TBoss7DeRolLeC *boss;
    cmd->bswap();
    boss = (TBoss7DeRolLeC *)get_enemy_entity(cmd->header.client_id);
    if (boss != NULL) {
        boss->set_params(cmd);
    }
}

void TBoss7DeRolLeC::init_from_param(G_BarbaRayBossActions_6xA9 *cmd) {
    action_index = cmd->action_index;
    transition_enemy_state(cmd->what);
}

void TBoss7DeRolLeC::set_params(G_BarbaRayBossActions_6xAA *cmd) {
    enemy_set_target_id(cmd->target_client_id);
    action_index = cmd->action_index;
    transition_enemy_state(cmd->what);
}

void TBoss7DeRolLeC::reset_action_sequence() {
    pad_6B0 = 0;
    action_index = 0;
}

void TBoss7DeRolLeC::advance_action_sequence() {
    s32 retry;
    s32 mode;
    do {
        retry = 0;
        this->action_index++;
        mode = boss7_derolle_c_difficulty_actions[game_difficulty_selection][this->action_index].action;
        switch (mode) {
        case BARBA_RAY_SEQUENCE_STEP_TRAVEL_1_TO_SIDE:
            if (calc_elapsed_scaled() > 0.0f) {
                mode = BARBA_RAY_MODE_TRAVEL_1_TO_0;
            } else {
                mode = BARBA_RAY_MODE_TRAVEL_1_TO_2;
            }
            break;
        case BARBA_RAY_SEQUENCE_STEP_TRAVEL_SIDE_TO_3:
            if (this->next_position_slot == 0) {
                mode = BARBA_RAY_MODE_TRAVEL_0_TO_3;
            } else {
                mode = BARBA_RAY_MODE_TRAVEL_2_TO_3;
            }
            break;
        case BARBA_RAY_SEQUENCE_STEP_TRAVEL_3_TO_SIDE:
            if (calc_elapsed_scaled() > 0.0f) {
                mode = BARBA_RAY_MODE_TRAVEL_3_TO_0;
            } else {
                mode = BARBA_RAY_MODE_TRAVEL_3_TO_2;
            }
            break;
        case BARBA_RAY_SEQUENCE_STEP_TRAVEL_SIDE_TO_1:
            if (this->next_position_slot == 0) {
                mode = BARBA_RAY_MODE_TRAVEL_0_TO_1;
            } else {
                mode = BARBA_RAY_MODE_TRAVEL_2_TO_1;
            }
            break;
        case BARBA_RAY_SEQUENCE_STEP_SIDE_JUMP:
            if (this->next_position_slot == 0) {
                mode = BARBA_RAY_MODE_SIDE_JUMP_0_TO_2;
            } else {
                mode = BARBA_RAY_MODE_SIDE_JUMP_2_TO_0;
            }
            break;
        case BARBA_RAY_SEQUENCE_STEP_PHOTON_PAD_SPAWN:
            if (this->next_position_slot == 0) {
                mode = BARBA_RAY_MODE_PHOTON_PAD_SPAWN_AT_0;
            } else {
                mode = BARBA_RAY_MODE_PHOTON_PAD_SPAWN_AT_2;
            }
            break;
        case BARBA_RAY_SEQUENCE_STEP_BITE:
            if (this->next_position_slot == 0) {
                mode = BARBA_RAY_MODE_BITE_AT_0;
            } else {
                mode = BARBA_RAY_MODE_BITE_AT_2;
            }
            break;
        case BARBA_RAY_SEQUENCE_STEP_TENTACLE_ATTACK:
            if (this->next_position_slot == 0) {
                mode = BARBA_RAY_MODE_TENTACLE_ATTACK_AT_0;
            } else {
                mode = BARBA_RAY_MODE_TENTACLE_ATTACK_AT_2;
            }
            break;
        case BARBA_RAY_SEQUENCE_STEP_ROLL_DIVE:
            if (this->next_position_slot == 0) {
                mode = BARBA_RAY_MODE_ROLL_DIVE_AT_0;
            } else {
                mode = BARBA_RAY_MODE_ROLL_DIVE_AT_2;
            }
            break;
        case BARBA_RAY_SEQUENCE_STEP_RESTART:
            retry = 1;
            this->action_index = 1;
            break;
        }
    } while (retry != 0);
    set_state_and_send(mode);
}

void TBoss7DeRolLeC::update_particle_ctrls() {
    Vec v;
    Angle3 p;
    s32 ok;
    s32 i;
    s32 k;
    f32 w;
    f32 r;
    s32 j;
    s32 m;
    ok = 1;
    for (i = 0; i < ARRAY_COUNT(splash_ctrls); i++) {
        if (splash_ctrls[i] == 0) {
            void *r;
            p.z = 0;
            p.y = 0;
            p.x = 0;
            r = create_particle_controller_with_angles(joint_positions, &p, 512, 1, 0x40);
            if (r != 0) {
                splash_ctrls[i] = (TParticleCtrl *)r;
                splash_ctrls[i]->set_flags(2);
                splash_ctrls[i]->enable();
            } else {
                for (ok = 0; ok < i; ok++) {
                    splash_ctrls[ok]->enable();
                }
                ok = 0;
                break;
            }
        }
    }
    if (ok != 0) {
        if (splash_joint == 0) {
            for (k = 0; k < ARRAY_COUNT(particle_pos_index_table); k++) {
                Vec *src = &joint_positions[particle_pos_index_table[k]];
                r = fabs_float(src->y - -10.0f);
                w = boss7_derolle_c_particle_limits[k];
                if (r < 0.9f * w) {
                    VecCopy(&v, src);
                    w -= r;
                    v.y = -5.0f;
                    v.x += w;
                    splash_ctrls[k * 2]->set_position(&v);
                    v.x = __fnmsubs(2.0f, w, v.x);
                    splash_ctrls[k * 2 + 1]->set_position(&v);
                } else {
                    splash_ctrls[k * 2]->enable();
                    splash_ctrls[k * 2 + 1]->enable();
                }
            }
        } else {
            VecCopy(&v, &joint_positions[splash_joint]);
            v.y = -5.0f;
            v.x += 20.0f;
            splash_ctrls[0]->set_position(&v);
            v.x -= 40.0f;
            splash_ctrls[1]->set_position(&v);
            for (j = 2; j < ARRAY_COUNT(splash_ctrls); j++) {
                splash_ctrls[j]->enable();
            }
            splash_joint = 0;
        }
        for (m = 0; m < ARRAY_COUNT(splash_ctrls); m++) {
            release_splash_particles(splash_ctrls[m]);
        }
    }
}

void TBoss7DeRolLeC::release_splash_particles(TParticleCtrl *ctrl) {
    TObjBoss7RaftSplash::release_splash_children(ctrl);
}

void TBoss7DeRolLeC::spawn_splash_particle(Vec *pos) {
    TObjBoss7RaftSplash::create_particle(pos, 513);
}

void TBoss7DeRolLeC::spawn_offset_particle(const Vec *pos, f32 lift, f32 back) {
    Vec v;
    VecCopy(&v, pos);
    v.x = __fnmsubs(ninja_camera.vx, back, v.x);
    v.y -= __fmsubs(ninja_camera.vy, back, lift);
    v.z = __fnmsubs(ninja_camera.vz, back, v.z);
    spawn_particle_effect_with_flags(&v, 295, PARTICLE_FLAG_ANY_DISTANCE);
}

void TBoss7DeRolLeC::update_projectile_spawns() {
    Vec *mid;

    project_sound_origin_from_camera(&position, &sound_origins[0], 0.3f);
    project_sound_origin_from_camera(&node_positions[18], &sound_origins[1], 0.3f);
    mid = &sound_origins[2];
    VecCopy(mid, &sound_origins[1]);
    vec3_add_to(mid, &sound_origins[1]);
    mid->x *= 0.5f;
    mid->y *= 0.5f;
    mid->z *= 0.5f;
    if ((state_flags & BARBA_RAY_FLAG_LOOP_SOUND_CUES) && (is_passing_frame(3.0f) || is_passing_frame(20.0f))) {
        loop_sound_frames = 0;
    }
    if (loop_sound_frames <= 16) {
        if (state_flags & BARBA_RAY_FLAG_SUBMERGED) {
            play_persistent_sound_at(0x39704, &sound_origins[2]);
        } else {
            play_persistent_sound_at(0x3A303, &sound_origins[2]);
        }
        loop_sound_frames = loop_sound_frames + 1;
    }
    if (state_flags & BARBA_RAY_FLAG_BITE_SOUND) {
        play_persistent_sound_at(0x39F08, &sound_origins[0]);
    }
}

void TBoss7DeRolLeC::position_travel_stub() {}

void TBoss7DeRolLeC::play_sound_at(s32 id, Vec *pos) {
    play_sound_effect(id, pos, 0, 0);
}

void TBoss7DeRolLeC::play_persistent_sound_at(s32 id, Vec *pos) {
    play_persistent_sound(id, this, pos, 0, 0);
}

void TBoss7DeRolLeC::dispatch_action(u32 state, s32 reason) {
    s32 slot;
    switch (state) {
    case BARBA_RAY_MODE_OPENING:
        handle_opening_state(reason);
        return;
    case BARBA_RAY_MODE_INTRO_CAMERA:
        handle_intro_camera_state(reason);
        return;
    case BARBA_RAY_MODE_DEBUG_PAD_INPUT:
        handle_debug_pad_input(reason);
        return;
    case BARBA_RAY_MODE_TRAVEL_0_TO_1:
        handle_position_travel_state(reason, 0, 1);
        return;
    case BARBA_RAY_MODE_SIDE_JUMP_0_TO_2:
        handle_side_jump_state(reason, 0, 2);
        return;
    case BARBA_RAY_MODE_TRAVEL_0_TO_3:
        handle_position_travel_state(reason, 0, 3);
        return;
    case BARBA_RAY_MODE_TRAVEL_1_TO_2:
        handle_position_travel_state(reason, 1, 2);
        return;
    case BARBA_RAY_MODE_TRAVEL_1_TO_0:
        handle_position_travel_state(reason, 1, 0);
        return;
    case BARBA_RAY_MODE_TRAVEL_2_TO_3:
        handle_position_travel_state(reason, 2, 3);
        return;
    case BARBA_RAY_MODE_SIDE_JUMP_2_TO_0:
        handle_side_jump_state(reason, 2, 0);
        return;
    case BARBA_RAY_MODE_TRAVEL_2_TO_1:
        handle_position_travel_state(reason, 2, 1);
        return;
    case BARBA_RAY_MODE_TRAVEL_3_TO_0:
        handle_position_travel_state(reason, 3, 0);
        return;
    case BARBA_RAY_MODE_FORWARD_JUMP:
        handle_forward_jump_state(reason);
        return;
    case BARBA_RAY_MODE_TRAVEL_3_TO_2:
        handle_position_travel_state(reason, 3, 2);
        return;
    case BARBA_RAY_MODE_BITE_AT_0:
        handle_bite_state(reason, 0);
        return;
    case BARBA_RAY_MODE_BITE_AT_2:
        handle_bite_state(reason, 2);
        return;
    case BARBA_RAY_MODE_TENTACLE_ATTACK_AT_0:
        handle_tentacle_attack_state(reason, 0);
        return;
    case BARBA_RAY_MODE_TENTACLE_ATTACK_AT_2:
        handle_tentacle_attack_state(reason, 2);
        return;
    case BARBA_RAY_MODE_ROLL_DIVE_AT_0:
        handle_roll_dive_state(reason, 0);
        return;
    case BARBA_RAY_MODE_ROLL_DIVE_AT_2:
        handle_roll_dive_state(reason, 2);
        return;
    case BARBA_RAY_MODE_PHOTON_PAD_SPAWN_AT_0:
        handle_photon_pad_spawn_state(reason, 0);
        return;
    case BARBA_RAY_MODE_PHOTON_PAD_SPAWN_AT_2:
        handle_photon_pad_spawn_state(reason, 2);
        return;
    case BARBA_RAY_MODE_CEILING_ATTACK:
        handle_ceiling_attack_state(reason);
        return;
    case BARBA_RAY_MODE_LASER_ATTACK:
        handle_laser_attack_state(reason);
        return;
    case BARBA_RAY_MODE_SURFACE:
        handle_surface_state(reason, 0);
        return;
    case BARBA_RAY_MODE_SURFACE_1:
        handle_surface_state(reason, 1);
        return;
    case BARBA_RAY_MODE_DEEP_SINK:
        handle_deep_sink_state(reason);
        return;
    case BARBA_RAY_MODE_DEATH:
        handle_death_state(reason);
        return;
    case BARBA_RAY_MODE_DESPAWN:
        handle_despawn_state(reason);
        return;
    case BARBA_RAY_MODE_SUBMERGE:
    case BARBA_RAY_MODE_EMERGE:
        slot = position_slot;
        if (slot < 5) {
            handle_position_travel_state(reason, slot, slot + 5);
            return;
        }
        handle_position_travel_state(reason, slot, slot - 5);
        return;
    case BARBA_RAY_MODE_TRAVEL_6_TO_7:
        handle_position_travel_state(reason, 6, 7);
        return;
    case BARBA_RAY_MODE_TRAVEL_7_TO_8:
        handle_position_travel_state(reason, 7, 8);
        return;
    case BARBA_RAY_MODE_TRAVEL_8_TO_5:
        handle_position_travel_state(reason, 8, 5);
        return;
    case BARBA_RAY_MODE_TRAVEL_5_TO_6:
        handle_position_travel_state(reason, 5, 6);
        return;
    case BARBA_RAY_MODE_TRAVEL_6_TO_5:
        handle_position_travel_state(reason, 6, 5);
        return;
    case BARBA_RAY_MODE_TRAVEL_5_TO_8:
        handle_position_travel_state(reason, 5, 8);
        return;
    case BARBA_RAY_MODE_TRAVEL_8_TO_7:
        handle_position_travel_state(reason, 8, 7);
        return;
    case BARBA_RAY_MODE_TRAVEL_7_TO_6:
        handle_position_travel_state(reason, 7, 6);
        return;
    case BARBA_RAY_MODE_TRAVEL_6_TO_9:
        handle_position_travel_state(reason, 6, 9);
        return;
    case BARBA_RAY_MODE_TRAVEL_9_TO_8:
        handle_position_travel_state(reason, 9, 8);
        return;
    case BARBA_RAY_MODE_TRAVEL_8_TO_9:
        handle_position_travel_state(reason, 8, 9);
        return;
    case BARBA_RAY_MODE_TRAVEL_9_TO_6:
        handle_position_travel_state(reason, 9, 6);
        return;
    case BARBA_RAY_MODE_TRAVEL_5_TO_9:
        handle_position_travel_state(reason, 5, 9);
        return;
    case BARBA_RAY_MODE_TRAVEL_9_TO_7:
        handle_position_travel_state(reason, 9, 7);
        return;
    case BARBA_RAY_MODE_TRAVEL_7_TO_9:
        handle_position_travel_state(reason, 7, 9);
        return;
    case BARBA_RAY_MODE_TRAVEL_9_TO_5:
        handle_position_travel_state(reason, 9, 5);
        return;
    case BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_X:
        handle_crawfish_spawn_state(reason, 0);
        return;
    case BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_X:
        handle_crawfish_spawn_state(reason, 1);
        return;
    case BARBA_RAY_MODE_CRAWFISH_SPAWN_POS_Z:
        handle_crawfish_spawn_state(reason, 2);
        return;
    case BARBA_RAY_MODE_CRAWFISH_SPAWN_NEG_Z:
        handle_crawfish_spawn_state(reason, 3);
        return;
    case BARBA_RAY_MODE_CRAWFISH_DRAIN:
        handle_crawfish_drain_state(reason);
        return;
    case BARBA_RAY_MODE_WAIT:
        handle_wait_state(reason);
        return;
    case BARBA_RAY_MODE_TENTACLE_VOLLEY_AT_0:
        handle_tentacle_volley_state(reason, 0);
        return;
    case BARBA_RAY_MODE_TENTACLE_VOLLEY_AT_2:
        handle_tentacle_volley_state(reason, 2);
        return;
    case BARBA_RAY_MODE_RETRACT_TENTACLES:
        handle_retract_tentacles_state(reason);
        return;
    case BARBA_RAY_MODE_EXTEND_TENTACLES:
        handle_extend_tentacles_state(reason);
        return;
    case BARBA_RAY_MODE_TENTACLE_NEEDLE_BARRAGE:
        handle_tentacle_needle_barrage_state(reason);
    default:
        return;
    }
}

void TBoss7DeRolLeC::handle_opening_state(u32 event) {
    switch (event) {
    case ENEMY_STATE_ENTER:
        set_requested_action(BARBA_RAY_MOTION_FORWARD);
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
        set_state_and_send(BARBA_RAY_MODE_INTRO_CAMERA);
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

void TBoss7DeRolLeC::handle_intro_camera_state(u32 event) {
    switch (event) {
    case ENEMY_STATE_ENTER:
        set_requested_action(BARBA_RAY_MOTION_OP);
        set_all_intangible();
        state_flags &= ~BARBA_RAY_FLAG_HOLD_DEATH;
        state_flags &= ~BARBA_RAY_FLAG_LOOP_SOUND_CUES;
        body_offset.y = 0.0f;
        state_step = BARBA_RAY_INTRO_CAMERA_STEP_WAIT_CAMERA;
        state_ints[0] = 0;
        TWindowCtrl::suppress_all_slots();
        get_target_state_b();
        break;
    case ENEMY_STATE_DEBUG_DECIDE:
        if (state_step == BARBA_RAY_INTRO_CAMERA_STEP_DONE) {
            position_slot = 0;
            set_state_and_send(BARBA_RAY_MODE_DEBUG_PAD_INPUT);
        }
        break;
    case ENEMY_STATE_AI_DECIDE:
        if (state_step == BARBA_RAY_INTRO_CAMERA_STEP_DONE) {
            position_slot = 0;
            advance_action_sequence();
        }
        break;
    case ENEMY_STATE_UPDATE:
        if (state_ints[0] == 0) {
            if (TObjEneDD::query_teammate_state() == 0) {
                CameraPlayback cam;
                cam.index = 0;
                cam.bank = 1;
                cam.flags = 0;
                cam.frame = 0.0f;
                cam.frame_step = 0.7f;
                activate_camera_mode(CAMERA_MODE_SCRIPTED);
                cam.play(ANGLE_DEGREES(40));
                state_ints[0] = 1;
            }
        } else {
            advance_animation();
            if (is_passing_frame(60.0f)) {
                play_sound_effect(0x39E00, NULL, 0, 0);
            }
            if (is_passing_frame(83.0f)) {
                destroy_child();
                aimed_emitter =
                    spawn_continuous_particle_effect_with_flags(&emitter_points[0], 527, PARTICLE_FLAG_ANY_DISTANCE);
            }
            if (is_passing_frame(105.0f)) {
                destroy_child();
            }
            if (is_passing_frame(85.0f)) {
                Vec v = boss7_derolle_c_intro_effect_far_point;
                spawn_particle_effect_with_flags(&v, 527, PARTICLE_FLAG_ANY_DISTANCE);
            }
            if (is_passing_frame(98.0f)) {
                Vec w = boss7_derolle_c_intro_effect_near_point;
                spawn_particle_effect_with_flags(&w, 527, PARTICLE_FLAG_ANY_DISTANCE);
                play_sound_effect(0x39906, NULL, 0, 0);
            }
            update_attached_orientation();
            if (get_scripted_camera_playback()->flags & CameraPlayback::FLAG_DONE) {
                restore_player_cameras();
                advance_action_sequence();
                state_step = BARBA_RAY_INTRO_CAMERA_STEP_DONE;
            }
        }
        break;
    case ENEMY_STATE_LEAVE:
        restore_player_cameras();
        TWindowCtrl::unsuppress_all_slots();
        release_cutscene_players();
        break;
    }
}

#pragma push
#pragma opt_common_subs off

void TBoss7DeRolLeC::handle_debug_pad_input(u32 event) {
    u32 b;
    switch (event) {
    case ENEMY_STATE_ENTER:
        set_requested_action(BARBA_RAY_MOTION_FORWARD);
        clear_all_intangible();
        state_flags &= ~BARBA_RAY_FLAG_HOLD_DEATH;
        state_flags |= BARBA_RAY_FLAG_LOOP_SOUND_CUES;
        body_offset.y = 0.0f;
        rotation.z = 0;
        state_ints[0] = 1;
        state_ints[1] = 0;
        state_step = 0;
        break;
    case ENEMY_STATE_DEBUG_DECIDE:
        switch (position_slot) {
        case 0:
            b = debug_pad->pressed_buttons;
            if (b & BUTTON_UP) {
                set_state_and_send(BARBA_RAY_MODE_TRAVEL_0_TO_1);
            } else if (b & BUTTON_LEFT) {
                set_state_and_send(BARBA_RAY_MODE_SIDE_JUMP_0_TO_2);
            } else if (b & BUTTON_DOWN) {
                set_state_and_send(BARBA_RAY_MODE_TRAVEL_0_TO_3);
            } else if (b & BUTTON_X) {
                set_state_and_send(BARBA_RAY_MODE_BITE_AT_0);
            } else if (b & BUTTON_A) {
                set_state_and_send(BARBA_RAY_MODE_PHOTON_PAD_SPAWN_AT_0);
            } else if (b & BUTTON_B) {
                position.z = -210.0f;
                set_state_and_send(BARBA_RAY_MODE_INTRO_CAMERA);
            }
            break;
        case 1:
            b = debug_pad->pressed_buttons;
            if (b & BUTTON_LEFT) {
                set_state_and_send(BARBA_RAY_MODE_TRAVEL_1_TO_2);
            } else if (!(b & BUTTON_DOWN)) {
                if (b & BUTTON_RIGHT) {
                    set_state_and_send(BARBA_RAY_MODE_TRAVEL_1_TO_0);
                } else if (b & BUTTON_B) {
                    set_state_and_send(BARBA_RAY_MODE_DEEP_SINK);
                }
            }
            break;
        case 2:
            b = debug_pad->pressed_buttons;
            if (b & BUTTON_DOWN) {
                set_state_and_send(BARBA_RAY_MODE_TRAVEL_2_TO_3);
            } else if (b & BUTTON_RIGHT) {
                set_state_and_send(BARBA_RAY_MODE_SIDE_JUMP_2_TO_0);
            } else if (b & BUTTON_UP) {
                set_state_and_send(BARBA_RAY_MODE_TRAVEL_2_TO_1);
            } else if (b & BUTTON_X) {
                set_state_and_send(BARBA_RAY_MODE_BITE_AT_2);
            } else if (b & BUTTON_A) {
                set_state_and_send(BARBA_RAY_MODE_PHOTON_PAD_SPAWN_AT_2);
            } else if (b & BUTTON_B) {
                set_state_and_send(BARBA_RAY_MODE_DEEP_SINK);
            }
            break;
        case 3:
            b = debug_pad->pressed_buttons;
            if (b & BUTTON_RIGHT) {
                set_state_and_send(BARBA_RAY_MODE_TRAVEL_3_TO_0);
            } else if (b & BUTTON_UP) {
                set_state_and_send(BARBA_RAY_MODE_FORWARD_JUMP);
            } else if (b & BUTTON_LEFT) {
                set_state_and_send(BARBA_RAY_MODE_TRAVEL_3_TO_2);
            } else if (b & BUTTON_A) {
                set_state_and_send(BARBA_RAY_MODE_CEILING_ATTACK);
            } else if (!(b & BUTTON_Y) && (b & BUTTON_B)) {
                set_state_and_send(BARBA_RAY_MODE_DEATH);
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

#pragma pop

// Moves the body from point position_slot of boss7_derolle_c_position_points to point next_position_slot (every
// BARBA_RAY_MODE_TRAVEL_* mode, BARBA_RAY_MODE_SUBMERGE and BARBA_RAY_MODE_EMERGE): one TBoss2MotionProfile profile per
// axis, state_floats[2]/state_floats[5]/state_floats[3] the x/y/z direction signs,
// state_floats[0]/state_floats[4]/state_floats[1] the start position.
void TBoss7DeRolLeC::handle_position_travel_state(u32 event, s32 slot, s32 next_slot) {
    f32 d;
    f32 z_speed;
    f32 z_accel;
    f32 speed;
    f32 accel;
    s32 done;

    switch (event) {
    case ENEMY_STATE_ENTER:
        this->set_requested_action(BARBA_RAY_MOTION_FORWARD);
        clear_all_intangible();
        state_flags &= ~BARBA_RAY_FLAG_HOLD_DEATH;
        state_flags |= BARBA_RAY_FLAG_LOOP_SOUND_CUES;
        position_slot = slot;
        next_position_slot = next_slot;
        set_position_index(position_slot);
        state_step = BARBA_RAY_TRAVEL_STEP_MOVE;
        state_floats[0] = position.x;
        state_floats[4] = position.y;
        state_floats[1] = position.z;
        d = boss7_derolle_c_position_points[next_position_slot].x - boss7_derolle_c_position_points[position_slot].x;
        if (0.0f < d) {
            state_floats[2] = 1.0f;
        } else if (d < 0.0f) {
            state_floats[2] = -1.0f;
        } else {
            state_floats[2] = 0.0f;
        }
        d = boss7_derolle_c_position_points[next_position_slot].y - boss7_derolle_c_position_points[position_slot].y;
        if (0.0f < d) {
            state_floats[5] = 1.0f;
        } else if (d < 0.0f) {
            state_floats[5] = -1.0f;
        } else {
            state_floats[5] = 0.0f;
        }
        d = boss7_derolle_c_position_points[next_position_slot].z - boss7_derolle_c_position_points[position_slot].z;
        if (0.0f < d) {
            state_floats[3] = 1.0f;
        } else if (d < 0.0f) {
            state_floats[3] = -1.0f;
        } else {
            state_floats[3] = 0.0f;
        }
        if (next_position_slot < 5) {
            speed = 3.0f;
            accel = 0.08f;
            if (state_floats[3] > 0.0f) {
                z_accel = accel;
                z_speed = 5.0f;
            } else {
                z_speed = 7.0f;
                z_accel = 0.2f;
            }
        } else {
            speed = 6.0f;
            accel = 0.16f;
            if (state_floats[3] > 0.0f) {
                z_accel = accel;
                z_speed = 10.0f;
            } else {
                z_speed = 14.0f;
                z_accel = 0.4f;
            }
        }
        motion_x.init_params(speed, fabs_float(boss7_derolle_c_position_points[next_position_slot].x - position.x),
                             accel);
        motion_y.init_params(speed, fabs_float(boss7_derolle_c_position_points[next_position_slot].y - position.y),
                             accel);
        if (state_floats[3] > 0.0f) {
            motion_z.init_params(
                z_speed, fabs_float(boss7_derolle_c_position_points[next_position_slot].z - position.z), z_accel);
        } else {
            motion_z.set_move_params(z_speed,
                                     fabs_float(boss7_derolle_c_position_points[next_position_slot].z - position.z),
                                     z_accel, 0.05f);
        }
        if (0.0f != state_floats[3]) {
            travel_step_zx = BARBA_RAY_TRAVEL_ZX_STEP_Z;
        } else {
            travel_step_zx = BARBA_RAY_TRAVEL_ZX_STEP_Z_AND_X;
        }
        motion_y_done = 0;
        if (state_floats[3] > 0.0f) {
            if (0.0f != state_floats[2]) {
                travel_step_xz = BARBA_RAY_TRAVEL_XZ_STEP_X_BACKING_UP;
            } else {
                travel_step_xz = BARBA_RAY_TRAVEL_XZ_STEP_X_AND_Z;
            }
        } else {
            if (0.0f != state_floats[2]) {
                travel_step_xz = BARBA_RAY_TRAVEL_XZ_STEP_X;
            } else {
                travel_step_xz = BARBA_RAY_TRAVEL_XZ_STEP_SLOW_DOWN;
            }
        }
        if (0.0f != state_floats[5]) {
            state_ints[0] = BARBA_RAY_TRAVEL_ROUTE_VERTICAL;
            if (state_floats[5] > 0.0f) {
                extend_all_tentacles();
                play_sound_at(0x39902, sound_origins);
                state_flags &= ~BARBA_RAY_FLAG_SUBMERGED;
            } else {
                retract_all_tentacles();
                play_sound_at(0x39E01, sound_origins);
                state_flags |= BARBA_RAY_FLAG_SUBMERGED;
            }
        } else {
            switch (position_slot) {
            case 1:
            case 6:
                state_ints[0] = BARBA_RAY_TRAVEL_ROUTE_1_TO_SIDE;
                break;
            case 3:
            case 8:
                state_ints[0] = BARBA_RAY_TRAVEL_ROUTE_3_TO_SIDE;
                break;
            default:
                switch (next_position_slot) {
                case 1:
                case 6:
                    state_ints[0] = BARBA_RAY_TRAVEL_ROUTE_SIDE_TO_1;
                    break;
                case 3:
                case 8:
                    state_ints[0] = BARBA_RAY_TRAVEL_ROUTE_SIDE_TO_3;
                    break;
                default:
                    state_ints[0] = BARBA_RAY_TRAVEL_ROUTE_SIDE_TO_3;
                    break;
                }
                break;
            }
        }
    case ENEMY_STATE_DEBUG_DECIDE:
        if (state_step == BARBA_RAY_TRAVEL_STEP_DONE) {
            set_state_and_send(BARBA_RAY_MODE_DEBUG_PAD_INPUT);
        }
        break;
    case ENEMY_STATE_AI_DECIDE:
        if (state_step == BARBA_RAY_TRAVEL_STEP_DONE) {
            if (state_flags & BARBA_RAY_FLAG_HIT_RECEIVED) {
                state_flags &= ~BARBA_RAY_FLAG_HIT_RECEIVED;
                switch (next_position_slot) {
                case 0:
                    set_state_and_send(BARBA_RAY_MODE_PHOTON_PAD_SPAWN_AT_0);
                    break;
                case 2:
                    set_state_and_send(BARBA_RAY_MODE_PHOTON_PAD_SPAWN_AT_2);
                    break;
                case 1:
                default:
                    advance_action_sequence();
                    break;
                }
            } else {
                advance_action_sequence();
            }
        }
        break;
    case ENEMY_STATE_UPDATE:
        this->advance_animation();
        position_travel_stub();
        done = 0;
        switch (state_ints[0]) {
        case BARBA_RAY_TRAVEL_ROUTE_3_TO_SIDE:
            done = update_phase_rising();
            break;
        case BARBA_RAY_TRAVEL_ROUTE_SIDE_TO_1:
            done = update_anim_state();
            position.z = state_floats[1] + motion_z.travelled;
            break;
        case BARBA_RAY_TRAVEL_ROUTE_1_TO_SIDE:
            done = update_phase_settling();
            position.z = state_floats[1] - motion_z.travelled;
            break;
        case BARBA_RAY_TRAVEL_ROUTE_SIDE_TO_3:
            done = update_tail_anim_state();
            position.z = state_floats[1] - motion_z.travelled;
            break;
        case BARBA_RAY_TRAVEL_ROUTE_VERTICAL:
            done = 0;
            if (is_all_parts_done()) {
                play_speed += 0.1f;
                if (play_speed > 0.9f) {
                    done = 1;
                }
            } else if (state_floats[5] < 0.0f) {
                play_speed = 0.3f;
            }
            position.z = state_floats[1] - motion_z.travelled;
            break;
        }
        if (done) {
            state_step = BARBA_RAY_TRAVEL_STEP_DONE;
        }
        position.x = __fmadds(motion_x.travelled, state_floats[2], state_floats[0]);
        position.y = __fmadds(motion_y.travelled, state_floats[5], state_floats[4]);
        position.z = __fmadds(motion_z.travelled, state_floats[3], state_floats[1]);
        break;
    case ENEMY_STATE_LEAVE:
        position_slot = next_position_slot;
        break;
    }
}

#pragma fp_contract on

void TBoss7DeRolLeC::handle_side_jump_state(u32 event, s32 position_index, s32 next_index) {
    switch (event) {
    case ENEMY_STATE_ENTER:
        clear_all_intangible();
        state_flags |= BARBA_RAY_FLAG_HOLD_DEATH;
        state_flags &= ~BARBA_RAY_FLAG_LOOP_SOUND_CUES;
        position_slot = position_index;
        next_position_slot = next_index;
        set_position_index(position_slot);
        if (position_slot == 0) {
            set_requested_action(BARBA_RAY_MOTION_RLJUMP);
            state_floats[0] = -1.0f;
        } else {
            set_requested_action(BARBA_RAY_MOTION_LRJUMP);
            state_floats[0] = 1.0f;
        }
        state_step = BARBA_RAY_SIDE_JUMP_STEP_WAIT_BLEND;
        state_ints[0] = 0;
        state_ints[1] = BARBA_RAY_SIDE_JUMP_PHASE_FALL_BACK;
        state_floats[1] = 0.0f;
        state_floats[2] = 0.0f;
        state_floats[4] = 0.0f;
        state_floats[5] = 0.0f;
        state_floats[3] = 0.0f;
        state_ints[2] = 0;
        break;
    case ENEMY_STATE_DEBUG_DECIDE:
        if (state_step == BARBA_RAY_SIDE_JUMP_STEP_DONE) {
            set_state_and_send(BARBA_RAY_MODE_DEBUG_PAD_INPUT);
        }
        break;
    case ENEMY_STATE_AI_DECIDE:
        if (state_step == BARBA_RAY_SIDE_JUMP_STEP_DONE) {
            if (state_flags & BARBA_RAY_FLAG_HIT_RECEIVED) {
                state_flags &= ~BARBA_RAY_FLAG_HIT_RECEIVED;
                switch (next_position_slot) {
                case 0:
                    set_state_and_send(BARBA_RAY_MODE_PHOTON_PAD_SPAWN_AT_0);
                    break;
                case 2:
                    set_state_and_send(BARBA_RAY_MODE_PHOTON_PAD_SPAWN_AT_2);
                    break;
                case 1:
                default:
                    advance_action_sequence();
                    break;
                }
            } else {
                advance_action_sequence();
            }
        }
        break;
    case ENEMY_STATE_UPDATE:
        switch (state_step) {
        case BARBA_RAY_SIDE_JUMP_STEP_WAIT_BLEND:
            advance_animation();
            if (!(motion_flags & MOTION_BLENDING)) {
                state_step = BARBA_RAY_SIDE_JUMP_STEP_JUMP;
            }
            break;
        case BARBA_RAY_SIDE_JUMP_STEP_JUMP:
            advance_animation();
            switch (state_ints[1]) {
            case BARBA_RAY_SIDE_JUMP_PHASE_FALL_BACK:
                if (frame >= 10.0f) {
                    state_ints[1] = BARBA_RAY_SIDE_JUMP_PHASE_SWING_OUT;
                    state_floats[4] = 3.25f * state_floats[0];
                }
                break;
            case BARBA_RAY_SIDE_JUMP_PHASE_SWING_OUT:
                if (frame >= 20.0f) {
                    state_ints[1] = BARBA_RAY_SIDE_JUMP_PHASE_CLOSE_IN;
                    state_floats[4] = -5.625f * state_floats[0];
                    state_floats[5] = FUSED_ADD_MUL(270.0f - position.z, 72.666664f, -state_floats[3]) / 1034.6666f;
                    aimed_emitter = spawn_continuous_particle_effect_with_flags(&emitter_points[0], 527,
                                                                                PARTICLE_FLAG_ANY_DISTANCE);
                }
                break;
            case BARBA_RAY_SIDE_JUMP_PHASE_CLOSE_IN:
                if (frame >= 28.0f) {
                    state_ints[1] = BARBA_RAY_SIDE_JUMP_PHASE_LEAP;
                    state_floats[1] = (calc_node_height() - state_floats[1]) / 2.5f;
                    state_floats[2] = (2.0f * state_floats[1]) / 56.666664f;
                    state_floats[4] = -6.5294123f * state_floats[0];
                    state_ints[2] = 0;
                }
                break;
            case BARBA_RAY_SIDE_JUMP_PHASE_LEAP:
                if (frame >= 45.0f) {
                    state_ints[1] = BARBA_RAY_SIDE_JUMP_PHASE_LAND;
                    state_floats[4] = -15.0f * state_floats[0];
                    motion_z.set_move_params(7.0f, fabs_float(25.0f - position.z), 0.2f, 0.05f);
                    motion_z.speed = -(0.5f * state_floats[3]);
                    state_floats[3] = position.z;
                    destroy_child();
                }
                break;
            case BARBA_RAY_SIDE_JUMP_PHASE_LAND:
                if (frame >= 46.0f) {
                    state_ints[1] = BARBA_RAY_SIDE_JUMP_PHASE_MOVE_TO_SIDE;
                    state_floats[4] = state_floats[0] * (__fnmsubs(position.x, state_floats[0], -175.0f) / 36.0f);
                }
                break;
            case BARBA_RAY_SIDE_JUMP_PHASE_MOVE_TO_SIDE:
                if (frame >= 64.0f) {
                    state_ints[1] = BARBA_RAY_SIDE_JUMP_PHASE_SETTLE;
                }
                break;
            }
            if (requested_action != BARBA_RAY_MOTION_FORWARD) {
                if (is_passing_frame(10.0f) || is_passing_frame(41.0f)) {
                    play_sound_at(0x39905, &sound_origins[0]);
                } else if (is_passing_frame(25.0f)) {
                    play_sound_at(0x39906, &sound_origins[0]);
                }
            }
            update_attached_orientation();
            state_ints[2]++;
            if (state_ints[1] != BARBA_RAY_SIDE_JUMP_PHASE_SETTLE) {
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
                        spawn_splash_particle(&v);
                    }
                } else if (f >= 41.0f && f <= 46.0f && state_ints[2] >= 3) {
                    Vec v;
                    state_ints[2] = 0;
                    VecCopy(&v, &position);
                    v.x = __fmadds(state_floats[0], __fmadds(20.0f, random_ratio(), 20.0f), v.x);
                    v.y = -5.0f;
                    v.z = v.z + __fmadds(60.0f, calc_elapsed_scaled(), 10.0f);
                    spawn_splash_particle(&v);
                }
            }
            switch (state_ints[1]) {
            case BARBA_RAY_SIDE_JUMP_PHASE_FALL_BACK:
                state_floats[3] -= 0.2f;
                position.z = position.z + state_floats[3];
                break;
            case BARBA_RAY_SIDE_JUMP_PHASE_SWING_OUT:
                position.x = position.x + state_floats[4];
                position.z = position.z + state_floats[3];
                break;
            case BARBA_RAY_SIDE_JUMP_PHASE_CLOSE_IN:
                position.x = position.x + state_floats[4];
                state_floats[3] = state_floats[3] + state_floats[5];
                position.z = position.z + state_floats[3];
                state_floats[1] = calc_node_height();
                break;
            case BARBA_RAY_SIDE_JUMP_PHASE_LEAP:
                position.x = position.x + state_floats[4];
                frame -= 0.19999999f;
                body_offset.y = body_offset.y + state_floats[1];
                state_floats[1] = state_floats[1] - state_floats[2];
                position.z = position.z + state_floats[3];
                break;
            case BARBA_RAY_SIDE_JUMP_PHASE_LAND:
                position.x = position.x + state_floats[4];
                update_wobble_angle();
                motion_z.advance();
                position.z = state_floats[3] - motion_z.travelled;
                break;
            case BARBA_RAY_SIDE_JUMP_PHASE_MOVE_TO_SIDE:
                position.x = position.x + state_floats[4];
                update_wobble_angle();
                motion_z.advance();
                position.z = state_floats[3] - motion_z.travelled;
                break;
            case BARBA_RAY_SIDE_JUMP_PHASE_SETTLE:
                update_wobble_angle();
                if (motion_z.advance() == MOTION_PROFILE_ARRIVED) {
                    state_step = BARBA_RAY_SIDE_JUMP_STEP_DONE;
                }
                position.z = state_floats[3] - motion_z.travelled;
                if (requested_action == BARBA_RAY_MOTION_FORWARD) {
                    state_flags |= BARBA_RAY_FLAG_LOOP_SOUND_CUES;
                }
                break;
            }
            break;
        }
        break;
    case ENEMY_STATE_LEAVE:
        position_slot = next_position_slot;
        state_flags &= ~BARBA_RAY_FLAG_HOLD_DEATH;
        break;
    }
}

#pragma fp_contract reset
#pragma push
#pragma opt_common_subs off
#pragma fp_contract on

void TBoss7DeRolLeC::handle_forward_jump_state(u32 event) {
    switch (event) {
    case ENEMY_STATE_ENTER:
        set_requested_action(BARBA_RAY_MOTION_FORWARD);
        clear_all_intangible();
        state_flags |= BARBA_RAY_FLAG_HOLD_DEATH;
        state_flags &= ~BARBA_RAY_FLAG_LOOP_SOUND_CUES;
        position_slot = 3;
        set_position_index(position_slot);
        state_step = BARBA_RAY_FORWARD_JUMP_STEP_FALL_BACK;
        state_ints[1] = 0;
        state_ints[0] = BARBA_RAY_FORWARD_JUMP_PHASE_FALL_BACK;
        state_floats[0] = 0.0f;
        state_floats[1] = 0.0f;
        state_floats[2] = 0.0f;
        state_floats[3] = 0.0f;
        state_ints[2] = 0;
        break;
    case ENEMY_STATE_DEBUG_DECIDE:
        if (state_step == BARBA_RAY_FORWARD_JUMP_STEP_DONE) {
            set_state_and_send(BARBA_RAY_MODE_DEBUG_PAD_INPUT);
        }
        break;
    case ENEMY_STATE_AI_DECIDE:
        if (state_step == BARBA_RAY_FORWARD_JUMP_STEP_DONE) {
            advance_action_sequence();
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        switch (state_step) {
        case BARBA_RAY_FORWARD_JUMP_STEP_FALL_BACK:
            state_ints[1]++;
            if (state_ints[1] > 20) {
                set_requested_action(BARBA_RAY_MOTION_FJUMP);
                state_step = BARBA_RAY_FORWARD_JUMP_STEP_WAIT_BLEND;
            }
            state_floats[2] -= 0.2f;
            if (state_floats[2] < -7.0f) {
                state_floats[2] = -7.0f;
            }
            position.z += state_floats[2];
            break;
        case BARBA_RAY_FORWARD_JUMP_STEP_WAIT_BLEND:
            if (!(motion_flags & MOTION_BLENDING)) {
                state_step = BARBA_RAY_FORWARD_JUMP_STEP_JUMP;
            }
            break;
        case BARBA_RAY_FORWARD_JUMP_STEP_JUMP:
            switch (state_ints[0]) {
            case BARBA_RAY_FORWARD_JUMP_PHASE_FALL_BACK:
                if (frame >= 10.5f) {
                    state_ints[0] = BARBA_RAY_FORWARD_JUMP_PHASE_CLOSE_IN;
                    state_floats[3] = FUSED_ADD_MUL(300.0f - position.z, 49.102562f, -state_floats[2]) / 732.1581f;
                    state_ints[2] = 0;
                }
                break;
            case BARBA_RAY_FORWARD_JUMP_PHASE_CLOSE_IN:
                if (frame >= 16.0f) {
                    state_ints[0] = BARBA_RAY_FORWARD_JUMP_PHASE_LEAP;
                    state_floats[0] = (4.0f * (40.0f - position.y)) / 30.76923f;
                    state_floats[1] = (2.0f * state_floats[0]) / 30.76923f;
                    state_ints[2] = 0;
                }
                break;
            case BARBA_RAY_FORWARD_JUMP_PHASE_LEAP:
                if (frame >= 22.0f) {
                    state_ints[0] = BARBA_RAY_FORWARD_JUMP_PHASE_LAND;
                    state_floats[2] *= 0.5f;
                    state_floats[3] = 0.0f;
                }
                break;
            case BARBA_RAY_FORWARD_JUMP_PHASE_LAND:
                if (frame >= 29.0f) {
                    state_ints[0] = BARBA_RAY_FORWARD_JUMP_PHASE_SETTLE;
                }
                break;
            }
            if (requested_action != BARBA_RAY_MOTION_FORWARD) {
                if (is_passing_frame(4.0f) || is_passing_frame(22.0f)) {
                    play_sound_at(0x39905, &sound_origins[0]);
                } else if (is_passing_frame(14.0f)) {
                    play_sound_at(0x39906, &sound_origins[0]);
                }
            }
            switch (state_ints[0]) {
            case BARBA_RAY_FORWARD_JUMP_PHASE_CLOSE_IN:
                state_ints[2]++;
                if (frame >= 13.5f && state_ints[2] >= 2) {
                    Vec v;
                    state_ints[2] = 0;
                    VecCopy(&v, &position);
                    v.x = __fmadds(50.0f, calc_elapsed_scaled(), v.x);
                    v.y = -5.0f;
                    v.z += 180.0f;
                    spawn_splash_particle(&v);
                }
                break;
            case BARBA_RAY_FORWARD_JUMP_PHASE_LEAP:
            case BARBA_RAY_FORWARD_JUMP_PHASE_LAND:
                state_ints[2]++;
                if (state_ints[2] >= 2) {
                    f32 f = frame;
                    if (f >= 21.0f && f <= 26.0f) {
                        Vec v;
                        state_ints[2] = 0;
                        VecCopy(&v, &position);
                        v.x = __fmadds(50.0f, calc_elapsed_scaled(), v.x);
                        v.y = -5.0f;
                        v.z += -20.0f;
                        spawn_splash_particle(&v);
                    }
                }
                break;
            }
            switch (state_ints[0]) {
            case BARBA_RAY_FORWARD_JUMP_PHASE_FALL_BACK:
                state_floats[2] -= 0.2f;
                if (state_floats[2] < -7.0f) {
                    state_floats[2] = -7.0f;
                }
                position.z += state_floats[2];
                break;
            case BARBA_RAY_FORWARD_JUMP_PHASE_CLOSE_IN:
                state_floats[2] += state_floats[3];
                position.z += state_floats[2];
                state_floats[0] = calc_node_height();
                break;
            case BARBA_RAY_FORWARD_JUMP_PHASE_LEAP:
                position.z += state_floats[2];
                body_offset.y += state_floats[0];
                state_floats[0] -= state_floats[1];
                frame -= 0.105000004f;
                break;
            case BARBA_RAY_FORWARD_JUMP_PHASE_LAND:
            case BARBA_RAY_FORWARD_JUMP_PHASE_SETTLE:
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
                    state_step = BARBA_RAY_FORWARD_JUMP_STEP_DONE;
                } else {
                    position.z = state_floats[2] - motion_z.travelled;
                }
                update_wobble_angle();
                break;
            }
            break;
        }
        break;
    case ENEMY_STATE_LEAVE:
        position_slot = 1;
        state_flags &= ~BARBA_RAY_FLAG_HOLD_DEATH;
        break;
    }
}

#pragma fp_contract reset

void TBoss7DeRolLeC::handle_bite_state(u32 event, s32 position_index) {
    TParticleCtrl *p_;
    switch (event) {
    case ENEMY_STATE_ENTER:
        set_requested_action(BARBA_RAY_MOTION_FORWARD);
        clear_all_intangible();
        state_flags |= BARBA_RAY_FLAG_HOLD_DEATH;
        state_flags &= ~BARBA_RAY_FLAG_LOOP_SOUND_CUES;
        position_slot = position_index;
        set_position_index(position_slot);
        state_floats[0] = 0.0f;
        state_floats[3] = 0.0f;
        state_floats[2] = 0.0f;
        state_floats[1] = 0.0f;
        state_floats[4] = -0.2f;
        state_floats[5] = 0.0f;
        state_floats[6] = position.z;
        state_floats[7] = 0.0f;
        state_ints[0] = 0;
        state_step = BARBA_RAY_BITE_STEP_WAIT;
        state_ints[1] = 0;
        state_emitter = NULL;
        state_ints[2] = 0;
        break;
    case ENEMY_STATE_DEBUG_DECIDE: {
        u32 f = debug_pad->pressed_buttons;
        if (f & BUTTON_X) {
            if (position_slot == 0) {
                set_state_and_send(BARBA_RAY_MODE_TENTACLE_ATTACK_AT_0);
            } else {
                set_state_and_send(BARBA_RAY_MODE_TENTACLE_ATTACK_AT_2);
            }
        } else if (f & BUTTON_A) {
            if (position_slot == 0) {
                set_state_and_send(BARBA_RAY_MODE_ROLL_DIVE_AT_0);
            } else {
                set_state_and_send(BARBA_RAY_MODE_ROLL_DIVE_AT_2);
            }
        }
        break;
    }
    case ENEMY_STATE_AI_DECIDE:
        if (requested_action == BARBA_RAY_MOTION_BITE_LLOOP || requested_action == BARBA_RAY_MOTION_BITE_RLOOP) {
            advance_action_sequence();
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        switch (state_step) {
        case BARBA_RAY_BITE_STEP_WAIT:
            state_ints[0]++;
            if (state_ints[0] > 10) {
                state_ints[0] = 0;
                state_step = BARBA_RAY_BITE_STEP_WAIT_BLEND;
                if (position_slot == 0) {
                    set_requested_action(BARBA_RAY_MOTION_R_BITE);
                    state_floats[0] = -1.0f;
                } else {
                    set_requested_action(BARBA_RAY_MOTION_L_BITE);
                    state_floats[0] = 1.0f;
                }
            }
            break;
        case BARBA_RAY_BITE_STEP_WAIT_BLEND:
            if (!(motion_flags & MOTION_BLENDING)) {
                state_step = BARBA_RAY_BITE_STEP_FALL_BACK;
            }
            break;
        case BARBA_RAY_BITE_STEP_FALL_BACK:
            if (frame >= 6.0f) {
                state_step = BARBA_RAY_BITE_STEP_CLOSE_IN;
                state_floats[3] = 0.0f;
                state_floats[1] = position.x;
                state_floats[2] = __fmsubs(100.0f, state_floats[0], state_floats[1]) / 7.0f;
                state_floats[4] = -(state_floats[5] / 7.0f);
                state_floats[6] = position.z;
                state_floats[5] = 0.0f;
            }
            break;
        case BARBA_RAY_BITE_STEP_CLOSE_IN:
            if (frame >= 13.0f) {
                state_step = BARBA_RAY_BITE_STEP_RISE;
                state_floats[3] = 0.0f;
                state_floats[1] = 100.0f * state_floats[0];
                state_floats[2] = __fmsubs(135.0f, state_floats[0], state_floats[1]) / 7.0f;
                state_floats[6] = position.z;
                state_floats[4] = (2.0f * (10.0f - position.z)) / 144.0f;
                state_floats[5] = 0.0f;
            }
            break;
        case BARBA_RAY_BITE_STEP_RISE:
            if (frame >= 20.0f) {
                state_step = BARBA_RAY_BITE_STEP_ROLL;
                state_floats[3] = 0.0f;
                state_floats[1] = 135.0f * state_floats[0];
                state_floats[2] = __fmsubs(100.0f, state_floats[0], state_floats[1]) / 5.0f;
                state_floats[7] = (1280.0f * -state_floats[0]) / 5.0f;
            }
            break;
        case BARBA_RAY_BITE_STEP_ROLL:
            if (frame >= 25.0f) {
                s32 i;
                state_step = BARBA_RAY_BITE_STEP_HOLD;
                TCameraCtrl::set_shake_preset(CAMERA_SHAKE_HEAVY);
                if (position_slot == 0) {
                    TObjBoss7Tunnel::start_sway_negative_x();
                } else {
                    TObjBoss7Tunnel::start_sway_positive_x();
                }
                play_sound_at(0x3A107, &sound_origins[0]);
                new TBoss7LaserImpact(this, &part_points[0]);
                state_flags |= BARBA_RAY_FLAG_BITE_SOUND;
                for (i = 0; i < ARRAY_COUNT(tentacles); i++) {
                    tentacles[i]->raise();
                }
            }
            break;
        case BARBA_RAY_BITE_STEP_HOLD:
            break;
        }
        state_ints[1]++;
        if (state_step != BARBA_RAY_BITE_STEP_WAIT && state_step != BARBA_RAY_BITE_STEP_WAIT_BLEND) {
            if (frame >= 15.0f && frame <= 17.0f && state_ints[1] >= 2) {
                Vec v;
                f32 s;
                state_ints[1] = 0;
                VecCopy(&v, &part_points[0]);
                s = 50.0f * random_ratio();
                v.x = __fnmsubs(state_floats[0], s, v.x);
                v.y = -5.0f;
                v.z += 40.0f;
                spawn_splash_particle(&v);
            }
            if (is_passing_frame(15.0f)) {
                play_sound_at(0x39905, &sound_origins[0]);
            }
            p_ = state_emitter;
            if (p_ == NULL) {
                state_emitter = create_particle_emitter(&position, 353);
                if (state_emitter != NULL) {
                    state_emitter->enable();
                }
            } else if (frame >= 24.0f && frame <= 30.0f) {
                s32 r;
                state_ints[2]++;
                r = state_ints[2] % 4;
                if (r == 0) {
                    state_emitter->set_position(&node_positions[7]);
                } else if (r == 2) {
                    state_emitter->set_position(&node_positions[8]);
                } else {
                    state_emitter->enable();
                }
            } else {
                p_->enable();
            }
        }
        switch (state_step) {
        case BARBA_RAY_BITE_STEP_WAIT:
        case BARBA_RAY_BITE_STEP_WAIT_BLEND:
        case BARBA_RAY_BITE_STEP_FALL_BACK:
            state_floats[5] = state_floats[5] + state_floats[4];
            if (state_floats[5] < -7.0f) {
                state_floats[5] = -7.0f;
            }
            position.z = position.z + state_floats[5];
            break;
        case BARBA_RAY_BITE_STEP_CLOSE_IN: {
            f32 t = frame - 6.0f;
            position.x = __fmadds(state_floats[2], t, state_floats[1]);
            {
                f32 h_ = 0.5f * state_floats[4];
                position.z = __fmadds(t, __fmadds(h_, t, -7.0f), state_floats[6]);
            }
            if (is_passing_frame(8.5f)) {
                play_sound_at(0x39906, &sound_origins[0]);
            }
            break;
        }
        case BARBA_RAY_BITE_STEP_RISE: {
            f32 t = frame - 13.0f;
            position.x = __fmadds(state_floats[2], t, state_floats[1]);
            {
                f32 h_ = 0.5f * state_floats[4];
                position.z = __fmadds(t, h_ * t, state_floats[6]);
            }
            body_offset.y = 28.0f * t;
            if (body_offset.y > 4.0f) {
                body_offset.y = 4.0f;
            }
            break;
        }
        case BARBA_RAY_BITE_STEP_ROLL: {
            f32 t = frame - 20.0f;
            f32 t2;
            f32 d;
            position.x = __fmadds(state_floats[2], t, state_floats[1]);
            t2 = frame - 13.0f;
            {
                f32 h_ = 0.5f * state_floats[4];
                d = t2 * (h_ * t2);
            }
            position.z = state_floats[6] + d;
            rotation.z = state_floats[7] * t;
            break;
        }
        case BARBA_RAY_BITE_STEP_HOLD:
            break;
        }
        break;
    case ENEMY_STATE_LEAVE:
        state_flags &= ~BARBA_RAY_FLAG_HOLD_DEATH;
        if (state_emitter != NULL) {
            state_emitter->queue_destruction();
            state_emitter = NULL;
        }
        break;
    }
}

#pragma pop

void TBoss7DeRolLeC::handle_tentacle_attack_state(u32 event, s32 position_index) {
    s32 ang;
    Vec v;
    s32 ok;
    s32 i;
    s32 j;
    switch (event) {
    case ENEMY_STATE_ENTER:
        clear_all_intangible();
        state_flags &= ~BARBA_RAY_FLAG_HOLD_DEATH;
        state_flags &= ~BARBA_RAY_FLAG_LOOP_SOUND_CUES;
        position_slot = position_index;
        set_swim_direction(position_slot);
        if (position_slot == 0) {
            set_requested_action(BARBA_RAY_MOTION_BITE_RLOOP);
        } else {
            set_requested_action(BARBA_RAY_MOTION_BITE_LLOOP);
        }
        state_step = BARBA_RAY_TENTACLE_ATTACK_STEP_WAIT;
        state_ints[0] = 0;
        state_ints[1] = 0;
        state_ints[2] = 180;
        state_ints[3] = 120;
        break;
    case ENEMY_STATE_DEBUG_DECIDE:
        if (state_step == BARBA_RAY_TENTACLE_ATTACK_STEP_DONE) {
            if (position_slot == 0) {
                set_state_and_send(BARBA_RAY_MODE_ROLL_DIVE_AT_0);
            } else {
                set_state_and_send(BARBA_RAY_MODE_ROLL_DIVE_AT_2);
            }
        }
        break;
    case ENEMY_STATE_AI_DECIDE:
        if (state_step == BARBA_RAY_TENTACLE_ATTACK_STEP_DONE) {
            advance_action_sequence();
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        switch (state_step) {
        case BARBA_RAY_TENTACLE_ATTACK_STEP_WAIT:
            state_ints[0]++;
            if (state_ints[0] > 40) {
                state_step = BARBA_RAY_TENTACLE_ATTACK_STEP_ATTACK;
                state_ints[0] = 0;
                state_ints[1] = 0;
            }
            break;
        case BARBA_RAY_TENTACLE_ATTACK_STEP_ATTACK:
            state_ints[0]++;
            if (state_ints[0] >= state_ints[2]) {
                state_ints[0] = 0;
                if (enemy_has_live_target() != 0) {
                    VecCopy(&v, &current_target->position);
                } else {
                    f32 r = 120.0f * random_ratio();
                    ang = get_random_scaled();
                    v.x = r * sin_table_lookup(ang);
                    v.y = -1.85f;
                    v.z = r * cos_table_lookup(ang);
                    TObjBoss2Tunnel::adjust_to_ground(&v, &v);
                }
                tentacles[state_ints[1]]->start_attack_at_position(&v, state_ints[3]);
                state_ints[1]++;
                if (state_ints[1] >= ARRAY_COUNT(tentacles)) {
                    state_ints[0] = 0;
                    state_step = BARBA_RAY_TENTACLE_ATTACK_STEP_WAIT_REST;
                }
            }
            break;
        case BARBA_RAY_TENTACLE_ATTACK_STEP_WAIT_REST:
            ok = 1;
            state_ints[0]++;
            for (i = 0; i < ARRAY_COUNT(tentacles); i++) {
                if (!tentacles[i]->is_attack_finished()) {
                    ok = 0;
                    break;
                }
            }
            if (ok != 0 || state_ints[0] > 600) {
                state_step = BARBA_RAY_TENTACLE_ATTACK_STEP_DONE;
            }
            break;
        }
        break;
    case ENEMY_STATE_SEND_REQUEST:
        pick_random_target();
        break;
    case ENEMY_STATE_LEAVE:
        for (j = 0; j < ARRAY_COUNT(tentacles); j++) {
            tentacles[j]->drop_back();
        }
        break;
    }
}

#pragma push
#pragma opt_common_subs off

void TBoss7DeRolLeC::handle_roll_dive_state(u32 event, s32 position_index) {
    switch (event) {
    case ENEMY_STATE_ENTER:
        for (s32 i = 0; i < ARRAY_COUNT(tentacles); i++) {
            tentacles[i]->drop_back();
        }
        clear_all_intangible();
        state_flags |= BARBA_RAY_FLAG_HOLD_DEATH;
        state_flags &= ~BARBA_RAY_FLAG_LOOP_SOUND_CUES;
        position_slot = position_index;
        set_swim_direction(position_slot);
        if (position_slot == 0) {
            state_floats[1] = -1.0f;
            set_requested_action(BARBA_RAY_MOTION_BITE_RLOOP);
        } else {
            state_floats[1] = 1.0f;
            set_requested_action(BARBA_RAY_MOTION_BITE_LLOOP);
        }
        state_step = BARBA_RAY_ROLL_DIVE_STEP_SINK;
        state_ints[0] = 0;
        state_floats[0] = 0.0f;
        state_floats[3] = -1.0f;
        state_floats[2] = 0.0f;
        state_ints[4] = 1280;
        TObjBoss7Tunnel::stop_sway();
        state_flags &= ~BARBA_RAY_FLAG_BITE_SOUND;
        break;
    case ENEMY_STATE_DEBUG_DECIDE:
        if (state_step == BARBA_RAY_ROLL_DIVE_STEP_DONE) {
            set_state_and_send(BARBA_RAY_MODE_DEBUG_PAD_INPUT);
        }
        break;
    case ENEMY_STATE_AI_DECIDE:
        if (state_step == BARBA_RAY_ROLL_DIVE_STEP_DONE) {
            advance_action_sequence();
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        switch (state_step) {
        case BARBA_RAY_ROLL_DIVE_STEP_SINK:
            state_floats[2] += 0.2f;
            position.z -= state_floats[2];
            state_floats[0] += 0.08f;
            position.x = __fmadds(state_floats[0], state_floats[1], position.x);
            state_floats[3] += 0.1f;
            body_offset.y -= state_floats[3];
            state_ints[4] += 256.0f;
            if (state_ints[4] >= 16384.0f) {
                state_ints[4] = 0x4000;
            }
            rotation.z = state_ints[4] * -state_floats[1];
            if (state_ints[0] == 0 && state_ints[4] >= 0x2200) {
                state_ints[0] = 1;
                play_sound_at(0x39906, &sound_origins[0]);
            }
            if (body_offset.y < -137.0f) {
                state_step = BARBA_RAY_ROLL_DIVE_STEP_RISE;
                set_position_index(position_slot);
                body_offset.y = -137.0f;
                set_requested_action(BARBA_RAY_MOTION_FORWARD);
                state_floats[3] = 0.0f;
                state_flags &= ~BARBA_RAY_FLAG_HOLD_DEATH;
                state_flags |= BARBA_RAY_FLAG_LOOP_SOUND_CUES;
            }
            break;
        case BARBA_RAY_ROLL_DIVE_STEP_RISE:
            body_offset.y += 2.0f;
            if (body_offset.y >= 0.0f) {
                body_offset.y = 0.0f;
                state_step = BARBA_RAY_ROLL_DIVE_STEP_DONE;
            }
            break;
        }
        break;
    case ENEMY_STATE_LEAVE:
        state_flags &= ~BARBA_RAY_FLAG_HOLD_DEATH;
        break;
    case 1:
    case ENEMY_STATE_DECIDE:
    case ENEMY_STATE_SEND_REQUEST:
    case ENEMY_STATE_RECEIVE_REQUEST:
    case ENEMY_STATE_OWNER_UPDATE:
        break;
    }
}

#pragma pop

void TBoss7DeRolLeC::handle_photon_pad_spawn_state(u32 event, s32 position_index) {
    s32 joint;
    switch (event) {
    case ENEMY_STATE_ENTER:
        set_requested_action(BARBA_RAY_MOTION_BEAM02);
        clear_all_intangible();
        state_flags &= ~BARBA_RAY_FLAG_HOLD_DEATH;
        state_flags &= ~BARBA_RAY_FLAG_LOOP_SOUND_CUES;
        position_slot = position_index;
        set_position_index(position_slot);
        state_step = 0;
        state_ints[0] = BARBA_RAY_PHOTON_PAD_SPAWN_STEP_WAIT_BLEND;
        state_floats[0] = -1000.0f;
        photon_pad_level++;
        if (photon_pad_level >= 3) {
            photon_pad_level = 0;
        }
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
        if (test_motion_held()) {
            set_state_and_send(BARBA_RAY_MODE_DEBUG_PAD_INPUT);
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
        case BARBA_RAY_PHOTON_PAD_SPAWN_STEP_WAIT_BLEND:
            if (!(motion_flags & MOTION_BLENDING)) {
                spawn_photon_pad(state_step, photon_pad_level);
                state_ints[0] = BARBA_RAY_PHOTON_PAD_SPAWN_STEP_SPAWN;
                return;
            }
            break;
        case BARBA_RAY_PHOTON_PAD_SPAWN_STEP_SPAWN:
            joint = state_step;
            if (joint_positions[joint].y < joint_positions[joint + 1].y) {
                state_step = joint + 1;
                if ((f32)state_step >= 4.0f) {
                    state_ints[0] = BARBA_RAY_PHOTON_PAD_SPAWN_STEP_DONE;
                }
                spawn_photon_pad(state_step, photon_pad_level);
            }
            break;
        }
        break;
    }
}

void TBoss7DeRolLeC::handle_ceiling_attack_state(u32 event) {
    Vec v;
    f32 f;

    switch (event) {
    case ENEMY_STATE_ENTER:
        state_flags &= ~BARBA_RAY_FLAG_HOLD_DEATH;
        state_flags |= BARBA_RAY_FLAG_LOOP_SOUND_CUES;
        clear_all_intangible();
        set_requested_action(BARBA_RAY_MOTION_BEAM_A);
        position_slot = 3;
        set_position_index(position_slot);
        state_step = 0;
        laser_shot_count = 0;
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
        if (requested_action == BARBA_RAY_MOTION_BEAMWAIT) {
            set_state_and_send(BARBA_RAY_MODE_LASER_ATTACK);
        }
        return;
    case ENEMY_STATE_AI_DECIDE:
        if (requested_action == BARBA_RAY_MOTION_BEAMWAIT) {
            advance_action_sequence();
            return;
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        state_step++;
        f = frame;
        if ((f >= 10.0f) && (f <= 14.0f) && ((f32)state_step >= 3.0f)) {
            state_step = 0;
            VecCopy(&v, &position);
            v.x = __fmadds(30.0f, calc_elapsed_scaled(), v.x);
            v.y = -5.0f;
            v.z += 80.0f;
            spawn_splash_particle(&v);
        }
        if (is_passing_frame(10.0f)) {
            play_sound_at(0x39905, &sound_origins[0]);
        }
        break;
    }
}

void TBoss7DeRolLeC::handle_laser_attack_state(u32 event) {
    Vec from;
    CsnHit *hit;
    Vec *aim = &state_vectors[0];
    Vec *beam_end;
    switch (event) {
    case ENEMY_STATE_ENTER:
        state_flags &= ~BARBA_RAY_FLAG_HOLD_DEATH;
        state_flags |= BARBA_RAY_FLAG_LOOP_SOUND_CUES;
        clear_all_intangible();
        set_requested_action(BARBA_RAY_MOTION_BEAMWAIT);
        position_slot = 3;
        set_position_index(position_slot);
        fill_value_array(attack_history);
        state_step = BARBA_RAY_LASER_ATTACK_STEP_WAIT;
        state_ints[0] = 0;
        state_ints[1] = 0;
        state_ints[4] = 0;
        state_floats[1] = 0.0f;
        aim->x = 0.0f;
        aim->y = 0.0f;
        aim->z = 0.0f;
        state_emitter = NULL;
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
        if (state_step == BARBA_RAY_LASER_ATTACK_STEP_DONE) {
            if (laser_shot_count >= 4) {
                set_state_and_send(BARBA_RAY_MODE_SURFACE);
            } else {
                set_state_and_send(BARBA_RAY_MODE_LASER_ATTACK);
            }
        }
        break;
    case ENEMY_STATE_AI_DECIDE:
        if (state_step == BARBA_RAY_LASER_ATTACK_STEP_DONE) {
            advance_action_sequence();
            return;
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        splash_joint = 6;
        switch (state_step) {
        case BARBA_RAY_LASER_ATTACK_STEP_WAIT:
            state_ints[0]++;
            if (state_ints[0] >= 20) {
                state_ints[0] = 0;
                state_step = BARBA_RAY_LASER_ATTACK_STEP_CHARGE;
                fill_value_array(attack_history);
                set_requested_action(BARBA_RAY_MOTION_BEAM_B);
                if (enemy_check_target_valid() != 0) {
                    VecCopy(aim, &current_target->position);
                } else {
                    aim->x = 0.0f;
                    aim->y = 0.0f;
                    aim->z = 0.0f;
                }
                if (laser_ptcl != NULL) {
                    laser_ptcl->queue_destruction();
                }
                laser_ptcl = new TBoss7LaserPtcl(this, &part_points[0], aim);
                calc_offset_position();
                turn_on_laser_light();
                play_sound_at(0x39E0F, &sound_origins[0]);
                return;
            }
            break;
        case BARBA_RAY_LASER_ATTACK_STEP_CHARGE:
            if (laser_ptcl != NULL) {
                laser_ptcl->calc_position((u8 *)&part_points[0], (u8 *)&part_points[1]);
            }
            if (12.0f < frame && laser_ptcl != NULL) {
                laser_ptcl->destroy_particles();
            }
            calc_offset_position();
            if (13.0f <= frame) {
                frame = 13.0f;
                state_step = BARBA_RAY_LASER_ATTACK_STEP_FIRE;
                if (laser_ptcl != NULL) {
                    laser_ptcl->init_laser();
                }
                play_sound_at(0x3A310, &sound_origins[0]);
                return;
            }
            break;
        case BARBA_RAY_LASER_ATTACK_STEP_FIRE:
            beam_end = &state_vectors[1];
            frame = 13.0f;
            if (laser_ptcl != NULL) {
                laser_ptcl->calc_position((u8 *)&part_points[0], (u8 *)&part_points[1]);
                laser_ptcl->calc_world_position(beam_end);
                calc_laser_ray_hit_point(laser_ptcl, &from);
            }
            hit = csnVector(&from, beam_end, 0x16EF);
            if (hit != NULL) {
                VecCopy(beam_end, &hit->contact->point);
                if (hit_trail == NULL) {
                    hit_trail = new TBoss7DeRolLeCLaserTrail(this, 6, 520);
                } else {
                    hit_trail->push_ring_point(beam_end);
                }
                if (hit_trail_long == NULL) {
                    hit_trail_long = new TBoss7DeRolLeCLaserTrail(this, 15, 521);
                } else {
                    hit_trail_long->push_ring_point(beam_end);
                }
            }
            {
                DragonAttackParams params = boss7_laser_particle_params;
                params.attack.power = boss_params->laser_power;
                TObjEneDD::setup_instance(this, beam_end, &params, attack_history);
            }
            if (laser_ptcl != NULL) {
                if (laser_ptcl->is_state_2()) {
                    state_step = BARBA_RAY_LASER_ATTACK_STEP_RECOVER;
                    return;
                }
            } else {
                state_step = BARBA_RAY_LASER_ATTACK_STEP_RECOVER;
                return;
            }
            break;
        case BARBA_RAY_LASER_ATTACK_STEP_RECOVER:
            if (test_motion_held()) {
                state_step = BARBA_RAY_LASER_ATTACK_STEP_DONE;
                return;
            }
            break;
        }
        break;
    case ENEMY_STATE_SEND_REQUEST:
        pick_random_target();
        return;
    case ENEMY_STATE_LEAVE:
        laser_shot_count++;
        turn_off_laser_light();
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
        if (laser_ptcl != NULL) {
            laser_ptcl->queue_destruction();
            laser_ptcl = NULL;
        }
        break;
    }
}

void TBoss7DeRolLeC::handle_surface_state(u32 event, s32) {
    switch (event) {
    case ENEMY_STATE_ENTER:
        state_flags &= ~BARBA_RAY_FLAG_HOLD_DEATH;
        state_flags |= BARBA_RAY_FLAG_LOOP_SOUND_CUES;
        set_requested_action(BARBA_RAY_MOTION_BEAM_C);
        clear_all_intangible();
        position_slot = 3;
        set_position_index(position_slot);
        break;
    case ENEMY_STATE_DEBUG_DECIDE:
        if (requested_action == BARBA_RAY_MOTION_FORWARD) {
            set_state_and_send(BARBA_RAY_MODE_DEBUG_PAD_INPUT);
            break;
        }
    default:
        break;
    case ENEMY_STATE_AI_DECIDE:
        if (requested_action == BARBA_RAY_MOTION_FORWARD) {
            advance_action_sequence();
            break;
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (is_passing_frame(8.0f)) {
            play_sound_at(0x39906, &sound_origins[0]);
        }
        break;
    }
}

void TBoss7DeRolLeC::handle_deep_sink_state(u32 event) {
    switch (event) {
    case ENEMY_STATE_ENTER:
        state_flags |= BARBA_RAY_FLAG_HOLD_DEATH;
        state_flags &= ~BARBA_RAY_FLAG_LOOP_SOUND_CUES;
        set_all_intangible();
        rotation.x = 0;
        body_offset.y = 0.0f;
        return;
    case ENEMY_STATE_AI_DECIDE:
        if (requested_action == BARBA_RAY_MOTION_FORWARD) {
            advance_action_sequence();
        }
        return;
    case ENEMY_STATE_OWNER_UPDATE:
        if (body_offset.y < -200.0f) {
            set_state_and_send(BARBA_RAY_MODE_DEATH);
        }
        return;
    case ENEMY_STATE_UPDATE:
        body_offset.y -= 2.0f;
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
    }
}

void TBoss7DeRolLeC::handle_death_state(u32 event) {
    CameraPlayback cam;
    s32 i;
    switch (event) {
    case ENEMY_STATE_ENTER:
        state_flags &= ~(BARBA_RAY_FLAG_LOOP_SOUND_CUES | BARBA_RAY_FLAG_BITE_SOUND);
        state_flags |= BARBA_RAY_FLAG_HOLD_DEATH;
        set_all_intangible();
        set_requested_action(BARBA_RAY_MOTION_ED);
        position_slot = 3;
        set_position_index(position_slot);
        rotation.x = 0;
        body_offset.y = 0.0f;
        state_step = BARBA_RAY_DEATH_STEP_WAIT_CAMERA;
        state_ints[0] = 0;
        state_ints[4] = 0;
        body_hp = 0;
        for (i = 0; i < ARRAY_COUNT(tentacles); i++) {
            tentacles[i]->speed_up_sway();
        }
        if (crawfish_parent != NULL) {
            crawfish_parent->queue_destruction_for_each_node();
        }
        TObjBoss7Tunnel::stop_sway();
        TWindowCtrl::suppress_all_slots();
        {
            cam.index = 0;
            cam.bank = 2;
            cam.flags = 0;
            cam.frame = 0.0f;
            cam.frame_step = 0.7f;
            activate_camera_mode(CAMERA_MODE_SCRIPTED);
            cam.play(ANGLE_DEGREES(40));
        }
        break;
    case ENEMY_STATE_DEBUG_DECIDE:
        if (debug_pad->pressed_buttons & BUTTON_X) {
            actorFlags &= ~ACTOR_FLAG_DEAD;
            clear_all_intangible();
            set_state_and_send(BARBA_RAY_MODE_DEBUG_PAD_INPUT);
        }
        break;
    case ENEMY_STATE_AI_DECIDE:
        if (state_step == BARBA_RAY_DEATH_STEP_DONE) {
            set_state_and_send(BARBA_RAY_MODE_DESPAWN);
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (get_scripted_camera_playback()->flags & CameraPlayback::FLAG_DONE) {
            state_step = BARBA_RAY_DEATH_STEP_DONE;
            TWindowCtrl::unsuppress_all_slots();
            restore_player_cameras();
        }
        if (is_passing_frame(85.0f)) {
            Vec v = boss7_derolle_c_death_effect_point;
            create_timed_particle_emitter_with_flags(&v, 524, 0, 160, PARTICLE_FLAG_ANY_DISTANCE);
            play_sound_effect(0x39614, NULL, 0, 0);
        }
        if (is_passing_frame(20.0f)) {
            destroy_child();
            aimed_emitter =
                spawn_continuous_particle_effect_with_flags(&emitter_points[0], 527, PARTICLE_FLAG_ANY_DISTANCE);
        }
        if (is_passing_frame(123.0f)) {
            destroy_child();
        }
        update_attached_orientation();
        break;
    case ENEMY_STATE_LEAVE: {
        Vec saved;
        VecCopy(&saved, &position);
        position.x = 0.0f;
        position.y = 12.0f;
        position.z = -90.0f;
        update_prev_position();
        for (i = 0; i != ARRAY_COUNT(joints); i++) {
            assign_slots_from_list(joints[i]);
        }
        refresh_and_send_entity_flags();
        set_story_flag_or_send_quest_flag(STORY_FLAG_BARBA_RAY_DEFEATED);
        VecCopy(&position, &saved);
        update_prev_position();
        actorFlags = ENEMY_STATE_BOSS_DEFEATED;
        sync_enemy_state(0);
        TWindowCtrl::unsuppress_all_slots();
        restore_player_cameras();
        break;
    }
    }
}

void TBoss7DeRolLeC::handle_despawn_state(u32 event) {
    switch (event) {
    case ENEMY_STATE_ENTER:
        set_requested_action(BARBA_RAY_MOTION_ED);
        set_all_intangible();
        state_flags |= BARBA_RAY_FLAG_HOLD_DEATH;
        state_flags &= ~BARBA_RAY_FLAG_LOOP_SOUND_CUES;
        TObjBoss7Tunnel::request_phase_1();
        return;
    case ENEMY_STATE_UPDATE:
        queue_destruction();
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
    }
}

void TBoss7DeRolLeC::handle_crawfish_spawn_state(u32 event, s32 variant) {
    s32 index;
    switch (event) {
    case ENEMY_STATE_ENTER:
        state_ints[0] = 9;
        state_step = 0;
        state_ints[1] = 0;
        set_requested_action(BARBA_RAY_MOTION_FORWARD);
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        index = state_step;
        if (index < state_ints[0]) {
            if (state_ints[1] <= 0) {
                state_step = index + 1;
                try_spawn_pattern_crawfish(variant, index);
                state_ints[1] = 5;
            } else {
                state_ints[1]--;
            }
            return;
        }
        advance_action_sequence();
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
    }
}

void TBoss7DeRolLeC::handle_crawfish_drain_state(u32 event) {
    switch (event) {
    case ENEMY_STATE_ENTER:
        state_step = play_mode;
        play_mode = MOTION_MODE_LOOP;
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (crawfish_parent->get_node_count() == 0) {
            advance_action_sequence();
        }
        return;
    case ENEMY_STATE_LEAVE:
        play_mode = state_step;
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
    case ENEMY_STATE_OWNER_UPDATE:
        return;
    case ENEMY_STATE_AI_DECIDE:
        return;
    }
}

void TBoss7DeRolLeC::handle_wait_state(u32 event) {
    switch (event) {
    case ENEMY_STATE_ENTER:
        state_step = boss7_derolle_c_difficulty_actions[game_difficulty_selection][action_index].param * 30;
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (state_step-- == 0) {
            advance_action_sequence();
        }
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
    }
}

void TBoss7DeRolLeC::handle_tentacle_volley_state(u32 event, s32 position_index) {
    Vec v;
    f32 scale;
    s32 r;
    s32 ok;
    s32 j;
    s32 i;
    s32 k;
    switch (event) {
    case ENEMY_STATE_ENTER:
        clear_all_intangible();
        state_flags &= ~BARBA_RAY_FLAG_HOLD_DEATH;
        state_flags &= ~BARBA_RAY_FLAG_LOOP_SOUND_CUES;
        position_slot = position_index;
        set_swim_direction(position_slot);
        if (position_slot == 0) {
            set_requested_action(BARBA_RAY_MOTION_BITE_RLOOP);
        } else {
            set_requested_action(BARBA_RAY_MOTION_BITE_LLOOP);
        }
        state_step = BARBA_RAY_TENTACLE_VOLLEY_STEP_WAIT;
        state_ints[0] = 0;
        state_ints[1] = 0;
        state_ints[2] = 180;
        state_ints[3] = 120;
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
        if (state_step == BARBA_RAY_TENTACLE_VOLLEY_STEP_DONE) {
            if (position_slot == 0) {
                set_state_and_send(BARBA_RAY_MODE_ROLL_DIVE_AT_0);
            } else {
                set_state_and_send(BARBA_RAY_MODE_ROLL_DIVE_AT_2);
            }
        }
        return;
    case ENEMY_STATE_AI_DECIDE:
        if (state_step == BARBA_RAY_TENTACLE_VOLLEY_STEP_DONE) {
            advance_action_sequence();
        }
        return;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        switch (state_step) {
        case BARBA_RAY_TENTACLE_VOLLEY_STEP_WAIT:
            state_ints[0]++;
            if (state_ints[0] >
                boss7_derolle_c_difficulty_actions[game_difficulty_selection][action_index].param * 30) {
                state_step = BARBA_RAY_TENTACLE_VOLLEY_STEP_ATTACK;
                state_ints[0] = 0;
                state_ints[1] = 0;
            }
            break;
        case BARBA_RAY_TENTACLE_VOLLEY_STEP_ATTACK:
            state_ints[0]++;
            if (state_ints[0] >= state_ints[2]) {
                if (state_ints[1] == 0) {
                    state_ints[0] = 0;
                    if (enemy_has_live_target() != 0) {
                        VecCopy(&v, &current_target->position);
                    } else {
                        scale = 120.0f * random_ratio();
                        r = get_random_scaled();
                        v.x = scale * sin_table_lookup(r);
                        v.y = -1.85f;
                        v.z = scale * cos_table_lookup(r);
                        TObjBoss2Tunnel::adjust_to_ground(&v, &v);
                    }
                    for (j = 0; j != ARRAY_COUNT(tentacles); j++) {
                        tentacles[j]->start_attack_at_position(&v, state_ints[3]);
                    }
                    state_ints[1] = 1;
                    state_ints[0] = 0;
                } else {
                    state_step = BARBA_RAY_TENTACLE_VOLLEY_STEP_WAIT_REST;
                }
            }
            break;
        case BARBA_RAY_TENTACLE_VOLLEY_STEP_WAIT_REST:
            ok = 1;
            state_ints[0]++;
            for (i = 0; i < ARRAY_COUNT(tentacles); i++) {
                if (!tentacles[i]->is_attack_finished()) {
                    ok = 0;
                    break;
                }
            }
            if (ok != 0 || state_ints[0] > 600) {
                state_step = BARBA_RAY_TENTACLE_VOLLEY_STEP_DONE;
            }
            break;
        }
        return;
    case ENEMY_STATE_SEND_REQUEST:
        pick_random_target();
        return;
    case ENEMY_STATE_LEAVE:
        for (k = 0; k < ARRAY_COUNT(tentacles); k++) {
            tentacles[k]->drop_back();
        }
        return;
    case 1:
    case ENEMY_STATE_DECIDE:
    case ENEMY_STATE_RECEIVE_REQUEST:
    case ENEMY_STATE_OWNER_UPDATE:
        return;
    }
}

void TBoss7DeRolLeC::handle_retract_tentacles_state(u32 event) {
    switch (event) {
    case ENEMY_STATE_UPDATE:
        advance_animation();
        retract_all_tentacles();
        advance_action_sequence();
        return;
    case 1:
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
        return;
    case ENEMY_STATE_DECIDE:
        return;
    case ENEMY_STATE_ENTER:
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

void TBoss7DeRolLeC::handle_extend_tentacles_state(u32 event) {
    switch (event) {
    case ENEMY_STATE_UPDATE:
        advance_animation();
        extend_all_tentacles();
        advance_action_sequence();
        return;
    case 1:
        return;
    case ENEMY_STATE_DEBUG_DECIDE:
        return;
    case ENEMY_STATE_DECIDE:
        return;
    case ENEMY_STATE_ENTER:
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

void TBoss7DeRolLeC::handle_tentacle_needle_barrage_state(u32 event) {
    TObjPlayer *player;
    void *o;
    u16 id;
    u16 n;
    switch (event) {
    case ENEMY_STATE_ENTER:
        set_requested_action(BARBA_RAY_MOTION_FORWARD);
        set_position_index(9);
        state_step = 20;
        state_ints[0] = 12;
        id = 0;
        n = 0;
        while (n != 4) {
            if (get_player_by_client_id(id = (id + 1) & 3) != NULL) {
                needle_targets[n++] = id;
            }
        }
        break;
    case ENEMY_STATE_AI_DECIDE:
        if (state_ints[0] == 0) {
            advance_action_sequence();
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (state_ints[0] > 0) {
            if (state_step == 0) {
                state_step = 20;
                state_ints[0]--;
                player = get_player_by_client_id(needle_targets[state_ints[0] & 3]);
                if (player != NULL) {
                    new TBoss7TentacleNeedle(this, &player->position);
                }
            } else {
                state_step--;
            }
        }
        break;
    case ENEMY_STATE_SEND_REQUEST:
        pick_random_target();
        break;
    }
}

#pragma pop

void TBoss7DeRolLeC::record_node_transforms(NJS_OBJECT *) {
    Vec emitter_point;
    Vec aim_point;
    Vec body_point;
    if (boss7_derolle_c_node_index == 95) {
        emitter_point.x = 0.0f;
        emitter_point.y = 0.0f;
        emitter_point.z = 0.0f;
        transform_point_by_current_matrix(&emitter_point.x, boss7_derolle_c_emitter_points);
    }
    if (boss7_derolle_c_node_index == 113) {
        aim_point.x = 0.0f;
        aim_point.y = 0.0f;
        aim_point.z = 0.0f;
        transform_point_by_current_matrix(&aim_point.x, boss7_derolle_c_emitter_points + 1);
    }
    if (boss7_derolle_c_node_index == boss7_derolle_c_body_point_node_ids[boss7_derolle_c_body_point_index]) {
        body_point.x = 0.0f;
        body_point.y = 0.0f;
        body_point.z = 0.0f;
        transform_point_by_current_matrix(&body_point.x, boss7_derolle_c_body_point_cursor);
        boss7_derolle_c_body_point_index += 1;
        boss7_derolle_c_body_point_cursor++;
    }
    if (boss7_derolle_c_node_index == 51) {
        push_matrix();
        matrix_mult_vec_array(NULL, boss7_derolle_c_part_transform_template, boss7_derolle_c_part_points, 4);
        pop_matrix();
        subtract_vector(boss7_derolle_c_part_points + 1, boss7_derolle_c_part_points);
    }
    if ((boss7_derolle_c_draw_state_flags & BARBA_RAY_FLAG_BODY_BREAKUP_REQUESTED) &&
        (boss7_derolle_c_node_index >= 77) && (boss7_derolle_c_node_index <= 88)) {
        push_matrix();
        get_current_matrix(boss7_derolle_c_node_matrix_cursor);
        pop_matrix();
        boss7_derolle_c_node_matrix_cursor++;
    }
    if ((boss7_derolle_c_node_index >= 29) && (boss7_derolle_c_node_index <= 32)) {
        push_matrix();
        get_current_matrix(boss7_derolle_c_tentacle_matrix_cursor);
        pop_matrix();
        boss7_derolle_c_tentacle_matrix_cursor++;
    }
    boss7_derolle_c_node_index += 1;
}

void TBoss7DeRolLeC::reset_node_transforms() {
    boss7_derolle_c_node_index = 0;
    boss7_derolle_c_draw_state_flags = this->state_flags;
    boss7_derolle_c_body_point_index = 0;
    boss7_derolle_c_body_point_cursor = node_positions;
    boss7_derolle_c_tentacle_matrix_cursor = tentacle_matrices;
    boss7_derolle_c_node_matrix_cursor = node_matrices;
    boss7_derolle_c_part_points = part_points;
    boss7_derolle_c_emitter_points = &emitter_points[0];
}

void TBoss7DeRolLeC::render() {
    TBoss7Joint **joint;
    s32 i;
    if (!((s32)main_task.get_task_flags() & 0x20) || !(position.y < -35.0f)) {
        joint = joints;
        i = 0;
        do {
            if ((*joint)->is_part_active() != 0U) {
                hide_joint_polygons(i);
            }
            i += 1;
            joint++;
        } while (i != ARRAY_COUNT(joints));
        saved_model_render_flags = model_render_flags;
        saved_chunk_polygon_flags_and_mask = chunk_polygon_flags_and_mask;
        saved_chunk_polygon_flags_or_mask = chunk_polygon_flags_or_mask;
        copy_argb(&saved_model_draw_color, &model_material_color);
        TObjEneDD::enable_model_depth_write();
        begin_effect_render();
        push_matrix();
        if (this->node_recorder != 0) {
            if (this->state_flags & BARBA_RAY_FLAG_BODY_BREAKUP_SPAWNED) {
                boss7_derolle_c_hideable_node->child = &boss7_derolle_light_pool[0];
            } else {
                boss7_derolle_c_hideable_node->child = boss7_derolle_c_hideable_node_child;
            }
            TBoss7DeRolLeC::set_archive_textures();
            this->node_recorder->draw_recorded_pose();
        }
        pop_matrix();
        end_effect_render();
        copy_argb(&model_material_color, &saved_model_draw_color);
        chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
        chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
        model_render_flags = saved_model_render_flags;
        restore_joint_polygons();
        this->part_group.render_nodes();
    }
}

void TBoss7DeRolLeC::set_archive_textures() {
    set_texture_list(get_bml_texlist(boss7_derolle_c_bml_resource, 0));
}

NJS_TEXLIST *TBoss7DeRolLeC::get_archive_textures() {
    return get_bml_texlist(boss7_derolle_c_bml_resource, 0);
}

NJS_OBJECT *TBoss7DeRolLeC::get_archive_model(s32 index) {
    return get_bml_model(boss7_derolle_c_bml_resource, index);
}

NJS_MOTION *get_boss7_motion(s32 kind) {
    return get_bml_motion(boss7_derolle_c_bml_resource, kind);
}

void TBoss7DeRolLeC::restore_joint_polygons() {
    NJS_OBJECT *model;
    s32 i;
    NJS_OBJECT *node;
    model = get_archive_model(0);
    for (i = 0; i != ARRAY_COUNT(boss7_derolle_c_joint_node_ids); i++) {
        node = find_model_node(model, boss7_derolle_c_joint_node_ids[i]);
        node->chunk_model->polygon_list = joint_polygons[i];
        node = find_model_node(model, boss7_derolle_c_shell_node_ids[i]);
        node->chunk_model->polygon_list = shell_polygons[i];
    }
}

void TBoss7DeRolLeC::hide_joint_polygons(s32 joint) {
    NJS_OBJECT *node;
    if (joint >= 0 && joint < ARRAY_COUNT(boss7_derolle_c_joint_node_ids)) {
        node = find_model_node(get_archive_model(0), boss7_derolle_c_joint_node_ids[joint]);
        if (node != NULL) {
            node->chunk_model->polygon_list = NULL;
        }
        node = find_model_node(get_archive_model(0), boss7_derolle_c_shell_node_ids[joint]);
        if (node != NULL) {
            node->chunk_model->polygon_list = NULL;
        }
    }
}

void TBoss7DeRolLeC::save_joint_polygons() {
    NJS_OBJECT *model;
    s32 i;
    model = get_archive_model(0);
    for (i = 0; i != ARRAY_COUNT(joint_polygons); i++) {
        joint_polygons[i] = find_model_node(model, boss7_derolle_c_joint_node_ids[i])->chunk_model->polygon_list;
        shell_polygons[i] = find_model_node(model, boss7_derolle_c_shell_node_ids[i])->chunk_model->polygon_list;
    }
}

#pragma push
#pragma inline_depth(4)
#pragma opt_propagation off
#pragma opt_lifetimes off

void TBoss7DeRolLeC::spawn_crawfish_child(s16 slot, const Vec *position, Angle3 *angle, s32 flags) {
    EnemyPlacement set;
    u16 id;
    TObject *child;
    if (crawfish_parent != NULL && slot > 0) {
        u16 base_id = this->get_entity_id();
        CrawfishSlotOffset offset;
        offset.value = slot;
        add_crawfish_slot_base(offset);
        id = offset.value + base_id;
        for (child = crawfish_parent->m_down; child != NULL; child = child->m_next) {
            if (id == ((TObjBase *)child)->get_entity_id()) {
                return;
            }
        }
        set.enemy_index = set_index + offset.value;
        set.child_count = 1;
        set.pad_04 = 0;
        set.id = id;
        set.room = room;
        set.wave = 0;
        set.pad_0c[0] = 0;
        set.pad_0c[1] = 0;
        VecCopy(&set.position, position);
        copy_xyz(&set.rotation, angle);
        if (flags & 1) {
            set.parameters[0] = 0.0f;
        } else {
            set.parameters[0] = 1.0f;
        }
        set.parameters[1] = 0.0f;
        set.parameters[2] = 0.0f;
        set.parameters[3] = 0.0f;
        set.parameters[4] = 0.0f;
        set.variant = 0;
        set.state = 0;
        new TBoss7Crawfish((TObject *)crawfish_parent, &set);
    }
}

#pragma pop

s16 TBoss7DeRolLeC::find_free_crawfish_slot() {
    u8 used[36];
    u16 base;
    TObject *child;
    s16 i;
    memset(used, 0, sizeof(used));
    base = this->get_entity_id() + 11;
    for (child = crawfish_parent->m_down; child != NULL; child = child->m_next) {
        used[((TObjBase *)child)->get_entity_id() - base] = 1;
    }
    for (i = ARRAY_COUNT(used) - 1; i >= 0; i--) {
        if (used[i] == 0) {
            return i;
        }
    }
    return -1;
}

// Spawns the crawfish of step `index` of the boss's current spawn pattern when
// the difficulty's table asks for one (2 = the other kind, flag bit 0 clear).
void TBoss7DeRolLeC::try_spawn_pattern_crawfish(s32 variant, s32 index) {
    s32 kind =
        boss7_derolle_c_crawfish_patterns[boss7_derolle_c_difficulty_actions[game_difficulty_selection][action_index]
                                              .param][index];
    if (kind != 0) {
        const Vec *positions = boss7_derolle_c_crawfish_position_sets[variant];
        const s32 *angles = boss7_derolle_c_crawfish_angle_sets[variant];
        s32 flag;
        if (kind == 1) {
            flag = 1;
        } else {
            flag = 0;
        }
        Angle3 angle = boss7_derolle_c_zero_angles;
        angle.y = angles[index];
        spawn_crawfish_child(find_free_crawfish_slot(), &positions[index], &angle, flag);
    }
}

void TBoss7DeRolLeC::retract_all_tentacles() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(tentacles); i++) {
        if (tentacles[i] != NULL) {
            tentacles[i]->enable_retract();
        }
    }
}

void TBoss7DeRolLeC::extend_all_tentacles() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(tentacles); i++) {
        if (tentacles[i] != NULL) {
            tentacles[i]->enable_extend();
        }
    }
}

void TBoss7DeRolLeC::render_shadows() {
    if (bodies->flags & COLLISION_BODY_ENABLED) {
        this->TObjEnemy::render_shadows();
    }
}

void TBoss7DeRolLeC::mark_hit_received() {
    state_flags |= BARBA_RAY_FLAG_HIT_RECEIVED;
}

void TBoss7DeRolLeC::calc_joint_positions() {
    Vec v;
    Vec *out;
    s32 i;
    out = joint_positions;
    VecCopy(&v, &node_positions[0]);
    vec3_add_to(&v, &node_positions[9]);
    v.x *= 0.5f;
    v.y *= 0.5f;
    v.z *= 0.5f;
    VecCopy(&out[0], &v);
    VecCopy(&v, &node_positions[9]);
    vec3_add_to(&v, &node_positions[11]);
    v.x *= 0.5f;
    v.y *= 0.5f;
    v.z *= 0.5f;
    VecCopy(&out[1], &v);
    out += 2;
    for (i = 0; i < 8; i++, out++) {
        VecCopy(&v, &node_positions[i + 11]);
        vec3_add_to(&v, &node_positions[i + 12]);
        v.x *= 0.5f;
        v.y *= 0.5f;
        v.z *= 0.5f;
        VecCopy(out, &v);
    }
}

void TBoss7DeRolLeC::destroy_child() {
    if (aimed_emitter != NULL) {
        aimed_emitter->queue_destruction();
        aimed_emitter = NULL;
    }
}

void TBoss7DeRolLeC::update_attached_orientation() {
    if (aimed_emitter != NULL) {
        Vec d = emitter_points[0];
        Angle3 ang;
        subtract_vector(&d, &emitter_points[1]);
        ang.x = -(s32)(RADIANS_TO_ANGLE * atan2_float(d.y, newton_sqrtf(d.x * d.x + d.z * d.z))) - ANGLE_DEGREES(90);
        ang.y = (s32)(RADIANS_TO_ANGLE * atan2_float(d.x, d.z));
        ang.z = 0;
        aimed_emitter->set_position(&emitter_points[0]);
        aimed_emitter->set_direction(&ang);
    }
}

f32 get_zero_scale(void) {
    return 0.0f;
}
