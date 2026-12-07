#ifndef PSO_OBJECT_SWITCH_TOSWITCHTIMER_H
#define PSO_OBJECT_SWITCH_TOSWITCHTIMER_H

#include "types.h"
#include "pso/object/base/TObjMotion.h"

struct TOSwitchTimer : public TObjBase {
    enum state_id {
        STATE_WAIT_TRIGGER = 0,
        STATE_COUNT_DOWN = 1,
    };

    // mode values: what send_switch_states does when the count ends.
    enum mode_id {
        MODE_CLEAR_TRIGGER = 0,
        MODE_SET_TARGETS = 1,
        MODE_COUNT = 2,
    };

    static void free_resources();
    static void load_resources();
    TOSwitchTimer(TObject *parent, ObjectSetData *set_data);
    virtual ~TOSwitchTimer();
    void init_from_set_data();
    void send_switch_states();
    s32 state;              // a state_id
    s32 timer;              // frames since the trigger
    u32 mode;               // rotation_x: a mode_id
    s32 tick_sound;         // rotation_y: 1 beeps while counting
    s32 duration;           // rotation_z: frames to count
    s32 steady_after;       // three quarters of duration: the beeps turn into one steady sound
    u16 trigger_switch;     // set_params[0]: the floor switch that starts it, 0xFFFF for none
    u16 target_switches[3]; // the high half of set_params[0..2]: switches set when it ends (SET_TARGETS)
    u8 trigger_state;       // the trigger switch's state last frame
    virtual void render();
    virtual void run_task();
    static TObjBase *create(ObjectSetData *set_data);
    u8 pad_B1[0x3];
    s32 floor;
};

LAYOUT_ASSERT(TOSwitchTimer_size, sizeof(TOSwitchTimer) == 0xB8);

#endif
