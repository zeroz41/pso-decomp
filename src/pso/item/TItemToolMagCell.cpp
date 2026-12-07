#include "pso/item/mag/TItemMag.h"
#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/TItemToolMagCell.h"
#include "pso/player/TObjPlayer.h"

TItem *TItemToolMagCell::create(TItemData *item) {
    if (item != NULL) {
        return new TItemToolMagCell(tl_05, item);
    }
    return NULL;
}

TItemToolMagCell::TItemToolMagCell(TObject *parent, TItemData *item) : TItemObject(parent, item) {}

TItemToolMagCell::~TItemToolMagCell() {}

void TItemToolMagCell::apply_use_effect() {
    TItemMag *mag;

    mag = (TItemMag *)this->owner->get_equipped_mag();
    if (mag != NULL) {
        mag->evolve_special_form(get_item_index());
    }
}
