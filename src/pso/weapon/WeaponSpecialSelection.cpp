#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/WeaponSpecialSelection.h"
#include "pso/weapon/TItemWpnOriginalName.h"
#include "pso/player/TObjPlayer.h"
#include "pso/weapon/WeaponSpecialId.h"

void TItemWpnOriginalName::set_special_selector(u8 value) {
    special_selector = value;
}

u8 TItemWeapon::get_special_selector() {
    return special_selector;
}

s32 weapon_has_extra_attack(TItemWeapon *weapon) {
    if ((weapon->test_weapon_flags(WEAPON_FLAG_STATUS_SPECIAL_ATTACK | WEAPON_FLAG_SPECIAL_AS_HEAVY) != 0) ||
        (weapon->special_selector != WEAPON_SPECIAL_ID_NONE)) {
        return 1;
    }
    return 0;
}
