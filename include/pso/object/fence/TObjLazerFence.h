#ifndef PSO_OBJECT_FENCE_TOBJLAZERFENCE_H
#define PSO_OBJECT_FENCE_TOBJLAZERFENCE_H

#include "types.h"

struct BmlResource;
struct NJS_TEXLIST;

// The laser fence's models, beam motions and textures (fe_obj_lazer2), loaded per floor. An empty base of the
// normal, four-way and extra laser fences.
class TObjLazerFence {
public:
    static NJS_TEXLIST *texture_list;
    static BmlResource *model_archive;
    // The beam animation's start frame.
    static const f32 first_frame;
    static void load_resources();
    static void free_resources();
};

#endif
