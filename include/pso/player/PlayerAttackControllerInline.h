#ifndef PSO_PLAYER_PLAYERATTACKCONTROLLERINLINE_H
#define PSO_PLAYER_PLAYERATTACKCONTROLLERINLINE_H

// PlayerAttackController's accessors, defined inline for the files that include this header.

#include "pso/player/PlayerAttackController.h"
#include "pso/weapon/TItemWpnOriginalShot.h"

inline f32 PlayerAttackController::get_attack_speed() {
    return attack_speed;
}

inline void PlayerAttackController::set_queued_kind(s16 kind) {
    queued_kind = kind;
}

inline FlagWord *PlayerAttackController::get_flags() {
    return &flags;
}

inline f32 PlayerAttackController::calc_attack_accuracy_scale(s32 kind) {
    return attack_type_accuracy_scales[kind] * attack_combo_accuracy_multipliers[get_validated_attack_stage()];
}

inline void PlayerAttackController::set_lockon_targets(CapturedTargetList *src) {
    copy_attack_targets((u32 *)&lockon_targets, (u32 *)src);
}

inline void PlayerAttackController::end_swing() {
    ((FlagWord *)&flags)->set(1);
}

inline void PlayerAttackController::increment_hit_count() {
    hit_count++;
}

inline void PlayerAttackController::set_recovery_timer(s32 frames) {
    recovery_timer = frames;
}

inline s32 PlayerAttackController::get_recovery_timer() {
    return recovery_timer;
}

#endif
