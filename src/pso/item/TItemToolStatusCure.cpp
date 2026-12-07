#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/TItemToolStatusCure.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"

TItem *TItemToolStatusCure::create(TItemData *item) {
    if (item != NULL) {
        return new TItemToolStatusCure(tl_05, item);
    }
    return NULL;
}

TItemToolStatusCure::TItemToolStatusCure(TObject *parent, TItemData *item) : TItemObject(parent, item) {}

TItemToolStatusCure::~TItemToolStatusCure() {}

void TItemToolStatusCure::apply_use_effect() {
    switch ((s32)(this->get_item_index())) {
    case 0:
        owner->cure_poison_ailment();
        return;
    case 1:
        owner->cure_paralysis();
        return;
    }
}
