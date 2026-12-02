#ifndef PSO_NETWORK_TPROTOCOLHELPERS_H
#define PSO_NETWORK_TPROTOCOLHELPERS_H

#ifndef TPROTOCOL_CPP
#error "TProtocolHelpers.h holds definitions of TProtocol.cpp; include it only there"
#endif

// Packet helpers of TProtocol.cpp, included before the functions that use them.

#include "pso/network/protocol/packet_classes.h"
#include "pso/network/TProtocol.h"
#include "pso/network/TTcpSocket.h"
#include "pso/player/TPlyGuildCardTag.h"
#include "pso/system/GbaAramCache.h"
#include "pso/system/THeap.h"
#include "pso/system/byteswap.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/network/TLobby.h"
#include "pso/system/ArrayCount.h"

inline void TRegister::bswap() {
    header.bswap();
    hardware_id.bswap();
    bswap_32(&sub_version);
}

inline TRegister::TRegister() {}

template <> inline void TPlyText<288>::bswap() {
    header.bswap();
}

template <> inline void TMenuList<QuestListEntry, 30, 0>::bswap() {
    header.bswap();
    for (int i = 0; i < 30; i++) {
        entries[i].bswap();
    }
}

inline void QuestListEntry::bswap() {
    tag.bswap();
}

inline void TUserAns::bswap() {
    header.bswap();
    tag.bswap();
    bswap_32(&found_guildcard);
    recv_port.bswap();
    extension.bswap();
}

inline void TRecvPort::bswap() {
    header.bswap();
    bswap_32(&ip_addr);
    bswap_16((u16 *)&port);
}

template <> inline void TMenuList<LobbyListEntry, 16, 0>::bswap() {
    header.bswap();
    for (int i = 0; i < 16; i++) {
        entries[i].bswap();
    }
}

inline void LobbyListEntry::bswap() {
    tag.bswap();
    bswap_32(&smth);
}

inline void TRecvDownload::bswap() {
    header.bswap();
    bswap_32(&data_size);
}

inline void TRecvDownloadHead::bswap() {
    header.bswap();
    bswap_32(&file_size);
}

inline void TPlyJoinGame::bswap() {
    header.bswap();
    for (int i = 0; i < ARRAY_COUNT(variations); i++) {
        for (int j = 0; j < 2; j++) {
            bswap_32(&variations[i][j]);
        }
    }
    bswap_32(&rare_seed);
}

inline void TPlyStartGame::bswap() {
    header.bswap();
    for (int i = 0; i < ARRAY_COUNT(lobby_data); i++) {
        lobby_data[i].bswap();
    }
    extension.bswap();
}

inline void TPlyJoinLobbyData::bswap() {
    tag.bswap();
    bswap_32(&ip_addr);
    bswap_32(&client_id);
}

template <> inline void TMenuList<GameListEntry, 64, 1>::bswap() {
    header.bswap();
    for (int i = 0; i < 1; i++) {
        pad_entries[i].bswap();
    }
    for (int i = 0; i < 64; i++) {
        entries[i].bswap();
    }
}

inline void GameListEntry::bswap() {
    tag.bswap();
}

inline void TPlyRecvLogin::bswap() {
    header.bswap();
    tag.bswap();
}

#endif
