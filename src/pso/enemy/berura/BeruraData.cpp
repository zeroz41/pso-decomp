#include "types.h"
#include "pso/enemy/berura/BeruraData.h"

// The berura enemy's constant tables.

__declspec(section ".rodata") extern const s32 berura_attack_param_ids[2] = {
    14,
    19,
};

__declspec(section ".rodata") extern const s32 re7_berura_stats_param_rows[2] = {
    0,
    0,
};

__declspec(section ".rodata") extern const s32 re7_berura_attack_param_rows[2] = {
    0,
    1,
};

__declspec(section ".rodata") extern const s32 re7_berura_resistance_param_rows[2] = {
    0,
    0,
};
