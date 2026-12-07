#ifndef PSO_WEAPON_TITEMWEAPONSRANKBAZOOKA_H
#define PSO_WEAPON_TITEMWEAPONSRANKBAZOOKA_H
#include "types.h"
#include "pso/weapon/TItemWeaponSRank.h"
#include "pso/weapon/BazookaRecoilState.h"

// The S-rank bazooka-type weapon class: after a shot
// (start_attack_effect) update_weapon slides the barrel back and returns it.
class TItemWeaponSRankBazooka : public TItemWeaponSRank {
public:
    virtual void transform_model_node();
    virtual void update_weapon();
    TItemWeaponSRankBazooka(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual void start_attack_effect();
    virtual ~TItemWeaponSRankBazooka();
    f32 barrel_offset; // translate_matrix y offset in transform_model_node, 0 to -2
    bazooka_recoil_state recoil_state;
};

#endif
