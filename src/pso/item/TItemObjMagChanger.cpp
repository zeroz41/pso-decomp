#include "pso/item/mag/TItemMag.h"
#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/TItemObjMagChanger.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItemInline.h"

TItem *TItemObjMagChanger::create(TItemData *item) {
    if (item != NULL) {
        return new TItemObjMagChanger(tl_05, item);
    }
    return NULL;
}

TItemObjMagChanger::TItemObjMagChanger(TObject *parent, TItemData *item) : TItemObject(parent, item) {}

TItemObjMagChanger::~TItemObjMagChanger() {}

void TItemObjMagChanger::apply_use_effect() {
    TItemMag *mag;

    mag = (TItemMag *)this->owner->get_equipped_mag();
    if (mag != NULL) {
        mag->evolve_special_form(get_item_index());
    }
}
