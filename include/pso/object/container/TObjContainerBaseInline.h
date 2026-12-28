#ifndef PSO_OBJECT_CONTAINER_TOBJCONTAINERBASEINLINE_H
#define PSO_OBJECT_CONTAINER_TOBJCONTAINERBASEINLINE_H

#include "pso/object/container/TObjContainerBase.h"

// TObjContainerBase's short virtual functions, for the files that emit them.

inline int TObjContainerBase::calc_distance_accuracy_penalty(TObjAction *, CollisionBody *, const Vec *, float) {
    return 1;
}

// Any special attack breaks the container like a plain hit at full strength.
inline f32 TObjContainerBase::receive_weapon_special_attack(TObjAction *, CollisionBody *) {
    receive_physical_attack(NULL, 1.0f);
    return 0.0f;
}

inline void TObjContainerBase::apply_knockback_from_attacker(TObjBase *, f32) {}

inline s32 TObjContainerBase::try_start_action(TObjAction *, s32, f32) {
    return 1;
}

inline s32 TObjContainerBase::roll_physical_accuracy(TObjAction *, s32, f32) {
    return 1;
}

inline TObjContainerBase::~TObjContainerBase() {}

inline void TObjContainerBase::apply_saved_state(QuestObjectEntry *, s32) {}

#endif
