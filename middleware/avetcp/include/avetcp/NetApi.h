#ifndef AVETCP_NETAPI_H
#define AVETCP_NETAPI_H

#include <avetcp/TcpSendQueue.h>
#include <avetcp/NetworkReceiveCallback.h>
#include <avetcp/NetworkTimer.h>
#include <avetcp/IPv6Send.h>

/* NetApi.c: stack start-up and shutdown. */
#ifdef __cplusplus
extern "C" {
#endif

/* An interface address: what if_get writes, one record per address, and what if_config brings an interface up
   with. */
typedef struct IfAddrRecord {
    s32 family; /* 4: IPv4 (AT_IP4_IfUp), 6: IPv6 (bring_up_ipv6_interface) */
    union {
        struct {
            u32 addr;
            u32 mask;
            u32 broadcast;
        } ipv4;
        struct {
            u8 addr[16];
            s16 prefix_len;
            s16 flags;
            Ipv6EventCallback callback;
        } ipv6;
    };
} IfAddrRecord;
LAYOUT_ASSERT(IfAddrRecord_size, sizeof(IfAddrRecord) == 0x1C);

/* tcp_connect's IP options (AVE-TCP at_ip_option): the family must match the address's; NULL or family 0
   selects all zeroes. */
typedef struct NetIp4Option {
    u8 ttl;
    u8 tos;
    u8 df_flag;
} NetIp4Option;

typedef union NetIpOptions {
    NetIp4Option ip4;
    NetIPv6SendOptions ip6;
} NetIpOptions;

typedef struct NetIpOption {
    u32 family;
    NetIpOptions opts;
} NetIpOption;
LAYOUT_ASSERT(NetIpOption_opts_offset, offsetof(NetIpOption, opts) == 4);
LAYOUT_ASSERT(NetIpOption_size, sizeof(NetIpOption) == 0x10);

struct send_buffs;
struct NetworkAddress;

s16 if_config(s16 iface, IfAddrRecord *req);
s16 tcp_connect(s32 nh, struct NetworkAddress *addr, u16 port, NetIpOption *opt);

s32 raw_socket_deliver(struct NetPacket *pkt, u8 *src, u8 *dst, NetworkReceiveCallback cb, s16 index);
s32 raw_socket_deliver_ipv4(struct NetPacket *pkt, u32 src, u32 dst, NetworkReceiveCallback cb, s16 index);
s16 avetcp_init(void);
s16 tcp_receive(s32 handle, TcpCompletion callback, s32 length, void *buffer);
s32 avetcp_term(void);
s16 invoke_routing_event_callback(s16 iface, s32 event, void *data, Ipv6EventCallback fn);
/* Complete a TCB's pending operation: wake the waiting thread or run its callback. */
s32 set_slot_state_and_resume(s16 idx, TcpCompletion cb, s16 state);
s32 set_thread_state_and_resume(s32 idx, TcpCompletion cb, s16 state);
s32 complete_request_callback(s16 handle, TcpSendCallback cb, s16 code, const TcpSendRequest *request);
s32 unlock_at_sem(void);
s32 lock_at_sem(void);
s16 set_at_timer(NetTimerCallback callback, s32 interval);
s32 reset_at_timer(NetTimerCallback timer);
s32 udp_close(s32 nh);
s16 if_down(s16 idx, s32 op);
s32 route4_del(u32 dst, u32 mask, u32 gateway);
s32 route4_add(u32 dst, u32 mask, u32 gateway);
s16 tcp_get_opt(s16 nh, s16 type, u32 *opt);
s32 tcp_delete(s32 nh);
s32 tcp_abort(s32 nh);
s32 tcp_bind(s32 nh, struct NetworkAddress *addr, u16 port);
s16 tcp_create(void);
s16 tcp_send(s32 nh, TcpCompletion notify, char bufnum, struct send_buffs *sb);
s32 tcp_stat(s32 nh, s16 *stat, s16 *backlog, u32 *sendwin, u32 *recvwin);
s16 if_get(s16 iface, IfAddrRecord *records, s32 len, void *link_addr);
#ifdef __cplusplus
}
#endif

#endif
