#include <avetcp/UdpRuntime.h>
#include <avetcp/SocketEvents.h>
#include <avetcp/NetworkDispatch.h>
#include <avetcp/NetworkRuntime.h>
#include <avetcp/PppVj.h>
#include <avetcp/NetStack.h>
#include <avetcp/NetTcpState.h>
#include <avetcp/PppChap.h>
#include <avetcp/NetworkPacketPool.h>
#include <avetcp/netcfg.h>
#include <avetcp/BufferRef.h>
#include <avetcp/IPv6.h>

#include "types.h"
#include <avetcp/NetworkTransport.h>
#include <avetcp/PppApi.h>
#include <avetcp/Ppp.h>
#include <avetcp/NetIpv6Route.h>
#include <avetcp/NetApi.h>
/* The object header the stack's records share (laid out like TObject's fields). */
net16 calc_pseudo_header_checksum(s32 src, s32 dst, s8 proto, NetPacket *pkt, s16 flag);

#include <stddef.h>


#include <avetcp/IPv6Send.h>
#include <avetcp/NetStackTypes.h>
#include <avetcp/NetIpv4.h>

extern Ipv4ProtocolState ipv4_protocol_state;


s32 ipv4_term(void) {
    release_slot_by_id(0x800);
    term_ipv4_config(&ipv4_protocol_state);
    ipv4_protocol_state.nsockets = 0;
    return 0;
}

s16 ipv4_input(u8 *ip, s16 len, s16 iface, s16 handle);
s16 init_ipv4_interfaces(void) {
    s16 i;
    Ipv4RawSocket *e;
    Ipv4ProtocolState *g = &ipv4_protocol_state;

    init_ipv4_raw_socket_config(g);
    e = g->sockets;
    for (i = 0; i < g->nsockets; i++) {
        e->tag[0] = 'I';
        e->tag[1] = 'P';
        e->tag[2] = '4';
        e->index = i;
        e->state = 0;
        e++;
    }
    g->id = 1;
    register_protocol_handler(0x800, ipv4_input);
    return 0;
}

static inline net16 ip_header_checksum(void *p, s16 n)
{
  u32 s = ones_complement_sum(p, n);
  s = (s >> 16) + (s & 0xFFFF);
  s += s >> 16;
  return ~s;
}

#pragma push
#pragma opt_propagation off

