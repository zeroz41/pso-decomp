#include "types.h"
#include "pso/weapon/TItemWeaponImperialPick.h"
#include "pso/object/base/TObjChara.h"
#include "pso/player/TObjPlayer.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/item/TItem.h"
#include "pso/system/vector.h"
#include <ginja/MatrixOps.h>
#include "pso/system/task/TMainTask.h"
#include "AngleUnits.h"

TItem *TItemWeaponImperialPick::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponImperialPick(tl_05, item);
    }
    return NULL;
}

TItemWeaponImperialPick::TItemWeaponImperialPick(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    rotation_z = 0;
}

TItemWeaponImperialPick::~TItemWeaponImperialPick() {}

void TItemWeaponImperialPick::update_attack() {
    s32 flag;
    s32 ok;
    s32 lo;
    s32 hi;
    f32 speed;
    f32 flo;
    f32 fhi;
    if (this->owner != NULL) {
        speed = ((TObjChara *)(this->owner))->get_frame();
        flag = ((TObjPlayer *)(this->owner))->test_motion_blending();
        ok = 1;
        if (this->owner->test_action_mask(PLAYER_ACTION_MASK_ATTACK1)) {
            flo = 15.6f;
            lo = 0;
            fhi = 20.4f;
            hi = ANGLE_DEGREES(90);
        } else if (this->owner->test_action_mask(PLAYER_ACTION_MASK_ATTACK2)) {
            flo = 12.0f;
            lo = ANGLE_DEGREES(90);
            fhi = 24.0f;
            hi = -ANGLE_DEGREES(90);
        } else if (this->owner->test_action_mask(PLAYER_ACTION_MASK_ATTACK3)) {
            flo = 14.4f;
            lo = -ANGLE_DEGREES(90);
            fhi = 20.0f;
            hi = ANGLE_DEGREES(45);
        } else {
            ok = 0;
        }
        if (ok == 1) {
            if (flag == 0) {
                if (speed < flo) {
                    rotation_z = lo;
                } else if (flo <= speed && speed <= fhi) {
                    rotation_z = (s32)__fmadds(speed - flo, (f32)(hi - lo) / (fhi - flo), (f32)lo);
                } else {
                    rotation_z = hi;
                }
            } else {
                rotation_z = hi;
            }
        }
    }
}

void TItemWeaponImperialPick::update_idle() {
    rotation_z = 0;
}

void TItemWeaponImperialPick::transform_model_node() {
    if (get_model_node_counter() == 0) {
        rotate_matrix_z(NULL, rotation_z);
    }
}
