#ifndef PSO_PLAYER_PLAYERCHARDATAENTRYINLINE_H
#define PSO_PLAYER_PLAYERCHARDATAENTRYINLINE_H

// PlayerCharDataEntry's inline members, included at the end of PlayerCharDataEntry.h.

#include "pso/player/PlayerCharDataEntry.h"

inline int PlayerCharDataEntry::has_character() {
    return flags.test_flags_any(1);
}

inline PlayerGuildCardTag *PlayerCharDataEntry::get_lobby_header() {
    return &lobby_header;
}

inline TPlyCharData *PlayerCharDataEntry::get_char_data() {
    return &char_data;
}

inline s32 PlayerCharDataEntry::get_role() {
    return role;
}

inline PlayerCharDataEntry::PlayerCharDataEntry() {
    role = 0;
}

#endif
