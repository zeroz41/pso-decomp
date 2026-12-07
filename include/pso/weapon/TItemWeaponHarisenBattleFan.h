#ifndef PSO_WEAPON_TITEMWEAPONHARISENBATTLEFAN_H
#define PSO_WEAPON_TITEMWEAPONHARISENBATTLEFAN_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Harisen Battle Fan weapon class: emit_marker_effects
// flattens the model, update_weapon grows it back. Made by
// TItemWeaponHarisenBattleFan::create.
class TItemWeaponHarisenBattleFan : public TItemWeapon {
public:
    virtual void transform_model_node();
    virtual void emit_marker_effects();
    virtual void update_weapon();
    virtual ~TItemWeaponHarisenBattleFan();
    TItemWeaponHarisenBattleFan(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    Vec scale; // model scale (scale_current_matrix); y is animated
};

#endif
