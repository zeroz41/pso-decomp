#include "types.h"

// The wolf enemy's constant tables.

__declspec(section ".rodata") extern const u32 wolf_stats_param_ids[2] = {
    2,
    3,
};

__declspec(section ".rodata") extern const u32 wolf_attack_param_ids[2] = {
    2,
    3,
};

__declspec(section ".rodata") extern const u32 wolf_resistance_param_ids[2] = {
    2,
    3,
};

__declspec(section ".rodata") extern const u32 wolf_movement_param_ids[2] = {
    2,
    3,
};
