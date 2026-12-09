#ifndef PSO_OBJECT_CITY_CITYVERTICALMODEL_H
#define PSO_OBJECT_CITY_CITYVERTICALMODEL_H

#include "types.h"

// TObjCityElevator::state (and last_state, the last move it made).
enum TObjCityElevator_state {
    CITY_ELEVATOR_WAIT = 0, // hidden, counting wait_timer down to the next move
    CITY_ELEVATOR_RISE = 1,
    CITY_ELEVATOR_SINK = 2,
};

struct ObjectSetData;
class TObjBase;

TObjBase *create_city_vertical_model(ObjectSetData *set_data);

#endif
