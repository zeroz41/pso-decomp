#ifndef PSO_ENEMY_GIGUE_TOBJENEME1GIGUEHOMINGSHOT_H
#define PSO_ENEMY_GIGUE_TOBJENEME1GIGUEHOMINGSHOT_H
#include "types.h"
#include "pso/system/NinjaTypes.h"
#include "pso/object/base/TObjMotion.h"

class TParticleCtrl;

// GiGue's homing shot: waits `timer` frames, then flies from *start toward target_id and hits it
// (made by TObjEneMe1GiGue; it overrides only the dtor and run_task).
class TObjEneMe1GiGueBomb : public TObjColli {
public:
    enum state_id {
        STATE_WAIT = 0,
        STATE_FLY = 1,
    };

    TObjEneMe1GiGueBomb(Vec *start, u16 target_id, Angle3 *angles, s32 delay, s32 double_hit, u16 src_id);
    virtual ~TObjEneMe1GiGueBomb();
    virtual void run_task();
    Vec pos;
    Vec prev;
    Vec vel;
    u8 pad_D0[0x18];
    f32 pad_e8;
    s32 timer;
    Vec *start;
    f32 speed;
    TParticleCtrl *ptcl0;
    TParticleCtrl *ptcl1;
    state_id state;
    s32 double_hit; // 1: a second ATTACK_KIND_CONFUSE hit follows
    u16 target_id;
    u16 src_id;
};

LAYOUT_ASSERT(TObjEneMe1GiGueBomb_size, sizeof(TObjEneMe1GiGueBomb) == 0x10C);

#endif
