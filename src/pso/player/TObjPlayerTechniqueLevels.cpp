#include "types.h"
#include "pso/player/PlayerTechniqueState.h"
#include "pso/player/PhotonBlastGauge.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/PlayerClassTechniques.h"
#include "pso/technique/TechniqueId.h"
#include "pso/object/base/EntityId.h"

void PlayerTechniqueState::set_field18(f32 v) {
    pad_18 = v;
}

void PlayerTechniqueState::set_field_1c(f32 v) {
    pad_1c = v;
}

void PlayerTechniqueState::clear_technique_level(s16 technique) {
    learned_levels[technique] = 0xFF;
}

PhotonBlastTarget *PlayerTechniqueState::get_target(s32 slot) {
    return &targets[slot];
}

void PlayerTechniqueState::set_reserved(s16 value) {
    reserved = value;
}

s32 PlayerTechniqueState::technique_count() {
    return TECHNIQUE_COUNT;
}

void PlayerTechniqueState::reset_tech_state() {
    s32 n;
    u8 v;
    s32 i;
    n = technique_count();
    v = get_item_count_max();
    for (i = 0; i < n; i++) {
        levels[i] = v;
        caps[i] = v;
    }
    set_level(0xFF);
    set_tech_override(0);
    set_technique_id(0);
    set_tech_level(0);
    set_reserved(0);
    set_technique_state(0);
    set_charge_step(0.0f);
    set_field18(0.0f);
    set_field_1c(1.5f);
    reset_all_tech_slots();
    reset_slots();
    pad_a = 0;
    pad_3 = 0;
    pad_2 = 0;
}

void PlayerTechniqueState::reset_all_tech_slots() {
    s32 i = 0;
    do {
        clear_technique_level(i);
        i++;
    } while (i < TECHNIQUE_COUNT);
}

void PlayerTechniqueState::reset_slots() {
    s32 i;

    target_count = 0;
    for (i = 0; i < 10; i++) {
        set_target(i, NO_ENTITY_ID, 0);
    }
}

void PlayerTechniqueState::set_technique_cap(s16 technique, u8 level) {
    u8 cap = get_technique_level(technique);
    caps[technique] = clamp_to_max(level, cap);
}

u8 PlayerTechniqueState::get_effective_technique_level(s16 technique) {
    u8 level = caps[technique];
    u8 cap = get_technique_level(technique);
    return clamp_to_max(level, cap);
}

void PlayerTechniqueState::copy_all_technique_entries(u8 level) {
    s32 i;
    s32 n = technique_count();
    for (i = 0; i < n; i++) {
        set_technique_cap(i, level);
    }
}

void PlayerTechniqueState::set_all_technique_levels(u8 level) {
    s32 i;
    s32 n = technique_count();
    for (i = 0; i < n; i++) {
        set_learned_level(i, level);
    }
}

void PlayerTechniqueState::set_tech_level(s16 count) {
    s16 clamped;

    clamped = count;
    if ((clamped < 0) || (clamped > 10)) {
        clamped = 0;
    }
    target_count = clamped;
}

void PlayerTechniqueState::set_target(s32 slot, u16 entity_id, s16 index) {
    PhotonBlastTarget *target = get_target(slot);
    target->set_entity_id(entity_id);
    target->set_index(index);
}

s32 PlayerTechniqueState::check_technique_level(s16 technique, u8 level) {
    if (TObjPlayer::is_invalid_slot(level)) {
        return 1;
    }
    if (level > get_technique_level(technique)) {
        return 0;
    }
    return level <= get_effective_technique_level(technique) ? 1 : 0;
}

s32 is_valid_technique_slot(u8 slot) {
    return (u8)((u8)(slot <= 15U));
}

s32 PlayerTechniqueState::is_valid_technique_id(s16 technique) {
    s32 valid;

    valid = 0;
    if ((technique >= 0) && (technique < TECHNIQUE_COUNT)) {
        valid = 1;
    }
    return (u8)((u8)valid);
}

bool TObjPlayer::is_slot_within_limit(s8 cls, s16 tech, u8 level) {
    if (TObjPlayer::is_invalid_slot(level)) {
        return 1;
    }
    return level <= get_class_technique_cap(cls, tech);
}

s32 TObjPlayer::is_invalid_slot(u8 level) {
    return (u8)((u8)(level == 0xFF));
}

s32 TObjPlayer::validate_and_clear_slot(PlayerTechniqueState *techs, s16 tech) {
    return is_invalid_slot(techs->get_cast_technique_level(tech));
}

u8 PlayerTechniqueState::clamp_to_max(u8 level, u8 max) {
    u8 clamped;

    if (TObjPlayer::is_invalid_slot(level)) {
        return level;
    }
    clamped = level;
    if (level > max) {
        clamped = max;
    }
    return clamped;
}
