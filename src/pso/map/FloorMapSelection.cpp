#include "types.h"
#include <stdlib.h>
#include <string.h>
#include "pso/map/FloorMapSelection.h"
#include "pso/map/Episode.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/map/FloorArea.h"
#include "pso/object/base/TObjAction.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/system/GameModeQueries.h"
#include "pso/system/MainPhase.h"
#include "pso/system/memory.h"
#include "pso/map/FloorPopulation.h"
#include "pso/map/MapSetArchive.h"
#include "pso/network/FloorEventCommand.h"
#include "pso/system/ResourceFile.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/map/FloorWaveEvents.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/map/FloorLifecycleTables.h"
#include "pso/ui/frontend/TAdStorySelectGC.h"
#include "pso/system/THeap.h"
#include "pso/network/TLobby.h"
#include "pso/map/AreaEventSet.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/system/scene/TScene.h"
#include "ArrayCount.h"
#include "pso/system/task/TObject.h"
#include "pso/system/byteswap.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/network/client_id.h"
#include "pso/map/TSetManager.h"
#include "pso/object/base/EntityId.h"
#include "pso/system/Difficulty.h"

FloorMapSelection floor_map_registry[FLOOR_COUNT];

// The map files of each area: per variation the terrain name and the object set name.
extern "C" {
FloorSceneFiles floor_map_set_city00[1] = { { "map_city00", "map_city00_00" } };
FloorSceneFiles floor_map_set_forest01[1] = { { "map_forest01", "map_forest01" } };
FloorSceneFiles floor_map_set_forest02[1] = { { "map_forest02", "map_forest02" } };
FloorSceneFiles floor_map_set_cave01[6] = { { "map_cave01", "map_cave01_00" }, { "map_cave01", "map_cave01_01" },
                                            { "map_cave01", "map_cave01_02" }, { "map_cave01", "map_cave01_03" },
                                            { "map_cave01", "map_cave01_04" }, { "map_cave01", "map_cave01_05" } };
FloorSceneFiles floor_map_set_cave02[5] = { { "map_cave02", "map_cave02_00" },
                                            { "map_cave02", "map_cave02_01" },
                                            { "map_cave02", "map_cave02_02" },
                                            { "map_cave02", "map_cave02_03" },
                                            { "map_cave02", "map_cave02_04" } };
FloorSceneFiles floor_map_set_cave03[6] = { { "map_cave03", "map_cave03_00" }, { "map_cave03", "map_cave03_01" },
                                            { "map_cave03", "map_cave03_02" }, { "map_cave03", "map_cave03_03" },
                                            { "map_cave03", "map_cave03_04" }, { "map_cave03", "map_cave03_05" } };
FloorSceneFiles floor_map_set_machine01[6] = {
    { "map_machine01", "map_machine01_00" }, { "map_machine01", "map_machine01_01" },
    { "map_machine01", "map_machine01_02" }, { "map_machine01", "map_machine01_03" },
    { "map_machine01", "map_machine01_04" }, { "map_machine01", "map_machine01_05" }
};
FloorSceneFiles floor_map_set_machine02[6] = {
    { "map_machine02", "map_machine02_00" }, { "map_machine02", "map_machine02_01" },
    { "map_machine02", "map_machine02_02" }, { "map_machine02", "map_machine02_03" },
    { "map_machine02", "map_machine02_04" }, { "map_machine02", "map_machine02_05" }
};
FloorSceneFiles floor_map_set_ancient01[5] = { { "map_ancient01", "map_ancient01_00" },
                                               { "map_ancient01", "map_ancient01_01" },
                                               { "map_ancient01", "map_ancient01_02" },
                                               { "map_ancient01", "map_ancient01_03" },
                                               { "map_ancient01", "map_ancient01_04" } };
FloorSceneFiles floor_map_set_ancient02[5] = { { "map_ancient02", "map_ancient02_00" },
                                               { "map_ancient02", "map_ancient02_01" },
                                               { "map_ancient02", "map_ancient02_02" },
                                               { "map_ancient02", "map_ancient02_03" },
                                               { "map_ancient02", "map_ancient02_04" } };
FloorSceneFiles floor_map_set_ancient03[5] = { { "map_ancient03", "map_ancient03_00" },
                                               { "map_ancient03", "map_ancient03_01" },
                                               { "map_ancient03", "map_ancient03_02" },
                                               { "map_ancient03", "map_ancient03_03" },
                                               { "map_ancient03", "map_ancient03_04" } };
FloorSceneFiles floor_map_set_boss01[1] = { { "map_boss01", "map_boss01" } };
FloorSceneFiles floor_map_set_boss02[1] = { { "map_boss02", "map_boss02" } };
FloorSceneFiles floor_map_set_boss03[1] = { { "map_boss03", "map_boss03" } };
FloorSceneFiles floor_map_set_darkfalz00[1] = { { "map_darkfalz00", "map_darkfalz00" } };
FloorSceneFiles floor_map_set_lobby_01[15] = { { "map_lobby_01", "map_lobby_01" },
                                               { "map_lobby_02", "map_lobby_02" },
                                               { "map_lobby_03", "map_lobby_03" },
                                               { "map_lobby_04", "map_lobby_04" },
                                               { "map_lobby_05", "map_lobby_05" },
                                               { "map_lobby_06", "map_lobby_06" },
                                               { "map_lobby_07", "map_lobby_07" },
                                               { "map_lobby_08", "map_lobby_08" },
                                               { "map_lobby_09", "map_lobby_09" },
                                               { "map_lobby_10", "map_lobby_10" },
                                               { "map_lobby_red_be00", "map_lobby_red_be00" },
                                               { "map_lobby_yellow_be00", "map_lobby_yellow_be00" },
                                               { "map_lobby_green_be00", "map_lobby_green_be00" },
                                               { "map_soccer11", "map_soccer11" },
                                               { "map_soccer12", "map_soccer12" } };
FloorSceneFiles floor_map_set_vs01[3] = { { "map_vs01", "map_vs01_00" },
                                          { "map_vs01", "map_vs01_01" },
                                          { "map_vs01", "map_vs01_02" } };
FloorSceneFiles floor_map_set_vs02[3] = { { "map_vs02", "map_vs02_00" },
                                          { "map_vs02", "map_vs02_01" },
                                          { "map_vs02", "map_vs02_02" } };
FloorSceneFiles floor_map_set_labo00[1] = { { "map_labo00", "map_labo00_00" } };
FloorSceneFiles floor_map_set_space01[3] = { { "map_space01", "map_space01_00" },
                                             { "map_space01", "map_space01_01" },
                                             { "map_space01", "map_space01_02" } };
FloorSceneFiles floor_map_set_space02[3] = { { "map_space02", "map_space02_00" },
                                             { "map_space02", "map_space02_01" },
                                             { "map_space02", "map_space02_02" } };
FloorSceneFiles floor_map_set_ruins01[3] = { { "map_ruins01", "map_ruins01_00" },
                                             { "map_ruins01", "map_ruins01_01" },
                                             { "map_ruins01", "map_ruins01_02" } };
FloorSceneFiles floor_map_set_ruins02[3] = { { "map_ruins02", "map_ruins02_00" },
                                             { "map_ruins02", "map_ruins02_01" },
                                             { "map_ruins02", "map_ruins02_02" } };
FloorSceneFiles floor_map_set_jungle01[1] = { { "map_jungle01", "map_jungle01_00" } };
FloorSceneFiles floor_map_set_jungle02[1] = { { "map_jungle02", "map_jungle02_00" } };
FloorSceneFiles floor_map_set_jungle03[1] = { { "map_jungle03", "map_jungle03_00" } };
FloorSceneFiles floor_map_set_jungle04[3] = { { "map_jungle04", "map_jungle04_00" },
                                              { "map_jungle04", "map_jungle04_01" },
                                              { "map_jungle04", "map_jungle04_02" } };
FloorSceneFiles floor_map_set_jungle05[1] = { { "map_jungle05", "map_jungle05_00" } };
FloorSceneFiles floor_map_set_jungle06[1] = { { "map_jungle06", "map_jungle06_00" } };
FloorSceneFiles floor_map_set_jungle07[5] = { { "map_jungle07", "map_jungle07_00" },
                                              { "map_jungle07", "map_jungle07_01" },
                                              { "map_jungle07", "map_jungle07_02" },
                                              { "map_jungle07", "map_jungle07_03" },
                                              { "map_jungle07", "map_jungle07_04" } };
FloorSceneFiles floor_map_set_seabed01[3] = { { "map_seabed01", "map_seabed01_00" },
                                              { "map_seabed01", "map_seabed01_01" },
                                              { "map_seabed01", "map_seabed01_02" } };
FloorSceneFiles floor_map_set_seabed02[3] = { { "map_seabed02", "map_seabed02_00" },
                                              { "map_seabed02", "map_seabed02_01" },
                                              { "map_seabed02", "map_seabed02_02" } };
FloorSceneFiles floor_map_set_boss05[1] = { { "map_boss05", "map_boss05" } };
FloorSceneFiles floor_map_set_boss06[1] = { { "map_boss06", "map_boss06" } };
FloorSceneFiles floor_map_set_boss07[1] = { { "map_boss07", "map_boss07" } };
FloorSceneFiles floor_map_set_boss08[1] = { { "map_boss08", "map_boss08" } };
// {variant list, variant count} per area id: the normal maps.
FloorSceneEntry normal_floor_scene_table[AREA_COUNT] = {
    { floor_map_set_city00, ARRAY_COUNT(floor_map_set_city00) },
    { floor_map_set_forest01, ARRAY_COUNT(floor_map_set_forest01) },
    { floor_map_set_forest02, ARRAY_COUNT(floor_map_set_forest02) },
    { floor_map_set_cave01, ARRAY_COUNT(floor_map_set_cave01) },
    { floor_map_set_cave02, ARRAY_COUNT(floor_map_set_cave02) },
    { floor_map_set_cave03, ARRAY_COUNT(floor_map_set_cave03) },
    { floor_map_set_machine01, ARRAY_COUNT(floor_map_set_machine01) },
    { floor_map_set_machine02, ARRAY_COUNT(floor_map_set_machine02) },
    { floor_map_set_ancient01, ARRAY_COUNT(floor_map_set_ancient01) },
    { floor_map_set_ancient02, ARRAY_COUNT(floor_map_set_ancient02) },
    { floor_map_set_ancient03, ARRAY_COUNT(floor_map_set_ancient03) },
    { floor_map_set_boss01, ARRAY_COUNT(floor_map_set_boss01) },
    { floor_map_set_boss02, ARRAY_COUNT(floor_map_set_boss02) },
    { floor_map_set_boss03, ARRAY_COUNT(floor_map_set_boss03) },
    { floor_map_set_darkfalz00, ARRAY_COUNT(floor_map_set_darkfalz00) },
    { floor_map_set_lobby_01, ARRAY_COUNT(floor_map_set_lobby_01) },
    { floor_map_set_vs01, ARRAY_COUNT(floor_map_set_vs01) },
    { floor_map_set_vs02, ARRAY_COUNT(floor_map_set_vs02) },
    { floor_map_set_labo00, ARRAY_COUNT(floor_map_set_labo00) },
    { floor_map_set_ruins01, ARRAY_COUNT(floor_map_set_ruins01) },
    { floor_map_set_ruins02, ARRAY_COUNT(floor_map_set_ruins02) },
    { floor_map_set_space01, ARRAY_COUNT(floor_map_set_space01) },
    { floor_map_set_space02, ARRAY_COUNT(floor_map_set_space02) },
    { floor_map_set_jungle01, ARRAY_COUNT(floor_map_set_jungle01) },
    { floor_map_set_jungle02, ARRAY_COUNT(floor_map_set_jungle02) },
    { floor_map_set_jungle03, ARRAY_COUNT(floor_map_set_jungle03) },
    { floor_map_set_jungle04, ARRAY_COUNT(floor_map_set_jungle04) },
    { floor_map_set_jungle05, ARRAY_COUNT(floor_map_set_jungle05) },
    { floor_map_set_seabed01, ARRAY_COUNT(floor_map_set_seabed01) },
    { floor_map_set_seabed02, ARRAY_COUNT(floor_map_set_seabed02) },
    { floor_map_set_boss05, ARRAY_COUNT(floor_map_set_boss05) },
    { floor_map_set_boss06, ARRAY_COUNT(floor_map_set_boss06) },
    { floor_map_set_boss07, ARRAY_COUNT(floor_map_set_boss07) },
    { floor_map_set_boss08, ARRAY_COUNT(floor_map_set_boss08) },
    { floor_map_set_jungle06, ARRAY_COUNT(floor_map_set_jungle06) },
    { floor_map_set_jungle07, ARRAY_COUNT(floor_map_set_jungle07) }
};
FloorSceneFiles floor_map_set_acity00[1] = { { "map_acity00", "map_acity00_00" } };
FloorSceneFiles floor_map_set_aforest01[1] = { { "map_aforest01", "map_aforest01" } };
FloorSceneFiles floor_map_set_aforest02[1] = { { "map_aforest02", "map_aforest02" } };
FloorSceneFiles floor_map_set_acave01[6] = { { "map_acave01", "map_acave01_00" }, { "map_acave01", "map_acave01_01" },
                                             { "map_acave01", "map_acave01_02" }, { "map_acave01", "map_acave01_03" },
                                             { "map_acave01", "map_acave01_04" }, { "map_acave01", "map_acave01_05" } };
FloorSceneFiles floor_map_set_acave02[5] = { { "map_acave02", "map_acave02_00" },
                                             { "map_acave02", "map_acave02_01" },
                                             { "map_acave02", "map_acave02_02" },
                                             { "map_acave02", "map_acave02_03" },
                                             { "map_acave02", "map_acave02_04" } };
FloorSceneFiles floor_map_set_acave03[6] = { { "map_acave03", "map_acave03_00" }, { "map_acave03", "map_acave03_01" },
                                             { "map_acave03", "map_acave03_02" }, { "map_acave03", "map_acave03_03" },
                                             { "map_acave03", "map_acave03_04" }, { "map_acave03", "map_acave03_05" } };
FloorSceneFiles floor_map_set_amachine01[6] = {
    { "map_amachine01", "map_amachine01_00" }, { "map_amachine01", "map_amachine01_01" },
    { "map_amachine01", "map_amachine01_02" }, { "map_amachine01", "map_amachine01_03" },
    { "map_amachine01", "map_amachine01_04" }, { "map_amachine01", "map_amachine01_05" }
};
FloorSceneFiles floor_map_set_amachine02[6] = {
    { "map_amachine02", "map_amachine02_00" }, { "map_amachine02", "map_amachine02_01" },
    { "map_amachine02", "map_amachine02_02" }, { "map_amachine02", "map_amachine02_03" },
    { "map_amachine02", "map_amachine02_04" }, { "map_amachine02", "map_amachine02_05" }
};
FloorSceneFiles floor_map_set_aancient01[5] = { { "map_aancient01", "map_aancient01_00" },
                                                { "map_aancient01", "map_aancient01_01" },
                                                { "map_aancient01", "map_aancient01_02" },
                                                { "map_aancient01", "map_aancient01_03" },
                                                { "map_aancient01", "map_aancient01_04" } };
FloorSceneFiles floor_map_set_aancient02[5] = { { "map_aancient02", "map_aancient02_00" },
                                                { "map_aancient02", "map_aancient02_01" },
                                                { "map_aancient02", "map_aancient02_02" },
                                                { "map_aancient02", "map_aancient02_03" },
                                                { "map_aancient02", "map_aancient02_04" } };
FloorSceneFiles floor_map_set_aancient03[5] = { { "map_aancient03", "map_aancient03_00" },
                                                { "map_aancient03", "map_aancient03_01" },
                                                { "map_aancient03", "map_aancient03_02" },
                                                { "map_aancient03", "map_aancient03_03" },
                                                { "map_aancient03", "map_aancient03_04" } };
FloorSceneFiles floor_map_set_aboss01[1] = { { "map_aboss01", "map_aboss01" } };
FloorSceneFiles floor_map_set_aboss02[1] = { { "map_aboss02", "map_aboss02" } };
FloorSceneFiles floor_map_set_aboss03[1] = { { "map_aboss03", "map_aboss03" } };
}
// The same per area id with the Ultimate maps (is_ult_map).
FloorSceneEntry ult_floor_scene_table[AREA_COUNT] = {
    { floor_map_set_acity00, ARRAY_COUNT(floor_map_set_acity00) },
    { floor_map_set_aforest01, ARRAY_COUNT(floor_map_set_aforest01) },
    { floor_map_set_aforest02, ARRAY_COUNT(floor_map_set_aforest02) },
    { floor_map_set_acave01, ARRAY_COUNT(floor_map_set_acave01) },
    { floor_map_set_acave02, ARRAY_COUNT(floor_map_set_acave02) },
    { floor_map_set_acave03, ARRAY_COUNT(floor_map_set_acave03) },
    { floor_map_set_amachine01, ARRAY_COUNT(floor_map_set_amachine01) },
    { floor_map_set_amachine02, ARRAY_COUNT(floor_map_set_amachine02) },
    { floor_map_set_aancient01, ARRAY_COUNT(floor_map_set_aancient01) },
    { floor_map_set_aancient02, ARRAY_COUNT(floor_map_set_aancient02) },
    { floor_map_set_aancient03, ARRAY_COUNT(floor_map_set_aancient03) },
    { floor_map_set_aboss01, ARRAY_COUNT(floor_map_set_aboss01) },
    { floor_map_set_aboss02, ARRAY_COUNT(floor_map_set_aboss02) },
    { floor_map_set_aboss03, ARRAY_COUNT(floor_map_set_aboss03) },
    { floor_map_set_darkfalz00, ARRAY_COUNT(floor_map_set_darkfalz00) },
    { floor_map_set_lobby_01, ARRAY_COUNT(floor_map_set_lobby_01) },
    { floor_map_set_vs01, ARRAY_COUNT(floor_map_set_vs01) },
    { floor_map_set_vs02, ARRAY_COUNT(floor_map_set_vs02) },
    { floor_map_set_labo00, ARRAY_COUNT(floor_map_set_labo00) },
    { floor_map_set_ruins01, ARRAY_COUNT(floor_map_set_ruins01) },
    { floor_map_set_ruins02, ARRAY_COUNT(floor_map_set_ruins02) },
    { floor_map_set_space01, ARRAY_COUNT(floor_map_set_space01) },
    { floor_map_set_space02, ARRAY_COUNT(floor_map_set_space02) },
    { floor_map_set_jungle01, ARRAY_COUNT(floor_map_set_jungle01) },
    { floor_map_set_jungle02, ARRAY_COUNT(floor_map_set_jungle02) },
    { floor_map_set_jungle03, ARRAY_COUNT(floor_map_set_jungle03) },
    { floor_map_set_jungle04, ARRAY_COUNT(floor_map_set_jungle04) },
    { floor_map_set_jungle05, ARRAY_COUNT(floor_map_set_jungle05) },
    { floor_map_set_seabed01, ARRAY_COUNT(floor_map_set_seabed01) },
    { floor_map_set_seabed02, ARRAY_COUNT(floor_map_set_seabed02) },
    { floor_map_set_boss05, ARRAY_COUNT(floor_map_set_boss05) },
    { floor_map_set_boss06, ARRAY_COUNT(floor_map_set_boss06) },
    { floor_map_set_boss07, ARRAY_COUNT(floor_map_set_boss07) },
    { floor_map_set_boss08, ARRAY_COUNT(floor_map_set_boss08) },
    { floor_map_set_jungle06, ARRAY_COUNT(floor_map_set_jungle06) },
    { floor_map_set_jungle07, ARRAY_COUNT(floor_map_set_jungle07) }
};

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

