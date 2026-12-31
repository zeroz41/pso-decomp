#include "types.h"
#include "pso/system/scene/TScene.h"
#include "pso/weapon/TItemWpnFireWand.h"
#include "pso/item/TItemDownHP.h"
#include "pso/system/task/TObject.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/item/TItemEquipBase.h"
#include "pso/item/TItem.h"
#include "pso/weapon/TItemEffFireWand.h"
#include "pso/map/FloorArea.h"
#include "dolphin/mtx.h"
#include "pso/player/TObjPlayer.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/item/mag/TItemMag.h"
#include "pso/ui/hud/TNowLoading.h"
#include "pso/technique/TTecGiFoie.h"
#include "pso/system/task/TMainTask.h"

#include "pso/object/base/TObjMotion.h"
#include "pso/object/base/TObjAction.h"

TItem *TItemWpnFireWand::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnFireWand(tl_05, item);
    }
    return NULL;
}

TItemWpnFireWand::TItemWpnFireWand(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_SPECIAL_AS_HEAVY | WEAPON_FLAG_NO_DEFAULT_ATTACK);
    set_technique_roll_range(10);
    floor_area = -1;
}

TItemWpnFireWand::~TItemWpnFireWand() {}

void TItemWpnFireWand::update_weapon() {
    s32 area = get_current_floor_area();
    if ((area != floor_area) && this->is_model_shown()) {
        floor_area = area;
        if (is_item_area_enabled(area)) {
            spawn_item_follow_effect(tl_05, this, 1, 430);
            spawn_item_follow_effect(tl_05, this, 2, 430);
        }
    }
}

void TItemWpnFireWand::on_equipped() {
    floor_area = -1;
    if (effect_objects != NULL) {
        new TItemDownHP(effect_objects, get_owner_client(), 90);
    }
    this->roll_technique();
    this->roll_technique();
}

void TItemWpnFireWand::on_unequipped() {
    floor_area = -1;
}

void TItemWpnFireWand::emit_marker_effects() {
    Vec pos;
    if (is_special_attack()) {
        if ((owner->attack_state.get_hit_count() == 0) && (get_joint_position(0, &pos) != 0)) {
            TTecGiFoie::create(owner, &pos, get_tp());
            roll_technique();
        }
    } else {
        update_active_game_effect();
    }
}

void spawn_item_follow_effect(TObject *parent, TItemWeapon *weapon, s32 joint, s32 effect_id) {
    if (parent != NULL && weapon != NULL) {
        new TItemEffFireWand(parent, weapon, joint, effect_id);
    }
}

TItemEffFireWand::TItemEffFireWand(TObject *parent, TItemWeapon *weapon, s32 joint, s32 effect_id) : TObject(parent) {
    Vec position;
    disallow_rendering();
    item_id = weapon->get_item_id();
    this->joint = joint;
    weapon->get_joint_position(this->joint, &position);
    particle = create_particle_emitter(&position, effect_id);
    item_generation = get_item_system_generation();
}

TItemEffFireWand::~TItemEffFireWand() {
    if (particle != NULL) {
        particle->queue_destruction();
    }
}

void TItemEffFireWand::run_task() {
    Vec pos;
    s32 found;
    TItem *item;

    if (item_generation != get_item_system_generation()) {
        queue_destruction();
        return;
    }
    found = 0;
    if (particle != NULL) {
        item = find_item_by_id(item_id);
        if ((item != NULL) && (item->get_mode() == ITEM_MODE_EQUIPPED)) {
            found = 1;
            if (((TItemWeapon *)item)->get_joint_position(joint, &pos) != 0) {
                particle->set_position(&pos);
                if (!item->is_hidden() || !item->test_actor_flags(0x08000000)) {
                    particle->cancel_skip_next_run();
                } else {
                    particle->skip_next_run();
                }
            } else {
                particle->skip_next_run();
            }
        }
    }
    if (found == 0) {
        queue_destruction();
    }
}
