#ifndef PSO_BOSS_TBOSS3VOLOPTMUSICTRIGGER_H
#define PSO_BOSS_TBOSS3VOLOPTMUSICTRIGGER_H

#include "types.h"
#include "pso/system/task/TObject.h"

class TBoss3VoloptBgmChange : public TObject {
public:
    TBoss3VoloptBgmChange();
    virtual ~TBoss3VoloptBgmChange();
    virtual void run_task();
};

LAYOUT_ASSERT(TBoss3VoloptBgmChange_size, sizeof(TBoss3VoloptBgmChange) == 0x1C);

#endif
