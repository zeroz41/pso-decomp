#ifndef PSO_ITEM_TITEMINLINE_H
#define PSO_ITEM_TITEMINLINE_H

// TItem accessors, defined inline for the files that include this header.

#include "pso/item/TItem.h"

SHARED_INLINE u8 TItem::get_item_group() {
    return this->item_group;
}

SHARED_INLINE s32 TItem::is_equipped() {
    return test_item_flags(ITEM_FLAG_EQUIPPABLE) != 0 && test_item_flags(ITEM_FLAG_EQUIPPED) != 0;
}

inline s32 TItem::is_stackable() {
    return is_item_stackable(get_item_type(), get_item_group());
}

inline void on_inventory_item_added(TItem *item) {}

inline void TItem::show() {
    item_flags &= ~ITEM_FLAG_HIDDEN;
}

inline void TItem::hide() {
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

inline void TItem::add_item_flags(u32 mask) {
    item_flags |= mask;
}

inline void TItem::clear_item_flags(u32 mask) {
    item_flags &= ~mask;
}

inline u32 TItem::test_item_flags(u32 mask) {
    return item_flags & mask;
}

inline u8 TItem::get_motion_type() {
    return 0;
}

inline s8 TItem::get_attach_slot() {
    return 0;
}

#endif
