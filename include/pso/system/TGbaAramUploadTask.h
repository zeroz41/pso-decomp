#ifndef PSO_SYSTEM_TGBAARAMUPLOADTASK_H
#define PSO_SYSTEM_TGBAARAMUPLOADTASK_H
#include "types.h"
#include "pso/system/task/TObject.h"

// The upload's steps (TGbaAramUploadTask::state); run_task calls the handler of each.
enum TGbaAramUploadTask_state {
    GBA_ARAM_UPLOAD_STATE_START = 0,   // enter_request_state
    GBA_ARAM_UPLOAD_STATE_REQUEST = 1, // request_aram_load_state: posts the downloaded file to ARAM
    GBA_ARAM_UPLOAD_STATE_WAIT = 2,    // wait_aram_request
    GBA_ARAM_UPLOAD_STATE_DESTROY = 3, // destroy: done, or there was no file to post
};

// The task TAdWarningBaseGC::create starts: it copies the downloaded .gba file
// into the ARAM block init_heap reserved, one run_task step per state.
class TGbaAramUploadTask : public TObject {
public:
    TGbaAramUploadTask(TObject *parent);
    virtual ~TGbaAramUploadTask();
    virtual void run_task();
    void enter_request_state();
    void request_aram_load_state();
    void wait_aram_request();
    void destroy();
    TGbaAramUploadTask_state state; // 0x1C
};

LAYOUT_ASSERT(TGbaAramUploadTask_size, sizeof(TGbaAramUploadTask) == 0x20);

#endif
