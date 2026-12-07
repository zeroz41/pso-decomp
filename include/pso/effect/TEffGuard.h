#ifndef PSO_TEFFGUARD_H
#define PSO_TEFFGUARD_H
#include "pso/effect/TEffect.h"

class TEffGuard : public TEffect {
public:
    // state: spawn the particles once, then end 60 frames later.
    enum state_id {
        STATE_SPAWN_PARTICLES,
        STATE_EXPIRE,
    };

    TEffGuard(const Vec *position);
    virtual ~TEffGuard();
    virtual void run_task();

    static void create(Vec *position);
    static const char *class_name;

    s32 state; // state_id
};

LAYOUT_ASSERT(GuardEffectSize, sizeof(TEffGuard) == 0x74);
LAYOUT_ASSERT(GuardEffectStateOffset, offsetof(TEffGuard, state) == 0x70);
#endif
