#ifndef PSO_BOSS_GALGRYPHON_TOBJBOSS5COMMON_H
#define PSO_BOSS_GALGRYPHON_TOBJBOSS5COMMON_H

#include "types.h"

struct BmlResource;
struct NJS_TEXLIST;

// The Gal Gryphon stage's shared models, motions and textures (bm_obj_boss5_common.bml and obj_boss5_common.gvm). An
// empty base of the stage objects that use them: the grass and stone floors, the pillars and their controller.
class TObjBoss5Common {
public:
    static BmlResource *model_archive;
    static NJS_TEXLIST *texture_list;
    static void load_resources();
    static void free_resources();
};

#endif
