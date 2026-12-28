#ifndef PSO_PLAYER_TPLYINVENTORY_H
#define PSO_PLAYER_TPLYINVENTORY_H

#include "types.h"
#include "pso/macros.h"
#include "pso/network/protocol/protocol.h"

#include "pso/item/ItemFlags.h"
#include "pso/item/TItemData.h"

class TPlyInventoryItem {
public:
    void init();
    void bswap();
    TItemData *get_data();
    void clear_equipped();
    void clear();

public:
    char m_present[4];
    u32 m_flags;
    TItemData m_data;
};

inline void TPlyInventoryItem::clear() {
    m_present[0] = 0;
    m_present[1] = -1;
    m_flags = 0;
    m_data.init();
}

inline void TPlyInventoryItem::clear_equipped() {
    m_flags &= ~ITEM_FLAG_EQUIPPED;
}

inline TPlyInventoryItem *copy_inventory_item(TPlyInventoryItem *dst, const TPlyInventoryItem *src) {
    dst->m_present[0] = src->m_present[0];
    dst->m_present[1] = src->m_present[1];
    dst->m_present[2] = src->m_present[2];
    dst->m_present[3] = src->m_present[3];
    dst->m_flags = src->m_flags;
    __memcpy(&dst->m_data, &src->m_data, sizeof(TItemData));
    return dst;
}

#endif
