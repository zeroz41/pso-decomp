#ifndef PSO_WEAPON_TITEMWEAPONSBEATSBLADE_H
#define PSO_WEAPON_TITEMWEAPONSBEATSBLADE_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// Weapon class (old ctor name init_state_1f8): idle swings
// rotation_x up to 60 degrees, attack back to 0; the model hook (slot 60) turns the
// models after the first by it. Made by TItemWpnSBeat::create.
class TItemWpnSBeat : public TItemWeapon {
public:
    virtual ~TItemWpnSBeat();
    virtual void transform_model_node();
    virtual void update_idle();
    TItemWpnSBeat(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual void update_attack();
    s32 rotation_x; // rotate_matrix_x angle of the model hook
};

#endif
