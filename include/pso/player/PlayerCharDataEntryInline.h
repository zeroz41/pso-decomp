#ifndef PSO_PLAYER_PLAYERCHARDATAENTRYINLINE_H
#define PSO_PLAYER_PLAYERCHARDATAENTRYINLINE_H

// PlayerCharDataEntry's members, defined inline for the player files that include this header.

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

SHARED_INLINE PlayerCharDataEntry::PlayerCharDataEntry() {
    role = 0;
}

#endif
