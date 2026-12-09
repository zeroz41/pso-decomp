#include "types.h"
#include "pso/weapon/TItemWeaponFlameVisit.h"
#include "pso/effect/item/TItemEffFlame.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TMainTask.h"

TItemWpnFrameVisit::~TItemWpnFrameVisit() {}

TItem *TItemWpnFrameVisit::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnFrameVisit(tl_05, item);
    }
    return NULL;
}

TItemWpnFrameVisit::TItemWpnFrameVisit(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_SHOT_MODEL);
    shot_speed = 5.0f;
    if (get_item_index() == 1) {
        hits = 10;
    } else {
        hits = 1;
    }
}

void TItemWpnFrameVisit::init_weapon_effect_descriptor(WeaponEffectDescriptor *desc) {
    desc->particle = 443;
    desc->hit_effect = spawn_flame_effect;
    desc->hits = hits;
}
