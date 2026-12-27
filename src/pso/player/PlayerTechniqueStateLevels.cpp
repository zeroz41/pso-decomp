#include "types.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/PlayerTechniqueState.h"
#include "pso/technique/TechniqueId.h"
#include "pso/player/PlayerTechniqueStateLevels.h"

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
        if (!TObjPlayer::is_invalid_slot(level)) {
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
        if (!TObjPlayer::is_invalid_slot(get_cast_technique_level(i))) {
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
    if (TObjPlayer::is_invalid_slot(level)) {
        return level;
    }
    cap = get_effective_technique_level(technique);
    if (TObjPlayer::is_invalid_slot(cap)) {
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

void TObjPlayer::split_capped_value(u8 level, u8 *capped, u8 *overflow) {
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
    return class_technique_cap_table[clamp_class_index(cls)][technique];
}

f32 get_class_technique_boost(s8 cls, s16 technique) {
    return class_technique_boost_table[clamp_class_index(cls)][technique];
}
