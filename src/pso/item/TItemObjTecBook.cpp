#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/TItemObjTecBook.h"
#include "pso/item/TItem.h"
#include "pso/item/TItemInline.h"

TItem *TItemObjTecBook::create(TItemData *item) {
    if (item != NULL) {
        return new TItemObjTecBook(tl_05, item);
    }
    return NULL;
}

TItemObjTecBook::TItemObjTecBook(TObject *parent, TItemData *item) : TItemObject(parent, item) {}

TItemObjTecBook::~TItemObjTecBook() {}

void TItemObjTecBook::apply_use_effect() {
    u8 item_index = (s32)get_item_index();
    set_owner_technique_level((s16)(get_technique() & 0xFF), (s16)(item_index & 0xFFFFFFFFu));
}
