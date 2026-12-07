#include "types.h"
#include "pso/weapon/TItemWeaponMusashi.h"
#include "pso/system/task/TMainTask.h"

TItemWeaponMusashi::~TItemWeaponMusashi() {}

TItem *TItemWeaponMusashi::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponMusashi(tl_05, item);
    }
    return NULL;
}

TItemWeaponMusashi::TItemWeaponMusashi(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_BOTH_HANDS | WEAPON_FLAG_NO_DEFAULT_MODEL_DRAW);
}

void TItemWeaponMusashi::draw_held_model() {
    NJS_OBJECT *second;
    NJS_OBJECT *model;

    draw_weapon_at_joint(48);
    update_trail_slot(0);
    second = second_model;
    model = item_model;
    if (second != NULL) {
        item_model = second;
    }
    draw_weapon_at_joint(35);
    update_trail_slot(1);
    item_model = model;
}
