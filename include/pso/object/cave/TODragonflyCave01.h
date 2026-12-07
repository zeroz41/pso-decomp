#ifndef PSO_OBJECT_CAVE_TODRAGONFLYCAVE01_H
#define PSO_OBJECT_CAVE_TODRAGONFLYCAVE01_H

#include "types.h"
#include "pso/object/TODragonfly.h"

struct BmlResource;

// The cave dragonfly (the VR spaceships and battle stage use its ex model).
struct TODragonflyCave01 : public TODragonfly {
    TODragonflyCave01(ObjectSetData *set_data);
    virtual ~TODragonflyCave01();
    static TObjBase *create(ObjectSetData *set_data);
    static void release_static_instance();
    static void load_resources();

    static const char *class_name;
    static BmlResource *model_resource;
};

LAYOUT_ASSERT(TODragonflyCave01_size, sizeof(TODragonflyCave01) == 0x100);

#endif
