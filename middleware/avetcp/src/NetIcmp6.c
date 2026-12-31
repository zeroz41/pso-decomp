#include "types.h"
#include <avetcp/BufferRef.h>
#include <avetcp/IPv6.h>
#include <avetcp/IPv6Send.h>
#include <avetcp/NetStackTypes.h>
#include <avetcp/NetworkRuntime.h>
#include <avetcp/NetStack.h>
#include <avetcp/NetIpv6Route.h>
#include <avetcp/UdpRuntime.h>
#include <avetcp/NetIPv6NeighborDiscovery.h>

/* Defined K&R with an s16 mtu (NetIpv6Route.c). */
s16 icmp6_send_echo_reply(u8 type, u8 code, IPv6Address *src, IPv6Address *dst, NetPacket *pkt, s16 idx);
typedef struct Icmp6ErrorInfo {
    u8 type;
    u8 code;
    u16 checksum;
    u32 pointer;
} Icmp6ErrorInfo;
LAYOUT_ASSERT(Icmp6ErrorInfo_size_check, sizeof(Icmp6ErrorInfo) == 8);
s16 NetIPv6HandleIcmpMessage(NetPacket *pkt, IPv6Address *src, IPv6Address *dst, u8 hop_limit, s16 iface) {
    NetBufferRef ref;
    Ipv6Header ip;
    Icmp6ErrorInfo icmp;
    UdpHeader udp;
    NetPacketFragment *from;
    NetBufferRef *buf;
    s32 mtu;
    s16 r;
    u32 i;
    NetPacketFragment *body;
    NetPacket *reply;

    if (calc_ipv6_pseudo_header_checksum(src, dst, IPV6_NH_ICMPV6, pkt, 0)) {
        return -1;
    }
    body = &pkt->fragments[1];
    set_value_and_enable(&ref, &icmp);
    netbuf_copy_by_ref(&ref, &body->buffer, 8);
    switch (icmp.type) {
    case 128:
        reply = alloc_free_entry();
        if (reply == NULL) {
            return -0x101;
        }
        reply->fragment_count = pkt->fragment_count - 1;
        reply->total_bytes = pkt->total_bytes - pkt->fragments[0].length;
        from = &pkt->fragments[pkt->fragment_count] - 1;
        for (i = 0; i < reply->fragment_count; i++) {
            reply->fragments[i].length = from->length;
            buf = &from->buffer;
            from--;
            NetMemcpy(&reply->fragments[i].buffer, buf, sizeof(NetBufferRef));
        }
        r = icmp6_send_echo_reply(129, 0, dst, src, reply, iface);
        release_entry(reply);
        return r;
    case 1:
        netbuf_ref_advance(&body->buffer, 8);
        set_value_and_enable(&ref, &ip);
        netbuf_copy_by_ref(&ref, &body->buffer, sizeof(ip));
        netbuf_ref_advance(&body->buffer, sizeof(ip));
        switch (ip.next_header) {
        case 17:
            set_value_and_enable(&ref, &udp);
            netbuf_copy_by_ref(&ref, &body->buffer, sizeof(udp));
            udp_ctlinput(udp.src_port, icmp.code);
            break;
        case 6:
            break;
        }
        return 0;
    case 2:
        mtu = icmp.pointer;
        if (mtu > 0 && mtu < 0x8000) {
            netbuf_ref_advance(&body->buffer, 8);
            set_value_and_enable(&ref, &ip);
            netbuf_copy_by_ref(&ref, &body->buffer, sizeof(ip));
            NetIPv6UpdatePathMtu(&ip.dst, mtu);
        }
        return 0;
    case 133:
        if (hop_limit != 255) {
            return -1;
        }
        switch (icmp.code) {
        case 0:
            r = NetIPv6HandleRouterSolicitation(pkt, src->bytes, dst->bytes, iface);
            if (r < 0) {
                return r;
            }
            break;
        }
        return 0;
    case 134:
        if (hop_limit != 255) {
            return -1;
        }
        switch (icmp.code) {
        case 0:
            r = NetIPv6HandleRouterAdvertisement(pkt, src->bytes, dst->bytes, iface);
            if (r < 0) {
                return r;
            }
            break;
        }
        return 0;
    case 135:
        if (hop_limit != 255) {
            return -1;
        }
        switch (icmp.code) {
        case 0:
            r = NetIPv6HandleNeighborSolicitation(pkt, src->bytes, dst->bytes, iface);
            if (r < 0) {
                return r;
            }
            break;
        }
        return 0;
    case 136:
        if (hop_limit != 255) {
            return -1;
        }
        switch (icmp.code) {
        case 0:
            r = NetIPv6HandleNeighborAdvertisement(pkt, src->bytes, dst->bytes, iface);
            if (r < 0) {
                return r;
            }
            break;
        }
        return 0;
    case 137:
        if (hop_limit != 255) {
            return -1;
        }
        switch (icmp.code) {
        case 0:
            r = NetIPv6HandleRedirect(pkt, src->bytes, dst->bytes, iface);
            if (r < 0) {
                return r;
            }
            break;
        }
        return 0;
    case 3:
    case 4:
    case 129:
        break;
    default:
        return 0;
    }
    return 0;
}

