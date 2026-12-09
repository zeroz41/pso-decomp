#ifndef PSO_OBJECT_CITY_TOBJCITYCOMMON_H
#define PSO_OBJECT_CITY_TOBJCITYCOMMON_H

#include "types.h"
#include "pso/system/BmlResourceDescriptor.h"

struct BmlResource;
struct NJS_TEXLIST;
struct NJS_OBJECT;
struct NJS_MOTION;

// The city's shared models, motions and textures (bm_obj_city_common.bml and .GVM), loaded while a city floor is
// up. An empty base of the city objects that use them: the doors, the air car controller and cars, the elevator and
// the city warps.
class TObjCityCommon {
public:
    static BmlResource *model_archive;
    static NJS_TEXLIST *texture_list;
    static void load_resources();
    static void free_resources();
    static NJS_OBJECT *get_model(s32 i);
    static NJS_MOTION *get_motion(s32 i);
};

struct BmObjCityCommonResourceDescriptor {
    BmlResourceDescriptor archive;
    u32 padding;
};

extern BmObjCityCommonResourceDescriptor bm_obj_city_common_resource_descriptor;

#endif
