#ifndef AVETCP_NETCFG_H
#define AVETCP_NETCFG_H
/* The network stack's configuration (NetConfig.c). The stack is a C library built with
 * GC/1.2.5n, separate from the game's C++: each function here fills one of its configuration records with
 * counts, sizes and static buffers. Record and field names are ours (no symbols survive). */
#include "types.h"
#include <stddef.h>
#include <avetcp/NetworkTransport.h>

#ifdef __cplusplus
extern "C" {
#endif

struct DnsResolverState;
struct UdpRuntimeState;
struct Ipv4ProtocolState;
struct TcpState;

struct NetPacket;

/* A driver's output function: sends pkt on channel handle (mode 0 to the link address addr).  call_handler_by_index
   passes the handle as the s32 its callers hold (find_or_add_peer_entry), so this slot takes it as s32. */
typedef s16 (*NetLinkOutputFn)(s32 handle, s16 mode, u8 *addr, struct NetPacket *pkt);

/* A link-layer driver: the 11 functions a link registers with register_link_handler: loopback
   (register_loopback_handlers, always entry 0), PPP (ppp_link_init) and Ethernet (init_net_sockets).  Each function
   is called by one dispatcher in NetHandlerTable.c (named after the slot); get_lladdr_len..multicast_ctl only when
   the link's flags & 4.  A channel handle is the s16 that open returns. */
typedef struct NetLinkDriver {
    s16 (*get_interface_id)(s16 link, u8 *dst);                      /* 0x00: link_get_interface_id */
    s16 (*open)(s16 link, u16 type, s16 addr_len, u8 *addr);         /* 0x04: link_attach_protocol; opens a channel
                                                                         for an EtherType */
    s32 (*close)(s16 handle);                                        /* 0x08: call_entry_callback; frees the channel */
    s16 (*get_mtu)(s16 handle);                                      /* 0x0C: invoke_socket_callback; Ethernet 1500 */
    s16 (*get_lladdr_len)(s16 handle);                               /* 0x10: link_get_address_length; Ethernet 6 */
    s32 (*get_lladdr)(s16 handle, u8 *dst);                          /* 0x14: link_get_address; copies the MAC */
    s16 (*alias_ctl)(s16 handle, s16 op, u8 *addr);                  /* 0x18: link_update_address; 1 adds, 2 removes
                                                                         an ARP alias */
    s16 (*multicast_ctl)(s16 handle, s16 op, u8 *addr);              /* 0x1C: link_update_multicast; 1 joins, 2 leaves
                                                                         a multicast group */
    s32 (*release_frame)(s16 handle, u8 *frame);                     /* 0x20: dispatch_handler_by_id, link_input;
                                                                         frees a received frame */
    s16 (*forward)(s16 handle, u8 *addr, struct NetPacket *pkt);     /* 0x24: dispatch_handler_by_index; sends an IPv4
                                                                         packet to a unicast next hop */
    NetLinkOutputFn output;                                          /* 0x28: call_handler_by_index */
} NetLinkDriver;
LAYOUT_ASSERT(NetLinkDriver_size_check, sizeof(NetLinkDriver) == 0x2C);

/* A registered link: its driver and the kind it was registered as. */
typedef struct LobbyHandler {
    s16 active;
    s16 flags;            /* 0x02: as registered: 1 loopback, 2 PPP, 0x7C Ethernet */
    NetLinkDriver driver; /* 0x04 */
} LobbyHandler;
LAYOUT_ASSERT(LobbyHandler_size_check, sizeof(LobbyHandler) == 0x30);

typedef struct LobbyHandlerTable {
    s16 count;
    LobbyHandler *list;
} LobbyHandlerTable;
LAYOUT_ASSERT(LobbyHandlerTable_size_check, sizeof(LobbyHandlerTable) == 8);
LAYOUT_ASSERT(LobbyHandlerTable_list_offset, offsetof(LobbyHandlerTable, list) == 4);


void term_dns_config(struct DnsResolverState *cfg);
void init_net_config(struct DnsResolverState *cfg);
void term_tcp_config(struct TcpState *cfg);
void init_params(struct TcpState *cfg);
void term_udp_config(struct UdpRuntimeState *cfg);
void init_udp_control_config(struct UdpRuntimeState *cfg);
struct Ipv6ProtocolState;
void term_ipv6_config(struct Ipv6ProtocolState *cfg);
void init_ipv6_interface_config(struct Ipv6ProtocolState *cfg);
struct Ipv6State;
void term_ipv6_routing_config(struct Ipv6State *cfg);
void init_udp_socket_config(struct Ipv6State *cfg);
struct Ipv6NdState;
void term_ipv6_nd_config(struct Ipv6NdState *cfg);
void init_buffer_descriptor_b(struct Ipv6NdState *cfg);
void term_ipv4_config(struct Ipv4ProtocolState *cfg);
void init_ipv4_raw_socket_config(struct Ipv4ProtocolState *cfg);
struct Ipv4RoutingState;
void term_ipv4_routing_config(struct Ipv4RoutingState *cfg);
void init_buffer_descriptor_a(struct Ipv4RoutingState *cfg);
struct NetFragPool;
void term_fragment_config(struct NetFragPool *cfg);
void init_fragment_pool_config(struct NetFragPool *cfg);
struct NetBufferPool;
void term_buffer_pool_config(struct NetBufferPool *cfg);
void init_buffer_desc_a(struct NetBufferPool *cfg);
struct NetPacketPool;
void term_packet_pool_config(struct NetPacketPool *cfg);
void init_packet_pool_config(struct NetPacketPool *cfg);
struct ArpState;
void term_arp_config(struct ArpState *cfg);
void init_net_buffer_config(struct ArpState *cfg);
void term_handler_table_config(LobbyHandlerTable *cfg);
void init_handler_table_config(LobbyHandlerTable *cfg);
struct EthernetState;
void term_dix_config(struct EthernetState *cfg);
void init_net_func_table(struct EthernetState *cfg);
struct LoopbackState;
void term_loopback_config(struct LoopbackState *cfg);
void init_net_recv_desc(struct LoopbackState *cfg);
u8 *layout_buffers(NetTransportParams *h, u8 *p, u8 *end);
s32 calc_work_area_size(NetTransportParams *h);
void free_buffer_slot(void *buffer);
u8 *alloc_buffer_slot(s32 size);

#ifdef __cplusplus
}
#endif

#endif
