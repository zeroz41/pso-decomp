#ifndef PSO_OBJECT_MINE_TOMONITORMACHINE01_H
#define PSO_OBJECT_MINE_TOMONITORMACHINE01_H

#include "types.h"
#include "pso/object/base/TObjMapObject.h"

// TOMonitorMachine01's object_state.
enum TOMonitorMachine01_state {
    MONITOR_MACHINE_CLOSED = 0,  // halves shut; set_params[0] steps to the next screen
    MONITOR_MACHINE_OPENING = 1, // halves slide apart, the screen grows
    MONITOR_MACHINE_SHOWING = 2,
    MONITOR_MACHINE_CLOSING = 3,
};

struct TOMonitorMachine01 : public TObjMapObject {
    TOMonitorMachine01(ObjectSetData *set_data);
    virtual ~TOMonitorMachine01();
    virtual void run_task();
    virtual void render();
    static void *create(ObjectSetData *set_data);
    static void reset_static_state();
    static void load_resources();
    u8 pad_C8[0x4];
    f32 slide;        // the screen halves' slide offset
    f32 screen_scale; // the screen's scale
    f32 hold_timer;   // frames in the current hold phase
};

LAYOUT_ASSERT(TOMonitorMachine01_size, sizeof(TOMonitorMachine01) == 0xD8);

#endif
