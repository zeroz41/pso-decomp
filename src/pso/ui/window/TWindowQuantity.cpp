#include "pso/system/TextGroup.h"
#include "pso/ui/window/WindowDrawContext.h"
#include "types.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/ui/window/WindowTextEntry.h"
#include "pso/ui/window/HeadingEntry.h"
#include "pso/ui/window/TObjBagWarnWin.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowQuantity.h"
#include "pso/item/TItem.h"
#include "pso/ui/window/TWindowLayoutNumber.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"

#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/ui/font/MenuFontGlyphs.h"

QuantityWindowLayout quantity_window_layout_entries = {
    2,
    1,
    { LAYOUT_RECORD_TEXT, { 8.0f, 4.0f }, 0.7f, 0xFFFFFFFF, 0x40, NULL },
    { LAYOUT_RECORD_NUMBER, { 8.0f, 4.0f }, 0.7f, 0xFFFFFFFF, 0, 0 },
};

WindowDescriptor quantity_window_layout = {
    { 160.0f, 27.0f },
    50100.0f,
    &quantity_window_layout_entries,
    0x82B,
};

const char *TWindowQuantity::class_name = "TWindowQuantity";

TWindowQuantity *create_window_quantity(s32 client) {
    return new TWindowQuantity(client);
}

TWindowQuantity::TWindowQuantity(s32 client)
    : TWindowBase((u8 *)&quantity_window_layout, (s16)client, (u8 *)(get_window_layout_position(42))) {
    TWindowLayoutRect *e1;
    WindowTextEntry *e0;
    const char *id;
    f32 n;
    m_name = TWindowQuantity::class_name;
    id = get_message_text(TEXT_GAME_MESSAGES_ITEM_QUANTITY);
    n = (f32)calc_text_width(id);
    width = calc_title_overflow_width(24.0f + (12.0f + n));
    e0 = (WindowTextEntry *)this->get_array_entry(0);
    e1 = (TWindowLayoutRect *)this->get_array_entry(1);
    set_text_entry_string(e0, id, 0);
    e1->x = 24.0f + (12.0f + (8.0f + n));
    target_size[0] = get_base_y(width);
    this->save_position();
    if (TCameraCtrl::get_camera_id() > 2) {
        scale[0] = 0.75f;
        scale[1] = 0.75f;
    } else {
        scale[0] = 1.0f;
        scale[1] = 1.0f;
    }
}

TWindowQuantity::~TWindowQuantity() {}

void TWindowQuantity::run_task() {
    update_window();
    update_window_entry_list(&entry_list);
}

void TWindowQuantity::render() {
    WindowDrawContext *context = setup_window_draw_context(scale);
    set_position(context);
    draw_visible_window_entries(this, &entry_list, context);
}

void TWindowQuantity::set_position(WindowDrawContext *context) {
    draw_window_tab(context, &context->inner_x, width, 3);
}

// Shows how many of the item the player carries (1 for an item that does not stack).
void TWindowQuantity::set_entry_count(TItem *item) {
    s32 amount;
    TWindowLayoutNumber *entry;

    entry = (TWindowLayoutNumber *)get_array_entry(1);
    if (item == NULL) {
        entry->value = 0;
        return;
    }
    amount = item->get_amount();
    if (amount <= 0) {
        entry->value = 1;
        return;
    }
    entry->value = amount;
}

void TWindowQuantity::set_quantity(s32 quantity) {
    ((TWindowLayoutNumber *)get_array_entry(1))->value = quantity;
}
