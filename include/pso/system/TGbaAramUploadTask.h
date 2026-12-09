#ifndef PSO_SYSTEM_TGBAARAMUPLOADTASK_H
#define PSO_SYSTEM_TGBAARAMUPLOADTASK_H
#include "types.h"
#include "pso/system/task/TObject.h"

// The upload's steps (TJoyBootCache::state); run_task calls the handler of each.
enum TJoyBootCache_state {
    JOY_BOOT_CACHE_STATE_START = 0,   // enter_request_state
    JOY_BOOT_CACHE_STATE_REQUEST = 1, // request_aram_load_state: posts the downloaded file to ARAM
    JOY_BOOT_CACHE_STATE_WAIT = 2,    // wait_aram_request
    JOY_BOOT_CACHE_STATE_DESTROY = 3, // destroy: done, or there was no file to post
};

// The task TAdWarningBaseGC::create starts: it copies the downloaded .gba file
// into the ARAM block init_heap reserved, one run_task step per state.
class TJoyBootCache : public TObject {
public:
    TJoyBootCache(TObject *parent);
    virtual ~TJoyBootCache();
    virtual void run_task();
    void enter_request_state();
    void request_aram_load_state();
    void wait_aram_request();
    void destroy();
    TJoyBootCache_state state; // 0x1C
};

LAYOUT_ASSERT(TJoyBootCache_size, sizeof(TJoyBootCache) == 0x20);

#endif
