#ifndef PSO_ENEMY_FLY_TOBJENEBM3FLYNEST_CARRYFLY_H
#define PSO_ENEMY_FLY_TOBJENEBM3FLYNEST_CARRYFLY_H
#include "types.h"
#include "pso/system/task/TObject.h"
#include <dolphin/mtx/GeoTypes.h>
#include "pso/system/NinjaTypes.h"

// TObjEneBm3FlyNest_CarryFly::state.
enum TObjEneBm3FlyNest_CarryFly_state {
    BM3_FLY_NEST_CARRY_FLY_STATE_WAIT = 0,    // at its offset from origin until *arrived reaches its index
    BM3_FLY_NEST_CARRY_FLY_STATE_RISE = 1,    // lets go and rises
    BM3_FLY_NEST_CARRY_FLY_STATE_FLY_OFF = 2, // flies an arc to the target and bursts there
};

// One of the six flies a TObjEneBm3FlyNest sends out (vtable __vt__26TObjEneBm3FlyNest_CarryFly):
// it waits at its offset from origin until *arrived reaches its index, then flies in an arc to
// target and bursts there. Field names are inferred from run_task/render/the ctor.
class TObjEneBm3FlyNest_CarryFly : public TObject {
public:
    static const char *name;
    TObjEneBm3FlyNest_CarryFly(TObject *parent, Vec *origin, Vec *target, Vec *unused, s32 *arrived, s32 index);
    virtual ~TObjEneBm3FlyNest_CarryFly();
    virtual void run_task();
    virtual void render();

    Vec offset; // 0x1C, drawn relative to origin (BM3_FLY_NEST_CARRY_FLY_STATE_WAIT) or target
    s32 index;  // 0x28
    TObjEneBm3FlyNest_CarryFly_state state; // 0x2C
    Vec *origin;                            // 0x30
    Vec *target;                            // 0x34
    s32 *arrived;                           // 0x38
    f32 pad_3c;                             // 0x3C, set to 1.0f
    s32 angle;                              // 0x40
    s32 pad_44;                             // 0x44, set to 0
    NJS_MOTION *motion;                     // 0x48, drawn with draw_model_motion
    f32 frame;                              // 0x4C
    Vec velocity;                           // 0x50
    f32 distance;                           // 0x5C
    f32 arc;                                // 0x60
    f32 height;                             // 0x64
};

LAYOUT_ASSERT(TObjEneBm3FlyNest_CarryFly_size, sizeof(TObjEneBm3FlyNest_CarryFly) == 0x68);

#endif
