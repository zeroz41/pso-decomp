#ifndef PSO_WEAPON_TITEMWEAPONDRILLLAUNCHER_H
#define PSO_WEAPON_TITEMWEAPONDRILLLAUNCHER_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// Made by TItemWeaponDrillLauncher::create.
class TItemWeaponDrillLauncher : public TItemWeapon {
public:
    // recoil_phase: a shot swings the launcher back (recoil_angle to -70 degrees), then it returns.
    enum recoil_phase_id {
        RECOIL_AT_REST = 0,
        RECOIL_RETURNING = 1,
        RECOIL_SWINGING_BACK = 2,
        RECOIL_BACK = 3,
    };

    TItemWeaponDrillLauncher(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWeaponDrillLauncher();
    virtual void transform_model_node();
    virtual void emit_marker_effects();
    virtual void update_weapon();
    s32 projectile_visible; // drill_launcher_return_timer sets it back
    s32 projectile_spin;
    s32 recoil_angle; // rotate_matrix_z in transform_model_node
    recoil_phase_id recoil_phase;
};

#endif
