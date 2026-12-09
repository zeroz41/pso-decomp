#ifndef PSO_WEAPON_TITEMWEAPONPARMSBLADE_H
#define PSO_WEAPON_TITEMWEAPONPARMSBLADE_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// Weapon class, made by TItemWpnPArms::create.
class TItemWpnPArms : public TItemWeapon {
public:
    virtual ~TItemWpnPArms();
    virtual void draw_held_model();
    TItemWpnPArms(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    // Nonzero on 30% of calls: the blade keeps its photon colour then.
    s32 is_rand_below_threshold();
    s16 get_photon_color_id();
    void set_photon_color_id(s16);
};

#endif
