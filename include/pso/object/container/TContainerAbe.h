#ifndef PSO_OBJECT_CONTAINER_TCONTAINERABE_H
#define PSO_OBJECT_CONTAINER_TCONTAINERABE_H

#include "types.h"

struct BmlResource;
struct NJS_TEXLIST;
struct NJS_OBJECT;

// The breakable container's models and textures (obj_abecon, obj_seabed_con_rare), loaded per floor. An empty
// base of the containers that use them: the enemy and item containers.
class TContainerAbe {
public:
    static BmlResource *model_archive;
    static NJS_TEXLIST *texture_list;
    static void load_resources();
    static void free_resources();
    static NJS_OBJECT *get_model(s32 index);
};

#endif
