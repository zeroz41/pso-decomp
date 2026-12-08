/* The PPP link layer (named after NetPppLink.h): its state lobby_net_buffer_desc_b and the framing around it
 * (a C library, built with GC/1.2.5n). */
#include "types.h"
#include <avetcp/PppChap.h>
#include <avetcp/Ppp.h>
#include <avetcp/NetStack.h>
#include <avetcp/netcfg.h>
#include <avetcp/NetIpv6Route.h>
#include <avetcp/NetworkRuntime.h>
#include <avetcp/PppVj.h>
#include <avetcp/NetworkTransport.h>

#include <avetcp/NetStackTypes.h>
#include <avetcp/PppFsm.h>
#include <avetcp/PppApi.h>
#include <avetcp/NetPppLink.h>



void ppp_link_term(void) {
    PppLink *g = &lobby_net_buffer_desc_b;
    clear_table_entry_locked(g->id);
    g->id = -1;
    g->count = 0;
    term_ppp_link_config(g);
}

s32 ppp_link_free_buffer(s16 ch, u8 *addr);
s16 ppp_link_get_interface_id(s16 ch, u8 *dst);

s16 ppp_link_init(void) {
    NetLinkDriver driver;
    s16 r;
    s16 i;
    s16 *p;

    init_buffer_desc_b(&lobby_net_buffer_desc_b);
    driver.get_interface_id = ppp_link_get_interface_id;
    driver.open = ppp_link_attach_protocol;
    driver.close = clear_socket_slot;
    driver.get_mtu = get_checked_status_value;
    driver.get_lladdr_len = ppp_link_get_address_length;
    driver.get_lladdr = ppp_link_get_address;
    driver.alias_ctl = ppp_link_update_address;
    driver.multicast_ctl = ppp_link_update_multicast;
    driver.release_frame = ppp_link_free_buffer;
    driver.forward = ppp_link_forward_packet;
    driver.output = (NetLinkOutputFn)ppp_link_send_packet;
    r = register_link_handler(&driver, 2);
    if (r < 0) {
        return r;
    }
    lobby_net_buffer_desc_b.id = r;
    lobby_net_buffer_desc_b.protocols[0].used = 0;
    lobby_net_buffer_desc_b.protocols[0].type = 0;
    lobby_net_buffer_desc_b.protocols[1].used = 0;
    lobby_net_buffer_desc_b.protocols[1].type = 0;
    p = lobby_net_buffer_desc_b.used;
    i = 0;
    while (i < lobby_net_buffer_desc_b.count) {
        *p = 0;
        i++;
        p++;
    }
    return r;
}

#pragma push
#pragma optimization_level 3
s16 ppp_link_send_packet(s16 ch, s16 mode, u8 *addr, NetPacket *packet) {
    s16 len;
    PppFrame *pkt;
    if ((ch != 0) && (ch != 1)) {
        return -0x112;
    }
    pkt = ppp_buffers.ip_out;
    len = link_packet_length(packet);
    if (lobby_net_buffer_desc_b.size < len) {
        return -0x112;
    }
    lock_mutex(net_thread_state.mutex);
    if ((s16) lobby_modem_connect_state == PPP_LINK_ESTABLISHED) {
        pkt->data = (u8 *)ppp_buffers.ip_out + ((ppp_buffers.headroom + 0x83) & ~0x3);
        pkt->len = len;
        link_packet_copy(pkt->data, packet);
        ppp_output_datagram(pkt, lobby_net_buffer_desc_b.protocols[ch].type);
    }
    unlock_mutex(net_thread_state.mutex);
    return 0;
}
#pragma pop

