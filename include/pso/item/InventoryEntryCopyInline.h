#ifndef PSO_ITEM_INVENTORYENTRYCOPYINLINE_H
#define PSO_ITEM_INVENTORYENTRYCOPYINLINE_H

// copy_inventory_item, defined inline for the player files that include this header.

SHARED_INLINE TPlyInventoryItem *copy_inventory_item(TPlyInventoryItem *dst, const TPlyInventoryItem *src) {
    dst->m_present[0] = src->m_present[0];
    dst->m_present[1] = src->m_present[1];
    dst->m_present[2] = src->m_present[2];
    dst->m_present[3] = src->m_present[3];
    dst->m_flags = src->m_flags;
    __memcpy(&dst->m_data, &src->m_data, sizeof(TItemData));
    return dst;
}

#endif
