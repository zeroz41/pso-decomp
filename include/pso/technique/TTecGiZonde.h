#ifndef PSO_TECHNIQUE_TTECGIZONDE_H
#define PSO_TECHNIQUE_TTECGIZONDE_H

#include "types.h"
#include "pso/technique/TTecShoot.h"
#include "pso/player/TargetCursorList.h"

struct TTecGiZonde : public TTecShoot {
    TTecGiZonde(TObjBase *source, Vec *pos, TargetCursorList *targets, s32 level);
    virtual ~TTecGiZonde();
    virtual void apply_to_target(TObjAction *);
    s32 find_chain_targets();
    static void create(TObjBase *caster, Vec *pos, TargetCursorList *targets, s32 level);
    void run_task();
    void init_parameters();
    TargetCursorList targetList; // copy_technique_target_list fills it from the list create() is handed
    void deliver_chain_hits();
};

LAYOUT_ASSERT(TTecGiZonde_size, sizeof(TTecGiZonde) == 0x18C);
#endif
