#ifndef PSO_BOSS_GALGRYPHON_TOBJBOSS5PILLARCTRL_H
#define PSO_BOSS_GALGRYPHON_TOBJBOSS5PILLARCTRL_H

#include "types.h"
#include <dolphin/mtx/GeoTypes.h>
#include "pso/boss/galgryphon/TObjBoss5Common.h"
#include "pso/system/task/TObject.h"

struct DragonAttackParams;
struct TObjBoss5Pillar;

// Creates one TObjBoss5Pillar at each child node of the boss's model 2.
struct TObjBoss5PillarCtrl : public TObject, public TObjBoss5Common {
    TObjBoss5PillarCtrl(TObject *parent);
    virtual ~TObjBoss5PillarCtrl();
    virtual void render();
    virtual void run_task();
    static TObjBoss5PillarCtrl *create(TObject *parent);
    static void free_resources();
    static void load_resources();
    void trigger_pillars_in_range(const Vec *pos, const DragonAttackParams *params);

    s32 count;
    TObjBoss5Pillar **pillars;
    static const char *name;
};

LAYOUT_ASSERT(TObjBoss5PillarCtrl_size, sizeof(TObjBoss5PillarCtrl) == 0x24);
#endif
