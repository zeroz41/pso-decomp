#ifndef PSO_ENEMY_STELTH_STELTHDATA_H
#define PSO_ENEMY_STELTH_STELTHDATA_H
#include "types.h"
#include "pso/system/vector.h"
#include "pso/system/NinjaTypes.h"
#include "pso/effect/TBreakUpMdl.h"
#include "pso/enemy/deldepth/DelDepthData.h"

// The Stelth code's constant objects, defined by TObjEneMe3Stelth.cpp.
extern "C" {
// TObjEneMe3Stelth.cpp .data; both attack bindings point at it.
extern TObjMotionAction me3_stelth_animation_descriptors[13];
extern const NJS_ARGB me3_stelth_offset_vec;
extern const BreakUpParamRow me3_stelth_breakup_params;
// Battle-param row ids, one list per table load_shared_resources reads.
extern const s32 stelth_stats_param_ids[2];
extern const s32 stelth_attack_param_ids[2];
extern const s32 stelth_resistance_param_ids[2];
extern const s32 stelth_movement_param_ids[2];
struct NpcAnimationBinding;
extern const NpcAnimationBinding stelth_attack_binding_desc_a;
extern const NpcAnimationBinding stelth_attack_binding_desc_b;
// set_constant_material colors of TObjEneMe3Stelth::render.
extern const NJS_ARGB stelth_render_color_a;
extern const NJS_ARGB stelth_render_color_b;
extern const NJS_ARGB me3_stelth_render_color;
extern const NJS_ARGB me3_stelth_secondary_render_color;
extern const Vec stelth_foie_origin_offset;
}
#endif
