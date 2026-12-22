#ifndef PSO_ITEM_SHOP_SHOPITEMSORT_H
#define PSO_ITEM_SHOP_SHOPITEMSORT_H

#include "types.h"

struct TItemData;

// TItemData::lookup_item_def of the item, 0 for a null item.
s32 get_item_def(TItemData *item);

// sort_shop_items' modes.
enum shop_sort_mode {
    SHOP_SORT_BY_CLASS = 0, // item_class_greater: data1[0]
    SHOP_SORT_BY_TYPE = 1,  // item_type_greater: data1[0..1]
    SHOP_SORT_BY_CODE = 2,  // item_code_greater: data1[0..2]
};

// Sorts a shop's stock in place by a shop_sort_mode.
void sort_shop_items(TItemData *items, s32 count, s32 mode);
// 1 when `a` sorts after `b`.
s32 item_code_greater(TItemData *a, TItemData *b);
s32 item_type_greater(TItemData *a, TItemData *b);
s32 item_class_greater(TItemData *a, TItemData *b);
void swap_shop_items(TItemData *a, TItemData *b);

s32 is_single_purchase_shop_item(const TItemData *item);

#endif
