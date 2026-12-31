/* The PPP packet buffers, their init/shutdown pair and readers (a C library, built with GC/1.2.5n). PppBuffer is an
 * inferred name. */
#include "types.h"
#include <avetcp/PppChap.h>
#include <avetcp/Ppp.h>
#include <avetcp/NetStack.h>
#include <avetcp/NetIpv6Route.h>
#include <avetcp/NetworkRuntime.h>
#include <avetcp/PppVj.h>
#include <avetcp/NetworkTransport.h>

#include <avetcp/NetStackTypes.h>

#include <avetcp/PppBuffer.h>

void init_net_state_c(void) {
    term_ppp_buffers_config(&ppp_buffers);
}

s32 init_net_subsystem_block(void) {
    init_net_buffer_desc(&ppp_buffers);
    return 0;
}

s32 ppp_buffer_copy_out(PppFrame *frame, void* dst, s32 n)
{
#ifdef __MWERKS__
    /* CodeWarrior: with NetMemcpy's int length the compiler orders the call's arguments otherwise. */
    void NetMemcpy(void *destination, const void *source, s16 size);
#endif
    s32 m;
    u16 cap;
    u32 t;

    if (dst == NULL) {
        return 0;
    }
    cap = frame->len;
    t = (cap < (u16)n) ? cap : n;
    m = t;
    NetMemcpy(dst, frame->data, m);
    return m;
}

PppFrame *ppp_buffer_from_bytes(void *src, u16 n) {
    PppFrame *e = ppp_buffers.packet;
    e->data = (u8 *)ppp_buffers.packet + ((ppp_buffers.headroom + 0x83) & ~3);
    NetMemcpy(e->data, src, n);
    e->len = n;
    return e;
}

PppFrame *alloc_from_buffer(PppFrame *frame, s16 length) {
    u8 *data;
    if (frame != NULL) {
        data = frame->data;
        if ((s32)(data - (u8 *)(frame + 1)) >= length) {
            frame->data = data - length;
            frame->len += length;
            return frame;
        }
    }
    return NULL;
}

s16 ppp_buffer_read(PppFrame **cursor, void *dst, u16 n) {
    PppFrame *p;
    s16 m;
    s16 total = 0;

    if (cursor == 0) {
        return 0;
    }
    while (n != 0 && (p = *cursor) != 0) {
        m = (n < p->len) ? n : p->len;
        if (dst != 0) {
            if (m == 1) {
                ((u8 *)dst)[0] = p->data[0];
            } else if (m > 1) {
                NetMemcpy(dst, p->data, m);
            }
            dst = (u8 *)dst + m;
        }
        p->data += m;
        total += m;
        n -= m;
        p->len -= m;
        if (p->len == 0) {
            n = 0;
        }
    }
    return total;
}

void ppp_buffer_truncate(PppFrame **o, u16 v) {
    PppFrame *p;
    if (o == NULL || (p = *o) == NULL) return;
    if (v == 0) return;
    if (p->len < v) return;
    p->len = v;
}

u32 ppp_frame_length(PppFrame *frame) {
    return frame->len;
}

PppFrame *init_net_buffer_entry(u16 idx) {
    PppFrame *e = (PppFrame *)(ppp_buffers.pool + idx * ppp_buffers.pool_words * 4);
    e->data = ppp_buffers.pool + idx * ppp_buffers.pool_words * 4 + ((ppp_buffers.headroom + 0x83) & ~3);
    e->len = 0;
    return e;
}

PppBuffers ppp_buffers;
