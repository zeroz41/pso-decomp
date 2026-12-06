#ifndef PSO_TEFFHIT_H
#define PSO_TEFFHIT_H
#include "pso/effect/TEffect.h"

// TEffHit::state: spawn the particles once, then end 60 frames later.
enum TEffHit_state {
    EFF_HIT_SPAWN_PARTICLES,
    EFF_HIT_EXPIRE,
};

class TEffHit : public TEffect {
public:
    TEffHit(const Vec *position);
    virtual ~TEffHit();
    virtual void run_task();
    static const char *class_name;
    static void create(const Vec *position);

    s32 state; // TEffHit_state
};

LAYOUT_ASSERT(HitEffectSize, sizeof(TEffHit) == 0x74);
LAYOUT_ASSERT(HitEffectStateOffset, offsetof(TEffHit, state) == 0x70);
#endif
