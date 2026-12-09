// Camera math helpers.
#include "types.h"
#include "pso/camera/CameraHelpers.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/system/NinjaTypes.h"
#include <ginja/MatrixVector.h>
#include "pso/object/base/TObjActionHelpers.h"
#include "pso/render/render_util.h"
#include "pso/system/vector.h"
#include "AngleUnits.h"

s32 approach_camera_angle(s32 angle, s32 target, s32 rate) {
    if (angle_difference_abs(target, angle) < (rate * 0x7F)) {
        return target;
    }
    return approach_angle_limited(angle, target, rate * 0x7F);
}

BOOL approach_camera_vector(Vec *current, Vec *target, f32 rate) {
    f32 base_step;
    Vec delta;
    delta.x = current->x - target->x;
    delta.y = current->y - target->y;
    delta.z = current->z - target->z;
    f32 distance = vector_length(&delta);
    base_step = 0.16f * distance;
    f32 step = base_step * rate;
    if (distance > step) {
        if (step >= 5.0) {
            step = 12.0f;
        }
        approach_vector_fixed_distance(current, target, current, step);
        return FALSE;
    }
    target->x = current->x;
    target->y = current->y;
    target->z = current->z;
    return TRUE;
}

void direction_to_pitch_yaw(Vec *direction, s32 *pitch, s32 *yaw) {
    *yaw = (s32)(RADIANS_TO_ANGLE * atan2_float(-direction->x, -direction->z));
    f32 horizontal = newton_sqrtf(direction->x * direction->x + direction->z * direction->z);
    *pitch = (s32)(RADIANS_TO_ANGLE * atan2_float(direction->y, horizontal));
}

void step_camera_scalar(const f32 *current, const f32 *target, f32 *output, f32 step) {
    f32 distance = fabs_float(*current - *target);
    if (distance == 0.0f || distance <= step) {
        *output = *target;
        return;
    }
    f32 value = *current;
    if (value < *target) {
        *output = value + step;
        return;
    }
    *output = value - step;
}

s32 approach_camera_scalar(f32 *current, f32 *target, f32 rate) {
    f32 distance = fabs_float(*current - *target);
    f32 step = 0.16f * distance * rate;
    if (distance > step) {
        step_camera_scalar(current, target, current, step);
        return 0;
    }
    *current = *target;
    return 1;
}
