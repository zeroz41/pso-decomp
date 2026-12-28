#ifndef PSO_UI_CITY_BANKITEMRECORD_H
#define PSO_UI_CITY_BANKITEMRECORD_H

#include "types.h"
#include "pso/item/TItemData.h"

// What BankItemRecord::sort_records orders by: the comparison each key uses.
enum bank_sort_key {
    BANK_SORT_KEY_ITEM_CLASS = 0, // item_class_greater
    BANK_SORT_KEY_ITEM_TYPE = 1,  // item_type_greater
    BANK_SORT_KEY_ITEM_CODE = 2,  // item_code_greater
};

// One of the 200 item records the bank keeps per player slot.
struct BankItemRecord {
    BankItemRecord();
    void init();
    BankItemRecord &operator=(BankItemRecord &src);
    void swap_item_data(BankItemRecord *other);
    void sort_records(s32 count, bank_sort_key key);
    s32 is_empty();

    TItemData item;
    s16 amount; // the stack held
    s16 used;   // 0 for an empty record
};

// The bank's sort keys, as sort_shop_items': 1 when `a` sorts after `b`.
s32 item_code_greater(BankItemRecord *a, BankItemRecord *b);
s32 item_type_greater(BankItemRecord *a, BankItemRecord *b);
s32 item_class_greater(BankItemRecord *a, BankItemRecord *b);

inline BankItemRecord &BankItemRecord::operator=(BankItemRecord &src) {
    item.copy_from(&src.item);
    amount = src.amount;
    used = src.used;
    return *this;
}

#endif
