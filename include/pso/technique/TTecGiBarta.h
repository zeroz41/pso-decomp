#ifndef PSO_TECHNIQUE_TTECGIBARTA_H
#define PSO_TECHNIQUE_TTECGIBARTA_H

#include "types.h"
#include "pso/technique/TTecShoot.h"

class TParticleCtrl;

struct TTecGiBarta : public TTecShoot {
    static const char *class_name;
    TTecGiBarta(TObjBase *source, Vec *pos, Vec *target, s32 level);
    TTecGiBarta(TObjBase *source, Vec *pos, s32 angle, s32 level);
    virtual ~TTecGiBarta();
    virtual void apply_to_target(TObjAction *);
    TParticleCtrl **emitters;
    u16 hitIds[32];
    s32 hitCursor;
    void update_technique_by_phase();
    void create_particles();
    void calc_params();
    static void create(TObjBase *owner, Vec *position, Vec *target, s32 level);
    static void create_ex(TObjBase *owner, Vec *position, s32 angle, s32 level);
    void run_task();
    void render();
};

LAYOUT_ASSERT(TTecGiBarta_size, sizeof(TTecGiBarta) == 0x178);

#endif
