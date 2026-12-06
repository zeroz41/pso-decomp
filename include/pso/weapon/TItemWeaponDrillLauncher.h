#ifndef PSO_WEAPON_TITEMWEAPONDRILLLAUNCHER_H
#define PSO_WEAPON_TITEMWEAPONDRILLLAUNCHER_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// recoil_phase: a shot swings the launcher back (recoil_angle to -70 degrees), then it returns.
enum TItemWeaponDrillLauncher_recoil_phase {
    DRILL_RECOIL_AT_REST = 0,
    DRILL_RECOIL_RETURNING = 1,
    DRILL_RECOIL_SWINGING_BACK = 2,
    DRILL_RECOIL_BACK = 3,
};

// Made by TItemWeaponDrillLauncher::create.
class TItemWeaponDrillLauncher : public TItemWeapon {
public:
    TItemWeaponDrillLauncher(TObject *parent, u8 *item);
    static TItem *create(u8 *item);
    virtual ~TItemWeaponDrillLauncher();
    virtual void transform_model_node();
    virtual void emit_marker_effects();
    virtual void update_weapon();
    s32 projectile_visible; // drill_launcher_return_timer sets it back
    s32 projectile_spin;
    s32 recoil_angle; // rotate_matrix_z in transform_model_node
    TItemWeaponDrillLauncher_recoil_phase recoil_phase;
};

#endif
