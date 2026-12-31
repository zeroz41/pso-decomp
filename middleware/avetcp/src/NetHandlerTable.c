#include <avetcp/UdpRuntime.h>
#include <avetcp/SocketEvents.h>
#include <avetcp/NetworkDispatch.h>
#include <avetcp/NetworkRuntime.h>
#include <avetcp/PppVj.h>
#include <avetcp/NetStack.h>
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

#include <stddef.h>


extern LobbyHandlerTable lobby_handler_table_desc; /* defined at the end of the file */

#include <avetcp/IPv6Send.h>
#include <avetcp/NetStackTypes.h>

s16 insert_link_handler(const NetLinkDriver *driver, s16 kind);

void link_input(u8 *msg, s16 len, s16 idx, s16 second, u16 type) {
    if (idx < 0 || idx >= lobby_handler_table_desc.count) {
        return;
    }
    switch (type) {
    default:
        lobby_handler_table_desc.list[idx].driver.release_frame(second, msg);
        break;
    case 0x800:
    case 0x806:
    case 0x86DD:
        NetEnqueueProtocolMessage(msg, len, idx, second, type);
        break;
    }
}

static inline s16 packet_length(NetPacket *pkt) {
    NetPacketFragment *f;
    s16 n;
    s16 total = 0;
    n = pkt->fragment_count;
    f = &pkt->fragments[n] - 1;
    for (; n > 0; n--) {
        total += f->length;
        f--;
    }
    if (total != (s16)pkt->total_bytes) {
        return total;
    }
    return pkt->total_bytes;
}
s16 link_packet_length(NetPacket *pkt) {
    return packet_length(pkt);
}

static inline s32 copy_packet_out(u8 *dst, NetPacket *pkt) {
    NetBufferRef out[2]; /* only the first is used */
    NetPacketFragment *p;
    u8 *acc;
    s16 n;
    s32 sum = 0;
    n = (s16)pkt->fragment_count;
    acc = dst;
    p = pkt->fragments + n - 1;
    while (n > 0) {
        set_value_and_enable(&out[0], acc);
        netbuf_copy_by_ref(&out[0], &pkt->fragments[n - 1].buffer, p->length);
        acc += p->length;
        sum += p->length;
        p--;
        n--;
    }
    if ((s16)sum != (s16)pkt->total_bytes) return sum;
    return (s16)pkt->total_bytes;
}

s32 link_packet_copy(u8 *dst, NetPacket *pkt) {
    return copy_packet_out(dst, pkt);
}
s32 clear_table_entry_locked(s16 idx) {
    s32 ret;
    lock_mutex(network_dispatch_state.lock_handle);
    if (idx < 0 || idx > lobby_handler_table_desc.count) {
        ret = -0x10F;
    } else {
        LobbyHandler *e = lobby_handler_table_desc.list;
        e += idx;
        NetMemset(e, 0, sizeof(LobbyHandler));
        ret = 0;
    }
    unlock_mutex(network_dispatch_state.lock_handle);
    return ret;
}

s16 register_link_handler(const NetLinkDriver *driver, s16 kind) {
    s16 id;
    lock_mutex(network_dispatch_state.lock_handle);
    id = insert_link_handler(driver, kind);
    unlock_mutex(network_dispatch_state.lock_handle);
    return id;
}

s32 handler_table_term(void) {
    term_handler_table_config(&lobby_handler_table_desc);
    lobby_handler_table_desc.count = 0;
    return 0;
}

s16 handler_table_init(void) {
    s16 i;
    LobbyHandler *e;
    init_handler_table_config(&lobby_handler_table_desc);
    e = lobby_handler_table_desc.list;
    i = 0;
    while (i < lobby_handler_table_desc.count) {
        NetMemset(e, 0, sizeof(LobbyHandler));
        i++;
        e++;
    }
    return 0;
}

s16 call_handler_by_index(s16 idx, s16 handle, s16 mode, void *addr, void *pkt) {
    LobbyHandler *e;
    if (idx < 0 || idx > lobby_handler_table_desc.count) {
        return -0x10F;
    }
    e = lobby_handler_table_desc.list;
    e += idx;
    if (e->active == 0) {
        return -2;
    }
    if (e->driver.output == NULL) {
        return -2;
    }
    return e->driver.output(handle, mode, addr, pkt);
}

s16 dispatch_handler_by_index(s16 idx, s16 handle, void *addr, void *pkt) {
    LobbyHandler *e;
    if (idx < 0 || idx > lobby_handler_table_desc.count) {
        return -0x10F;
    }
    e = lobby_handler_table_desc.list;
    e += idx;
    if (e->active == 0) {
        return -2;
    }
    if (e->driver.forward == NULL) {
        return -2;
    }
    return e->driver.forward(handle, addr, pkt);
}

s32 dispatch_handler_by_id(s16 first, s16 second, u8 *payload) {
    LobbyHandler *e;
    if (first < 0 || first > lobby_handler_table_desc.count) {
        return -0x10F;
    }
    e = lobby_handler_table_desc.list;
    e += first;
    if (e->active == 0) {
        return -2;
    }
    if (e->driver.release_frame == NULL) {
        return -2;
    }
    return e->driver.release_frame(second, payload);
}

s16 link_update_multicast(s16 idx, s16 def, s16 op, void *tex) {
    LobbyHandler *e;
    if (idx < 0 || idx > lobby_handler_table_desc.count) {
        return -0x10F;
    }
    e = lobby_handler_table_desc.list;
    e += idx;
    if (e->active == 0) {
        return -2;
    }
    if (!(e->flags & 4)) {
        return 0;
    }
    if (e->driver.multicast_ctl == NULL) {
        return -2;
    }
    return e->driver.multicast_ctl(def, op, tex);
}

