#include "types.h"
#include "pso/weapon/TItemWeaponDelsabersBuster.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/system/task/TMainTask.h"

TItem *TItemWpnDelsabre::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnDelsabre(tl_05, item);
    }
    return NULL;
}

TItemWpnDelsabre::TItemWpnDelsabre(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {}

TItemWpnDelsabre::~TItemWpnDelsabre() {}

void TItemWpnDelsabre::update_weapon() {
    NJS_OBJECT *model;

    refresh_owner_stats();
    model = item_model;
    if (model != NULL) {
        scroll_item_model_uvs(model->child, 2, 0, 1);
    }
}
