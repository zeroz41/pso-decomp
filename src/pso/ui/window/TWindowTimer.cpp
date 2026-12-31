#include "pso/ui/window/HeadingEntry.h"
#include "pso/ui/window/WindowDrawContext.h"
#include "types.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/ui/window/TWindowBreakIn.h"
#include "pso/ui/window/TextBuilder.h"
#include "pso/ui/window/TWindowItemString.h"
#include "pso/object/lobby/LobbyGoGoBall.h"
#include "pso/math/Vec2Constants.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowTimer.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowHelpItem.h"
#include "pso/ui/chat/TWindowSubShortMail.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/ui/font/MenuFontGlyphs.h"
#include "pso/system/vector.h"
#include "pso/ui/window/WindowLayout.h"
#include "fused.h"

TimerWindowLayout window_timer_layout_entries = {
    1,
    1,
    { LAYOUT_RECORD_TEXT, { 0.0f, 4.0f }, 0.7f, 0xFFFFFFFF, 0x40, NULL },
};

WindowDescriptor window_timer_layout = {
    { 104.0f, 27.0f },
    50100.0f,
    &window_timer_layout_entries,
    0x828,
};

const char *TWindowTimer::class_name = "TWindowTimer";

TWindowTimer::TWindowTimer() : TWindowBase(&window_timer_layout, 4, get_zero_vec2()) {
    m_name = class_name;
    flags = 0;
    update_chat_parts();
    save_position();
}

TWindowTimer::~TWindowTimer() {}

void TWindowTimer::run_task() {
    if (flags & 1) {
        draw(get_gogo_ball_score(0), get_gogo_ball_score(1));
    }
    update_window();
    update_chat_parts();
    ease_window_timer_position();
    update_window_entry_list(&entry_list);
}

void TWindowTimer::render() {
    WindowDrawContext *context = draw_default_entry();
    draw_tab(context);
    draw_visible_window_entries(this, &entry_list, context);
}

TWindowTimer *TWindowTimer::create_alt() {
    TWindowTimer *window_timer = new TWindowTimer();
    window_timer->init_timer_window_layout_alt();
    return window_timer;
}

TWindowTimer *TWindowTimer::create() {
    TWindowTimer *window_timer = new TWindowTimer();
    window_timer->init_timer_window_layout();
    return window_timer;
}

void TWindowTimer::draw_tab(WindowDrawContext *context) {
    draw_window_tab(context, &context->inner_position.x, -64.0f, 3);
}

void TWindowTimer::set_time(u32 secs) {
    TWindowItemString *entry = static_cast<TWindowItemString *>(get_array_entry(0));
    u32 hours;
    u32 mins;
    text_builder_reset();
    hours = secs / 3600;
    secs %= 3600;
    if (hours > 9) {
        text_builder_append("9'59\"59");
    } else {
        append_padded_number(hours, 1);
        text_builder_append("'");
        mins = secs / 60;
        secs %= 60;
        append_padded_number(mins, 2);
        text_builder_append("\"");
        append_padded_number(secs, 2);
    }
    entry->set_text_entry_string(get_shared_text_buffer(), 0x20);
    entry->reveal_all();
}

void TWindowTimer::draw(s32 minutes, s32 seconds) {
    TWindowItemString *array_entry;

    array_entry = static_cast<TWindowItemString *>(get_array_entry(0));
    text_builder_reset();
    text_builder_append("\tC8");
    append_padded_number(minutes, 3);
    text_builder_append("\tC7:\tC3");
    append_padded_number(seconds, 3);
    array_entry->set_text_entry_string(get_shared_text_buffer(), 0x20);
    array_entry->reveal_all();
}

void TWindowTimer::update_chat_parts() {
    const NJS_POINT2 *window_layout_position;

    if (this->flags & 1) {
        window_layout_position = get_window_layout_position(169);
    } else if (TWindowSubShortMail::is_active() || is_com_card_active() || is_guild_card_receive_active()) {
        window_layout_position = get_window_layout_position(168);
    } else {
        window_layout_position = get_window_layout_position(34);
    }
    target_position = *window_layout_position;
}

#pragma push
#pragma fp_contract on

void TWindowTimer::ease_window_timer_position() {
    FUSED_ADD_TO(frame_position.x, 0.21f, target_position.x - frame_position.x);
    FUSED_ADD_TO(frame_position.y, 0.21f, target_position.y - frame_position.y);
}

#pragma pop

void TWindowTimer::init_timer_window_layout_alt() {
    f32 width;
    TWindowItemString *entry;
    this->flags &= ~1;
    width = (f32)calc_text_width("0'00\"00");
    entry = static_cast<TWindowItemString *>(this->get_array_entry(0));
    entry->x = __fnmsubs(0.5f, width, 48.0f);
}

#pragma push
#pragma fp_contract on

void TWindowTimer::init_timer_window_layout() {
    f32 width;
    TWindowItemString *entry;
    this->flags |= 1;
    width = (f32)calc_text_width("000:000");
    entry = static_cast<TWindowItemString *>(this->get_array_entry(0));
    entry->x = FUSED_SUB_MUL(48.0f, 0.5f, width);
}

#pragma pop
