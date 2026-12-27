#include "types.h"
#include "pso/item/shop/ShopItemSort.h"
#include "pso/item/TItemData.h"

void swap_shop_items(TItemData *a, TItemData *b) {
    TItemData tmp;

    tmp.copy_from(a);
    a->copy_from(b);
    b->copy_from(&tmp);
}

s32 item_class_greater(TItemData *a, TItemData *b) {
    return a->data1.data_u8[0] > b->data1.data_u8[0];
}

s32 item_type_greater(TItemData *a, TItemData *b) {
    u8 b_class;
    u8 a_class;

    a_class = a->data1.data_u8[0];
    b_class = b->data1.data_u8[0];
    if (a_class > b_class) {
        return 1;
    }
    if (a_class == b_class && a->data1.data_u8[1] > b->data1.data_u8[1]) {
        return 1;
    }
    return 0;
}

s32 item_code_greater(TItemData *a, TItemData *b) {
    u32 b_class, a_class;

    a_class = a->data1.data_u8[0];
    b_class = b->data1.data_u8[0];
    if (a_class > b_class) {
        return 1;
    }
    if (a_class == b_class) {
        u32 b_type, a_type;
        a_type = a->data1.data_u8[1];
        b_type = b->data1.data_u8[1];
        if (a_type > b_type) {
            return 1;
        }
        if (a_type == b_type) {
            if (a->data1.data_u8[2] > b->data1.data_u8[2]) {
                return 1;
            }
        }
    }
    return 0;
}

void sort_shop_items(TItemData *items, s32 count, s32 mode) {
    s32 i;
    s32 j;
    for (i = 0; i < count - 1; i++) {
        for (j = i + 1; j < count; j++) {
            switch (mode) {
            case SHOP_SORT_BY_CLASS:
                if (item_class_greater(&items[i], &items[j])) {
                    swap_shop_items(&items[i], &items[j]);
                }
                break;
            case SHOP_SORT_BY_TYPE:
                if (item_type_greater(&items[i], &items[j])) {
                    swap_shop_items(&items[i], &items[j]);
                }
                break;
            case SHOP_SORT_BY_CODE:
                if (item_code_greater(&items[i], &items[j])) {
                    swap_shop_items(&items[i], &items[j]);
                }
                break;
            }
        }
    }
}

s32 get_item_def(TItemData *item) {
    if (item != NULL) {
        return item->lookup_item_def();
    }
    return 0;
}

s32 is_single_purchase_shop_item(const TItemData *item) {
    if (item->data1.data_u8[0] == ITEM_TYPE_TOOL) {
        switch (item->data1.data_u8[1]) {
        case TOOL_GROUP_TECHNIQUE_DISK:
        case TOOL_GROUP_SCAPE_DOLL:
        case TOOL_GROUP_GRINDER:
        case TOOL_GROUP_MATERIAL:
            return 1;
        default:
            return 0;
        }
    }
    if (item->data1.data_u8[0] == ITEM_TYPE_ARMOR) {
        switch (item->data1.data_u8[1]) {
        case ARMOR_GROUP_UNIT:
            return 1;
        default:
            return 0;
        }
    }
    if (item->data1.data_u8[0] == ITEM_TYPE_WEAPON) {
        switch (item->data1.data_u8[1]) {
        case WEAPON_GROUP_SHOT:
            if (item->data1.data_u8[2] == 5)
                return 1;
            break;
        case WEAPON_GROUP_RIFLE:
            if (item->data1.data_u8[2] == 7)
                return 1;
            break;
        case WEAPON_GROUP_SWORD:
            if (item->data1.data_u8[2] == 6)
                return 1;
            break;
        case WEAPON_GROUP_PARTISAN:
            if (item->data1.data_u8[2] == 7)
                return 1;
            break;
        case WEAPON_GROUP_MECHGUN:
            if (item->data1.data_u8[2] == 6)
                return 1;
            break;
        case WEAPON_GROUP_WAND:
            if (item->data1.data_u8[2] == 6)
                return 1;
            break;
        case WEAPON_GROUP_DAGGER:
            if (item->data1.data_u8[2] == 6)
                return 1;
            break;
        case WEAPON_GROUP_SLICER:
            if (item->data1.data_u8[2] == 7)
                return 1;
            break;
        case WEAPON_GROUP_INFERNO_BAZOOKA:
            if (item->data1.data_u8[2] == 0)
                return 1;
            break;
        case WEAPON_GROUP_SPREAD_NEEDLE:
            if (item->data1.data_u8[2] == 0)
                return 1;
            break;
        case WEAPON_GROUP_CHAIN_SAWD:
            if (item->data1.data_u8[2] == 0)
                return 1;
            break;
        case WEAPON_GROUP_SOUL_EATER:
            if (item->data1.data_u8[2] == 0)
                return 1;
            break;
        case WEAPON_GROUP_FLAME_VISIT:
            if (item->data1.data_u8[2] == 0)
                return 1;
            break;
        case WEAPON_GROUP_MAGICAL_PIECE:
            if (item->data1.data_u8[2] == 0)
                return 1;
            break;
        case WEAPON_GROUP_CLAW:
            if (item->data1.data_u8[2] == 1)
                return 1;
            break;
        case WEAPON_GROUP_DOUBLE_SABER:
            if (item->data1.data_u8[2] == 1)
                return 1;
            break;
        }
    }
    return 0;
}
