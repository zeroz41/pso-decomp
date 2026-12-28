#ifndef PSO_SYSTEM_TJOYBOOTCACHE_H
#define PSO_SYSTEM_TJOYBOOTCACHE_H
#include "types.h"
#include "pso/system/task/TObject.h"

// The upload's steps (TJoyBootCache::state); run_task calls the handler of each.
enum TJoyBootCache_state {
    JOY_BOOT_CACHE_STATE_START = 0,   // enter_request_state
    JOY_BOOT_CACHE_STATE_REQUEST = 1, // request_aram_load_state: posts the downloaded file to ARAM
    JOY_BOOT_CACHE_STATE_WAIT = 2,    // wait_aram_request
    JOY_BOOT_CACHE_STATE_DESTROY = 3, // destroy: done, or there was no file to post
};

// The task create starts: it copies the downloaded .gba file into the ARAM block
// init_heap reserved, one run_task step per state. The static members are the cache
// itself: the block's size and the size of the file held in it.
class TJoyBootCache : public TObject {
public:
    static int aram_alloc_size;
    static u32 aram_capacity;
    TJoyBootCache(TObject *parent);
    virtual ~TJoyBootCache();
    virtual void run_task();
    void enter_request_state();
    void request_aram_load_state();
    void wait_aram_request();
    void destroy();
    TJoyBootCache_state state; // 0x1C
    static void create();
    static void init_heap();
    static s32 load_from_aram_sync(void *buf);
    static int get_alloc_size();
    static s32 post_aram_request(void *buf, int size);
};

LAYOUT_ASSERT(TJoyBootCache_size, sizeof(TJoyBootCache) == 0x20);

#endif
