#include "pso/item/TItemFollowStarLight.h"
#include "pso/effect/TEffStarLight2D.h"
#include "pso/item/TItem.h"
#include "pso/item/TItemMenuCtrl.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/SpecialProjectileWeapons.h"
#include "types.h"

static const StarLightParameters weapon_star_light_parameters[] = {
    { 3.0f, 7.0f, { { 0xB4, 0xFF, 0x00, 0x19 } }, 0, 20.0f }
};

void spawn_item_follow_star_light(TObject *parent, s32 item_id, s32 joint) {
    if (parent != NULL) {
        new TItemFollowStarLight(parent, item_id, joint);
    }
}

TItemFollowStarLight::TItemFollowStarLight(TObject *parent, s32 item_id, s32 joint) : TObject(parent) {
    Vec v;
    TItem *p;
    this->item_id = item_id;
    this->joint = joint;
    star_light = NULL;
    item_generation = get_item_system_generation();
    p = find_item_by_id(this->item_id);
    if (p != NULL && ((TItemWeapon *)p)->get_joint_position(this->joint, &v) != 0) {
        StarLightParameters blk = weapon_star_light_parameters[0];
        star_light = spawn_star_light_2d(&v, &blk, this);
    }
}

TItemFollowStarLight::~TItemFollowStarLight() {}

void TItemFollowStarLight::run_task() {
    Vec position;
    TItem *item;
    if (item_generation != (u32)get_item_system_generation()) {
        queue_destruction();
        return;
    }
    if (star_light != NULL) {
        item = find_item_by_id(item_id);
        if ((item != NULL) && (item->get_mode() == ITEM_MODE_EQUIPPED) &&
            (((TItemWeapon *)item)->get_joint_position(joint, &position) != 0)) {
            if (!item->is_hidden()) {
                star_light->copy_position(&position);
                return;
            }
            star_light->queue_child_destruction();
            return;
        }
    }
    queue_destruction();
}
