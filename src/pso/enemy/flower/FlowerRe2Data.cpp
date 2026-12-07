#include "types.h"
#include "pso/npc/NpcAnimationBinding.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/boss/DragonAttackParams.h"
#include "pso/enemy/flower/TObjEneRe2Flower.h"
#include "pso/enemy/flower/TObjEneRe2FlowerShared.h"
#include "pso/object/base/AttackKind.h"

// The flower enemy's constant tables (TObjEneRe2Flower and TObjEneDD read them).

// The curse's hit on a target that is not a player (state_curse).
const DirectAttackPayload flower_curse_attack[1] = { { ATTACK_KIND_PARALYSIS, 0 } };

// The normal and rare variants' self-destruct blast (state_self_destruct hands it to setup_attack_at_owner).
__declspec(section ".rodata") DragonAttackParams enemy_dd_attack_param_block ATTRIBUTE_ALIGN(4) = {
    0x10,
    0.0f,
    30.0f,
    { 0.0f, 1 },
};

// Per variant (0 normal, 1 rare, 2 the tower's), as Gibon's twins: the reset_hp blocks and the param block.
__declspec(section ".rodata") extern const u32 re2_flower_stats_param_ids[3] ATTRIBUTE_ALIGN(4) = {
    4,
    5,
    37,
};

__declspec(section ".rodata") extern const u32 re2_flower_attack_param_ids[3] ATTRIBUTE_ALIGN(4) = {
    4,
    5,
    37,
};

__declspec(section ".rodata") extern const u32 re2_flower_resistance_param_ids[3] ATTRIBUTE_ALIGN(4) = {
    4,
    5,
    37,
};

__declspec(section ".rodata") extern const u32 re2_flower_movement_param_ids[3] ATTRIBUTE_ALIGN(4) = {
    4,
    5,
    37,
};

__declspec(section ".rodata") extern const char re2_flower_model_name_re2_b_flower_root_nj[] ATTRIBUTE_ALIGN(4) =
    "re2_b_flower_root.nj";
__declspec(section ".rodata") extern const char re2_flower_motion_name_attack_re2_b_root_njm[] ATTRIBUTE_ALIGN(4) =
    "attack_re2_b_root.njm";
__declspec(section ".rodata") extern const char re2_flower_motion_name_damege_re2_b_root_njm[] ATTRIBUTE_ALIGN(4) =
    "damege_re2_b_root.njm";
__declspec(section ".rodata") extern const char re2_flower_motion_name_die_re2_b_root_njm[] ATTRIBUTE_ALIGN(4) =
    "die_re2_b_root.njm";
__declspec(section ".rodata") extern const char re2_flower_motion_name_laugh_re2_b_root_njm[] ATTRIBUTE_ALIGN(4) =
    "laugh_re2_b_root.njm";
__declspec(section ".rodata") extern const char re2_flower_motion_name_waitc_re2_b_root_njm[] ATTRIBUTE_ALIGN(4) =
    "waitc_re2_b_root.njm";
__declspec(section ".rodata") extern const char re2_flower_motion_name_waito_re2_b_root_njm[] ATTRIBUTE_ALIGN(4) =
    "waito_re2_b_root.njm";
__declspec(section ".rodata") extern const char re2_flower_motion_name_wake_re2_b_root_njm[] ATTRIBUTE_ALIGN(4) =
    "wake_re2_b_root.njm";
__declspec(section ".rodata") extern const char re2_flower_bml_name_bm_ene_re2_flower_bml[] ATTRIBUTE_ALIGN(4) =
    "bm_ene_re2_flower.bml";
__declspec(section ".rodata") extern const char re2_flower_class_name_string[] ATTRIBUTE_ALIGN(4) = "TObjEneRe2Flower";

__declspec(section ".rodata") extern const NpcAnimationBinding re2_flower_animation_binding = {
    NULL, re2_flower_animation_descriptors, 1, 6, 8,
};

// The tower variant's self-destruct blast; state_self_destruct sets power and recoil from its param block.
__declspec(section ".rodata") extern const DragonAttackParams re2_flower_tower_attack_params ATTRIBUTE_ALIGN(4) = {
    0,
    0.0f,
    30.0f,
    { 0.0f, 1 },
};

// draw_ground_shadow scales: render, then render_demo.
__declspec(section ".rodata") extern const Vec re2_flower_shadow_scale[1] ATTRIBUTE_ALIGN(4) = {
    { 2.0f, 1.0f, 2.0f },
};

__declspec(section ".rodata") extern const Vec re2_flower_demo_shadow_scale[1] ATTRIBUTE_ALIGN(4) = {
    { 2.0f, 1.0f, 2.0f },
};
