#ifndef PSO_PLAYER_TOBJPLAYERFLOORINLINE_H
#define PSO_PLAYER_TOBJPLAYERFLOORINLINE_H

#include "pso/player/TObjPlayer.h"
#include "pso/player/PlayerSlots.h"

// Included at the end of TObjPlayer.h. TObjAction.cpp holds the game's copies.
inline s32 TObjPlayer::get_floor() {
    return current_floor;
}

inline s32 TObjPlayer::get_player_count() {
    return lobby_player_count;
}

inline TItem *TObjPlayer::get_equipped_weapon() {
    return get_slot_value(equipped_items.items, EQUIP_SLOT_WEAPON);
}

#endif
