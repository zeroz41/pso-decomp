#include "types.h"
#include <dolphin/ar.h>
#include <dolphin/os/OSCache.h>
#include "pso/system/GbaAramCache.h"
#include "pso/system/TJoyBootCache.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/task/TObject.h"
#include "pso/system/MallocLoadFilePrc.h"

ARQRequest ad_warning_arq_request;
u32 ad_warning_aram_base;
u32 TJoyBootCache::aram_capacity;
s32 warning_aram_load_done_flag;
int TJoyBootCache::aram_alloc_size;
int lobby_count_value;
s32 aram_request_busy_flag;

void clear_aram_request_busy(uaddr request) {
    aram_request_busy_flag = 0;
}

void TJoyBootCache::init_heap() {
    aram_capacity = 0x80000;
    ad_warning_aram_base = ARAlloc(0x80000);
    aram_alloc_size = 0;
    warning_aram_load_done_flag = 0;
    lobby_count_value = 0;
}

void reset_aram_state(void) {
    TJoyBootCache::aram_capacity = 0;
    ad_warning_aram_base = 0;
    TJoyBootCache::aram_alloc_size = 0;
    warning_aram_load_done_flag = 0;
    lobby_count_value = 0;
}

void TJoyBootCache::create() {
    new TJoyBootCache(tl_00);
}

TJoyBootCache::TJoyBootCache(TObject *parent) : TObject(parent) {
    state = JOY_BOOT_CACHE_STATE_START;
}

TJoyBootCache::~TJoyBootCache() {}

s32 TJoyBootCache::post_aram_request(void *buf, int size) {
    u32 aligned = (size + 0x1F) & ~0x1F;
    aram_alloc_size = size;
    if (aligned > aram_capacity) {
        return 0;
    }
    DCFlushRange(buf, aligned);
    aram_request_busy_flag = 1;
    ARQPostRequest(&ad_warning_arq_request, 4, 0, 1, reinterpret_cast<uaddr>(buf), ad_warning_aram_base, aligned,
                   clear_aram_request_busy);
    return 1;
}

int get_aligned_aram_alloc_size(void) {
    return (TJoyBootCache::aram_alloc_size + 0x1F) & ~0x1F;
}

int TJoyBootCache::get_alloc_size() {
    return aram_alloc_size;
}

s32 TJoyBootCache::load_from_aram_sync(void *buf) {
    u32 size;
    if (warning_aram_load_done_flag == 0) {
        return 0;
    }
    size = (aram_alloc_size + 0x1F) & ~0x1F;
    DCInvalidateRange(buf, size);
    aram_request_busy_flag = 1;
    ARQPostRequest(&ad_warning_arq_request, 4, 1, 1, ad_warning_aram_base, reinterpret_cast<uaddr>(buf), size,
                   clear_aram_request_busy);
    for (;;) {
        if (aram_request_busy_flag == 0) {
            break;
        }
        run_frame();
    }
    DCInvalidateRange(buf, size);
    return 1;
}

void TJoyBootCache::run_task() {
    static void (TJoyBootCache::*tbl[4])() = {
        &TJoyBootCache::enter_request_state,
        &TJoyBootCache::request_aram_load_state,
        &TJoyBootCache::wait_aram_request,
        &TJoyBootCache::destroy,
    };
    (this->*tbl[state])();
}

void TJoyBootCache::enter_request_state() {
    state = JOY_BOOT_CACHE_STATE_REQUEST;
}

void TJoyBootCache::request_aram_load_state() {
    QuestDownloadRecord *file = get_quest_download_file_header();
    if (file != NULL) {
        s32 size = file->size;
        if (size > 0) {
            u8 *data = file->data;
            if (data != NULL && post_aram_request(data, size) != 0) {
                state = JOY_BOOT_CACHE_STATE_WAIT;
                return;
            }
        }
    }
    state = JOY_BOOT_CACHE_STATE_DESTROY;
}

void TJoyBootCache::wait_aram_request() {
    if (aram_request_busy_flag == 0) {
        state = JOY_BOOT_CACHE_STATE_DESTROY;
        warning_aram_load_done_flag = 1;
    }
}

void TJoyBootCache::destroy() {
    queue_destruction();
}

void reset_warning_aram_cache(void) {
    TJoyBootCache::aram_alloc_size = 0;
    warning_aram_load_done_flag = 0;
}
