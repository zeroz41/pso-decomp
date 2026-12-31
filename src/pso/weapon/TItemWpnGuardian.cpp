#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWpnGuardian.h"
#include "pso/player/TObjPlayer.h"
#include "pso/effect/item/TItemWpnCardEffect.h"
#include "pso/item/TItem.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/task/TObject.h"
#include "pso/effect/item/TItemEffCane.h"
#include "AngleUnits.h"

TItemWpnGuardian::~TItemWpnGuardian() {}

TItem *create_guardianna(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnGuardian(tl_05, item);
    }
    return NULL;
}

TItemWpnGuardian::TItemWpnGuardian(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_NO_DEFAULT_ATTACK);
}

void TItemWpnGuardian::emit_marker_effects() {
    Vec origin;

    get_joint_position(4, &origin);
    if (owner->attack_state.get_validated_attack_stage() == 2) {
        fire_shot_at_target(&origin, item_model, 0);
        fire_shot_at_target(&origin, item_model, ANGLE_DEGREES(30));
        fire_shot_at_target(&origin, item_model, -ANGLE_DEGREES(30));
    } else {
        fire_shot_at_target(&origin, item_model, 0);
    }
    if (get_attack_stage() == 0) {
        TItemEffCane::spawn(tl_05, this, 4);
    }
}

void TItemWpnGuardian::init_weapon_effect_descriptor(WeaponEffectDescriptor *desc) {
    desc->particle = 374;
    desc->hit_effect = start_guardianna_hit_card;
    desc->wall_effect = start_guardianna_wall_card;
}
