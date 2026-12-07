#include "types.h"
#include "pso/weapon/TItemWeaponTheSighOfAGod.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/technique/TTecGiZonde.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/system/data/FlagWord.h"
#include "pso/weapon/SpecialProjectileWeapons.h"
#include "pso/effect/item/TItemEffLandHit.h"
#include "pso/weapon/shoot/TItemShoot.h"
#include "pso/weapon/TItemWeaponTwinPsychogun.h"
#include "pso/system/task/TMainTask.h"
#include "pso/player/CapturedTargetList.h"

TItem *TItemWeaponTheSighOfAGod::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponTheSighOfAGod(tl_05, item);
    }
    return NULL;
}

TItemWeaponTheSighOfAGod::TItemWeaponTheSighOfAGod(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    effect_flags.set(EQUIP_EFFECT_ATTACK_ITEM_EFFECT);
    set_weapon_flags(WEAPON_FLAG_SPECIAL_AS_HEAVY | WEAPON_FLAG_NO_DEFAULT_ATTACK);
    set_technique_roll_range(5);
}

TItemWeaponTheSighOfAGod::~TItemWeaponTheSighOfAGod() {}

void TItemWeaponTheSighOfAGod::on_equipped() {
    roll_technique();
    roll_technique();
}

void TItemWeaponTheSighOfAGod::emit_marker_effects() {
    CapturedTargetList *lockon_targets;
    TargetCursorRecord *record;
    s32 i;
    CapturedTarget *entry;

    if (is_special_attack()) {
        get_joint_position(0, &cast_point);
        lockon_targets = owner->get_lockon_targets();
        if (lockon_targets != 0) {
            targets.count = lockon_targets->get_captured_target_count();
            record = targets.records;
            i = 0;
            do {
                entry = lockon_targets->get_captured_target_entry(i);
                if (entry != NULL) {
                    record->id = entry->uid;
                    record->flag = entry->collider_index;
                    record++;
                }
                i += 1;
            } while (i != 10);
            if (targets.count != 0) {
                TTecGiZonde::create(owner, &cast_point, &targets, get_tp());
            }
            roll_technique();
        }
    } else {
        update_active_game_effect();
    }
}
