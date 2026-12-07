#ifndef PSO_TEFFHIT_H
#define PSO_TEFFHIT_H
#include "pso/effect/TEffect.h"

class TEffHit : public TEffect {
public:
    // state: spawn the particles once, then end 60 frames later.
    enum state_id {
        STATE_SPAWN_PARTICLES,
        STATE_EXPIRE,
    };

    TEffHit(const Vec *position);
    virtual ~TEffHit();
    virtual void run_task();
    static const char *class_name;
    static void create(const Vec *position);

    s32 state; // state_id
};

LAYOUT_ASSERT(HitEffectSize, sizeof(TEffHit) == 0x74);
LAYOUT_ASSERT(HitEffectStateOffset, offsetof(TEffHit, state) == 0x70);
#endif
