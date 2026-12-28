#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/TItemObjWpnPowerUp.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjAction.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/item/TItemInline.h"

TItem *TItemObjWpnPowerUp::create(TItemData *item) {
    if (item != NULL) {
        return new TItemObjWpnPowerUp(tl_05, item);
    }
    return NULL;
}

TItemObjWpnPowerUp::TItemObjWpnPowerUp(TObject *parent, TItemData *item) : TItemObject(parent, item) {}

TItemObjWpnPowerUp::~TItemObjWpnPowerUp() {}

void TItemObjWpnPowerUp::apply_use_effect() {
    TItemWeapon *weapon;

    weapon = static_cast<TItemWeapon *>(this->owner->get_equipped_weapon());
    if (weapon != NULL) {
        weapon->add_weapon_grind(get_pmt_amount());
    }
}
