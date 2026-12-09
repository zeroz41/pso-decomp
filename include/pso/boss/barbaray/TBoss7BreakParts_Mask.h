#ifndef PSO_BOSS_BARBARAY_TBOSS7BREAKPARTS_MASK_H
#define PSO_BOSS_BARBARAY_TBOSS7BREAKPARTS_MASK_H
#include "types.h"
#include <dolphin/mtx.h>
#include "pso/boss/barbaray/TBoss7BreakParts_Base.h"

// The body breakup TBoss7DeRolLeC starts (TBoss7DeRolLeC::FLAG_BODY_BREAKUP_REQUESTED): the pieces of archive model 2 fly off
// from the boss's node matrices.
class TBoss7BreakParts_Mask : public TBoss7BreakParts_Base {
public:
    TBoss7BreakParts_Mask(TObject *parent, GC_Mtx *matrices);
    virtual ~TBoss7BreakParts_Mask();
    // Its slots in TBoss7DeRolLeC's load callback table; both do nothing.
    static void load_static_resource();
    static void destroy_instance();
    virtual void run_task();
    virtual void render();
    GC_Mtx *matrices; // the boss's node matrices
    Vec pivot;        // origin transformed by the first matrix; render draws around it
};

LAYOUT_ASSERT(TBoss7BreakParts_Mask_size, sizeof(TBoss7BreakParts_Mask) == 0x3C);

#endif
