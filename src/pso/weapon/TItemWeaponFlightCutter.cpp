#include "types.h"
#include "pso/weapon/TItemWeaponFlightCutter.h"
#include "pso/item/TItem.h"
#include "pso/technique/TTecSlicer.h"
#include "pso/weapon/TItemAttacker.h"
#include "pso/player/TObjPlayer.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWeaponSlicer.h"
#include "pso/system/task/TMainTask.h"
#include "pso/player/PlayerAttackController.h"
#include "pso/object/base/TObjBase.h"
#define SLICER_LAUNCH_STATE_OUT_OF_LINE
#include "pso/weapon/SlicerLaunchState.h"

void enlarge_flight_cutter_slicer(TObject *object) {
    if (object != NULL) {
        TObjBase *slicer = static_cast<TObjBase *>(object);
        slicer->scale.x = 1.6f;
        slicer->scale.y = 1.6f;
        slicer->scale.z = 1.6f;
    }
}

TItem *TItemWeaponFlightCutter::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponFlightCutter(tl_05, item);
    }
    return NULL;
}

TItemWeaponFlightCutter::TItemWeaponFlightCutter(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_NO_DEFAULT_ATTACK);
}

TItemWeaponFlightCutter::~TItemWeaponFlightCutter() {}

void TItemWeaponFlightCutter::emit_marker_effects() {
    SlicerLaunchState tec;

    init_slicer_launch_state(&tec);
    tec.player_id = owner->get_entity_id();
    tec.item_id = get_item_id();
    tec.texlist = texlist;
    tec.model = second_model;
    tec.attack_kind = owner->attack_state.get_validated_attack_kind();
    tec.combo_stage = owner->attack_state.get_validated_attack_stage();
    tec.damage_multiplier = owner->get_attack_damage_scale();
    tec.color.a = 1.0f;
    tec.color.r = 0.0f;
    tec.color.g = 1.0f;
    tec.color.b = 0.7f;
    tec.facing = owner->rotation.y;
    get_joint_position(3, &tec.first_joint);
    get_joint_position(2, &tec.second_joint);
    TItemAttacker::spawn_item_timer(TTecSlicer::create(&tec), enlarge_flight_cutter_slicer, 3);
}
