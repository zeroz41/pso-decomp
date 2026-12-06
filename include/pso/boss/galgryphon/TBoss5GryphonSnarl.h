#ifndef PSO_BOSS_GALGRYPHON_TBOSS5GRYPHONSNARL_H
#define PSO_BOSS_GALGRYPHON_TBOSS5GRYPHONSNARL_H
#include "pso/system/task/TObject.h"
#include "pso/system/vector.h"
#include <stddef.h>

// TBoss5GryphonSnarl::state.
enum TBoss5GryphonSnarl_state {
    GRYPHON_SNARL_STATE_EXPANDING = 0, // the ring of particles grows and hits, for 30 frames
    GRYPHON_SNARL_STATE_ENDING = 1,    // 30 more frames, then queue_destruction
};

class TBoss5GryphonSnarl : public TObject {
public:
    TBoss5GryphonSnarl(TObject *parent, Vec *origin);
    virtual ~TBoss5GryphonSnarl();
    virtual void run_task();
    virtual void render();
    static void release_effect_table(); // TBoss5Gryphon::cleanup's counterpart, empty
    static void select_effect_table();  // load_boss5_gryphon_resources picks the effect ids
    TBoss5GryphonSnarl_state state;
    TObject *children_20[32];
    TObject *children_a0[32];
    Vec position;
    s32 frame;

public:
    static const char *name;
    static s32 *effect_table;
};

LAYOUT_ASSERT(TBoss5GryphonSnarlChildren20, offsetof(TBoss5GryphonSnarl, children_20) == 0x20);
LAYOUT_ASSERT(TBoss5GryphonSnarlChildrenA0, offsetof(TBoss5GryphonSnarl, children_a0) == 0xA0);
LAYOUT_ASSERT(TBoss5GryphonSnarlPosition, offsetof(TBoss5GryphonSnarl, position) == 0x120);
LAYOUT_ASSERT(TBoss5GryphonSnarlSize, sizeof(TBoss5GryphonSnarl) == 0x130);

void free_boss5_common_assets(void);

#endif
