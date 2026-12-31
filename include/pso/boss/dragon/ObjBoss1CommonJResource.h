#ifndef PSO_BOSS_DRAGON_OBJBOSS1COMMONJRESOURCE_H
#define PSO_BOSS_DRAGON_OBJBOSS1COMMONJRESOURCE_H

#include "types.h"
#include "pso/system/BmlResourceDescriptor.h"

// The Sil Dragon arena's archive (bm_obj_boss1_common_j.bml).
extern BmlResourceDescriptor bm_obj_boss1_common_j_resource_descriptor;

// Load the archive and its textures (obj_boss1_common_j.gvm), and free them: a pair in Boss8DemoObjects.cpp's
// static_resource_callback_table.
void load_boss8_dragon_ground_assets();
void free_boss8_dragon_ground_assets();

#endif
