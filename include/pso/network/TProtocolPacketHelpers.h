#ifndef PSO_NETWORK_TPROTOCOLPACKETHELPERS_H
#define PSO_NETWORK_TPROTOCOLPACKETHELPERS_H

#ifndef TPROTOCOL_CPP
#error "TProtocolPacketHelpers.h holds definitions of TProtocol.cpp; include it only there"
#endif

// Packet helpers of TProtocol.cpp, generated in the order of their first use.

#include "pso/network/protocol/packet_classes.h"
#include "pso/network/TProtocol.h"
#include "pso/player/TPlyGuildCardTag.h"
#include "pso/system/byteswap.h"
#include "ArrayCount.h"
#include "pso/network/TPlyJoinLobbyEntry.h"
#include "pso/network/protocol/choice_search.h"
#include "pso/ui/TMenuList.h"
#include "pso/player/TPlyCharData.h"
#include "pso/player/TPlyDispData.h"
#include "pso/player/TPlyInventory.h"
#include "pso/player/TPlySmth.h"
#include "pso/player/TPlyClientConfig.h"
#include "pso/item/TItem.h"
#include <stddef.h>

inline void packet_header::bswap() {
    bswap_16(&size);
}

inline void TRecvQuestStats::bswap() {
    header.bswap();
    bswap_16(&value);
}

inline void TSendQuestStatistic::bswap() {
    int i;

    header.bswap();
    bswap_16(&id);
    bswap_16(&unused);
    bswap_16(&first_label);
    bswap_16(&second_label);
    for (i = 0; i < ARRAY_COUNT(values); i++) {
        bswap_32(&values[i]);
    }
}

inline void TSendClientConfig::bswap() {
    header.bswap();
}

#pragma push
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

inline TPlyClientConfig &TPlyClientConfig::operator=(const TPlyClientConfig &other) {
    __memcpy(this, &other, sizeof(*this));
    return *this;
}

#pragma pop

inline void TSendDownloadHead::bswap() {
    header.bswap();
}

inline void TTradeList::bswap() {
    header.bswap();
    bswap_16(&target_client_id);
    bswap_16(&item_count);
    for (int i = 0; i < ARRAY_COUNT(items); i++) {
        items[i].bswap();
    }
}

template <> inline void TPlyText<172>::bswap() {
    header.bswap();
}

inline void TRecvInfoBoard::bswap() {
    header.bswap();
}

template <> inline void TPlyText<512>::bswap() {
    header.bswap();
}

inline void TBlockedSenders::bswap() {
    header.bswap();
    for (int i = 0; i < ARRAY_COUNT(blocked_senders); ++i) {
        bswap_32(&blocked_senders[i]);
    }
}

inline void TRecvChallengeData::bswap() {
    header.bswap();
    for (int i = 0; i < ARRAY_COUNT(records); i++) {
        records[i].bswap();
    }
}

inline void TPlyChallenge::bswap() {
    bswap_32(&client_id);
    challenge.bswap();
    bswap_16(&battle_place_count_1);
    bswap_16(&battle_place_count_2);
    bswap_16(&battle_place_count_3);
    bswap_16(&battle_place_count_4);
    bswap_16(&battle_disconnect_count);
    bswap_16(&battle_reserved_count_1);
    bswap_16(&battle_reserved_count_2);
    bswap_16(&battle_reserved_count_3);
    bswap_32(&battle_reserved_value_1);
    bswap_32(&battle_reserved_value_2);
}

inline void TSendLogin::bswap() {
    header.bswap();
    tag.bswap();
    hardware_id.bswap();
    bswap_32(&sub_version);
    extension.bswap();
}

inline void TPlyMeetUserExtension::bswap() {
    for (int i = 0; i < ARRAY_COUNT(tags); ++i) {
        tags[i].bswap();
    }
    bswap_32(&unknown);
}

inline void TRecvPsoRegistConnect::bswap() {
    header.bswap();
    bswap_32(&server_key);
    bswap_32(&client_key);
}

inline void TSendVerifyLicense::bswap() {
    header.bswap();
    hardware_id.bswap();
    bswap_32(&sub_version);
}

inline TSendVerifyLicense::TSendVerifyLicense() {}

inline void TRecvLobbyName::bswap() {
    header.bswap();
}

inline void TArrowColorList::bswap() {
    header.bswap();
    for (int i = 0; i < ARRAY_COUNT(entries); i++) {
        entries[i].bswap();
    }
}

inline void TArrowColorEntry::bswap() {
    tag.bswap();
    bswap_32(&color);
}

inline void ChoiceSearchResultList::bswap() {
    header.bswap();
    for (int i = 0; i < ARRAY_COUNT(entries); i++) {
        entries[i].bswap();
    }
}

inline void ChoiceSearchResult::bswap() {
    bswap_32(&guildcard_number);
    reconnect.bswap();
    extension.bswap();
}

inline void ChoiceSearchReconnect::bswap() {
    header.bswap();
    bswap_32(&address);
    bswap_16(&port);
    bswap_16(&unused);
}

inline void ChoiceSearchPacket::bswap() {
    header.bswap();
    parameters.bswap();
}

inline void TPlyChoiceSearchConfig::bswap() {
    bswap_32(&disabled);
    for (int i = 0; i < ARRAY_COUNT(entries); i++) {
        entries[i].bswap();
    }
}

inline void TPlyChoiceSearchConfig::Entry::bswap() {
    bswap_16(&parent_choice_id);
    bswap_16(&choice_id);
}

inline void TRecvChoiceSearchOptions::bswap() {
    header.bswap();
    for (int i = 0; i < ARRAY_COUNT(entries); i++) {
        entries[i].bswap();
    }
}

