#pragma defer_codegen off
#define GUILDCARDRECORD_CPP
#include "pso/network/protocol/packet_classes.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/player/GuildCardEntry.h"
#include "pso/system/memory.h"
#include "types.h"
#include <string.h>
#include "pso/network/TProtocol.h"
#include "pso/audio/SoundRequestVoice.h"
#include "pso/network/GuildCardRecord.h"
#include "pso/network/TLobby.h"
#include "pso/network/TPlyJoinLobbyEntry.h"
#include "pso/audio/SoundControlState.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/TextBuilder.h"
#include "dolphin/mtx.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/map/FloorArea.h"
#include <ginja/AngleLookup.h>
#include "pso/network/client_id.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/player/PlayerCommands.h"
#include "pso/render/render_util.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/player/PlayerSlots.h"
#include <dolphin/os/OSInterrupt.h>
#include "pso/enemy/BattleParamTables.h"

GuildCardRecord selected_guild_card_record;
// inferred: the com-card list; init_player_entry fills it, com_card_entry_count records are live
GuildCardRecord com_card_entries[8];

s32 guild_card_next_serial;
int com_card_entry_count;

void handle_user_search_answer(TUserAns &response) {
    add_found_user_com_card(response);
}

void TLobby::send_find_user_self_tag(s32 gc_num) {
    if (protocol_instance != NULL) {
        protocol_instance->send_find_user(protocol_instance->m_guildcard_tag, gc_num);
    }
}

void load_selected_guild_card_record(ChoiceSearchResult *src) {
    char *list;
    char *cursor;
    selected_guild_card_record.id = src->guildcard_number;
    selected_guild_card_record.serial = 0;
    memset(selected_guild_card_record.name, 0, sizeof(selected_guild_card_record.name));
    strncpy(selected_guild_card_record.name, src->name, sizeof(selected_guild_card_record.name) - 1);
    selected_guild_card_record.name[sizeof(selected_guild_card_record.name) - 1] = 0;
    list = src->location;
    list = build_text_from_comma_list(list);
    cursor = list;
    cursor = parse_csv_token(cursor, selected_guild_card_record.ship_name);
    cursor = parse_csv_token(cursor, selected_guild_card_record.block_name);
    cursor = parse_csv_token(cursor, selected_guild_card_record.block_name);
    parse_csv_token(cursor, selected_guild_card_record.team_name);
    copy_recv_port(&selected_guild_card_record.recv_port, &src->reconnect);
    selected_guild_card_record.ext = src->extension;
}

void copy_recv_port(void *dst, void *src) {
    *(s32 *)((s8 *)dst + 0) = (s32) * (s32 *)((s8 *)src + 0);
    *(s32 *)((s8 *)dst + 4) = (s32) * (s32 *)((s8 *)src + 4);
    *(s16 *)((s8 *)dst + 8) = (s16) * (s16 *)((s8 *)src + 8);
}

void find_and_load_com_card(u32 serial) {
    s32 n;
    s32 i;
    n = TLobby::get_com_card_data();
    for (i = 0; i < n; i++) {
        if (serial == TLobby::get_com_card_entry(i)->get_serial())
            break;
    }
    if (i < n) {
        selected_guild_card_record.copy_com_card_entry(TLobby::get_com_card_entry(i));
    }
}

#pragma push
#pragma inline_depth(1)
#pragma dont_inline off

GuildCardRecord *GuildCardRecord::copy_com_card_entry(GuildCardRecord *src) {
    *this = *src;
    return this;
}

GuildCardRecord *TLobby::get_com_card_entry(int a0) {
    return &com_card_entries[a0];
}

#pragma pop

char *parse_csv_token(char *src, char *dst) {
    s32 i;
    for (i = 16; i != 0; i--) {
        char c = *src;
        if (c == 0)
            break;
        src++;
        if (c == ',')
            break;
        *dst = c;
        dst++;
    }
    if (*src == ',') {
        src++;
    }
    *dst = 0;
    return src;
}

