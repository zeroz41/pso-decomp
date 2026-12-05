#include "pso/render/CameraCapture.h"
#include "pso/boss/galgryphon/Boss5GryphonMotionEntry.h"
#include "pso/boss/galgryphon/TBoss5GryphonDemo.h"
#include "pso/system/vector.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/boss/galgryphon/TBoss5GryphonColli_C.h"
#include "types.h"
#include "pso/camera/CameraPlayback.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/network/TLobby.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TObject.h"
#include "pso/camera/CameraHelpers.h"
#include "pso/boss/goldragon/BossAssetVariant.h"
#include "ArrayCount.h"
#include "AngleUnits.h"

const char *TBoss5GryphonDemo::name = "TBoss5GryphonDemo";

void Boss5GryphonMotionEntry::init() {
    s32 i;
    state = GAL_GRYPHON_MODE_CHOOSE_ACTION;
    timer = -1;
    for (i = 0; i < ARRAY_COUNT(args.words); i++) {
        args.words[i] = 0;
    }
}

void set_camera_capture_overlay_alpha(int alpha) {
    camera_capture_overlay_alpha = alpha;
    camera_capture_flags |= CAPTURE_OVERLAY_REQUESTED;
}

TBoss5GryphonDemo::TBoss5GryphonDemo(TObject *parent, s32 *done_flag, f32 frame_step) : TObject(parent) {
    CameraPlayback c;
    this->m_name = TBoss5GryphonDemo::name;
    this->frame_step = frame_step;
    this->frame = 0.0f;
    this->done_flag = done_flag;
    switch (get_boss_asset_variant()) {
    case 0:
        c.bank = 1;
        c.index = 0;
        c.flags = 0;
        c.frame = this->frame;
        c.frame_step = this->frame_step;
        activate_camera_mode(CAMERA_MODE_SCRIPTED);
        c.play(ANGLE_DEGREES(50));
        break;
    }
}

TBoss5GryphonDemo::~TBoss5GryphonDemo() {}

void TBoss5GryphonDemo::run_task() {
    CameraPlayback *scripted_camera_playback;
    scripted_camera_playback = get_scripted_camera_playback();
    set_camera_capture_overlay_alpha(0x8F);
    if ((scripted_camera_playback->flags & CameraPlayback::FLAG_DONE) || *this->done_flag == 0) {
        restore_player_cameras();
        this->queue_destruction();
    }
}

void TBoss5GryphonDemo::render() {}
