#ifndef PSO_OBJECT_TOMEKAFISH01_H
#define PSO_OBJECT_TOMEKAFISH01_H

#include "types.h"
#include "pso/object/TODragonfly.h"

struct BmlResource;

// A mechanical fish (second model). A TODragonfly with its own model.
struct TOMekaFish01 : public TODragonfly {
    TOMekaFish01(ObjectSetData *set_data);
    virtual ~TOMekaFish01();
    static TObjBase *create(ObjectSetData *set_data);
    static void free_static_data();
    static void load_shared_resource();

    static const char *class_name;
    static BmlResource *model_resource;
};

LAYOUT_ASSERT(TOMekaFish01_size, sizeof(TOMekaFish01) == 0x100);
#endif
