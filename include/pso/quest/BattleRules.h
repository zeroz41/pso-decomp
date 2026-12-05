#ifndef PSO_QUEST_BATTLE_RULES_H
#define PSO_QUEST_BATTLE_RULES_H

#include "types.h"

// Battle rule values (BattleRules / LobbyRuleSettings fields), read by apply_battle_rules_to_players,
// TItemDrop and the respawn checks.
enum weapon_and_armor_mode_id {
    WEAPON_AND_ARMOR_MODE_ALLOW = 0,
    WEAPON_AND_ARMOR_MODE_CLEAR_AND_ALLOW = 1, // inventory weapons and armor cleared
    WEAPON_AND_ARMOR_MODE_FORBID_ALL = 2,      // also cleared; drops removed, weapons can't be switched in
    WEAPON_AND_ARMOR_MODE_FORBID_RARES = 3,    // also cleared; rare drops removed
};

enum tech_disk_mode_id {
    TECH_DISK_MODE_ALLOW = 0,
    TECH_DISK_MODE_FORBID_ALL = 1,  // techniques removed, disk drops removed
    TECH_DISK_MODE_LIMIT_LEVEL = 2, // techniques capped at max_tech_level
};

enum mag_mode_id {
    MAG_MODE_ALLOW = 0,
    MAG_MODE_FORBID = 1, // mags cleared, drops removed
};

enum tool_mode_id {
    TOOL_MODE_ALLOW = 0,
    TOOL_MODE_CLEAR_AND_ALLOW = 1, // tools cleared
    TOOL_MODE_FORBID_ALL = 2,      // also cleared; drops removed, items can't be used
};

enum trap_mode_id {
    TRAP_MODE_DEFAULT = 0,
    TRAP_MODE_ALL_PLAYERS = 1, // trap_counts handed to every player
};

enum respawn_mode_id {
    RESPAWN_MODE_ALLOW = 0,
    RESPAWN_MODE_FORBID = 1,
    RESPAWN_MODE_LIMIT_LIVES = 2, // lives limit the respawns
};

enum meseta_mode_id {
    MESETA_MODE_ALLOW = 0,
    MESETA_MODE_FORBID_ALL = 1,      // meseta set to 0, drops removed
    MESETA_MODE_CLEAR_AND_ALLOW = 2, // meseta set to 0, pickups count for the score
};

struct BattleRules {
    u8 tech_disk_mode;
    u8 weapon_and_armor_mode;
    u8 mag_mode;
    u8 tool_mode;
    u8 trap_mode;
    u8 unused_F817;
    u8 respawn_mode;
    u8 replace_char;
    u8 drop_weapon;
    u8 is_teams;
    u8 hide_target_reticle;
    u8 meseta_mode;
    s8 death_level_up;
    s8 trap_counts[4];
    u8 enable_sonar;
    s8 sonar_count;
    u8 forbid_scape_dolls;
    u32 pad_14;
    u32 lives;
    u32 max_tech_level;
    u32 char_level;
    u32 time_limit;
    s16 death_tech_level_up;
    u8 unused_2A[2];
};

extern "C" {
extern BattleRules battle_rules;
}

#endif
