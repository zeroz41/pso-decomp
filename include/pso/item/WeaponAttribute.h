#ifndef PSO_ITEM_WEAPONATTRIBUTE_H
#define PSO_ITEM_WEAPONATTRIBUTE_H

#include "types.h"

// WeaponAttribute::area: what the attribute boosts (the names show_weapon_attributes prints).
enum weapon_attribute_area {
    WEAPON_ATTRIBUTE_NONE = 0,
    WEAPON_ATTRIBUTE_NATIVE = 1,
    WEAPON_ATTRIBUTE_A_BEAST = 2,
    WEAPON_ATTRIBUTE_MACHINE = 3,
    WEAPON_ATTRIBUTE_DARK = 4,
    WEAPON_ATTRIBUTE_HIT = 5,
};

// One of a weapon's special attributes: NATIVE to DARK are boosted against targets
// whose target attribute mask has bit 1 << (area - 1), by percent.
struct WeaponAttribute {
    u8 area;
    s8 percent;

    void copy(WeaponAttribute *src);
};

#endif
