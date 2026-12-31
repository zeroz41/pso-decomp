/* The network stack's UDP layer (a C library, built with GC/1.2.5n): UDP control blocks (create, bind, connect,
 * close, input, sendto, ephemeral ports). */
#include <avetcp/NetworkRuntime.h>
#include <avetcp/netcfg.h>
#include <avetcp/UdpRuntime.h>
#include "types.h"
#include <avetcp/NetStack.h>
#include <avetcp/BufferRef.h>
#include <avetcp/NetTcpState.h>
#include <avetcp/NetApi.h>

UdpRuntimeState udp_runtime_state;

s32 reset_stack_module(void) {
    term_udp_config(&udp_runtime_state);
    udp_runtime_state.count = 0;
    return 0;
}
s16 init_ucb_entries(void) {
    s16 i;
    UdpControlBlock *e;

    init_udp_control_config(&udp_runtime_state);
    e = udp_runtime_state.entries;
    i = 0;
    while (i < udp_runtime_state.count) {
        e->signature[0] = 'U';
        e->signature[1] = 'C';
        e->signature[2] = 'B';
        e->index = i;
        e->active = 0;
        i++;
        e++;
    }
    udp_runtime_state.ephemeralPort = 0;
    udp_runtime_state.ephemeralPortEnd = 0x7FF;
    udp_runtime_state.ephemeralPortStart = 1024;
    return 0;
}
s32 udp_ctlinput(u16 src_port, u8 code) {
    s16 i;
    UdpControlBlock *e;
    UdpRuntimeState *g = &udp_runtime_state;
    for (i = 0, e = g->entries; i < g->count; i++, e++) {
        if (e->active != 0 && e->localPort == src_port) {
            s16 f = 0;
            if ((u8)(code - 2) <= 1) {
                f = 0x81;
            } else if (code <= 1) {
                f = 0x80;
            }
            if (f != 0) {
                NetDispatchSocketEvent(i, e->eventCallback, 2, f);
            }
            break;
        }
    }
    return 0;
}
static inline void append_fragment(NetPacket *pkt, void *data, s32 len) {
    s32 n = pkt->fragment_count;
    s32 off = pkt->total_bytes;
    pkt->fragments[n].length = len;
    pkt->total_bytes = off + len;
    set_value_and_enable(&pkt->fragments[n].buffer, data);
    pkt->fragment_count++;
}

s16 udp_input(NetPacket *pkt, NetworkAddress *src, NetworkAddress *dst, s16 iface) {
    NetBufferRef header;
    UdpHeader hdr;
    UdpRuntimeState *g;
    s16 i;
    NetPacketFragment *frag;
    UdpControlBlock *e;
    frag = &pkt->fragments[1];
    set_value_and_enable(&header, &hdr);
    netbuf_copy_by_ref(&header, &frag->buffer, 8);
    if (hdr.checksum != 0 && calc_transport_checksum(src, dst, 17, pkt, 0) != 0) {
        return -1;
    }
    g = &udp_runtime_state;
    e = g->entries;
    i = 0;
    while (i < g->count) {
        if (e->active == 0) {
            goto next;
        }
        if (is_addr_unspecified(&e->remoteAddress)) {
            if (e->remoteAddress.family != 0 && e->remoteAddress.family != src->family) {
                goto next;
            }
        } else if (compare_sockaddr(&e->remoteAddress, src) != 0) {
            goto next;
        }
        if (is_addr_unspecified(&e->localAddress)) {
            if (e->localAddress.family != 0 && e->localAddress.family != dst->family) {
                goto next;
            }
        } else if (compare_sockaddr(&e->localAddress, dst) != 0) {
            goto next;
        }
        if (e->remotePort != 0 && e->remotePort != net_to_cpu16(hdr.src_port)) {
            goto next;
        }
        if (e->localPort != net_to_cpu16(hdr.dst_port)) {
            goto next;
        }
        pkt->total_bytes -= 8;
        frag->length -= 8;
        netbuf_ref_advance(&frag->buffer, 8);
        if (udp_deliver(pkt, src, dst, net_to_cpu16(hdr.src_port), e->receiveCallback, i) != 0) {
            return -1;
        }
        return 0;
    next:
        i++;
        e++;
    }
    if (is_multicast_address(dst, iface) == 1) {
        return 0;
    }
    return -2;
}

#ifdef __MWERKS__
s16 AT_UDP_Send(id, pkt, src, dst, port, opt)
s16 id;
NetPacket *pkt;
NetworkAddress *src;
NetworkAddress *dst;
u16 port;
UdpSendOptions *opt;
#else
s16 AT_UDP_Send(s16 id, NetPacket *pkt, NetworkAddress *src, NetworkAddress *dst, u16 port, UdpSendOptions *opt)
#endif
{
    s16 r;
    UdpControlBlock *e;
    if (id < 0 || id >= udp_runtime_state.count) {
        return -4;
    }
    e = udp_runtime_state.entries;
    e += id;
    if (e->active == 0) {
        return -4;
    }
    if (!is_addr_unspecified(&e->remoteAddress)) {
        dst = &e->remoteAddress;
    }
    if (e->localAddress.family != 0) {
        src = &e->localAddress;
    }
    if (src->family != 0 && src->family != dst->family) {
        return -2;
    }
    if (e->remotePort != 0) {
        e->destinationPort = cpu_to_net16(e->remotePort);
    } else {
        e->destinationPort = cpu_to_net16(port);
    }
    if (AT_IP_IsReachable(dst, src) == 0) {
        NetDispatchSocketEvent(id, e->eventCallback, 2, 0x80);
        return -6;
    }
    r = AT_IP_SetSrcFromDst(src, dst);
    if (r < 0) {
        return r;
    }
    e->length = cpu_to_net16(pkt->total_bytes + 8);
    append_fragment(pkt, &e->sourcePort, 8);
    e->checksum = 0;
    e->checksum = calc_transport_checksum(src, dst, 17, pkt, 1);
    return dispatch_by_addr_family(pkt, dst, src, opt->ipv4, &opt->ipv6, 17);
}