s16 ipv4_input(u8 *ip, s16 len, s16 iface, s16 handle)
{
  u16 total_len;
  u16 hlen;
  NetPacket *pkt;
  u16 frag_off;
  s16 i;
  IPv4Header *h;
  s16 data_len;
  s16 reassembled;
  Ipv4RawSocket *sock;
  s16 found;
  NetworkAddress src;
  NetworkAddress dst;
  Icmp4Header err;
  u8 *dp;
  s16 r;
  u8 *data;
  u8 more_frags;
  s16 z;
  found = 0;
  if (len < 5)
  {
    return -1;
  }
  if (get_active_entry_by_index(iface) == 0)
  {
    return -1;
  }
  h = (IPv4Header *) ip;
  src.family = 4;
  NetMemcpy(&src.ipv4, &h->src, 4);
  dst.family = 4;
  NetMemcpy(&dst.ipv4, &h->dst, 4);
  hlen = (h->ver_ihl & 0xF) * 4;
  total_len = net_to_cpu16(h->len);
  data_len = total_len - hlen;
  if (hlen < 20)
  {
    return -1;
  }
  if ((h->ver_ihl >> 4) != 4)
  {
    return -1;
  }
  if (ip_header_checksum(h, (s16) (hlen >> 1)) != 0)
  {
    return -1;
  }
  if (total_len < hlen)
  {
    return -1;
  }
  if (iface != 0)
  {
    i = ipv4_iface_for_address(dst.ipv4);
    if (i < 0)
    {
      if (!NetIPv4IsBroadcast(dst.ipv4, iface))
      {
        if (NetIPv4IsInterfaceUp(iface))
        {
          if (AT_IP4_Forward(dst.ipv4, src.ipv4, ip, len, iface) < 0)
          {
            return -1;
          }
          return -1;
        }
      }
    }
  }
  frag_off = net_to_cpu16(h->frag);
  if (frag_off & (~0x4000))
  {
    if (frag_off & 0x2000)
    {
      more_frags = 1;
    }
    else
    {
      more_frags = 0;
    }
    frag_off = frag_off & 0x1FFF;
    pkt = fragment_input(ip, hlen, data_len, h->ttl, net_to_cpu16(h->id), &src, frag_off, more_frags, iface);
    if (pkt == 0)
    {
      return 0;
    }
    reassembled = 1;
  }
  else
  {
    pkt = alloc_free_entry();
    if (pkt == 0)
    {
      return -0x101;
    }
    pkt->fragment_count = 0;
    pkt->total_bytes = total_len;
    pkt->fragments[pkt->fragment_count].length = hlen;
    set_value_and_enable(&pkt->fragments[pkt->fragment_count].buffer, ip);
    pkt->fragment_count++;
    pkt->fragments[pkt->fragment_count].length = data_len;
    set_value_and_enable(&pkt->fragments[pkt->fragment_count].buffer, ip + hlen);
    pkt->fragment_count++;
    reassembled = 0;
  }
  switch (h->proto)
  {
    case 1:
      found = 1;
      if (icmp_input(pkt, src.ipv4, dst.ipv4) < 0)
      {
        if (reassembled == 1)
        {
          release_packet_fragments(pkt);
        }
        release_entry(pkt);
        return -1;
      }
      if (reassembled == 1)
      {
        release_packet_fragments(pkt);
      }
      release_entry(pkt);
      break;

    case 6:
      found = 1;
      if (tcp_input(pkt, &src, &dst) < 0)
      {
        if (reassembled == 1)
        {
          release_packet_fragments(pkt);
        }
        release_entry(pkt);
        return -1;
      }
      if (reassembled == 1)
      {
        release_packet_fragments(pkt);
      }
      release_entry(pkt);
      return 0;

    case 17:
      found = 1;
      r = udp_input(pkt, &src, &dst, iface);
      if (r < 0)
      {
        switch (r)
        {
          case -2:
            err.type = 3;
            err.code = 3;
            err.unused = 0;
            r = icmp_send_error(&err, h, len, iface);
            if (reassembled == 1)
            {
              release_packet_fragments(pkt);
            }
            release_entry(pkt);
            return r;

          default:
            if (reassembled == 1)
            {
              release_packet_fragments(pkt);
            }
            release_entry(pkt);
            return -1;
        }
      }
      if (reassembled == 1)
      {
        release_packet_fragments(pkt);
      }
      release_entry(pkt);
      return 0;

    default:
      found = 0;
      break;
  }

  sock = ipv4_protocol_state.sockets;
  for (i = 0; i < ipv4_protocol_state.nsockets; i++)
  {
    if (sock->state == 1)
    {
      if ((sock->addr == 0) || (sock->addr == src.ipv4))
      {
        if (sock->proto == h->proto)
        {
          if (sock->callback != 0)
          {
            raw_socket_deliver_ipv4(pkt, src.ipv4, dst.ipv4, sock->callback, i);
            found = 1;
          }
        }
      }
    }
    sock++;
  }

  if (found == 1)
  {
    if (reassembled == 1)
    {
      release_packet_fragments(pkt);
    }
    release_entry(pkt);
    return 0;
  }
  err.type = 3;
  err.code = 2;
  err.unused = 0;
  icmp_send_error(&err, (IPv4Header *)ip, len, iface);
  if (reassembled == 1)
  {
    release_packet_fragments(pkt);
  }
  release_entry(pkt);
  return -1;
}
#pragma pop

