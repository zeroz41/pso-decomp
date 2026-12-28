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

#endif
