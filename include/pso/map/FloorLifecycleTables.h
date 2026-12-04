#ifndef PSO_MAP_FLOOR_LIFECYCLE_TABLES_H
#define PSO_MAP_FLOOR_LIFECYCLE_TABLES_H
#include "types.h"
#include "pso/map/FloorArea.h"

typedef void (*FloorLifecycleCallback)();

struct FloorLifecycleEntry {
    FloorLifecycleCallback initialize;
    FloorLifecycleCallback cleanup;
};

extern FloorLifecycleEntry *floor_lifecycle_callback_tables[AREA_COUNT];
#endif
