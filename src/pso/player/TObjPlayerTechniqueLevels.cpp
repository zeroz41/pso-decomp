#include "types.h"
#include "pso/player/PlayerTechniqueState.h"
#include "pso/player/PhotonBlastGauge.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/PlayerTechniqueStateLevels.h"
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
    s32 n = technique_count();
    u8 v = get_item_count_max();
    s32 i;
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
    if (is_invalid_slot(level)) {
        return 1;
    }
    if (level > get_technique_level(technique)) {
        return 0;
    }
    return level <= get_effective_technique_level(technique) ? 1 : 0;
}

s32 is_valid_technique_slot(u8 slot) {
    return (u8)(slot <= 15U);
}

s32 PlayerTechniqueState::is_valid_technique_id(s16 technique) {
    s32 valid;

    valid = 0;
    if ((technique >= 0) && (technique < TECHNIQUE_COUNT)) {
        valid = 1;
    }
    return (u8)valid;
}

bool is_slot_within_limit(s8 cls, s16 tech, u8 level) {
    if (is_invalid_slot(level)) {
        return 1;
    }
    return level <= get_class_technique_cap(cls, tech);
}

s32 is_invalid_slot(u8 level) {
    return (u8)(level == 0xFF);
}

s32 TObjPlayer::validate_and_clear_slot(PlayerTechniqueState *techs, s16 tech) {
    return is_invalid_slot(techs->get_cast_technique_level(tech));
}

u8 PlayerTechniqueState::clamp_to_max(u8 level, u8 max) {
    u8 clamped;

    if (is_invalid_slot(level)) {
        return level;
    }
    clamped = level;
    if (level > max) {
        clamped = max;
    }
    return clamped;
}

void PlayerTechniqueState::set_learned_level(s16 technique, u8 level) {
    learned_levels[technique] = level;
}

u8 PlayerTechniqueState::get_cast_technique_level(s16 technique) {
    u8 level;
    if (!is_valid_technique_id(technique)) {
        return 0;
    }
    level = learned_levels[technique];
    if (!check_technique_level(technique, level)) {
        level = 29;
    }
    return clamp_to_max(level, get_effective_technique_level(technique));
}

void PlayerTechniqueState::level_up_all_techniques(u8 add) {
    s32 i = 0;
    do {
        u8 level = get_cast_technique_level(i);
        if (!is_invalid_slot(level)) {
            level += add;
            level = clamp_to_max(level, get_effective_technique_level(i));
            set_learned_level(i, clamp_to_max(level, get_technique_level(i)));
        }
        i++;
    } while (i < TECHNIQUE_COUNT);
}

void PlayerTechniqueState::set_learned_technique_levels(u8 level) {
    s32 i;

    i = 0;
    do {
        if (!is_invalid_slot(get_cast_technique_level(i))) {
            set_learned_level(i, level);
        }
        i += 1;
    } while (i < TECHNIQUE_COUNT);
}

u8 PlayerTechniqueState::get_castable_technique_level() {
    u8 level = this->level;
    u8 cap;
    if (!check_technique_level(technique, level)) {
        level = 29;
    }
    if (is_invalid_slot(level)) {
        return level;
    }
    cap = get_effective_technique_level(technique);
    if (is_invalid_slot(cap)) {
        return get_item_count_max();
    }
    if (level > cap) {
        level = cap;
    }
    return level;
}

u8 PlayerTechniqueState::get_valid_technique() {
    u8 technique;

    technique = this->level_override;
    if (!is_valid_technique_slot(technique)) {
        technique = 0;
    }
    return technique;
}

void split_capped_value(u8 level, u8 *capped, u8 *overflow) {
    if (is_invalid_slot(level) || (level <= 14U)) {
        *capped = level;
        *overflow = 0;
        return;
    }
    *capped = 14;
    *overflow = level - 14;
}

s16 PlayerTechniqueState::get_technique_id() {
    if (!is_valid_technique_id(technique)) {
        set_technique_id(0);
    }
    return technique;
}

s16 PlayerTechniqueState::get_section_clamped() {
    s16 section;

    section = this->target_count;
    if ((section < 0) || (section > 10)) {
        this->target_count = 0;
    }
    return this->target_count;
}

// Highest technique level per class (12 classes x 19 techniques, 0xFF = not learnable).
static const u8 humar_technique_caps[20] = { 14,   14, 14, 14,   14, 14, 14, 14,   14,   0xFF,
                                             0xFF, 14, 14, 0xFF, 14, 14, 4,  0xFF, 0xFF, 0 };
