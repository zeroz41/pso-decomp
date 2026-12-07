#include "types.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/camera/CameraViewParams.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowDD.h"
struct TCameraCtrl;

#include "pso/ui/window/TWindowUserSort.h"

#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/WindowLayoutRecord.h"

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
    draw_visible_window_entries(this, reinterpret_cast<const WindowLayoutEntries *>(&entry_list), context);
}
