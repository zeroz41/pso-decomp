#include "types.h"
#include "pso/weapon/TItemWeaponRubyBullet.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/item/TItemEffLandHit.h"
#include "pso/system/NinjaTypes.h"

TItem *TItemWeaponRubyBullet::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponRubyBullet(tl_05, item);
    }
    return NULL;
}

TItemWeaponRubyBullet::TItemWeaponRubyBullet(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_SHOT_MODEL);
}

TItemWeaponRubyBullet::~TItemWeaponRubyBullet() {}

void TItemWeaponRubyBullet::init_weapon_effect_descriptor(WeaponEffectDescriptor *desc) {
    desc->flags |= ATTACK_COL_FLAG_REFRACTION_PARTICLE | ATTACK_COL_FLAG_EXTRA_NODE_TRANSFORM | ATTACK_COL_FLAG_ROLL;
    // copy_argb reads the color get_weapon_color returns, with no named copy.
#ifdef __MWERKS__
    copy_argb(&desc->color, &get_weapon_color());
#else
    NJS_ARGB color = get_weapon_color();
    copy_argb(&desc->color, &color);
#endif
    desc->model = second_model;
    desc->wall_effect = spawn_wall_hit_particles;
}
