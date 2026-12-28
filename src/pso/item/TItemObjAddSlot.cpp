#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/TItemData.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItemObjAddSlot.h"
#include "pso/item/TItemInline.h"

TItem *TItemObjAddSlot::create(TItemData *item) {
    if (item != NULL) {
        return new TItemObjAddSlot(tl_05, item);
    }
    return NULL;
}

TItemObjAddSlot::TItemObjAddSlot(TObject *parent, TItemData *item) : TItemObject(parent, item) {}

TItemObjAddSlot::~TItemObjAddSlot() {}

void TItemObjAddSlot::apply_use_effect() {
    TItem *armor = owner->get_equipped_armor();
    if (armor != NULL) {
        armor->add_slot();
    }
}
