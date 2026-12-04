#ifndef PSO_UI_HUD_TLOC_START_H
#define PSO_UI_HUD_TLOC_START_H
#include "types.h"
#include "pso/ui/hud/LockOnTask.h"

class TLOC_Start : public LockOnTask {
public:
    TLOC_Start(TObject *parent, u16 id);
    virtual ~TLOC_Start();
    virtual void run_task();
};

LAYOUT_ASSERT(TLOC_Start_size, sizeof(TLOC_Start) == 0x24);

#endif
