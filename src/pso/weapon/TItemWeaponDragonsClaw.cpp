#include "types.h"
#include "pso/weapon/TItemWeaponDragonsClaw.h"
#include "pso/player/TObjPlayer.h"
#include "pso/technique/TTecFoie.h"
#include "pso/item/TItem.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/system/task/TMainTask.h"

TItem *TItemWeaponDragonsClaw::create(u8 *item) {
    if (item != NULL) {
        return new TItemWeaponDragonsClaw(tl_05, item);
    }
    return NULL;
}

TItemWeaponDragonsClaw::TItemWeaponDragonsClaw(TObject *parent, u8 *item) : TItemWeapon(parent, item) {
    set_weapon_trail_joints(this, 2, 6, 5);
    set_weapon_flags(WEAPON_FLAG_SPECIAL_AS_HEAVY | WEAPON_FLAG_NO_DEFAULT_ATTACK | WEAPON_FLAG_NO_DEFAULT_MODEL_DRAW);
    set_technique_roll_range(13);
}

TItemWeaponDragonsClaw::~TItemWeaponDragonsClaw() {}

extern "C" {
void TItemWeaponDragonsClaw::on_equipped() {
    this->roll_technique();
    this->roll_technique();
}

void TItemWeaponDragonsClaw::draw_held_model() {
    draw_weapon_at_joint(49);
    update_trail_slot(0);
    update_trail_slot(1);
    update_trail_slot(2);
}

void TItemWeaponDragonsClaw::emit_marker_effects() {
    Vec origin;
    TObjPlayer *owner;

    if (is_mode_two_and_ready()) {
        if (get_joint_position(0, &origin) != 0) {
            owner = this->owner;
            TTecFoie::create(owner, &origin, owner->rotation.y, ((TItemWeapon *)this)->get_tp() + 2);
            roll_technique();
        }
    } else {
        ((TItemWeapon *)this)->update_active_game_effect();
    }
}
}
