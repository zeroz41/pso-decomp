#include "pso/player/GuildCardEntry.h"
#include "pso/player/GuildCardSaveData.h"
#include "pso/map/FloorResourceCallbacks.h"
#include "pso/network/TLobby.h"
#include "pso/network/TProtocol.h"

#include "types.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/ui/window/TWindowSubComCard_CardSlots.h"
#include "pso/network/protocol/packet_classes.h"
#include "pso/map/FloorWaveEvents.h"
#include "pso/ui/window/TWindowGetComCard.h"

void TWindowSubComCard::select_card_entry(GuildCardEntry *card) {
    GuildCardEntry *cards = get_card_slot(0);
    replace_matching_card(static_cast<GuildCardSlotBase *>(card), static_cast<GuildCardSlotBase *>(cards), 28);
}

void TWindowSubComCard::update_press(s32 index) {
    GuildCardEntry *card_entry = get_card_entry(index);
    if (scroll_list(card_entry) == 0) {
        select_card_entry(card_entry);
    }
}

void TWindowSubComCard::init_and_press_b(s32 client_id) {
    GuildCardEntry card;

    handle_press_b(&card, client_id);
}

void TWindowSubComCard::handle_press_b(GuildCardEntry *card, s32 client_id) {
    card->clear();
    if ((fill_guild_card_from_player(card, client_id) != 0) && (scroll_list(card) == 0)) {
        select_card_entry(card);
    }
}

void TWindowSubComCard::init_and_press_a(s32 id) {
    GuildCardEntry card;

    handle_press_a(&card, id);
}

void TWindowSubComCard::handle_press_a(GuildCardEntry *card, s32 id) {
    card->clear();
    if ((fill_guild_card_from_short_mail(card, id) != 0) && (scroll_list(card) == 0)) {
        select_card_entry(card);
    }
}

s32 TWindowSubComCard::scroll_list(GuildCardEntry *card) {
    GuildCardEntry *cards = get_card_slot(0);
    return update_matching_card_slot(static_cast<GuildCardSlotBase *>(card), static_cast<GuildCardSlotBase *>(cards),
                                     28);
}

void TWindowSubComCard::remove_entry(s32 index) {
    GuildCardEntry *cards = get_card_slot(0);
    remove_guild_card_entry(index, cards, 28);
}

s32 TWindowSubComCard::init_card() {
    return has_free_card_slot(get_card_slot(0), 28);
}

void TLobby::send_blocked_senders() {
    TBlockedSenders packet;

    packet.collect_active_card_ids();
    protocol_instance->send_c6_packet(&packet);
}

void TBlockedSenders::collect_active_card_ids() {
    GuildCardEntry *card = TWindowSubComCard::get_card_slot(0);
    u32 *p = blocked_senders;
    s32 i;
    s32 n = 0;
    i = 0;
    do {
        if (!card->is_active()) {
            break;
        }
        *p++ = card->get_card_id();
        i++;
        n++;
        card++;
    } while (i < 28);
    header.flags = n;
    for (i = n; i < 30; i++) {
        *p++ = 0;
    }
}

GuildCardEntry *TWindowSubComCard::get_card_slot(s32 index) {
    GuildCardEntry *cards;
    if (index < 0) {
        return NULL;
    }
    if (index >= 28) {
        return NULL;
    }
    cards = TAdSinglePlyChrSelectGC::get_state()->tags.entries;
    cards += index;
    return cards;
}
