#ifndef PSO_WEAPON_BAZOOKARECOILSTATE_H
#define PSO_WEAPON_BAZOOKARECOILSTATE_H

// The bazookas' recoil_state: a shot slides the barrel back (barrel_offset to -2), update_weapon
// throws a casing and returns it.
enum bazooka_recoil_state {
    BAZOOKA_RECOIL_AT_REST = 0,
    BAZOOKA_RECOIL_SLIDING_BACK = 1,
    BAZOOKA_RECOIL_RETURNING = 2,
};

#endif
