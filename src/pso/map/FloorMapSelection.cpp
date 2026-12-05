#include "types.h"
#include <stdlib.h>
#include <string.h>
#include "pso/map/FloorMapSelection.h"
#include "pso/map/Episode.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/map/FloorArea.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/system/GameModeQueries.h"
#include "pso/ui/hud/SplitScreenQuery.h"
#include "pso/system/MainPhase.h"

FloorMapSelection floor_map_registry[FLOOR_COUNT];

// File names of the floor maps: the first three are the sky model extensions
// TSceneSora::load_sky_resources passes to replace_file_extension, the rest
// are the per-floor map name lists (pointed to by the tables in FloorWaveEvents.cpp).
extern const char sky_model_ext_s_njm[] = "s.njm";
extern const char sky_model_ext_sm_gj[] = "sm.gj";
extern const char sky_model_ext_s_gj[] = "s.gj";
extern const char floor_map_name_city00[] = "map_city00";
extern const char floor_map_name_city00_00[] = "map_city00_00";
extern const char floor_map_name_forest01[] = "map_forest01";
extern const char floor_map_name_forest02[] = "map_forest02";
extern const char floor_map_name_cave01[] = "map_cave01";
extern const char floor_map_name_cave01_00[] = "map_cave01_00";
extern const char floor_map_name_cave01_01[] = "map_cave01_01";
extern const char floor_map_name_cave01_02[] = "map_cave01_02";
extern const char floor_map_name_cave01_03[] = "map_cave01_03";
extern const char floor_map_name_cave01_04[] = "map_cave01_04";
extern const char floor_map_name_cave01_05[] = "map_cave01_05";
extern const char floor_map_name_cave02[] = "map_cave02";
extern const char floor_map_name_cave02_00[] = "map_cave02_00";
extern const char floor_map_name_cave02_01[] = "map_cave02_01";
extern const char floor_map_name_cave02_02[] = "map_cave02_02";
extern const char floor_map_name_cave02_03[] = "map_cave02_03";
extern const char floor_map_name_cave02_04[] = "map_cave02_04";
extern const char floor_map_name_cave03[] = "map_cave03";
extern const char floor_map_name_cave03_00[] = "map_cave03_00";
extern const char floor_map_name_cave03_01[] = "map_cave03_01";
extern const char floor_map_name_cave03_02[] = "map_cave03_02";
extern const char floor_map_name_cave03_03[] = "map_cave03_03";
extern const char floor_map_name_cave03_04[] = "map_cave03_04";
extern const char floor_map_name_cave03_05[] = "map_cave03_05";
extern const char floor_map_name_machine01[] = "map_machine01";
extern const char floor_map_name_machine01_00[] = "map_machine01_00";
extern const char floor_map_name_machine01_01[] = "map_machine01_01";
extern const char floor_map_name_machine01_02[] = "map_machine01_02";
extern const char floor_map_name_machine01_03[] = "map_machine01_03";
extern const char floor_map_name_machine01_04[] = "map_machine01_04";
extern const char floor_map_name_machine01_05[] = "map_machine01_05";
extern const char floor_map_name_machine02[] = "map_machine02";
extern const char floor_map_name_machine02_00[] = "map_machine02_00";
extern const char floor_map_name_machine02_01[] = "map_machine02_01";
extern const char floor_map_name_machine02_02[] = "map_machine02_02";
extern const char floor_map_name_machine02_03[] = "map_machine02_03";
extern const char floor_map_name_machine02_04[] = "map_machine02_04";
extern const char floor_map_name_machine02_05[] = "map_machine02_05";
extern const char floor_map_name_ancient01[] = "map_ancient01";
extern const char floor_map_name_ancient01_00[] = "map_ancient01_00";
extern const char floor_map_name_ancient01_01[] = "map_ancient01_01";
extern const char floor_map_name_ancient01_02[] = "map_ancient01_02";
extern const char floor_map_name_ancient01_03[] = "map_ancient01_03";
extern const char floor_map_name_ancient01_04[] = "map_ancient01_04";
extern const char floor_map_name_ancient02[] = "map_ancient02";
extern const char floor_map_name_ancient02_00[] = "map_ancient02_00";
extern const char floor_map_name_ancient02_01[] = "map_ancient02_01";
extern const char floor_map_name_ancient02_02[] = "map_ancient02_02";
extern const char floor_map_name_ancient02_03[] = "map_ancient02_03";
extern const char floor_map_name_ancient02_04[] = "map_ancient02_04";
extern const char floor_map_name_ancient03[] = "map_ancient03";
extern const char floor_map_name_ancient03_00[] = "map_ancient03_00";
extern const char floor_map_name_ancient03_01[] = "map_ancient03_01";
extern const char floor_map_name_ancient03_02[] = "map_ancient03_02";
extern const char floor_map_name_ancient03_03[] = "map_ancient03_03";
extern const char floor_map_name_ancient03_04[] = "map_ancient03_04";
extern const char floor_map_name_boss01[] = "map_boss01";
extern const char floor_map_name_boss02[] = "map_boss02";
extern const char floor_map_name_boss03[] = "map_boss03";
extern const char floor_map_name_darkfalz00[] = "map_darkfalz00";
extern const char floor_map_name_lobby_01[] = "map_lobby_01";
extern const char floor_map_name_lobby_02[] = "map_lobby_02";
extern const char floor_map_name_lobby_03[] = "map_lobby_03";
extern const char floor_map_name_lobby_04[] = "map_lobby_04";
extern const char floor_map_name_lobby_05[] = "map_lobby_05";
extern const char floor_map_name_lobby_06[] = "map_lobby_06";
extern const char floor_map_name_lobby_07[] = "map_lobby_07";
extern const char floor_map_name_lobby_08[] = "map_lobby_08";
extern const char floor_map_name_lobby_09[] = "map_lobby_09";
extern const char floor_map_name_lobby_10[] = "map_lobby_10";
extern const char floor_map_name_lobby_red_be00[] = "map_lobby_red_be00";
extern const char floor_map_name_lobby_yellow_be00[] = "map_lobby_yellow_be00";
extern const char floor_map_name_lobby_green_be00[] = "map_lobby_green_be00";
extern const char floor_map_name_soccer11[] = "map_soccer11";
extern const char floor_map_name_soccer12[] = "map_soccer12";
extern const char floor_map_name_vs01[] = "map_vs01";
extern const char floor_map_name_vs01_00[] = "map_vs01_00";
extern const char floor_map_name_vs01_01[] = "map_vs01_01";
extern const char floor_map_name_vs01_02[] = "map_vs01_02";
extern const char floor_map_name_vs02[] = "map_vs02";
extern const char floor_map_name_vs02_00[] = "map_vs02_00";
extern const char floor_map_name_vs02_01[] = "map_vs02_01";
extern const char floor_map_name_vs02_02[] = "map_vs02_02";
extern const char floor_map_name_labo00[] = "map_labo00";
extern const char floor_map_name_labo00_00[] = "map_labo00_00";
extern const char floor_map_name_space01[] = "map_space01";
extern const char floor_map_name_space01_00[] = "map_space01_00";
extern const char floor_map_name_space01_01[] = "map_space01_01";
extern const char floor_map_name_space01_02[] = "map_space01_02";
extern const char floor_map_name_space02[] = "map_space02";
extern const char floor_map_name_space02_00[] = "map_space02_00";
extern const char floor_map_name_space02_01[] = "map_space02_01";
extern const char floor_map_name_space02_02[] = "map_space02_02";
extern const char floor_map_name_ruins01[] = "map_ruins01";
extern const char floor_map_name_ruins01_00[] = "map_ruins01_00";
extern const char floor_map_name_ruins01_01[] = "map_ruins01_01";
extern const char floor_map_name_ruins01_02[] = "map_ruins01_02";
extern const char floor_map_name_ruins02[] = "map_ruins02";
extern const char floor_map_name_ruins02_00[] = "map_ruins02_00";
extern const char floor_map_name_ruins02_01[] = "map_ruins02_01";
extern const char floor_map_name_ruins02_02[] = "map_ruins02_02";
extern const char floor_map_name_jungle01[] = "map_jungle01";
extern const char floor_map_name_jungle01_00[] = "map_jungle01_00";
extern const char floor_map_name_jungle02[] = "map_jungle02";
extern const char floor_map_name_jungle02_00[] = "map_jungle02_00";
extern const char floor_map_name_jungle03[] = "map_jungle03";
extern const char floor_map_name_jungle03_00[] = "map_jungle03_00";
extern const char floor_map_name_jungle04[] = "map_jungle04";
extern const char floor_map_name_jungle04_00[] = "map_jungle04_00";
extern const char floor_map_name_jungle04_01[] = "map_jungle04_01";
extern const char floor_map_name_jungle04_02[] = "map_jungle04_02";
extern const char floor_map_name_jungle05[] = "map_jungle05";
extern const char floor_map_name_jungle05_00[] = "map_jungle05_00";
extern const char floor_map_name_jungle06[] = "map_jungle06";
extern const char floor_map_name_jungle06_00[] = "map_jungle06_00";
extern const char floor_map_name_jungle07[] = "map_jungle07";
extern const char floor_map_name_jungle07_00[] = "map_jungle07_00";
extern const char floor_map_name_jungle07_01[] = "map_jungle07_01";
extern const char floor_map_name_jungle07_02[] = "map_jungle07_02";
extern const char floor_map_name_jungle07_03[] = "map_jungle07_03";
extern const char floor_map_name_jungle07_04[] = "map_jungle07_04";
extern const char floor_map_name_seabed01[] = "map_seabed01";
extern const char floor_map_name_seabed01_00[] = "map_seabed01_00";
extern const char floor_map_name_seabed01_01[] = "map_seabed01_01";
extern const char floor_map_name_seabed01_02[] = "map_seabed01_02";
extern const char floor_map_name_seabed02[] = "map_seabed02";
extern const char floor_map_name_seabed02_00[] = "map_seabed02_00";
extern const char floor_map_name_seabed02_01[] = "map_seabed02_01";
extern const char floor_map_name_seabed02_02[] = "map_seabed02_02";
extern const char floor_map_name_boss05[] = "map_boss05";
extern const char floor_map_name_boss06[] = "map_boss06";
extern const char floor_map_name_boss07[] = "map_boss07";
extern const char floor_map_name_boss08[] = "map_boss08";
extern const char floor_map_name_acity00[] = "map_acity00";
extern const char floor_map_name_acity00_00[] = "map_acity00_00";
extern const char floor_map_name_aforest01[] = "map_aforest01";
extern const char floor_map_name_aforest02[] = "map_aforest02";
extern const char floor_map_name_acave01[] = "map_acave01";
extern const char floor_map_name_acave01_00[] = "map_acave01_00";
extern const char floor_map_name_acave01_01[] = "map_acave01_01";
extern const char floor_map_name_acave01_02[] = "map_acave01_02";
extern const char floor_map_name_acave01_03[] = "map_acave01_03";
extern const char floor_map_name_acave01_04[] = "map_acave01_04";
extern const char floor_map_name_acave01_05[] = "map_acave01_05";
extern const char floor_map_name_acave02[] = "map_acave02";
extern const char floor_map_name_acave02_00[] = "map_acave02_00";
extern const char floor_map_name_acave02_01[] = "map_acave02_01";
extern const char floor_map_name_acave02_02[] = "map_acave02_02";
extern const char floor_map_name_acave02_03[] = "map_acave02_03";
extern const char floor_map_name_acave02_04[] = "map_acave02_04";
extern const char floor_map_name_acave03[] = "map_acave03";
extern const char floor_map_name_acave03_00[] = "map_acave03_00";
extern const char floor_map_name_acave03_01[] = "map_acave03_01";
extern const char floor_map_name_acave03_02[] = "map_acave03_02";
extern const char floor_map_name_acave03_03[] = "map_acave03_03";
extern const char floor_map_name_acave03_04[] = "map_acave03_04";
extern const char floor_map_name_acave03_05[] = "map_acave03_05";
extern const char floor_map_name_amachine01[] = "map_amachine01";
extern const char floor_map_name_amachine01_00[] = "map_amachine01_00";
extern const char floor_map_name_amachine01_01[] = "map_amachine01_01";
extern const char floor_map_name_amachine01_02[] = "map_amachine01_02";
extern const char floor_map_name_amachine01_03[] = "map_amachine01_03";
extern const char floor_map_name_amachine01_04[] = "map_amachine01_04";
extern const char floor_map_name_amachine01_05[] = "map_amachine01_05";
extern const char floor_map_name_amachine02[] = "map_amachine02";
extern const char floor_map_name_amachine02_00[] = "map_amachine02_00";
extern const char floor_map_name_amachine02_01[] = "map_amachine02_01";
extern const char floor_map_name_amachine02_02[] = "map_amachine02_02";
extern const char floor_map_name_amachine02_03[] = "map_amachine02_03";
extern const char floor_map_name_amachine02_04[] = "map_amachine02_04";
extern const char floor_map_name_amachine02_05[] = "map_amachine02_05";
extern const char floor_map_name_aancient01[] = "map_aancient01";
extern const char floor_map_name_aancient01_00[] = "map_aancient01_00";
extern const char floor_map_name_aancient01_01[] = "map_aancient01_01";
extern const char floor_map_name_aancient01_02[] = "map_aancient01_02";
extern const char floor_map_name_aancient01_03[] = "map_aancient01_03";
extern const char floor_map_name_aancient01_04[] = "map_aancient01_04";
extern const char floor_map_name_aancient02[] = "map_aancient02";
extern const char floor_map_name_aancient02_00[] = "map_aancient02_00";
extern const char floor_map_name_aancient02_01[] = "map_aancient02_01";
extern const char floor_map_name_aancient02_02[] = "map_aancient02_02";
extern const char floor_map_name_aancient02_03[] = "map_aancient02_03";
extern const char floor_map_name_aancient02_04[] = "map_aancient02_04";
extern const char floor_map_name_aancient03[] = "map_aancient03";
extern const char floor_map_name_aancient03_00[] = "map_aancient03_00";
extern const char floor_map_name_aancient03_01[] = "map_aancient03_01";
extern const char floor_map_name_aancient03_02[] = "map_aancient03_02";
extern const char floor_map_name_aancient03_03[] = "map_aancient03_03";
extern const char floor_map_name_aancient03_04[] = "map_aancient03_04";
extern const char floor_map_name_aboss01[] = "map_aboss01";
extern const char floor_map_name_aboss02[] = "map_aboss02";
extern const char floor_map_name_aboss03[] = "map_aboss03";

