#include "pso/ui/frontend/TAdTitleTexGC.h"
#include "pso/ui/frontend/TAdTitleGC.h"
#include "pso/ui/frontend/TAdGuideTxtGC.h"
#include "types.h"
#include "pso/ui/frontend/TAdBackTxtGC.h"
#include "pso/ui/frontend/TAdBackGC.h"
#include "pso/ui/frontend/TAdMultiConfirmGC.h"
#include "pso/ui/frontend/TAdMultiOkGC.h"

#include "pso/ui/frontend/TAdMultiChgGameModeGC.h"
#include "pso/ui/frontend/TAdMultiPlyChrSelectGC.h"
#include "pso/ui/frontend/TAdChrSelPlayerGC.h"
#include "pso/ui/frontend/TAdMultiPlayerNoGC.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/system/vector.h"
#include "pso/camera/TCameraCtrl.h"
#include "AngleUnits.h"
#include "ArrayCount.h"
#include "pso/system/TextGroup.h"

const char *multi_confirm_name = "TAdMultiConfirmGC";
#include "pso/ui/frontend/TAdChrSelPlyPlateGC.h"

extern "C" {
extern const char multi_confirm_empty_line[] = "";
}
#pragma push
#pragma opt_common_subs off

TAdMultiConfirmGC::TAdMultiConfirmGC(TObject *parent) : TObject(parent) {
    TAdMultiOkSetup arg;
    u32 i;
    u32 j;
    u32 n;
    TAdGuideTxtGC *p;
    m_name = multi_confirm_name;
    state = MULTI_CONFIRM_STATE_START;
    guide = 0;
    for (i = 0; i < ARRAY_COUNT(players); i++) {
        players[i] = 0;
    }
    new TAdBackGC(this);
    new TAdBackTxtGC(this);
    new TAdTitleGC(this, 16);
    new TAdTitleTexGC(this);
    count = 0;
    for (i = 0; i < ARRAY_COUNT(ids); i++) {
        ids[i] = 0;
    }
    for (i = 0; i < ARRAY_COUNT(players); i++) {
        if (is_multiplayer_character_slot_selected(i)) {
            ids[count] = i;
            count++;
        }
    }
    arg.count = count;
    arg.mask = 0;
    for (j = 0; j < (n = count); j++) {
        players[j] =
            TAdMultiPlyChrSelectGC::get_or_create_player(this, (TAdChrSelPlayerGC_layout_mode)(n + 1), j, ids[j]);
        new TAdMultiPlayerNoGC(this, count, j, ids[j]);
        arg.mask |= 1 << ids[j];
    }
    ok = new TAdMultiOkGC(this, &arg);
    p = new TAdGuideTxtGC(this);
    guide = p;
    guide->set_line(0, reinterpret_cast<const char *>(
                           (get_localized_text_entry(TEXT_GROUP_MULTI_CONFIRM, TEXT_MULTI_CONFIRM_ARE_YOU_READY))));
    guide->set_line(1, multi_confirm_empty_line);
    set_preview_camera();
}

#pragma pop

TAdMultiConfirmGC::~TAdMultiConfirmGC() {
    restore_default_camera();
}

void TAdMultiConfirmGC::run_task() {
    u32 j;
    u32 i;
    switch (this->state) {
    case MULTI_CONFIRM_STATE_START:
        this->state = MULTI_CONFIRM_STATE_REQUEST_PLAYER_MODELS;
        break;
    case MULTI_CONFIRM_STATE_REQUEST_PLAYER_MODELS:
        for (i = 0; i < ARRAY_COUNT(players); i++) {
            if (players[i] != NULL) {
                players[i]->request_state(CHR_SEL_PLAYER_STATE_LOAD + 1);
            }
        }
        this->state = MULTI_CONFIRM_STATE_WAIT_PLAYER_MODELS;
        break;
    case MULTI_CONFIRM_STATE_WAIT_PLAYER_MODELS:
        i = 1;
        for (j = 0; j < this->count; j++) {
            if (players[j] != NULL && !is_player_model_shown(players[j])) {
                i = 0;
                break;
            }
        }
        if ((s32)i == 1) {
            for (i = 0; i < this->count; i++) {
                if (players[i] != NULL) {
                    enable_spin_model(players[i]);
                    reset_animation_ticks(players[i]);
                }
            }
            this->state = MULTI_CONFIRM_STATE_WAIT_CONFIRM;
        }
        break;
    case MULTI_CONFIRM_STATE_WAIT_CONFIRM:
        if (ok->multi_confirm_cancel_requested() != 0) {
            TAdMultiChgGameModeGC::open_multi_ply_chr_select_scene();
        } else if (ok->are_all_entries_finished()) {
            TAdMultiChgGameModeGC::open_multi_sel_game_mode_scene();
        }
        break;
    }
}

void TAdMultiConfirmGC::render() {}

void TAdMultiConfirmGC::set_preview_camera() {
    CameraParams cam;
    Vec b = { 0.0f, 0.0f, 0.0f };
    Vec a = { 0.0f, 0.0f, -100.0f };
    VecCopy(&cam.position, &b);
    VecCopy(&cam.target, &a);
    cam.fov = ANGLE_DEGREES(36);
    activate_camera_mode(CAMERA_MODE_FIXED);
    set_active_camera_pose_from_params(&cam);
}

void TAdMultiConfirmGC::restore_default_camera() {
    CameraParams cam;
    Vec b = { 0.0f, 0.0f, 0.0f };
    Vec a = { 0.0f, 0.0f, -100.0f };
    VecCopy(&cam.position, &b);
    VecCopy(&cam.target, &a);
    cam.fov = ANGLE_DEGREES(77);
    activate_camera_mode(CAMERA_MODE_FIXED);
    set_active_camera_pose_from_params(&cam);
}
