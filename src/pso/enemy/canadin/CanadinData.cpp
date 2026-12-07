#include "types.h"

// Data-only unit split off the canadin enemy: the battle-param row ids of the three kinds, which
// TObjEneMe1Canadin::load_resources reads through get_battle_*_params.

__declspec(section ".rodata") extern const u32 canadin_stats_param_ids[3] = {
    7,
    8,
    9,
};

__declspec(section ".rodata") extern const u32 canadin_attack_param_ids[3] = {
    7,
    8,
    9,
};

__declspec(section ".rodata") extern const u32 canadin_resistance_param_ids[3] = {
    7,
    8,
    9,
};

__declspec(section ".rodata") extern const u32 canadin_movement_param_ids[3] = {
    7,
    8,
    9,
};
