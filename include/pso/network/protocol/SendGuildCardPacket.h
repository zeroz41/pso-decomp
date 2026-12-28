#ifndef PSO_NETWORK_PROTOCOL_SEND_GUILD_CARD_PACKET_H
#define PSO_NETWORK_PROTOCOL_SEND_GUILD_CARD_PACKET_H

#include <stddef.h>
#include "types.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/player/GuildCardEntry.h"

// The 6x06 packet (G_SendGuildCard_6x06) is defined with the card, in GuildCardEntry.h.
void handle_6x06_send_guild_card(game_subcommand *subcommand);

#endif
