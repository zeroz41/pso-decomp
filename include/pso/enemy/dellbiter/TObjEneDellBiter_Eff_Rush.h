#ifndef PSO_ENEMY_DELLBITER_TOBJENEDELLBITER_EFF_RUSH_H
#define PSO_ENEMY_DELLBITER_TOBJENEDELLBITER_EFF_RUSH_H
#include "types.h"
#include "pso/system/task/TObject.h"
#include <dolphin/mtx/GeoTypes.h>
class TObjBase;
class TObjAction;

class TObjEneDellBiter_Eff_Rush : public TObject {
public:
    static const char *class_name;
    TObjEneDellBiter_Eff_Rush(TObject *parent, TObjBase *source, TObjAction *recipient, f32 speed);
    virtual ~TObjEneDellBiter_Eff_Rush();
    virtual void render();
    virtual void run_task();
    TObjAction *target;
    Vec direction;
    f32 strength;
    s32 pad_30;
};

LAYOUT_ASSERT(TObjEneDellBiter_Eff_Rush_size, sizeof(TObjEneDellBiter_Eff_Rush) == 0x34);

#endif
