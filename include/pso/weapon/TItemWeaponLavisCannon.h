#ifndef PSO_WEAPON_TITEMWEAPONLAVISCANNON_H
#define PSO_WEAPON_TITEMWEAPONLAVISCANNON_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// Lavis shot weapon class (old ctor name init_state_object): its special
// drains 5% of the owner's HP. Made by TItemWpnOriginalSaber::create.
class TItemWpnOriginalSaber : public TItemWeapon {
public:
    virtual ~TItemWpnOriginalSaber();
    virtual void transform_model_node();
    virtual void emit_marker_effects();
    TItemWpnOriginalSaber(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    s32 rotation_z; // rotate_matrix_z angle of the model hook, spun there
};

#endif
