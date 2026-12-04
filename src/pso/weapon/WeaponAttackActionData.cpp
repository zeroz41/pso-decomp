#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// Data-only unit split off the weapon attack actions; TItemWeapon reads these.

const SRankModelIds srank_weapon_model_ids = {
    { 0xAA, 0xAB, 0xAC, 0xAD, 0xAE, 0xAF, 0xB0, 0xB1, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7, 0xB8 },
};

__declspec(section ".rodata") Vec weapon_light_direction = { 0.0f, 0.0f, 1.0f };

__declspec(section ".rodata") NJS_ARGB weapon_light_color = { 1.0f, 0.8f, 0.8f, 1.0f };
