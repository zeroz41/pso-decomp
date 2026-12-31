#ifndef CRI_SJ_SJOBJECT_H
#define CRI_SJ_SJOBJECT_H
#include "types.h"

struct SjObject;
struct SjChunk { u8* data; s32 size; };
typedef void (*SjErrorCallback)(void* context, s32 error);
struct SjInterface {
    void* pad_00;
    void* pad_04;
    void* pad_08;
    void (*destroy)(SjObject*);
    const u8* (*get_uuid)(SjObject*);
    void (*reset)(SjObject*);
    void (*get_chunk)(SjObject*, s32, s32, SjChunk*);
    void (*unget_chunk)(SjObject*, s32, SjChunk*);
    void (*put_chunk)(SjObject*, s32, SjChunk*);
    s32 (*get_available)(SjObject*, s32);
    bool (*is_chunk_available)(SjObject*, s32, s32, s32*);
    void (*set_error_callback)(SjObject*, SjErrorCallback, void*);
};
LAYOUT_ASSERT(SjInterface_size, sizeof(SjInterface)==0x30);

// What every SJ opens with. A stream reads its data from either kind through the interface: a ring buffer
// or a memory buffer.
struct SjObject {
    const SjInterface* interface;
    s32 in_use;
    const u8* type_uuid;
};
LAYOUT_ASSERT(SjObject_size, sizeof(SjObject)==0xC);

#endif
