#include "types.h"
#include "pso/system/TextGroup.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/ui/window/TWindowItemString.h"
#include "fused.h"
#include "pso/ui/window/TWindowArea.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/ui/window/TextBuilder.h"
#include "pso/ui/window/TObjBagWarnWin.h"
#include "pso/ui/window/TWindowAddition.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/font/MenuFontGlyphs.h"
#include "pso/ui/window/TObjResultWin.h"
#include "pso/ui/window/TWindowRoom.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/system/vector.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/ui/window/TWindowItemString.h"
#include "pso/system/scene/TScene.h"

s32 TWindowArea::count_ratio_value;
const char *TWindowArea::class_name = "TWindowArea";

TWindowArea::TWindowArea() : TWindowRoom(NULL) {
    this->m_name = class_name;
    const NJS_POINT2 *position = get_window_layout_position(37);
    copy_vec2(frame_position, const_cast<NJS_POINT2 *>(position));
    this->tabParameter = 0.0f;
}

TWindowArea::~TWindowArea() {}

void TWindowArea::run_task() {
    update_window();
    this->update_window_entry_list(&entry_list);
}

TWindowArea *create_window_area() {
    TWindowArea *object = new TWindowArea();
    TWindowItemString *title_entry;
    object->hide_window();
    object->update_area_count_text();
    title_entry = static_cast<TWindowItemString *>(object->get_title_entry());
    title_entry->x = __fnmsubs(0.5f, (f32)calc_text_width(title_entry->get_text()), 80.0f);
    return object;
}

#pragma push
#pragma fp_contract on

TWindowArea *create_area_window(const char *text) {
    TWindowArea *object = new TWindowArea();
    TWindowItemString *title_entry;
    object->set_entry_display_value(text);
    object->hide_window();
    title_entry = static_cast<TWindowItemString *>(object->get_title_entry());
    title_entry->x = FUSED_SUB_MUL(80.0f, 0.5f, (f32)calc_text_width(text));
    return object;
}

#pragma pop

void TWindowArea::update_area_count_text() {
    s32 count = get_current_lobby_id();
    s32 total = get_area_total();
    set_count_ratio_text(count, total);
}

void TWindowArea::set_count_ratio_text(s32 count, s32 total) {
    text_builder_reset();
    text_builder_append(get_message_text(TEXT_GAME_MESSAGES_AREA));
    append_text_space();
    append_padded_number(count, 2U);
    text_builder_append("/");
    append_padded_number(total, 2U);
    this->set_entry_display_value(get_shared_text_buffer());
    count_ratio_value = count;
}

TWindowAddition::TWindowAddition(WindowDescriptor *descriptor, s16 client, const NJS_POINT2 *position)
    : TWindowBase(descriptor, client, position) {
    init_addition(descriptor);
}

TWindowAddition::~TWindowAddition() {}
