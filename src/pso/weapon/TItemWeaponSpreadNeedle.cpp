#include "pso/weapon/shoot/TItemShootModel.h"
#include "types.h"
#include "pso/weapon/TItemWeaponSpreadNeedle.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/effect/item/TItemEffNeedle.h"
#include "pso/system/task/TMainTask.h"
#include "AngleUnits.h"

// launch_shot angles of the five shots (straight, then two pairs fanned out).
const s32 five_joint_shot_angle_table[5] = { 0, ANGLE_DEGREES(12), -ANGLE_DEGREES(12), ANGLE_DEGREES(25),
                                             -ANGLE_DEGREES(25) };

TItemWeaponSpreadNeedle::~TItemWeaponSpreadNeedle() {}

TItem *TItemWeaponSpreadNeedle::create(u8 *item) {
    if (item != NULL) {
        return new TItemWeaponSpreadNeedle(tl_05, item);
    }
    return NULL;
}

TItemWeaponSpreadNeedle::TItemWeaponSpreadNeedle(TObject *parent, u8 *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_NO_DEFAULT_ATTACK);
    hit_callback = (WeaponHitCallback)spawn_target_needle;
    impact_callback = spawn_needle_wall_impact;
    shot_callback = TItemShootModel::create_shoot_model;
}

void TItemWeaponSpreadNeedle::emit_marker_effects() {
    Vec pos;

    get_joint_position(1, &pos);
    launch_shot(&pos, 0, five_joint_shot_angle_table[0], 1);
    get_joint_position(1, &pos);
    launch_shot(&pos, 1, five_joint_shot_angle_table[1], 1);
    get_joint_position(1, &pos);
    launch_shot(&pos, 2, five_joint_shot_angle_table[2], 1);
    get_joint_position(1, &pos);
    launch_shot(&pos, 3, five_joint_shot_angle_table[3], 1);
    get_joint_position(1, &pos);
    launch_shot(&pos, 4, five_joint_shot_angle_table[4], 1);
}
