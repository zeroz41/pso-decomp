#ifndef PSO_OBJECT_CONTAINER_TOCONTAINERANCIENT_H
#define PSO_OBJECT_CONTAINER_TOCONTAINERANCIENT_H

#include "types.h"

struct BmlResource;
struct NJS_TEXLIST;

// The ancient container's archive (one look per area) and its three fragment texture lists, loaded per floor. An
// empty base of the ancient enemy and item containers.
class TOContainerAncient {
public:
    static BmlResource *model_archive;
    // The current floor's three fragment texture lists. They share one 8-aligned .sbss block with model_archive,
    // defined at the end of TOContainerAncientEnemy.cpp (see spawn_break_effects).
    static NJS_TEXLIST **fragment_texture_lists;
    static void free_resources();
};

void load_ancient_container_resources();

#endif
