#ifndef PSO_OBJECT_CAVE_TOAIRCONCAVE01_H
#define PSO_OBJECT_CAVE_TOAIRCONCAVE01_H

#include "types.h"
#include "pso/object/base/TObjMapObject.h"

struct TOAirconCave01 : public TObjMapObject {
    TOAirconCave01(TObject *parent, ObjectSetData *set_data);
    virtual ~TOAirconCave01();
    virtual void render();
    static TObjBase *create(ObjectSetData *set_data);
    static void release_static_resource();
    static void load_shared_resource();
};

LAYOUT_ASSERT(TOAirconCave01_size, sizeof(TOAirconCave01) == 0xC8);
#endif
