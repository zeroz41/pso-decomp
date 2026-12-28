#ifndef PSO_PLAYER_PENDINGITEMDROPINLINE_H
#define PSO_PLAYER_PENDINGITEMDROPINLINE_H

// PendingItemDrop's and PlacementSlot's members, defined inline for the player files that include this header.

inline s32 is_count_positive(s32 *count) {
    return *count > 0;
}

inline TItemData *TPlyInventoryItem::get_data() {
    return &m_data;
}

SHARED_INLINE void PendingItemDrop::set_source_id(s32 id) {
    source_id = id;
}

SHARED_INLINE PendingItemDrop::PendingItemDrop() {}

SHARED_INLINE PlacementSlot::PlacementSlot() {
    state = 0;
}

#endif