char *skip_to_comma_field(char *s, s32 a, s32 b) {
    s32 i;
    for (i = a + 1; i < b;) {
        if (*s == '\0')
            return s;
        if (*s++ == ',')
            i++;
    }
    return s;
}

char *build_text_from_comma_list(char *list) {
    char buf[17];
    char *s;
    char *d;
    s32 i;
    s32 count;
    text_builder_reset();
    s = list;
    count = 1;
    while (*s != '\0') {
        if (*s++ == ',') {
            count++;
        }
    }
    for (i = 0; i < count; i++) {
        append_comma();
        s = skip_to_comma_field(list, i, count);
        d = buf;
        while (*s != '\0' && *s != ',') {
            *d++ = *s++;
        }
        *d = '\0';
        text_builder_append(buf);
    }
    return get_shared_text_buffer();
}

void jump_to_guild_card_owner(GuildCardRecord *entry) {
    if (TLobby::protocol_instance != NULL) {
        // The copy is bounded by the card's ship_name field, not by lobby_ship_name (40 bytes).
        memset(lobby_ship_name, 0, sizeof(entry->ship_name));
        strncpy(lobby_ship_name, entry->ship_name, sizeof(entry->ship_name) - 1);
        lobby_ship_name[sizeof(entry->ship_name) - 1] = 0;
        TLobby::protocol_instance->seq_jump(entry->recv_port, entry->ext);
    }
}

void init_player_entry(GuildCardRecord *entry, TUserAns *response) {
    s32 serial_no;
    char *p;

    entry->id = response->found_guildcard;
    serial_no = guild_card_next_serial;
    guild_card_next_serial = serial_no + 1;
    entry->serial = serial_no;
    copy_recv_port(&entry->recv_port, &response->recv_port);
    entry->ext = response->extension;
    GuildCardSlot *card = TWindowSubComCard::find_card_by_id(entry->get_id());
    if (card == NULL) {
        strncpy(entry->name, entry->get_sub_disp_ptr(), sizeof(entry->name) - 1);
    } else {
        strncpy(entry->name, card->get_name(), sizeof(entry->name) - 1);
    }
    entry->name[sizeof(entry->name) - 1] = 0;
    p = build_text_from_comma_list(response->location);
    p = parse_csv_token(p, entry->ship_name);
    p = parse_csv_token(p, entry->block_name);
    p = parse_csv_token(p, entry->block_name);
    parse_csv_token(p, entry->team_name);
}

void remove_com_card_entry(s32 index) {
    GuildCardRecord *entry;
    if (index < 7) {
        entry = &com_card_entries[index];
        move_words(entry, entry + 1, static_cast<u32>((7 - index) * sizeof(GuildCardRecord)) >> 2);
    }
    (com_card_entry_count) -= 1;
}

void add_found_user_com_card(TUserAns &response) {
    GuildCardRecord *entry;
    s32 slot = remove_com_card_by_id(response.found_guildcard);
    entry = com_card_entries;
    entry += slot;
    init_player_entry(entry, &response);
    com_card_entry_count++;
    set_short_mail_flag_bit2();
}

s32 remove_com_card_by_id(u32 id) {
    s32 i;
    s32 n;
    n = TLobby::get_com_card_data();
    for (i = 0; i < n; i++) {
        if (id == ((u32)TLobby::get_com_card_entry(i)->get_id())) {
            remove_com_card_entry(i);
            n -= 1;
        }
    }
    if (n < 8) {
        return n;
    }
    remove_com_card_entry(0);
    return 7;
}

void TLobby::reset_com_card_list() {
    com_card_entry_count = 0;
    TLobby::clear_flag_bit2();
}

void TLobby::reset_state() {
    TLobby::reset_com_card_list();
}

#include "pso/network/GuildCardRecordHelpers.h"

void reset_com_card_list_callback(void) {
    TLobby::reset_com_card_list();
}
