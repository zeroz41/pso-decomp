#include "types.h"
#include "pso/weapon/TItemWpnBazookaR.h"
#include "pso/item/TItem.h"
#include "pso/object/base/TObjColli.h"
#include "pso/system/vector.h"
#include "pso/system/task/TMainTask.h"
#include "pso/technique/TTecRaFoieEff.h"
#include "pso/weapon/TExplosionCollider.h"
#include "AngleUnits.h"
#include "pso/object/base/TObjAction.h"

TItemWpnBazookaR::~TItemWpnBazookaR() {}

TItem *create_nug2000_bazooka(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnBazookaR(tl_05, item);
    }
    return NULL;
}

TItemWpnBazookaR::TItemWpnBazookaR(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_NO_DEFAULT_ATTACK);
}

void TItemWpnBazookaR::emit_marker_effects() {
    Vec origin;
    get_joint_position(1, &origin);
    fire_shot_at_target(&origin, second_model, 0);
}

void TItemWpnBazookaR::init_weapon_effect_descriptor(WeaponEffectDescriptor *desc) {
    desc->hit_effect = spawn_nug2000_hit_explosion;
    desc->wall_effect = spawn_nug2000_wall_explosion;
    desc->spin[0] = -ANGLE_DEGREES(90);
    desc->particle = 443;
    desc->trail_particle = 444;
    desc->flags |= ATTACK_COL_FLAG_NO_DIRECT_HIT;
}

void spawn_fire_explosion_at(TItemWeapon *weapon, const Vec *pos) {
    WeaponEffectDescriptor info;
    reset_weapon_effect_descriptor(&info);
    weapon->fill_status_info(&info);
    VecCopy(&info.position, pos);
    info.hits = 10;
    new TExplosionCollider(tl_05, &info);
    new TTecRaFoieEff(10.0f, &info.position, 0, tl_particle);
}

void spawn_nug2000_hit_explosion(s32 item_id, ActorBodyHit *hit, Vec *velocity) {
    TItemWeapon *weapon = static_cast<TItemWeapon *>(find_item_by_id(item_id));
    if (weapon != NULL) {
        spawn_fire_explosion_at(weapon, &hit->target->bodies[hit->body].center);
    }
}

void spawn_nug2000_wall_explosion(s32 item_id, const Vec *pos, Vec *velocity) {
    TItemWeapon *weapon = static_cast<TItemWeapon *>(find_item_by_id(item_id));
    if (weapon != NULL) {
        spawn_fire_explosion_at(weapon, pos);
    }
}
