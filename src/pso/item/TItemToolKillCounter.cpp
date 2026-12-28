#include "types.h"
#include "pso/item/TItemData.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/TItem.h"
#include "pso/item/TItemToolKillCounter.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/ItemType.h"
#include "pso/item/TItemInline.h"

TItem *TItemToolKillCounter::create(TItemData *item) {
    if (item != NULL) {
        return new TItemToolKillCounter(tl_05, item);
    }
    return NULL;
}

TItemToolKillCounter::TItemToolKillCounter(TObject *parent, TItemData *item) : TItemObject(parent, item) {
    clear_item_flags(ITEM_FLAG_CONSUMABLE);
}

TItemToolKillCounter::~TItemToolKillCounter() {}

// A kill-counting item whose count reached its target becomes item 03 17 xx,
// xx being the kill count.
void TItemToolKillCounter::apply_use_effect() {
    TItemData data;
    if (get_item_index() == 0 && (get_item_flags() & ITEM_FLAG_KILL_COUNTER)) {
        data.data1.data_u8[0] = ITEM_TYPE_TOOL;
        data.data1.data_u8[1] = TOOL_GROUP_KILL_COUNTER;
        data.data1.data_u8[2] = get_kill_count();
        replace_item_with_new_code(&data, this);
    }
}
