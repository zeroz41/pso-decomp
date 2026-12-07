#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWeaponMaserBeam.h"
#include "pso/player/TObjPlayer.h"
#include "pso/technique/TTecGiZonde.h"
#include "pso/item/TItem.h"
#include "pso/system/task/TMainTask.h"
#include "pso/player/CapturedTargetList.h"
#include "pso/player/TargetCursorList.h"

TItem *TItemWeaponMaserBeam::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponMaserBeam(tl_05, item);
    }
    return NULL;
}

TItemWeaponMaserBeam::TItemWeaponMaserBeam(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_NO_DEFAULT_ATTACK);
}

TItemWeaponMaserBeam::~TItemWeaponMaserBeam() {}

void TItemWeaponMaserBeam::emit_marker_effects() {
    CapturedTarget *item;
    s32 level;
    CapturedTargetList *lockon_targets;
    s32 i;
    Vec buf;
    switch (owner->get_attack_kind()) {
    case PLAYER_ATTACK_KIND_HEAVY:
        level = 8;
        break;
    case PLAYER_ATTACK_KIND_NORMAL:
        level = 3;
        break;
    default:
        level = 8;
        break;
    }
    if (get_joint_position(1, &buf) != 0) {
        lockon_targets = owner->get_lockon_targets();
        if (lockon_targets != 0) {
            for (i = 0; i != lockon_targets->get_captured_target_count(); i++) {
                item = lockon_targets->get_captured_target_entry(i);
                if (item != NULL) {
                    TargetCursorList targets;
                    targets.count = 1;
                    targets.records[0].id = item->uid;
                    targets.records[0].flag = item->collider_index;
                    TTecGiZonde::create(owner, &buf, &targets, level);
                }
            }
        }
    }
}