extern const s32 adventure_map_variation_count_table[AREA_COUNT][2] = {
    { 1, 1 }, { 1, 3 }, { 1, 3 }, { 3, 1 }, { 3, 1 }, { 3, 1 }, { 3, 2 },  { 3, 2 }, { 3, 2 },
    { 3, 2 }, { 3, 2 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 10, 1 }, { 1, 1 }, { 1, 1 },
    { 1, 1 }, { 2, 1 }, { 2, 1 }, { 2, 1 }, { 2, 1 }, { 1, 3 }, { 1, 3 },  { 1, 3 }, { 2, 2 },
    { 1, 3 }, { 2, 1 }, { 2, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 },  { 1, 1 }, { 1, 1 },
};
extern const s32 online_floor_map_variation_dimension_table[AREA_COUNT][2] = {
    { 1, 1 }, { 1, 5 }, { 1, 5 }, { 3, 2 }, { 3, 2 }, { 3, 2 }, { 3, 2 },  { 3, 2 }, { 3, 2 },
    { 3, 2 }, { 3, 2 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 10, 1 }, { 1, 1 }, { 1, 1 },
    { 1, 1 }, { 2, 1 }, { 2, 1 }, { 2, 1 }, { 2, 1 }, { 1, 3 }, { 1, 3 },  { 1, 3 }, { 2, 2 },
    { 1, 3 }, { 2, 2 }, { 2, 2 }, { 1, 1 }, { 1, 1 }, { 1, 1 }, { 1, 1 },  { 1, 1 }, { 1, 1 },
};
extern const FloorAreaIds episode1_floor_area_ids = { { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
                                                        17 } };
