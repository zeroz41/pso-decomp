#ifndef PSO_PLAYER_TOBJPLAYERITEMINLINE_H
#define PSO_PLAYER_TOBJPLAYERITEMINLINE_H

// TObjPlayer accessors that the item code uses, included at the end of TObjPlayer.h.

#include "pso/player/TObjPlayer.h"

inline s32 TObjPlayer::are_items_hidden() {
    return check_flag(STATE_FLAG_ITEMS_HIDDEN);
}

inline TItem *TObjPlayer::get_equipped_item(s32 slot) {
    return get_slot_value(equipped_items.items, slot);
}

inline s32 TObjPlayer::is_script_controlled() {
    return this->control_state == CONTROL_STATE_SCRIPT;
}

inline TItem *TObjPlayer::get_equipped_mag() {
    return get_slot_value(equipped_items.items, EQUIP_SLOT_MAG);
}

inline TItem *TObjPlayer::get_equipped_shield() {
    return get_slot_value(equipped_items.items, EQUIP_SLOT_SHIELD);
}

inline TItem *TObjPlayer::get_equipped_armor() {
    return get_slot_value(equipped_items.items, EQUIP_SLOT_ARMOR);
}

inline int TObjPlayer::is_frozen() {
    return (state_flags & STATE_FLAG_FROZEN) != 0;
}

inline s32 TObjPlayer::get_photon_blast_charge() {
    return photon_blast_gauge.get_charge();
}

#endif