#pragma push
#pragma optimization_level 3
s16 ppp_link_forward_packet(s16 ch, u8 *addr, NetPacket *packet) {
    s16 len;
    PppFrame *pkt;
    if ((ch != 0) && (ch != 1)) {
        return -0x112;
    }
    pkt = ppp_buffers.ip_out;
    len = link_packet_length(packet);
    if (lobby_net_buffer_desc_b.size < len) {
        return -0x112;
    }
    lock_mutex(net_thread_state.mutex);
    if ((s16) lobby_modem_connect_state == PPP_LINK_ESTABLISHED) {
        pkt->data = (u8 *)ppp_buffers.ip_out + ((ppp_buffers.headroom + 0x83) & ~0x3);
        pkt->len = len;
        link_packet_copy(pkt->data, packet);
        ppp_output_datagram(pkt, lobby_net_buffer_desc_b.protocols[ch].type);
    }
    unlock_mutex(net_thread_state.mutex);
    return 0;
}
#pragma pop

s32 ppp_link_free_buffer(s16 ch, u8 *addr) {
    PppLink *p = &lobby_net_buffer_desc_b;
    s32 size;
    s16 i;
    s16 *used;
    u8 *base;
    s16 count;
    if ((ch != 0) && (ch != 1))
    {
        return -0x112;
    }
    used = p->used;
    base = p->buffers;
    size = p->size;
    count = p->count;
    for (i = 0; i < count; i++, used++)
    {
        if ((((*used) != 0) && (base <= addr)) && (addr < (base + size)))
        {
            *used = 0;
            return 0;
        }
        base += size;
    }

    return -0x112;
}

s16 ppp_link_update_multicast(s16 ch, s16 op, u8 *addr) {
    if ((ch != 0) && (ch != 1)) {
        return -0x112;
    }
    return 0;
}

s16 ppp_link_update_address(s16 ch, s16 op, u8 *addr) {
    if ((ch != 0) && (ch != 1)) {
        return -0x112;
    }
    return 0;
}

s32 ppp_link_get_address(s16 ch, u8 *dst) {
    if ((ch != 0) && (ch != 1)) {
        return -0x112;
    }
    return 0;
}

s16 ppp_link_get_address_length(s16 ch) {
    if ((ch != 0) && (ch != 1)) {
        return -0x112;
    }
    return 0;
}

s16 get_checked_status_value(s16 ch) {
    if ((ch != 0) && (ch != 1)) {
        return -0x112;
    }
    if (ppp_use_pppoe != 0) {
        return 1454;
    }
    return lobby_net_buffer_desc_b.size;
}

s32 clear_socket_slot(s16 i) {
    PppLink *g;
    if (i != 0 && i != 1) {
        return -0x112;
    }
    g = &lobby_net_buffer_desc_b;
    g->protocols[i].used = 0;
    g->protocols[i].type = 0;
    return 0;
}

s16 ppp_link_attach_protocol(s16 h, u16 type, s16 addr_len, u8 *addr) {
    s16 r;
    PppLink *g = &lobby_net_buffer_desc_b;
    if (h != g->id) { return -0x112; }
    if (g->protocols[0].used == 0) {
        r = 0;
    } else if (g->protocols[1].used == 0) {
        r = 1;
    } else {
        return -0x112;
    }
    g->protocols[r].used = 1;
    g->protocols[r].type = type;
    return r;
}

s16 ppp_link_get_interface_id(s16 ch, u8 *dst) {
    PppFsm *fsm;
    Ipv6cpConfig *e;
    u16 low;
    u32 a;
    u32 b;
    u8 *p;
    if (ch != lobby_net_buffer_desc_b.id) {
        return -0x112;
    }
    fsm = &ppp_proto_blocks.ipv6cp;
    e = fsm->ipv6cp_config;
    if (fsm->state != PPP_FSM_OPENED) {
        return -0x112;
    }
    a = e->local.current.words[0];
    b = e->local.current.words[1];
    p = dst + 1;
    dst[0] = a >> 24;
    low = a;
    p[0] = a >> 16;
    p[1] = low >> 8;
    p[2] = low;
    p[3] = b >> 24;
    p[4] = b >> 16;
    p[5] = b >> 8;
    p[6] = b;
    return 0;
}

PppLink lobby_net_buffer_desc_b;