extern const FloorAreaIds episode2_floor_area_ids = { { 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33,
                                                        34, 35 } };
extern const BossWarpDestinationTable boss_warp_destination_table = { {
    { 0, 11, 11, 12, 12, 12, 13, 13, 14, 14, 14, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 14, 14, 15, 15, 12, 12, 12, 12, 12, 13, 13, 0, 0, 0, 0, 0, 0 },
} };
extern const ChallengeBossWarpDestinationTable challenge_boss_warp_destination_table = { {
    0, 11, 11, 12, 12, 12, 13, 13, 14, 14, 14, 0,  0, 0, 0, 0, 0, 0,
    0, 14, 14, 15, 15, 12, 12, 12, 12, 12, 13, 13, 0, 0, 0, 0, 0, 0,
} };

int selected_episode;
s32 pending_story_episode = EPISODE_NONE;
// EPISODE_NONE until save_story_select saves one.
int saved_story_episode = EPISODE_NONE;

void select_episode(s32 episode) {
    selected_episode = episode;
    switch (episode) {
    case EPISODE_1:
        init_episode1_floor_map_registry();
        return;
    case EPISODE_2:
        init_episode2_floor_map_registry();
        return;
    }
}

s32 request_story_episode(s32 episode) {
    if (pending_story_episode == EPISODE_NONE) {
        pending_story_episode = episode;
        return 1;
    }
    return 0;
}

