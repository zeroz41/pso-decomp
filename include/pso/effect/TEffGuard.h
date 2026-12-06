#ifndef PSO_TEFFGUARD_H
#define PSO_TEFFGUARD_H
#include "pso/effect/TEffect.h"

// TEffGuard::state: spawn the particles once, then end 60 frames later.
enum TEffGuard_state {
    EFF_GUARD_SPAWN_PARTICLES,
    EFF_GUARD_EXPIRE,
};

class TEffGuard : public TEffect {
public:
    TEffGuard(const Vec *position);
    virtual ~TEffGuard();
    virtual void run_task();

    static void create(Vec *position);
    static const char *class_name;

    s32 state; // TEffGuard_state
};

LAYOUT_ASSERT(GuardEffectSize, sizeof(TEffGuard) == 0x74);
LAYOUT_ASSERT(GuardEffectStateOffset, offsetof(TEffGuard, state) == 0x70);
#endif