FloorSceneFiles *get_floor_scene_table(s32 area) {
    if (area > AREA_COUNT - 1) {
        return NULL;
    }
    if (is_ult_map()) {
        return ult_floor_scene_table[area].variants;
    }
    return normal_floor_scene_table[area].variants;
}

s32 lookup_floor_map_selection(s32 floor, FloorMapSelection *selection) {
    return get_floor_map_selection(floor, selection);
}

void randomize_offline_maps(void) {
    randomize_adventure_maps();
}

void init_city_area_stub(void) {}

void copy_game_variations(u32 *variations, s32 size) {
    copy_table_entries(variations, size);
}

s32 is_scene_ready() {
    s32 status;

    if (get_current_floor_area() != AREA_LOBBY) {
        return 0;
    }
    status = TScene::get_status();
    if ((status >= 13) && (status < 15)) {
        return 1;
    }
    return 0;
}

void reset_story_select() {
    select_episode(EPISODE_1);
    pending_story_episode = EPISODE_NONE;
}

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

void randomize_adventure_maps(void) {
    FloorMapSelection *map = floor_map_registry;
    s32 main_phase;
    s32 i;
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

s32 get_floor_map_selection(s32 floor, FloorMapSelection *selection) {
    if (floor > FLOOR_COUNT - 1) {
        return 0;
    }
    selection->area = floor_map_registry[floor].area;
    selection->terrain = floor_map_registry[floor].terrain;
    selection->entities = floor_map_registry[floor].entities;
    return 1;
}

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
