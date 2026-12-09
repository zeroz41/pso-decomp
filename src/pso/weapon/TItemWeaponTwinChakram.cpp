#include "types.h"
#include "pso/weapon/TItemWeaponTwinChakram.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TMainTask.h"

TItem *TItemWpnChacram::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnChacram(tl_05, item);
    }
    return NULL;
}

TItemWpnChacram::TItemWpnChacram(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_MODEL_IN_BOTH_HANDS | WEAPON_FLAG_BOTH_HANDS);
}

TItemWpnChacram::~TItemWpnChacram() {}
