#include "types.h"
#include <stddef.h>
#include "pso/weapon/TItemWeaponRainbowBaton.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/NinjaTypes.h"
#include "pso/technique/TTecSlicer.h"
#include "pso/object/base/TObjBase.h"
#include "pso/player/PlayerAttackController.h"
#define SLICER_LAUNCH_STATE_OUT_OF_LINE
#include "pso/weapon/SlicerLaunchState.h"

TItem *TItemWeaponRainbowBaton::create(u8 *item) {
    if (item != NULL) {
        return new TItemWeaponRainbowBaton(tl_05, item);
    }
    return NULL;
}

TItemWeaponRainbowBaton::TItemWeaponRainbowBaton(TObject *parent, u8 *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_NO_DEFAULT_ATTACK);
}

TItemWeaponRainbowBaton::~TItemWeaponRainbowBaton() {}

void TItemWeaponRainbowBaton::emit_marker_effects() {
    NJS_ARGB color;
    SlicerLaunchState launch;
    init_slicer_launch_state(&launch);
    launch.player_id = owner->get_entity_id();
    launch.item_id = get_item_id();
    launch.texlist = texlist;
    launch.model = second_model;
    launch.attack_kind = owner->attack_state.get_validated_attack_kind();
    launch.combo_stage = owner->attack_state.get_validated_attack_stage();
    launch.damage_multiplier = owner->query_extended_state();
    // CodeWarrior: the original passes get_weapon_color's temporary straight to copy_argb.
#ifdef __MWERKS__
    get_weapon_color__11TItemWeaponFv(&color, this);
#else
    color = get_weapon_color();
#endif
    copy_argb(&launch.color, &color);
    launch.facing = owner->rotation.y;
    get_joint_position(2, &launch.first_joint);
    get_joint_position(1, &launch.second_joint);
    TTecSlicer::create(&launch);
}
