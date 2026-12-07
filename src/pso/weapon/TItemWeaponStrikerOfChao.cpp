#include "pso/player/TEquippedWeaponDrawTask.h"
#include "types.h"
#include "pso/item/TItem.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixStack.h>
#include "pso/weapon/TItemWeaponStrikerOfChao.h"
#include "pso/player/TObjPlayer.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/system/task/TMainTask.h"
#include <ginja/MatrixReflect.h>
#include <ginja/MatrixStack.h>
#include "pso/render/model_render_state.h"
#include "pso/effect/item/TItemEffCane.h"
#include "AngleUnits.h"

TItem *TItemWeaponStrikerOfChao::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponStrikerOfChao(tl_05, item);
    }
    return NULL;
}

TItemWeaponStrikerOfChao::TItemWeaponStrikerOfChao(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_NO_DEFAULT_MODEL_DRAW);
    swing_angle = 0;
    swing_rising = 1;
}

TItemWeaponStrikerOfChao::~TItemWeaponStrikerOfChao() {}

void TItemWeaponStrikerOfChao::update_weapon() {
    if (swing_rising != 0) {
        swing_angle += ANGLE_DEGREES(5);
        if (swing_angle >= ANGLE_DEGREES(30)) {
            swing_angle = ANGLE_DEGREES(30);
            swing_rising = 0;
        }
    } else {
        swing_angle -= ANGLE_DEGREES(5);
        if (swing_angle <= 0) {
            swing_angle = ANGLE_DEGREES(30);
            swing_rising = 1;
        }
    }
}

void TItemWeaponStrikerOfChao::emit_marker_effects() {
    if (get_attack_stage() == 0) {
        TItemEffCane::spawn(tl_05, this, 4);
    }
}

void TItemWeaponStrikerOfChao::draw_held_model() {
    Vec pos;

    if ((item_model != NULL) && !is_hidden()) {
        NJS_OBJECT *model = item_model;
        NJS_OBJECT *child = model->child;
        child->evalflags |= NJD_EVAL_HIDE;
        NJS_OBJECT *grandchild = child->child;
        grandchild->evalflags |= NJD_EVAL_HIDE;
        NJS_OBJECT *sibling = grandchild->sibling;
        sibling->evalflags |= NJD_EVAL_HIDE;
        draw_weapon_at_joint(48);
        child->evalflags &= ~NJD_EVAL_HIDE;
        grandchild->evalflags &= ~NJD_EVAL_HIDE;
        sibling->evalflags &= ~NJD_EVAL_HIDE;
        TEquippedWeaponDrawTask::save_model_render_state();
        model_render_flags &= ~0x10;
        TEquippedWeaponDrawTask::set_fade_alpha(get_owner_alpha());
        child->evalflags |= NJD_EVAL_UNIT_POS;
        grandchild->evalflags &= ~NJD_EVAL_UNIT_ANG;
        grandchild->ang[1] += swing_angle;
        sibling->evalflags &= ~NJD_EVAL_UNIT_ANG;
        sibling->ang[1] -= swing_angle;
        if (get_joint_position(1, &pos) != 0) {
            push_matrix();
            post_translate_matrix(&pos.x);
            rotate_matrix_y(0, owner->rotation.y);
            draw_ginja_object(child);
            pop_matrix();
        }
        child->evalflags &= ~NJD_EVAL_UNIT_POS;
        grandchild->evalflags |= NJD_EVAL_UNIT_ANG;
        grandchild->ang[1] -= swing_angle;
        sibling->evalflags |= NJD_EVAL_UNIT_ANG;
        sibling->ang[1] += swing_angle;
        TEquippedWeaponDrawTask::end_fade();
        TEquippedWeaponDrawTask::restore_model_render_state();
    }
}
