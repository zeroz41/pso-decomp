#include <dolphin/ar.h>
#include <ask/AskAramFile.h>
#include "types.h"
#include <ask/AskDicFile.h>
#include <ask/AskShared.h>
#include <ask/AskRequests.h>

LAYOUT_ASSERT(AskAramFileSize, sizeof(AskAramFile) == 8);
LAYOUT_ASSERT(AskAramFilePosition, offsetof(AskAramFile, pos) == 4);

s32 lbl_805D7908;
s32 lbl_805D790C;
// The ARAM file opened by the file open helper and read through ARQPostRequest (names from those parameters).
u32 ask_aram_size;
AskAramFile ask_aram_file;
u32 ask_aram_timeout;
u32 ask_aram_priority;
u32 ask_aram_owner;
u32 ask_aram_dma_pending;
u32 ask_aram_base;


LAYOUT_ASSERT(AskAramDmaBytesOffset, offsetof(AskAramDmaBuffer, bytes) == 0x40);
LAYOUT_ASSERT(AskAramDmaRequestOffset, offsetof(AskAramDmaBuffer, request) == 0x2040);
LAYOUT_ASSERT(AskAramDmaBufferSize, sizeof(AskAramDmaBuffer) == 0x2060);

extern AskAramDmaBuffer ask_aram_dma_buffer;
void aram_dma_done(uaddr request);

s32 start_askdic(void) {
    s32 result;
    ask_state = 0;
    ask_initialized = 1;
    lbl_805D7908 = 0;
    lbl_805D790C = 0;
    result = ime_request_open("Dummy", "");
    if (result == 0) {
        result = ime_request_open_dictionary();
    }
    if (result > 0) {
        result = -1;
    }
    return result;
}
extern "C" {

s32 aram_seek(s32 handle, s32 offset, s32 whence) {
    s32 r;
    switch (whence) {
    case 0:
        if (offset < 0) {
            return -1;
        }
        ask_aram_file.remain = ask_aram_size - offset;
        ask_aram_file.pos = offset;
        break;
    case 1:
        r = ask_aram_file.remain - offset;
        if (r < 0 || (u32)r > ask_aram_size) {
            return -1;
        }
        ask_aram_file.remain = r;
        ask_aram_file.pos += offset;
        break;
    case 2:
        if (offset > 0) {
            return -1;
        }
        ask_aram_file.remain = -offset;
        offset = ask_aram_size + offset;
        ask_aram_file.pos = offset - 1;
        break;
    }
    return ask_aram_file.pos;
}
}

const char aram_dma_timeout_message[] = "ASKDIC:ARAM DMA Timeout!!\n";

s32 aram_dma_read(s32 handle, void *dst, s32 size) {
    u32 n;
    u32 len;
    u32 start;
    AskAramDmaBuffer *base = &ask_aram_dma_buffer;
    n = ask_aram_file.remain;
    if ((u32)ask_aram_file.remain >= (u32)size) {
        n = size;
    }
    len = n;
    if (n & 3) {
        len = (n | 3) + 1;
    }
    DCInvalidateRange(base->bytes, sizeof(base->bytes));
    ask_aram_dma_pending = 1;
    ARQPostRequest(&base->request, ask_aram_owner, 1, ask_aram_priority,
                   ask_aram_base + ask_aram_file.pos, reinterpret_cast<uaddr>(base->bytes), len,
                   aram_dma_done);
    start = OSGetTick();
    for (;;) {
        if (ask_aram_dma_pending == 0) {
            memcpy(dst, base->bytes, n);
            break;
        }
        if (OSGetTick() - start > ask_aram_timeout) {
            ask_aram_dma_pending = 0;
            ARQRemoveRequest(&base->request);
            OSReport(aram_dma_timeout_message);
            return -1;
        }
    }
    ask_aram_file.remain -= n;
    ask_aram_file.pos += n;
    return n;
}

s32 aram_close(s32 handle) {
    return 0;
}
extern "C" {

s32 aram_open(const char *name, s32 mode) {
    return 1;
}
}

void aram_dma_done(uaddr request) {
    if (reinterpret_cast<const ARQRequest *>(request)->owner == ask_aram_owner) {
        ask_aram_dma_pending = 0;
    }
}

void aram_dma_setup(u32 aram_addr, s32 size, u32 owner, u32 priority, u32 timeout_ms) {
    ask_aram_base = aram_addr;
    ask_aram_file.remain = size;
    ask_aram_file.pos = 0;
    ask_aram_owner = owner;
    ask_aram_size = ask_aram_file.remain;
    ask_aram_priority = priority;
    ask_aram_timeout = timeout_ms * (__OSBusClock / 4 / 1000);
}

AskAramDmaBuffer ask_aram_dma_buffer;
