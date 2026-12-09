#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/TItemToolGrinder.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjActionHelpers.h"
#include "pso/weapon/TItemWeapon.h"

TItem *TItemToolGrinder::create(TItemData *item) {
    if (item != NULL) {
        return new TItemToolGrinder(tl_05, item);
    }
    return NULL;
}

TItemToolGrinder::TItemToolGrinder(TObject *parent, TItemData *item) : TItemObject(parent, item) {}

TItemToolGrinder::~TItemToolGrinder() {}

void TItemToolGrinder::apply_use_effect() {
    TItemWeapon *weapon;

    weapon = static_cast<TItemWeapon *>(this->owner->get_equipped_weapon());
    if (weapon != NULL) {
        add_weapon_grind(weapon, get_pmt_amount());
    }
}
