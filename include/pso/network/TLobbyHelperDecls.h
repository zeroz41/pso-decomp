#ifndef PSO_NETWORK_TLOBBYHELPERDECLS_H
#define PSO_NETWORK_TLOBBYHELPERDECLS_H

#ifndef TLOBBY_CPP
#error "TLobbyHelperDecls.h declares definitions of TLobby.cpp; include it only there"
#endif

#include "types.h"

class TPlyCharData;
struct gc_tag;
struct G_SetQuestFlags_V2_V3_6x6F;
struct G_ResumeGame_6x72;

// Free functions of TLobbyHelpers.h, which TLobby.cpp includes near its end; its code calls them earlier.
void render_idle_timeout(void);
void init_6x6F_quest_flags_packet(G_SetQuestFlags_V2_V3_6x6F *packet);
void init_6x72_resume_packet(G_ResumeGame_6x72 *packet);
void bswap_and_send_extended_subcommand(void *p, u32 client_id);
void set_item_drop_server_seed(u32 seed);
void set_area_random_seed(int a0);
const char *get_online_message_text(s32 id);
TPlyCharData *copy_char_data(TPlyCharData *dst, TPlyCharData *src);
void copy_guild_card_tag_triplet(gc_tag *dst, gc_tag *src);

#endif
