#include "types.h"
#include "pso/item/shop/ShopSinglePurchase.h"
#include "pso/item/TItemData.h"

s32 is_single_purchase_shop_item(const TItemData *item) {
    if (item->data1.data_u8[0] == 3) {
        switch (item->data1.data_u8[1]) {
        case 2:
        case 9:
        case 10:
        case 11:
            return 1;
        default:
            return 0;
        }
    }
    if (item->data1.data_u8[0] == 1) {
        switch (item->data1.data_u8[1]) {
        case 3:
            return 1;
        default:
            return 0;
        }
    }
    if (item->data1.data_u8[0] == 0) {
        switch (item->data1.data_u8[1]) {
        case 9:
            if (item->data1.data_u8[2] == 5)
                return 1;
            break;
        case 7:
            if (item->data1.data_u8[2] == 7)
                return 1;
            break;
        case 2:
            if (item->data1.data_u8[2] == 6)
                return 1;
            break;
        case 4:
            if (item->data1.data_u8[2] == 7)
                return 1;
            break;
        case 8:
            if (item->data1.data_u8[2] == 6)
                return 1;
            break;
        case 12:
            if (item->data1.data_u8[2] == 6)
                return 1;
            break;
        case 3:
            if (item->data1.data_u8[2] == 6)
                return 1;
            break;
        case 5:
            if (item->data1.data_u8[2] == 7)
                return 1;
            break;
        case 20:
            if (item->data1.data_u8[2] == 0)
                return 1;
            break;
        case 18:
            if (item->data1.data_u8[2] == 0)
                return 1;
            break;
        case 33:
            if (item->data1.data_u8[2] == 0)
                return 1;
            break;
        case 17:
            if (item->data1.data_u8[2] == 0)
                return 1;
            break;
        case 21:
            if (item->data1.data_u8[2] == 0)
                return 1;
            break;
        case 36:
            if (item->data1.data_u8[2] == 0)
                return 1;
            break;
        case 13:
            if (item->data1.data_u8[2] == 1)
                return 1;
            break;
        case 14:
            if (item->data1.data_u8[2] == 1)
                return 1;
            break;
        }
    }
    return 0;
}
