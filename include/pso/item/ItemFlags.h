#ifndef PSO_ITEM_ITEMFLAGS_H
#define PSO_ITEM_ITEMFLAGS_H

// TItem::item_flags and TPlyInventoryItem::m_flags bits.
enum {
    ITEM_FLAG_EQUIPPABLE = 0x4,
    ITEM_FLAG_EQUIPPED = 0x8,
    ITEM_FLAG_CONSUMABLE = 0x10,
    ITEM_FLAG_HIDDEN = 0x40,        // the owner is not drawn, so neither is the item
    ITEM_FLAG_AT_TEKKER = 0x80,     // handed to the tekker for judging
    ITEM_FLAG_KILL_COUNTER = 0x100, // kill_count counts kills (sealed weapons)
    ITEM_FLAG_UNSEALED = 0x200,     // the kill count reached its target
    ITEM_FLAG_WRAPPED = 0x400,      // shown as a present box until unwrapped
};

#endif
