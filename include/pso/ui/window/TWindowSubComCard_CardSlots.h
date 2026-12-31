#ifndef PSO_UI_WINDOW_TWINDOWSUBCOMCARD_CARDSLOTS_H
#define PSO_UI_WINDOW_TWINDOWSUBCOMCARD_CARDSLOTS_H

#include "types.h"
#include "pso/player/GuildCardEntry.h"
#include <stddef.h>
#include "pso/network/protocol/protocol_types.h"

void send_guild_card_to_client(s32 client_id);
s32 has_free_card_slot(GuildCardEntry *cards, s32 count);
s32 is_guild_card_invalid(GuildCardEntry *card);
s32 update_matching_card_slot(GuildCardSlotBase *card, GuildCardSlotBase *cards, s32 count);
void replace_matching_card(GuildCardSlotBase *card, GuildCardSlotBase *entries, s32 count);
s32 fill_guild_card_from_short_mail(GuildCardEntry *card, s32 id);
s32 has_inactive_card(GuildCardSlot *cards, s32 count);
void copy_card_to_matching_slot(GuildCardSlotBase *card, GuildCardSlot *slots, s32 count);

void remove_first_received_card(void);
GuildCardEntry *get_received_guild_card_tags(void);
void clear_received_guild_cards(void);
void free_received_guild_cards(void);
void init_received_guild_cards(void);
extern "C" {
void __as__16TPlyGuildCardTagFRC16TPlyGuildCardTag(void *dst, void *src);
}

// The 6x06 packet (G_SendGuildCard_6x06) is defined with the card, in GuildCardEntry.h.
void handle_6x06_send_guild_card(game_subcommand *subcommand);

#endif
