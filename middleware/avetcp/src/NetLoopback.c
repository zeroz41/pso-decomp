#include "types.h"
#include <avetcp/NetStackTypes.h>
#include <avetcp/netcfg.h>
#include <avetcp/NetStack.h>
#include <avetcp/NetIpv6Route.h>

s16 send_loopback_frame(s16 idx, s16 mode, u8 *addr, NetPacket *pkt);
s16 forward_loopback_packet(s16 id, u8 *addr, NetPacket *arr);
s32 release_loopback_slot(s16 id, u8 *addr);

/* Releases the loopback link handler and clears its configuration; the counterpart of register_loopback_handlers. */
static inline s16 unregister_loopback_handlers(void) {
    clear_table_entry_locked(network_loopback_state.handler);
    network_loopback_state.handler = -1;
    term_loopback_config(&network_loopback_state);
    network_loopback_state.slot_count = 0;
    return 0;
}

s32 loopback_shutdown(void) {
    return unregister_loopback_handlers();
}

s16 init_loopback(void) {
    return register_loopback_handlers();
}

s16 register_loopback_handlers(void)
{
    NetLinkDriver driver;
    LoopbackState* p;
    s16 r;
    s16 i;
    s16* e;

    p = &network_loopback_state;
    driver.get_interface_id = fill_reply_buffer;
    driver.open = alloc_conn_slot;
    driver.close = clear_conn_slot;
    driver.get_mtu = get_slot_offset_or_default;
    driver.get_lladdr_len = loopback_get_address_length;
    driver.get_lladdr = loopback_get_address;
    driver.alias_ctl = loopback_update_address;
    driver.multicast_ctl = loopback_update_multicast;
    driver.release_frame = release_loopback_slot;
    driver.forward = forward_loopback_packet;
    driver.output = (NetLinkOutputFn)send_loopback_frame;

    r = register_link_handler(&driver, 1);
    if (r < 0) {
        return r;
    }
    init_net_recv_desc(&network_loopback_state);
    p->handler = r;
    p->protos[0].used = 0;
    p->protos[0].type = 0;
    p->protos[1].used = 0;
    p->protos[1].type = 0;
    e = p->slot_used;
    i = 0;
    while (i < p->slot_count) {
        *e = 0;
        i++;
        e++;
    }
    return r;
}

s16 send_loopback_frame(s16 idx, s16 mode, u8 *addr, NetPacket *pkt) {
    LoopbackState *g = &network_loopback_state;
    u8 *slot;
    s16 len;
    s16 i;
    s16 *used;

    if (idx != 0 && idx != 1) {
        return -0x110;
    }
    len = link_packet_length(pkt);
    if (g->slot_size < len) {
        return -0x110;
    }
    used = g->slot_used;
    slot = g->slots;
    for (i = 0; i < g->slot_count; i++, used++) {
        if (*used == 0) {
            *used = 1;
            link_packet_copy(slot, pkt);
            link_input(slot, len, g->handler, idx, g->protos[idx].type);
            return 0;
        }
        slot += g->slot_size;
    }
    return -0x110;
}

s16 forward_loopback_packet(s16 id, u8 *addr, NetPacket *arr) {
    LoopbackState *p = &network_loopback_state;
    u8 *base;
    s16 len;
    s16 i;
    s16 *cnt;
    s16 sz;

    if (id != 0 && id != 1) {
        return -0x110;
    }
    len = link_packet_length(arr);
    if (p->slot_size < len) {
        return -0x110;
    }
    sz = p->slot_size;
    cnt = p->slot_used;
    base = p->slots;
    for (i = 0; i < p->slot_count; i++, cnt++) {
        if (*cnt == 0) {
            *cnt = 1;
            link_packet_copy(base, arr);
            link_input(base, len, p->handler, id, p->protos[id].type);
            return 0;
        }
        base += sz;
    }
    return -0x110;
}

s32 release_loopback_slot(s16 id, u8 *addr) {
    LoopbackState *p = &network_loopback_state;
    s16 size;
    s16 count;
    s16 i;
    s16 *used;
    s16 step;
    u8 *base;

    if (id != 0 && id != 1) {
        return -0x110;
    }
    used = p->slot_used;
    i = 0;
    base = p->slots;
    size = p->slot_size;
    count = p->slot_count;
    for (; i < count; i++, used++) {
        if (*used != 0 && base <= addr && addr < base + size) {
            *used = 0;
            return 0;
        }
        base += (step = size);
    }
    return -0x110;
}

s16 loopback_update_multicast(s16 idx, s16 op, u8 *addr) {
    if ((idx != 0) && (idx != 1)) {
        return -0x110;
    }
    return 0;
}

s16 loopback_update_address(s16 idx, s16 op, u8 *addr) {
    if ((idx != 0) && (idx != 1)) {
        return -0x110;
    }
    return 0;
}

s32 loopback_get_address(s16 idx, u8 *dst) {
    if ((idx != 0) && (idx != 1)) {
        return -0x110;
    }
    return 0;
}

s16 loopback_get_address_length(s16 idx) {
    if ((idx != 0) && (idx != 1)) {
        return -0x110;
    }
    return 0;
}
s16 get_slot_offset_or_default(s16 idx) {
    if ((idx != 0) && (idx != 1)) {
        return -0x110;
    }
    return network_loopback_state.slot_size;
}

s32 clear_conn_slot(s16 i) {
    LoopbackState *g;
    if (i != 0 && i != 1) { return -0x110; }
    g = &network_loopback_state;
    g->protos[i].used = 0;
    g->protos[i].type = 0;
    return 0;
}

s16 alloc_conn_slot(s16 h, u16 type, s16 addr_len, u8 *addr) {
    s16 r;
    LoopbackState *g = &network_loopback_state;
    if (h != g->handler) { return -0x110; }
    if (g->protos[0].used == 0) {
        r = 0;
    } else if (g->protos[1].used == 0) {
        r = 1;
    } else {
        return -0x110;
    }
    g->protos[r].used = 1;
    g->protos[r].type = type;
    return r;
}

s16 fill_reply_buffer(s16 h, u8 *p) {
    if (h != network_loopback_state.handler) { return -0x110; }
    p[0] = 0;
    *++p = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 1;
    return 0;
}

LoopbackState network_loopback_state;
