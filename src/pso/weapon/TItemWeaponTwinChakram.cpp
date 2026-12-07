#include "types.h"
#include "pso/weapon/TItemWeaponTwinChakram.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TMainTask.h"

TItem *TItemWeaponTwinChakram::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponTwinChakram(tl_05, item);
    }
    return NULL;
}

TItemWeaponTwinChakram::TItemWeaponTwinChakram(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_MODEL_IN_BOTH_HANDS | WEAPON_FLAG_BOTH_HANDS);
}

TItemWeaponTwinChakram::~TItemWeaponTwinChakram() {}
