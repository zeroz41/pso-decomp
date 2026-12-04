#ifndef PSO_MAP_FLOORMAPSELECTION_H
#define PSO_MAP_FLOORMAPSELECTION_H

#include "types.h"
#include <stddef.h>
#include "pso/map/Episode.h"
#include "pso/map/FloorArea.h"

struct FloorMapSelection {
    s32 area;
    s32 terrain;
    s32 entities;
};

LAYOUT_ASSERT(FloorMapSelectionSize, sizeof(FloorMapSelection) == 0xC);
LAYOUT_ASSERT(FloorMapSelectionTerrainOffset, offsetof(FloorMapSelection, terrain) == 4);

void init_episode2_floor_map_registry(void);

// The episode request_story_episode queued for apply_pending_story_episode; EPISODE_NONE when
// none is pending.
extern s32 pending_story_episode;
// The current episode: set by select_episode, or put back by restore_story_select (EPISODE_NONE
// if nothing was saved).
extern int selected_episode;
// The model file suffixes TSceneSora::load_sky_resources puts on a floor's sky name.
extern const char sky_model_ext_s_njm[];
extern const char sky_model_ext_sm_gj[];
extern const char sky_model_ext_s_gj[];
// Picks EPISODE_1 or EPISODE_2 and resets the floor map registry for it.
void select_episode(s32 episode);
// Copies the game variations' (terrain, entities) pairs into the floor map registry.
void copy_table_entries(u32 *src, u32 size);
s32 get_floor_map_selection(s32 floor, FloorMapSelection *selection);
s32 lookup_floor_map_selection(s32 floor, FloorMapSelection *selection);
s32 get_floor_map_terrain(s32 floor);
void randomize_adventure_maps(void);
s32 get_boss_warp_destination(void);
void init_episode1_floor_map_registry(void);
// The area id of the map on a floor, or -1 when it has none.
s32 get_floor_area(s32 floor);
s32 set_floor_map_selection(s32 floor, s32 area, s32 terrain, s32 entities);
void set_floor_map_variant(s32 floor, s32 terrain);

struct FloorAreaIds {
    s32 by_floor[FLOOR_COUNT];
};

// The boss warp destination of each floor, per episode.
struct BossWarpDestinationTable {
    s32 by_episode[EPISODE_COUNT][FLOOR_COUNT];
};

// The challenge-mode boss warp destinations, indexed by area id: each entry is a floor of that
// area's episode.
struct ChallengeBossWarpDestinationTable {
    s32 by_area[AREA_COUNT];
};

void apply_pending_story_episode();
s32 request_story_episode(s32 episode);
void restore_story_select();
void save_story_select();

#endif
