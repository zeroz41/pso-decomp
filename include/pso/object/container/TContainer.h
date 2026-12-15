#ifndef PSO_OBJECT_CONTAINER_TCONTAINER_H
#define PSO_OBJECT_CONTAINER_TCONTAINER_H

#include "types.h"

struct BmlResource;
struct NJS_TEXLIST;
struct NJS_OBJECT;

// The forest box's models and textures (fs_obj_hako01 and its Seabed form), loaded per floor. An empty base of
// the boxes that use them: the enemy, item and empty boxes.
class TContainer {
public:
    static BmlResource *model_archive;
    static NJS_TEXLIST *texture_list;
    static void free_resources();
    static NJS_OBJECT *get_model(s32 index);
};

void load_forest_box_resources();

#endif
