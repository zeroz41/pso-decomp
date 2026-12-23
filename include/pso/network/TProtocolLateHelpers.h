#ifndef PSO_NETWORK_TPROTOCOLLATEHELPERS_H
#define PSO_NETWORK_TPROTOCOLLATEHELPERS_H

#ifndef TPROTOCOL_CPP
#error "TProtocolLateHelpers.h holds definitions of TProtocol.cpp; include it only there"
#endif

// Packet helpers of TProtocol.cpp, included after its last function.

#include "pso/network/protocol/packet_classes.h"
#include "pso/network/TProtocol.h"
#include "pso/network/TTcpSocket.h"
#include "pso/player/TPlyGuildCardTag.h"
#include "pso/system/GbaAramCache.h"
#include "pso/system/THeap.h"
#include "pso/system/byteswap.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/network/TLobby.h"
#include "ArrayCount.h"

SHARED_INLINE void TProtocol::operator delete(void *ptr) {
    obj_heap->heap_free(ptr);
}

inline void set_lobby_count_value() {
    lobby_count_value = 1;
}

inline void TPlySmth::bswap() {
    bswap_32((u32 *)m_high);
    bswap_32((u32 *)m_low);
}

inline TPlySmth &TPlySmth::operator=(const TPlySmth &other) {
    __memcpy(this, &other, sizeof(TPlySmth));
    return *this;
}

inline TSendLogin::TSendLogin() {}

inline TPlySmth::TPlySmth() {}

inline TCreateGame::TCreateGame() {}

inline int TPlyGuildCardTag::operator==(TPlyGuildCardTag &other) {
    return m_tag1 == other.m_tag1 && m_tag2 == other.m_tag2 && m_guildcard_number == other.m_guildcard_number;
}

inline void TPlyCharData::bswap() {
    for (int i = 0; i < ARRAY_COUNT(m_inventory.m_items); i++) {
        m_inventory.m_items[i].bswap();
    }
    m_disp_part2.bswap();
    m_stats.bswap();
    m_config.bswap();
}

inline void TPlyDispConfig::bswap() {
    m_primary_palette.bswap();
    m_secondary_palette.bswap();
}

extern "C" TPlyJoinLobby *__ct__13TPlyJoinLobbyFRC13TPlyJoinLobby(TPlyJoinLobby *dst, const TPlyJoinLobby *src) {
    TPlyJoinLobbyEntry *d = dst->entries;
    const TPlyJoinLobbyEntry *s = src->entries;
    __memcpy(&dst->header, &src->header, sizeof(dst->header));
    dst->client_id = src->client_id;
    dst->leader_id = src->leader_id;
    dst->disable_udp = src->disable_udp;
    dst->lobby_number = src->lobby_number;
    dst->block_number = src->block_number;
    dst->enable_battle_mode = src->enable_battle_mode;
    dst->event = src->event;
    dst->enable_voice_chat = src->enable_voice_chat;
    dst->unused[0] = src->unused[0];
    dst->unused[1] = src->unused[1];
    dst->unused[2] = src->unused[2];
    dst->unused[3] = src->unused[3];
    do {
        // The entry copy takes a mutable source (TPlyDispConfig::copy_full does).
        copy_join_lobby_entry(d, (TPlyJoinLobbyEntry *)s);
        d++;
        s++;
    } while (d < dst->entries + 12);
    return dst;
}

inline TPlyJoinLobby::~TPlyJoinLobby() {}

inline TTcpSocket::TTcpSocket(TObject *parent) : TSocket(parent) {
    m_name = TTcpSocket_name;
}

#endif