void apply_pending_story_episode() {
    if (pending_story_episode != EPISODE_NONE) {
        select_episode(pending_story_episode);
        pending_story_episode = EPISODE_NONE;
    }
}

void init_episode1_floor_map_registry(void) {
    struct FloorAreaIds ids = episode1_floor_area_ids;
    s32 i;
    memset(floor_map_registry, 0, sizeof(floor_map_registry));
    for (i = 0; i < FLOOR_COUNT; i++) {
        floor_map_registry[i].area = -1;
    }
    for (i = 0; i < FLOOR_COUNT; i++) {
        floor_map_registry[i].area = ids.by_floor[i];
    }
}

#pragma push
#pragma opt_common_subs off

void init_episode2_floor_map_registry(void) {
    struct FloorAreaIds ids = episode2_floor_area_ids;
    s32 i;
    memset(floor_map_registry, 0, sizeof(floor_map_registry));
    for (i = 0; i < FLOOR_COUNT; i++) {
        floor_map_registry[i].area = -1;
    }
    for (i = 0; i < FLOOR_COUNT; i++) {
        floor_map_registry[i].area = ids.by_floor[i];
    }
}

#pragma pop

void randomize_adventure_maps(void) {
    FloorMapSelection *map;
    s32 main_phase;
    s32 i;
    map = floor_map_registry;
    select_episode(selected_episode);
    main_phase = get_main_phase();
    if (is_split_screen_active() == 1) {
        main_phase = MAIN_PHASE_ONLINE;
    }
    i = 0;
    do {
        if (map->area >= 0) {
            switch (main_phase) {
            case MAIN_PHASE_OFFLINE_GAME:
                map->terrain =
                    (s32)((f32)adventure_map_variation_count_table[map->area][0] * ((1.0f / 32768.0f) * (f32)rand()));
                map->entities =
                    (s32)((f32)adventure_map_variation_count_table[map->area][1] * ((1.0f / 32768.0f) * (f32)rand()));
                break;
            case MAIN_PHASE_ONLINE:
                map->terrain = (s32)((f32)online_floor_map_variation_dimension_table[map->area][0] *
                                     ((1.0f / 32768.0f) * (f32)rand()));
                map->entities = (s32)((f32)online_floor_map_variation_dimension_table[map->area][1] *
                                      ((1.0f / 32768.0f) * (f32)rand()));
                break;
            default:
                map->terrain =
                    (s32)((f32)adventure_map_variation_count_table[map->area][0] * ((1.0f / 32768.0f) * (f32)rand()));
                map->entities =
                    (s32)((f32)adventure_map_variation_count_table[map->area][1] * ((1.0f / 32768.0f) * (f32)rand()));
                break;
            }
        }
        i += 1;
        ++map;
    } while (i < FLOOR_COUNT);
}

