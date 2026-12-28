#ifndef PSO_WEAPON_WEAPON_CANOPY_SCALE_H
#define PSO_WEAPON_WEAPON_CANOPY_SCALE_H
#include "types.h"

// Canopy scale shared by Madam's Parasol and Madam's Umbrella.
struct WeaponCanopyScale {
    f32 x;
    f32 y;
    f32 z;
};

LAYOUT_ASSERT(WeaponCanopyScaleSize, sizeof(WeaponCanopyScale) == 0xC);
#endif
