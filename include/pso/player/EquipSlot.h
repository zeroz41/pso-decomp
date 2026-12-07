#ifndef PSO_PLAYER_EQUIPSLOT_H
#define PSO_PLAYER_EQUIPSLOT_H

// The slots of TObjPlayer::equipped_items; an equippable item names its slot with
// TItem::get_attach_slot. No item class attaches to the slots without a name here.
enum equip_slot {
    EQUIP_SLOT_MAG = 1,
    EQUIP_SLOT_ARMOR = 2,
    EQUIP_SLOT_SHIELD = 3,
    EQUIP_SLOT_WEAPON = 6,
    EQUIP_SLOT_UNIT_1 = 9,
    EQUIP_SLOT_UNIT_2 = 10,
    EQUIP_SLOT_UNIT_3 = 11,
    EQUIP_SLOT_UNIT_4 = 12,
    EQUIP_SLOT_COUNT = 13,
};

#endif
