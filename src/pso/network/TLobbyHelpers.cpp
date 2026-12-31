#include "pso/enemy/EnemyStateRecord.h"
#include "pso/map/FloorPopulation.h"
#include "pso/network/LegacyEnemyKill.h"
#include "pso/quest/TQuestListOnline.h"
#include "pso/player/PlayerSlots.h"
#include "pso/player/PlayerSyncRecord.h"
#include "pso/quest/QuestFloorDesignation.h"
#include "pso/network/TPacket.h"
#include "pso/network/TDialCut.h"

// Helpers of the lobby code: byte swaps of the records a joining player is sent, record copies and the packets that
// end a join.

// The name is copied in member order, before the character.
TPlyJoinLobbyEntry::TPlyJoinLobbyEntry(const TPlyJoinLobbyEntry &other)
    : tag(other.tag), ip_addr(other.ip_addr), client_id(other.client_id),
      char_data((__memcpy(name, other.name, sizeof(name)), other.char_data)) {}

void EnemyStateRecord::bswap() {
    bswap_32(reinterpret_cast<u32 *>(&flags));
    bswap_16(&drop_id);
    bswap_16(reinterpret_cast<u16 *>(&damage));
}

void QuestObjectEntry::bswap() {
    bswap_16((u16 *)&flags);
    bswap_16(&drop_id_base);
}

void PlayerPkState::bswap() {
    bswap_32((u32 *)&enabled);
    bswap_32((u32 *)&team);
}

void PlayerTelepipe::bswap() {
    bswap_16(&owner_client_id);
    bswap_16((u16 *)&floor);
    bswap_32(&room_id);
    bswap_32((u32 *)&pos.x);
    bswap_32((u32 *)&pos.y);
    bswap_32((u32 *)&pos.z);
    bswap_32(&angle_y);
    bswap_32((u32 *)&travel_owner.bits);
}

void disp_data_part2::bswap() {
    s32 i;

    bswap_32(&name_colour);
    bswap_32(&name_colour_checksum);
    bswap_32(&class_flags);
    for (i = 0; i < ARRAY_COUNT(appearance_data); i++) {
        bswap_16((u16 *)&appearance_data[i]);
    }
    bswap_32((u32 *)&proportions.x);
    bswap_32((u32 *)&proportions.y);
}

void StatusEffect::bswap() {
    bswap_32((u32 *)&type);
    bswap_32((u32 *)&amount);
    bswap_32((u32 *)&timer);
}

void PlayerGuildCardTag::bswap() {
    bswap_16(&tag2);
    bswap_32(&guildcard_number);
}

void TPlyInventoryItem::bswap() {
    bswap_32(&m_flags);
    m_data.bswap();
}

TPlyJoinLobbyEntry &TPlyJoinLobbyEntry::operator=(TPlyJoinLobbyEntry &src) {
    __memcpy(&tag, &src.tag, sizeof(tag));
    ip_addr = src.ip_addr;
    client_id = src.client_id;
    __memcpy(name, src.name, sizeof(name));
    char_data = src.char_data;
    return *this;
}

void init_6x72_resume_packet(G_ResumeGame_6x72 *packet) {
    packet->subcommand = SUBCMD_6x72_RESUME_GAME;
    packet->size = sizeof(G_ResumeGame_6x72) / 4;
}

void send_packet_60(G_ResumeGame_6x72 *packet) {
    bswap_client_id_header(packet);
    send_subcommand(packet);
}

void init_6x6F_quest_flags_packet(G_SetQuestFlags_V2_V3_6x6F *packet) {
    packet->subcommand = SUBCMD_6x6F_SET_QUEST_FLAGS;
    packet->size = sizeof(G_SetQuestFlags_V2_V3_6x6F) / 4;
}

void bswap_and_handle_packet(G_SetQuestFlags_V2_V3_6x6F *packet, int client_id) {
    bswap_client_id_header(packet);
    packet->send_to_client(client_id);
}

inline void bswap_header_fields(extended_game_command_header *header) {
    bswap_16(&header->header.entity_id);
    bswap_32(&header->size);
}

void bswap_extended_subcommand_header(extended_game_command_header *header) {
    bswap_header_fields(header);
}

void bswap_and_send_extended_subcommand(void *p, u32 client_id) {
    bswap_extended_subcommand_header((extended_game_command_header *)p);
    ((long_game_command_union *)p)->send_to_client(client_id);
}

void set_lobby_player_count(int a0) {
    lobby_player_count = a0;
}

inline void InventoryItemList::bswap() {
    s32 i;
    bswap_32((u32 *)&count);
    for (i = 0; i < ARRAY_COUNT(items); i++) {
        items[i].bswap();
    }
}

void bswap_player_data(PlayerSyncRecord *record) {
    s32 i;
    bswap_16(&record->client_id);
    bswap_16((u16 *)&record->room_id);
    bswap_32(&record->game_flags);
    bswap_32((u32 *)&record->position.x);
    bswap_32((u32 *)&record->position.y);
    bswap_32((u32 *)&record->position.z);
    bswap_32((u32 *)&record->angle[0]);
    bswap_32((u32 *)&record->angle[1]);
    bswap_32((u32 *)&record->angle[2]);
    bswap_16((u16 *)&record->phase);
    bswap_16((u16 *)&record->current_hp);
    bswap_16((u16 *)&record->hp_material_bonus);
    bswap_16((u16 *)&record->tp_material_bonus);
    for (i = 0; i < ARRAY_COUNT(record->status_effects); i++) {
        record->status_effects[i].bswap();
    }
    bswap_32(&record->language);
    record->guild_card_tag.bswap();
    record->pk_state.bswap();
    record->telepipe.bswap();
    bswap_32((u32 *)&record->death_flags);
    bswap_32(&record->area);
    bswap_32(&record->floor);
    bswap_32(&record->player_flags);
    record->visual.bswap();
    record->stats.bswap();
    record->inventory.bswap();
}

s32 is_choice_search_disabled(s32 client_id) {
    return test_saved_option(client_id, SAVED_OPTION_CHOICE_SEARCH_DISABLED);
}

void GameStateSyncScratch::bswap() {
    bswap_16(&total_size);
    bswap_16(&floor_flags_size);
    bswap_16(&sync_records_size);
    bswap_16(&switch_table_size);
}

void TDialCut::render() {}
