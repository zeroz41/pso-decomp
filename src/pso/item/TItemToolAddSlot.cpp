#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/TItemData.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItemToolAddSlot.h"

TItem *TItemToolAddSlot::create(TItemData *item) {
    if (item != NULL) {
        return new TItemToolAddSlot(tl_05, item);
    }
    return NULL;
}

TItemToolAddSlot::TItemToolAddSlot(TObject *parent, TItemData *item) : TItemObject(parent, item) {}

TItemToolAddSlot::~TItemToolAddSlot() {}

void TItemToolAddSlot::apply_use_effect() {
    TItem *armor = owner->get_equipped_armor();
    if (armor != NULL) {
        armor->add_slot();
    }
}
