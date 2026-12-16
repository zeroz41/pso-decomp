#ifndef PSO_BOSS_DRAGON_TOBJBOSS1COMMON_H
#define PSO_BOSS_DRAGON_TOBJBOSS1COMMON_H

#include "types.h"
#include "pso/system/BmlResourceDescriptor.h"

struct BmlResource;
struct NJS_TEXLIST;

// The Dragon arena's shared models and textures (bm_obj_boss1_common.bml and obj_boss1_common.gvm). An empty base of
// the arena objects that use them: the crater, the floor, the rocks and the burrow mounds.
class TObjBoss1Common {
public:
    // The loaded ground archive: model 0 the crater, 3 the burrow mound, 4 the mound meshes' material source, 5 the
    // arena floor.
    static BmlResource *model_archive;
    // The arena texture list the arena objects make current before they draw.
    static NJS_TEXLIST *texture_list;
    // Frees what load_dragon_ground_assets loads.
    static void free_resources();
};

void load_dragon_ground_assets();

extern BmlResourceDescriptor dragon_ground_resource_descriptor;
extern const char dragon_common_texture_filename[];
extern const char dragon_common_alternate_bml_filename[];
extern const char dragon_common_alternate_texture_filename[];

#endif
