#ifndef PSO_UI_HUD_RADARMAPDATA_H
#define PSO_UI_HUD_RADARMAPDATA_H

#include "types.h"
#include "pso/render/GinjaTexture.h"
#include "pso/system/vector.h"
#include "pso/system/NinjaTypes.h"

struct GinjaModel;

// One piece of a floor's radar map. Flag 1: not discovered yet (walking within radius of it or reveal_region_by_id
// clears it); flag 2: block_region_by_id stops walking from discovering it; flag 4: its model is a SceneModel.
// A discovered piece fades in from -1 to TRaderMapCore::alpha_limit.
struct RadarRegion {
    s16 id;
    s16 flags;
    f32 x, y, z;
    s32 angles[3];
    f32 fade;
    f32 radius;
    NJS_OBJECT *model;
};

// A floor's radar map (TRaderMapCore::floor_map_resource, loaded from the floor's "r.rel"): its pieces and their
// textures.
struct RadarRegionMap {
    RadarRegion *regions;
    NJS_TEXLIST *textures;
    s32 count;
};

struct RadarDot {
    f32 x, z, w;
    s16 c;
    s16 type;
    s32 color;
};

struct RadarBackdropColor {
    f32 r, g, b, a;
};

struct RadarMarker {
    f32 x;
    f32 z;
    f32 scale;
    u16 rot;
    s16 kind;
    s32 color;
};

#endif
