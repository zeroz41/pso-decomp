#ifndef PSO_PLAYER_TOBJPLAYERITEMINLINE_H
#define PSO_PLAYER_TOBJPLAYERITEMINLINE_H

#include "pso/player/TObjPlayer.h"

// TObjPlayer accessors that the item code uses, defined inline for TItem.cpp and the player files.

SHARED_INLINE s32 TObjPlayer::are_items_hidden() {
    return check_flag(0x20000);
}

SHARED_INLINE TItem *TObjPlayer::get_equipped_item(s32 slot) {
    return get_slot_value(equipped_items.items, slot);
}

SHARED_INLINE s32 TObjPlayer::is_script_controlled() {
    return this->control_state == CONTROL_STATE_SCRIPT;
}

SHARED_INLINE TItem *TObjPlayer::get_equipped_mag() {
    return get_slot_value(equipped_items.items, EQUIP_SLOT_MAG);
}

SHARED_INLINE TItem *TObjPlayer::get_equipped_shield() {
    return get_slot_value(equipped_items.items, EQUIP_SLOT_SHIELD);
}

SHARED_INLINE TItem *TObjPlayer::get_equipped_armor() {
    return get_slot_value(equipped_items.items, EQUIP_SLOT_ARMOR);
}

inline int TObjPlayer::is_frozen() {
    return (state_flags & 0x200) != 0;
}

SHARED_INLINE s32 TObjPlayer::get_photon_blast_charge() {
    return photon_blast_gauge.get_charge();
}

#endif
