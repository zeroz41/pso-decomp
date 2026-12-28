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
#include "pso/object/base/TObjAction.h"
#include "pso/system/scene/TScene.h"

TItem *create_photon_field_weapon(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponTsumikiri(tl_05, item);
    }
    return NULL;
}

TItemWeaponTsumikiri::TItemWeaponTsumikiri(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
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
    if (is_special_attack()) {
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

void TItemWeaponTsumikiri::activate_effect(s32 item) {
    if (owner != NULL && is_current_area_item_enabled()) {
        s32 owner_floor = owner->get_floor();
        s32 floor = get_current_floor();
        if (floor == owner_floor && get_mode() == ITEM_MODE_EQUIPPED) {
            spawn_pg_effect(&owner->body_center, item, effect_radius);
        }
    }
}
