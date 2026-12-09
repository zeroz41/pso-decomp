#include "types.h"
#include "pso/weapon/TItemWeaponBringersRifle.h"
#include "pso/player/TObjPlayer.h"
#include "pso/effect/item/TItemEffBringer.h"
#include "pso/system/task/TMainTask.h"

void TItemWpnCBringer::update_weapon() {
    NJS_OBJECT *model;

    model = item_model;
    if (model != NULL) {
        scroll_item_model_uvs(model->child, uv_scroll, 0, 1);
    }
}

TItemWpnCBringer::TItemWpnCBringer(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    uv_scroll = 2;
    shot_callback = TItemEffBringer::create;
}

TItem *TItemWpnCBringer::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnCBringer(tl_05, item);
    }
    return NULL;
}
