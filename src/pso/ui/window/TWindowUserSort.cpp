#include "types.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/camera/CameraViewParams.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowDD.h"
struct TCameraCtrl;

#include "pso/ui/window/TWindowUserSort.h"

#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/system/TextGroup.h"
#include "pso/network/GuildCardRecord.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/ui/window/TextBuilder.h"
#include "pso/ui/window/TWindowItemString.h"
#include <string.h>

const char *TWindowUserSort::class_name = "TWindowUserSort";

UserSortWindowLayout window_user_sort_layout_entries = {
    9,
    1,
    {
        { LAYOUT_RECORD_TEXT, { 0.0f, 0.0f }, 0.5f, 0xFFFFFFFF, 0x40, "Name" },
        { LAYOUT_RECORD_TEXT, { 63.0f, 0.0f }, 0.5f, 0xFFFFFFFF, 0x40, NULL },
        { LAYOUT_RECORD_TEXT, { 0.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 0x40, "Ship" },
        { LAYOUT_RECORD_TEXT, { 63.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 0x40, NULL },
        { LAYOUT_RECORD_TEXT, { 0.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 0x40, "Block" },
        { LAYOUT_RECORD_TEXT, { 63.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 0x40, NULL },
        { LAYOUT_RECORD_TEXT, { 0.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0x40, "Team" },
        { LAYOUT_RECORD_TEXT, { 63.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0x40, NULL },
        { LAYOUT_RECORD_TEXT, { 0.0f, 100.0f }, 0.5f, 0xFFFFFFFF, 0x40, NULL },
    },
};

WindowDescriptor window_user_sort_settings = {
    { 243.0f, 184.0f },
    50100.0f,
    &window_user_sort_layout_entries,
    0x23,
};

TWindowUserSort::TWindowUserSort(const NJS_POINT2 *position, GuildCardRecord *record)
    : TWindowBase(&window_user_sort_settings, 4, position) {
    m_name = class_name;
    this->record = record;
    entry_list.fill_card_text_entries(record);
}

TWindowUserSort::~TWindowUserSort() {}

void TWindowUserSort::run_task() {
    update_window();
    update_fade();
    update_window_entry_list(&entry_list);
}

void TWindowUserSort::render() {
    WindowDrawContext *context;
    context = draw_default_entry();
    draw_window_frame(context);
    draw_visible_window_entries(this, &entry_list, context);
}

void WindowLayoutEntries::fill_card_text_entries(GuildCardRecord *record) {
    TWindowItem **parts = items;
    TWindowItemString *entry_1 = static_cast<TWindowItemString *>(parts[1]);
    TWindowItemString *entry_3 = static_cast<TWindowItemString *>(parts[3]);
    TWindowItemString *entry_5 = static_cast<TWindowItemString *>(parts[5]);
    TWindowItemString *entry_7 = static_cast<TWindowItemString *>(parts[7]);
    TWindowItem *entry_6 = parts[6];
    TWindowItemString *entry_8 = static_cast<TWindowItemString *>(parts[8]);
    text_builder_reset();
    text_builder_append(":");
    text_builder_append(record->get_sub_disp_ptr());
    entry_1->set_text_entry_string(get_shared_text_buffer(), 0x60);
    text_builder_reset();
    text_builder_append(":");
    text_builder_append(record->get_ship_name());
    entry_3->set_text_entry_string(get_shared_text_buffer(), 0x60);
    text_builder_reset();
    text_builder_append(":");
    text_builder_append(get_guild_card_block_name(record));
    entry_5->set_text_entry_string(get_shared_text_buffer(), 0x60);
    if (*record->get_team_name() != 0) {
        text_builder_reset();
        text_builder_append(":");
        text_builder_append(record->get_team_name());
        entry_7->set_text_entry_string(get_shared_text_buffer(), 0x60);
        entry_6->show();
        entry_7->show();
    } else {
        entry_6->hide();
        entry_7->hide();
    }
    if (strcmp(record->get_sub_obj(), record->get_sub_disp_ptr()) != 0) {
        text_builder_reset();
        text_builder_append(record->get_sub_obj());
        text_builder_append(TWindowSubStatusDisp::get_message_10(TEXT_MENU_PLAYER_CHANGED_NAME));
        entry_8->set_text_entry_string(get_shared_text_buffer(), 0x60);
        entry_8->show();
        return;
    }
    entry_8->hide();
}