s32 NetUdpClose(s16 id) {
    UdpControlBlock* entry;
    if (id < 0 || id >= udp_runtime_state.count) return -4;
    entry = udp_runtime_state.entries;
    entry += id;
    if (!entry->active) return -4;
    NetDispatchSocketEvent(id, entry->eventCallback, 2, 0xFF);
    entry->active = 0;
    return 0;
}
s16 NetUdpConnect(s16 id, NetworkAddress* remoteAddress, s32 port, NetSocketEventCallback eventCallback, NetUdpReceiveCallback receiveCallback) {
    UdpControlBlock* entry;
    if (id < 0 || id >= udp_runtime_state.count) return -4;
    entry = udp_runtime_state.entries;
    entry += id;
    if (!entry->active) return -4;
    if (entry->receiveCallback != 0) return -4;
    if (remoteAddress->family != 0) {
        NetMemcpy(&entry->remoteAddress, remoteAddress, sizeof(NetworkAddress));
    } else {
        NetMemset(&entry->remoteAddress, 0, sizeof(NetworkAddress));
    }
    entry->remotePort = port;
    entry->destinationPort = cpu_to_net16(port);
    entry->eventCallback = eventCallback;
    entry->receiveCallback = receiveCallback;
    return 0;
}

s16 NetUdpBind(s16 id, NetworkAddress* localAddress, s32 port) {
    UdpControlBlock* entry;
    if (id < 0 || id >= udp_runtime_state.count) return -4;
    if (localAddress != NULL && NetValidateLocalAddress(localAddress) < 0) return -4;
    entry = &udp_runtime_state.entries[id];
    if (!entry->active) return -4;
    if ((u16)port != 0) {
        s16 index = 0;
        UdpControlBlock* other = udp_runtime_state.entries;
        for (; index < udp_runtime_state.count; index++, other++) {
            if (other->active && other->localPort == (u16)port) return -3;
        }
    }
    /* Dereferences localAddress even when it is NULL. */
    if (localAddress->family != 0) {
        NetMemcpy(&entry->localAddress, localAddress, sizeof(NetworkAddress));
    } else {
        NetMemset(&entry->localAddress, 0, sizeof(NetworkAddress));
    }
        if ((u16)(s16)port != 0) {
        entry->localPort = port;
    } else {
        entry->localPort = NetUdpAllocateEphemeralPort();
    }
    entry->sourcePort = cpu_to_net16(entry->localPort);
    return 0;
}

s16 NetUdpCreate(void) {
    s16 index = 0;
    UdpControlBlock* entry = udp_runtime_state.entries;
    for (; index < udp_runtime_state.count; index++, entry++) {
        if (!entry->active) {
            entry->signature[0] = 'U';
            entry->signature[1] = 'C';
            entry->signature[2] = 'B';
            entry->index = index;
            entry->active = 1;
            entry->sourcePort = 0;
            entry->destinationPort = 0;
            entry->length = 0;
            entry->checksum = 0;
            entry->localPort = 0;
            entry->remotePort = 0;
            NetMemset(&entry->remoteAddress, 0, sizeof(NetworkAddress));
            NetMemset(&entry->localAddress, 0, sizeof(NetworkAddress));
            entry->receiveCallback = 0;
            entry->eventCallback = 0;
            return index;
        }
    }
    return -0x104;
}

static inline s16 IsUdpPortInUse(u16 port) {
    s16 index = 0;
    UdpControlBlock* entry = udp_runtime_state.entries;
    for (; index < udp_runtime_state.count; index++, entry++) {
        if (entry->active == 1 && port == entry->localPort) return 1;
    }
    return 0;
}

u16 NetUdpAllocateEphemeralPort(void) {
    if (!udp_runtime_state.ephemeralPort) {
        s32 tick;
        NetStoreTick(&tick);
        udp_runtime_state.ephemeralPort = udp_runtime_state.ephemeralPortStart;
        udp_runtime_state.ephemeralPort |= tick & 0x3FF;
    } else if (udp_runtime_state.ephemeralPort < udp_runtime_state.ephemeralPortEnd) {
        udp_runtime_state.ephemeralPort++;
    } else {
        udp_runtime_state.ephemeralPort = udp_runtime_state.ephemeralPortStart;
    }
    while (IsUdpPortInUse(udp_runtime_state.ephemeralPort)) {
        if (udp_runtime_state.ephemeralPort < udp_runtime_state.ephemeralPortEnd) {
            udp_runtime_state.ephemeralPort++;
        } else {
            udp_runtime_state.ephemeralPort = udp_runtime_state.ephemeralPortStart;
        }
    }
    return udp_runtime_state.ephemeralPort;
}
