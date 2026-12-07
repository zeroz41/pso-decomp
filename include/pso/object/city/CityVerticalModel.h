#ifndef PSO_OBJECT_CITY_CITYVERTICALMODEL_H
#define PSO_OBJECT_CITY_CITYVERTICALMODEL_H

#include "types.h"

// TObjCityVerticalModel::state (and last_state, the last move it made).
enum TObjCityVerticalModel_state {
    CITY_VERTICAL_MODEL_WAIT = 0, // hidden, counting wait_timer down to the next move
    CITY_VERTICAL_MODEL_RISE = 1,
    CITY_VERTICAL_MODEL_SINK = 2,
};

struct ObjectSetData;
class TObjBase;

TObjBase *create_city_vertical_model(ObjectSetData *set_data);

#endif