s16 icmp6_send_error(NetIcmpv6Header *msg, Ipv6Header *ip, s16 len, s16 iface) {
    IPv6Address buf;
    IPv6Address *p;
    NetPacket *pkt;
    s16 r;
    s16 t;
    s16 d;
    s32 excess;

    if (NetIPv6IsUnspecified(ip->src.bytes) ||
        NetIPv6IsMulticast(ip->src.bytes) ||
        NetIPv6IsAnycastAddress(ip->src.bytes, iface)) {
        return -1;
    }
    if (NetIPv6IsMulticast(ip->dst.bytes)) {
        switch (msg->type) {
        case 2:
        case 4:
            break;
        default:
            return -1;
        }
        t = NetIPv6SelectSourceAddress(buf.bytes, ip->src.bytes, iface);
        if (t < 0) {
            return t;
        }
    } else {
        NetMemcpy(&buf, &ip->dst, sizeof(buf));
    }
    p = &ip->src;
    pkt = alloc_free_entry();
    if (pkt == NULL) {
        return -1;
    }
    pkt->fragment_count = 0;
    pkt->total_bytes = len;
    pkt->fragments[pkt->fragment_count].length = len;
    set_value_and_enable(&pkt->fragments[pkt->fragment_count].buffer, ip);
    pkt->fragment_count += 1;
    pkt->total_bytes += 8;
    pkt->fragments[pkt->fragment_count].length = 8;
    set_value_and_enable(&pkt->fragments[pkt->fragment_count].buffer, msg);
    pkt->fragment_count += 1;
    if (pkt->total_bytes + 40 > 1280) {
        d = excess = pkt->total_bytes - 1240;
        if (d > pkt->fragments[0].length) {
            return -1;
        }
        pkt->total_bytes -= d;
        pkt->fragments[0].length -= d;
    }
    msg->checksum = 0;
    msg->checksum = calc_ipv6_pseudo_header_checksum(&buf, p, IPV6_NH_ICMPV6, pkt, 1);
    r = ipv6_output(pkt, p->bytes, buf.bytes, 0, IPV6_NH_ICMPV6);
    release_entry(pkt);
    return r;
}

typedef struct Icmp6MessageHeader {
    u8 type;
    u8 code;
    u16 checksum;
} Icmp6MessageHeader;
LAYOUT_ASSERT(Icmp6MessageHeader_size_check, sizeof(Icmp6MessageHeader) == 4);
s16 icmp6_send_echo_reply(u8 type, u8 code, IPv6Address *src, IPv6Address *dst, NetPacket *pkt, s16 idx) {
    Icmp6MessageHeader hdr;
    s16 r;

    if (NetIPv6IsMulticast(src->bytes) || NetIPv6IsUnspecified(src->bytes)) {
        r = NetIPv6SelectSourceAddress(src->bytes, dst->bytes, idx);
        if (r < 0) {
            return r;
        }
    }
    switch (type) {
    case 129:
        netbuf_ref_advance(&pkt->fragments[pkt->fragment_count - 1].buffer, sizeof(hdr));
        pkt->fragments[pkt->fragment_count - 1].length -= sizeof(hdr);
        pkt->fragments[pkt->fragment_count].length = sizeof(hdr);
        set_value_and_enable(&pkt->fragments[pkt->fragment_count].buffer, &hdr);
        pkt->fragment_count++;
        break;
    default:
        return -1;
    }
    hdr.type = type;
    hdr.code = code;
    hdr.checksum = 0;
    hdr.checksum = calc_ipv6_pseudo_header_checksum(src, dst, IPV6_NH_ICMPV6, pkt, 1);
    if (ipv6_output(pkt, dst->bytes, src->bytes, NULL, IPV6_NH_ICMPV6)) {
        return -1;
    }
    return 0;
}
