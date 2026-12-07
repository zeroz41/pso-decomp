#include "types.h"
#include "pso/weapon/TItemWeaponSaber.h"
#include "pso/item/TItem.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TMainTask.h"

TItem *TItemWeaponSaber::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponSaber(tl_05, item);
    }
    return NULL;
}

TItemWeaponSaber::TItemWeaponSaber(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    if (item->data1.data_u8[2] >= 5U) {
        set_color_node(-1);
    }
}

TItemWeaponSaber::~TItemWeaponSaber() {}

void TItemWeaponSaber::update_weapon() {
    if (get_item_index() == 5) {
        refresh_owner_stats();
    }
}
