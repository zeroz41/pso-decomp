#include "types.h"
#include "pso/item/TItem.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWeaponSRankJCutter.h"
#include "pso/player/TObjPlayer.h"
#include "pso/technique/TTecSlicer.h"
#include "pso/weapon/TItemAttacker.h"
#include "pso/system/task/TMainTask.h"
#include "pso/player/PlayerAttackController.h"
#include "pso/weapon/TItemWeaponSRankPunch.h"
#include "pso/object/base/TObjBase.h"
#include "AngleUnits.h"
#include "pso/object/base/EntityId.h"
#define SLICER_LAUNCH_STATE_OUT_OF_LINE
#include "pso/weapon/SlicerLaunchState.h"

void init_slicer_launch_state(SlicerLaunchState *s) {
    s->player_id = NO_ENTITY_ID;
    s->item_id = -1;
    s->texlist = 0;
    s->attack_kind = -1;
    s->combo_stage = -1;
    s->damage_multiplier = 1.0f;
    s->color.b = 0.0f;
    s->color.g = 0.0f;
    s->color.r = 0.0f;
    s->color.a = 0.0f;
    s->spin_velocity = -ANGLE_DEGREES(60);
}

void enlarge_s_rank_j_cutter_blade(TObject *object) {
    if (object != NULL) {
        TObjBase *slicer = static_cast<TObjBase *>(object);
        slicer->scale.x = 1.6f;
        slicer->scale.y = 1.6f;
        slicer->scale.z = 1.6f;
    }
}

TItem *create_s_rank_j_cutter_weapon(u8 *owner) {
    if (owner != NULL) {
        return new TItemWeaponSRankJCutter(tl_05, owner);
    }
    return NULL;
}

TItemWeaponSRankJCutter::TItemWeaponSRankJCutter(TObject *parent, u8 *item) : TItemWeaponSRank(parent, item) {
    set_weapon_flags(WEAPON_FLAG_NO_DEFAULT_ATTACK);
}

TItemWeaponSRankJCutter::~TItemWeaponSRankJCutter() {}

void TItemWeaponSRankJCutter::emit_marker_effects() {
    SlicerLaunchState tec;
    debug_weapon_attack_hook();
    init_slicer_launch_state(&tec);
    tec.player_id = owner->get_entity_id();
    tec.item_id = get_item_id();
    tec.texlist = texlist;
    tec.model = second_model;
    tec.attack_kind = owner->attack_state.get_validated_attack_kind();
    tec.combo_stage = owner->attack_state.get_validated_attack_stage();
    tec.damage_multiplier = owner->query_extended_state();
    tec.color.a = 1.0f;
    tec.color.r = 0.6f;
    tec.color.g = 0.5f;
    tec.color.b = 0.3f;
    tec.facing = owner->rotation.y;
    get_joint_position(3, &tec.first_joint);
    get_joint_position(2, &tec.second_joint);
    TItemAttacker::spawn_item_timer(TTecSlicer::create(&tec), enlarge_s_rank_j_cutter_blade, 3);
}
