#ifndef CRI_SJ_SJMEMORYBUFFER_H
#define CRI_SJ_SJMEMORYBUFFER_H
#include <cri/sj/SjObject.h>

struct SjMemoryBuffer : SjObject {
    s32 readable_bytes;
    s32 read_position;
    u8* buffer;
    s32 buffer_size;
    SjErrorCallback error_callback;
    void* error_context;
};
LAYOUT_ASSERT(SjMemoryBuffer_size, sizeof(SjMemoryBuffer)==0x24);

// --- C functions defined in SjMemoryBuffer.cpp ---
extern "C" {
bool sj_memory_buffer_is_chunk_available(SjObject* sj, s32 side, s32 requested_size, s32* available_size);
void sj_memory_buffer_unget_chunk(SjObject* sj, s32 side, SjChunk* chunk);
void sj_memory_buffer_put_chunk(SjObject* sj, s32 side, SjChunk* chunk);
void sj_memory_buffer_get_chunk(SjObject* sj, s32 side, s32 requested_size, SjChunk* chunk);
s32 sj_memory_buffer_get_available(SjObject* sj, s32 side);
void sj_memory_buffer_reset(SjObject* sj);
void sj_memory_buffer_set_error_callback(SjObject* sj, SjErrorCallback callback, void* context);
const u8* sj_memory_buffer_get_uuid(SjObject* sj);
void sj_memory_buffer_destroy(SjObject* sj);
SjMemoryBuffer* sj_memory_buffer_create(void* data, s32 buffer_size);
void sj_memory_buffer_shutdown(void);
void sj_memory_buffer_init(void);
void sj_memory_buffer_error_halt(void* context, s32 error);
}
// --- end of C functions

#endif
