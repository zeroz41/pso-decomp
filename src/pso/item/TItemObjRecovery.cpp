#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/TItemObjRecovery.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/item/TItemInline.h"

TItem *TItemObjRecovery::create(TItemData *item) {
    if (item != NULL) {
        return new TItemObjRecovery(tl_05, item);
    }
    return NULL;
}

TItemObjRecovery::TItemObjRecovery(TObject *parent, TItemData *item) : TItemObject(parent, item) {}

TItemObjRecovery::~TItemObjRecovery() {}

void TItemObjRecovery::apply_use_effect() {
    switch ((s32)this->get_item_index()) {
    case 0:
        owner->cure_poison_ailment();
        return;
    case 1:
        owner->cure_paralysis();
        return;
    }
}
