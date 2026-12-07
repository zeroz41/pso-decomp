#ifndef PSO_OBJECT_MINE_TOHANGERMACHINE01_H
#define PSO_OBJECT_MINE_TOHANGERMACHINE01_H

#include "types.h"
#include "pso/object/base/TObjMapObject.h"

struct TOHangerMachine01 : public TObjMapObject {
    TOHangerMachine01(ObjectSetData *set_data);
    virtual ~TOHangerMachine01();
    virtual void run_task();
    virtual void render();
    static TObjBase *create(ObjectSetData *set_data);
    static void free_static_model();
    static void load_shared_resource();
    s32 fan_angle;
};

LAYOUT_ASSERT(TOHangerMachine01_size, sizeof(TOHangerMachine01) == 0xCC);

#endif