inline void ChoiceSearchOption::bswap() {
    choice.bswap();
}

inline void TRecvServerTime::bswap() {
    header.bswap();
}

inline void CharacterSaveInfoPacket::bswap() {
    header.bswap();
    bswap_32(&creation_timestamp);
    bswap_32(&event_counter);
}

inline void ChangeShipOrBlockPacket::bswap() {
    header.bswap();
    tag.bswap();
}

inline ChangeShipOrBlockPacket::ChangeShipOrBlockPacket() {}

inline void TChatMessage::bswap() {
    header.bswap();
    tag.bswap();
    bswap_32(&to_guildcard_number);
}

LAYOUT_ASSERT(RegistConnectHeaderOffset, offsetof(TSendPsoRegistConnect, header) == 0);

LAYOUT_ASSERT(RegistConnectPacketSize, sizeof(TSendPsoRegistConnect) == 0x28);

inline void TSendPsoRegist::bswap() {
    header.bswap();
    hardware_id.bswap();
    bswap_32(&sub_version);
}

inline TSendPsoRegist::TSendPsoRegist() {}

inline void TSendPsoRegistConnect::bswap() {
    header.bswap();
}

template <> inline void TRecvExit<true>::bswap() {
    header.bswap();
}

inline void TPlyJoinLobby::bswap() {
    header.bswap();
    for (int i = 0; i < ARRAY_COUNT(entries); ++i) {
        entries[i].bswap();
    }
}

inline void TPlyJoinLobbyEntry::bswap() {
    tag.bswap();
    bswap_32(&ip_addr);
    bswap_32((u32 *)&client_id);
    char_data.bswap();
}

LAYOUT_ASSERT(LobbyExitSize, sizeof(TRecvExit<true>) == 8);

LAYOUT_ASSERT(GameExitSize, sizeof(TRecvExit<false>) == 8);

LAYOUT_ASSERT(GameExitClientOffset, offsetof(TRecvExit<false>, client_id) == 4);

LAYOUT_ASSERT(GameExitLeaderOffset, offsetof(TRecvExit<false>, leader_id) == 5);

LAYOUT_ASSERT(GameExitUdpOffset, offsetof(TRecvExit<false>, disable_udp) == 6);

template <> inline void TRecvExit<false>::bswap() {
    header.bswap();
}

inline void TCreateGame::bswap() {
    header.bswap();
    tag.bswap();
}

inline void TFindUser::bswap() {
    header.bswap();
    tag.bswap();
    bswap_32(&target_gc);
}

inline TFindUser::TFindUser() {}

inline void TRoomChange::bswap() {
    header.bswap();
    tag.bswap();
}

inline TRoomChange::TRoomChange() {}

inline void TRecvGenerateID::bswap() {
    header.bswap();
    bswap_32(&client_id);
    tag.bswap();
}

inline void TGenGuildCardTag::bswap() {
    bswap_16(&tag2);
    bswap_32(&guildcard_number);
}

inline void TRecvPsoDataLong::bswap() {
    header.bswap();
}

inline void TRecvPsoData::bswap() {
    header.bswap();
}

inline void TPlyJoinData::bswap() {
    header.bswap();
    char_data.bswap();
    challenge.bswap();
    choice_search_config.bswap();
    for (int i = 0; i < ARRAY_COUNT(blocked_senders); i++) {
        bswap_32(&blocked_senders[i]);
    }
    bswap_32(&auto_reply_enabled);
}

LAYOUT_ASSERT(SendActionSize, sizeof(TSendAction<0>) == 12);

LAYOUT_ASSERT(SendActionTagOffset, offsetof(TSendAction<0>, tag) == 4);

LAYOUT_ASSERT(NamedActionSize, sizeof(TSendAction<1>) == 0x1C);

LAYOUT_ASSERT(PasswordActionSize, sizeof(TSendAction<2>) == 0x1C);

LAYOUT_ASSERT(NamedPasswordActionSize, sizeof(TSendAction<3>) == 0x2C);

LAYOUT_ASSERT(NamedActionNameOffset, offsetof(TSendAction<1>, name) == 0xC);

LAYOUT_ASSERT(PasswordActionPasswordOffset, offsetof(TSendAction<2>, password) == 0xC);

LAYOUT_ASSERT(NamedPasswordActionNameOffset, offsetof(TSendAction<3>, name) == 0xC);

LAYOUT_ASSERT(NamedPasswordActionPasswordOffset, offsetof(TSendAction<3>, password) == 0x1C);

LAYOUT_ASSERT(TPlyJoinDataSize, sizeof(TPlyJoinData) == 0x87C);

LAYOUT_ASSERT(TPlyJoinDataAutoReplyOffset, offsetof(TPlyJoinData, auto_reply) == 0x67C);

inline TPlyJoinData::~TPlyJoinData() {}

inline TPlyJoinData::TPlyJoinData() {}

template <> inline void TSendAction<0>::bswap() {
    header.bswap();
    tag.bswap();
}

template <> inline TSendAction<0>::TSendAction() {}

inline void TSendAction<3>::bswap() {
    header.bswap();
    tag.bswap();
}

inline TSendAction<3>::TSendAction() {}

inline void TSendAction<2>::bswap() {
    header.bswap();
    tag.bswap();
}

inline TSendAction<2>::TSendAction() {}

inline void TSendAction<1>::bswap() {
    header.bswap();
    tag.bswap();
}

inline TSendAction<1>::TSendAction() {}

inline void TMessageBox::bswap() {
    header.bswap();
    tag.bswap();
}

inline TMessageBox::TMessageBox() {}

#endif
