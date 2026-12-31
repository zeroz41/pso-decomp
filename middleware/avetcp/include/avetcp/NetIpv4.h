#ifndef AVETCP_NETIPV4_H
#define AVETCP_NETIPV4_H
/* IPv4 routing (ipv4_address_routing_state, PppFraming.c): the routing table, the interfaces and
 * their extra addresses. init_buffer_descriptor_a sets the counts and the arrays. */
#include <avetcp/NetByteOrder.h>
#include "types.h"
#include <avetcp/BufferRef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Another address of an interface (from Ipv4RoutingState.alias_pool). */
typedef struct Ipv4Alias Ipv4Alias;
struct Ipv4Alias {
    s16 state;                  /* as Ipv4Iface.state; cleared when the alias is dropped */
    u8 pad2[2];
    u32 addr;
    u32 broadcast;
    u32 network;
    u32 mask;
    Ipv4Alias *next;
};
LAYOUT_ASSERT(Ipv4Alias_size_check, sizeof(Ipv4Alias) == 0x18);
/* An interface IPv4 runs on (AT_IP4_IfUp brings it up, bring_down_ipv4_interface down). */
typedef struct Ipv4Iface {
    s16 state;                  /* 1 = up */
    s16 handle;                 /* 0x02: the link's IPv4 socket (EtherType 0x800) */
    s16 mtu;                    /* 0x04 */
    u8 pad6[2];
    u32 addr;
    u32 broadcast;
    u32 network;
    u32 mask;
    Ipv4Alias *aliases;
} Ipv4Iface;
LAYOUT_ASSERT(Ipv4Iface_size_check, sizeof(Ipv4Iface) == 0x1C);
/* A routing table entry. */
typedef struct Ipv4Route {
    u16 flags;
    s16 iface;
    u32 dst;
    u32 mask;
    u32 gateway;
    s16 origin;                 /* 0 for an interface's own routes, 1 for route4_add and route4_redirect */
    s16 type;
} Ipv4Route;
LAYOUT_ASSERT(Ipv4Route_size_check, sizeof(Ipv4Route) == 0x14);
typedef struct Ipv4RoutingState {
    s16 nroutes;
    s16 nifaces;
    s16 max_aliases;
    s16 min_mtu;                /* 0x06: an interface with a smaller MTU is refused */
    Ipv4Route *routes;
    Ipv4Iface *ifaces;
    Ipv4Alias *alias_pool;
    u8 pad14[4];
} Ipv4RoutingState;
LAYOUT_ASSERT(Ipv4RoutingState_size_check, sizeof(Ipv4RoutingState) == 0x18);
extern Ipv4RoutingState ipv4_address_routing_state;
/* Deletes the route to dst through gateway whose type has bit 0 equal to bit 0 of flag. */
s32 ipv4_route_delete(u32 dst, u32 mask, u32 gateway, s32 flag);

/* CodeWarrior: the K&R definition takes promoted ints and narrows them on entry; elsewhere this prototype
 * narrows them at the call. */
#ifdef __MWERKS__
s16 NetIPv4AddRoute(u32 dst, u32 mask, u32 gateway, int origin, int type, int flags);
#else
s16 NetIPv4AddRoute(u32 dst, u32 mask, u32 gateway, s16 origin, u8 type, u16 flags);
#endif

net16 calc_pseudo_header_checksum(s32 src, s32 dst, s8 proto, NetPacket *pkt, s16 flag);
s16 bring_down_ipv4_interface(s16 id);
s16 AT_IP4_IfUp(u32 addr, u32 mask, u32 broadcast, s16 idx);
s16 copy_ipv4_interface_addresses(s16 idx, NetBufferRef *out, s32 len, void *buf);

#ifdef __cplusplus
}
#endif

#endif
