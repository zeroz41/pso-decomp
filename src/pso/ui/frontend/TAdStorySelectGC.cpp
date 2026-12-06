#include "pso/system/SoundEffect.h"
#include "pso/ui/frontend/TAdTitleTexGC.h"
#include "pso/ui/frontend/TAdTitleGC.h"
#include "pso/ui/frontend/TAdRayGC.h"
#include "pso/ui/frontend/TAdGuideTxtGC.h"
#include "pso/ui/frontend/TAdSelectCurGC.h"
#include "pso/ui/frontend/TAdStorySelectGC.h"
#include "pso/ui/frontend/TAdDrawLineCtrl.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/ui/frontend/MultiChrSelectSlot.h"
#include "pso/object/lobby/TObjPathObj.h"

#include "types.h"
#include "pso/ui/frontend/TAdSelectTxtGC.h"
#include "pso/ui/frontend/TAdBackTxtGC.h"
#include "pso/ui/frontend/TAdBackGC.h"
#include "pso/ui/frontend/TAdMultiChgGameModeGC.h"
#include "pso/ui/frontend/TAdSelectGameModeGC.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/ui/frontend/TAdMultiPlyChrSelectGC.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/system/task/TObject.h"
#include "pso/system/ControllerInput.h"
#include "pso/map/FloorMapSelection.h"
#include "pso/system/TextGroup.h"
#include "pso/system/ControllerInputState.h"

__declspec(section ".rodata") extern const char TAdStorySelectGC_class_name_string[] = "TAdStorySelectGC";
const char *TAdStorySelectGC::class_name = TAdStorySelectGC_class_name_string;

s32 story_select_cursor;

TAdStorySelectGC::TAdStorySelectGC(TObject *parent) : TObject(parent) {
    m_name = TAdStorySelectGC::class_name;
    story_select_cursor = EPISODE_1;
    cursor = 0;
    guide = 0;
    if (TAdSinglePlyChrSelectGC::get_data() == 0) {
        TAdMultiChgGameModeGC::open_lic_agreement_scene();
        queue_destruction();
        return;
    }
    if (TAdSelectGameModeGC::get_mode_data() == 1) {
        select_episode(EPISODE_1);
        queue_destruction();
        if (is_multi_chr_select_slot_chosen()) {
            TAdMultiChgGameModeGC::open_multi_ply_chr_select_scene();
        } else {
            TAdMultiChgGameModeGC::open_level_select_scene();
        }
        return;
    }
    new TAdBackGC(this);
    new TAdBackTxtGC(this);
    new TAdRayGC(this);
    new TAdTitleGC(this, 1);
    new TAdTitleTexGC(this);
    {
        TAdSelectTxtLayout c[2] = { { -1, 208.0f, 197.0f }, { -1, 178.0f, 249.0f } };
        new TAdSelectTxtGC(this, &c[0], 4);
        new TAdSelectTxtGC(this, &c[1], 5);
        {
            NJS_POINT2 a = { 302.0f, 28.0f };
            NJS_POINT2 b[2] = { { 185.0f, 198.0f }, { 155.0f, 250.0f } };
            cursor = new TAdSelectCurGC(this, b, &a);
            cursor->append_entry(&b[0]);
            cursor->append_entry(&b[1]);
        }
    }
    guide = new TAdGuideTxtGC(this);
    guide->set_line(
        0, reinterpret_cast<const char *>(get_localized_text_entry(TEXT_GROUP_STORY_SELECT, TEXT_STORY_SELECT_TITLE)));
    guide->set_line(1, reinterpret_cast<const char *>(
                           get_localized_text_entry(TEXT_GROUP_STORY_SELECT, TEXT_STORY_SELECT_FIRST_GUIDE)));
    create_draw_line_ctrl(this, 10, 0.0f);
}

TAdStorySelectGC::~TAdStorySelectGC() {}

void TAdStorySelectGC::run_task() {
    TAdMultiChgGameModeGC::set_default_camera();
    if (story_select_cursor != cursor->selection_index()) {
        guide->set_line(1, reinterpret_cast<const char *>(get_localized_text_entry(
                               TEXT_GROUP_STORY_SELECT, cursor->selection_index() + TEXT_STORY_SELECT_FIRST_GUIDE)));
    }
    story_select_cursor = cursor->selection_index();
    switch (cursor->confirmation_result()) {
    case 1:
        switch (TAdStorySelectGC::get_story_select()) {
        case EPISODE_1:
            select_episode(EPISODE_1);
            break;
        case EPISODE_2:
            select_episode(EPISODE_2);
            break;
        }
        queue_destruction();
        TAdMultiChgGameModeGC::open_level_select_scene();
        break;
    case 0:
    default:
        if (test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_B) ||
            test_controller_flag_4c_color(&controller_input_state.keyboard, BUTTON_B)) {
            play_sound_effect(0x52F16, 0, 0, 0);
            TAdMultiChgGameModeGC::open_single_ply_chr_select_scene();
        }
        break;
    }
}

void TAdStorySelectGC::render() {}
