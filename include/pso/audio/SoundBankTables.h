#ifndef PSO_AUDIO_SOUND_BANK_TABLES_H
#define PSO_AUDIO_SOUND_BANK_TABLES_H
#include "types.h"

// Sound banks, named after their files (<name>.proj/.pool/.sdir/.samp, four files per bank in sound_bank_filenames).
enum sound_bank_id {
    SOUND_BANK_PLAYER = 0,
    SOUND_BANK_WEAPON = 1,
    SOUND_BANK_TECHNIC = 2,
    SOUND_BANK_SYSTEM = 3,
    SOUND_BANK_A_ENEMY = 4,
    SOUND_BANK_A_ENV = 5,
    SOUND_BANK_B1_ENEMY = 6,
    SOUND_BANK_B2_ENEMY = 7,
    SOUND_BANK_B3_ENEMY = 8,
    SOUND_BANK_B4_ENEMY = 9,
    SOUND_BANK_B5_ENEMY = 10,
    SOUND_BANK_B6_ENEMY = 11,
    SOUND_BANK_B7_ENEMY = 12,
    SOUND_BANK_B81_ENEMY = 13,
    SOUND_BANK_B82_ENEMY = 14,
    SOUND_BANK_C_ENEMY = 15,
    SOUND_BANK_C_ENV = 16,
    SOUND_BANK_CITY = 17,
    SOUND_BANK_D1_ENEMY = 18,
    SOUND_BANK_D1_ENV = 19,
    SOUND_BANK_D2_ENEMY = 20,
    SOUND_BANK_D2_ENV = 21,
    SOUND_BANK_F_ENEMY = 22,
    SOUND_BANK_F_ENV = 23,
    SOUND_BANK_J_ENEMY = 24,
    SOUND_BANK_J_ENV = 25,
    SOUND_BANK_M_ENEMY = 26,
    SOUND_BANK_M_ENV = 27,
    SOUND_BANK_NB_ENEMY = 28,
    SOUND_BANK_NB_ENV = 29,
    SOUND_BANK_T_ENEMY = 30,
    SOUND_BANK_T_ENV = 31,
    SOUND_BANK_V1_ENEMY = 32,
    SOUND_BANK_V1_ENV = 33,
    SOUND_BANK_V2_ENEMY = 34,
    SOUND_BANK_V2_ENV = 35,
    SOUND_BANK_W_ENEMY = 36,
    SOUND_BANK_W_ENV = 37,
    SOUND_BANK_COUNT = 38,
};

// Sound bank sets of sound_bank_load_routes, one per floor kind (floor_sound_bank_table); SOUND_ROUTE_COMMON loads
// the banks every floor keeps.
enum sound_bank_route_id {
    SOUND_ROUTE_COMMON = 0,
    SOUND_ROUTE_CITY = 1,
    SOUND_ROUTE_FOREST = 2,
    SOUND_ROUTE_DRAGON = 3,
    SOUND_ROUTE_CAVE = 4,
    SOUND_ROUTE_DE_ROL_LE = 5,
    SOUND_ROUTE_MINE = 6,
    SOUND_ROUTE_VOL_OPT = 7,
    SOUND_ROUTE_RUINS = 8,
    SOUND_ROUTE_DARK_FALZ = 9,
    SOUND_ROUTE_BATTLE1 = 10,
    SOUND_ROUTE_BATTLE2 = 11,
    SOUND_ROUTE_JUNGLE = 12,
    SOUND_ROUTE_GAL_GRYPHON = 13,
    SOUND_ROUTE_VR_TEMPLE = 14,
    SOUND_ROUTE_VR_SPACESHIP = 15,
    SOUND_ROUTE_SEABED = 16,
    SOUND_ROUTE_OLGA_FLOW = 17,
    SOUND_ROUTE_BARBA_RAY = 18,
    SOUND_ROUTE_SEASIDE_NIGHT = 19,
    SOUND_ROUTE_TOWER = 20,
    SOUND_ROUTE_GOL_DRAGON = 21,
    SOUND_ROUTE_COUNT = 22,
};

// What resolve_sound_effect_bank takes as the bank of a sound effect: the banks every floor keeps have one range
// each, the others one range per sound_bank_route_id (the floor's <area>_enemy and <area>_env banks; the extra set
// holds only Olga Flow's second enemy bank, b82_enemy).
enum sound_effect_group_id {
    SOUND_EFFECT_GROUP_PLAYER = 0,
    SOUND_EFFECT_GROUP_WEAPON = 1,
    SOUND_EFFECT_GROUP_TECHNIC = 2,
    SOUND_EFFECT_GROUP_AREA_ENEMY = 3,
    SOUND_EFFECT_GROUP_AREA_ENV = 4,
    SOUND_EFFECT_GROUP_SYSTEM = 5,
    SOUND_EFFECT_GROUP_AREA_ENEMY_EXTRA = 6,
    SOUND_EFFECT_GROUP_COUNT = 7,
};

struct SoundEffectRange {
    s32 start;
    s32 end;
};

struct SoundEffectBankRoutes {
    SoundEffectRange *common[SOUND_EFFECT_GROUP_COUNT];
    SoundEffectRange *area_effects[SOUND_ROUTE_COUNT];
    SoundEffectRange *area_backgrounds[SOUND_ROUTE_COUNT];
    SoundEffectRange *extra_effects[SOUND_ROUTE_COUNT];
};

extern "C" {
extern u32 sound_bank_file_sizes[153];
extern const char *sound_bank_filenames[153];
extern u16 sound_bank_file_crc16[152];
extern SoundEffectBankRoutes sound_effect_bank_range_routes;
extern u16 sound_bank_file_indices[SOUND_BANK_COUNT][4];
extern s16 *sound_bank_load_routes[SOUND_ROUTE_COUNT];
extern u16 sound_bank_group_ids[SOUND_BANK_COUNT];
}
#endif
