#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/item/TItem.h"
#include "pso/weapon/TItemWeaponFrozenShooter.h"
#include "pso/item/TItemTimerEventFreezeCurse.h"
#include "pso/item/armor/TItemProShield.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/armor/TItemProArmor.h"
#include "pso/item/TItemHeapObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/object/base/HitEligibility.h"
#include "AngleUnits.h"

// This object's copy of the freeze curse timer's constructor (on_equipped
// calls it first).
TItemTimerEventFreezeCurse::TItemTimerEventFreezeCurse(TItemHeapObject *parent, u16 client, s32 period, f32 rate)
    : TItemTimerEvent(parent, client, period) {
    chance = rate;
}

TItem *TItemWeaponFrozenShooter::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponFrozenShooter(tl_05, item);
    }
    return NULL;
}

TItemWeaponFrozenShooter::TItemWeaponFrozenShooter(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_SPECIAL_AS_HEAVY | WEAPON_FLAG_NO_DEFAULT_ATTACK);
    if (get_item_index() == 1) {
        hits = 10;
        particle = 501;
    } else {
        hits = 1;
        particle = 149;
    }
    skip_freeze = 0;
}

TItemWeaponFrozenShooter::~TItemWeaponFrozenShooter() {}

// Starts the freeze curse timer on the equip effect objects.
void TItemWeaponFrozenShooter::on_equipped() {
    if (effect_objects != NULL) {
        new TItemTimerEventFreezeCurse(effect_objects, get_owner_client(), 3600, 0.25f);
    }
}

void TItemWeaponFrozenShooter::emit_marker_effects() {
    Vec point;
    Vec *p;
    get_gun_point(&point);
    skip_freeze = 0;
    p = &point;
    if (is_mode_two_and_ready()) {
        fire_shot_at_target(&point, second_model, 0);
    } else if (get_item_index() == 1) {
        skip_freeze = 1;
        fire_shot_at_target(&point, second_model, 0);
    } else {
        launch_shot(p, 0, 0, 1);
    }
}

void frozen_shooter_freeze_hit(s32 item_id, ActorBodyHit *hit, Vec *velocity);

void TItemWeaponFrozenShooter::init_weapon_effect_descriptor(WeaponEffectDescriptor *desc) {
    if (skip_freeze == 0) {
        desc->hit_effect = frozen_shooter_freeze_hit;
    }
    desc->hits = hits;
    desc->spin[0] = ANGLE_DEGREES(90);
    desc->scale = 2.0f;
    desc->particle = particle;
}

void frozen_shooter_freeze_hit(s32 item_id, ActorBodyHit *hit, Vec *velocity) {
    TObjChara *target;
    if (hit != NULL && obj_is_hit_receivable(hit->target)) {
        target = (TObjChara *)hit->target;
        target->apply_movement_ailment(&target->bodies[hit->body]);
        target->sync_enemy_state(0);
    }
}
