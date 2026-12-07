#include "types.h"
#include "pso/system/scene/TScene.h"
#include "pso/weapon/TItemWeaponTwinBlaze.h"
#include "pso/item/TItemTimerEventHpDrain.h"
#include "pso/system/task/TObject.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/item/TItemEquipBase.h"
#include "pso/item/TItem.h"
#include "pso/weapon/TItemFollowEffect.h"
#include "pso/map/FloorArea.h"
#include "dolphin/mtx.h"
#include "pso/player/TObjPlayer.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/item/mag/TItemMag.h"
#include "pso/ui/hud/TNowLoading.h"
#include "pso/technique/TTecGiFoie.h"
#include "pso/system/task/TMainTask.h"

#include "pso/object/base/TObjMotion.h"
#include "pso/object/base/TObjCharaHelpers.h"

TItem *TItemWeaponTwinBlaze::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponTwinBlaze(tl_05, item);
    }
    return NULL;
}

TItemWeaponTwinBlaze::TItemWeaponTwinBlaze(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_SPECIAL_AS_HEAVY | WEAPON_FLAG_NO_DEFAULT_ATTACK);
    set_technique_roll_range(10);
    floor_area = -1;
}

TItemWeaponTwinBlaze::~TItemWeaponTwinBlaze() {}

void TItemWeaponTwinBlaze::update_weapon() {
    s32 area = get_current_floor_area();
    if ((area != floor_area) && this->is_model_shown()) {
        floor_area = area;
        if (is_item_area_enabled(area)) {
            spawn_item_follow_effect(tl_05, this, 1, 430);
            spawn_item_follow_effect(tl_05, this, 2, 430);
        }
    }
}

void TItemWeaponTwinBlaze::on_equipped() {
    floor_area = -1;
    if (effect_objects != NULL) {
        new TItemTimerEventHpDrain(effect_objects, get_owner_client(), 90);
    }
    this->roll_technique();
    this->roll_technique();
}

void TItemWeaponTwinBlaze::on_unequipped() {
    floor_area = -1;
}

void TItemWeaponTwinBlaze::emit_marker_effects() {
    Vec pos;
    if (is_mode_two_and_ready()) {
        if ((owner->attack_state.get_hit_count() == 0) && (get_joint_position(0, &pos) != 0)) {
            TTecGiFoie::create(owner, &pos, get_tp());
            roll_technique();
        }
    } else {
        update_active_game_effect();
    }
}
