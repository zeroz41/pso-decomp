#ifndef PSO_PLAYER_PLAYERLEVELTABLEROWINLINE_H
#define PSO_PLAYER_PLAYERLEVELTABLEROWINLINE_H

// PlayerLevelTableRow's accessors, defined inline for the player files that include this header.

inline u8 PlayerLevelTableRow::get_ata_growth() const {
    return growth[5];
}

inline u8 PlayerLevelTableRow::get_dfp_growth() const {
    return growth[4];
}

inline u8 PlayerLevelTableRow::get_hp_growth() const {
    return growth[3];
}

inline u8 PlayerLevelTableRow::get_evp_growth() const {
    return growth[2];
}

inline u8 PlayerLevelTableRow::get_mst_growth() const {
    return growth[1];
}

inline u8 PlayerLevelTableRow::get_atp_growth() const {
    return growth[0];
}

inline s32 PlayerLevelTableRow::get_exp_threshold() const {
    return experience;
}

#endif
