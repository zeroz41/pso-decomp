#ifndef PSO_SYSTEM_SCENE_AREARESOURCELOAD_H
#define PSO_SYSTEM_SCENE_AREARESOURCELOAD_H

#include "types.h"

// Area loading and its resource tables (AreaResourceLoad.cpp).
void abort_area_load();
s32 load_area_resources();
s32 run_area_load_tables();
void free_area_resources();
void create_area_tasks();

#endif
