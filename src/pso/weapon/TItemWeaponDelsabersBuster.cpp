#include "types.h"
#include "pso/weapon/TItemWeaponDelsabersBuster.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/system/task/TMainTask.h"

TItem *TItemWeaponDelsabersBuster::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponDelsabersBuster(tl_05, item);
    }
    return NULL;
}

TItemWeaponDelsabersBuster::TItemWeaponDelsabersBuster(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {}

TItemWeaponDelsabersBuster::~TItemWeaponDelsabersBuster() {}

void TItemWeaponDelsabersBuster::update_weapon() {
    NJS_OBJECT *model;

    refresh_owner_stats();
    model = item_model;
    if (model != NULL) {
        scroll_item_model_uvs(model->child, 2, 0, 1);
    }
}
