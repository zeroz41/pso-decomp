#ifndef PSO_OBJECT_FENCE_TOFENCEBASE_H
#define PSO_OBJECT_FENCE_TOFENCEBASE_H
#include "types.h"
#include "pso/object/base/TObjMapObject.h"

// TOFenceBase::trigger_mode: what opens the fence.
enum TOFenceBase_trigger {
    FENCE_TRIGGER_NEVER = 0,
    FENCE_TRIGGER_PLAYER_NEAR = 1, // a player within 70 (closes again past 100)
    FENCE_TRIGGER_SWITCH = 2,      // switch_id set
};

// TOFenceBase's object_state, set by open and close.
enum TOFenceBase_state {
    FENCE_CLOSED = 0,
    FENCE_OPEN = 1,
};

// The base of the fences (TOFenceAncient01-04): a map object that opens
// when a player comes near or a floor switch is set (FENCE_TRIGGER_PLAYER_NEAR or FENCE_TRIGGER_SWITCH).
class TOFenceBase : public TObjMapObject {
public:
    TOFenceBase(TObject *parent);
    virtual ~TOFenceBase();
    virtual void run_task();
    virtual void render();
    // trigger_mode's condition met / lost: the fences drop or raise their
    // collision and start or stop their motion.
    virtual void open();
    virtual void close();
    // The step run_task takes in demo mode.
    virtual void update_demo();
    void check_trigger();
    void update_trigger();
    // set_params[1] clamped to 0-3: which of the fence's four texture lists
    // (its model's own, o_fence_ancient_b/g/p.gvm) it draws with.
    s32 read_texture_variant();
    // set_params[0]: no switch (negative) is FENCE_TRIGGER_PLAYER_NEAR, a switch
    // id up to 0x100 is FENCE_TRIGGER_SWITCH, anything above never opens.
    s32 read_trigger_params();
    TOFenceBase_trigger trigger_mode;
    s32 switch_id;
    s32 is_open; // 1 draws the root model posed instead of the motion
    s32 texture_variant;
};

LAYOUT_ASSERT(TOFenceBaseSize, sizeof(TOFenceBase) == 0xD8);

#endif
