#ifndef PSO_ITEM_TITEMINLINE_H
#define PSO_ITEM_TITEMINLINE_H

#include "pso/item/TItem.h"

// TItem accessors, defined inline for TItem.cpp, TObjAction.cpp and the player files.

SHARED_INLINE u8 TItem::get_item_group() {
    return this->item_group;
}

SHARED_INLINE s32 TItem::is_equipped() {
    return test_item_flags(ITEM_FLAG_EQUIPPABLE) != 0 && test_item_flags(ITEM_FLAG_EQUIPPED) != 0;
}

SHARED_INLINE s32 TItem::is_stackable() {
    return is_item_stackable(get_item_type(), get_item_group());
}

inline void on_inventory_item_added(TItem *item) {}

SHARED_INLINE void TItem::show() {
    item_flags &= ~ITEM_FLAG_HIDDEN;
}

SHARED_INLINE void TItem::hide() {
    item_flags |= ITEM_FLAG_HIDDEN;
}

SHARED_INLINE int TItem::is_hidden() {
    return item_flags & ITEM_FLAG_HIDDEN;
}

SHARED_INLINE u8 TItem::get_item_type() {
    return item_type;
}

SHARED_INLINE u16 TItem::get_owner_client() {
    return owner_client_id;
}

SHARED_INLINE s8 TItem::get_mode() {
    return mode;
}

SHARED_INLINE int TItem::is_at_tekker() {
    return test_item_flags(ITEM_FLAG_AT_TEKKER);
}

SHARED_INLINE void TItem::add_item_flags(u32 mask) {
    item_flags |= mask;
}

SHARED_INLINE void TItem::clear_item_flags(u32 mask) {
    item_flags &= ~mask;
}

SHARED_INLINE u32 TItem::test_item_flags(u32 mask) {
    return item_flags & mask;
}

SHARED_INLINE u8 TItem::get_motion_type() {
    return 0;
}

SHARED_INLINE s8 TItem::get_attach_slot() {
    return 0;
}

#endif
