#ifndef AVETCP_NETIPV6ROUTE_H
#define AVETCP_NETIPV6ROUTE_H

#include "types.h"
#include <avetcp/IPv6Send.h>
#include <avetcp/UdpRuntime.h>
#include <stddef.h>

/* NetIpv6Route.c: IPv6 neighbour discovery, routing and packet fragments. */
typedef struct Ipv6NdPending Ipv6NdPending;
typedef struct Ipv6NdNeighbor Ipv6NdNeighbor;
typedef struct Ipv6NdRouter Ipv6NdRouter;
typedef struct Ipv6NdState Ipv6NdState;
typedef struct NetFragment NetFragment;
typedef struct NetFragPacket NetFragPacket;
typedef struct NetFragPool NetFragPool;
/* network_loopback_state: the loopback interface; init_net_recv_desc fills 0x0A-0x17. */
typedef struct LoopbackProto {
    s16 used;
    u16 type;
} LoopbackProto;
typedef struct LoopbackState {
    s16 handler;             /* 0x00: dispatcher handler id */
    LoopbackProto protos[2]; /* 0x02 */
    s16 slot_size;           /* 0x0A */
    s16 slot_count;          /* 0x0C */
    u8 padE[2];
    s16 *slot_used;          /* 0x10 */
    u8 *slots;               /* 0x14: slot_count slots of slot_size bytes */
} LoopbackState;
LAYOUT_ASSERT(LoopbackState_size_check, sizeof(LoopbackState) == 0x18);
/* network_buffer_pool_state: init_buffer_desc_a fills 0x00-0x0B.  A NetBufferRef of kind 2 names a segment as
   (entry << 24) + (segment << 16) + offset into it. */
typedef struct NetBufferSegment {
    s16 owner;  /* 0: unused, -1: free */
    u16 offset; /* in the entry's buffer */
    u16 len;
} NetBufferSegment;
typedef struct NetBufferPoolEntry {
    u8 *buf;                  /* 0x00 */
    s32 free_segs;            /* 0x04 */
    s32 free_bytes;           /* 0x08 */
    NetBufferSegment segs[8]; /* 0x0C */
} NetBufferPoolEntry;
typedef struct NetBufferPool {
    s16 count;                /* 0x00 */
    s16 size;                 /* 0x02: bytes per entry */
    NetBufferPoolEntry *ents; /* 0x04 */
    u8 *data;                 /* 0x08: count buffers of size bytes */
    u8 padC[4];
} NetBufferPool;
LAYOUT_ASSERT(NetBufferPoolEntry_size_check, sizeof(NetBufferPoolEntry) == 0x3C);
LAYOUT_ASSERT(NetBufferPool_size_check, sizeof(NetBufferPool) == 0x10);
LAYOUT_ASSERT(NetPoolSegmentSize, sizeof(NetBufferSegment) == 6);
LAYOUT_ASSERT(NetPoolSegmentsOffset, offsetof(NetBufferPoolEntry, segs) == 0xc);
LAYOUT_ASSERT(NetPoolEntriesOffset, offsetof(NetBufferPool, ents) == 4);
LAYOUT_ASSERT(NetPoolDataOffset, offsetof(NetBufferPool, data) == 8);
/* A packet queued until its next hop's link-layer address is known (tag "PEN"). */
struct Ipv6NdPending {
    u8 tag[3];
    u8 used;
    s16 ttl;                      /* 0x04: counted down while the neighbour is resolved; the lowest is reused first */
    u8 pad6[2];
    NetIPv6SendParameters params; /* 0x08 */
    s16 len;                      /* 0x30 */
    u8 pad32[2];
    u8 *data;                     /* 0x34: a buffer of Ipv6NdState.mtu bytes */
};
/* A neighbour cache entry (tag "NCE"). */
struct Ipv6NdNeighbor {
    u8 tag[3];
    u8 used;
    s16 nud;                /* 0x04: 0 incomplete, 1 reachable, 2 stale, 3 delay, 4 probe */
    s16 match;              /* 0x06: set by NetIPv6FindOrSelectNeighborCacheEntry: 0 free entry, 1 reused entry,
                               2 found with another link-layer address, 3 found with the same one */
    s16 iface;              /* 0x08 */
    s16 timer;              /* 0x0A: seconds left in this state */
    u8 flags;               /* 0x0C: 0x80 = the neighbour is a router */
    u8 padD[3];
    Ipv6NdPending *pending; /* 0x10 */
    s16 probes;             /* 0x14 */
    u8 addr[16];            /* 0x16 */
    s16 lladdr_len;         /* 0x26 */
    u8 lladdr[32];          /* 0x28 */
};
/* A default router list entry (tag "DLE"). */
struct Ipv6NdRouter {
    u8 tag[3];
    u8 used;
    s16 iface;          /* 0x04 */
    s16 uses;           /* 0x06: times NetIPv6SelectDefaultRouter returned it */
    s16 lifetime;       /* 0x08: seconds */
    u8 padA[2];
    s32 reachable_time; /* 0x0C: ms, from the router advertisement */
    s32 retrans_timer;  /* 0x10: ms, from the router advertisement */
    u8 addr[16];        /* 0x14 */
};
/* ipv6_neighbor_discovery_state: init_buffer_descriptor_b fills 0x00-0x1B and
   NetIPv6ApplyNeighborDiscoveryDefaults the rest (times in seconds). */
