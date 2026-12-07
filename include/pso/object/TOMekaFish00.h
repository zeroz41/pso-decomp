#ifndef PSO_OBJECT_TOMEKAFISH00_H
#define PSO_OBJECT_TOMEKAFISH00_H

#include "types.h"
#include "pso/object/TODragonfly.h"

struct BmlResource;

// A mechanical fish. A TODragonfly with its own model.
struct TOMekaFish00 : public TODragonfly {
    TOMekaFish00(ObjectSetData *set_data);
    virtual ~TOMekaFish00();
    static TObjBase *create(ObjectSetData *set_data);
    static void release_static_instance();
    static void load_shared_resource();

    static const char *class_name;
    static BmlResource *model_resource;
};

LAYOUT_ASSERT(TOMekaFish00_size, sizeof(TOMekaFish00) == 0x100);
#endif