s16 AT_IP4_Forward(u32 dst, u32 src, u8 *pkt, s16 len, s16 iface)
{
  net16 frag;
  u8 df;
  u8 ttl;
  u16 cksum;
  u8 *opt;
  s16 optlen;
  Ipv4Route *rt;
  u8 hlen = pkt[0];
  s16 frag_off;
  s16 mtu;
  s16 ifidx;
  u32 target;
  NetPacket *rec;
  u16 flags;
  s16 max_units;
  s16 nunits;
  s16 rem;
  u8 *ip;
  s16 tail;
  u8 *payload;
  s16 r;
  s16 frag_word;
  s16 len_word;
  s16 first;
  hlen = (hlen & 0xF) * 4;
  if (hlen == 20)
  {
    opt = 0;
    optlen = 0;
    len -= 20;
  }
  else
  {
    opt = pkt + 20;
    optlen = hlen - 20;
    len -= hlen;
  }
  if (len <= 0)
  {
    return -1;
  }
  NetMemcpy(&frag, pkt + 6, 2);
  flags = net_to_cpu16(frag) & (~0x1FFF);
  df = net_to_cpu16(frag) & 0x4000;
  frag_off = (u8) (net_to_cpu16(frag) & 0x1FFF);
  frag &= cpu_to_net16(~0x1FFF);
  ttl = pkt[8];
  ttl -= 1;
  if (ttl < 1)
  {
    return -1;
  }
  pkt[8] = ttl;
  if ((rt = AT_IP4_RouteSearch(dst, src)) == 0)
  {
    return -6;
  }
  ifidx = rt->iface;
  if ((rt->type) == 1)
  {
    target = dst;
  }
  else
  {
    target = rt->gateway;
  }
  mtu = get_ipv4_interface_mtu(ifidx);
  if (mtu < 0)
  {
    return mtu;
  }
  if (mtu < (hlen + len))
  {
    if (df)
    {
      return -1;
    }
    rec = alloc_free_entry();
    if (rec == 0)
    {
      return -0x101;
    }
    ip = pkt;
    payload = ip + hlen;
    first = 1;
    rem = len;
    max_units = (mtu - hlen) / 8;
    do
    {
      if (mtu > (rem + hlen))
      {
        mtu = rem;
        tail = mtu % 8;
        frag = cpu_to_net16(flags);
        nunits = rem / 8;
      }
      else
      {
        tail = 0;
        nunits = max_units;
        frag |= cpu_to_net16(0x2000);
      }
      frag_word = cpu_to_net16(frag_off);
      frag_word |= frag;
      NetMemcpy(ip + 6, &frag_word, 2);
      len_word = cpu_to_net16(tail + (nunits * 8) + hlen);
      NetMemcpy(ip + 2, &len_word, 2);
      NetMemset(ip + 10, 0, 2);
      cksum = ip_header_checksum(ip, hlen / 2);
      NetMemcpy(ip + 10, &cksum, 2);
      rec->fragment_count = 0;
      rec->total_bytes = (u16) (tail + (nunits * 8));
      rec->fragments[rec->fragment_count].length = tail + (nunits * 8);
      set_value_and_enable(&rec->fragments[rec->fragment_count].buffer, payload);
      rec->fragment_count += 1;
      rec->total_bytes += hlen;
      rec->fragments[rec->fragment_count].length = hlen;
      set_value_and_enable(&rec->fragments[rec->fragment_count].buffer, ip);
      rec->fragment_count += 1;
      r = AT_IP4_PktSend(rec, target, ifidx);
      if (r < 0)
      {
        release_entry(rec);
        break;
      }
      if (first)
      {
        hlen = 20;
      }
      frag_off += nunits;
      payload += nunits << 3;
      if (mtu == rem)
      {
        rem = 0;
      }
      else
      {
        rem -= tail + (nunits * 8);
      }
    }
    while (rem > 0);
    release_entry(rec);
  }
  else
  {
    NetMemset(pkt + 10, 0, 2);
    cksum = ip_header_checksum(pkt, hlen / 2);
    NetMemcpy(pkt + 10, &cksum, 2);
    rec = alloc_free_entry();
    if (rec == 0)
    {
      return -0x101;
    }
    rec->fragment_count = 0;
    rec->total_bytes = len;
    rec->fragments[rec->fragment_count].length = len;
    set_value_and_enable(&rec->fragments[rec->fragment_count].buffer, pkt + hlen);
    rec->fragment_count += 1;
    rec->total_bytes += hlen;
    rec->fragments[rec->fragment_count].length = hlen;
    set_value_and_enable(&rec->fragments[rec->fragment_count].buffer, pkt);
    rec->fragment_count += 1;
    r = AT_IP4_PktSend(rec, target, ifidx);
    release_entry(rec);
  }
  return r;
}

