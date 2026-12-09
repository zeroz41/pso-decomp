#ifndef PSO_OBJECT_CITY_TOBJCITYELEVATOR_H
#define PSO_OBJECT_CITY_TOBJCITYELEVATOR_H
#include "types.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/object/city/TObjCityCommon.h"

// City model that rises and sinks along y every 300 frames.
class TObjCityElevator : public TObjBase, public TObjCityCommon {
public:
    TObjCityElevator(TObject *parent, ObjectSetData *set_data);
    virtual ~TObjCityElevator();
    static TObjBase *create(ObjectSetData *set_data);
    virtual void run_task();
    virtual void render();
    // Starts a rise from the rest height (state 1 with y_offset 0), as the constructor does.
    virtual void start_rising(s32);
    s32 state;
    s32 last_state;
    s32 wait_timer;
    f32 y_offset;
};

LAYOUT_ASSERT(TObjCityElevator_size, sizeof(TObjCityElevator) == 0xA0);

// TObjCityElevator::state (and last_state, the last move it made).
enum TObjCityElevator_state {
    CITY_ELEVATOR_WAIT = 0, // hidden, counting wait_timer down to the next move
    CITY_ELEVATOR_RISE = 1,
    CITY_ELEVATOR_SINK = 2,
};

#endif
