#include "types.h"
#include "pso/camera/TCameraDebugOrbit.h"
#include <ginja/AngleLookup.h>
#include "pso/system/ControllerInputState.h"

TCameraDebugOrbit::TCameraDebugOrbit() {
    distance = 10.0f;
    flags = 0;
}

TCameraDebugOrbit::~TCameraDebugOrbit() {}

void TCameraDebugOrbit::run_task() {
    ControllerInputContext *pad = &controller_input_state.controllers[1];
    u32 buttons = pad->buttons;
    s16 stick_x = pad->stick_x;
    s16 stick_y = pad->stick_y;
    f32 radius;
    if (buttons & BUTTON_L) {
        distance += 2.2f;
    } else if (buttons & BUTTON_R) {
        distance -= 2.2f;
    }
    if (distance < 10.0f) {
        distance = 10.0f;
    }
    if (distance > 300.0f) {
        distance = 300.0f;
    }
    yaw += stick_x * 3;
    pitch += stick_y * 3;
    radius = distance * cos_table_lookup(pitch);
    position.x = __fmadds(radius, sin_table_lookup(yaw), target.x);
    position.y = __fnmsubs(distance, sin_table_lookup(pitch), target.y);
    position.z = __fmadds(radius, cos_table_lookup(yaw), target.z);
}

TCameraController *TCameraDebugOrbit::create() {
    return new TCameraDebugOrbit();
}
