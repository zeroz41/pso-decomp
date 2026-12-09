#ifndef PSO_WEAPON_TITEMWEAPONHUGEBATTLEFAN_H
#define PSO_WEAPON_TITEMWEAPONHUGEBATTLEFAN_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include <dolphin/mtx/GeoTypes.h>

// Weapon class (old ctor name init_state_vector), made by
// TItemWpnBigHarisen::create.
class TItemWpnBigHarisen : public TItemWeapon {
public:
    virtual ~TItemWpnBigHarisen();
    virtual void transform_model_node();
    virtual void update_weapon();
    TItemWpnBigHarisen(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual void emit_marker_effects();
    Vec scale; // scale_current_matrix of model 1; y drops to 0.1 on the special, regrows
};

#endif
