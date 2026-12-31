#ifndef PSO_ITEM_SHOP_SHOPSTOCKCOUNT_H
#define PSO_ITEM_SHOP_SHOPSTOCKCOUNT_H

#include "types.h"
#include "pso/item/shop/ShopArmorStock.h"

inline int get_shop_stock_count(int base) {
    return shop_armor_stock_counts[base];
}

#endif
