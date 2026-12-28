#ifndef PSO_PLAYER_TOBJPLAYERFLOORINLINE_H
#define PSO_PLAYER_TOBJPLAYERFLOORINLINE_H

#include "pso/player/TObjPlayer.h"
#include "pso/player/PlayerSlots.h"

// Defined inline for TObjAction.cpp, which holds the game's copies, and the files that include this header; the other
// callers of the two SHARED_INLINE ones call them.
SHARED_INLINE s32 TObjPlayer::get_floor() {
    return current_floor;
}

inline s32 TObjPlayer::get_player_count() {
    return lobby_player_count;
}

SHARED_INLINE TItem *TObjPlayer::get_equipped_weapon() {
    return get_slot_value(equipped_items.items, EQUIP_SLOT_WEAPON);
}

#endif
