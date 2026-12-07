#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWeaponTsumikiri.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/TItemEquipBase.h"
#include "pso/item/TItem.h"
#include "pso/item/ItemType.h"
#include "pso/item/mag/TItemMag.h"
#include "pso/player/TObjPlayer.h"
#include "pso/map/FloorArea.h"
#include "pso/object/base/TObjCharaHelpers.h"

TItem *create_photon_field_weapon(u8 *item) {
    if (item != NULL) {
        return new TItemWeaponTsumikiri(tl_05, item);
    }
    return NULL;
}

TItemWeaponTsumikiri::TItemWeaponTsumikiri(TObject *parent, u8 *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_SPECIAL_AS_HEAVY | WEAPON_FLAG_NO_DEFAULT_ATTACK);
    if (get_item_group() == WEAPON_GROUP_BERDYSH) {
        effect_radius = 70.0f;
        set_weapon_flags(WEAPON_FLAG_SPECIAL_AS_NORMAL);
    } else {
        effect_radius = 100.0f;
    }
}

TItemWeaponTsumikiri::~TItemWeaponTsumikiri() {}

void TItemWeaponTsumikiri::emit_marker_effects() {
    s32 charge;
    if (is_mode_two_and_ready()) {
        charge = owner->get_photon_blast_charge();
        if (charge >= 20) {
            send_activate_effect(charge);
            return;
        }
        update_active_game_effect();
        return;
    }
    update_active_game_effect();
}

#pragma push
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

void TItemWeaponTsumikiri::activate_effect(s32 item) {
    if (owner != NULL && is_current_area_item_enabled()) {
        s32 owner_floor = owner->get_floor();
        s32 floor = get_current_floor();
        if (floor == owner_floor && get_mode() == ITEM_MODE_EQUIPPED) {
            spawn_pg_effect(&owner->body_center, item, effect_radius);
        }
    }
}

#pragma pop
