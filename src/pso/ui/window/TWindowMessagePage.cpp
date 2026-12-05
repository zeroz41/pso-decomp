#include "pso/ui/window/MessageWindowSettingsAbi.h"
#include "types.h"
#include "pso/system/ControllerInputState.h"
#include "pso/ui/window/TWindowMessagePage.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/TextBuilder.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/system/ControllerInput.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/network/client_id.h"

const char *TWindowMessagePage::class_name = "TWindowMessagePage";

TWindowMessagePage::TWindowMessagePage(const NJS_POINT2 *position, s32 rows, s32 client)
    : TWindowMessage(position, rows, client) {
    this->m_name = TWindowMessagePage::class_name;
    this->line_mode = 0;
    this->client_index = (s16)client;
    this->page_text = NULL;
}

TWindowMessagePage::~TWindowMessagePage() {}

void TWindowMessagePage::run_task() {
    TWindowMessage::run_task();
    if (test_pressed_buttons_packed(&controller_input_state.controllers[is_player_input_active((this->client_index))],
                                    BUTTON_A) ||
        test_controller_flag_4c_color(&controller_input_state.keyboard, BUTTON_A)) {
        if (this->is_message_window_ready()) {
            update_message();
            return;
        }
        this->complete_reveal();
    }
}

void TWindowMessagePage::render() {
    {
        (void)(this->TWindowMessage::render());
        return;
    }
}

u8 *TWindowMessagePage::set_text(const NJS_POINT2 *position, const NJS_POINT2 *extent, s32 rows) {
    return TWindowMessagePage::create(position, extent, rows, local_client_id);
}

u8 *TWindowMessagePage::create(const NJS_POINT2 *position, const NJS_POINT2 *extent, s32 rows, s32 client) {
    set_message_window_size(extent, (u32)rows);
    return (u8 *)new TWindowMessagePage(position, rows, client);
}

void TWindowMessagePage::set_message(const char *msg, s32 flags) {
    while (page_text != NULL) {
        update_message();
    }
    line_mode = flags | 2;
    page_text = (const s8 *)msg;
    update_message();
}

void TWindowMessagePage::update_message() {
    if (this->page_text != NULL) {
        text_builder_reset();
        this->page_text = copy_message_page_text(this->page_text);
        append_line(get_shared_text_buffer(), this->line_mode);
    }
}

s32 TWindowMessagePage::is_ready() {
    if (this->page_text != NULL) {
        return 0;
    }
    return is_message_window_ready() ? 1 : 0;
}