struct Ipv6NdState {
    s16 npending;              /* 0x00 */
    s16 nneighbors;            /* 0x02 */
    s16 nrouters;              /* 0x04 */
    u8 pad6[2];
    Ipv6NdPending *pending;    /* 0x08 */
    Ipv6NdNeighbor *neighbors; /* 0x0C */
    Ipv6NdRouter *routers;     /* 0x10 */
    s16 mtu;                   /* 0x14: size of each pending packet buffer */
    u8 pad16[2];
    u8 *buffers;               /* 0x18: npending buffers of mtu bytes */
    s16 max_multicast_solicit; /* 0x1C */
    s16 max_unicast_solicit;   /* 0x1E */
    s16 max_anycast_delay;     /* 0x20 */
    s16 max_neighbor_adverts;  /* 0x22 */
    s16 stale_time;            /* 0x24: also the largest timer value */
    s16 reachable_time;        /* 0x26 */
    s16 retrans_timer;         /* 0x28 */
    s16 retrans_ticks;         /* 0x2A: retrans_timer + 1 */
    s16 delay_first_probe;     /* 0x2C */
    u8 pad2E[2];
};
LAYOUT_ASSERT(Ipv6NdPending_size_check, sizeof(Ipv6NdPending) == 0x38);
LAYOUT_ASSERT(Ipv6NdNeighbor_size_check, sizeof(Ipv6NdNeighbor) == 0x48);
LAYOUT_ASSERT(Ipv6NdRouter_size_check, sizeof(Ipv6NdRouter) == 0x24);
LAYOUT_ASSERT(Ipv6NdState_size_check, sizeof(Ipv6NdState) == 0x30);
/* A received fragment (tag "FRG"). */
struct NetFragment {
    u8 tag[3];
    s8 index;
    s16 used;          /* 0x04 */
    u8 pad6[2];
    NetBufferRef data; /* 0x08 */
    u16 offset;        /* 0x10: in 8-byte units */
    u16 len;           /* 0x12 */
    NetFragment *next; /* 0x14: in offset order */
};
/* A datagram being reassembled (tag "FPK"). */
struct NetFragPacket {
    u8 tag[3];
    s8 index;
    s16 used;            /* 0x04 */
    u8 pad6[2];
    NetworkAddress src;  /* 0x08 */
    u32 ident;           /* 0x1C */
    u16 hdr_len;         /* 0x20: bytes before the fragmentable part, from the first fragment */
    u8 ttl;              /* 0x22: seconds left */
    u8 have_last;        /* 0x23: the fragment without the more-fragments flag has arrived */
    s16 iface;           /* 0x24 */
    u8 pad26[2];
    NetFragPacket *next; /* 0x28 */
    NetFragment *first;  /* 0x2C */
    NetFragment *last;   /* 0x30 */
};
/* packet_fragment_pool_state: init_fragment_pool_config fills 0x00-0x0F. */
struct NetFragPool {
    s16 npackets;           /* 0x00 */
    s16 nfrags;             /* 0x02 */
    s16 max_frags;          /* 0x04: fragments per datagram */
    u8 pad6[2];
    NetFragPacket *packets; /* 0x08 */
    NetFragment *frags;     /* 0x0C */
    NetFragPacket *head;    /* 0x10: datagrams being reassembled */
    NetFragPacket *tail;    /* 0x14 */
};
LAYOUT_ASSERT(NetFragment_size_check, sizeof(NetFragment) == 0x18);
LAYOUT_ASSERT(NetFragPacket_size_check, sizeof(NetFragPacket) == 0x34);
LAYOUT_ASSERT(NetFragPool_size_check, sizeof(NetFragPool) == 0x18);

