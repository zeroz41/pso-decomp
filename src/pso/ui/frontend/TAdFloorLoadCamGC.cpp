#include "types.h"
#include "pso/ui/frontend/TAdFloorLoadCamGC.h"
#include "pso/system/vector.h"

#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/frontend/TAdMultiChgGameModeGC.h"
#include <ginja/AngleLookup.h>
#include <ginja/MatrixStack.h>
#include <ginja/MatrixVector.h>
#include "pso/system/ControllerInputState.h"
#include "pso/quest/challenge/TChallenge4PResult.h"
#include "pso/player/TObjPlayer.h"
#include "AngleUnits.h"

const char *floor_load_cam_class_name = "TAdFloorLoadCamGC";

TAdFloorLoadCamGC::TAdFloorLoadCamGC(TObject *parent, s32 mode) : TObject(parent) {
    m_name = floor_load_cam_class_name;
    this->ticks = 0;
    this->angle = 0;
    this->up.x = 0.0f;
    this->up.y = 0.0f;
    this->up.z = 0.0f;
    this->mode = mode;
    TAdMultiChgGameModeGC::set_default_camera();
}

TAdFloorLoadCamGC::~TAdFloorLoadCamGC() {
    TCameraCtrl::reset_up_vector();
}

void TAdFloorLoadCamGC::run_task() {
    Vec up;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    f32 dz;
    s16 tilt;
    s32 a;
    activate_camera_mode(CAMERA_MODE_FIXED);
    this->ticks++;
    tilt = controller_physical_port_bank.controllers[0].stick_x;
    this->angle +=
        (s32)(DEGREES_TO_ANGLE * (f32)(s32)(-0.1f * (f32)controller_physical_port_bank.controllers[0].cstick_y)) / 10 +
        0x1B4;
    a = this->angle;
    if (a >= 0x10000) {
        a -= 0x10000;
    }
    this->angle = a;
    this->pos.x = 1.2f * sin_table_lookup(this->angle);
    this->pos.y = 100.0f * cos_table_lookup(this->angle);
    this->pos.z = 100.0f * sin_table_lookup(this->angle);
    this->target.x = 0.0f;
    this->target.y = 99.3f * cos_table_lookup(this->angle + 0x1B4);
    this->target.z = 99.3f * sin_table_lookup(this->angle + 0x1B4);
    if (this->mode == 0) {
        x = __fmadds(0.4f, (f32)tilt, -this->pos.x);
        y = -this->pos.y;
        z = -this->pos.z;
    } else {
        x = __fmadds(0.4f, (f32)tilt, this->pos.x);
        y = this->pos.y;
        z = this->pos.z;
    }
    dx = (x - this->up.x) / 15.0f;
    dy = (y - this->up.y) / 15.0f;
    dz = (z - this->up.z) / 15.0f;
    this->up.x += dx;
    this->up.y += dy;
    this->up.z += dz;
    VecCopy(&up, (const Vec *)&this->up);
    if (vec_squared_length(&this->up) == 0.0f) {
        up.y = 1.0f;
    } else {
        normalize_vector(&up);
    }
    TCameraCtrl::copy_vec_to_default(&up);
    set_active_camera_pose(&this->pos, &this->target);
}

void TAdFloorLoadCamGC::render() {}

void set_player_hold_flag(TObjPlayer *player) {
    player->state_flags |= 0x40000000;
}

void clear_player_hold_flag(TObjPlayer *player) {
    player->state_flags &= ~0x40000000;
}

s32 TChallenge4PResult::get_slot_index() {
    return slot_index;
}
