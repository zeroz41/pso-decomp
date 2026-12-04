#ifndef PSO_MAP_FLOOR_RESOURCE_CALLBACKS_H
#define PSO_MAP_FLOOR_RESOURCE_CALLBACKS_H
#include "types.h"
#include "pso/map/FloorArea.h"

typedef void (*FloorResourceCallback)();

struct FloorResourceCallbacks {
    FloorResourceCallback load;
    FloorResourceCallback unload;
};

extern FloorResourceCallbacks *floor_resource_callback_tables[AREA_COUNT];
void unload_floor_resources(s32 area);
s32 load_floor_resources(s32 area);
void unload_current_floor_resources(void);
s32 load_current_floor_resources(void);
#endif
