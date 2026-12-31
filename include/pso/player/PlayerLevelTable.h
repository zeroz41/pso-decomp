#ifndef PSO_PLAYER_PLAYERLEVELTABLE_H
#define PSO_PLAYER_PLAYERLEVELTABLE_H

#include "types.h"
#include <stddef.h>

struct stats;
struct player_stats;
class TObjPlayer;

// One level of a class's growth table: stat gains and the experience the level needs.
struct PlayerLevelTableRow {
    u8 growth[6]; // atp, mst, evp, hp, dfp, ata
    u8 reserved[2];
    s32 experience;

    u8 get_ata_growth() const;
    u8 get_dfp_growth() const;
    u8 get_hp_growth() const;
    u8 get_evp_growth() const;
    u8 get_mst_growth() const;
    u8 get_atp_growth() const;
    s32 get_exp_threshold() const;
};

LAYOUT_ASSERT(PlayerLevelTableRowSize, sizeof(PlayerLevelTableRow) == 0xC);
LAYOUT_ASSERT(PlayerLevelTableExperienceOffset, offsetof(PlayerLevelTableRow, experience) == 0x8);

PlayerLevelTableRow *get_ply_level_table_row(s8 class_index, s32 level);
void load_ply_level_tbl(void);
void free_ply_level_tbl(void);
// The experience the player's class needs for the top level.
s32 get_class_max_exp(TObjPlayer *player);

const stats *get_class_base_stats(s8 class_index);
const player_stats *get_class_stat_caps(s8 class_index);
void apply_class_level_growth(s8 class_index, s32 level, stats *out);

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
