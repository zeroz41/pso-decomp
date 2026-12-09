#include "types.h"
#include "pso/weapon/TItemWeaponSRankScythe.h"
#include "pso/object/base/TObjAction.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"

#include <ginja/MatrixOps.h>
#include "pso/system/task/TMainTask.h"
#include "AngleUnits.h"

TItemWeaponSRankScythe::~TItemWeaponSRankScythe() {}

TItem *TItemWeaponSRankScythe::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponSRankScythe(tl_05, item);
    }
    return NULL;
}

TItemWeaponSRankScythe::TItemWeaponSRankScythe(TObject *parent, TItemData *item) : TItemWeaponSRank(parent, item) {
    rotation = 0;
}

void TItemWeaponSRankScythe::update_attack() {
    s32 flag;
    s32 ok;
    s32 lo;
    s32 hi;
    f32 speed;
    f32 flo;
    f32 fhi;
    if (owner != NULL) {
        speed = owner->get_frame();
        flag = owner->test_motion_blending();
        ok = 1;
        if (owner->test_action_mask(PLAYER_ACTION_MASK_ATTACK1)) {
            flo = 15.6f;
            lo = 0;
            fhi = 20.4f;
            hi = ANGLE_DEGREES(90);
        } else if (owner->test_action_mask(PLAYER_ACTION_MASK_ATTACK2)) {
            flo = 12.0f;
            lo = ANGLE_DEGREES(90);
            fhi = 24.0f;
            hi = -ANGLE_DEGREES(90);
        } else if (owner->test_action_mask(PLAYER_ACTION_MASK_ATTACK3)) {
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
                    rotation = lo;
                } else if (flo <= speed && speed <= fhi) {
                    rotation = (s32)__fmadds(speed - flo, (f32)(hi - lo) / (fhi - flo), (f32)lo);
                } else {
                    rotation = hi;
                }
            } else {
                rotation = hi;
            }
        }
    }
}

void TItemWeaponSRankScythe::transform_model_node() {
    if (get_model_node_counter() == 0) {
        rotate_matrix_z(NULL, rotation);
    }
}

void TItemWeaponSRankScythe::update_idle() {
    rotation = 0;
}
