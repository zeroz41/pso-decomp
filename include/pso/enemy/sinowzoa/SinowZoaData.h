#ifndef PSO_ENEMY_SINOWZOA_SINOWZOADATA_H
#define PSO_ENEMY_SINOWZOA_SINOWZOADATA_H
#include "types.h"
#include "pso/npc/NpcAnimationBinding.h"
#include "pso/system/vector.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/effect/TBreakUpMdl.h"
#include "pso/enemy/deldepth/DelDepthData.h"

// The Sinow Zoa code's constant objects, defined by TObjEneMe3SinowZoa.cpp.
extern "C" {
// TObjEneMe3SinowZoa.cpp .data; both animation bindings point at it.
extern TObjMotionAction me3_sinow_zoa_animation_descriptors[13];
extern const BreakUpParamRow sinow_zoa_breakup_params;
// Battle-param row ids for the two Sinow Zoa kinds, one list per table load_resources reads.
extern const s32 sinow_zoa_stats_param_ids[2];
extern const s32 sinow_zoa_attack_param_ids[2];
extern const s32 sinow_zoa_resistance_param_ids[2];
extern const s32 sinow_zoa_movement_param_ids[2];
extern const NpcAnimationBinding sinow_zoa_attack_binding_desc_a;
extern const NpcAnimationBinding sinow_zoa_attack_binding_desc_b;
extern const Vec sinow_zoa_barta_origin_offset;
}
#endif
