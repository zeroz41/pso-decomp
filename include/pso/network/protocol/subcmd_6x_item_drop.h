#ifndef PSO_NETWORK_PROTOCOL_SUBCMD_6X_ITEM_DROP_H
#define PSO_NETWORK_PROTOCOL_SUBCMD_6X_ITEM_DROP_H

#include "pso/network/protocol/subcmd_6x.h"
#include "pso/system/byteswap.h"
#include "pso/network/TGameProtocol.h"

inline void G_StandardDropItemRequest_PC_V3_BB_6x60::send() {
    bswap();
    send_subcommand_to_leader(this);
}

SHARED_INLINE void G_StandardDropItemRequest_DC_6x60::bswap() {
    bswap_header();
    bswap_16(reinterpret_cast<u16 *>(&entity_index));
    bswap_16(reinterpret_cast<u16 *>(&room));
    bswap_16(reinterpret_cast<u16 *>(&ignore_def));
    bswap_32(reinterpret_cast<u32 *>(&pos.x));
    bswap_32(reinterpret_cast<u32 *>(&pos.z));
}

inline G_StandardDropItemRequest_PC_V3_BB_6x60 *G_StandardDropItemRequest_PC_V3_BB_6x60::init() {
    G_StandardDropItemRequest_DC_6x60::init();
    subcommand = SUBCMD_6x60_STANDARD_DROP_ITEM_REQUEST;
    size = 6;
    return this;
}

inline void G_StandardDropItemRequest_DC_6x60::init() {
    pos.z = 0.0f;
    pos.x = 0.0f;
    room = 0;
    ignore_def = 0;
    rt_index = 0;
    floor = 0;
    subcommand = SUBCMD_6x60_STANDARD_DROP_ITEM_REQUEST;
    size = 5;
}

inline void G_SpecializableItemDropRequest_6xA2::send() {
    bswap();
    send_subcommand_to_leader(this);
}

SHARED_INLINE void G_SpecializableItemDropRequest_6xA2::bswap() {
    G_StandardDropItemRequest_DC_6x60::bswap();
    bswap_32(reinterpret_cast<u32 *>(&scale_z));
    bswap_32(reinterpret_cast<u32 *>(&set_params[0]));
    bswap_32(reinterpret_cast<u32 *>(&set_params[1]));
    bswap_32(reinterpret_cast<u32 *>(&set_params[2]));
}

inline G_SpecializableItemDropRequest_6xA2 *G_SpecializableItemDropRequest_6xA2::init() {
    G_StandardDropItemRequest_PC_V3_BB_6x60::init();
    G_UnusedHeader &header = *this;
    header.subcommand = SUBCMD_6xA2_SPECIALIZABLE_ITEM_DROP_REQUEST;
    header.size = 10;
    return this;
}

#endif
