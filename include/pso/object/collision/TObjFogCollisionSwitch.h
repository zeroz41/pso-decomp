#ifndef PSO_OBJECT_COLLISION_TOBJFOGCOLLISIONSWITCH_H
#define PSO_OBJECT_COLLISION_TOBJFOGCOLLISIONSWITCH_H

#include "types.h"
#include "pso/object/collision/TObjFogCollision.h"

struct TObjFogCollisionSwitch : public TObjFogCollision {
    TObjFogCollisionSwitch(TObject *parent, ObjectSetData *set);
    virtual ~TObjFogCollisionSwitch();
    s32 get_switch_mode();
    virtual void draw_debug_text();
    virtual void init_params();
    virtual void run_task();
    static TObjBase *create(ObjectSetData *set_data);
};

LAYOUT_ASSERT(TObjFogCollisionSwitch_size, sizeof(TObjFogCollisionSwitch) == 0x98);
#endif
