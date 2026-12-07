#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/TItemToolTechniqueDisk.h"
#include "pso/item/TItem.h"

TItem *TItemToolTechniqueDisk::create(TItemData *item) {
    if (item != NULL) {
        return new TItemToolTechniqueDisk(tl_05, item);
    }
    return NULL;
}

TItemToolTechniqueDisk::TItemToolTechniqueDisk(TObject *parent, TItemData *item) : TItemObject(parent, item) {}

TItemToolTechniqueDisk::~TItemToolTechniqueDisk() {}

void TItemToolTechniqueDisk::apply_use_effect() {
    u8 item_index;
    item_index = (s32)get_item_index();
    set_owner_technique_level(((s16)(get_technique() & 0xFF)), ((s16)(item_index & 0xFFFFFFFFu)));
}
