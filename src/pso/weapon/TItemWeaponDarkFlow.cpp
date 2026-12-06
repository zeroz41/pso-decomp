#include "types.h"
#include "pso/object/base/TObjChara.h"
#include "pso/weapon/TItemWeapon.h"
#include <stddef.h>
#include "pso/weapon/TItemWeaponDarkFlow.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/system/SoundEffect.h"
#include "pso/system/task/TMainTask.h"
#include "AngleUnits.h"

TItem *TItemWeaponDarkFlow::create(u8 *item) {
    if (item != NULL) {
        return new TItemWeaponDarkFlow(tl_05, item);
    }
    return NULL;
}

TItemWeaponDarkFlow::TItemWeaponDarkFlow(TObject *parent, u8 *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_SPECIAL_AS_HEAVY | WEAPON_FLAG_NO_DEFAULT_ATTACK);
}

TItemWeaponDarkFlow::~TItemWeaponDarkFlow() {}

void TItemWeaponDarkFlow::update_weapon() {
    NJS_OBJECT *model;

    model = item_model;
    if (model != NULL) {
        scroll_item_model_uvs(model->child->sibling, 16, 0, 0);
    }
}

void TItemWeaponDarkFlow::emit_marker_effects() {
    if (is_mode_two_and_ready()) {
        if (owner->get_actor_hp() * 8 < owner->get_hpmax()) {
            fire_shot_at_target(&owner->position, NULL, -ANGLE_DEGREES(50));
            fire_shot_at_target(&owner->position, NULL, -ANGLE_DEGREES(25));
            fire_shot_at_target(&owner->position, NULL, 0);
            fire_shot_at_target(&owner->position, NULL, ANGLE_DEGREES(25));
            fire_shot_at_target(&owner->position, NULL, ANGLE_DEGREES(50));
            play_sound_effect(0x4001A642, &owner->position, 0, 0);
            return;
        }
        ((TItemWeapon *)this)->update_active_game_effect();
        return;
    }
    ((TItemWeapon *)this)->update_active_game_effect();
}

void TItemWeaponDarkFlow::init_weapon_effect_descriptor(WeaponEffectDescriptor *desc) {
    desc->range = 160.0f;
    desc->particle = 474;
}
