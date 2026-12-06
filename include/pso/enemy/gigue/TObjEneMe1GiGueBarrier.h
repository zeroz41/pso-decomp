#ifndef PSO_ENEMY_GIGUE_TOBJENEME1GIGUEBARRIER_H
#define PSO_ENEMY_GIGUE_TOBJENEME1GIGUEBARRIER_H

#include "types.h"
#include "pso/object/base/TObjMotion.h"

struct TObjEneMe1GiGue;

// Each phase plays the motion of the same number.
enum TObjEneMe1GiGueBarrier_phase {
    GIGUE_BARRIER_PHASE_OPEN = 0,
    GIGUE_BARRIER_PHASE_HOLD = 1,
    GIGUE_BARRIER_PHASE_CLOSE = 2,
};

struct TObjEneMe1GiGueBarrier : public TObjMotion {
    TObjEneMe1GiGueBarrier(TObject *parent, TObjEneMe1GiGue *owner);
    virtual ~TObjEneMe1GiGueBarrier();
    TObjEneMe1GiGue *owner;
    u16 owner_id;
    u8 _pad102[0x2];
    TObjEneMe1GiGueBarrier_phase phase;
    s32 timer;
    virtual void render();
    virtual void run_task();
    static TObjEneMe1GiGueBarrier *create(TObject *parent, TObjEneMe1GiGue *owner);
    static void init_global();
    static void free_global();
};

LAYOUT_ASSERT(TObjEneMe1GiGueBarrier_size, sizeof(TObjEneMe1GiGueBarrier) == 0x10C);
#endif
