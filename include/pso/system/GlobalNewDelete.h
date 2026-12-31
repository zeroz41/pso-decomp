#ifndef PSO_SYSTEM_GLOBALNEWDELETE_H
#define PSO_SYSTEM_GLOBALNEWDELETE_H

#include "types.h"
#include "pso/system/task/TObject.h"

struct TQuestVmDownLoadServer;
struct CameraParams;

// The demo cameras, picked by demo_camera_index; TCamSetEditor orbits the
// eye of the current one.
extern CameraParams *demo_camera_params_table[16];

void init_quest_vm_stub(void);
u8 *alloc_zeroed_array(s32 count, s32 size);

void debug_printf(const char *format, ...);

class TMallocInfo : public TObject {
public:
    TMallocInfo() : TObject(0) {}

    virtual ~TMallocInfo() {}
};

void debug_print(const char *text);

#endif
