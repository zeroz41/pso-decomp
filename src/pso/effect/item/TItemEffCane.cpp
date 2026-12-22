#include "pso/effect/item/TItemEffCane.h"
#include "pso/item/TItem.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/boss/darkfalz/TBoss4Type2.h"
#include "pso/ui/hud/TNowLoading.h"
#include "pso/player/TObjPlayer.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/system/task/TObject.h"

const char *TItemEffCane::class_name = "TItemEffCane";

u32 TItemWeapon::test_weapon_flags(u32 mask) {
    return weapon_flags & mask;
}

TItemEffCane::TItemEffCane(TObject *parent, TItem *item, s32 attachment, s32 effect_id) : TObject(parent) {
    Vec position;
    m_name = class_name;
    item_id = item->get_item_id();
    attachment_index = attachment;
    ((TItemWeapon *)item)->get_joint_position(attachment_index, &position);
    if (effect_id != -1) {
        effect = create_particle_emitter(&position, effect_id);
    } else {
        effect = NULL;
    }
    disallow_rendering();
}

TItemEffCane::~TItemEffCane() {
    TParticleCtrl::release(effect);
}

void TItemEffCane::run_task() {
    Vec position;
    TItemWeapon *item = (TItemWeapon *)find_item_by_id(item_id);
    if (item == NULL) {
        queue_destruction();
        return;
    }
    if (item->get_mode() != ITEM_MODE_EQUIPPED || !item->test_weapon_flags(WEAPON_FLAG_ATTACKING) || effect == NULL) {
        queue_destruction();
        return;
    }
    item->get_joint_position(attachment_index, &position);
    effect->set_position(&position);
}

void TItemEffCane::spawn_pair(TObject *parent, TItem *item, s32 first_attachment, s32 second_attachment) {
    if (parent == NULL) {
        return;
    }
    if (item == NULL) {
        return;
    }
    if (!item->all_parents_unqueued_for_destruction()) {
        return;
    }
    new TItemEffCane(parent, item, first_attachment, 445);
    new TItemEffCane(parent, item, second_attachment, 445);
}

void TItemEffCane::spawn(TObject *parent, TItem *item, s32 attachment) {
    if (parent == NULL) {
        return;
    }
    if (item == NULL) {
        return;
    }
    if (!item->all_parents_unqueued_for_destruction()) {
        return;
    }
    new TItemEffCane(parent, item, attachment, 445);
}

void TItemEffCane::create(TObject *parent, TItem *item, s32 attachment, s32 effect_id) {
    if (parent == NULL) {
        return;
    }
    if (item == NULL) {
        return;
    }
    if (!item->all_parents_unqueued_for_destruction()) {
        return;
    }
    new TItemEffCane(parent, item, attachment, effect_id);
}
