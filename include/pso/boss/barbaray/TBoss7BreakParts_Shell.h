#ifndef PSO_BOSS_BARBARAY_TBOSS7BREAKPARTS_SHELL_H
#define PSO_BOSS_BARBARAY_TBOSS7BREAKPARTS_SHELL_H
#include "types.h"
#include "pso/boss/barbaray/TBoss7BreakParts_Base.h"

// The breakup a TBoss7Joint starts: the pieces of its node (by joint index) of archive model 3.
class TBoss7BreakParts_Shell : public TBoss7BreakParts_Base {
public:
    TBoss7BreakParts_Shell(TObject *parent, Vec *position, s32 index);
    virtual ~TBoss7BreakParts_Shell();
    // Its slots in TBoss7DeRolLeC's load callback table; both do nothing.
    static void load_static_resource();
    static void destroy_instance();
    void scale_node_positions();
    virtual void run_task();
    virtual void render();
};

LAYOUT_ASSERT(TBoss7BreakParts_Shell_size, sizeof(TBoss7BreakParts_Shell) == 0x2C);

#endif