void copy_table_entries(u32 *src, u32 size) {
    s32 n = size / (2 * sizeof(u32));
    s32 i;
    if (n <= FLOOR_COUNT) {
        switch (selected_episode) {
        case EPISODE_2:
            for (i = 0; i < n; i++, src += 2) {
                floor_map_registry[i].terrain = src[0];
                floor_map_registry[i].entities = src[1];
            }
            break;
        case EPISODE_1:
        default:
            for (i = 0; i < n; i++, src += 2) {
                floor_map_registry[i].terrain = src[0];
                floor_map_registry[i].entities = src[1];
            }
            break;
        }
    }
}

// The floor accessors from here to get_floor_area check only the upper bound: a negative floor indexes before
// floor_map_registry.
#pragma push
#pragma opt_common_subs off

s32 get_floor_map_selection(s32 floor, FloorMapSelection *selection) {
    if (floor > FLOOR_COUNT - 1) {
        return 0;
    }
    selection->area = floor_map_registry[floor].area;
    selection->terrain = floor_map_registry[floor].terrain;
    selection->entities = floor_map_registry[floor].entities;
    return 1;
}

#pragma pop

#pragma push
#pragma opt_common_subs off

s32 set_floor_map_selection(s32 floor, s32 area, s32 terrain, s32 entities) {
    if (floor > FLOOR_COUNT - 1) {
        return 0;
    }
    floor_map_registry[floor].area = area;
    floor_map_registry[floor].terrain = terrain;
    floor_map_registry[floor].entities = entities;
    return 1;
}

s32 get_floor_map_terrain(s32 floor) {
    if (floor > FLOOR_COUNT - 1) {
        return 0;
    }
    return floor_map_registry[floor].terrain;
}

#pragma pop

void set_floor_map_variant(s32 floor, s32 terrain) {
    if (floor <= FLOOR_COUNT - 1) {
        floor_map_registry[floor].terrain = terrain;
    }
}

s32 get_floor_area(s32 floor) {
    FloorMapSelection buf;

    if (get_floor_map_selection(floor, &buf) == 1) {
        return buf.area;
    }
    return -1;
}

s32 get_boss_warp_destination(void) {
    BossWarpDestinationTable a = boss_warp_destination_table;
    ChallengeBossWarpDestinationTable b = challenge_boss_warp_destination_table;
    if (get_game_play_mode() == GAME_PLAY_MODE_CHALLENGE) {
        return b.by_area[get_current_floor_area()];
    }
    s32 episode = get_episode();
    s32 floor = get_current_floor();
    return a.by_episode[episode][floor];
}

void save_story_select() {
    saved_story_episode = selected_episode;
}

void restore_story_select() {
    selected_episode = saved_story_episode;
}
