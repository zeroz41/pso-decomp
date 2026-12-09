#ifndef PSO_BOSS_TBOSS1DRAGONATTACKCOLLIDER_H
#define PSO_BOSS_TBOSS1DRAGONATTACKCOLLIDER_H
#include "types.h"
#include "pso/enemy/dd/TObjEneDD_Damage.h"

class TBoss1Dragon_FreezeDamage : public TObjEneDD_Damage {
public:
    TBoss1Dragon_FreezeDamage(TObject *parent, TObjBase *owner);
    virtual ~TBoss1Dragon_FreezeDamage();
    virtual void apply_hit_if_active(TObjAction *target, const f32 *recoil);
    virtual void area_attack_receive_direct(TObjAction *target, const f32 *recoil, DirectAttackPayload *attack);
};

LAYOUT_ASSERT(TBoss1Dragon_FreezeDamage_size, sizeof(TBoss1Dragon_FreezeDamage) == 0xB0);

#endif