s16 link_update_address(s16 idx, s16 def, s16 op, void *tex) {
    LobbyHandler *e;
    if (idx < 0 || idx > lobby_handler_table_desc.count) {
        return -0x10F;
    }
    e = lobby_handler_table_desc.list;
    e += idx;
    if (e->active == 0) {
        return -2;
    }
    if (!(e->flags & 4)) {
        return 0;
    }
    if (e->driver.alias_ctl == NULL) {
        return -2;
    }
    return e->driver.alias_ctl(def, op, tex);
}

s32 link_get_address(s16 idx, s16 handle, void *dst) {
    LobbyHandler *e;
    if (idx < 0 || idx > lobby_handler_table_desc.count) {
        return -0x10F;
    }
    e = lobby_handler_table_desc.list;
    e += idx;
    if (e->active == 0) {
        return -2;
    }
    if (!(e->flags & 4)) {
        return 0;
    }
    if (e->driver.get_lladdr == NULL) {
        return -2;
    }
    return e->driver.get_lladdr(handle, dst);
}

s16 link_get_address_length(s16 idx, s16 handle) {
    LobbyHandler *e;
    if (idx < 0 || idx > lobby_handler_table_desc.count) {
        return -0x10F;
    }
    e = lobby_handler_table_desc.list;
    e += idx;
    if (e->active == 0) {
        return -2;
    }
    if (!(e->flags & 4)) {
        return 0;
    }
    if (e->driver.get_lladdr_len == NULL) {
        return -2;
    }
    return e->driver.get_lladdr_len(handle);
}

s16 invoke_socket_callback(s16 i, s16 arg) {
    LobbyHandler *e;
    if (i < 0 || i > lobby_handler_table_desc.count) {
        return -0x10F;
    }
    e = lobby_handler_table_desc.list + i;
    if (e->active == 0) {
        return -2;
    }
    if (e->driver.get_mtu == 0) {
        return -2;
    }
    return e->driver.get_mtu(arg);
}

s32 call_entry_callback(s16 i, s16 arg) {
    LobbyHandler *e;
    if (i < 0 || i > lobby_handler_table_desc.count) {
        return -0x10F;
    }
    e = lobby_handler_table_desc.list + i;
    if (e->active == 0) {
        return -2;
    }
    if (e->driver.close == 0) {
        return -2;
    }
    return e->driver.close(arg);
}

s16 link_attach_protocol(s16 idx, u16 type, s16 addr_len, void *addr) {
    LobbyHandler *e;
    if (idx < 0 || idx > lobby_handler_table_desc.count) {
        return -0x10F;
    }
    e = lobby_handler_table_desc.list;
    e += idx;
    if (e->active == 0) {
        return -2;
    }
    if (e->driver.open == 0) {
        return -2;
    }
    return e->driver.open(idx, type, addr_len, addr);
}

s16 link_get_interface_id(s16 idx, void *dst)
{
    LobbyHandler *e;

    if (idx < 0 || idx > lobby_handler_table_desc.count) {
        return -0x10f;
    }
    e = lobby_handler_table_desc.list;
    e += idx;
    if (e->active == 0) {
        return -2;
    }
    if (e->driver.get_interface_id == NULL) {
        return -2;
    }
    return e->driver.get_interface_id(idx, dst);
}

s16 link_solicits_routers(s16 i) {
    LobbyHandler *e;
    if (i < 0 || i > lobby_handler_table_desc.count) { return 0; }
    e = lobby_handler_table_desc.list;
    if (e[i].active == 0) { return 0; }
    if (e[i].flags & 0x40) { return 1; }
    return 0;
}

s16 link_needs_resolution(s16 i) {
    LobbyHandler *e;
    if (i < 0 || i > lobby_handler_table_desc.count) { return 0; }
    e = lobby_handler_table_desc.list;
    if (e[i].active == 0) { return 0; }
    if (e[i].flags & 0x20) { return 1; }
    return 0;
}

s16 link_does_dad(s16 i) {
    LobbyHandler *e;
    if (i < 0 || i > lobby_handler_table_desc.count) { return 0; }
    e = lobby_handler_table_desc.list;
    if (e[i].active == 0) { return 0; }
    if (e[i].flags & 0x10) { return 1; }
    return 0;
}

s16 link_is_loopback(s16 i) {
    LobbyHandler *e;
    if (i < 0 || i > lobby_handler_table_desc.count) { return 0; }
    e = lobby_handler_table_desc.list;
    if (e[i].active == 0) { return 0; }
    if (e[i].flags & 1) { return 1; }
    return 0;
}

extern s16 insert_link_handler(const NetLinkDriver *driver, s16 kind) {
    LobbyHandler *e;
    s16 i;

    if (driver == NULL || driver->open == NULL) {
        return -2;
    }
    switch (kind) {
    case 1:
        e = lobby_handler_table_desc.list;
        if (e->active == 0) {
            NetMemcpy(&e->driver, driver, sizeof(NetLinkDriver));
            e->flags = kind;
            e->active = 1;
            return 0;
        }
        return -2;
    default:
        for (i = 1, e = lobby_handler_table_desc.list + 1; i < lobby_handler_table_desc.count; i++, e++) {
            if (e->active == 0) {
                NetMemcpy(&e->driver, driver, sizeof(NetLinkDriver));
                e->flags = kind;
                e->active = 1;
                return i;
            }
        }
        return -0x10F;
    }
}

LobbyHandlerTable lobby_handler_table_desc;
