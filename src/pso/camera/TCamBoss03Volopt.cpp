// The Vol Opt camera (CAMERA_MODE_VOL_OPT), and the TCamera virtuals that do
// nothing.
#include "types.h"
#include "pso/camera/TCamBoss03Volopt.h"
#include "pso/camera/TCamera.h"
#include "pso/system/vector.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/player/PlayerSlots.h"
#include "pso/player/TObjPlayer.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixVector.h>

TCamBoss03Volopt::TCamBoss03Volopt() : TCamera() {
    this->flags = FLAG_CHECK_OBSTRUCTION | FLAG_SMOOTH_POSE;
    this->set_target(get_player_by_client_id(0));
}

TCamBoss03Volopt::~TCamBoss03Volopt() {}

void TCamBoss03Volopt::run_task() {
    Vec dir;
    Vec *focus;
    this->eye_rate = 1.0f;
    if (this->actor != NULL) {
        focus = TBoss3Volopt::get_camera_focus();
        if (focus != NULL) {
            VecCopy(&this->target, focus);
            dir.x = this->actor->position.x - focus->x;
            dir.z = this->actor->position.z - focus->z;
            dir.y = 0.0f;
            if (vector_length(&dir) != 0.0f) {
                normalize_vector(&dir);
                this->position.x = __fmadds(30.0f, dir.x, this->actor->position.x);
                this->position.y = 10.0f + this->actor->position.y;
                this->position.z = __fmadds(30.0f, dir.z, this->actor->position.z);
            }
        }
    }
}

TCamera *TCamBoss03Volopt::create() {
    return new TCamBoss03Volopt();
}

void TCamera::init_pose() {}

void TCamera::reset_to_actor(TObjPlayer *) {}

void TCamera::reset_to_actor_offset(TObjPlayer *, Vec *) {}

void TCamera::reset_state() {}

void TCamera::apply_camera_params(s32) {}