s16 AT_IP4_Send(NetPacket *pkt, u32 dst, u32 src, u8 ttl, u8 tos, u8 df, u8 proto)
{
  s16 rem;
  Ipv4ProtocolState *g;
  s16 len;
  s16 mtu;
  Ipv4Route *rt;
  u8 hlen;
  NetPacket piece;
  s16 r;
  s16 ifidx;
  IPv4Header *ip;
  u32 target;
  s16 chunk;
  s16 frag_off;
  NetPacket *pp;
  s16 count;
  s16 last;
  s32 i;
  s32 j;
  g = &ipv4_protocol_state;
  hlen = 5;
  if ((rt = AT_IP4_RouteSearch(dst, src)) == 0)
  {
    return -6;
  }
  if (src == 0)
  {
    r = AT_IP4_SrcAddrSel(&src, rt->gateway, rt->iface);
    if (r < 0)
    {
      return r;
    }
  }
  if (NetIPv4IsBroadcast(src, rt->iface))
  {
    r = AT_IP4_SrcAddrSel(&src, rt->gateway, rt->iface);
    if (r < 0)
    {
      return r;
    }
  }
  ifidx = rt->iface;
  if ((rt->type) == 1)
  {
    target = dst;
  }
  else
  {
    target = rt->gateway;
  }
  ip = &g->hdr;
  ip->ver_ihl = 0x40;
  ip->ver_ihl |= hlen;
  if (tos != 0)
  {
    ip->tos = tos;
  }
  else
  {
    ip->tos = g->def_tos;
  }
  if (ttl != 0)
  {
    ip->ttl = ttl;
  }
  else
  {
    ip->ttl = g->def_ttl;
  }
  if ((len = pkt->total_bytes) == 0)
  {
    return 0;
  }
  len += hlen << 2;
  ip->len = cpu_to_net16(len);
  g->id += 1;
  ip->proto = proto;
  ip->id = cpu_to_net16(g->id);
  NetMemcpy(&ip->src, &src, 4);
  NetMemcpy(&ip->dst, &dst, 4);
  if ((mtu = get_ipv4_interface_mtu(ifidx)) < 0)
  {
    return mtu;
  }
  if (len <= mtu)
  {
    ip->frag = 0;
    if (df != 0)
    {
      ip->frag = cpu_to_net16(0x4000);
    }
    ip->cksum = 0;
    ip->cksum = ip_header_checksum(ip, 10);
    pkt->total_bytes += hlen << 2;
    pkt->fragments[pkt->fragment_count].length = hlen * 4;
    set_value_and_enable(&pkt->fragments[pkt->fragment_count].buffer, ip);
    pkt->fragment_count++;
    r = AT_IP4_PktSend(pkt, target, ifidx);
    return r;
  }
  frag_off = 0;
  count = 0;
  if (df != 0)
  {
    return -2;
  }
  ip->frag = 0;
  chunk = (mtu - (hlen << 2)) / 8;
  chunk *= 8;
  do
  {
    pp = &piece;
    pp->fragment_count = 0;
    pp->total_bytes = 0;
    rem = chunk;
    j = pkt->fragment_count - 1;
    count = 0;
    while ((rem > 0) && (j >= 0))
    {
      rem -= pkt->fragments[j].length;
      j--;
      count++;
    }
    rem = chunk;
    j = count - 1;
    i = pkt->fragment_count - 1;
    last = 0;
    while ((rem > 0) && (j >= 0))
    {
      NetMemcpy(&pp->fragments[j].buffer, &pkt->fragments[i].buffer, sizeof(NetBufferRef));
      if (pkt->fragments[i].length > rem)
      {
        pp->fragments[j].length = rem;
        pp->total_bytes += rem;
        pkt->fragments[i].length -= rem;
        pkt->total_bytes -= rem;
        netbuf_ref_advance(&pkt->fragments[i].buffer, rem);
        rem = 0;
      }
      else
      {
        pp->fragments[j].length = pkt->fragments[i].length;
        pp->total_bytes += pkt->fragments[i].length;
        pkt->total_bytes -= pkt->fragments[i].length;
        rem -= pkt->fragments[i].length;
        if (i == 0)
        {
          rem = pkt->fragments[i].length;
          last = 1;
          j--;
          i--;
        }
        else
        {
          pkt->fragment_count--;
          j--;
          i--;
        }
      }
      pp->fragment_count++;
    }
    if (last == 1)
    {
      ip->frag = 0;
    }
    else
    {
      rem = chunk;
      ip->frag = cpu_to_net16(0x2000);
    }
    ip->frag |= cpu_to_net16(frag_off);
    rem = pp->total_bytes + (hlen << 2);
    ip->len = cpu_to_net16(rem);
    ip->cksum = 0;
    ip->cksum = ip_header_checksum(ip, 10);
    pp->total_bytes += hlen << 2;
    pp->fragments[pp->fragment_count].length = hlen * 4;
    set_value_and_enable(&pp->fragments[pp->fragment_count].buffer, ip);
    pp->fragment_count++;
    r = AT_IP4_PktSend(pp, target, ifidx);
    if (r < 0)
    {
      return r;
    }
    frag_off += chunk / 8;
  }
  while (last != 1);
  return 0;
}
/* The IPv4 pseudo-header a TCP or UDP checksum covers (RFC 793, RFC 768). */
typedef struct Ipv4PseudoHeader { s32 src; s32 dst; u8 zero; s8 proto; net16 len; } Ipv4PseudoHeader;

net16 calc_pseudo_header_checksum(s32 src, s32 dst, s8 proto, NetPacket *pkt, s16 flag) {
    Ipv4PseudoHeader ph;
    u32 sum;

    ph.src = src;
    ph.dst = dst;
    ph.zero = 0;
    ph.proto = proto;
    if (flag == 0) {
        ph.len = cpu_to_net16(pkt->total_bytes - pkt->fragments[0].length);
    } else {
        ph.len = cpu_to_net16(pkt->total_bytes);
    }
    sum = ones_complement_sum(&ph, 6);
    sum += packet_ones_complement_sum(pkt, flag);
    sum = (sum >> 16) + (sum & 0xFFFF);
    sum += sum >> 16;
    return ~sum;
}

net16 calc_ip_checksum(NetPacket *packet, s16 flag) {
    u32 s = packet_ones_complement_sum(packet, flag);
    s = (s >> 16) + (s & 0xFFFF);
    s += (s >> 16);
    return ~s;
}

Ipv4ProtocolState ipv4_protocol_state;
