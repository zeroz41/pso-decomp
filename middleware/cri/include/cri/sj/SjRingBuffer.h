#ifndef CRI_SJ_SJRINGBUFFER_H
#define CRI_SJ_SJRINGBUFFER_H
#include <cri/sj/SjObject.h>

struct SjRingBuffer : SjObject {
    s32 readable_bytes;
    s32 writable_bytes;
    s32 write_position;
    s32 read_position;
    u8* buffer;
    s32 buffer_size;
    s32 extra_buffer_size;
    SjErrorCallback error_callback;
    void* error_context;
};
LAYOUT_ASSERT(SjRingBuffer_size, sizeof(SjRingBuffer)==0x30);

// --- C functions defined in SjRingBuffer.cpp ---
extern "C" {
SjRingBuffer* sj_ring_buffer_create(void* buffer, s32 buffer_size, s32 extra_buffer_size);
void sj_ring_buffer_destroy(SjObject* sj);
void sj_ring_buffer_error_halt(void* context, s32 error);
void sj_ring_buffer_reset(SjObject* sj);
void sj_ring_buffer_get_chunk(SjObject* sj, s32 side, s32 requested_size, SjChunk* chunk);
void sj_ring_buffer_unget_chunk(SjObject* sj, s32 side, SjChunk* chunk);
void sj_ring_buffer_put_chunk(SjObject* sj, s32 side, SjChunk* chunk);
s32 sj_ring_buffer_get_available(SjObject* sj, s32 side);
bool sj_ring_buffer_is_chunk_available(SjObject* sj, s32 side, s32 requested_size, s32* available_size);
void sj_ring_buffer_set_error_callback(SjObject* sj, SjErrorCallback callback, void* context);
const u8* sj_ring_buffer_get_uuid(SjObject* sj);
void sj_ring_buffer_init(void);
void sj_ring_buffer_shutdown(void);
s32 sj_ring_buffer_get_extra_buffer_size(SjRingBuffer* buffer);
s32 sj_ring_buffer_get_buffer_size(SjRingBuffer* buffer);
u8* sj_ring_buffer_get_buffer(SjRingBuffer* buffer);
}
// --- end of C functions

#endif
