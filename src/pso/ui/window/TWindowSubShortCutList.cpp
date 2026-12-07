#include "pso/system/NinjaTypes.h"
#include "types.h"
#include "pso/system/TextGroup.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/PageIndicator.h"
#include "pso/ui/window/TWindowMenuIconLine.h"
#include "pso/ui/window/TWindowSubShortCutList.h"
#include "pso/ui/chat/TWindowChat.h"
#include "pso/ui/chat/SymbolChatPreset.h"
#include "pso/ui/window/TWindowShortListCtrl.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/city/TShopArmorListWindow.h"
#include "pso/system/task/TObject.h"
#include "pso/network/client_id.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/ui/chat/ChatShortcut.h"
#include "pso/ui/chat/ChatShortcuts.h"
#include "pso/ui/window/HeadingEntry.h"
#include "pso/ui/window/ItemListRow.h"

const char *TWindowSubShortCutList::class_name = "TWindowSubShortCutList";
// Size argument of the shortcut list window.
static const NJS_POINT2 short_cut_list_icon_line_size = { 405.0f, 188.0f };

// index: the shortcut slot; its page (index / 4) picks the list page, its column the cursor.
TWindowSubShortCutList::TWindowSubShortCutList(u8 *parent, s32 index)
    : TWindowMenuIconLine(parent, 4, local_client_id) {
    s32 row;
    s32 col;
    m_name = TWindowSubShortCutList::class_name;
    row = index / 4;
    col = index % 4;
    ensure_status_display(TWindowSubStatusDisp::get_message_10(TEXT_MENU_LIST_TITLE));
    storage = new PageIndicator((s8)row, 5, local_client_id);
    set_flag70_bit10();
    refresh_entries();
    set_cursor_index(col);
}

TWindowSubShortCutList::~TWindowSubShortCutList() {
    delete_if_allocated(storage, 1);
}

void TWindowSubShortCutList::run_task() {
    TWindowMenuIconLine::run_task();
    if (!is_decided() && (this->storage->handle_flip_input() != 0)) {
        refresh_entries();
    }
}

void TWindowSubShortCutList::render() {
    WindowDrawContext *context = get_draw_context();
    draw_window_frame(context);
    draw_visible_window_entries(this, &entry_list, context);
    draw_selected_list_entry(context);
    if (status_display != NULL) {
        status_display->render(context);
    }
    if (storage != NULL) {
        storage->draw(context);
    }
}

TWindowSubShortCutList *TWindowSubShortCutList::create(const NJS_POINT2 *position, s32 index) {
    set_menu_icon_line_params(&short_cut_list_icon_line_size, 4);
    return new TWindowSubShortCutList(reinterpret_cast<u8 *>(const_cast<NJS_POINT2 *>(position)), index);
}

void TWindowSubShortCutList::refresh_entries() {
    s32 *chat_shortcut;
    const char *text;
    s32 i;
    s32 index;
    save_cursor_selection();
    reset_list();
    index = storage->get_type();
    i = 0;
    index *= 4;
    do {
        chat_shortcut = (s32 *)get_chat_shortcut(index);
        switch (*chat_shortcut) {
        case CHAT_SHORTCUT_KIND_NONE:
            draw_entry(index, ITEM_LIST_ICON_NONE, 0, index);
            break;
        case CHAT_SHORTCUT_KIND_TEXT:
            text = get_chat_shortcut_text(chat_shortcut + 1);
            draw_entry(index, 18, text, index);
            break;
        case CHAT_SHORTCUT_KIND_WORD_SELECT:
            TWindowDD::format_message(reinterpret_cast<WordSelectMessage *>(chat_shortcut + 1),
                                      reinterpret_cast<char *>(get_shared_text_buffer()), (u16)local_client_id);
            draw_entry(index, 16, get_shared_text_buffer(), index);
            break;
        case CHAT_SHORTCUT_KIND_SYMBOL_CHAT: {
            SymbolChatPreset *preset = TWindowChat::open_symbol_chat(chat_shortcut + 1);
            const char *d = (const char *)preset->get_symbol_chat_data();
            draw_entry(index, 17, d, index);
            break;
        }
        }
        i += 1;
        index += 1;
    } while (i < 4);
    clamp_selection_to_valid_entry();
}
