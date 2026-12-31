#include "pso/system/TextGroup.h"
#include "pso/ui/window/WindowDrawContext.h"
#include "types.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/ui/font/MenuFontGlyphs.h"
#include "pso/ui/window/TWindowItemString.h"
#include "pso/ui/window/HeadingEntry.h"
#include "pso/ui/window/TObjBagWarnWin.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/window/TWindowMainMenu.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowDeposit.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"

#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/ui/window/TWindowItemCursor.h"
#include "pso/ui/window/TWindowItemNumber.h"
#include "pso/ui/window/WindowLayout.h"

DepositWindowLayout window_deposit_layout_entries = {
    2,
    1,
    { LAYOUT_RECORD_TEXT, { 8.0f, 4.0f }, 0.7f, 0xFFFFFFFF, 0x40, NULL },
    { LAYOUT_RECORD_NUMBER, { 8.0f, 4.0f }, 0.7f, 0xFFFFFFFF, 0, 0 },
};

WindowDescriptor window_deposit_layout = {
    { 160.0f, 27.0f },
    50100.0f,
    &window_deposit_layout_entries,
    0x82B,
};

const char *TWindowDeposit::class_name = "TWindowDeposit";

TWindowDeposit::TWindowDeposit(s16 client)
    : TWindowBase(&window_deposit_layout, client, get_window_layout_position(41)) {
    TWindowItemString *label;
    TWindowItemCursor *amount;
    f32 text_width;
    const char *text;

    m_name = class_name;
    text = get_message_text(TEXT_GAME_MESSAGES_DEPOSIT);
    text_width = (f32)calc_text_width(text);
    width = calc_title_overflow_width(96.0f + (12.0f + text_width));
    label = static_cast<TWindowItemString *>(get_array_entry(0));
    amount = static_cast<TWindowItemCursor *>(get_array_entry(1));
    label->set_text_entry_string(text, 0);
    amount->x = 96.0f + (12.0f + (8.0f + text_width));
    target_size.x = get_base_y(width);
    save_position();
    if (TCameraCtrl::get_camera_view_count() > 2) {
        scale[0] = 0.75f;
        scale[1] = 0.75f;
    } else {
        scale[0] = 1.0f;
        scale[1] = 1.0f;
    }
}

TWindowDeposit::~TWindowDeposit() {}

void TWindowDeposit::run_task() {
    update_window();
    update_window_entry_list(&entry_list);
}

void TWindowDeposit::render() {
    WindowDrawContext *context = setup_window_draw_context(scale);
    render_status(context);
    draw_visible_window_entries(this, &entry_list, context);
}

void TWindowDeposit::render_status(WindowDrawContext *context) {
    draw_window_tab(context, &context->inner_position.x, this->width, 3);
}

void TWindowDeposit::set_meseta(s32 meseta) {
    static_cast<TWindowItemNumber *>(get_array_entry(1))->value = meseta;
}
