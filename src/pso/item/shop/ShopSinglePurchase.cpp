#include "types.h"
#include "pso/item/shop/ShopSinglePurchase.h"
#include "pso/item/ItemType.h"

s32 is_single_purchase_shop_item(u8 *p) {
    if (p[0] == ITEM_TYPE_TOOL) {
        switch (p[1]) {
        case TOOL_GROUP_TECHNIQUE_DISK:
        case TOOL_GROUP_SCAPE_DOLL:
        case TOOL_GROUP_GRINDER:
        case TOOL_GROUP_MATERIAL:
            return 1;
        default:
            return 0;
        }
    }
    if (p[0] == ITEM_TYPE_ARMOR) {
        switch (p[1]) {
        case ARMOR_GROUP_UNIT:
            return 1;
        default:
            return 0;
        }
    }
    if (p[0] == ITEM_TYPE_WEAPON) {
        switch (p[1]) {
        case WEAPON_GROUP_SHOT:
            if (p[2] == 5)
                return 1;
            break;
        case WEAPON_GROUP_RIFLE:
            if (p[2] == 7)
                return 1;
            break;
        case WEAPON_GROUP_SWORD:
            if (p[2] == 6)
                return 1;
            break;
        case WEAPON_GROUP_PARTISAN:
            if (p[2] == 7)
                return 1;
            break;
        case WEAPON_GROUP_MECHGUN:
            if (p[2] == 6)
                return 1;
            break;
        case WEAPON_GROUP_WAND:
            if (p[2] == 6)
                return 1;
            break;
        case WEAPON_GROUP_DAGGER:
            if (p[2] == 6)
                return 1;
            break;
        case WEAPON_GROUP_SLICER:
            if (p[2] == 7)
                return 1;
            break;
        case WEAPON_GROUP_INFERNO_BAZOOKA:
            if (p[2] == 0)
                return 1;
            break;
        case WEAPON_GROUP_SPREAD_NEEDLE:
            if (p[2] == 0)
                return 1;
            break;
        case WEAPON_GROUP_CHAIN_SAWD:
            if (p[2] == 0)
                return 1;
            break;
        case WEAPON_GROUP_SOUL_EATER:
            if (p[2] == 0)
                return 1;
            break;
        case WEAPON_GROUP_FLAME_VISIT:
            if (p[2] == 0)
                return 1;
            break;
        case WEAPON_GROUP_MAGICAL_PIECE:
            if (p[2] == 0)
                return 1;
            break;
        case WEAPON_GROUP_CLAW:
            if (p[2] == 1)
                return 1;
            break;
        case WEAPON_GROUP_DOUBLE_SABER:
            if (p[2] == 1)
                return 1;
            break;
        }
    }
    return 0;
}
