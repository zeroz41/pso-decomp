#ifndef PSO_QUEST_QUESTSTORYFLAGS_H
#define PSO_QUEST_QUESTSTORYFLAGS_H

#include "types.h"
#include "pso/system/Difficulty.h"

// The quest story flags: 1024 bits per difficulty. A bank is a difficulty; the functions without
// a bank use game_difficulty_selection. Flags out of range read as -1 and are not written.

// Story flag ids the game code itself sets or reads (quest scripts use many more).
enum story_flag_id {
    STORY_FLAG_FOREST_REACHED = 0x14,     // set when the Forest 1 area starts
    STORY_FLAG_DRAGON_APPEARED = 0x16,    // set when the Dragon is created
    STORY_FLAG_DRAGON_DEFEATED = 0x17,    // first online quest tier
    STORY_FLAG_CAVE_REACHED = 0x1E,       // set when the Cave 1 area starts outside quests
    STORY_FLAG_DE_ROL_LE_DEFEATED = 0x20, // second online quest tier
    STORY_FLAG_MINE_REACHED = 0x28,       // set when the Mine 1 area starts outside quests
    STORY_FLAG_VOL_OPT_APPEARED = 0x29,   // set when Vol Opt is created
    STORY_FLAG_VOL_OPT_DEFEATED = 0x2A,   // third online quest tier
    // The three monuments (TOMonumentAncient02) of the forest, the cave and the mine; each puts
    // out one light of the sealed ruins door (TODoorVoShip).
    STORY_FLAG_FOREST_MONUMENT = 0x2C,
    STORY_FLAG_CAVE_MONUMENT = 0x2D,
    STORY_FLAG_MINE_MONUMENT = 0x2E,
    STORY_FLAG_RUINS_SEAL_OPEN = 0x2F, // set once all three monuments are; the door lets players through
    STORY_FLAG_RUINS_REACHED = 0x30,   // set when the Ruins 1 area starts or its main warp unlocks
    // Dark Falz (TBoss4DarkFalz): a form's flag is set when the form starts and when it dies.
    STORY_FLAG_DARK_FALZ_FIRST_FORM_APPEARED = 0x32, // set when the intro ends
    STORY_FLAG_DARK_FALZ_FIRST_FORM_DEFEATED =
        0x33, // set when the first form dies (start_demo1); fourth online quest tier
    STORY_FLAG_DARK_FALZ_SECOND_FORM_APPEARED = 0x34, // set when the second form is created
    STORY_FLAG_DARK_FALZ_SECOND_FORM_DEFEATED = 0x35, // Normal: unlocks the next difficulty (TLevelSelect)
    STORY_FLAG_DARK_FALZ_THIRD_FORM_APPEARED = 0x36,  // set when the third form is created
    STORY_FLAG_DARK_FALZ_THIRD_FORM_DEFEATED = 0x37,  // Hard, Very Hard: unlocks the next difficulty
    // Episode 2. The area flags are set when the area starts outside offline quests.
    STORY_FLAG_VR_TEMPLE_BETA_REACHED = 0x4B,
    STORY_FLAG_BARBA_RAY_DEFEATED = 0x4C,
    STORY_FLAG_VR_SPACESHIP_BETA_REACHED = 0x4E,
    STORY_FLAG_GOL_DRAGON_DEFEATED = 0x4F,
    STORY_FLAG_CENTRAL_CONTROL_AREA_REACHED = 0x51,
    STORY_FLAG_GAL_GRYPHON_DEFEATED = 0x52,
    STORY_FLAG_SEABED_UPPER_REACHED = 0x54,
    STORY_FLAG_SEABED_LOWER_REACHED = 0x55,
    STORY_FLAG_OLGA_FLOW_APPEARED = 0x56, // set when the appearance demo starts
    STORY_FLAG_OLGA_FLOW_DEFEATED = 0x57, // any difficulty: unlocks the next one (TLevelSelect)
    // The boss thanks (TBoss4Thanks, TBoss6Thanks). READY is set when the boss dies above Normal,
    // not in a one-player offline game, while a player has one of the listed items; the thanks
    // object is created while READY is set and SHOWN is not, and sets SHOWN when it goes. The
    // lobby clears all four (lobby_story_flag_clear_list).
    STORY_FLAG_DARK_FALZ_THANKS_READY = 0x97,
    STORY_FLAG_OLGA_FLOW_THANKS_READY = 0x98,
    STORY_FLAG_DARK_FALZ_THANKS_SHOWN = 0x99,
    STORY_FLAG_OLGA_FLOW_THANKS_SHOWN = 0x9A,
    // Set when the Episode 1 secret ending is requested (every story quest cleared); it is not
    // requested again while the flag is set.
    STORY_FLAG_EPISODE1_SECRET_ENDING_SEEN = 0x3FE,
};

// The quest story flags of each difficulty (command 6x6F carries a copy).
extern u8 quest_story_flags_by_difficulty[DIFFICULTY_COUNT][128];

// Copies the story flags into the character save record of client 0.
void save_quest_story_flags(void);
s32 get_story_flag_in_bank(s32 bank, s32 flag);
s32 get_story_flag(s32 flag);
void clear_story_flag_in_bank(s32 bank, s32 flag);
void clear_story_flag(s32 flag);
void set_story_flag_in_bank(s32 bank, s32 flag);
// Online, sends the flag to the other players (6x75) instead of setting it.
void set_story_flag_in_bank_or_send_quest_flag(s32 bank, s32 flag);
void set_story_flag(s32 flag);
// Online, sends the flag to the other players (6x75) instead of setting it.
void set_story_flag_or_send_quest_flag(s32 flag);
// In split screen, loads the story flags of the client the first view follows.
void load_view_player_story_flags(void);
// The boss thanks flags, -1 ends the list.
extern const s32 lobby_story_flag_clear_list[6];
// Clears the flags of lobby_story_flag_clear_list.
void clear_story_flag_list(void);
void clear_story_flag_list_and_reload(void);
// Copies the story flags from the character save record of client.
void load_quest_story_flags(u16 client);
void clear_all_story_flags(void);

#endif
