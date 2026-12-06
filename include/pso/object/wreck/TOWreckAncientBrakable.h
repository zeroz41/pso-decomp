#ifndef PSO_OBJECT_WRECK_TOWRECKANCIENTBRAKABLE_H
#define PSO_OBJECT_WRECK_TOWRECKANCIENTBRAKABLE_H

#include "types.h"
#include "pso/object/wreck/TOWreckAncient.h"

// TOWreckAncientBrakable::state.
enum TOWreckAncientBrakable_state {
    WRECK_ANCIENT_BRAKABLE_INTACT = 0, // waiting for switch_id
    WRECK_ANCIENT_BRAKABLE_BROKEN = 1, // broken: removed on the next frame
};

struct TOWreckAncientBrakable : public TOWreckAncient {
    TOWreckAncientBrakable(s32 model_index);
    virtual ~TOWreckAncientBrakable();
    virtual void run_task();
    // Inferred: run_demo_task (empty; run_task calls it in demo mode).
    void run_task_stub();
    void spawn_debris();
    u32 state;     // TOWreckAncientBrakable_state
    s32 switch_id; // inferred: the floor switch that breaks it, -1 for none (is_current_floor_switch_set)
};

LAYOUT_ASSERT(TOWreckAncientBrakable_size, sizeof(TOWreckAncientBrakable) == 0xBC);
#endif
