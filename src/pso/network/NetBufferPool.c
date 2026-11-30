#include <stddef.h>

#include "types.h"
#include "pso/network/BufferRef.h"
#include "pso/network/NetStackTypes.h"
#include "pso/network/netcfg.h"
#include "pso/network/NetIpv6Route.h"
#include "pso/system/ArrayCount.h"

/* Inline the helpers below; this applies to the rest of the file. */
#pragma dont_inline off
#pragma inline_depth(4)

s32 reset_net_value(void) {
    term_buffer_pool_config(&network_buffer_pool_state);
    network_buffer_pool_state.count = 0;
    return 0;
}

s16 buffer_pool_init(void) {
    NetBufferPool* p;
    s16* step;
    u8 *cursor;
    s16 i;
    NetBufferPoolEntry* out;
    s32 tmp;

    init_buffer_desc_a(&network_buffer_pool_state);
    p = &network_buffer_pool_state;
    cursor = p->data;
    step = &p->size;
    out = p->ents;
    for (i = 0; i < p->count; i++) {
        out->buf = cursor;
        tmp = *step;
        cursor += (u16)tmp;
        out->free_segs = ARRAY_COUNT(out->segs);
        out->free_bytes = *step;
        out->segs[0].owner = -1;
        out->segs[0].offset = 0;
        out->segs[0].len = (u16)*step;
        out->segs[1].owner = 0;
        out->segs[1].offset = (u16)*step;
        out->segs[1].len = 0;
        out->segs[2].owner = 0;
        out->segs[2].offset = (u16)*step;
        out->segs[2].len = 0;
        out->segs[3].owner = 0;
        out->segs[3].offset = (u16)*step;
        out->segs[3].len = 0;
        out->segs[4].owner = 0;
        out->segs[4].offset = (u16)*step;
        out->segs[4].len = 0;
        out->segs[5].owner = 0;
        out->segs[5].offset = (u16)*step;
        out->segs[5].len = 0;
        out->segs[6].owner = 0;
        out->segs[6].offset = (u16)*step;
        out->segs[6].len = 0;
        out->segs[7].owner = 0;
        out->segs[7].offset = (u16)*step;
        out->segs[7].len = 0;
        out++;
    }
    return 0;
}

s16 buffer_pool_free(NetBufferRef *self)
{
    u32 word;
    s16 entry;
    s16 seg;
    s16 pos;
    s16 prev;
    s16 owner;
    NetBufferPoolEntry *ent;

    if (self->kind == 4) {
        free_buffer_slot(self->data);
        return 0;
    }
    word = self->handle;
    entry = (s16)(word >> 24);
    seg = (s16)((word >> 16) & 0xff);
    if (entry < 0 || seg < 0) {
        return -1;
    }
    if (entry > network_buffer_pool_state.count) {
        return -1;
    }
    /* Also lets seg 8 through, one past the end of segs[]. */
    if (seg > 8) {
        return -1;
    }
    ent = network_buffer_pool_state.ents;
    ent += entry;
    if (ent->segs[seg].owner == -1) {
        return -1;
    }
    ent->segs[seg].owner = -1;
    ent->free_segs++;
    ent->free_bytes += ent->segs[seg].len;
    /* Merge the freed segment with free neighbours below it. */
    if (seg == ARRAY_COUNT(ent->segs) - 1 || ent->segs[seg + 1].owner != -1) {
        pos = seg;
    } else {
        pos = seg + 1;
    }
    for (prev = pos - 1; prev >= 0 && (owner = ent->segs[prev].owner) <= 0; pos--, prev--) {
        if (owner == 0) {
            ent->segs[prev].owner = -1;
            ent->segs[pos].owner = 0;
            ent->segs[prev].offset = ent->segs[pos].offset;
            ent->segs[prev].len = ent->segs[pos].len;
            ent->segs[pos].offset = ent->segs[pos].offset + ent->segs[prev].len;
            ent->segs[pos].len = 0;
        } else if (owner == -1) {
            ent->segs[pos].owner = 0;
            ent->segs[prev].len = ent->segs[prev].len + ent->segs[pos].len;
            ent->segs[pos].len = 0;
            ent->segs[pos].offset = ent->segs[prev].offset + ent->segs[prev].len;
        } else {
            break;
        }
    }
    return 0;
}

s16 buffer_pool_alloc(NetBufferRef *ref, int size, s16 owner) {
    NetBufferPool *pool;
    NetBufferPoolEntry *e;
    u8 *p;
    s16 i;
    s16 j;

    if (owner == 1) {
        p = alloc_buffer_slot(size);
        if (p == NULL) {
            return -1;
        }
        ref->kind = 4;
        ref->data = p;
        return 0;
    }
    if (size < 1024) {
        size = 1024;
    }
    pool = &network_buffer_pool_state;
    e = pool->ents;
    for (i = 0; i < pool->count; i++, e++) {
        if (e->free_segs == 0 || size > e->free_bytes) {
            continue;
        }
        for (j = 0; j < ARRAY_COUNT(e->segs); j++) {
            if (e->segs[j].owner != 0 && e->segs[j].owner == -1 && e->segs[j].len >= (u16)size) {
                ref->handle = (i << 24) + (j << 16);
                ref->kind = 2;
                e->segs[j].owner = owner;
                if (j + 1 < ARRAY_COUNT(e->segs) && e->segs[j].len - (u16)size != 0 && e->segs[j + 1].owner == 0) {
                    e->segs[j + 1].offset = e->segs[j].offset + size;
                    e->segs[j + 1].len = e->segs[j].len - size;
                    e->segs[j + 1].owner = -1;
                    e->segs[j].len = size;
                }
                e->free_segs--;
                e->free_bytes -= e->segs[j].len;
                return 0;
            }
        }
    }
    return -1;
}

NetBufferPool network_buffer_pool_state;
