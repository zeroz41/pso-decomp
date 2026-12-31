#include "types.h"
#include "pso/ui/window/TWindowItemIconLine.h"
#include "pso/ui/window/TWindowMenuIconLine.h"
#include "pso/ui/window/WindowScrollBar.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/window/TWindowAddition.h"
#include "pso/ui/window/TWindowShop.h"
#include "pso/network/TLobby.h"
#include "pso/ui/city/TShopJudgmentItemWindow.h"
#include "pso/network/client_id.h"
#include "pso/system/NinjaTypes.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/ui/window/HeadingEntry.h"

const char *TWindowShop::class_name = "TWindowShop";

// Item list window position per split-screen view count (1, 2, 3-4).
static const NJS_POINT2 shop_judgment_item_list_rect_table[3] = { { 385.0f, 184.0f },
                                                                  { 385.0f, 104.0f },
                                                                  { 300.0f, 104.0f } };

TWindowShop::TWindowShop(const char *title, u32 count, s32 client)
    : TWindowMenuIconLine(get_window_layout_position(38), count, client) {
    init_list_window(title);
}

TWindowShop::TWindowShop(const NJS_POINT2 *position, const char *title, u32 count, WindowDescriptor *descriptor)
    : TWindowMenuIconLine(position, count, local_client_id, descriptor) {
    init_list_window(title);
}

TWindowShop::~TWindowShop() {}

void TWindowShop::run_task() {
    TWindowMenuIconLine::run_task();
}

void TWindowShop::render() {
    WindowDrawContext *context = get_draw_context();
    s32 n;
    draw_window_frame(context);
    draw_visible_window_entries(this, &entry_list, context);
    if (!(this->state_flags & 0x80)) {
        draw_selected_list_entry(context);
    }
    n = this->capacity;
    if (n > 0) {
        draw_item_list_capacity(context, this->entry_count, n);
    }
    if (status_display != NULL) {
        status_display->render(context);
    }
    if (scroll_bar != NULL) {
        draw_window_scrollbar(scroll_bar, context, scroll_offset);
    }
}

TWindowShop *open_default(const char *title) {
    return create_item_list_window(title, 64, local_client_id);
}

TWindowShop *create_item_list_window(const char *title, s32 count, s32 client) {
    s32 camera_view_count = TCameraCtrl::get_camera_view_count();
    switch (camera_view_count) {
    case 1:
        set_menu_icon_line_params(&shop_judgment_item_list_rect_table[0], count);
        break;
    case 2:
        set_menu_icon_line_params(&shop_judgment_item_list_rect_table[1], count);
        break;
    case 3:
    case 4:
        set_menu_icon_line_params(&shop_judgment_item_list_rect_table[2], count);
        break;
    }
    return new TWindowShop(title, count, client);
}

void TWindowShop::init_list_window(const char *title) {
    this->m_name = class_name;
    ensure_status_display(title);
    create_menu_scroll_bar();
    this->set_depth(39000.0f);
    if (TCameraCtrl::get_camera_view_count() > 2) {
        set_position_xy(0.75f, 0.75f);
    }
    this->capacity = 0;
}

void TWindowMenuIconLine::add_list_entry(u8 icon, const char *src, s32 item) {
    if (this->entry_count < this->entry_capacity) {
        static_cast<TWindowItemIconLine *>(get_array_entry(entry_count))->init_list_entry(icon, src, item);
        this->entry_count = (this->entry_count + 1);
    }
}

void TWindowShop::set_capacity(s32 capacity) {
    this->capacity = capacity;
}
