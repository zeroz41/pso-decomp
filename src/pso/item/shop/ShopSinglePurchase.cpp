#include "types.h"
#include "pso/item/shop/ShopSinglePurchase.h"
#include "pso/item/TItemData.h"
#include "pso/item/ItemType.h"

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
