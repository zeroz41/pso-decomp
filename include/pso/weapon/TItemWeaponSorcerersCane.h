#ifndef PSO_WEAPON_TITEMWEAPONSORCERERSCANE_H
#define PSO_WEAPON_TITEMWEAPONSORCERERSCANE_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// TItemWeaponSorcerersCane::scale_state: an attack steps scale_step up to 7, idling steps it back to 0.
enum TItemWeaponSorcerersCane_scale_state {
    SORCERERS_CANE_SCALE_AT_LAST_STEP = 0,
    SORCERERS_CANE_SCALE_STEPPING_UP = 1,
    SORCERERS_CANE_SCALE_STEPPING_DOWN = 2,
    SORCERERS_CANE_SCALE_AT_FIRST_STEP = 3,
};

class TItemWeaponSorcerersCane : public TItemWeapon {
public:
    virtual ~TItemWeaponSorcerersCane();
    virtual void update_idle();
    virtual void update_attack();
    virtual void update_weapon();
    virtual void on_equipped();
    virtual void on_unequipped();
    virtual void transform_model_node();
    TItemWeaponSorcerersCane(TObject *parent, u8 *item);
    static TItem *create(u8 *item);
    s32 scale_step;  // 0..7, index into the cane's x/y/z scale tables (transform_model_node)
    s16 cached_tp;   // owner TP last seen by update_weapon; -1 to resync
    s16 scale_state; // TItemWeaponSorcerersCane_scale_state
};

// Eight x/y/z scales, indexed by scale_step.
struct CaneScaleTable {
    Vec value;
    Vec remaining[7];
};

#endif
