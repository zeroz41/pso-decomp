#ifndef PSO_OBJECT_WARP_FORESTWARPRESOURCES_H
#define PSO_OBJECT_WARP_FORESTWARPRESOURCES_H

#include "types.h"
#include "pso/system/BmlResourceDescriptor.h"
#include <dolphin/mtx/GeoTypes.h>

struct NJS_MOTION;
struct BmlResource;
struct NJS_TEXLIST;
struct NJS_OBJECT;

union WarpScreenCoordinate {
    f32 value;
    u32 bits;
};

struct WarpStringScreenPosition {
    WarpScreenCoordinate x;
    WarpScreenCoordinate y;
};

LAYOUT_ASSERT(WarpStringScreenPosition_size, sizeof(WarpStringScreenPosition) == 8);

extern "C" {
extern BmlResourceDescriptor forest_warp_resource_descriptor;
extern BmlResource *forest_warp_bml_resource;
extern NJS_TEXLIST *forest_warp_texture_list;
extern Vec map_warp_destination_offsets[4];
extern WarpStringScreenPosition warp_string_screen_position_table[10];
extern s32 quest_warp_enabled;
extern s32 warp_dest_floor_overridden;
}

// The beam colours (set_params[2]) of the forest-style area warps ("<- COLOR : BLUE" / "RED" in their
// debug_print_area_num).
enum forest_warp_beam_color {
    FOREST_WARP_BEAM_BLUE = 0,
    FOREST_WARP_BEAM_RED = 1,
    FOREST_WARP_BEAM_COLOR_COUNT = 2,
};

// fs_obj_warp.bml and fs_obj_warp.gvm, shared by the forest-style warps (TObjMapWarpForest,
// TObjAreaWarpForest, TObjAreaWarpEnding, TObjAreaWarpQuest); TObjWarpBase::free_globals frees them.
// Defined in TObjWarpBase.cpp; the getter names are inferred from their bodies.
void load_forest_warp_resources(void);
NJS_OBJECT *get_forest_warp_model(s32 index);  // get_bml_model of fs_obj_warp.bml
NJS_MOTION *get_forest_warp_motion(s32 index); // get_bml_motion of fs_obj_warp.bml
NJS_TEXLIST *get_forest_warp_textures();       // the fs_obj_warp.gvm texture list

inline void enable_quest_warp() {
    quest_warp_enabled = 1;
}

inline void restore_warp_dest_floor() {
    warp_dest_floor_overridden = 0;
}

#endif
