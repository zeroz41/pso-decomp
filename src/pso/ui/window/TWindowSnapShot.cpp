#include "pso/system/TGStream.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/system/TRelChunk.h"
#include "pso/system/ControllerInputState.h"
#include "types.h"
#include "pso/system/GameUtil.h"
#include "pso/player/TPlyMotionCtrl.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowSnapShot.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/window/WindowTextDraw.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/WindowDrawContext.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowDuelResult.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/ui/window/TWindowItemString.h"
#include "pso/system/ControllerInput.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/system/SoundEffect.h"
#include "pso/system/AramPool.h"
#include <dolphin/ar.h>
#include "pso/system/TextGroup.h"

const char *TWindowSnapShot::class_name = "TWindowSnapShot";

SnapShotWindowLayout window_snapshot_layout_entries = {
    2,
    1,
    { LAYOUT_RECORD_SPRITE_PART,
      { 372.0f, 240.0f },
      { 18.0f, 18.0f },
      178.0f,
      203.0f,
      0.5f,
      0xFFFFFFFF,
      &hud_texlist,
      0,
      4 },
    { LAYOUT_RECORD_TEXT, { 399.0f, 240.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
};

WindowDescriptor window_snapshot_layout = {
    { 512.0f, 280.0f },
    50100.0f,
    &window_snapshot_layout_entries,
    3,
};

TWindowSnapShot::TWindowSnapShot(const NJS_POINT2 *position) : TWindowBase(&window_snapshot_layout, 4, position) {
    TWindowItemString *entry_1;
    m_name = class_name;
    this->result_flags = 0;
    if (!ScreenSnapshotCard::verify_snapshot_checksum()) {
        this->result_flags |= 2;
    }
    entry_1 = static_cast<TWindowItemString *>(this->get_array_entry(1));
    TWindowDuelResult::set_default_status(entry_1, get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_CANCEL));
}

TWindowSnapShot::~TWindowSnapShot() {}

void TWindowSnapShot::run_task() {
    if (!(this->window_flags & 2)) {
        this->open_tick = 0x01000000;
    }
    if (test_pressed_buttons_with_cstick(&controller_input_state.controllers[0], BUTTON_B) ||
        test_pressed_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_B)) {
        play_open_sound();
    }
    update_window();
    this->update_fade();
    this->update_window_entry_list(&this->entry_list);
}

void TWindowSnapShot::render() {
    NJS_POINT2 position;
    WindowDrawContext *context = draw_default_entry();
    draw_window_frame(context);
    draw_visible_window_entries(this, &this->entry_list, context);
    if (!(result_flags & 2)) {
        if (context->open_tick > 0) {
            position.x = 18.0f + context->inner_position.x;
            position.y = context->inner_position.y;
            draw_screen_snapshot(&position);
        }
    } else {
        draw_window_text(&context->inner_position.x,
                         get_localized_text_entry(TEXT_GROUP_SNAPSHOT, TEXT_SNAPSHOT_SNAPSHOT_FILE_CORRUPT), -1, 0,
                         1000000.0f);
    }
}

void TWindowSnapShot::play_open_sound() {
    play_sound_effect(0x52F16, 0, 0, 0);
    this->result_flags |= 1;
}
