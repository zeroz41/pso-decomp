#include "types.h"
#include "pso/object/base/TObjActionData.h"
#include "AngleUnits.h"

// TObjAction's constants (doubles, MESETA/MISS, angle scale).

const f64 accuracy_distance_penalty_scale = 0.01;

const f64 newton_sqrt_half = 0.5;

const f64 newton_sqrt_three = 3.0;

const char meseta_label_text[7] ATTRIBUTE_ALIGN(4) = "MESETA";

const char miss_label_text[5] ATTRIBUTE_ALIGN(4) = "MISS";

const f64 angle_units_per_radian = RADIANS_TO_ANGLE;
