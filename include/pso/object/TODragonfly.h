#ifndef PSO_OBJECT_TODRAGONFLY_H
#define PSO_OBJECT_TODRAGONFLY_H

#include "types.h"
#include "pso/object/base/TObjMapObject.h"

// TODragonfly's object_state, named after the run_task handler each runs.
enum TODragonfly_state {
    DRAGONFLY_STATE_IDLE = 0,   // update_idle
    DRAGONFLY_STATE_WANDER = 1, // update_wander_flight
    DRAGONFLY_STATE_REST = 2,   // update_rest: resting after a flight
    DRAGONFLY_STATE_FLEE = 3,   // update_flee_flight
};

// A small flier (the dragonflies, the mechanical fish and the biwa bugs)
// that idles near its set position, wanders to random points around it and
// flees from players who come close, bobbing up and down as it goes.
struct TODragonfly : public TObjMapObject {
    TODragonfly();
    virtual ~TODragonfly();
    // run_task's demo-mode step, empty in this build.
    virtual void update_demo();
    virtual void run_task();
    virtual void render();
    void update_idle();
    void update_wander_flight();
    void update_rest();
    void update_flee_flight();
    // Aims at a random point within wander_radius of home at the given
    // height; 0 when that point is where it already is.
    s32 pick_random_destination(f32 height);

    static const char *class_name;

    u8 pad_c8[0x4];
    s32 wait_timer;     // frames spent idle or resting
    f32 wander_radius;  // how far from home pick_random_destination may aim
    Vec destination;    // the point it is flying to
    Vec step;           // per-frame move toward destination, scaled by scale.z
    f32 bob_height;     // how far it bobs up and down
    f32 bob_offset;     // its current height above position
    f32 bob_rate;       // bobs per second
    s32 bob_angle_step; // bob phase advance per frame
    s32 bob_angle;      // bob phase
};

LAYOUT_ASSERT(TODragonfly_size, sizeof(TODragonfly) == 0x100);
#endif
