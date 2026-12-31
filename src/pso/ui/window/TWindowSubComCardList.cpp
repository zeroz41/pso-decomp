#include "pso/player/GuildCardEntry.h"
#include <ginja/FloatRound.h>
#include "types.h"
#include "pso/system/TextGroup.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/ui/window/TWindowItemCursor.h"
#include "pso/ui/window/TWindowMainMenu.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowHelpItem.h"
#include "pso/ui/window/PageIndicator.h"
#include "pso/ui/window/TWindowSubComCard_CardSlots.h"
#include "pso/ui/window/TextBuilder.h"
#include "pso/ui/chat/SymbolChatCommand.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/window/TWindowSubComCardList.h"
#include "pso/ui/window/TWindowSubCustomEquip.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowOptionCtrl.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowSubCustomSelect.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/object/warp/TObjCityMainWarp.h"
#include "pso/ui/Language.h"
#include "pso/system/task/TObject.h"
#include "pso/network/client_id.h"
#include "pso/ui/chat/ShortMail.h"
#include "pso/player/LocalClientId.h"
#include "pso/ui/window/TWindowShortListCtrl.h"
#include "pso/ui/window/HeadingEntry.h"

const char *TWindowSubComCardList::class_name = "TWindowSubComCardList";

TWindowSubComCardList::TWindowSubComCardList(const NJS_POINT2 *position, GuildCardEntry *cards, s32 card_count,
                                             s32 empty_message)
    : TWindowMenu(7, 4, position) {
    s32 n;
    m_name = class_name;
    n = round_away_from_zero((f32)TWindowSubComCard::count_leading_active(cards, card_count) / 7.0f);
    if (n <= 0) {
        n = 1;
    }
    storage = new PageIndicator(0, (s8)n, local_client_id);
    this->cards = cards;
    card_slots = NULL;
    this->card_count = card_count;
    this->empty_message = empty_message;
    set_reveal_all_entries();
    set_selected_index(0);
    refresh_page();
    set_cursor_ignores_main_stick();
    set_scroll_target(223.0f, 184.0f);
}

TWindowSubComCardList::TWindowSubComCardList(const NJS_POINT2 *position) : TWindowMenu(7, 4, position) {
    s32 n;
    m_name = class_name;
    n = round_away_from_zero((f32)TWindowSubComCard::count_active_cards() / 7.0f);
    if (n <= 0) {
        n = 1;
    }
    storage = new PageIndicator(0, (s8)n, local_client_id);
    cards = NULL;
    card_slots = TWindowSubComCard::get_card_entry(0);
    card_count = GUILD_CARD_SLOT_COUNT;
    empty_message = 0;
    set_reveal_all_entries();
    set_selected_index(0);
    refresh_page();
    set_cursor_ignores_main_stick();
    set_scroll_target(223.0f, 184.0f);
}

TWindowSubComCardList::~TWindowSubComCardList() {
    delete_if_allocated(storage, 1);
}

void TWindowSubComCardList::run_task() {
    TWindowMenu::run_task();
    if (!is_decided() && (this->storage->handle_flip_input() != 0)) {
        set_selected_index(0);
        refresh_page();
    }
}

void TWindowSubComCardList::render() {
    WindowDrawContext *ctx;

    ctx = this->get_draw_context();
    draw_window_frame(ctx);
    draw_visible_window_entries(this, &this->entry_list, ctx);
    this->render_selected_entry(ctx);
    this->draw_card_list_selection(ctx);
    if (this->heading != 0) {
        this->heading->render(ctx);
    }
    if (this->storage != 0) {
        this->storage->draw(ctx);
    }
}

TWindowSubComCardList *TWindowSubComCard::create_all_cards_list(const NJS_POINT2 *position) {
    set_window_menu_rows(7);
    return new TWindowSubComCardList(position);
}

TWindowSubComCardList *TWindowSubComCard::create_card_list(const NJS_POINT2 *position, GuildCardEntry *cards, s32 count,
                                                           s32 empty_message) {
    set_window_menu_rows(7);
    return new TWindowSubComCardList(position, cards, count, empty_message);
}

void TWindowSubComCardList::refresh_page() {
    GuildCardEntry *card;
    s32 n;
    s32 index;
    const char *msg;

    this->reset_entries();
    index = storage->get_type();
    index *= 7;
    for (n = 0; n < 7; n++, index++) {
        if (index >= (s32)this->card_count) {
            break;
        }
        if (this->cards != NULL) {
            card = &this->cards[index];
        } else if (this->card_slots != NULL) {
            card = &this->card_slots[index];
        } else {
            return;
        }
        if (!card->is_active()) {
            break;
        }
        this->add_text_entry(card->get_name(), 7, index);
    }
    if (this->get_entry_count() <= 0) {
        switch ((s8)this->empty_message) {
        case 0:
            msg = TWindowSubStatusDisp::get_message_10(TEXT_MENU_NO_CARD);
            break;
        case 1:
            msg = TWindowSubStatusDisp::get_message_10(TEXT_MENU_NO_PLAYER);
            break;
        }
        add_gray_text_entry(msg, 4, -1);
    }
}

void TWindowSubComCardList::draw_card_list_selection(WindowDrawContext *window_key_board_soft) {
    s16 page_row;
    TWindowItemCursor *entry;
    if (!(actor_frame_tick & 0x10)) {
        page_row = (this->get_selected_index()) - (storage->get_type() * 7);
        if ((page_row >= 0) && (page_row < 7)) {
            entry = static_cast<TWindowItemCursor *>(this->get_array_entry((s32)page_row));
            if (entry->flags & 1) {
                draw_selection_bar(window_key_board_soft, entry, 1);
            }
        }
    }
}