static const u8 hunewearl_technique_caps[20] = { 19, 19, 19, 19, 19, 19, 19, 19,   19,   0xFF,
                                                 19, 19, 19, 19, 19, 19, 6,  0xFF, 0xFF, 0 };
static const u8 hucast_technique_caps[20] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
                                              0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 };
static const u8 ramar_technique_caps[20] = { 14, 14,   14,   14, 14, 14, 14, 14,   14,   0xFF,
                                             14, 0xFF, 0xFF, 14, 14, 14, 4,  0xFF, 0xFF, 0 };
static const u8 racast_technique_caps[20] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
                                              0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 };
static const u8 racaseal_technique_caps[20] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
                                                0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 };
static const u8 fomarl_technique_caps[20] = { 29, 29, 29, 29, 29, 29, 29, 29, 29, 29,
                                              29, 29, 29, 29, 29, 29, 6,  29, 29, 0 };
static const u8 fonewm_technique_caps[20] = { 29, 29, 29, 29, 29, 29, 29, 29, 29, 29,
                                              29, 29, 29, 29, 29, 29, 6,  29, 29, 0 };
static const u8 fonewearl_technique_caps[20] = { 29, 29, 29, 29, 29, 29, 29, 29, 29, 29,
                                                 29, 29, 29, 29, 29, 29, 6,  29, 29, 0 };
static const u8 hucaseal_technique_caps[20] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
                                                0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0 };
static const u8 fomar_technique_caps[20] = { 29, 29, 29, 29, 29, 29, 29, 29, 29, 29,
                                             29, 29, 29, 29, 29, 29, 6,  29, 29, 0 };
static const u8 ramarl_technique_caps[20] = { 19, 19, 19, 19, 19, 19, 19, 19,   19,   0xFF,
                                              19, 19, 19, 19, 19, 19, 6,  0xFF, 0xFF, 0 };
const u8 *class_technique_cap_table[CHAR_CLASS_COUNT] = {
    humar_technique_caps,     hunewearl_technique_caps, hucast_technique_caps, ramar_technique_caps,
    racast_technique_caps,    racaseal_technique_caps,  fomarl_technique_caps, fonewm_technique_caps,
    fonewearl_technique_caps, hucaseal_technique_caps,  fomar_technique_caps,  ramarl_technique_caps,
};

// Technique power boost per class (19 techniques).
static const f32 no_technique_boosts[TECHNIQUE_COUNT] = {
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const f32 fomarl_technique_boosts[TECHNIQUE_COUNT] = {
    0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.5f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f,
};
static const f32 fonewm_technique_boosts[TECHNIQUE_COUNT] = {
    0.0f, 0.3f, 0.3f, 0.0f, 0.3f, 0.3f, 0.0f, 0.3f, 0.3f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
static const f32 fonewearl_technique_boosts[TECHNIQUE_COUNT] = {
    0.3f, 0.0f, 0.0f, 0.3f, 0.0f, 0.0f, 0.3f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
};
static const f32 fomar_technique_boosts[TECHNIQUE_COUNT] = {
    0.0f, 0.3f, 0.0f, 0.0f, 0.3f, 0.0f, 0.0f, 0.3f, 0.0f, 0.3f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};

// Technique boost row per character class.
const f32 *class_technique_boost_table[CHAR_CLASS_COUNT] = {
    no_technique_boosts,        no_technique_boosts, no_technique_boosts,     no_technique_boosts,
    no_technique_boosts,        no_technique_boosts, fomarl_technique_boosts, fonewm_technique_boosts,
    fonewearl_technique_boosts, no_technique_boosts, fomar_technique_boosts,  no_technique_boosts,
};

void init_class_technique_caps(PlayerTechniqueState *techs, s8 cls) {
    s32 i;
    s32 n = PlayerTechniqueState::technique_count();
    for (i = 0; i < n;) {
        techs->levels[i] = get_class_technique_cap(cls, i);
        i++;
    }
}

u8 get_class_technique_cap(s8 cls, s16 technique) {
    return const_cast<u8 **>(class_technique_cap_table)[clamp_class_index(cls)][technique];
}

f32 get_class_technique_boost(s8 cls, s16 technique) {
    return class_technique_boost_table[clamp_class_index(cls)][technique];
}
