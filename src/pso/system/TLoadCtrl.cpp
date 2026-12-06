#include "types.h"
#include "pso/player/LocalClientId.h"
#include "pso/map/FloorTransition.h"
#include "pso/audio/SoundRequests.h"
#include "pso/audio/MusicControl.h"
#include "pso/system/TLoadCtrl.h"
#include "pso/ui/frontend/TAdFadeGC.h"
#include "pso/ui/frontend/TAdFloorLoadGC.h"
#include "pso/ui/frontend/TAdFloorLoadPrtGC.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/system/main_loop.h"
#include "pso/ui/frontend/TAdLoadQuestGC.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/keyboard/TKeyBoardControl.h"
#include "pso/network/TLobby.h"

#include "pso/system/vector.h"
#include "pso/ui/hud/TNowLoading.h"
#include "pso/system/ControllerInput.h"

TLoadCtrl *TLoadCtrl::instance;

TLoadCtrl_loading_mode TLoadCtrl::loading_mode;

TAdFadeGC *load_ctrl_fade_task;

const char *TLoadCtrl::class_name = "TLoadCtrl";
// The TNowLoading constructor copies it to TNowLoading::m_position.
const Vec now_loading_pos = { 0.0f, 0.0f, -100.0f };

void TLoadCtrl::poll_default() {
    start_loading(LOADING_MODE_NOW_LOADING);
}

void TLoadCtrl::start_loading(u32 mode) {
    TCameraCtrl::reset_view_state();
    TCameraCtrl::init_default_view();
    if (mode == LOADING_MODE_FLOOR) {
        s32 entrance = select_area_entrance(&floor_transition_state);
        if (entrance == 0) {
            mode = LOADING_MODE_FLOOR_MAP1;
        } else if (entrance == 1) {
            mode = LOADING_MODE_FLOOR_MAP2;
        } else {
            mode = LOADING_MODE_NOW_LOADING;
        }
    }
    switch ((s32)mode) {
    case LOADING_MODE_NOW_LOADING:
        TNowLoading::setup();
        break;
    case LOADING_MODE_QUEST:
        TAdLoadQuestGC::setup();
        break;
    case LOADING_MODE_FLOOR_MAP1:
    case LOADING_MODE_FLOOR_MAP2:
        TAdFloorLoadGC::setup();
        break;
    }
    loading_mode = (TLoadCtrl_loading_mode)mode;
    switch ((s32)mode) {
    case LOADING_MODE_FLOOR:
        break;
    case LOADING_MODE_NOW_LOADING:
        start_bgm_stream(LOADING_MUSIC_BASS);
        break;
    case LOADING_MODE_QUEST:
        start_bgm_stream(LOADING_MUSIC_QUEST);
        break;
    case LOADING_MODE_FLOOR_MAP1:
        start_bgm_stream(LOADING_MUSIC_MAP1);
        break;
    case LOADING_MODE_FLOOR_MAP2:
        start_bgm_stream(LOADING_MUSIC_MAP2);
        break;
    }
    new TCameraCtrl(tl_camera);
    instance = new TLoadCtrl(tl_su);
}

void TLoadCtrl::cleanup_scene() {
    TLoadCtrl *load_ctrl = instance;
    if (load_ctrl != NULL) {
        load_ctrl->queue_destruction();
        instance = NULL;
    }
    switch (loading_mode) {
    case LOADING_MODE_NOW_LOADING:
        release_bgm_resource();
        TNowLoading::cleanup();
        break;
    case LOADING_MODE_QUEST:
        release_bgm_resource();
        TAdLoadQuestGC::cleanup();
        break;
    case LOADING_MODE_FLOOR_MAP1:
    case LOADING_MODE_FLOOR_MAP2:
        release_bgm_resource();
        TAdFloorLoadGC::cleanup();
        break;
    }
    TCameraCtrl::reset_default_view();
    TCameraCtrl::reset();
    if (camera_ctrl_instance != NULL) {
        delete camera_ctrl_instance;
        camera_ctrl_instance = NULL;
    }
    TCameraCtrl::reset_view_state();
    TCameraCtrl::init_default_view();
    TCameraCtrl::create();
}

TLoadCtrl::TLoadCtrl(TObject *parent) : TObject(parent) {
    m_poll_input = 1;
    load_ctrl_fade_task = NULL;
    m_frame_count = 0;
    m_name = class_name;
    if ((u32)loading_mode == LOADING_MODE_NOW_LOADING || (u32)loading_mode == LOADING_MODE_QUEST) {
        load_ctrl_fade_task = new TAdFadeGC(tl_fade, TAD_FADE_MODE_FROM_BLACK);
    }
}

TLoadCtrl::~TLoadCtrl() {
    if (load_ctrl_fade_task != NULL) {
        load_ctrl_fade_task->queue_destruction();
        load_ctrl_fade_task = NULL;
    }
    if (instance != NULL) {
        instance = NULL;
    }
}

void TLoadCtrl::run_task() {
    if (instance != NULL) {
        if (load_ctrl_fade_task != NULL && !load_ctrl_fade_task->all_parents_unqueued_for_destruction()) {
            load_ctrl_fade_task = NULL;
        }
        if (++m_frame_count == 2) {
            switch (loading_mode) {
            case LOADING_MODE_NOW_LOADING:
                new TNowLoading(this, (Vec *)&now_loading_pos);
                break;
            case LOADING_MODE_QUEST:
                new TAdLoadQuestGC(this);
                break;
            case LOADING_MODE_FLOOR:
                break;
            case LOADING_MODE_FLOOR_MAP1:
                new TAdFloorLoadGC(this, 0);
                break;
            case LOADING_MODE_FLOOR_MAP2:
                new TAdFloorLoadGC(this, 1);
                break;
            }
        }
        if (m_poll_input != 0) {
            update_controller_input();
            update_keyboard_input_frame();
        }
        update_sound_request_slots();
        Vec position = { 0.0f, 0.0f, 0.0f };
        Vec target = { 0.0f, 0.0f, -1.0f };
        activate_camera_mode(CAMERA_MODE_FIXED);
        set_active_camera_pose(&position, &target);
    }
}

void TLoadCtrl::render() {}

BOOL TLoadCtrl::is_loading() {
    return instance ? TRUE : FALSE;
}

void TLoadCtrl::set_poll_input(s32 poll_input) {
    if (instance != NULL) {
        instance->m_poll_input = poll_input;
    }
}
