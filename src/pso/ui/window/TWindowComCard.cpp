#include "pso/system/TLanguage.h"
#include "pso/ui/Language.h"

#include "types.h"
#include "pso/ui/window/TWindowItemString.h"
#include "pso/ui/window/TWindowSubComCard_CardSlots.h"
#include "pso/ui/window/TWindowItemTexture.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/player/GuildCardEntry.h"
#include "pso/system/task/TObject.h"
#include "pso/math/Vec2Constants.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/TWindowTradeRequest.h"
#include "pso/system/NinjaTypes.h"
#include "pso/ui/window/TWindowComCard.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowCondition.h"
#include "pso/network/TLobby.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/ui/window/TWindowDuelResult.h"
#include "pso/ui/window/TextBuilder.h"
#include "pso/object/DisplayNames.h"
#include "pso/network/client_id.h"
#include "ArrayCount.h"
#include "pso/system/TextGroup.h"

ComCardLayout com_card_layout_entries = {
    6,
    1,
    {
        { LAYOUT_RECORD_TEXT, { 0.0f, 0.0f }, 0.5f, 0xFFFFFFFF, 0x40, NULL },
        { LAYOUT_RECORD_TEXT, { 198.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 0x40, NULL },
        { LAYOUT_RECORD_TEXT, { 0.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 0x40, NULL },
        { LAYOUT_RECORD_TEXT, { 0.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0x40, NULL },
        { LAYOUT_RECORD_TEXT, { 0.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 0x40, NULL },
        { LAYOUT_RECORD_TEXT, { 0.0f, 100.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    },
};

WindowDescriptor com_card_window_descriptor = {
    { 206.0f, 180.0f },
    50100.0f,
    &com_card_layout_entries,
    0x23,
};

const char *TWindowComCard::class_name = "TWindowComCard";
const char *com_card_status_text_table[LANGUAGE_COUNT + 1] = {
    "Jpn.", "Eng.", "Ger.", "Fr.", "Span.", "??????",
};
const ComCardHelpRect com_card_help_panel_rect_table[14] = {
    { 0.0f, 180.0f },  { 32.0f, 180.0f },  { 64.0f, 180.0f },  { 96.0f, 180.0f },  { 128.0f, 180.0f },
    { 0.0f, 208.0f },  { 32.0f, 208.0f },  { 64.0f, 208.0f },  { 96.0f, 208.0f },  { 128.0f, 208.0f },
    { 72.0f, 167.0f }, { 104.0f, 167.0f }, { 136.0f, 167.0f }, { 168.0f, 167.0f },
};

void update_com_card_display(WindowLayoutEntries *entries, GuildCardEntry *card);

s32 get_chain_help_mode(s32 chain_slot) {
    return chain_slot + STATUS_EFFECT_ICON_CHAIN_FIRST;
}

void TWindowItemTexture::set_help_mode(s32 help_mode) {
    const ComCardHelpRect *rect;

    if (help_mode == STATUS_EFFECT_ICON_NONE) {
        flags |= 2;
        return;
    }
    flags &= ~0x2;
    if (help_mode < STATUS_EFFECT_ICON_CHAIN_FIRST) {
        texture = 1;
    } else {
        texture = 2;
    }
    rect = &com_card_help_panel_rect_table[help_mode];
    this->set_sprite_uv_from_pixels(rect->x, rect->y);
}

const char *get_class_name_text(s32 class_index) {
    return text_language_group_table[TEXT_GROUP_CLASS_NAMES][class_index];
}

s8 GuildCardEntry::get_language() {
    return language;
}

s8 GuildCardEntry::get_section_id() {
    return section_id;
}

char *GuildCardEntry::get_text() {
    return text;
}

TWindowComCard::TWindowComCard(const NJS_POINT2 *position, GuildCardEntry *card)
    : TWindowBase(&com_card_window_descriptor, 4, position) {
    m_name = class_name;
    update_com_card_display(&entry_list, card);
}

TWindowComCard::~TWindowComCard() {}

void TWindowComCard::run_task() {
    update_window();
    update_fade();
    update_window_entry_list(&entry_list);
}

void TWindowComCard::render() {
    WindowDrawContext *context = draw_default_entry();
    draw_window_frame(context);
    draw_visible_window_entries(this, &entry_list, context);
}

TWindowComCard *TWindowSubComCard::create_com_card_window(const NJS_POINT2 *position) {
    GuildCardEntry *own_card = get_own_guild_card();
    if (own_card == NULL) {
        return 0;
    }
    if (is_guild_card_invalid(own_card)) {
        own_card->clear_and_fill_from_char(local_client_id);
    }
    return new TWindowComCard(position, own_card);
}

TWindowComCard *TWindowComCard::create(const NJS_POINT2 *position, s32 index) {
    GuildCardSlot *entry = TWindowSubComCard::get_card_entry(index);
    if (entry == NULL) {
        return NULL;
    }
    return new TWindowComCard(position, entry);
}

TWindowComCard *TWindowComCard::create_for_card(const NJS_POINT2 *position, s32 index, GuildCardEntry *cards) {
    if (index < 0) {
        return NULL;
    }
    GuildCardEntry *card = &cards[index];
    return new TWindowComCard(position, card);
}

void TWindowComCard::set_display_value(s32 card_index, GuildCardSlot *cards) {
    GuildCardSlot *card = &cards[card_index];
    if (card != NULL) {
        update_com_card_display(&entry_list, card);
    }
}

void TWindowComCard::set_display_entry(s32 card_index, GuildCardEntry *cards) {
    GuildCardEntry *card = &cards[card_index];
    if (card != NULL) {
        update_com_card_display(&entry_list, card);
    }
}

void update_com_card_display(WindowLayoutEntries *entries, GuildCardEntry *card) {
    TWindowItemString *t4;
    TWindowItemString *t14;
    TWindowItemString *t0;
    TWindowItemString *tC;
    TWindowItemString *t8;
    TWindowItemString *t10;
    TWindowItem **s = entries->items;
    s32 n;
    s32 id;
    t0 = static_cast<TWindowItemString *>(s[0]);
    tC = static_cast<TWindowItemString *>(s[3]);
    t8 = static_cast<TWindowItemString *>(s[2]);
    t10 = static_cast<TWindowItemString *>(s[4]);
    t4 = static_cast<TWindowItemString *>(s[1]);
    t14 = static_cast<TWindowItemString *>(s[5]);
    t0->set_text_entry_string(card->get_name(), 0x220);
    n = card->get_language();
    if (n > ARRAY_COUNT(com_card_status_text_table) - 1) {
        n = ARRAY_COUNT(com_card_status_text_table) - 1;
    }
    TWindowDuelResult::set_default_status(tC, com_card_status_text_table[n]);
    n = card->get_char_class();
    if (n > 12) {
        n = 12;
    }
    TWindowDuelResult::set_default_status(t8, get_class_name_text(n));
    n = card->get_section_id();
    if (n > 10) {
        n = 10;
    }
    TWindowDuelResult::set_default_status(t10, get_section_id_name(n));
    if (card->is_own_card()) {
        id = card->get_card_id();
        if (id == 0) {
            t4->flags |= 2;
        } else {
            text_builder_reset();
            text_builder_append_int(id);
            t4->set_text_entry_string(get_shared_text_buffer(), 0x20);
            measure_message_text_width_default(t4);
            t4->x = 198.0f - t4->width;
            t4->flags &= ~2;
        }
    } else {
        t4->flags |= 2;
    }
    t14->set_text_entry_string(card->get_text(), 0x220);
}
