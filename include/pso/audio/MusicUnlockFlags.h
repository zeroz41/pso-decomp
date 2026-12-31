#ifndef PSO_AUDIO_MUSICUNLOCKFLAGS_H
#define PSO_AUDIO_MUSICUNLOCKFLAGS_H

#include "types.h"

// Songs of the options jukebox, one music flag each, in the order of bgm_adx_filename_table (named after their
// stream files; an _N/_B pair is an area's normal and battle music: SHIP = Ruins, RUIN = VR Temple, SPACE = VR
// Spaceship. DARK_B1/DARK_B2 are the two parts of the Dark Falz program music).
enum music_track_id {
    MUSIC_TITLE = 0,
    MUSIC_OPENING = 1,
    MUSIC_ADVR = 2,
    MUSIC_CHARA = 3,
    MUSIC_LOBBY = 4,
    MUSIC_CITY = 5,
    MUSIC_GUILD = 6,
    MUSIC_MEDICAL = 7,
    MUSIC_SHOP = 8,
    MUSIC_SOUTOKU = 9,
    MUSIC_FOREST_N = 10,
    MUSIC_FOREST_B = 11,
    MUSIC_DRAGON = 12,
    MUSIC_CAVE_N = 13,
    MUSIC_CAVE_B = 14,
    MUSIC_DELO = 15,
    MUSIC_MACHINE_N = 16,
    MUSIC_MACHINE_B = 17,
    MUSIC_VOL_OPT1 = 18,
    MUSIC_VOL_OPT2 = 19,
    MUSIC_SHIP_N = 20,
    MUSIC_SHIP_B = 21,
    MUSIC_DARK_B1 = 22,
    MUSIC_DARK_B2 = 23,
    MUSIC_DARK1 = 24,
    MUSIC_DARK2 = 25,
    MUSIC_DUEL1 = 26,
    MUSIC_DUEL2 = 27,
    MUSIC_VALENTINE = 28,
    MUSIC_EASTER = 29,
    MUSIC_EPI1 = 30,
    MUSIC_EPI2 = 31,
    MUSIC_ENDING = 32,
    MUSIC_CUBE_OPENING = 33,
    MUSIC_LABO = 34,
    MUSIC_RUIN_N = 35, // R_N.adx
    MUSIC_RUIN_B = 36,
    MUSIC_DELO2 = 37,
    MUSIC_SPACE_N = 38, // S_N.adx
    MUSIC_SPACE_B = 39,
    MUSIC_DRAGON2 = 40,
    MUSIC_JUNGLE_N = 41, // J_N.adx
    MUSIC_JUNGLE_B = 42,
    MUSIC_GRYPHON = 43,
    MUSIC_SEABED_N = 44, // W_N.adx
    MUSIC_SEABED_B = 45,
    MUSIC_PROTO1 = 46,
    MUSIC_PROTO2 = 47,
    MUSIC_CUBE_ENDING = 48,
    MUSIC_TRACK_COUNT = 49,
};

u32 *get_flag_word_mask(s32 flag, u32 *mask);
void unlock_sequencer_flag(s32 program);
void unlock_music_flag(s32 flag);
s32 check_flag_index_set(s32 flag);
s32 is_music_flag_unlocked_stub(s32 idx);
const char *get_bgm_filename(s32 index);

const char *get_option_table_entry(s32 idx);

struct MusicFlagLink {
    s32 flag;
    s32 linked;
};

void update_all_zones(const char *filename);

#endif
