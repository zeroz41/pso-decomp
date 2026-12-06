#include "types.h"
#include "pso/item/TItem.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWeaponSRankSlicer.h"
#include "pso/player/TObjPlayer.h"
#include "pso/technique/TTecSlicer.h"
#include "pso/weapon/TItemAttacker.h"
#include "pso/system/task/TMainTask.h"
#include "pso/player/PlayerAttackController.h"
#include "pso/weapon/TItemWeaponSRankPunch.h"
#include "pso/object/base/TObjBase.h"
#define SLICER_LAUNCH_STATE_OUT_OF_LINE
#include "pso/weapon/SlicerLaunchState.h"

TItemWeaponSRankSlicer::~TItemWeaponSRankSlicer() {}

TItem *create_s_rank_slicer_weapon(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponSRankSlicer(tl_05, item);
    }
    return NULL;
}

TItemWeaponSRankSlicer::TItemWeaponSRankSlicer(TObject *parent, TItemData *item) : TItemWeaponSRank(parent, item) {
    set_weapon_flags(WEAPON_FLAG_NO_DEFAULT_ATTACK);
}

void TItemWeaponSRankSlicer::emit_marker_effects() {
    SlicerLaunchState tec;
    debug_weapon_attack_hook();
    init_slicer_launch_state(&tec);
    tec.player_id = owner->get_entity_id();
    tec.item_id = get_item_id();
    tec.texlist = texlist;
    tec.model = second_model;
    tec.attack_kind = owner->attack_state.get_validated_attack_kind();
    tec.combo_stage = owner->attack_state.get_validated_attack_stage();
    tec.damage_multiplier = owner->get_attack_damage_scale();
    tec.color.a = 1.0f;
    tec.color.r = 0.6f;
    tec.color.g = 0.5f;
    tec.color.b = 0.3f;
    tec.facing = owner->rotation.y;
    get_joint_position(1, &tec.first_joint);
    get_joint_position(2, &tec.second_joint);
    TTecSlicer::create(&tec);
}
