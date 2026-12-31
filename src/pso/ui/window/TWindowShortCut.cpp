#include <ginja/FloatRound.h>
#include "pso/system/TextGroup.h"
#include "pso/ui/chat/SymbolChatPreset.h"
#include "types.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowShortCut.h"
#include "pso/ui/chat/TWindowChatSymbol.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/ui/window/TWindowItemString.h"
#include "pso/ui/window/TWindowItemTexture.h"
#include "pso/ui/chat/TWindowChat.h"
#include "pso/ui/window/HeadingEntry.h"

#include "pso/ui/chat/TWindowSubSymbolChat.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/ui/chat/ChatShortcut.h"
#include "pso/ui/chat/ChatShortcuts.h"
#include "pso/ui/window/TWindowMenuIconLine.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/ui/window/TWindowMessageScroll.h"
#include "pso/ui/window/TWindowMessageQuest.h"
#include "pso/system/NinjaTypes.h"
#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/network/client_id.h"
#include "pso/ui/window/TWindowItemIconLine.h"
#include "pso/ui/window/TextBuilder.h"

const char *TWindowShortCut::class_name = "TWindowShortCut";

ShortCutWindowLayout window_short_cut_layout_entries = {
    11,
    1,
    { LAYOUT_RECORD_TEXT, { 0.0f, 0.0f }, 0.5f, 0xFFFFFFFF, 0x40, NULL },
    { LAYOUT_RECORD_TEXT, { 100.0f, 0.0f }, 0.5f, 0xFFFFFFFF, 0x40, ":" },
    { LAYOUT_RECORD_SPRITE_PART, { 112.0f, 0.0f }, { 18.0f, 18.0f }, 0.0f, 0.0f, 0.5f, 0xFFFFFFFF, &hud_texlist, 1, 4 },
    { LAYOUT_RECORD_SPRITE_PART, { 130.0f, 0.0f }, { 18.0f, 18.0f }, 0.0f, 0.0f, 0.5f, 0xFFFFFFFF, &hud_texlist, 1, 4 },
    { LAYOUT_RECORD_TEXT, { 0.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 0x40, NULL },
    { LAYOUT_RECORD_TEXT, { 100.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 0x40, ":" },
    { LAYOUT_RECORD_SPRITE_PART,
      { 112.0f, 20.0f },
      { 18.0f, 18.0f },
      0.0f,
      0.0f,
      0.5f,
      0xFFFFFFFF,
      &hud_texlist,
      1,
      4 },
    { LAYOUT_RECORD_TEXT, { 130.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 0x40, NULL },
    { LAYOUT_RECORD_TEXT, { 0.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 0x40, NULL },
    { LAYOUT_RECORD_TEXT, { 100.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 0x40, ":" },
    { LAYOUT_RECORD_TEXT, { 112.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 0x40, NULL },
};
WindowDescriptor window_short_cut_layout = {
    { 405.0f, 188.0f },
    50100.0f,
    &window_short_cut_layout_entries,
    0x63,
};

// Icon sprite of each shortcut kind, indexed by kind - 1: text, word select, symbol chat.
static const u8 shortcut_kind_sprites[] = { 0x12, 0x10, 0x11 };

TWindowShortCut::TWindowShortCut(const NJS_POINT2 *position, s32 index, ChatShortcut *chat_shortcut)
    : TWindowBase(&window_short_cut_layout, 4, position) {
    WindowHeading *heading;
    m_name = class_name;
    heading = new WindowHeading(TWindowSubStatusDisp::get_message_10(TEXT_MENU_CONTENTS_TITLE), this->client_index);
    this->heading = heading;
    this->preview_window = NULL;
    this->symbol_preview = NULL;
    this->shortcut_index = index;
    this->shortcut = chat_shortcut;
    this->show_shortcut(index, chat_shortcut);
}

TWindowShortCut::~TWindowShortCut() {
    if (this->symbol_preview != NULL) {
        this->symbol_preview->close();
        this->symbol_preview = NULL;
    }
    if (this->preview_window != NULL) {
        this->preview_window->close();
        this->preview_window = NULL;
    }
    delete this->heading;
}

void TWindowShortCut::run_task() {
    this->heading->update();
    update_window();
    update_fade();
    update_window_entry_list(&entry_list);
}

void TWindowShortCut::render() {
    WindowDrawContext *ctx = draw_default_entry();
    draw_window_frame(ctx);
    draw_visible_window_entries(this, &this->entry_list, ctx);
    this->heading->render(ctx);
}

void TWindowShortCut::show_shortcut(s32 index, ChatShortcut *shortcut) {
    u8 icon;
    u8 icon_detail;
    NJS_POINT2 position;
    s32 kind;
    NJS_POINT2 size;

    TWindowItemString *shortcut_label = static_cast<TWindowItemString *>(get_array_entry(0));
    TWindowItemTexture *shortcut_icon = static_cast<TWindowItemTexture *>(get_array_entry(2));
    TWindowItemTexture *detail_icon = static_cast<TWindowItemTexture *>(get_array_entry(3));
    TWindowItemString *kind_label = static_cast<TWindowItemString *>(get_array_entry(4));
    TWindowItemTexture *kind_icon = static_cast<TWindowItemTexture *>(get_array_entry(6));
    TWindowItemString *kind_name = static_cast<TWindowItemString *>(get_array_entry(7));
    TWindowItemString *preview_label = static_cast<TWindowItemString *>(get_array_entry(8));
    TWindowItemString *preview = static_cast<TWindowItemString *>(get_array_entry(10));

    kind = shortcut->value;
    shortcut_label->set_text_entry_string(TWindowSubStatusDisp::get_message_10(TEXT_MENU_KEY), 0);
    get_shortcut_entry_codes(index, &icon, &icon_detail, client_index);
    if (icon != ITEM_LIST_ICON_NONE) {
        const NJS_POINT2 *origin = get_entry_ptr(icon);
        shortcut_icon->flags &= ~2;
        shortcut_icon->set_sprite_uv_from_pixels(origin->x, origin->y);
    } else {
        shortcut_icon->flags |= 2;
    }

    const NJS_POINT2 *detail_origin = get_entry_ptr(icon_detail);
    detail_icon->set_sprite_uv_from_pixels(detail_origin->x, detail_origin->y);
    kind_label->set_text_entry_string(TWindowSubStatusDisp::get_message_10(TEXT_MENU_CATEGORY), 0);
    kind_name->set_text_entry_string(
        TWindowSubStatusDisp::get_message_10((TEXT_MENU_SHORTCUT_KIND_KEYBOARD - 1) + kind), 0);
    u8 kind_sprite = shortcut_kind_sprites[kind - 1];
    const NJS_POINT2 *kind_origin = get_entry_ptr(kind_sprite);
    kind_icon->set_sprite_uv_from_pixels(kind_origin->x, kind_origin->y);

    position.x = 211.0f;
    position.y = 380.0f;
    preview_label->set_text_entry_string(TWindowSubStatusDisp::get_message_10(TEXT_MENU_CONTENTS_TITLE), 0);

    switch (kind) {
    case CHAT_SHORTCUT_KIND_NONE:
        break;
    case CHAT_SHORTCUT_KIND_TEXT: {
        char *text = get_chat_shortcut_text(&shortcut->body);
        preview->set_text_entry_string(text, 0);
        preview->measure_text(200.0f);
        preview->flags |= 2;
        size.x = 0.1f + (8.0f + preview->width);
        size.y = 3.0f + (20.0f + preview->height);
        position.x = round_away_from_zero(__fnmsubs(0.5f, size.x, position.x));
        position.y = round_away_from_zero(__fnmsubs(0.5f, size.y, position.y));
        preview_window = create_quest_message_window_at(&position, &size);
        preview_window->dispatch_message_window_text(text, 0x402);
        preview_window->set_depth(50060.0f);
        break;
    }
    case CHAT_SHORTCUT_KIND_WORD_SELECT: {
        char *buffer = get_shared_text_buffer();
        TWindowDD::format_message(&shortcut->body.message, buffer, (u16)local_client_id);
        preview->set_text_entry_string(get_shared_text_buffer(), 0);
        measure_message_text_width_default(preview);
        preview->flags |= 2;
        size.x = 0.1f + (8.0f + preview->width);
        size.y = 3.0f + (20.0f + preview->height);
        position.x = round_away_from_zero(__fnmsubs(0.5f, size.x, position.x));
        position.y = round_away_from_zero(__fnmsubs(0.5f, size.y, position.y));
        preview_window = create_quest_message_window_at(&position, &size);
        preview_window->dispatch_message_window_text(get_shared_text_buffer(), 2);
        preview_window->set_depth(50060.0f);
        break;
    }
    case CHAT_SHORTCUT_KIND_SYMBOL_CHAT: {
        SymbolChatPreset *preset = TWindowChat::open_symbol_chat(&shortcut->body.symbol_chat_preset);
        preview->set_text_entry_string(preset->get_symbol_chat_data(), 0);
        f32 width = 203.0f;
        f32 height = 78.0f;
        size.x = width;
        size.y = height;
        position.x = __fnmsubs(0.5f, width, position.x);
        position.y = __fnmsubs(0.5f, height, position.y);
        symbol_preview = new TWindowChatSymbol(&position, &size);
        symbol_preview->set_selection(preset);
        symbol_preview->set_depth(50060.0f);
        break;
    }
    }
}
