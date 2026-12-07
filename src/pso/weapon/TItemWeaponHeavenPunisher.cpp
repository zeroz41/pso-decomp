#include "types.h"
#include "pso/weapon/TItemWeaponHeavenPunisher.h"
#include "pso/network/TLobby.h"
#include "pso/player/TObjPlayer.h"
#include "pso/map/FloorArea.h"
#include "pso/effect/item/TItemEffHeaven.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/item/TItem.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/system/task/TMainTask.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/object/base/EntityId.h"

void CapturedTarget::clear() {
    uid = NO_ENTITY_ID;
    collider_index = 0;
}

CapturedTarget::CapturedTarget() {
    clear();
}

CapturedTargetList::CapturedTargetList() {
    clear_lockon_list();
}

TItemWeaponHeavenPunisher::~TItemWeaponHeavenPunisher() {}

TItem *create_heaven_punisher(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponHeavenPunisher(tl_05, item);
    }
    return NULL;
}

TItemWeaponHeavenPunisher::TItemWeaponHeavenPunisher(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_SPECIAL_AS_HEAVY | WEAPON_FLAG_NO_DEFAULT_ATTACK);
}

u32 *copy_attack_targets(u32 *dst, u32 *src) {
    u32 *d = dst;
    u32 b;
    u32 a;
    s32 i;
    *dst = *src;
    for (i = 0; i < 5; i++) {
        a = src[1];
        b = *(src += 2);
        d[1] = a;
        *(d += 2) = b;
    }
    return dst;
}

void TItemWeaponHeavenPunisher::emit_marker_effects() {
    Vec origin;
    s32 effect;
    if (is_mode_two_and_ready()) {
        copy_attack_targets((u32 *)&captured_targets, (u32 *)owner->get_extended_state());
        get_gun_point(&captured_muzzle);
        effect = 0;
        if (!((get_internet_beat() / 100) & 1)) {
            effect = 1;
        }
        send_activate_effect(effect);
        return;
    }
    this->get_gun_point(&origin);
    this->launch_shot(&origin, 0, 0, 1);
}

void TItemWeaponHeavenPunisher::heaven_punisher_strike_locks() {
    Vec muzzle;
    s32 v;
    s32 i;
    CapturedTarget *e;
    if (captured_targets.get_captured_target_count() > 0) {
        for (i = 0; i != captured_targets.get_captured_target_count(); i++) {
            e = captured_targets.get_captured_target_entry(i);
            v = e->get_captured_target_collider_index();
            spawn_heaven_effect(tl_05, owner, e->get_uid(), v);
        }
    } else {
        get_gun_point(&muzzle);
        launch_shot(&muzzle, 0, 0, 1);
    }
}

void TItemWeaponHeavenPunisher::activate_effect(s32 effect_variant) {
    if (owner != NULL) {
        if (is_current_area_item_enabled()) {
            if (get_current_floor() == owner->get_floor()) {
                if (effect_variant == 0) {
                    (this->launch_shot(&captured_muzzle, 0, 0, 1));
                    return;
                }
                if (effect_variant == 1) {
                    heaven_punisher_strike_locks();
                }
            }
        }
    }
}
