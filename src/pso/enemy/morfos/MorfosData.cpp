#include "types.h"
#include "pso/enemy/morfos/TObjEneMorfos.h"

// The morfos enemy's constant tables.

__declspec(section ".rodata") const s32 morfos_attack_param_ids[2] = {
    64,
    80,
};

__declspec(section ".rodata") const s32 morfos_stats_params_index[2] = {
    0,
    0,
};

__declspec(section ".rodata") const s32 morfos_attack_params_index[2] = {
    0,
    1,
};

__declspec(section ".rodata") const s32 morfos_resistance_params_index[2] = {
    0,
    0,
};
