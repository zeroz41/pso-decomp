#ifndef PSO_PLAYER_PLAYERTECHNIQUESTATEINLINE_H
#define PSO_PLAYER_PLAYERTECHNIQUESTATEINLINE_H

// PlayerTechniqueState's members, defined inline for the player files that include this header.

SHARED_INLINE u8 PlayerTechniqueState::get_technique_level(s16 technique) const {
    return levels[technique];
}

SHARED_INLINE void PlayerTechniqueState::set_technique_id(s16 v) {
    technique = v;
}

SHARED_INLINE u8 PlayerTechniqueState::get_learned_level(s16 technique) const {
    return learned_levels[technique];
}

SHARED_INLINE u8 get_item_count_max() {
    return 255;
}

SHARED_INLINE void PlayerTechniqueState::enable_techniques() {
    flags.clear(2);
}

inline PlayerTechniqueState::PlayerTechniqueState() {
    reset_tech_state();
}

SHARED_INLINE void PlayerTechniqueState::set_technique_state(s32 v) {
    state = v;
}

SHARED_INLINE void PlayerTechniqueState::set_level(u8 v) {
    level = v;
}

SHARED_INLINE s32 PlayerTechniqueState::test_flag_2() {
    return flags.test_flags_any(2);
}

inline void PlayerTechniqueState::decrement_state() {
    state--;
}

inline f32 PlayerTechniqueState::get_charge_step() {
    return charge_step;
}

SHARED_INLINE void PlayerTechniqueState::set_charge_step(f32 step) {
    charge_step = step;
}

SHARED_INLINE PhotonBlastTarget *PlayerTechniqueState::get_technique_data() {
    return targets;
}

SHARED_INLINE void PlayerTechniqueState::set_tech_override(u8 v) {
    level_override = v;
}

inline void PlayerTechniqueState::set_technique_level(s16 technique, u8 level) {
    levels[technique] = level;
}

#endif
