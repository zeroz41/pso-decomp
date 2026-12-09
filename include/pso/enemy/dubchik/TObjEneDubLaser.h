#ifndef PSO_ENEMY_DUBCHIK_TOBJENEDUBLASER_H
#define PSO_ENEMY_DUBCHIK_TOBJENEDUBLASER_H
#include "types.h"
#include "pso/system/task/TObject.h"
#include <dolphin/mtx.h>

class TParticleCtrl;
class TObjPlayer;
class TObjBase;

// The shot a TObjEneDubchik fires (TObjEneDubchik::update_shoot news one): it flies straight
// along the shooter's heading, stops at a wall or after 150 units, and hits the first
// player it passes within 7 units of.
class TObjEneDubLaser : public TObject {
public:
    TObjEneDubLaser(Vec *start, s32 angle, TObjBase *source, s32 power);
    virtual ~TObjEneDubLaser();
    virtual void run_task();
    void try_hit_target(TObjPlayer *player);
    Vec pos;
    Vec prev_pos; // where the last wall check (every 4th frame) started
    Vec velocity; // 7 units a frame along the shooter's heading
    u8 pad_40[0x18];
    f32 distance; // how far it has flown
    TParticleCtrl *particle;
    s32 frame;
    TObjBase *source; // the shooter, passed to receive_direct_attack
    s32 power;
};

LAYOUT_ASSERT(TObjEneDubLaser_size, sizeof(TObjEneDubLaser) == 0x6C);

#endif
