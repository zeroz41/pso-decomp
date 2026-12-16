#ifndef PSO_BOSS_DEROLLE_TBOSS2PHOTONBULLET_H
#define PSO_BOSS_DEROLLE_TBOSS2PHOTONBULLET_H

#include "types.h"
#include "pso/enemy/dd/TObjEneDD_Damage.h"
#include "pso/boss/derolle/TBoss2DeRolLe_Define.h"

class TParticleCtrl;

class TBoss2PhotonBullet : public TObjEneDD_Damage, public TBoss2DeRolLe_Define {
public:
    TBoss2PhotonBullet(TObject *parent, TObjBase *owner, Vec *pos, Vec *dir, f32 speed);
    virtual ~TBoss2PhotonBullet();
    virtual void run_task();
    virtual void render();

    f32 speed;
    Vec aim;
    Vec travel;
    Vec shadow_pos;
    s32 age;
    u32 grounded;
    f32 fall;
    TParticleCtrl *effect;
    static const char *name;
};

LAYOUT_ASSERT(TBoss2PhotonBullet_size, sizeof(TBoss2PhotonBullet) == 0xE8);

#endif
