#ifndef PSO_WEAPON_TITEMWEAPONSORCERERSCANE_H
#define PSO_WEAPON_TITEMWEAPONSORCERERSCANE_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

class TItemWeaponSorcerersCane : public TItemWeapon {
public:
    // scale_state: an attack steps scale_step up to 7, idling steps it back to 0.
    enum scale_state_id {
        SCALE_AT_LAST_STEP = 0,
        SCALE_STEPPING_UP = 1,
        SCALE_STEPPING_DOWN = 2,
        SCALE_AT_FIRST_STEP = 3,
    };

    virtual ~TItemWeaponSorcerersCane();
    virtual void update_idle();
    virtual void update_attack();
    virtual void update_weapon();
    virtual void on_equipped();
    virtual void on_unequipped();
    virtual void transform_model_node();
    TItemWeaponSorcerersCane(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    s32 scale_step;  // 0..7, index into the cane's x/y/z scale tables (transform_model_node)
    s16 cached_tp;   // owner TP last seen by update_weapon; -1 to resync
    s16 scale_state; // scale_state_id
};

// Eight x/y/z scales, indexed by scale_step.
struct CaneScaleTable {
    Vec value;
    Vec remaining[7];
};

#endif
