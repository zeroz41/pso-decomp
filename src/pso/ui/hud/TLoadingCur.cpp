#include "pso/system/SoundEffect.h"
#include "types.h"
#include "pso/render/render_util.h"
#include <ginja/MatrixStack.h>
#include "pso/system/vector.h"
#include "pso/ui/hud/TLoadingCur.h"
#include <stddef.h>
#include "pso/ui/hud/TNowLoading.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjAction.h"
#include "pso/system/ControllerInput.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/system/NinjaTypes.h"

#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include <ginja/MatrixVector.h>
#include <ginja/MatrixReflect.h>
#include <ginja/gjSystem.h>
#include "fused.h"
#include "pso/system/ControllerInputState.h"
#include "pso/system/scene/OfflineGameScene.h"

const char *TLoadingCur::class_name = "TLoadingCur";
extern const Angle3 zero_particle_angles = { 0, 0, 0 };

TLoadingCur::TLoadingCur(TObject *parent, Vec *pos) : TObject(parent) {
    Angle3 angles;
    m_name = class_name;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    velocity.x = 0.0f;
    velocity.y = 0.0f;
    velocity.z = 0.0f;
    anchor.x = __fmadds(100.0f, ninja_camera.vx, ninja_camera.px);
    anchor.y = __fmadds(100.0f, ninja_camera.vy, ninja_camera.py);
    anchor.z = __fmadds(100.0f, ninja_camera.vz, ninja_camera.pz);
    facing.x = -ninja_camera.vx;
    facing.y = -ninja_camera.vy;
    facing.z = -ninja_camera.vz;
    angles.x = 0;
    angles.y = 0;
    angles.z = 0;
    direction_to_rotation_xz(&facing, &angles.x, &angles.z);
    particle = create_particle_controller_with_angles(&offset, &angles, 22, 1);
}

TLoadingCur::~TLoadingCur() {
    if (particle != NULL) {
        particle->queue_destruction();
        particle = NULL;
    }
}

#pragma push
#pragma fp_contract on

void TLoadingCur::run_task() {
    f32 x = 0.0f;
    f32 y = x;
    u32 flags;
    ControllerInputContext *p;
    f32 z;
    FUSED_ADD_TO(x, 0.0078125f, (f32)controller_input_state.controllers[0].stick_x);
    FUSED_SUB_FROM(y, 0.0078125f, (f32)controller_input_state.controllers[0].stick_y);
    FUSED_ADD_TO(x, 0.0078125f, (f32)controller_input_state.controllers[0].cstick_x);
    FUSED_SUB_FROM(y, 0.0078125f, (f32)controller_input_state.controllers[0].cstick_y);
    flags = controller_input_state.controllers[0].buttons;
    if (flags & BUTTON_UP) {
        y += 1.0f;
    }
    if (flags & BUTTON_DOWN) {
        y -= 1.0f;
    }
    if (flags & BUTTON_RIGHT) {
        x += 1.0f;
    }
    if (flags & BUTTON_LEFT) {
        x -= 1.0f;
    }
    p = &controller_input_state.keyboard;
    if (test_held_buttons_with_sticks(p, BUTTON_UP)) {
        y += 1.0f;
    }
    if (test_held_buttons_with_sticks(p, BUTTON_DOWN)) {
        y -= 1.0f;
    }
    if (test_held_buttons_with_sticks(p, BUTTON_RIGHT)) {
        x += 1.0f;
    }
    if (test_held_buttons_with_sticks(p, BUTTON_LEFT)) {
        x -= 1.0f;
    }
    velocity.x = __fmadds(0.51f, x, velocity.x);
    velocity.y = __fmadds(0.51f, y, velocity.y);
    velocity.z += (z = 0.0f);
    offset.x += velocity.x;
    offset.y += velocity.y;
    offset.z += velocity.z;
    velocity.x *= 0.9f;
    velocity.y *= 0.9f;
    velocity.z *= 0.9f;
    // VecCopy reads the position calc_loading_cursor_pos returns, with no named copy.
#ifdef __MWERKS__
    VecCopy(&anchor, &static_cast<const Vec &>(calc_loading_cursor_pos()));
#else
    Vec cursor_pos = calc_loading_cursor_pos();
    VecCopy(&anchor, &cursor_pos);
#endif
    update_camera_facing_offset();
    if (x != 0.0f || y != 0.0f) {
        if (is_split_screen()) {
            play_persistent_sound(0x53C10, this, &pos, 0, 1);
        } else {
            play_persistent_sound(0x53C10, this, &pos, 0, 0);
        }
    }
}

#pragma pop

void TLoadingCur::render() {
    keep_on_screen();
}

void TLoadingCur::keep_on_screen() {
    f32 screen[2];
    NJS_POINT2 push;
    push_matrix();
    project_world_to_screen(NULL, &pos, screen);
    pop_matrix();
    if (calc_clamp_offset(screen, &push) != 0) {
        Vec step;
        step.x = push.x;
        step.y = push.y;
        step.z = 0.0f;
        step.x *= 0.07f;
        step.y *= -0.07f;
        step.z *= 0.07f;
        velocity.x += step.x;
        velocity.y += step.y;
        velocity.z += step.z;
    }
}

s32 TLoadingCur::calc_clamp_offset(const f32 *screen, NJS_POINT2 *push) {
    f32 x = screen[0];
    f32 y;
    if (x < 30.0f) {
        push->x = 30.0f - x;
    } else if (x > 610.0f) {
        push->x = 610.0f - x;
    } else {
        push->x = 0.0f;
    }
    y = screen[1];
    if (y < 50.0f) {
        push->y = 50.0f - y;
    } else if (y > 430.0f) {
        push->y = 430.0f - y;
    } else {
        push->y = 0.0f;
    }
    if (push->x * push->x + push->y * push->y <= 0.0f) {
        return 0;
    }
    return 1;
}

Vec TLoadingCur::calc_loading_cursor_pos() {
    if (camera_ctrl_instance != NULL) {
        anchor.x = __fmadds(100.0f, ninja_camera.vx, ninja_camera.px);
        anchor.y = __fmadds(100.0f, ninja_camera.vy, ninja_camera.py);
        anchor.z = __fmadds(100.0f, ninja_camera.vz, ninja_camera.pz);
    }
    return anchor;
}

void TLoadingCur::update_camera_facing_offset() {
    Angle3 angles;
    if (particle != NULL) {
        VecCopy(&pos, &offset);
        angles.x = zero_particle_angles.x;
        angles.y = zero_particle_angles.y;
        angles.z = zero_particle_angles.z;
        facing.x = -ninja_camera.vx;
        facing.y = -ninja_camera.vy;
        facing.z = -ninja_camera.vz;
        direction_to_rotation_xy(&facing, &angles.x, &angles.y);
        push_matrix_from(identity_matrix);
        rotate_matrix_y(NULL, angles.y);
        rotate_matrix_x(NULL, angles.x);
        rotate_vector_by_matrix(0, &offset, &pos);
        pop_matrices(1);
        vec3_add_to(&pos, &anchor);
        particle->set_position(&pos);
    }
}
