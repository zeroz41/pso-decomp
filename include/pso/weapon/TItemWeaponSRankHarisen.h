#ifndef PSO_WEAPON_TITEMWEAPONSRANKHARISEN_H
#define PSO_WEAPON_TITEMWEAPONSRANKHARISEN_H
#include "types.h"
#include "pso/weapon/TItemWeaponSRank.h"

// The S-rank Harisen weapon class, the S-rank form of
// TItemWpnHarisen: start_attack_effect flattens the fan, update_weapon grows it back.
class TItemWpnOnHarisen : public TItemWpnOriginalName {
public:
    virtual void transform_model_node();
    virtual void start_attack_effect();
    virtual void update_weapon();
    virtual ~TItemWpnOnHarisen();
    TItemWpnOnHarisen(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    Vec scale; // model scale (scale_current_matrix); y is animated
};

#endif
