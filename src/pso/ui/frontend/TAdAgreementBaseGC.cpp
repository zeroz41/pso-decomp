#include "pso/ui/frontend/TAdSelectCurGC.h"
#include "types.h"
#include "pso/ui/window/TWindowCallBack.h"
#include "pso/ui/frontend/TAdBackTxtGC.h"
#include "pso/ui/frontend/TAdBackGC.h"
#include "pso/system/ControllerInputState.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/frontend/TAdAgreementBaseGC.h"
#include "pso/ui/font/MenuFontGlyphs.h"

#include "pso/ui/TLevelSelect.h"
#include "pso/network/TLobby.h"
#include "pso/ui/frontend/TAdEnterSerialAccessGC.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/ui/frontend/TAdSubPlyItemGC.h"
#include "pso/system/task/TObject.h"
#include "pso/system/NinjaTypes.h"
#include "pso/system/ControllerInput.h"
#include "pso/ui/MenuText.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "fused.h"
#include "pso/system/TextGroup.h"

static const NJS_POINT2 agreement_item_rect_table[2] = { { 89.0f, 394.0f }, { 89.0f, 414.0f } };
static const NJS_POINT2 agreement_cursor_size = { 462.0f, 18.0f };
const char *TAdAgreementBaseGC_class_name = "TAdAgreementBaseGC";
static const NJS_POINT2 agreement_text_window_pos = { 85.0f, 384.0f };
static const NJS_POINT2 agreement_text_window_size = { 470.0f, 60.0f };

void TAdSelectCurGC::set_wait_directions_released() {
    wait_directions_released = 1;
}

void TAdAgreementBaseGC::on_decline() {}

void TAdAgreementBaseGC::on_agree() {}

void TAdAgreementBaseGC::on_closing() {}

TAdAgreementBaseGC::TAdAgreementBaseGC(TObject *parent) : TObject(parent) {
    m_name = TAdAgreementBaseGC_class_name;
    frames = 0;
    state = AGREEMENT_STATE_OPEN;
    next_state = AGREEMENT_STATE_OPEN;
    m_34 = 0;
    callback_window = NULL;
    cursor = NULL;
    new TAdBackGC(this);
    new TAdBackTxtGC(this);
    cursor = new TAdSelectCurGC(tl_clipout, agreement_item_rect_table, &agreement_cursor_size);
    cursor->append_entry(&agreement_item_rect_table[0]);
    cursor->append_entry(&agreement_item_rect_table[1]);
    cursor->set_wait_directions_released();
    cursor->set_selection_index(1);
}

TAdAgreementBaseGC::~TAdAgreementBaseGC() {
    if (callback_window != NULL) {
        callback_window->queue_destruction();
        callback_window = NULL;
    }
    if (cursor != NULL) {
        cursor->queue_destruction();
        cursor = NULL;
    }
}

void TAdAgreementBaseGC::update_state() {
    s32 count;
    prev_state = state;
    switch (state) {
    case AGREEMENT_STATE_OPEN:
        callback_window = create_agreement_callback();
        state = AGREEMENT_STATE_SELECT;
        break;
    case AGREEMENT_STATE_SELECT:
        if (cursor->confirmation_result() == 1) {
            switch (cursor->selection_index()) {
            case 0:
                state = AGREEMENT_STATE_CLOSING;
                next_state = AGREEMENT_STATE_AGREE;
                break;
            case 1:
                state = AGREEMENT_STATE_CLOSING;
                next_state = AGREEMENT_STATE_DECLINE;
                break;
            }
        } else if (test_pressed_buttons_packed(&controller_physical_port_bank.controllers[0], BUTTON_B) ||
                   test_controller_flag_4c_color(&controller_input_state.keyboard, BUTTON_B)) {
            state = AGREEMENT_STATE_CLOSING;
            next_state = AGREEMENT_STATE_CANCEL;
        }
        break;
    case AGREEMENT_STATE_CLOSING:
        if (callback_window != NULL) {
            callback_window->close();
            callback_window = NULL;
        }
        on_closing();
        count = frames + 1;
        frames = count;
        if ((f32)count > 4.5f) {
            state = next_state;
        }
        break;
    case AGREEMENT_STATE_AGREE:
        on_agree();
        break;
    case AGREEMENT_STATE_DECLINE:
        on_decline();
        break;
    case AGREEMENT_STATE_CANCEL:
        on_cancel();
        break;
    }
    if (prev_state != state) {
        frames = 0;
    }
}

TWindowCallBack *TAdAgreementBaseGC::create_agreement_callback() {
    return TAdEnterSerialAccessGC::create_callback(&agreement_text_window_pos, &agreement_text_window_size,
                                                   TAdAgreementBaseGC::draw_agreement_text);
}

void TAdAgreementBaseGC::on_cancel() {
    state = AGREEMENT_STATE_DECLINE;
}

#pragma push
#pragma fp_contract on

void TAdAgreementBaseGC::draw_agreement_text(void *window, void *frame_context) {
    NJS_POINT2 pos[2];
    u32 i;
    ((TWindowBase *)window)->draw_window_frame((WindowDrawContext *)frame_context);
    for (i = 0; i < 2; i++) {
        pos[i].x = 320.0f - (f32)(calc_text_width((char *)(get_localized_text_entry(TEXT_GROUP_AGREEMENT, i))) >> 1);
        pos[i].y = FUSED_MUL_ADD(20.0f, (f32)i, 394.0f);
        draw_menu_text_scaled(pos[i].x, pos[i].y, 0.8f, get_localized_text_entry(TEXT_GROUP_AGREEMENT, i), -1);
    }
}

#pragma pop

void TAdAgreementBaseGC::check_main_task_state() {
    if (TMainTask::get_render_pass() == 1) {
        return;
    }
}
