#ifndef PSO_UI_HUD_TLOC_LISTCLEAR_H
#define PSO_UI_HUD_TLOC_LISTCLEAR_H
#include "types.h"
#include "pso/ui/hud/LockOnTask.h"

class TLOC_ListClear : public LockOnTask {
public:
    TLOC_ListClear(TObject *parent, u16 id);
    virtual ~TLOC_ListClear();
    virtual void run_task();
};

LAYOUT_ASSERT(TLOC_ListClear_size, sizeof(TLOC_ListClear) == 0x24);

#endif