#ifdef __cplusplus
extern "C" {
#endif
s16 buffer_pool_init(void);
extern LoopbackState network_loopback_state;
extern NetBufferPool network_buffer_pool_state;
extern Ipv6NdState ipv6_neighbor_discovery_state;
extern NetFragPool packet_fragment_pool_state;
s16 alloc_conn_slot(s16 h, u16 type, s16 addr_len, u8 *addr);
s32 clear_conn_slot(s16 i);
s16 fill_reply_buffer(s16 h, u8 *p);
s16 get_slot_offset_or_default(s16 idx);
Ipv6Iface *get_valid_entry(s16 iface);
s32 reset_net_value(void);
s32 reset_other_connection_lists(NetFragPacket *self);
s32 release_packet_fragments(NetPacket *a);
void tick_entry_timers(void);
void update_timeout_entries(void);
void NetIPv6ApplyNeighborDiscoveryDefaults(Ipv6NdState *nd);
s16 NetIPv6IsReachable(u8 *dst, u8 *src);
s16 NetIPv6GetLinkLocalAddress(void *out, s16 idx);
s16 NetIPv6InterfaceNeedsResolution(s16 i);
s16 NetIPv6IsLoopbackInterface(s16 i);
s16 NetIPv6IsLoopback(u8 *address);
s16 NetIPv6IsUnspecified(u8 *bytes);
s16 NetIPv6CompareAddresses(u8 *a, u8 *b);
s16 register_loopback_handlers(void);
s16 init_loopback(void);
void NetIPv6TickRouters(void);
void NetIPv6TickNeighborCache(void);
void NetIPv6TickNeighborDiscovery(void);
s16 NetIPv6EmitNeighborSolicitation(NetPacket *pkt, u8 *target, NetIPv6SendParameters *params, s16 iface, u8 *lladdr);
s16 NetIPv6SendUnspecifiedSourceNeighborSolicitation(u8 *addr, s16 idx);
s16 NetIPv6OutputToDestination(NetPacket *packet, IPv6Address *destination, s16 iface);
s16 NetIPv6OutputToLinkAddress(NetPacket *packet, u8 *link_address, s16 iface);
s16 ipv6_iface_for_address(void *self);
s16 buffer_pool_free(NetBufferRef *self);
s16 buffer_pool_alloc(NetBufferRef *ref, int size, s16 owner);
s16 NetCompareBitsBackward(u8 *lhs, u8 *rhs, s16 bits);
s16 NetCompareBitPrefix(u8 *a, u8 *b, s16 bits);
s16 NetIPv6GetAddressScopeClass(u8 *a);
s16 NetIPv6AddRoute(u8 *prefix, s16 prefix_len, u8 *gateway, s16 iface, s16 type, s16 origin);
s32 NetIPv6MakeSolicitedNodeMulticastAddress(u8 *dst, u8 *addr);
s32 loopback_shutdown(void);
s32 init_ipv6_all_routers_multicast_address(u8 *address, s8 scope);
u8 init_ipv6_all_nodes_multicast_address(u8 *address, s8 scope);
s16 NetIPv6ParseNeighborSolicitationOptions(NetPacketFragment *self, s32 n, u8 *out, s16 iface);
s16 NetIPv6AnswerNeighborSolicitation(IPv6NeighborSolicitation *ns, u8 *a, u8 *b, s16 iface);
s16 NetIPv6EmitRouterSolicitation(NetPacket *net_packet, NetIPv6SendParameters *addr, s16 id);
s16 NetIPv6GetInterfaceLinkLayerAddress(void *dst, s16 dst_size, s16 id);
s16 NetIPv6SendNeighborAdvertisement(NetPacket *pkt, u8 *address, u8 flags, NetIPv6SendParameters *params, s16 iface);
s16 NetIPv6IsLinkLocal(u8 *address);
s16 loopback_update_multicast(s16 idx, s16 op, u8 *addr);
s16 loopback_update_address(s16 idx, s16 op, u8 *addr);
s32 loopback_get_address(s16 idx, u8 *dst);
s16 loopback_get_address_length(s16 idx);
s16 NetIPv6SelectSourceAddress(u8 *out, u8 *dst, s16 idx);
s16 NetIPv6NeighborOutput(NetPacket *a, u8 *b, NetIPv6SendParameters *c, s16 d);
s16 NetIPv6GetPathMtu(u8 *addr, s16 idx);
s32 NetIPv6HandleRoutingEvent(s16 id, int n, void *pp);
s16 NetIPv6IsValidAddress(void *self, s16 id);
s16 NetIPv6IsTentativeAddress(void *self, s16 id);
s16 NetIPv6IsOwnAddress(void *addr, s16 idx);
s16 NetIPv6IsAnycastAddress(void *self, s16 idx);
s16 NetIPv6IsSolicitedNodeAddress(void *self, s16 id);

s16 NetIPv6IsPreferredAddress(void *addr, s16 idx);
s16 NetIPv6IsOwnLinkLocalAddress(u8 *addr, s16 idx);
s16 bring_down_ipv6_interface(s16 idx);
s16 bring_up_ipv6_interface(u8 *addr, s16 plen, s16 flags, s16 idx, Ipv6EventCallback callback);
s16 copy_ipv6_interface_addresses(s16 id, NetBufferRef *self, s32 len, u8 *out);

#ifdef __cplusplus
}
#endif

#endif
