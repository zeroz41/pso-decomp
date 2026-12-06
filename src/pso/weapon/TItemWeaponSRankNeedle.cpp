#include "pso/weapon/shoot/TItemShootModel.h"
#include "types.h"
#include "pso/weapon/TItemWeaponSRankPunch.h"
#include "pso/weapon/TItemWeaponSRankNeedle.h"
#include "pso/player/TObjPlayer.h"
#include "pso/effect/item/TItemEffNeedle.h"
#include "pso/item/TItem.h"
#include "pso/system/task/TMainTask.h"
#include "AngleUnits.h"

// The spread of the five needles (launch_shot angles).
const s32 needle_spread_angles[6] = {
    0, ANGLE_DEGREES(12), -ANGLE_DEGREES(12), ANGLE_DEGREES(25), -ANGLE_DEGREES(25), 0
};

TItemWeaponSRankNeedle::~TItemWeaponSRankNeedle() {}

TItem *TItemWeaponSRankNeedle::create(u8 *item) {
    if (item != NULL) {
        return new TItemWeaponSRankNeedle(tl_05, item);
    }
    return NULL;
}

TItemWeaponSRankNeedle::TItemWeaponSRankNeedle(TObject *parent, u8 *item) : TItemWeaponSRank(parent, item) {
    set_weapon_flags(WEAPON_FLAG_NO_DEFAULT_ATTACK);
    hit_callback = (WeaponHitCallback)spawn_target_needle;
    impact_callback = spawn_needle_wall_impact;
    shot_callback = TItemShootModel::create_shoot_model;
}

void TItemWeaponSRankNeedle::emit_marker_effects() {
    Vec pos;
    debug_weapon_attack_hook();
    get_joint_position(1, &pos);
    launch_shot(&pos, 0, needle_spread_angles[0], 1);
    get_joint_position(1, &pos);
    launch_shot(&pos, 1, needle_spread_angles[1], 1);
    get_joint_position(1, &pos);
    launch_shot(&pos, 2, needle_spread_angles[2], 1);
    get_joint_position(1, &pos);
    launch_shot(&pos, 3, needle_spread_angles[3], 1);
    get_joint_position(1, &pos);
    launch_shot(&pos, 4, needle_spread_angles[4], 1);
}
