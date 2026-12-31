#ifndef AVETCP_IPV6SEND_H
#define AVETCP_IPV6SEND_H

#include <avetcp/NetByteOrder.h>
#include "types.h"
#include <avetcp/BufferRef.h>
#include <avetcp/IPv6.h>

typedef struct NetPacketFragment {
    s16 length;
    u8 padding_02[2];
    NetBufferRef buffer;
} NetPacketFragment;

typedef struct NetPacket {
    s16 in_use;
    u8 padding_02[2];
    u32 fragment_count;
    u32 total_bytes;
    NetPacketFragment fragments[12];
} NetPacket;

/* The packet records (alloc_free_entry, release_entry); init_packet_pool_config sets the count and the array. */
typedef struct NetPacketPool {
    s16 count;
    u8 pad2[2];
    NetPacket *packets;         /* 0x04: in_use 1 = allocated */
} NetPacketPool;
LAYOUT_ASSERT(NetPacketPool_size_check, sizeof(NetPacketPool) == 8);
LAYOUT_ASSERT(NetPacket_size_check, sizeof(NetPacket) == 0x9C);

typedef struct NetIPv6SendParameters {
    IPv6Address source;
    IPv6Address destination;
    u32 flow_label;
    u16 traffic_class_bits;
    u8 hop_limit;
    u8 next_header;
} NetIPv6SendParameters;

/* Per-socket IPv6 send options; NULL selects all zeroes. */
typedef struct NetIPv6SendOptions {
    u8 traffic_class_bits;
    u8 pad1[3];
    u32 flow_label;
    u8 hop_limit;
    u8 pad9[3];
} NetIPv6SendOptions;
LAYOUT_ASSERT(NetIPv6SendOptions_size_check, sizeof(NetIPv6SendOptions) == 0xC);

typedef struct NetLinkLayerAddressBuffer {
    u8 bytes[32];
} NetLinkLayerAddressBuffer;

typedef struct NetSourceLinkLayerOption {
    u8 type;
    u8 length_units;
    NetLinkLayerAddressBuffer address;
} NetSourceLinkLayerOption;

typedef struct NetIcmpv6Header {
    u8 type;
    u8 code;
    net16 checksum;
    net32 reserved;
} NetIcmpv6Header;

typedef struct NetIcmpv6NeighborSolicitation {
    NetIcmpv6Header header;
    IPv6Address target;
} NetIcmpv6NeighborSolicitation;

typedef struct NetIcmpv6RouterSolicitation {
    NetIcmpv6Header header;
} NetIcmpv6RouterSolicitation;

typedef struct NetIcmpv6RouterAdvertisement {
    u8 type;
    u8 code;
    net16 checksum;
    u8 cur_hop_limit;
    u8 flags;
    net16 router_lifetime; /* seconds */
    net32 reachable_time;  /* ms */
    net32 retrans_timer;   /* ms */
} NetIcmpv6RouterAdvertisement;

#endif
