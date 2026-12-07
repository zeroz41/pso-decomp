#ifndef PSO_OBJECT_MINE_TOCAPSULEMACHINE01_H
#define PSO_OBJECT_MINE_TOCAPSULEMACHINE01_H

#include "types.h"
#include "pso/object/base/TObjMapObject.h"

struct TOCapsuleMachine01 : public TObjMapObject {
    TOCapsuleMachine01(ObjectSetData *set_data);
    virtual ~TOCapsuleMachine01();
    virtual void run_task();
    virtual void render();
    static TObjBase *create(ObjectSetData *set_data);
    static void reset_static_state();
    static void alloc_and_load_resource();
};

LAYOUT_ASSERT(TOCapsuleMachine01_size, sizeof(TOCapsuleMachine01) == 0xC8);

#endif
