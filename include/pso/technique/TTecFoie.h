#ifndef PSO_TECHNIQUE_TTECFOIE_H
#define PSO_TECHNIQUE_TTECFOIE_H

#include "types.h"
#include "pso/technique/TTecShoot.h"
#include "pso/technique/TechniqueEmitterTable.h"
#include "pso/technique/TechniqueLevelTier.h"

struct TTecFoie : public TTecShoot {
    static const char *name;
    static const TechniqueEmitterSourceTable emitter_bands[TECHNIQUE_LEVEL_TIER_COUNT];
    TTecFoie(TObjBase *source, Vec *pos, Vec *target, s32 level);
    TTecFoie(TObjBase *source, Vec *pos, s32 angle, s32 level);
    virtual ~TTecFoie();
    virtual void apply_to_target(TObjAction *);
    virtual void spawn_miss_effect();
    void play_foie_cast_sound();
    void run_task();
    void render();
    void create_particle_emitters();
    void init_projectile_params();
    static void create_ex(TObjBase *source, Vec *origin, Vec *aim, s32 level);
    static void create(TObjBase *source, Vec *origin, s32 angle, s32 level);
    void **emitters; // the particle emitters of the band, queued for destruction with it
};

LAYOUT_ASSERT(TTecFoie_size, sizeof(TTecFoie) == 0x134);
#endif
